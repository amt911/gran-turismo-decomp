// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DF790_r2299 {

using namespace gt::game::structured;

namespace {

// The FPU operations with the asm's operand order: a NaN operand comes back quieted, the first operand's first.
static bool nan_operand_r2299(float a, float b, float &out) {
    if (a != a) { out = float_of(bits_of(a) | 0x00400000u); return true; }
    if (b != b) { out = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
static float fadd_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a + b; }
static float fsub_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a - b; }
static float fdiv_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a / b; }
static float fmul_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : psp_mul(a, b); }

} // namespace

// Resets self's state: clears its flags, stores 0x088D5DF8(self + 4) at +0x59C, fills the -1 tables, calls
// 0x088DC1B8(self, 3), resets the object at +0x130 and each entry from 0x088D9F80, then ends with
// memset(*(self + 0x644), 0, 0x340) as a tail call.
void func_088DF790(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 sub = self + 4u;
    {
    GuestFrame frame(ctx, 0x30u);
    put8(rt, self + 0x5BDu, 0u);
    put(rt, self + 0xC4u, 0u);
    put8(rt, self + 0x5BEu, 0u);
    put8(rt, self + 0x5BFu, 0u);
    put(rt, self + 0x5C4u, 0u);
    const u32 created = call(rt, ctx, 0x088D5DF8u, {sub});
    put(rt, self + 0x59Cu, created);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xA0u, 0x1Eu);
    put8(rt, self + 0x27u, 1u);
    put(rt, self + 0x5A0u, 0u);
    put8(rt, self + 0x5C0u, 0u);
    put(rt, self + 0x5A4u, 0u);
    put(rt, self + 0x5A8u, 0u);
    put(rt, self + 0x5ACu, 0u);
    put8(rt, self + 0x1Cu, 0u);
    put8(rt, self + 0x1Du, 0u);
    put8(rt, self + 0x22u, 0u);
    put8(rt, self + 0x23u, 0u);
    put(rt, self + 0x98u, 0u);
    put8(rt, self + 0x5C1u, 0u);
    put8(rt, self + 0x5BAu, 0u);
    put(rt, self + 0x144u, 0u);
    put8(rt, self + 0x1Fu, 0u);
    put8(rt, self + 0x5B9u, 0u);
    put8(rt, self + 0x5B6u, 0u);
    put8(rt, self + 0x5BBu, 0u);
    put(rt, self + 0x5B0u, 0u);
    put8(rt, self + 0x24u, 1u);
    put8(rt, self + 0x25u, 1u);
    put8(rt, self + 0x28u, 0u);
    for (u32 index = 0u; index < 4u; ++index) {
        put(rt, word(rt, self + 0x77Cu) + index * 0x38u + 0x20u, 0xFFFFFFFFu);
        put(rt, word(rt, self + 0x780u) + index * 8u, 0xFFFFFFFFu);
    }
    call(rt, ctx, 0x088DC1B8u, {self, 3u, 0xFFFFFFFFu, 0xE0u});

    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);
    put8(rt, self + 0x44u, 0u);
    put8(rt, self + 0x45u, 0u);
    put8(rt, self + 0x50u, 0u);
    call(rt, ctx, 0x088D1F30u, {word(rt, self + 0x618u)});

    const auto table = [&] { return word(rt, self + 0x130u); };  // re-read: the stores may change it
    const u32 first = table();
    put(rt, first + 0x2Cu, 0u);
    put(rt, first + 0x28u, 0u);
    const u32 second = table();
    put(rt, second + 0x3Cu, 0u);
    put(rt, second + 0x38u, 0u);
    const u32 third = table();
    put(rt, third + 0x44u, 0u);
    put(rt, third + 0x40u, 0u);
    put16(rt, table() + 0x8u, 1u);
    put16(rt, table() + 0xAu, 5u);
    const u32 fourth = table();
    put(rt, fourth + 0x48u, 0u);
    put(rt, fourth + 0x4Cu, 0u);
    put(rt, table() + 0x14u, 0u);
    put8(rt, table() + 0xFu, 0u);
    put8(rt, table() + 0x18u, 0u);
    put8(rt, table() + 0x19u, 0u);

    const u32 holder = word(rt, self + 0x130u);
    const u64 made = call_wide(rt, ctx, 0x088D5E80u, {sub, holder, 0u, 0u});
    put(rt, holder + 0x20u, static_cast<u32>(made));
    put(rt, holder + 0x24u, static_cast<u32>(made >> 32));
    put8(rt, self + 0x624u, 0u);
    call(rt, ctx, 0x088DE24Cu, {self, 1u, 0u});

    u32 offset = 0u;
    s32 count = signed_of(call(rt, ctx, 0x088D9F80u, {self}));
    for (u32 index = 0u; signed_of(index) < count; ++index) {
        const u32 entry = word(rt, self + 0xC0u) + offset;
        call(rt, ctx, 0x088E8184u, {entry});
        put(rt, entry + 0x2D0u, 0u);
        put(rt, entry + 0x2D4u, 0u);
        put8(rt, entry + 0x2B4u, 1u);
        give_pair(ctx, 0u, 0u);  // the zero pair just stored is still in the result registers
        call(rt, ctx, 0x088E8CC0u, {entry});
        const u32 slot = self + index * 8u;
        const u32 state = word(rt, self + 0x130u);  // read before the slot is cleared
        put(rt, slot + 0x50u, 0u);
        put(rt, slot + 0x54u, 0u);
        put8(rt, state + index + 0x50u, 0xFFu);
        put8(rt, word(rt, self + 0x130u) + index + 0x54u, index);
        put8(rt, word(rt, self + 0x130u) + index + 0x58u, 0u);
        put(rt, word(rt, self + 0x12Cu) + index * 4u, 0xFFFFFFFFu);
        offset += 0x2F8u;
        count = signed_of(call(rt, ctx, 0x088D9F80u, {self, 0u}));
    }

    if (word(rt, self + 0x14Cu) != 0u) call(rt, ctx, 0x088F89ACu, {word(rt, self + 0x14Cu)});
    call(rt, ctx, 0x088D9BBCu, {self, 0u, 0u});
    put(rt, self + 0x638u, 0u);
    }
    tail_call(ctx, 0x08B36018u, {word(rt, self + 0x644u), 0u, 0x340u});
}

