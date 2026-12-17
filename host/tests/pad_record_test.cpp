// Unit tests for the pad recorder's writer (host/pad_record.hpp): the recording format the converter reads
// (tools/pad_record.py). Plain executable, run by CTest.
#include "pad_record.hpp"

#include <cstdio>
#include <sstream>
#include <string>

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
    std::ostringstream out;
    {
        gt::PadRecorder recorder(out, "git=x save=none clock=1700000000 decomp=off");
        recorder.pad(10, 0x0u, 128u, 128u);
        recorder.pad(11, 0x0u, 128u, 128u);  // unchanged: no line
        recorder.pad(12, 0x0u, 128u, 128u);
        recorder.pad(13, 0x4000u, 128u, 128u);  // CROSS down
        recorder.seek(50, 0x1fa48900ull);
        recorder.pad(60, 0x4000u, 200u, 64u);  // the stick moved
    }
    const std::string text = out.str();
    check(text.rfind("# gt-pad-record 1 git=x save=none clock=1700000000 decomp=off\n", 0) == 0, "the header is the first line");
    check(text.find("P 10 00000000 128 128\n") != std::string::npos, "the first pad state is written");
    check(text.find("P 11 ") == std::string::npos && text.find("P 12 ") == std::string::npos, "unchanged states are not");
    check(text.find("P 13 00004000 128 128\n") != std::string::npos, "a button change is written");
    check(text.find("S 50 0x1fa48900\n") != std::string::npos, "a seek is written with its vblank");
    check(text.find("P 60 00004000 200 64\n") != std::string::npos, "an analog change is written");
    std::size_t headers = 0, at = 0;
    while ((at = text.find("# gt-pad-record", at)) != std::string::npos) { ++headers; ++at; }
    check(headers == 1u, "the header is written once");
    return failures == 0 ? 0 : 1;
}
