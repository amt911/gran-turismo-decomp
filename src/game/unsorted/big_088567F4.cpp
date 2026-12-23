// Big function 0x088567F4 (a0 = the result holder, a1 = the cell the lookup 0x088547C4 resolves, a2 = a count, a3 = a
// pointer to the cell of a value object): formats a number the way the unit system shows it and hands the text back
// as an Adhoc string through the holder (0x08A6D2D4, 0x08A5BAD8, 0x08A5B9EC).
//   * 0x088547C4(out, a1) resolves the object behind the cell; its word +0x14 is the car's record, from which
//     0x088A5A48 reads a float (frame +0x10) and a halfword (frame +0x14);
//   * with a2 > 0 the value object at *a3 is asked through its virtual slot 0x3C: a non-zero answer formats
//     "%d" + unit with the power-display conversion (0x08B48F04) of the float and the unit of 0x08B48C30, and
//     the other branch also takes the halfword and 0x08B48CFC: format 0x08C9E520 with six values;
//     a2 <= 0 or a zero answer formats with 0x08C9E518 (value and unit only);
//   * the text (a 0x80-byte buffer on the frame) becomes a std::string (0x08B85EB8), a string object for the
//     holder, and the std::string is released (the copy-on-write rep 0x08D74FD0 is the shared empty one).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088567F4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kUnitSystem = 0x08D6950Cu;
constexpr u32 kEmptyStringRep = 0x08D74FD0u;

// Allegrex `trunc.w.s`: NaN and values at or above 2^31 give 0x7FFFFFFF, at or below -2^31 give 0x80000000.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// A guest `jal` with its argument registers set as the original sets them; v0 / v1 / f0 and $a1 are the callee's after.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}

} // namespace
} // namespace big_088567F4
} // namespace gt::game

