// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_0894106C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0894106C;

// Per-frame car update: self, second, first_word (a2), second_word (a3), mode (t0), floats x, y, z, angle (f12-f15).
// Places the body, updates the four wheels' records and transforms, re-derives the axes and phase, then saves state.
GT_FUNCTION(0x0894106Cu, func_0894106C, Void,
            (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, float f0, float f1, float f2, float f3)) {
    const u32 self = a0, second = a1;
    const u32 first_word = a2, second_word = a3, mode = a4;
    float x = f0, y = f1;
    const float z = f2, angle = f3;
    Frame frame(game, 0xB0u);
    const u32 entry = word(game, self);
    const u32 state = word(game, self + 8u);
    const u32 spec = word(game, self + 0xCu);
    const u32 vector = frame.at(8u);
    func_089545BC(game, vector);
    float offset = 0.0f;
    if (mode == 2u) {
        offset = float_at(game, spec);
    } else if (mode == 1u) {
        offset = -float_at(game, spec + 0x70u);
    }
    if (mode == 1u || mode == 2u) {
        func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
        x = add_zr451(x, psp_mul(offset, float_at(game, frame.at(0u))));
        y = sub_zr451(y, psp_mul(offset, float_at(game, frame.at(4u))));
    }
    put_float(game, frame.at(0xCu), z);
    put_float(game, frame.at(0x10u), -y);
    put(game, frame.at(0x38u), first_word);
    put(game, frame.at(0x3Cu), second_word);
    put_float(game, vector, x);
    const u32 listener = word(game, entry + 0x14u);
    if (listener != 0u) call_virtual(game, listener, 8u, {listener, vector});
    const float height = float_at(game, frame.at(0x14u));
    put_float(game, state + 0x10u, x);
    put(game, state + 0x690u, word(game, frame.at(0x38u)));
    put(game, state + 0x694u, word(game, frame.at(0x3Cu)));
    put_float(game, state + 0x14u, y);
    put_float(game, state + 0x704u, angle);
    put(game, state + 0x6FCu, 0u);
    put_float(game, state + 0x18u, add_zr451(height, float_at(game, spec + 0x5Cu)));
    put(game, state + 0x700u, 0u);
    put(game, frame.at(0x40u), state + 0x6FCu);
    put(game, frame.at(0x54u), state + 0x1Cu);
    put(game, frame.at(0x50u), state + 0x28u);
    put(game, frame.at(0x4Cu), state + 0x34u);
    put(game, frame.at(0x48u), state + 0x700u);
    put(game, frame.at(0x44u), state + 0x704u);
    func_0893C3E4(game, state + 0x1Cu, state + 0x28u, state + 0x34u, state + 0x6FCu, state + 0x700u, state + 0x704u);
    func_08954870(game, self);
    u32 flagged = 0u;
    u32 bits = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = func_08955300(game, self, index);
        const u32 transform = func_0893C780(game, self, index);
        const float sum_y = add_zr451(float_at(game, state + 0x14u), float_at(game, record + 4u));
        const float sum_z = add_zr451(float_at(game, state + 0x18u), float_at(game, record + 8u));
        const float sum_x = add_zr451(float_at(game, state + 0x10u), float_at(game, record));
        put_float(game, transform + 4u, sum_z);
        put_float(game, transform, sum_x);
        put_float(game, transform + 8u, -sum_y);
        put(game, transform + 0x30u, word(game, state + 0x690u));
        put(game, transform + 0x34u, word(game, state + 0x694u));
        const u32 object = word(game, entry + 0x14u);
        if (object != 0u) call_virtual(game, object, 8u, {object, transform});
        put_float(game, record + 0xD0u, 1.0f);
        if (u8_at(game, transform + 0x2Cu) != 0u) {
            put8(game, record + 0xEDu, 0u);
            put_float(game, record + 0xBCu, add_zr451(height, float_at(game, record + 8u)));
            put8(game, record + 0xE9u, 0u);
            put8(game, record + 0xEAu, 0u);
            put8(game, record + 0xEBu, 0u);
            put8(game, record + 0xECu, 0u);
        } else {
            put_float(game, record + 0xBCu, float_at(game, transform + 0xCu));
            put8(game, record + 0xE9u, func_08954618(game, transform));
            put8(game, record + 0xEAu, u8_at(game, transform + 0x2Eu));
            put8(game, record + 0xEBu, u8_at(game, transform + 0x2Fu));
            bits += u8_at(game, transform + 0x2Fu) & 1u;
            if (func_08954670(game, transform) == 0u) {
                put8(game, record + 0xEDu, 0u);
            } else {
                ++flagged;
                put8(game, record + 0xEDu, 1u);
            }
            const u32 ground = func_08954688(game, transform, u8_at(game, record + 0xE9u));
            put8(game, record + 0xECu, ground == 0u ? 1u : 0u);
        }
    }
    put8(game, state + 0x69Du, flagged);
    put8(game, state + 0xCu, u8_at(game, state + 0xCu) & ~0x10u);
    put8(game, state + 0x69Eu, bits);
    for (u32 index = 0u; index != 4u; ++index) {
        const u32 record = func_08955300(game, self, index);
        const u32 axle = index >> 1;
        const u32 axle_block = spec + axle * 116u;
        const float across = add_zr451(float_at(game, spec + axle * 4u + 0x13D0u) * 0.5f, float_at(game, axle_block + 0x3A4u));
        put8(game, record + 0x10Cu, 0u);
        put_float(game, record + 0x58u, across);
        put_float(game, record + 0x54u, across);
        put(game, record + 0xCCu, word(game, axle_block + 0x370u));
        put_float(game, record + 0x10u, func_0894E9B4(game, spec, index, 0.0f));
        put(game, record + 0x14u, 0u);
        put(game, record + 0x18u, 0u);
        if (func_0894E714(game) == 2u) {
            put(game, record + 0x18u, 0u);
            put(game, record + 0x14u, word(game, record + 0x10u));
        }
        put_float(game, record + 0x1Cu, func_0893D0F4(game, spec, index, 0.0f, 0.0f));
        put_float(game, record + 0xCu, func_0893D064(game, spec, index, 0.0f, 0.0f));
    }
    func_08945F6C(game, self);
    const float phase_start = float_at(game, state + 0x708u);
    put_float(game, state + 0x6FCu, phase_start);
    put(game, state + 0x700u, word(game, state + 0x70Cu));
    const float span = sub_zr451(float_at(game, spec + 0x60u), float_at(game, spec + 0x64u));
    const float phase = add_zr451(phase_start, func_08B4A430(game, span, float_at(game, spec + 0x18u)));
    put_float(game, state + 0x6FCu, phase);
    func_0893C3E4(game, word(game, frame.at(0x54u)), word(game, frame.at(0x50u)), word(game, frame.at(0x4Cu)), word(game, frame.at(0x40u)), word(game, frame.at(0x48u)), word(game, frame.at(0x44u)));
    const float rate = float_at(game, spec + 0x5Cu) / float_at(game, state + 0x3Cu);
    put_float(game, state + 0x18u, add_zr451(float_at(game, state + 0x48u), rate));
    func_08954870(game, self);
    put(game, state + 0x770u, word(game, state + 0x690u));
    put(game, state + 0x774u, word(game, state + 0x694u));
    put_float(game, state + 0x764u, float_at(game, state + 0x40u));
    put_float(game, state + 0x768u, float_at(game, state + 0x44u));
    put_float(game, state + 0x76Cu, float_at(game, state + 0x48u));
    if (s8_at(game, state + 3u) != 4)
        func_0895A004(game, word(game, self), u8_at(game, state));
}

// Passes three scale calls for the object (a0) and x (f12): 0x08947B98 gives a limit, 0x08947B50 takes -x and
// 0x08947B44 takes the excess of the limit over x (0 when the limit is below x). f0 is x, lowered to the limit when below it.
GT_FUNCTION(0x08947C04u, func_08947C04, Float, (Game &game, u32 self, float x)) {
    Frame frame(game, 0x20u);
    const float limit = func_08947B98(game, self);
    func_08947B50(game, self, -x);
    float excess = 0.0f;
    if (limit < x) {
        x = x - (x - limit);
    } else {
        excess = limit - x;
    }
    func_08947B44(game, self, excess);
    return x;
}

// Returns 2 when a0 is 2, 4 when a0 is 4 and 0 otherwise.
GT_FUNCTION(0x0894D2C0u, func_0894D2C0, Word, (Game &, u32 value)) {
    u32 result = 2u;
    if (value != 2u) result = value == 4u ? 4u : 0u;
    return result;
}

} // namespace gt::game
