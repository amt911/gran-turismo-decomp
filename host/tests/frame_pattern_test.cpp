// A build with GT_FRAME_PATTERN: every byte of a new frame is the one the environment says (CMakeLists.txt runs this with two of them).
#include <cstdio>
#include <cstdlib>

#include "gt/locals.hpp"

namespace {

int wrong_bytes(unsigned expected) {
    GT_FRAME(0x20u);
    GT_LOCAL(gt::u32, first, 0u);
    GT_LOCAL(gt::u8, last, 0x1Fu);
    const bool good = first == expected * 0x01010101u && last == expected;
    first = 1u;  // so that a second frame in the same place cannot be right by chance
    last = 1u;
    return good ? 0 : 1;
}

} // namespace

int main(int, char **argv) {
    const unsigned expected = static_cast<unsigned>(std::strtoul(argv[1], nullptr, 0));
    if (wrong_bytes(expected) != 0 || wrong_bytes(expected) != 0) {
        std::fprintf(stderr, "a new frame is not filled with %#x\n", expected);
        return 1;
    }
    std::puts("frame_pattern tests passed");
}
