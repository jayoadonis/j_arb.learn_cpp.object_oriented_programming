// // REM: On Windows, Catch2's SEH handler conflicts with ASan's SEH-based
// // REM: access-violation detection. Disable Catch2's SEH so ASan's handler
// // REM: runs first. Must be defined before any Catch2 header is included.
// #if defined(_WIN32)
// #  define CATCH_CONFIG_NO_WINDOWS_SEH
// #endif

#include <catch2/catch_test_macros.hpp>

#include <climits>
#include <iostream>

TEST_CASE("TEST SANITIZER", "[.unit]")
{
  // REM: UBSan: uninitialized bool.
  // REM: volatile is not strictly required here (UBSan instruments the load
  // REM: of the bool at the point of the condition), but it is added for
  // REM: consistency with the other cases below.
  volatile bool flag;
  if (flag) { // UBSan: load of value which is not a valid bool
    // std::cout << ">>>> " << std::boolalpha << flag << "\n";
  }

  // REM: UBSan: signed integer overflow.
  // REM: volatile prevents the compiler from eliminating the arithmetic.
  int max_val = INT_MAX;
  volatile int overflow = max_val + 1;
  (void)overflow;

  // REM: ASan: use-after-free.
  // REM: volatile forces the load of `*ptr` to actually happen so ASan's
  // REM: instrumentation of the load runs. Without volatile, at -O1 the
  // REM: compiler is allowed to eliminate the unused load entirely
  // REM: (dead-load elimination), and ASan never sees the access.
  int* ptr = new int{101};
  delete ptr;
  volatile int x = *ptr;
  (void)x;

  // REM: UBSan / ASan: out-of-bounds array access.
  // REM: volatile forces the load of arr[5] to happen. Without it, at -O1
  // REM: the compiler can treat the access as UB and eliminate the load.
  int arr[3] = { 10, 20, 30 };
  volatile int val = arr[5];
  (void)val;
}