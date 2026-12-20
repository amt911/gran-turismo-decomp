// Big function 0x088CA2BC (a0 = the sweep object, a1 = the query kind, a2/a3 = a 64-bit value the function hands back
// when nothing replaces it, f12 = the radius, f13 = a float kept in the query, t0 = the float[3] receiving the hit
// point, t1 = the float[3] receiving the normal or null). Returns the 64-bit value in v0/v1.
//
// The query block on the frame: +0x38 = 3, +0x3C = 2 when the kind is 4 (else 0), +0x40 = the answer of the world
// object's (word +0xC) virtual 0x24 for the kind when its virtual 0x18 says so (else 6), +0x44 = 0, +0x48 = f13, +0x4C = 0.
// The world object's virtual 0x1C names the helper whose virtual 8 fills the block's results (+0x50..+0x6C: two words,
// a 3-float point at +0x60 with its y read at +0x64, negated). The hit record at the frame's base (0x089545BC clears it;
// +0 / +8 the point's x and negated y... as stored) goes to the listener at +0x14 (virtual 0x18); its byte at +0x2C
// says the listener answered "no hit": then the stored point's +4 is the record's +0xC and the normal (record +0x18..0x20)
// is normalised through 0x08B4A744 / 0x08B4A6A0. A set byte tries the next of three candidate values (a2/a3, the words
// at +0x58/+0x5C, the words at +0x50/+0x54) up to three times and finally stores y = f23 with the normal (0, 1, 0).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_088CA2BC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kHitRecordInit = 0x089545BCu;
constexpr u32 kVectorLengthSquared = 0x08B4A744u;
constexpr u32 kVectorScale = 0x08B4A6A0u;
constexpr u32 kOne = 0x3F800000u;

u32 sign_flip(u32 bits) { return bits ^ 0x80000000u; }
// The PSP's FPU answers its default NaN where the host's has the sign bit set.
float psp_float(float value) { return std::isnan(value) ? std::bit_cast<float>(0x7FC00000u) : value; }

} // namespace

void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 kind = ctx.gpr[5];
    u32 low = ctx.gpr[6];
    u32 high = ctx.gpr[7];
    const u32 radius_bits = std::bit_cast<u32>(ctx.fpr[12]);
    const u32 extra_bits = std::bit_cast<u32>(ctx.fpr[13]);
    const u32 point_out = ctx.gpr[8];
    const u32 normal_out = ctx.gpr[9];
    GuestFrame frame(ctx, 0xE0u);
    const auto sp = [&](u32 offset) { return frame.at(offset); };

    const u32 world = word(rt, self + 0xCu);
    put(rt, sp(0x38u), 3u);
    put(rt, sp(0x3Cu), kind == 4u ? 2u : 0u);
    if (call_indirect(rt, ctx, word(rt, word(rt, world) + 0x18u), {world}) != 0u) {
        const u32 object = word(rt, self + 0xCu);
        put(rt, sp(0x40u), call_indirect(rt, ctx, word(rt, word(rt, object) + 0x24u), {object, kind}));
    } else {
        put(rt, sp(0x40u), 6u);
    }
    const u32 world2 = word(rt, self + 0xCu);
    put(rt, sp(0x48u), extra_bits);
    put(rt, sp(0x44u), 0u);
    put(rt, sp(0x4Cu), 0u);
    const u32 helper = call_indirect(rt, ctx, word(rt, word(rt, world2) + 0x1Cu), {world2});
    (void)call_indirect(rt, ctx, word(rt, word(rt, helper) + 0x8u), {helper, word(rt, self + 0xCu), sp(0x38u)});

    const u32 y_bits = sign_flip(word(rt, sp(0x64u)));
    const u32 x_bits = word(rt, sp(0x60u));
    const u32 z_bits = word(rt, sp(0x68u));
    const u32 first_low = word(rt, sp(0x50u));
    const u32 first_high = word(rt, sp(0x54u));
    const u32 second_low = word(rt, sp(0x58u));
    const u32 second_high = word(rt, sp(0x5Cu));
    put(rt, sp(0x90u), first_low);
    put(rt, sp(0x94u), first_high);
    (void)call_guest(rt, ctx, kHitRecordInit, {sp(0u)});
    rt.memory().store8(sp(0x2Cu), 1u);
    put(rt, sp(0x4u), radius_bits);
    put(rt, point_out + 0u, x_bits);
    put(rt, point_out + 8u, y_bits);
    put(rt, sp(0x0u), x_bits);
    put(rt, sp(0x8u), y_bits);

    u32 attempt = 0u;
    for (;;) {
        // The candidate value of this attempt.
        if (attempt == 1u) {
            put(rt, sp(0x30u), second_low);
            put(rt, sp(0x34u), second_high);
        } else if (attempt == 2u) {
            put(rt, sp(0x30u), word(rt, sp(0x90u)));
            put(rt, sp(0x34u), word(rt, sp(0x94u)));
        } else {
            put(rt, sp(0x30u), low);
            put(rt, sp(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) (void)call_indirect(rt, ctx, word(rt, word(rt, listener) + 0x18u), {listener, sp(0u)});
        const u32 flag = rt.memory().load8(sp(0x2Cu));
        if (flag == 0u) {
            const u32 reflect_y = word(rt, sp(0xCu));
            low = word(rt, sp(0x30u));
            high = word(rt, sp(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                put(rt, sp(0x3Cu), word(rt, sp(0x1Cu)));
                put(rt, sp(0x38u), word(rt, sp(0x18u)));
                put(rt, sp(0x40u), word(rt, sp(0x20u)));
                put(rt, sp(0x44u), 0u);
                const float squared = call_guest(rt, ctx, kVectorLengthSquared, {sp(0x38u)}, {}).f0;
                const float scale = psp_float(1.0f / psp_float(std::sqrt(squared)));
                (void)call_guest(rt, ctx, kVectorScale, {sp(0x38u)}, {scale});
                put(rt, normal_out + 4u, word(rt, sp(0x3Cu)));
                put(rt, normal_out + 0u, word(rt, sp(0x38u)));
                put(rt, normal_out + 8u, word(rt, sp(0x40u)));
            }
            break;
        }
        ++attempt;
        if (attempt < 3u) continue;
        put(rt, point_out + 4u, z_bits);
        if (normal_out != 0u) {
            put(rt, normal_out + 4u, kOne);
            put(rt, normal_out + 8u, 0u);
            put(rt, normal_out + 0u, 0u);
        }
        break;
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

} // namespace big_088CA2BC
} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::big_088CA2BC::func_088CA2BC, gt::ReturnKind::DoubleWord);
