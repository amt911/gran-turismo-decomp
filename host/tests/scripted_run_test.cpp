// Unit tests for host/scripted_run.hpp: which runs keep the guest on logical time (never skip vblanks the host was too
// slow for). A gate route is passed as GT_PAD_FILE since the pad route recorder (#1333); counting only GT_PAD made every
// gate route skip vblanks under load again, and dealer timed out in most verdicts (2026-12-01). Plain executable, CTest.
#include "scripted_run.hpp"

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
    check(gt::keeps_logical_time("3300:START", nullptr, nullptr, nullptr), "a GT_PAD script keeps logical time");
    check(gt::keeps_logical_time(nullptr, "config/pad_routes/dealer.pad", nullptr, nullptr),
          "a GT_PAD_FILE route keeps logical time");
    check(gt::keeps_logical_time(nullptr, nullptr, "recordings/x.rec", nullptr),
          "a GT_PAD_RECORD session keeps logical time (its replay does, so the vblanks must match)");
    check(!gt::keeps_logical_time(nullptr, nullptr, nullptr, nullptr), "a player without a script follows the wall clock");
    check(!gt::keeps_logical_time(nullptr, "config/pad_routes/dealer.pad", nullptr, "1"),
          "GT_PAD_SKIP_VBLANKS turns it off");
    check(!gt::keeps_logical_time("", "", "", nullptr), "empty values count as unset");
    return failures == 0 ? 0 : 1;
}
