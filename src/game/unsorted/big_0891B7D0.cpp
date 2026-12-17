// big functions batch 7: 0x0891B7D0 (2,752 bytes, 688 instructions; a0 = the driver state, a1 = the transform), written by hand from
// `tools.disasm`. Delay slots are read as "before the branch / call". The frame is 0x2E0 and the callees take addresses of its
// blocks, so every block is written where the original writes it. No names: none has evidence beyond the access shapes in the comments.
#include "decomp_registry.hpp"
#include "guest_call.hpp"
#include "gt/game/hot_common.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0891B7D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using Runtime = psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 and f0 the caller reads too (the original's 64-bit by-value struct returns land there).
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void store8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x0891B7D0 (a0 = the driver state, a1 = the transform): the per-frame orientation update. v0 = the last
// func_08B4A774's result.
//
// The frame is 0x2E0 and the callees take addresses of its blocks, so every block is written where the original writes
// it: the vectors at 0x3C..0xBC, the matrices at 0x1A0 / 0x1C0 / 0x200 / 0x240, the pointer pairs the by-value struct
// returns land in (0x00..0x30, 0x280/0x284), the quaternions at 0x148 and 0x158, and the small temporaries between.
void func_0891B7D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 world = ctx.gpr[5];
    GuestFrame frame(ctx, 0x2E0u);
    const u32 incoming = world + 0x50u;  // the incoming orientation
    const u32 local_s7 = self + 0x2Cu;
    const u32 local_s6 = self + 0x84u;
    const u32 local_s1 = self + 0xB0u;
    const u32 fp = world + 0x40u;  // the incoming position
    const auto slot = [&](u32 offset) { return frame.at(offset); };
    const auto load = [&](u32 offset) { return word(rt, slot(offset)); };
    const auto store = [&](u32 offset, u32 value) { put(rt, slot(offset), value); };
    const auto load_f = [&](u32 offset) { return float_at(rt, slot(offset)); };
    const auto store_f = [&](u32 offset, float value) { put_float(rt, slot(offset), value); };
    const auto world_f = [&](u32 offset) { return float_at(rt, world + offset); };

    // word(self + 8) is the object func_088D351C / func_088D2D10 ask through +0x61C; the original reads the field at
    // each of the three places, so it is read again there.
    call(rt, ctx, 0x0891A8F0u, {self, world, word(rt, self + 8u)});
    call(rt, ctx, 0x08B4E648u, {world});
    if (load8(rt, self + 0x28u) != 0u) {
        (void)call_full(rt, ctx, 0x08926384u, {local_s7}, {world_f(0x50u)});
        (void)call_full(rt, ctx, 0x08926384u, {self + 0x58u}, {world_f(0x54u)});
        (void)call_full(rt, ctx, 0x08926384u, {local_s6}, {world_f(0x58u)});
        put_float(rt, local_s1, world_f(0x50u));
        put_float(rt, local_s1 + 4u, world_f(0x54u));
        put_float(rt, local_s1 + 8u, world_f(0x58u));
        put_float(rt, local_s1 + 0xCu, world_f(0x5Cu));
        store8(rt, self + 0x28u, 0u);
    }

    // The transform's position as the fourth row of the matrix at 0x1C0.
    store(0x294u, world + 0x44u);
    store(0x290u, world + 0x48u);
    store_f(0x1F0u, world_f(0x40u));
    store_f(0x1F4u, world_f(0x44u));
    store_f(0x1F8u, world_f(0x48u));
    store_f(0x1FCu, 1.0f);
    store_f(0x1C0u, 1.0f);
    store(0x1D0u, 0u);
    store(0x1E0u, 0u);
    store(0x1C4u, 0u);
    store_f(0x1D4u, 1.0f);
    store(0x1E4u, 0u);
    store(0x1C8u, 0u);
    store(0x1D8u, 0u);
    store_f(0x1E8u, 1.0f);
    store(0x1CCu, 0u);
    store(0x1DCu, 0u);
    store(0x1ECu, 0u);
    call(rt, ctx, 0x08B4E9D4u, {world, slot(0x1C0u)});

    // Keep the three orientation angles within pi of the incoming ones (the pi and 2*pi constants are the asm's).
    constexpr float kPi = 3.14159274f;     // 0x40490FDB
    constexpr float kTwoPi = 6.28318548f;  // 0x40C90FDB
    for (s32 i = 0; i != 3; ++i) {
        const u32 at = local_s1 + static_cast<u32>(i) * 4u;
        const float target = float_at(rt, incoming + static_cast<u32>(i) * 4u);
        const float current = float_at(rt, at);
        const float distance = std::fabs(target - current);
        if (kPi < distance) put_float(rt, at, target < 0.0f ? current - kTwoPi : current + kTwoPi);
    }

    store_f(0x108u, float_at(rt, incoming));
    store_f(0x10Cu, float_at(rt, incoming + 4u));
    store_f(0x110u, float_at(rt, incoming + 8u));
    store_f(0x114u, float_at(rt, incoming + 0xCu));
    call(rt, ctx, 0x08B4A8D4u, {slot(0x108u), slot(0x108u), local_s1});
    store_f(0x118u, load_f(0x108u));
    store_f(0x11Cu, load_f(0x10Cu));
    store_f(0x120u, load_f(0x110u));
    store_f(0x124u, load_f(0x114u));
    (void)call_full(rt, ctx, 0x08B4A6A0u, {slot(0x118u), slot(0x108u)}, {float_at(rt, self + 0xC0u)});
    call(rt, ctx, 0x08B4A890u, {local_s1, local_s1, slot(0x118u)});

    const float first = call_full(rt, ctx, 0x08926784u, {local_s7}, {float_at(rt, incoming)}).f0;
    store_f(0x78u, float_at(rt, local_s1 + 4u));
    store_f(0x74u, first);
    const float second = call_full(rt, ctx, 0x08926784u, {local_s6}, {float_at(rt, incoming + 8u)}).f0;
    store_f(0x7Cu, second);
    (void)call_full(rt, ctx, 0x08B4F3B0u, {world}, {load_f(0x78u)});
    (void)call_full(rt, ctx, 0x08B4F2E4u, {world}, {load_f(0x74u)});
    (void)call_full(rt, ctx, 0x08B4F47Cu, {world}, {load_f(0x7Cu)});

    for (u32 at = 0x188u; at <= 0x19Cu; at += 4u) store(at, 0u);
    store8(rt, slot(0x1B4u), 0u);
    if (!(float_at(rt, self + 0x10u) == 0.0f)) {  // `c.eq.s` against zero on the object's own +0x10 (bc1t skips)
        store_f(0x3Cu, float_at(rt, self + 0x20u));
        store_f(0x40u, float_at(rt, self + 0x24u));
        call(rt, ctx, 0x0891B64Cu, {slot(0x68u), self, slot(0x3Cu)});
        store_f(0x80u, load_f(0x68u));
        store_f(0x84u, load_f(0x6Cu));
        store_f(0x88u, load_f(0x70u));
        store_f(0x34u, float_at(rt, self + 0x10u));
        store_f(0x38u, float_at(rt, self + 0xCu));
        call(rt, ctx, 0x0891B64Cu, {slot(0x5Cu), self, slot(0x34u)});
        store_f(0x8Cu, load_f(0x5Cu));
        store_f(0x90u, load_f(0x60u));
        store_f(0x94u, load_f(0x64u));
        call(rt, ctx, 0x088D351Cu, {slot(0x158u), word(rt, word(rt, self + 8u) + 0x61Cu), slot(0x80u), slot(0x8Cu)});
        store_f(0x188u, load_f(0x158u));
        store_f(0x18Cu, load_f(0x15Cu));
        store_f(0x190u, load_f(0x160u));
        store_f(0x194u, load_f(0x164u));
        store_f(0x198u, load_f(0x168u));
        store_f(0x19Cu, load_f(0x16Cu));
        store_f(0x1A0u, load_f(0x170u));
        store_f(0x1A4u, load_f(0x174u));
        store_f(0x1A8u, load_f(0x178u));
        store_f(0x1ACu, load_f(0x17Cu));
        store_f(0x1B0u, load_f(0x180u));
        store8(rt, slot(0x1B4u), load8(rt, slot(0x184u)));
        if (load8(rt, slot(0x184u)) == 1u) {
            store_f(0x50u, load_f(0x8Cu));
            store_f(0x54u, load_f(0x90u));
            store_f(0x58u, load_f(0x94u));
            call(rt, ctx, 0x08B4AA68u, {slot(0x50u), slot(0x50u), slot(0x1A0u)});
            store_f(0xA4u, load_f(0x50u));
            store_f(0xA8u, load_f(0x54u));
            store_f(0xACu, load_f(0x58u));
            call(rt, ctx, 0x08B4E648u, {slot(0x200u)});
            (void)call_full(rt, ctx, 0x08B4F47Cu, {slot(0x200u)}, {-load_f(0x7Cu)});
            (void)call_full(rt, ctx, 0x08B4F2E4u, {slot(0x200u)}, {-load_f(0x74u)});
            (void)call_full(rt, ctx, 0x08B4F3B0u, {slot(0x200u)}, {-load_f(0x78u)});
            // The matrix at 0x240: identity with the negated position in its fourth row.
            store_f(0x270u, -float_at(rt, fp));
            store_f(0x274u, -world_f(0x44u));
            store_f(0x278u, -world_f(0x48u));
            store_f(0x26Cu, 0.0f);
            store_f(0x240u, 1.0f);
            store(0x250u, 0u);
            store(0x260u, 0u);
            store(0x244u, 0u);
            store_f(0x254u, 1.0f);
            store(0x264u, 0u);
            store(0x248u, 0u);
            store(0x258u, 0u);
            store_f(0x268u, 1.0f);
            store(0x24Cu, 0u);
            store(0x25Cu, 0u);
            store_f(0x27Cu, 1.0f);
            call(rt, ctx, 0x08B4E9D4u, {slot(0x200u), slot(0x240u)});
            store_f(0x128u, load_f(0xA4u));
            store_f(0x12Cu, load_f(0xA8u));
            store_f(0x130u, load_f(0xACu));
            store_f(0x134u, 1.0f);
            call(rt, ctx, 0x08B4A774u, {slot(0x138u), slot(0x200u), slot(0x128u)});
        }
        // The matrix at 0x240 again, this time with the angle in its fourth row.
        store_f(0x270u, float_at(rt, self + 0x10u));
        store_f(0x26Cu, 0.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x274u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x278u, 0u);
        store_f(0x27Cu, 1.0f);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        call(rt, ctx, 0x08B4E9D4u, {world, slot(0x240u)});
        store(0x1F4u, 0xFFFFFFFFu);
        store(0x1F0u, 0u);
        store(0xF8u, 0u);
        store(0xFCu, 0u);
        store(0x100u, 0u);
        store_f(0x104u, 1.0f);
        call(rt, ctx, 0x08B4A774u, {fp, world, slot(0xF8u)});
        store_f(0x98u, float_at(rt, fp));
        store_f(0x9Cu, world_f(0x44u) + 100.0f);
        store_f(0xA0u, world_f(0x48u));
        if (call(rt, ctx, 0x088D2D10u, {word(rt, word(rt, self + 8u) + 0x61Cu), slot(0x1C0u), slot(0x98u)}) != 0u) {
            store_f(0xA4u, load_f(0x1C0u));
            store_f(0xA8u, load_f(0x1C4u));
            store_f(0xACu, load_f(0x1C8u));
            store_f(0x240u, load_f(0x1DCu));
            store_f(0x244u, load_f(0x1E0u));
            store_f(0x248u, load_f(0x1E4u));
            store_f(0x24Cu, load_f(0x1E8u));
            if (1.0f <= load_f(0x1E0u)) {
                store_f(0x148u, 0.0f);
                store_f(0x14Cu, 0.0f);
                store_f(0x150u, 0.0f);
                store_f(0x154u, 1.0f);
            } else {
                // The half-angle pair sqrt((1 - w) / 2), sqrt((w + 1) / 2) and the axis built from the matrix.
                const float low_half = std::sqrt(psp_mul(1.0f - load_f(0x1E0u), 0.5f));
                const float high_half = std::sqrt(psp_mul(load_f(0x1E0u) + 1.0f, 0.5f));
                store_f(0x44u, 0.0f);
                store_f(0x48u, 1.0f);
                store_f(0x4Cu, 0.0f);
                store(0x04u, slot(0x240u));
                const GuestResult by_value = call_full(rt, ctx, 0x08BDCC84u, {slot(0x44u), slot(0x04u)});
                store(0x28u, by_value.v1);
                store(0x284u, by_value.v1);
                store(0x24u, by_value.v0);
                store(0x280u, by_value.v0);  // the delay slot of the next call
                const GuestResult second_pair = call_full(rt, ctx, 0x08BDCC98u, {slot(0x24u)});
                store(0x08u, second_pair.v0);
                const GuestResult with_float = call_full(rt, ctx, 0x08BDCCA0u, {slot(0x08u)}, {low_half});
                store(0x30u, with_float.v1);
                store(0x280u, with_float.v0);
                store(0x284u, with_float.v1);
                store(0x2Cu, with_float.v0);
                const u32 pair_pointer = word(rt, with_float.v0);  // the pair above: 0x24, whose +4 holds 0x04
                const u32 matrix_pointer = word(rt, word(rt, pair_pointer + 4u));  // 0x04 holds the matrix at 0x240
                store_f(0xB0u, float_at(rt, matrix_pointer));
                store_f(0xB4u, float_at(rt, matrix_pointer + 4u));
                store_f(0xB8u, float_at(rt, matrix_pointer + 8u));
                call(rt, ctx, 0x08BAE2B0u, {slot(0xBCu), word(rt, pair_pointer), slot(0xB0u)});
                call(rt, ctx, 0x08BBBEF8u, {slot(0x138u), slot(0xBCu)});
                call(rt, ctx, 0x08BBBECCu, {slot(0x128u), slot(0x138u), slot(0x30u)});
                store_f(0x148u, load_f(0x128u));
                store_f(0x14Cu, load_f(0x12Cu));
                store_f(0x150u, load_f(0x130u));
                store_f(0x154u, high_half);
            }
            // Both half-angle paths land here.
            const float angle = psp_mul(float_at(rt, self + 0x1Cu), 0.5f);
            const GuestResult rotation = call_full(rt, ctx, 0x08B70F28u, {}, {angle});
            const GuestResult sine = call_full(rt, ctx, 0x08B65DE0u, {rotation.v0, rotation.v1});
            const float sin_half = call_full(rt, ctx, 0x08B71EC8u, {sine.v0, sine.v1}).f0;
            const GuestResult cosine = call_full(rt, ctx, 0x08B65CB4u, {rotation.v0, rotation.v1});
            const float cos_half = call_full(rt, ctx, 0x08B71EC8u, {cosine.v0, cosine.v1}).f0;
            store_f(0x20Cu, cos_half);
            store_f(0x204u, sin_half);
            store(0x208u, 0u);
            store_f(0x200u, 0.0f);
            const GuestResult axis = call_full(rt, ctx, 0x08BAC248u, {slot(0x148u), slot(0x200u)});
            const u32 a = axis.v0;
            const u32 b = axis.v1;
            const float a0 = float_at(rt, a), a1 = float_at(rt, a + 4u), a2 = float_at(rt, a + 8u),
                        a3 = float_at(rt, a + 0xCu);
            const float b0 = float_at(rt, b), b1 = float_at(rt, b + 4u), b2 = float_at(rt, b + 8u),
                        b3 = float_at(rt, b + 0xCu);
            // The quaternion product, in the original's operation order (store order: w, x, y, z).
            const float p_a0b2 = psp_mul(a0, b2);
            const float p_a0b0 = psp_mul(a0, b0);
            const float p_a2b1 = psp_mul(a2, b1);
            const float p_a1b0 = psp_mul(a1, b0);
            const float p_a1b2 = psp_mul(a1, b2);
            const float p_a3b3 = psp_mul(a3, b3);
            const float p_a2b0 = psp_mul(a2, b0);
            const float p_a0b1 = psp_mul(a0, b1);
            float x = p_a1b2 - p_a2b1;
            float w = p_a3b3 - p_a0b0;
            const float p_a0b3 = psp_mul(a0, b3);
            float z = p_a0b1 - p_a1b0;
            float y = p_a2b0 - p_a0b2;
            const float p_a1b1 = psp_mul(a1, b1);
            const float p_a1b3 = psp_mul(a1, b3);
            const float p_a2b3 = psp_mul(a2, b3);
            const float p_a3b0 = psp_mul(a3, b0);
            const float p_a3b1 = psp_mul(a3, b1);
            w = w - p_a1b1;
            z = z + p_a2b3;
            const float p_a2b2 = psp_mul(a2, b2);
            const float p_a3b2 = psp_mul(a3, b2);
            x = x + p_a0b3;
            y = y + p_a1b3;
            w = w - p_a2b2;
            z = z + p_a3b2;
            x = x + p_a3b0;
            y = y + p_a3b1;
            store_f(0x154u, w);
            put_float(rt, self + 0xD4u, x);
            put_float(rt, self + 0xD8u, y);
            put_float(rt, self + 0xDCu, z);
            put_float(rt, self + 0xE0u, w);
            store_f(0xB0u, -float_at(rt, self + 0xE4u));
            store_f(0xB4u, -float_at(rt, self + 0xE8u));
            store_f(0xB8u, -float_at(rt, self + 0xECu));
            store_f(0x148u, x);
            store_f(0x14Cu, y);
            store_f(0x150u, z);
            const GuestResult negated = call_full(rt, ctx, 0x08BAE278u, {slot(0x148u), slot(0xB0u)});
            call(rt, ctx, 0x08BAC284u, {slot(0xBCu), negated.v0, negated.v1});
            const GuestResult turned = call_full(rt, ctx, 0x08BDCCB8u, {slot(0xA4u), slot(0xBCu)});
            store(0x00u, slot(0x240u));
            call(rt, ctx, 0x08BAE2FCu, {slot(0x138u), turned.v0, turned.v1});
            // The pitch correction: world's height above the surface the matrix at 0x240 describes.
            store_f(0x128u, float_at(rt, load(0x00u)));
            store_f(0x12Cu, float_at(rt, load(0x00u) + 4u));
            store_f(0x130u, float_at(rt, load(0x00u) + 8u));
            const GuestResult slope = call_full(rt, ctx, 0x08BBBEC4u, {slot(0x138u), slot(0x128u)});
            const float numerator = slope.f0 + load_f(0x24Cu);
            const float height = load_f(0xA8u) - numerator / load_f(0x244u);
            put_float(rt, world + 0x3Cu, 1.0f);
            put_float(rt, world + 0x30u, load_f(0xA4u));
            put_float(rt, world + 0x38u, load_f(0xACu));
            put_float(rt, world + 0x34u, height);
            store_f(0xA8u, height);
        }
    }
    // The tail: the world transform, the orientation, and the angle of the final matrix.
    store(0xE8u, 0u);
    store(0xECu, 0u);
    store(0xF0u, 0u);
    store_f(0xF4u, 1.0f);
    call(rt, ctx, 0x08B4A774u, {fp, world, slot(0xE8u)});
    call(rt, ctx, 0x08916468u, {call(rt, ctx, 0x08916474u), fp});
    store_f(0xD8u, float_at(rt, self + 0xD4u));
    store_f(0xDCu, float_at(rt, self + 0xD8u));
    store_f(0xE0u, float_at(rt, self + 0xDCu));
    store_f(0xE4u, float_at(rt, self + 0xE0u));
    call(rt, ctx, 0x089163C4u, {call(rt, ctx, 0x08916474u), slot(0xD8u)});
    (void)call_full(rt, ctx, 0x089161DCu, {call(rt, ctx, 0x08916474u)},
                    {float_at(rt, self + 0xCu), float_at(rt, self + 0x10u)});
    put_float(rt, self + 0xC4u, float_at(rt, fp));
    put_float(rt, self + 0xC8u, world_f(0x44u));
    put_float(rt, self + 0xCCu, world_f(0x48u));
    put_float(rt, self + 0xD0u, 1.0f);
    ctx.gpr[2] = self + 0xC4u;  // `addiu v0, s3, 0xC4` (0x0891C14C): the callees below leave v0 alone, so it is the answer
    if (load8(rt, self + 0x29u) != 0u) {
        store_f(0x274u, 20.0f);  // 0x41A0
        store_f(0x27Cu, 1.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x270u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x278u, 0u);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        store(0x26Cu, 0u);
        call(rt, ctx, 0x08B4E9D4u, {world, slot(0x240u)});
        (void)call_full(rt, ctx, 0x08B4F2E4u, {world}, {-1.57079637f});  // 0xBFC90FDB
    } else {
        store_f(0x274u, float_at(rt, self + 0x14u));
        store_f(0x278u, float_at(rt, self + 0x18u));
        store_f(0x27Cu, 1.0f);
        store_f(0x240u, 1.0f);
        store(0x250u, 0u);
        store(0x260u, 0u);
        store(0x270u, 0u);
        store(0x244u, 0u);
        store_f(0x254u, 1.0f);
        store(0x264u, 0u);
        store(0x248u, 0u);
        store(0x258u, 0u);
        store_f(0x268u, 1.0f);
        store(0x24Cu, 0u);
        store(0x25Cu, 0u);
        store(0x26Cu, 0u);
        call(rt, ctx, 0x08B4E9D4u, {world, slot(0x240u)});
    }
    store(0xC8u, 0u);
    store(0xCCu, 0u);
    store(0xD0u, 0u);
    store_f(0xD4u, 1.0f);
    call(rt, ctx, 0x08B4A774u, {fp, world, slot(0xC8u)});
}


} // namespace
} // namespace big_0891B7D0
} // namespace gt::game

#define BIG0891B7D0(address, name, kind) GT_DECOMP(address, gt::game::big_0891B7D0::name, gt::ReturnKind::kind)
BIG0891B7D0(0x0891B7D0u, func_0891B7D0, Word);
