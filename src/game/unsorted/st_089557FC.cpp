// Structured rewrites of functions from 089557FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CF3.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// If 0x089557AC(object) succeeds, returns the signed half at word(object + 8) + 0x74C; 0 otherwise.
GT_FUNCTION(0x089557FCu, get_value_if_allowed, Word, (Game &game, Ptr<Object_089557FC> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089557FC_inner> inner = object->f8;  // loaded in the call's delay slot, before 0x089557AC
    const u32 found = func_089557AC(game, pointer_cast<Object_089557AC>(object));
    u32 value = 0u;
    if (found != 0u) value = static_cast<u32>(inner->f74C);
    return value;
}

// For i = 0..3 calls 0x08955300(object, i) and stores the float argument at result + 0x84.
GT_FUNCTION(0x08956758u, set_all_wheels_value, Void, (Game &game, Ptr<Car> object, float value)) {
    GT_FRAME(0x20u);
    for (u32 i = 0u; i < 4u; ++i) {
        const Ptr<Object_08956758_result> result = get_indexed_state_member(game, object, i);
        result->f84 = value;
    }
}

// Calls 0x08959180(self, index, a2, a3, t0) for a record; when the record's +0xA4 flag is set, stores (record[0x38] - record[0]) / 3
// (signed) at a2, the flag at a3, record[0xA8] at t0 and returns 1; otherwise returns 0.
GT_FUNCTION(0x089592BCu, get_entry_span_summary, Word, (Game &game, Ptr<World> self, u32 index, Ptr<u32> outQuotient, Ptr<Object_089592BC_3> outFlag, Ptr<Object_089592BC_4> outExtra)) {
    GT_FRAME(0x10u);
    const Ptr<Object_089593B8> record = get_indexed_entry_block(game, self, index);
    const u32 flag = record->count;
    u32 found = 0u;
    if (flag != 0u) {
        const s32 span = signed_of(record->second_timestamp) - signed_of(record->start_id);
        *outQuotient = static_cast<u32>(span / 3);
        outFlag->f0 = flag;
        outExtra->record_count = record->record_count;
        found = 1u;
    }
    return found;
}

// If 0x0895B59C(object) succeeds and the flag word at 0x08CF35DC is set, stores the float at word(object + 8) + 0x780
// at *out and returns 1; otherwise 0.
GT_FUNCTION(0x0895B5B0u, get_third_feedback_value, Word, (Game &game, Ptr<Car> object, Ptr<float> out)) {
    GT_FRAME(0x10u);
    const u32 called_ok = func_0895B59C(game, object);
    u32 result = 0u;
    if (called_ok != 0u && g_third_feedback_enabled != 0u) {
        const float value = object->state->f778.f8;
        *out = value;
        result = 1u;
    }
    return result;
}

// If 0x0895B59C(object) succeeds and the flag word at 0x08CF35CC is set, stores the float at word(object + 8) + 0x77C
// at *out and returns 1; otherwise 0.
GT_FUNCTION(0x0895B60Cu, get_second_feedback_value, Word, (Game &game, Ptr<Car> object, Ptr<float> out)) {
    GT_FRAME(0x10u);
    const u32 called_ok = func_0895B59C(game, object);
    u32 result = 0u;
    if (called_ok != 0u && g_second_feedback_enabled != 0u) {
        const float value = object->state->f778.f4;
        *out = value;
        result = 1u;
    }
    return result;
}

// If the world is ready (0x0895B59C, flag at 0x08CF35A0), the car state at word(object + 8) is not mode 2, not flagged
// at +0xE, not at full grip (+0x564 == 1.0f) and has a slip record at +0x778: stores the record's +0xC and +0x10
// floats at a and b, the world's +0x24 and +0x28 words at c and d, and returns 1; otherwise 0.
GT_FUNCTION(0x0895B668u, get_slip_feedback_outputs, Word, (Game &game, Ptr<Car> object, Ptr<float> outA, Ptr<float> outB, Ptr<u32> outC, Ptr<u32> outD)) {
    GT_FRAME(0x20u);
    const u32 ready = func_0895B59C(game, object);
    u32 result = 0u;
    if (ready != 0u && g_slip_feedback_settings->f0 != 0u) {
        const Ptr<CarState> state = object->state;
        if (state->balance_mode != 2 && state->override_flag == 0u && state->f564 != 1.0f &&
            bits(state->f778.f0) != 0u) {
            const Ptr<Object_0893EEC4_record> slip = state + 0x778u;
            const float first = slip->fC;
            const float second = slip->f10;
            *outA = first;
            *outB = second;
            *outC = g_slip_feedback_output_c;
            *outD = g_slip_feedback_output_d;
            result = 1u;
        }
    }
    return result;
}

// Evaluates the curve at a0 (kind at +0: 1 quadratic, 2 a curve through 0x08B49D7C, 3 an eighth power, else the identity)
// at |x| for float argument x, mirrored for a negative x; stores the slope at *a1 when a1 is non-zero; returns f0.
GT_FUNCTION(0x08960BE8u, evaluate_mirrored_curve, Float, (Game &game, Ptr<Vector4> curve, Ptr<float> slope_out, float x)) {
    GT_FRAME(0x20u);
    const float magnitude = x < 0.0f ? -x : x;
    float value;
    switch (bits(curve->x)) {
    case 1u: {
        const float centre = curve->y;
        const float scale = curve->w;
        const float offset = curve->z;
        const float delta = magnitude - centre;
        value = psp_mul(delta, psp_mul(delta, scale)) + offset;
        if (slope_out != 0u) *slope_out = psp_mul(delta, scale + scale);
        break;
    }
    case 2u: {
        const float shaped = sqrt_or_zero(game, magnitude - curve->y);
        const float scale = curve->w;
        const float offset = curve->z;
        value = psp_mul(shaped, scale) + offset;
        if (slope_out != 0u) {
            const float divisor = shaped < float_of(0x3C23D70Au) ? float_of(0x3CA3D70Au) : shaped + shaped;
            *slope_out = scale / divisor;
        }
        break;
    }
    case 3u: {
        const float scale = curve->w;
        const float offset = curve->z;
        const float square = psp_mul(magnitude, magnitude);
        const float fourth = psp_mul(square, square);
        const float cube = psp_mul(magnitude, square);
        value = psp_mul(fourth, psp_mul(fourth, scale)) + psp_mul(magnitude, offset);
        if (slope_out != 0u)
            *slope_out = offset + psp_mul(cube, psp_mul(fourth, psp_mul(scale, float_of(0x41000000u))));
        break;
    }
    default:
        value = magnitude;
        if (slope_out != 0u) *slope_out = 1.0f;
        break;
    }
    if (x < 0.0f) value = -value;
    return value;
}

// For every node before the sentinel a0, calls the virtual +0x10 of the object at node + 8 with the object, then calls
// 0x08BBC0A0(sentinel) and makes the sentinel an empty list.
GT_FUNCTION(0x08961310u, notify_and_clear_list, Void, (Game &game, Ptr<Object_08961310> sentinel)) {
    GT_FRAME(0x10u);
    Ptr<Object_08961310> node = sentinel->next;
    while (node != sentinel) {
        const u32 object = node->f8;
        call_virtual(game, object, 0x10u, {object});
        node = node->next;
    }
      // the sentinel: an empty list's 0x08BBC0A0 leaves it
    free_ring_nodes(game, sentinel);
    sentinel->prev = sentinel;
    sentinel->next = sentinel;
}

} // namespace gt::game
