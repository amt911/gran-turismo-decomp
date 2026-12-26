// 0x089E583C (a0 = object, a1 = the record index): finds the object's child for the index (the cached one at
// +0x190 when its index at +0x19C is the same, else the child of the record 0x089E5814 gives, else the
// fallback at +0x15C; none gives 0) and moves it with the record's four floats (+0x10..+0x1C): when the
// flag word +0x150 has bit 3 and the float at +0x164 is positive, the stretch is the quotient of 0x089E4E3C
// and 0x089E4E28 and the offset is the result of 0x089E56D4 times the float at +0x140 plus the sum of the
// halfwords at +0x120 and +0x122 (else 1.0 and 0.0). The child gets the placed floats through 0x0896A9C4,
// bit 14 of its word +0xE0 is set from record flags (bits 16 and 17 both set) and 0x089687D8 / 0x08968850 take the
// record's flag bits 19 and 20. v0 = the child.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089E583C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kStretch = 0x089E4E3Cu;
constexpr u32 kBase = 0x089E4E28u;
constexpr u32 kPhase = 0x089E56D4u;
constexpr u32 kRecordOf = 0x089E5814u;   // (object, index) -> record
constexpr u32 kPlace = 0x0896A9C4u;      // (child, &x, &y, &z, &w)
constexpr u32 kSetFlagA = 0x089687D8u;
constexpr u32 kSetFlagB = 0x08968850u;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 half_at(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

} // namespace
} // namespace big_089E583C
} // namespace gt::game

