// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0894106C {

using namespace gt::game::structured;

namespace {

// Add and subtract with the PSP's default NaN (0x7FC00000) for inf - inf.
static float add_zr451(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) != std::signbit(b)) return float_of(0x7FC00000u);
    return a + b;
}
static float sub_zr451(float a, float b) {
    if (std::isinf(a) && std::isinf(b) && std::signbit(a) == std::signbit(b)) return float_of(0x7FC00000u);
    return a - b;
}

} // namespace

// Per-frame car update: self, second, first_word (a2), second_word (a3), mode (t0), floats x, y, z, angle (f12-f15).
// Places the body, updates the four wheels' records and transforms, re-derives the axes and phase, then saves state.
void func_0894106C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), second = argument(ctx, 1);
    const u32 first_word = argument(ctx, 2), second_word = argument(ctx, 3), mode = argument(ctx, 4);
    float x = float_argument(ctx, 0), y = float_argument(ctx, 1);
    const float z = float_argument(ctx, 2), angle = float_argument(ctx, 3);
    GuestFrame frame(ctx, 0xB0u);
    const u32 entry = word(rt, self);
    const u32 state = word(rt, self + 8u);
    const u32 spec = word(rt, self + 0xCu);
    const u32 vector = frame.at(8u);
    call(rt, ctx, 0x089545BCu, {vector, second, first_word, second_word});
    float offset = 0.0f;
    if (mode == 2u) {
        offset = float_at(rt, spec);
    } else if (mode == 1u) {
        offset = -float_at(rt, spec + 0x70u);
    }
    if (mode == 1u || mode == 2u) {
        call(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle});
        x = add_zr451(x, psp_mul(offset, float_at(rt, frame.at(0u))));
        y = sub_zr451(y, psp_mul(offset, float_at(rt, frame.at(4u))));
    }
    put_float(rt, frame.at(0xCu), z);
    put_float(rt, frame.at(0x10u), -y);
    put(rt, frame.at(0x38u), first_word);
    put(rt, frame.at(0x3Cu), second_word);
    put_float(rt, vector, x);
    const u32 listener = word(rt, entry + 0x14u);
    if (listener != 0u) call_virtual(rt, ctx, listener, 8u, {listener, vector});
    const float height = float_at(rt, frame.at(0x14u));
    put_float(rt, state + 0x10u, x);
    put(rt, state + 0x690u, word(rt, frame.at(0x38u)));
    put(rt, state + 0x694u, word(rt, frame.at(0x3Cu)));
    put_float(rt, state + 0x14u, y);
    put_float(rt, state + 0x704u, angle);
    put(rt, state + 0x6FCu, 0u);
    put_float(rt, state + 0x18u, add_zr451(height, float_at(rt, spec + 0x5Cu)));
    put(rt, state + 0x700u, 0u);
    put(rt, frame.at(0x40u), state + 0x6FCu);
    put(rt, frame.at(0x54u), state + 0x1Cu);
    put(rt, frame.at(0x50u), state + 0x28u);
    put(rt, frame.at(0x4Cu), state + 0x34u);
    put(rt, frame.at(0x48u), state + 0x700u);
    put(rt, frame.at(0x44u), state + 0x704u);
    call(rt, ctx, 0x0893C3E4u, {state + 0x1Cu, state + 0x28u, state + 0x34u, state + 0x6FCu, state + 0x700u, state + 0x704u});
    call(rt, ctx, 0x08954870u, {self});
    u32 flagged = 0u;
    u32 bits = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        const u32 transform = call(rt, ctx, 0x0893C780u, {self, index});
        const float sum_y = add_zr451(float_at(rt, state + 0x14u), float_at(rt, record + 4u));
        const float sum_z = add_zr451(float_at(rt, state + 0x18u), float_at(rt, record + 8u));
        const float sum_x = add_zr451(float_at(rt, state + 0x10u), float_at(rt, record));
        put_float(rt, transform + 4u, sum_z);
        put_float(rt, transform, sum_x);
        put_float(rt, transform + 8u, -sum_y);
        put(rt, transform + 0x30u, word(rt, state + 0x690u));
        put(rt, transform + 0x34u, word(rt, state + 0x694u));
        const u32 object = word(rt, entry + 0x14u);
        if (object != 0u) call_virtual(rt, ctx, object, 8u, {object, transform});
        put_float(rt, record + 0xD0u, 1.0f);
        if (u8_at(rt, transform + 0x2Cu) != 0u) {
            put8(rt, record + 0xEDu, 0u);
            put_float(rt, record + 0xBCu, add_zr451(height, float_at(rt, record + 8u)));
            put8(rt, record + 0xE9u, 0u);
            put8(rt, record + 0xEAu, 0u);
            put8(rt, record + 0xEBu, 0u);
            put8(rt, record + 0xECu, 0u);
        } else {
            put_float(rt, record + 0xBCu, float_at(rt, transform + 0xCu));
            put8(rt, record + 0xE9u, call(rt, ctx, 0x08954618u, {transform}));
            put8(rt, record + 0xEAu, u8_at(rt, transform + 0x2Eu));
            put8(rt, record + 0xEBu, u8_at(rt, transform + 0x2Fu));
            bits += u8_at(rt, transform + 0x2Fu) & 1u;
            if (call(rt, ctx, 0x08954670u, {transform}) == 0u) {
                put8(rt, record + 0xEDu, 0u);
            } else {
                ++flagged;
                put8(rt, record + 0xEDu, 1u);
            }
            const u32 ground = call(rt, ctx, 0x08954688u, {transform, u8_at(rt, record + 0xE9u)});
            put8(rt, record + 0xECu, ground == 0u ? 1u : 0u);
        }
    }
    put8(rt, state + 0x69Du, flagged);
    put8(rt, state + 0xCu, u8_at(rt, state + 0xCu) & ~0x10u);
    put8(rt, state + 0x69Eu, bits);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = call(rt, ctx, 0x08955300u, {self, index});
        const u32 axle = index >> 1;
        const u32 axle_block = spec + axle * 116u;
        const float across = add_zr451(float_at(rt, spec + axle * 4u + 0x13D0u) * 0.5f, float_at(rt, axle_block + 0x3A4u));
        put8(rt, record + 0x10Cu, 0u);
        put_float(rt, record + 0x58u, across);
        put_float(rt, record + 0x54u, across);
        put(rt, record + 0xCCu, word(rt, axle_block + 0x370u));
        put_float(rt, record + 0x10u, call_float(rt, ctx, 0x0894E9B4u, {spec, index}, {0.0f, 0.0f}));
        put(rt, record + 0x14u, 0u);
        put(rt, record + 0x18u, 0u);
        if (call(rt, ctx, 0x0894E714u) == 2u) {
            put(rt, record + 0x18u, 0u);
            put(rt, record + 0x14u, word(rt, record + 0x10u));
        }
        put_float(rt, record + 0x1Cu, call_float(rt, ctx, 0x0893D0F4u, {spec, index}, {0.0f, 0.0f}));
        put_float(rt, record + 0xCu, call_float(rt, ctx, 0x0893D064u, {spec, index}, {0.0f, 0.0f}));
    }
    call(rt, ctx, 0x08945F6Cu, {self, 1u});
    const float phase_start = float_at(rt, state + 0x708u);
    put_float(rt, state + 0x6FCu, phase_start);
    put(rt, state + 0x700u, word(rt, state + 0x70Cu));
    const float span = sub_zr451(float_at(rt, spec + 0x60u), float_at(rt, spec + 0x64u));
    const float phase = add_zr451(phase_start, call_float(rt, ctx, 0x08B4A430u, {}, {span, float_at(rt, spec + 0x18u)}));
    put_float(rt, state + 0x6FCu, phase);
    call(rt, ctx, 0x0893C3E4u,
         {word(rt, frame.at(0x54u)), word(rt, frame.at(0x50u)), word(rt, frame.at(0x4Cu)), word(rt, frame.at(0x40u)),
          word(rt, frame.at(0x48u)), word(rt, frame.at(0x44u))});
    const float rate = float_at(rt, spec + 0x5Cu) / float_at(rt, state + 0x3Cu);
    put_float(rt, state + 0x18u, add_zr451(float_at(rt, state + 0x48u), rate));
    call(rt, ctx, 0x08954870u, {self});
    put(rt, state + 0x770u, word(rt, state + 0x690u));
    put(rt, state + 0x774u, word(rt, state + 0x694u));
    put_float(rt, state + 0x764u, float_at(rt, state + 0x40u));
    put_float(rt, state + 0x768u, float_at(rt, state + 0x44u));
    put_float(rt, state + 0x76Cu, float_at(rt, state + 0x48u));
    if (s8_at(rt, state + 3u) != 4)
        call(rt, ctx, 0x0895A004u, {word(rt, self), u8_at(rt, state)});
    give(ctx, 0u);
}

