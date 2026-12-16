# REM: Sanitizers.cmake
include_guard(GLOBAL)
include(CheckCXXCompilerFlag)

function(enable_target_sanitizers TARGET PREFIX)
  if(NOT TARGET ${TARGET})
    message(FATAL_ERROR "enable_target_sanitizers: no target '${TARGET}'")
  endif()

  get_target_property(_imported ${TARGET} IMPORTED)
  get_target_property(_type ${TARGET} TYPE)

  if(_imported OR _type STREQUAL "INTERFACE_LIBRARY")
    return()
  endif()

  string(TOUPPER "${PREFIX}" PREFIX)

  # REM: ---- cache vars ----
  set(${PREFIX}_SAN_MODE "none" CACHE STRING "")
  set(${PREFIX}_SAN_BUILD_TYPES "Debug;RelWithDebInfo" CACHE STRING "")
  set(${PREFIX}_SAN_RECOVER "OFF" CACHE STRING "")
  set(${PREFIX}_SAN_MAX_ERRORS "0" CACHE STRING "")
  option(${PREFIX}_SAN_FORCE_STATIC "" OFF)

  # REM: ---- normalize SAN_MODE ----
  string(TOLOWER "${${PREFIX}_SAN_MODE}" _mode)
  string(REPLACE "," ";" _mode "${_mode}")
  list(REMOVE_DUPLICATES _mode)

  if(_mode STREQUAL "" OR _mode STREQUAL "none"
    OR _mode STREQUAL "off" OR _mode STREQUAL "false")
    return()
  endif()

  foreach(m ${_mode})
    if(NOT m MATCHES "^(address|undefined|thread|memory)$")
      message(FATAL_ERROR "Unknown sanitizer '${m}' (want: address|undefined|thread|memory|none)")
    endif()
  endforeach()

  # REM: ---- mutex: address / thread / memory ----
  set(_excl "")

  foreach(m address thread memory)
    list(FIND _mode ${m} _i)

    if(NOT _i EQUAL -1)
      list(APPEND _excl ${m})
    endif()
  endforeach()

  list(LENGTH _excl _n)

  if(_n GREATER 1)
    message(FATAL_ERROR "Mutually exclusive: ${_excl}. Pick one of address/thread/memory.")
  endif()

  # REM: ---- normalize SAN_RECOVER ----
  string(TOLOWER "${${PREFIX}_SAN_RECOVER}" _rec)
  string(REPLACE "," ";" _rec "${_rec}")

  if(_rec STREQUAL "" OR _rec STREQUAL "off" OR _rec STREQUAL "false")
    set(_rec "")
  elseif(_rec STREQUAL "on" OR _rec STREQUAL "true" OR _rec STREQUAL "all")
    set(_rec "${_mode}")
  endif()

  list(REMOVE_ITEM _rec "memory")

  foreach(r ${_rec})
    list(FIND _mode ${r} _i)

    if(NOT _i EQUAL -1)
    # REM: ok (ignore)
    else()
      message(FATAL_ERROR "'${r}' in RECOVER but not in SAN_MODE")
    endif()
  endforeach()

  # REM: ---- config genex ----
  set(_cfg "")

  foreach(c ${${PREFIX}_SAN_BUILD_TYPES})
    list(APPEND _cfg "$<CONFIG:${c}>")
  endforeach()

  list(LENGTH _cfg _n)

  if(_n GREATER 1)
    list(JOIN _cfg "," _joined)
    set(_cfg "$<OR:${_joined}>")
  endif()

  # REM: ---- dialect + capability ----
  set(_gnu FALSE)

  if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang"
    AND NOT CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    set(_gnu TRUE)
  endif()

  set(_ok_address FALSE)
  set(_ok_undefined FALSE)
  set(_ok_thread FALSE)
  set(_ok_memory FALSE)

  if(_gnu)
    set(_ok_address TRUE)
    set(_ok_undefined TRUE)
    set(_ok_thread TRUE)

    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
      set(_ok_memory TRUE)
    endif()
  elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang") # REM: clang-cl
    set(_ok_address TRUE)
    set(_ok_undefined TRUE)
  elseif(MSVC)
    set(_ok_address TRUE)
  else()
    message(WARNING "[${TARGET}] unsupported compiler ${CMAKE_CXX_COMPILER_ID}")
    return()
  endif()

  set(_active "")

  foreach(m ${_mode})
    if(m STREQUAL "address" AND _ok_address)
      list(APPEND _active address)
    elseif(m STREQUAL "undefined" AND _ok_undefined)
      list(APPEND _active undefined)
    elseif(m STREQUAL "thread" AND _ok_memory)
      list(APPEND _active thread)
    elseif(m STREQUAL "memory" AND _ok_memory)
      list(APPEND _active memory)
    else()
      message(WARNING "[${TARGET}] dropping '${m}': unsupported by ${CMAKE_CXX_COMPILER_ID}")
    endif()
  endforeach()

  if(NOT _active)
    return()
  endif()

  # REM: ---- callbacks: only when we can *detect* in-process ----
  set(_callbacks FALSE)

  # REM: In windows it cannot override the needed symbols, because of the windows clang_rt.asan_dynamic DLL, symbols such as; `__asan_on_error()`, `__ubsan_on_report()` and so on.
  if(NOT WIN32 AND _gnu)
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
      set(_callbacks TRUE)
    elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU"
      AND CMAKE_CXX_COMPILER_VERSION VERSION_GREATER_EQUAL "9")
      set(_callbacks TRUE)
    endif()
  endif()

  set(_reporter FALSE)
  set(_reporter_int 0)

  if(_rec AND _callbacks)
    set(_reporter TRUE)
    set(_reporter_int 1)
  endif()

  if(_rec AND NOT _callbacks)
    message(WARNING
      "[${TARGET}] RECOVER=[${_rec}] enabled at runtime (halt_on_error=0), "
      "but no in-process callbacks on ${CMAKE_SYSTEM_NAME}/${CMAKE_CXX_COMPILER_ID}. "
      "Pass SAN_FAIL_REGEX to catch_discover_tests(PROPERTIES FAIL_REGULAR_EXPRESSION ...) "
      "so CTest fails on sanitizer stderr output.")
  endif()

  # REM: ---- MSVC-style flag sanitization ----
  set(_msvc_style FALSE)

  if(MSVC OR(CMAKE_CXX_COMPILER_ID MATCHES "Clang"
    AND CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC"))
    set(_msvc_style TRUE)
  endif()

  if(_msvc_style)
    if(MSVC AND MSVC_VERSION LESS 1929)
      message(FATAL_ERROR "MSVC 2019 16.9 or newer is required for AddressSanitizer support.")
    endif()

    foreach(cfg ${${PREFIX}_SAN_BUILD_TYPES})
      string(TOUPPER "${cfg}" CFG)

      foreach(_v CMAKE_CXX_FLAGS_${CFG} CMAKE_C_FLAGS_${CFG})
        if(DEFINED ${_v})
          set(_tmp " ${${_v}} ")

          # REM: It prevent hard compiler and linker crashes (D8016 and LNK2038) because MSVC's ASan strictly rejects incompatible stack intrumentation, Edit-and-Continue padding, and link-time code generation.
          string(REGEX REPLACE "/RTC[1csu]*" "" _tmp "${_tmp}")
          string(REPLACE "/ZI " "/Zi " _tmp "${_tmp}")
          string(REPLACE " /ZI" " /Zi" _tmp "${_tmp}")
          string(REPLACE "/GL " " " _tmp "${_tmp}")
          string(REPLACE " /GL" "" _tmp "${_tmp}")

          if(MSVC AND _active MATCHES "address")
            # REM: /Ob0 prevents symbol/stack-trace confusion, and /Od prevents the optmizer from optimizing away the memory accesses, where ASan is trying to inspect.
            string(REPLACE "/O2" "/Od" _tmp "${_tmp}")
            string(REPLACE "/O1" "/Od" _tmp "${_tmp}")
            string(REPLACE "/Ob2" "/Ob0" _tmp "${_tmp}")
            string(REPLACE "/Ob1" "/Ob0" _tmp "${_tmp}")
            string(REPLACE "/Ox" "/Od" _tmp "${_tmp}")
          endif()

          string(STRIP "${_tmp}" _clean)
          set(${_v} "${_clean}" PARENT_SCOPE)
        endif()
      endforeach()

      # REM: It prevent hard linker crashes with link-time code generation
      foreach(_v CMAKE_EXE_LINKER_FLAGS_${CFG}
        CMAKE_SHARED_LINKER_FLAGS_${CFG}
        CMAKE_MODULE_LINKER_FLAGS_${CFG})
        if(DEFINED ${_v})
          set(_tmp " ${${_v}} ")
          string(REPLACE "/LTCG " " " _tmp "${_tmp}")
          string(REPLACE " /LTCG" "" _tmp "${_tmp}")
          string(STRIP "${_tmp}" _clean)
          set(${_v} "${_clean}" PARENT_SCOPE)
        endif()
      endforeach()
    endforeach()
  endif()

  # REM: Compiler-independent: disable IPO/LTO for sanitizer targets.
  # REM: LTO/IPO is incompatible with sanitizer instrumentation across all
  # REM: compilers (MSVC, clang-cl, GCC, Clang) and can cause link failures
  # REM: or dropped reports.
  set_target_properties(${TARGET} PROPERTIES INTERPROCEDURAL_OPTIMIZATION FALSE)

  # REM: ---- compile / link flags ----
  set(_cflags "")
  set(_lflags "")

  if(_gnu)
    list(APPEND _cflags "-fno-omit-frame-pointer" "-g")

    if(NOT _active MATCHES "memory")
      check_cxx_compiler_flag("-ftrivial-auto-var-init=pattern" _auto_init_ok)

      if(_auto_init_ok)
        # REM: Filled those uninitialized trivial variable with `0xAA...` $(170)_10$ or `0xFF...` or `0xFE...`
        # REM: It will be able to catch or find the anomaly.
        list(APPEND _cflags "-ftrivial-auto-var-init=pattern")
      endif()
    endif()

    string(JOIN "," _san_str ${_active})
    set(CMAKE_REQUIRED_FLAGS "-fsanitize=${_san_str}")
    check_cxx_compiler_flag("-fsanitize=${_san_str}" _san_ok)
    unset(CMAKE_REQUIRED_FLAGS)

    if(NOT _san_ok)
      message(FATAL_ERROR "${CMAKE_CXX_COMPILER_ID} does not support -fsanitize=${_san_str}")
    endif()

    list(APPEND _cflags "-fsanitize=${_san_str}")
    list(APPEND _lflags "-fsanitize=${_san_str}")

    if(_rec)
      string(JOIN "," _rec_str ${_rec})
      list(APPEND _cflags "-fsanitize-recover=${_rec_str}")
    endif()

    if(_active MATCHES "undefined" AND NOT _rec MATCHES "undefined")
      list(APPEND _cflags "-fno-sanitize-recover=undefined")
    endif()

    if(${PREFIX}_SAN_FORCE_STATIC AND CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
      if(_active MATCHES "address")
        list(APPEND _lflags "-static-libasan")
      endif()

      if(_active MATCHES "undefined")
        list(APPEND _lflags "-static-libubsan")
      endif()

      if(_active MATCHES "thread")
        list(APPEND _lflags "-static-libtsan")
      endif()
    endif()

    # REM: -O1 keeps useful stack traces and avoids the severe slowdown of -O0.
    # REM: -fno-lto disables LTO explicitly in case a global -flto leaks in.
    list(APPEND _cflags "-O1" "-fno-lto")
    list(APPEND _lflags "-fno-lto")

  elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang") # REM: clang-cl
    list(APPEND _cflags "/Z7" "/clang:-fno-omit-frame-pointer")

    check_cxx_compiler_flag("/clang:-ftrivial-auto-var-init=pattern" _clangcl_auto_init_ok)

    if(_clangcl_auto_init_ok)
      # REM: Filled those uninitialized trivial variable with `0xAA...` $(170)_10$ or `0xFF...` or `0xFE...`
      list(APPEND _cflags "/clang:-ftrivial-auto-var-init=pattern")
    endif()

    string(JOIN "," _san_str ${_active})
    list(APPEND _cflags "-fsanitize=${_san_str}")
    list(APPEND _lflags "-fsanitize=${_san_str}")

    if(_rec)
      string(JOIN "," _rec_str ${_rec})
      list(APPEND _cflags "-fsanitize-recover=${_rec_str}")
    endif()

    if(_active MATCHES "undefined" AND NOT _rec MATCHES "undefined")
      list(APPEND _cflags "-fno-sanitize-recover=undefined")
    endif()

    if(_active MATCHES "address")
      target_compile_definitions(${TARGET} PRIVATE
        "$<${_cfg}:_DISABLE_STRING_ANNOTATION>"
        "$<${_cfg}:_DISABLE_VECTOR_ANNOTATION>")

      # REM: clang-cl ASan: -O1 can eliminate instrumented loads (e.g. dead-load
      # REM: elimination of `*dangling_ptr` when the result is unused), so ASan
      # REM: never sees the access. Force -O0 for reliable ASan instrumentation.
      list(APPEND _cflags "/clang:-O0" "/clang:-fno-lto")
    else()
      # REM: UBSan-only builds are fine at -O1.
      list(APPEND _cflags "/clang:-O1" "/clang:-fno-lto")
    endif()

    # REM: Link side: also disable LTO regardless of compile-side optimization.
    list(APPEND _lflags "/clang:-fno-lto")

  elseif(MSVC)
    check_cxx_compiler_flag("/fsanitize=address" _asan_ok)

    if(NOT _asan_ok)
      message(FATAL_ERROR "MSVC lacks /fsanitize=address")
    endif()

    list(APPEND _cflags "/fsanitize=address" "/Zi")
    list(APPEND _lflags "/DEBUG" "/INCREMENTAL:NO")

    target_compile_definitions(${TARGET} PRIVATE
      "$<${_cfg}:_DISABLE_STRING_ANNOTATION>"
      "$<${_cfg}:_DISABLE_VECTOR_ANNOTATION>")

    check_cxx_compiler_flag("/fno-sanitize-address-vcasan-lib" _novcasan_ok)

    if(_novcasan_ok)
      list(APPEND _cflags "/fno-sanitize-address-vcasan-lib")
    endif()
  endif()

  # REM: ---- hook ----
  if(_type STREQUAL "EXECUTABLE" OR _type STREQUAL "SHARED_LIBRARY")
    string(MAKE_C_IDENTIFIER "${TARGET}" _id)
    set(_hook "${CMAKE_CURRENT_BINARY_DIR}/_san_hooks/${_id}/san_hook.cpp")
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/_san_hooks/${_id}")

    set(_asan_halt 1)
    set(_ubsan_halt 1)
    set(_tsan_halt 1)
    set(_emit_asan 0)
    set(_emit_ubsan 0)
    set(_emit_tsan 0)

    foreach(r ${_rec})
      if(r STREQUAL "address")
        set(_asan_halt 0)

        if(_reporter)
          set(_emit_asan 1)
        endif()
      elseif(r STREQUAL "undefined")
        set(_ubsan_halt 0)

        if(_reporter)
          set(_emit_ubsan 1)
        endif()
      elseif(r STREQUAL "thread")
        set(_tsan_halt 0)

        if(_reporter)
          set(_emit_tsan 1)
        endif()
      endif()
    endforeach()

    file(GENERATE OUTPUT "${_hook}" CONTENT [==[
//REM: Auto-generated by enable_target_sanitizers() --- do not edit.
#ifndef SAN_ON
#  define SAN_ON 0
#endif
#ifndef SAN_REPORTER
#  define SAN_REPORTER 0
#endif
#ifndef SAN_MAX_ERRORS
#  define SAN_MAX_ERRORS 0
#endif
#ifndef SAN_ASAN_HALT
#  define SAN_ASAN_HALT 1
#endif
#ifndef SAN_UBSAN_HALT
#  define SAN_UBSAN_HALT 1
#endif
#ifndef SAN_TSAN_HALT
#  define SAN_TSAN_HALT 1
#endif
#ifndef SAN_EMIT_ASAN
#  define SAN_EMIT_ASAN 0
#endif
#ifndef SAN_EMIT_UBSAN
#  define SAN_EMIT_UBSAN 0
#endif
#ifndef SAN_EMIT_TSAN
#  define SAN_EMIT_TSAN 0
#endif

#if defined(_MSC_VER) && !defined(__clang__)
#  define EXPORT __declspec(dllexport)
#  define NOSAN  __declspec(no_sanitize_address)
#  define USED
#elif defined(_MSC_VER)
#  define EXPORT __declspec(dllexport)
#  define NOSAN  __attribute__((no_sanitize("address","undefined")))
#  define USED   __attribute__((used))
#else
#  define EXPORT __attribute__((used, visibility("default")))
#  define NOSAN  __attribute__((no_sanitize("address","undefined","thread","memory","leak")))
#  define USED   __attribute__((used))
#endif

#define _S2(...) #__VA_ARGS__
#define _S(...)  _S2(__VA_ARGS__)

#if SAN_ON
#  if SAN_MAX_ERRORS > 0
#    define MAXE ":max_errors=" _S(SAN_MAX_ERRORS)
#  else
#    define MAXE ""
#  endif
#  if defined(_MSC_VER) && !defined(__clang__) && (SAN_ASAN_HALT == 0)
#    define MSVCE ":continue_on_error=1"
#  else
#    define MSVCE ""
#  endif
#  if SAN_REPORTER
#    include <atomic>
#    include <cstdlib>
static std::atomic<int> san_reported{0};
#    if defined(__APPLE__)
__attribute__((weak)) int san_weak_anchor;
#    endif
#  endif
extern "C" {

EXPORT NOSAN const char* __asan_default_options() {
  return "detect_stack_use_after_return=1:halt_on_error="
         _S(SAN_ASAN_HALT) MSVCE MAXE ":exitcode=1";
}
EXPORT NOSAN const char* __lsan_default_options() {
  return "print_suppressions=0:max_leaks=" _S(SAN_MAX_ERRORS) ":exitcode=1";
}
EXPORT NOSAN const char* __ubsan_default_options() {
  return "halt_on_error=" _S(SAN_UBSAN_HALT) ":print_stacktrace=1:exitcode=1";
}
EXPORT NOSAN const char* __tsan_default_options() {
  return "halt_on_error=" _S(SAN_TSAN_HALT) ":second_deadlock_stack=1:exitcode=1";
}
EXPORT NOSAN const char* __msan_default_options() {
  return "halt_on_error=1:exitcode=1";
}

#  if SAN_REPORTER
#    if SAN_EMIT_ASAN
EXPORT NOSAN void __asan_on_error() {
  san_reported.store(1, std::memory_order_relaxed);
}
#    endif
#    if SAN_EMIT_UBSAN
EXPORT NOSAN void __ubsan_on_report() {
  san_reported.store(1, std::memory_order_relaxed);
}
#    endif
#    if SAN_EMIT_TSAN
EXPORT NOSAN void __tsan_on_report(const char*, int, int*) {
  san_reported.store(1, std::memory_order_relaxed);
}
#    endif
EXPORT int san_hook_was_reported(void) {
  return san_reported.load(std::memory_order_relaxed);
}
#    if defined(_MSC_VER) && !defined(__clang__)
namespace {
struct _AtExit {
  _AtExit() { std::atexit([] {
    if (san_reported.load(std::memory_order_relaxed)) std::_Exit(1);
  }); }
} _atexit_instance;
}
#    else
USED __attribute__((destructor)) static void _fail_on_report() {
  if (san_reported.load(std::memory_order_relaxed)) std::_Exit(1);
}
#    endif
#  endif //REM: SAN_REPORTER
} //REM: extern "C"
#else
extern "C" void _san_disabled_anchor(void) {}
#endif

/**
EXAMPLE FOR CATCH2 V3:

#include <cstdio>
#include <catch2/catch_session.hpp>

#if defined(SAN_HAS_REPORTER)
extern "C" int san_hook_was_reported(void);
#endif

int main(int argc, char* argv[]) {
    Catch::Session s;
    if (int rc = s.applyCommandLine(argc, argv); rc) return rc;

    int rc = s.run();

#if defined(SAN_HAS_REPORTER)
    if (san_hook_was_reported()) {
        std::fprintf(stderr, "\n[Sanitizers] report(s) emitted; failing run.\n");
        return 1;
    }
#endif
    return rc;
}
*/
]==])

    target_sources(${TARGET} PRIVATE "${_hook}")
    set_source_files_properties("${_hook}" PROPERTIES
      GENERATED TRUE
      SKIP_PRECOMPILE_HEADERS ON
      SKIP_UNITY_BUILD_INCLUSION ON
      COMPILE_DEFINITIONS
      "SAN_ON=${_cfg};SAN_REPORTER=${_reporter_int};SAN_MAX_ERRORS=${${PREFIX}_SAN_MAX_ERRORS};SAN_ASAN_HALT=${_asan_halt};SAN_UBSAN_HALT=${_ubsan_halt};SAN_TSAN_HALT=${_tsan_halt};SAN_EMIT_ASAN=${_emit_asan};SAN_EMIT_UBSAN=${_emit_ubsan};SAN_EMIT_TSAN=${_emit_tsan}")

    if(_reporter)
      target_compile_definitions(${TARGET} PUBLIC
        "$<${_cfg}:SAN_HAS_REPORTER=1>")
    endif()

    if(APPLE)
      foreach(s asan lsan ubsan tsan msan)
        list(APPEND _lflags "-Wl,-u,___${s}_default_options")
      endforeach()

      if(_reporter)
        foreach(s ubsan tsan)
          list(APPEND _lflags "-Wl,-u,___${s}_on_report")
        endforeach()

        list(APPEND _lflags "-Wl,-u,___asan_on_error")
      endif()
    elseif(UNIX)
      list(APPEND _lflags "-Wl,--export-dynamic")

      foreach(s asan lsan ubsan tsan msan)
        list(APPEND _lflags "-Wl,-u,__${s}_default_options")
      endforeach()

      if(_reporter)
        foreach(s ubsan tsan)
          list(APPEND _lflags "-Wl,-u,__${s}_on_report")
        endforeach()

        list(APPEND _lflags "-Wl,-u,__asan_on_error")
      endif()
    endif()
  endif()

  # REM: ---- apply ----
  if(_cflags)
    target_compile_options(${TARGET} PRIVATE "$<${_cfg}:${_cflags}>")
  endif()

  if(_lflags)
    target_link_options(${TARGET} PRIVATE "$<${_cfg}:${_lflags}>")
  endif()

  # REM: On Windows + sanitizers, disable Catch2's SEH handler so ASan's
  # REM: exception handler is the one that sees access violations. Without
  # REM: this, Catch2 can swallow the SEH exception before ASan reports.
  if(WIN32 AND _active MATCHES "address")
    target_compile_definitions(${TARGET} PRIVATE CATCH_CONFIG_NO_WINDOWS_SEH)
  endif()

  set_target_properties(${TARGET} PROPERTIES
    SAN_FAIL_REGEX "ERROR: AddressSanitizer|ERROR: LeakSanitizer|WARNING: ThreadSanitizer|ERROR: MemorySanitizer|runtime error:")

  #[[ Don't forget at the test config; example Catch2 v3;

    if(TARGET ${project.TARGET_BASENAME}_app_test)
      enable_target_sanitizers(
        ${project.TARGET_BASENAME}_app_test ${project.TARGET_BASENAME_UP})
    endif()

    get_target_property(_san_regex
      ${project.TARGET_BASENAME}_app_test SAN_FAIL_REGEX)

    set(_san_fail_prop "")

    if(_san_regex)
      set(_san_fail_prop FAIL_REGULAR_EXPRESSION "${_san_regex}")
    endif()

    catch_discover_tests(
      ...
      PROPERTIES
      ${_san_fail_prop})

    unset(_san_regex)
    unset(_san_fail_prop)
  ]]
  message(STATUS
    "${TARGET}: sanitizers=[${_active}] recover=[${_rec}] "
    "inproc_report=${_reporter} configs=[${${PREFIX}_SAN_BUILD_TYPES}]")
endfunction()