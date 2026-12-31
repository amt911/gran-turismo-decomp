// Functions that share the helpers of this file.
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// The multiply where two NaNs may meet: `first` gives the payload. The host compiler may swap the operands of a plain multiply.
static float mul_from(float first, float second) { return std::isnan(first) ? float_of(bits_of(first) | 0x00400000u) : psp_mul(first, second); }

static float add_from(float first, float second) { return std::isnan(first) ? float_of(bits_of(first) | 0x00400000u) : first + second; }

} // namespace

// Advances one particle of an emitter by `step`: ages it, updates decay and growth, rescales the spawn ring (20-byte entries),
// then moves the particle according to the flags at +0x100 (one-shot 0x800, surface snap 0x400, bounce 0x200, else free flight).
GT_FUNCTION(0x088F7D54u, advance_particle, Void, (Game &game, Ptr<Object_088F6F04> object, Ptr<Object_088F7D54_1> emitter, float step)) {
    GT_FRAME(0x80u);
    GT_LOCAL(float[4], local_0, 0u);
    const Ptr<Object_088F7D54_state> state = address_of(object->state);  // +0x34 flags source, +0x38 decay, +0x6C growth, +0x70 log2 rate
    object->accumulator += step;

    const float exponent = psp_mul(mul_from(step, state->exponent), float_of(0x3FB8AA3Bu));  // log2 e
    const float decay = mul_from(step, state->decay);
    const float dust = psp_mul(state->decay, float_of(0x3F83D70Au));
    const float base = emitter->f10;
    float position = state->position - base;
    float tick = 1.0f - decay;
    state->decay = dust;
    // 2^exponent through the vector unit; the word at state+0x38 carries it out and is written again just below.
    vfpu::prefix(game.ctx, 0u, 0u);
    vfpu::move_to(game.ctx, bits_of(exponent), 2u);
    vfpu::unary(game.ctx, 0u, 0u, 2u, 4u);
    vfpu::unary(game.ctx, 20u, 1u, 0u, 1u);
    vfpu::store_scalar(game.rt, game.ctx, 1u, state + 0x38u);
    position = psp_mul(position, state->position);
    state->position = add_from(position, base);
    if (tick < float_of(0x3C23D70Au)) tick = float_of(0x3C23D70Au);

    const u32 count = object->count;
    if (count > 0u) {
        u32 index = object->ring_index;
        const Ptr<Object_088F6F04_record> ring = address_of(object->ring_records[0u]);
        bool resting = false;
        for (u32 i = 0u; i < count; ++i) {
            const Ptr<Object_088F6F04_record> entry = ring + 20u * index;
            const float value = psp_mul(tick, psp_mul(static_cast<float>(entry->f10), float_of(0x39800000u))) -
                                float_of(0x3CA3D70Au);
            const float scaled = psp_mul(value, float_of(0x45800000u));
            // The unsigned form of the conversion: from 2^31 on, convert the excess and set the top bit.
            u32 converted = truncated_word(scaled);
            if (float_of(0x4F000000u) <= scaled) converted = truncated_word(scaled - float_of(0x4F000000u)) | 0x80000000u;
            entry->f10 = converted;
            if (value <= 0.0f) {
                if (resting) pop_ring_record(game, object, 6u);
                else resting = true;
            } else {
                resting = false;
            }
            ++index;
            if (index >= 6u) index = 0u;
        }
    }

    u32 flags = object->flags;
    if ((flags & 0x800u) != 0u) {
        append_ring_record(game, object, object + 0xECu, 0u, tick);
        flags = object->flags & ~0x800u;
        object->flags = flags;
    }
    if ((flags & 0x400u) != 0u) {
        // A particle below the surface plane (normal at state+0x1C) is lifted onto it.
        const float facing = psp_mul(object->position.x, state->facing_vector.x_coefficient) +
                             psp_mul(object->position.y, state->facing_vector.y_coefficient) +
                             psp_mul(object->position.z, state->facing_vector.z_coefficient) + state->facing_vector.offset;
        if (facing < 0.0f) {
            const float height = get_plane_height_at(game, address_of(state->facing_vector), object->position.x, object->position.z);
            object->position.y = height;
            flags = object->flags;
        }
        object->flags = flags & ~0x400u;
    } else {
        const Ptr<Vector3> inner = address_of(object->f10);
        const float kept_z = object->f10.z;
        put_float(game, frame.at(0x1Cu), object->position.x);
        put_float(game, frame.at(0x20u), object->position.y);
        put_float(game, frame.at(0x24u), object->position.z);
        put_float(game, frame.at(0x28u), object->fC);
        local_0[1] = object->f10.x;
        local_0[2] = object->f10.y;
        local_0[3] = kept_z;
        if ((flags & 0x200u) != 0u) {
            // Bounce against the plane, then recompute the height.
            put(game, frame.at(0x10u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            const u32 bounced = apply_friction_and_push(game, inner, frame.at(0x10u), address_of(object->f1C), address_of(emitter->f0), address_of(state->facing_vector), float_of(0x3E19999Au), step);
            add_scaled_vector_2(game, address_of(object->position), inner, step);
            const float height = get_plane_height_at(game, address_of(state->facing_vector), object->position.x, object->position.z);
            object->position.y = height + psp_mul(object->f2C, 0.5f);
            if (bounced != 0u) object->flags &= ~0x100u;
        } else {
            // Free flight; a step that crosses the plane is split at the crossing.
            const float source_height = emitter->f4;
            const float ratio = source_height / float_at(game, object + 0x1Cu);
            const float strength = state->strength;
            const float seed = mul_from(source_height, strength);
            const float spread = psp_mul(emitter->f0, 1.0f - ratio);
            apply_drag_and_fall(game, inner, seed, spread, step);
            add_scaled_vector_2(game, address_of(object->position), inner, step);
            if (is_crossing_plane(game, address_of(object->position), frame.at(0x1Cu), state + 0x1Cu) != 0u) {
                if (compute_ray_plane_parameter(game, state + 0x1Cu, frame.at(0x1Cu), inner, &local_0[0]) == 0u) local_0[0] = 0.0f;
                float remaining = local_0[0];
                if (remaining < 0.0f) {
                    remaining = 0.0f;
                    local_0[0] = 0.0f;
                }
                if (step < remaining) {
                    remaining = step;
                    local_0[0] = step;
                }
                object->position.z = float_at(game, frame.at(0x24u));
                object->fC = float_at(game, frame.at(0x28u));
                object->position.x = float_at(game, frame.at(0x1Cu));
                step = step - remaining;
                object->position.y = float_at(game, frame.at(0x20u));
                add_scaled_vector_2(game, address_of(object->position), inner, remaining);
                object->f10.x = local_0[1];
                inner->y = local_0[2];
                inner->z = kept_z;
                apply_drag_and_fall(game, inner, seed, spread, local_0[0]);
                reflect_vector_in_place(game, state + 0x1Cu, inner);
                if (bounce_and_damp_vector(game, inner, float_of(0x3F666666u), float_of(0x3F333333u), float_of(0x3E800000u)) != 0u) {
                    object->flags |= 0x200u;
                }
                apply_drag_and_fall(game, inner, seed, spread, step);
                add_scaled_vector_2(game, address_of(object->position), inner, step);
                const u32 crossed = is_crossing_plane(game, address_of(object->position), frame.at(0x1Cu), state + 0x1Cu);
                flags = object->flags;
                if (crossed != 0u) {
                    flags |= 0x200u;
                    object->flags = flags;
                }
                if ((flags & 0x200u) != 0u) {
                    const float height = get_plane_height_at(game, address_of(state->facing_vector), object->position.x, object->position.z);
                    object->position.y = height + psp_mul(object->f2C, 0.5f);
                }
            }
        }
    }

    // The age is past the lifetime: clear flag 0x100.
    if (state->f0 < object->accumulator) object->flags &= ~0x100u;
}

} // namespace gt::game