// self = object, value = a1: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4; then
// tail-calls 0x088F9E38(word at +0x5D4, value) with that word also in v0.
void func_088E0B78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 member = self + 0x5E8u;
    u32 target = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        // The caller's s2, s1, s0 and ra: the callees find them in the dead stack.
        const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        if (word(rt, self + 0x5D0u) == 0u || word(rt, self + 0x5D4u) == 0u) {
            call(rt, ctx, 0x08B344E0u, {member});
            call(rt, ctx, 0x08B3457Cu, {member});
        }
        target = word(rt, self + 0x5D4u);
    }
    give(ctx, target);
    tail_call(ctx, 0x088F9E38u, {target, value});
}

// Evaluates a quadratic Bezier at t: a0 is the 3-float output, a1 / a2 the control-point triples, a3 the index used
// for the two control points the parameter is compared against and f12 the parameter. f0..f2 and f12 are left as the asm leaves them.
void func_088FB274(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 index = argument(ctx, 3) << 2;
    give(ctx, index + first);
    const float at_first = float_at(rt, index + first);
    const float at_second = float_at(rt, index + second);
    const float t = fdiv_r2299(fsub_r2299(float_argument(ctx, 0), at_first), at_second);
    for (u32 offset = 0u; offset < 12u; offset += 4u) {
        const float slope = float_at(rt, second + offset);
        const float base = float_at(rt, first + offset);
        put_float(rt, out + offset, fadd_r2299(base, fmul_r2299(t, slope)));
    }
}

// Three parameters of entry a1 of the byte tables at a0 + 0x1C8..0x1E4: *a3 = 5 * byte +0x1C8 thousandths (10 when 0),
// times the percentage byte +0x1E4 when neither 0 nor 100; *t0 = *a3 * byte +0x1CC * 0.05, less half the signed byte
// +0x1E2 in units of 0.0254 when not 0 (bounded so the sum keeps 0.0254, result at least 0.0127); *a2, returned, =
// byte +0x1CA * 0.0254 * 0.05 plus *t0 before that adjustment.
void func_089514A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = argument(ctx, 1) + argument(ctx, 0);
    const u32 total_out = argument(ctx, 2);
    const u32 base_out = argument(ctx, 3);
    const u32 part_out = argument(ctx, 4);
    const float inch = 0.0254f;
    const float twentieth = 0.05f;
    const u32 steps = u8_at(rt, entry + 0x1C8u) * 5u;
    const float units = steps == 0u ? 10.0f : static_cast<float>(signed_of(steps));
    const float base = units * 0.001f;
    const float width = static_cast<float>(u8_at(rt, entry + 0x1CCu));  // both bytes are read before the first store
    const float extra = static_cast<float>(u8_at(rt, entry + 0x1CAu)) * inch * twentieth;
    put_float(rt, base_out, base);
    const float part = base * width * twentieth;
    put_float(rt, part_out, part);
    put_float(rt, total_out, extra + part);
    const s32 shift = s8_at(rt, entry + 0x1E2u);
    if (shift != 0) {
        float half = static_cast<float>(shift) * inch * 0.5f;
        if (extra + half < inch) half = inch - extra;
        const float floor_value = 0.0127f;
        const float adjusted = float_at(rt, part_out) - half;
        put_float(rt, part_out, adjusted < floor_value ? floor_value : adjusted);
    }
    const u32 percent = u8_at(rt, entry + 0x1E4u);
    if (percent != 0u && percent != 100u)
        put_float(rt, base_out, float_at(rt, base_out) * (static_cast<float>(percent) / 100.0f));
    give(ctx, 100u);
    give_float(ctx, float_at(rt, total_out));
}

} // namespace st_088DF790_r2299
} // namespace gt::game

GT_DECOMP(0x088DF790u, gt::game::st_088DF790_r2299::func_088DF790, gt::ReturnKind::Word);
GT_DECOMP(0x088E0B78u, gt::game::st_088DF790_r2299::func_088E0B78, gt::ReturnKind::Word);
GT_DECOMP(0x088FB274u, gt::game::st_088DF790_r2299::func_088FB274, gt::ReturnKind::Word);
GT_DECOMP(0x089514A4u, gt::game::st_088DF790_r2299::func_089514A4, gt::ReturnKind::Float);
