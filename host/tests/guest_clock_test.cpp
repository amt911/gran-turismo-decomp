// Unit tests for the guest wall clock (host/guest_clock.hpp): GT_FIXED_CLOCK makes it a fixed start plus the emulated
// time, so a recorded route replays the same at any hour. Plain executable, run by CTest.
#include "guest_clock.hpp"

#include <cstdio>

namespace {
int failures = 0;
void check(bool condition, const char *what) {
    if (!condition) {
        std::fprintf(stderr, "FAIL: %s\n", what);
        ++failures;
    }
}
}  // namespace

int main() {
    check(gt::guest_unix_microseconds(1700000000ull, 2500000ull, 9ull) == 1700000002500000ull,
          "a fixed clock is the fixed start plus the virtual time");
    check(gt::guest_unix_microseconds(std::nullopt, 2500000ull, 9ull) == 9ull, "without a fixed clock it is the host's");
    return failures == 0 ? 0 : 1;
}
