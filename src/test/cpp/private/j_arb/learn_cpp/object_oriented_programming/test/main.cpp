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