// Allegrex float-to-integer conversion. A plain static_cast is undefined outside the range of int, and x86 answers 0x80000000 there
// whatever the sign; the Allegrex saturates on both sides, and a NaN gives the largest value.
#pragma once

#include <cstdint>

namespace gt {

// trunc.w.s
inline std::int32_t trunc_word(float value) {
    if (value <= -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;  // too large, or a NaN
    return static_cast<std::int32_t>(value);
}

} // namespace gt
