// 0x08AD45F4 (a0 = object, a1 and a2 = the two words the tail virtual gets after a0): resets the object
// and starts a turn-in animation. Zeroes the twelve words at +0, +0x10 and +0x20 and the quads at +0x40 and
// +0x50, clears +0x30; +0x34/+0x38 take the two floats the table record at +0x9C + 0x10 * byte(+0x85) gives
// (an angle in turns through a small-angle series, then one minus it times the record's +0xC); 0x08AD7334
// fills the three floats at sp (a unit vector) and 0x08AD791C scales them with the record's +4 and +0xC.
// The two rotation columns go out as VFPU columns: C000 = (sp[0], sp[4], sp[8], 0) at +0x70 and C010 =
// -(sp[0xC], sp[0x10], 0, 0) at +0x60 (the negation flips the sign bits, also of the zeros). +0x80 takes the
// vtable entry the call goes through (table 0x08C907F8, index (mode) 0, 4, 8 or 12 from the byte at +0x84 and
// the record's +0xC). v0 = the virtual's result. The compiler's VFPU scratch C400 is saved and restored.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace big_08AD45F4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kUnitVector = 0x08AD7334u;   // (out *): {1.0f, 0, 0, 0, 0}
constexpr u32 kScaleVector = 0x08AD791Cu;  // (out *, f12, f13, f14)
constexpr u32 kAnimationTable = 0x08C907F8u;

} // namespace
} // namespace big_08AD45F4
} // namespace gt::game

