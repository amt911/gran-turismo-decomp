// The byte that a build with -DGT_FRAME_PATTERN=ON fills each function's local variables with, chosen when the program starts:
// `GT_FRAME_PATTERN=0xA5 build-pattern/gt_native ...`. Two runs with different bytes that do not leave the same show a function that reads a
// variable before it writes it (include/gt/locals.hpp).
#pragma once

#include <cstdlib>

namespace gt {

inline const int frame_pattern = [] {
    const char *byte = std::getenv("GT_FRAME_PATTERN");
    return byte != nullptr ? static_cast<int>(std::strtol(byte, nullptr, 0)) : 0;
}();

} // namespace gt