// Passes three scale calls for the object (a0) and x (f12): 0x08947B98 gives a limit, 0x08947B50 takes -x and
// 0x08947B44 takes the excess of the limit over x (0 when the limit is below x). f0 is x, lowered to the limit when below it.
void func_08947C04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    float x = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const float limit = call_float(rt, ctx, 0x08947B98u, {self}, {x});
    call(rt, ctx, 0x08947B50u, {self}, {-x});
    float excess = 0.0f;
    if (limit < x) {
        x = x - (x - limit);
    } else {
        excess = limit - x;
    }
    call(rt, ctx, 0x08947B44u, {self}, {excess});
    give_float(ctx, x);
}

// Returns 2 when a0 is 2, 4 when a0 is 4 and 0 otherwise.
void func_0894D2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    u32 result = 2u;
    if (value != 2u) result = value == 4u ? 4u : 0u;
    give(ctx, result);
}

} // namespace st_0894106C
} // namespace gt::game

GT_DECOMP(0x0894106Cu, gt::game::st_0894106C::func_0894106C, gt::ReturnKind::Word);
GT_DECOMP(0x08947C04u, gt::game::st_0894106C::func_08947C04, gt::ReturnKind::Float);
GT_DECOMP(0x0894D2C0u, gt::game::st_0894106C::func_0894D2C0, gt::ReturnKind::Word);
