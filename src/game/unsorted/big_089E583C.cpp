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

void func_089E583C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    float stretch = 1.0f;
    float offset = 0.0f;
    if ((word(rt, self + 0x150u) & 8u) != 0u && 0.0f < float_at(rt, self + 0x164u)) {
        const s32 total = half_at(rt, self + 0x120u) + half_at(rt, self + 0x122u);
        stretch = call_float(rt, ctx, kStretch, {self});
        stretch = stretch / call_float(rt, ctx, kBase, {self});
        const float phase = call_float(rt, ctx, kPhase, {self});
        offset = psp_mul(phase, float_at(rt, self + 0x140u)) + static_cast<float>(total);
    }
    u32 child = word(rt, self + 0x190u);
    if (child == 0u || index != word(rt, self + 0x19Cu)) {
        child = word(rt, call(rt, ctx, kRecordOf, {self, index}) + 0xCu);
        if (child == 0u) {
            child = word(rt, self + 0x15Cu);
            if (child == 0u) {
                ctx.gpr[2] = 0u;
                return;
            }
        }
    }
    u32 record = call(rt, ctx, kRecordOf, {self, index});
    const float x = float_at(rt, record + 0x10u);
    const float y = float_at(rt, record + 0x14u);
    const float z = float_at(rt, record + 0x18u);
    const float w = float_at(rt, record + 0x1Cu);
    put_float(rt, frame.at(0xCu), offset + psp_mul(stretch, x - offset));
    put_float(rt, frame.at(8u), psp_mul(stretch, y) + 0.0f);
    put_float(rt, frame.at(4u), psp_mul(stretch, z));
    put_float(rt, frame.at(0u), psp_mul(stretch, w));
    call(rt, ctx, kPlace, {child, frame.at(0xCu), frame.at(8u), frame.at(4u), frame.at(0u)});
    const u32 flags = word(rt, call(rt, ctx, kRecordOf, {self, index}) + 0x20u);
    const u32 locked = ((flags & 0x10000u) != 0u && (flags & 0x20000u) != 0u) ? 1u : 0u;
    put(rt, child + 0xE0u, (word(rt, child + 0xE0u) & ~(1u << 14)) | (locked << 14));
    record = call(rt, ctx, kRecordOf, {self, index});
    call(rt, ctx, kSetFlagA, {child, (word(rt, record + 0x20u) >> 19) & 1u});
    record = call(rt, ctx, kRecordOf, {self, index});
    call(rt, ctx, kSetFlagB, {child, (word(rt, record + 0x20u) >> 20) & 1u});
    ctx.gpr[2] = child;
}

} // namespace
} // namespace big_089E583C
} // namespace gt::game

GT_DECOMP(0x089E583Cu, gt::game::big_089E583C::func_089E583C, gt::ReturnKind::Word);
