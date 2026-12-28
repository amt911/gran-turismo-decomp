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
GT_FUNCTION(0x088F7D54u, func_088F7D54, Void, (Game &game, Ptr<Object_088F6F04> object, Ptr<Object_088F7D54_1> emitter, float step)) {
    Frame frame(game, 0x80u);
    const Ptr<Object_088F7D54_state> state = address_of(object->f34);  // +0x34 flags source, +0x38 decay, +0x6C growth, +0x70 log2 rate
    object->f30 += step;

    const float exponent = psp_mul(mul_from(step, state->f3C), float_of(0x3FB8AA3Bu));  // log2 e
    const float decay = mul_from(step, state->f4);
    const float dust = psp_mul(state->f4, float_of(0x3F83D70Au));
    const float base = emitter->f10;
    float position = state->f38 - base;
    float tick = 1.0f - decay;
    state->f4 = dust;
    // 2^exponent through the vector unit; the word at state+0x38 carries it out and is written again just below.
    vfpu::prefix(game.ctx, 0u, 0u);
    vfpu::move_to(game.ctx, bits_of(exponent), 2u);
    vfpu::unary(game.ctx, 0u, 0u, 2u, 4u);
    vfpu::unary(game.ctx, 20u, 1u, 0u, 1u);
    vfpu::store_scalar(game.rt, game.ctx, 1u, state + 0x38u);
    position = psp_mul(position, state->f38);
    state->f38 = add_from(position, base);
    if (tick < float_of(0x3C23D70Au)) tick = float_of(0x3C23D70Au);

    const u32 count = object->fFD;
    if (count > 0u) {
        u32 index = object->fFC;
        const Ptr<Object_088F6F04_record> ring = address_of(object->f74[0u]);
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
                if (resting) func_088F7528(game, object, 6u);
                else resting = true;
            } else {
                resting = false;
            }
            ++index;
            if (index >= 6u) index = 0u;
        }
    }

    u32 flags = object->f100;
    if ((flags & 0x800u) != 0u) {
        func_088F6F04(game, object, object + 0xECu, 0u, tick);
        flags = object->f100 & ~0x800u;
        object->f100 = flags;
    }
    if ((flags & 0x400u) != 0u) {
        // A particle below the surface plane (normal at state+0x1C) is lifted onto it.
        const float facing = psp_mul(object->f0.x, state->f1C.f0) +
                             psp_mul(object->f0.y, state->f1C.f4) +
                             psp_mul(object->f0.z, state->f1C.f8) + state->f1C.fC;
        if (facing < 0.0f) {
            const float height = func_088F67C0(game, address_of(state->f1C), object->f0.x, object->f0.z);
            object->f0.y = height;
            flags = object->f100;
        }
        object->f100 = flags & ~0x400u;
    } else {
        const Ptr<Vector3> inner = address_of(object->f10);
        const float kept_z = object->f10.z;
        put_float(game, frame.at(0x1Cu), object->f0.x);
        put_float(game, frame.at(0x20u), object->f0.y);
        put_float(game, frame.at(0x24u), object->f0.z);
        put_float(game, frame.at(0x28u), object->fC);
        put_float(game, frame.at(0x4u), object->f10.x);
        put_float(game, frame.at(0x8u), object->f10.y);
        put_float(game, frame.at(0xCu), kept_z);
        if ((flags & 0x200u) != 0u) {
            // Bounce against the plane, then recompute the height.
            put(game, frame.at(0x10u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            const u32 bounced = func_088F6C78(game, inner, frame.at(0x10u), address_of(object->f1C), address_of(emitter->f0), address_of(state->f1C), float_of(0x3E19999Au), step);
            func_088F6804(game, address_of(object->f0), inner, step);
            const float height = func_088F67C0(game, address_of(state->f1C), object->f0.x, object->f0.z);
            object->f0.y = height + psp_mul(object->f2C, 0.5f);
            if (bounced != 0u) object->f100 &= ~0x100u;
        } else {
            // Free flight; a step that crosses the plane is split at the crossing.
            const float source_height = emitter->f4;
            const float ratio = source_height / float_at(game, object + 0x1Cu);
            const float strength = state->f18;
            const float seed = mul_from(source_height, strength);
            const float spread = psp_mul(emitter->f0, 1.0f - ratio);
            func_088F6A74(game, inner, seed, spread, step);
            func_088F6804(game, address_of(object->f0), inner, step);
            if (func_088F7B48(game, address_of(object->f0), frame.at(0x1Cu), state + 0x1Cu) != 0u) {
                if (func_088F6678(game, state + 0x1Cu, frame.at(0x1Cu), inner, frame.at(0u)) == 0u) put_float(game, frame.at(0u), 0.0f);
                float remaining = float_at(game, frame.at(0u));
                if (remaining < 0.0f) {
                    remaining = 0.0f;
                    put_float(game, frame.at(0u), 0.0f);
                }
                if (step < remaining) {
                    remaining = step;
                    put_float(game, frame.at(0u), step);
                }
                object->f0.z = float_at(game, frame.at(0x24u));
                object->fC = float_at(game, frame.at(0x28u));
                object->f0.x = float_at(game, frame.at(0x1Cu));
                step = step - remaining;
                object->f0.y = float_at(game, frame.at(0x20u));
                func_088F6804(game, address_of(object->f0), inner, remaining);
                object->f10.x = float_at(game, frame.at(0x4u));
                inner->y = float_at(game, frame.at(0x8u));
                inner->z = kept_z;
                func_088F6A74(game, inner, seed, spread, float_at(game, frame.at(0u)));
                func_088F66F8(game, state + 0x1Cu, inner);
                if (func_088F77F4(game, inner, float_of(0x3F666666u), float_of(0x3F333333u), float_of(0x3E800000u)) != 0u) {
                    object->f100 |= 0x200u;
                }
                func_088F6A74(game, inner, seed, spread, step);
                func_088F6804(game, address_of(object->f0), inner, step);
                const u32 crossed = func_088F7B48(game, address_of(object->f0), frame.at(0x1Cu), state + 0x1Cu);
                flags = object->f100;
                if (crossed != 0u) {
                    flags |= 0x200u;
                    object->f100 = flags;
                }
                if ((flags & 0x200u) != 0u) {
                    const float height = func_088F67C0(game, address_of(state->f1C), object->f0.x, object->f0.z);
                    object->f0.y = height + psp_mul(object->f2C, 0.5f);
                }
            }
        }
    }

    // The age is past the lifetime: clear flag 0x100.
    if (state->f0 < object->f30) object->f100 &= ~0x100u;
}

} // namespace gt::game
