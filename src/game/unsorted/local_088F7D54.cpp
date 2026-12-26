// Functions that share the helpers of this file.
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
GT_FUNCTION(0x088F7D54u, func_088F7D54, Void, (Game &game, u32 object, u32 emitter, float step)) {
    Frame frame(game, 0x80u);
    const u32 state = object + 0x34u;  // +0x34 flags source, +0x38 decay, +0x6C growth, +0x70 log2 rate
    put_float(game, object + 0x30u, float_at(game, object + 0x30u) + step);

    const float exponent = psp_mul(mul_from(step, float_at(game, state + 0x3Cu)), float_of(0x3FB8AA3Bu));  // log2 e
    const float decay = mul_from(step, float_at(game, state + 4u));
    const float dust = psp_mul(float_at(game, state + 4u), float_of(0x3F83D70Au));
    const float base = float_at(game, emitter + 0x10u);
    float position = float_at(game, state + 0x38u) - base;
    float tick = 1.0f - decay;
    put_float(game, state + 4u, dust);
    // 2^exponent through the vector unit; the word at state+0x38 carries it out and is written again just below.
    vfpu::prefix(game.ctx, 0u, 0u);
    vfpu::move_to(game.ctx, bits_of(exponent), 2u);
    vfpu::unary(game.ctx, 0u, 0u, 2u, 4u);
    vfpu::unary(game.ctx, 20u, 1u, 0u, 1u);
    vfpu::store_scalar(game.rt, game.ctx, 1u, state + 0x38u);
    position = psp_mul(position, float_at(game, state + 0x38u));
    put_float(game, state + 0x38u, add_from(position, base));
    if (tick < float_of(0x3C23D70Au)) tick = float_of(0x3C23D70Au);

    const u32 count = u8_at(game, object + 0xFDu);
    if (count > 0u) {
        u32 index = u8_at(game, object + 0xFCu);
        const u32 ring = object + 0x74u;
        bool resting = false;
        for (u32 i = 0u; i < count; ++i) {
            const u32 entry = ring + 20u * index;
            const float value = psp_mul(tick, psp_mul(static_cast<float>(s16_at(game, entry + 0x10u)), float_of(0x39800000u))) -
                                float_of(0x3CA3D70Au);
            const float scaled = psp_mul(value, float_of(0x45800000u));
            // The unsigned form of the conversion: from 2^31 on, convert the excess and set the top bit.
            u32 converted = truncated_word(scaled);
            if (float_of(0x4F000000u) <= scaled) converted = truncated_word(scaled - float_of(0x4F000000u)) | 0x80000000u;
            put16(game, entry + 0x10u, converted);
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

    u32 flags = word(game, object + 0x100u);
    if ((flags & 0x800u) != 0u) {
        func_088F6F04(game, object, object + 0xECu, 0u, tick);
        flags = word(game, object + 0x100u) & ~0x800u;
        put(game, object + 0x100u, flags);
    }
    if ((flags & 0x400u) != 0u) {
        // A particle below the surface plane (normal at state+0x1C) is lifted onto it.
        const float facing = psp_mul(float_at(game, object), float_at(game, state + 0x1Cu)) +
                             psp_mul(float_at(game, object + 4u), float_at(game, state + 0x20u)) +
                             psp_mul(float_at(game, object + 8u), float_at(game, state + 0x24u)) + float_at(game, state + 0x28u);
        if (facing < 0.0f) {
            const float height = func_088F67C0(game, state + 0x1Cu, float_at(game, object), float_at(game, object + 8u));
            put_float(game, object + 4u, height);
            flags = word(game, object + 0x100u);
        }
        put(game, object + 0x100u, flags & ~0x400u);
    } else {
        const u32 inner = object + 0x10u;
        const float kept_z = float_at(game, object + 0x18u);
        put_float(game, frame.at(0x1Cu), float_at(game, object));
        put_float(game, frame.at(0x20u), float_at(game, object + 4u));
        put_float(game, frame.at(0x24u), float_at(game, object + 8u));
        put_float(game, frame.at(0x28u), float_at(game, object + 0xCu));
        put_float(game, frame.at(0x4u), float_at(game, object + 0x10u));
        put_float(game, frame.at(0x8u), float_at(game, object + 0x14u));
        put_float(game, frame.at(0xCu), kept_z);
        if ((flags & 0x200u) != 0u) {
            // Bounce against the plane, then recompute the height.
            put(game, frame.at(0x10u), 0u);
            put(game, frame.at(0x14u), 0u);
            put(game, frame.at(0x18u), 0u);
            const u32 bounced = func_088F6C78(game, inner, frame.at(0x10u), object + 0x1Cu, emitter, state + 0x1Cu,
                                              float_of(0x3E19999Au), step);
            func_088F6804(game, object, inner, step);
            const float height = func_088F67C0(game, state + 0x1Cu, float_at(game, object), float_at(game, object + 8u));
            put_float(game, object + 4u, height + psp_mul(float_at(game, object + 0x2Cu), 0.5f));
            if (bounced != 0u) put(game, object + 0x100u, word(game, object + 0x100u) & ~0x100u);
        } else {
            // Free flight; a step that crosses the plane is split at the crossing.
            const float source_height = float_at(game, emitter + 4u);
            const float ratio = source_height / float_at(game, object + 0x1Cu);
            const float strength = float_at(game, state + 0x18u);
            const float seed = mul_from(source_height, strength);
            const float spread = psp_mul(float_at(game, emitter), 1.0f - ratio);
            func_088F6A74(game, inner, seed, spread, step);
            func_088F6804(game, object, inner, step);
            if (func_088F7B48(game, object, frame.at(0x1Cu), state + 0x1Cu) != 0u) {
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
                put_float(game, object + 8u, float_at(game, frame.at(0x24u)));
                put_float(game, object + 0xCu, float_at(game, frame.at(0x28u)));
                put_float(game, object, float_at(game, frame.at(0x1Cu)));
                step = step - remaining;
                put_float(game, object + 4u, float_at(game, frame.at(0x20u)));
                func_088F6804(game, object, inner, remaining);
                put_float(game, object + 0x10u, float_at(game, frame.at(0x4u)));
                put_float(game, inner + 4u, float_at(game, frame.at(0x8u)));
                put_float(game, inner + 8u, kept_z);
                func_088F6A74(game, inner, seed, spread, float_at(game, frame.at(0u)));
                func_088F66F8(game, state + 0x1Cu, inner);
                if (func_088F77F4(game, inner, float_of(0x3F666666u), float_of(0x3F333333u), float_of(0x3E800000u)) != 0u) {
                    put(game, object + 0x100u, word(game, object + 0x100u) | 0x200u);
                }
                func_088F6A74(game, inner, seed, spread, step);
                func_088F6804(game, object, inner, step);
                const u32 crossed = func_088F7B48(game, object, frame.at(0x1Cu), state + 0x1Cu);
                flags = word(game, object + 0x100u);
                if (crossed != 0u) {
                    flags |= 0x200u;
                    put(game, object + 0x100u, flags);
                }
                if ((flags & 0x200u) != 0u) {
                    const float height = func_088F67C0(game, state + 0x1Cu, float_at(game, object), float_at(game, object + 8u));
                    put_float(game, object + 4u, height + psp_mul(float_at(game, object + 0x2Cu), 0.5f));
                }
            }
        }
    }

    // The age is past the lifetime: clear flag 0x100.
    if (float_at(game, state) < float_at(game, object + 0x30u)) put(game, object + 0x100u, word(game, object + 0x100u) & ~0x100u);
}

} // namespace gt::game
