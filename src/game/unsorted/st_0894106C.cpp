// Structured rewrites of functions from 0894106C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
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
            (Game &game, Ptr<Car> a0, u32 a1, u32 a2, u32 a3, u32 a4, float f0, float f1, float f2, float f3)) {
    const Ptr<Car> self = a0;
    const u32 second = a1;
    const u32 first_word = a2;
    const u32 second_word = a3;
    const u32 mode = a4;
    float x = f0, y = f1;
    const float z = f2, angle = f3;
    GT_FRAME(0xB0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    const Ptr<World> entry = self->world;
    const Ptr<CarState> state = self->state;
    const Ptr<CarRecord> spec = self->record;
    const u32 vector = frame.at(8u);
    func_089545BC(game, vector);
    float offset = 0.0f;
    if (mode == 2u) {
        offset = spec->f0;
    } else if (mode == 1u) {
        offset = -spec->f70;
    }
    if (mode == 1u || mode == 2u) {
        func_08B498AC(game, address_of(local_0), &local_4, angle);
        x = add_zr451(x, psp_mul(offset, local_0));
        y = sub_zr451(y, psp_mul(offset, local_4));
    }
    put_float(game, frame.at(0xCu), z);
    put_float(game, frame.at(0x10u), -y);
    put(game, frame.at(0x38u), first_word);
    put(game, frame.at(0x3Cu), second_word);
    put_float(game, vector, x);
    const Ptr<Object_088AF0B0> listener = entry->f14;
    if (listener != 0u) call_virtual(game, listener, 8u, {listener, vector});
    const float height = float_at(game, frame.at(0x14u));
    state->position[0u] = x;
    state->f690 = word(game, frame.at(0x38u));
    state->f694 = word(game, frame.at(0x3Cu));
    state->position[1u] = y;
    state->euler[2u] = angle;
    state->euler[0u] = 0.0f;
    state->position[2u] = add_zr451(height, spec->f5C);
    state->euler[1u] = 0.0f;
    put(game, frame.at(0x40u), state + 0x6FCu);
    put(game, frame.at(0x54u), state + 0x1Cu);
    put(game, frame.at(0x50u), state + 0x28u);
    put(game, frame.at(0x4Cu), state + 0x34u);
    put(game, frame.at(0x48u), state + 0x700u);
    put(game, frame.at(0x44u), state + 0x704u);
    func_0893C3E4(game, address_of(state->forward), address_of(state->right), state + 0x34u, address_of(state->euler[0u]), address_of(state->euler[1u]), address_of(state->euler[2u]));
    func_08954870(game, self);
    u32 flagged = 0u;
    u32 bits = 0u;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0894106C_record> record = func_08955300(game, self, index);
        const Ptr<Object_08954618> transform = func_0893C780(game, self, index);
        const float sum_y = add_zr451(state->position[1u], record->f4);
        const float sum_z = add_zr451(state->position[2u], record->f8);
        const float sum_x = add_zr451(state->position[0u], record->f0);
        transform->f4 = sum_z;
        transform->f0 = sum_x;
        transform->f8 = -sum_y;
        transform->f30 = state->f690;
        transform->f34 = state->f694;
        const Ptr<Object_088AF0B0> object = entry->f14;
        if (object != 0u) call_virtual(game, object, 8u, {object, transform});
        record->fD0 = 1.0f;
        if (transform->f2C != 0u) {
            record->fED = 0u;
            record->fBC = add_zr451(height, record->f8);
            record->fE9 = 0u;
            record->fEA = 0u;
            record->fEB = 0u;
            record->fEC = 0u;
        } else {
            record->fBC = transform->fC;
            record->fE9 = func_08954618(game, transform);
            record->fEA = transform->f2E;
            record->fEB = transform->f2F;
            bits += transform->f2F & 1u;
            if (func_08954670(game, transform) == 0u) {
                record->fED = 0u;
            } else {
                ++flagged;
                record->fED = 1u;
            }
            const u32 ground = func_08954688(game, transform, record->fE9);
            record->fEC = ground == 0u ? 1u : 0u;
        }
    }
    state->f69D = flagged;
    state->fC &= ~0x10u;
    state->f69E = bits;
    for (u32 index = 0u; index != 4u; ++index) {
        const Ptr<Object_0894106C_record_v2> record = func_08955300(game, self, index);
        const u32 axle = index >> 1;
        const float across = add_zr451(spec->f13D0[axle] * 0.5f, spec->f360[axle].f44);
        record->f10C = 0u;
        record->f58 = across;
        record->f54 = across;
        record->fCC = gt::bits(spec->f360[axle].f10[0u]);
        record->f10 = func_0894E9B4(game, spec, index, 0.0f);
        record->f14 = 0u;
        record->f18 = 0u;
        if (func_0894E714(game) == 2u) {
            record->f18 = 0u;
            record->f14 = gt::bits(record->f10);
        }
        record->f1C = func_0893D0F4(game, spec, index, 0.0f, 0.0f);
        record->fC = func_0893D064(game, spec, index, 0.0f, 0.0f);
    }
    func_08945F6C(game, self);
    const float phase_start = float_of(state->f708[0u]);
    state->euler[0u] = phase_start;
    gt::bits(state->euler[1u]) = gt::bits(state->f70C);
    const float span = sub_zr451(spec->f60[0u], spec->f60[1u]);
    const float phase = add_zr451(phase_start, func_08B4A430(game, span, spec->wheel_base));
    state->euler[0u] = phase;
    func_0893C3E4(game, word(game, frame.at(0x54u)), word(game, frame.at(0x50u)), word(game, frame.at(0x4Cu)), word(game, frame.at(0x40u)), word(game, frame.at(0x48u)), word(game, frame.at(0x44u)));
    const float rate = spec->f5C / state->up.z;
    state->position[2u] = add_zr451(state->f48, rate);
    func_08954870(game, self);
    state->f770 = state->f690;
    state->f774 = state->f694;
    state->f764 = state->f40;
    state->f768 = state->f44;
    state->f76C = state->f48;
    if (state->f3 != 4)
        func_0895A004(game, self->world, state->f0[0u]);
}

// Passes three scale calls for the object (a0) and x (f12): 0x08947B98 gives a limit, 0x08947B50 takes -x and
// 0x08947B44 takes the excess of the limit over x (0 when the limit is below x). f0 is x, lowered to the limit when below it.
GT_FUNCTION(0x08947C04u, func_08947C04, Float, (Game &game, Ptr<Car> self, float x)) {
    GT_FRAME(0x20u);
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
