// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// Copies a four-float vector from one guest address to another.
void copy_quad(Game &game, u32 from, u32 to) {
    for (u32 offset = 0u; offset < 16u; offset += 4u) put(game, to + offset, word(game, from + offset));
}

// Advances the curve's control vectors three times through probe_surface_contact, using the interpolation modes in the frame.
void load_control_vectors(Game &game, u32 curve, const Frame &frame, float start) {
    const u32 low = word(game, curve + 0x30u);
    const u32 high = word(game, curve + 0x34u);
    const u64 first = probe_surface_contact(game, curve, word(game, frame.at(0xC4u)), low, high,
                                     frame.at(0x70u), frame.at(0x90u), 0.0f, start);
    put(game, curve + 0x30u, static_cast<u32>(first));
    put(game, curve + 0x34u, static_cast<u32>(first >> 32));
    const u64 second = probe_surface_contact(game, curve, word(game, frame.at(0xC0u)),
                                      static_cast<u32>(first), static_cast<u32>(first >> 32),
                                      frame.at(0x80u), 0u, 0.0f, start);
    put(game, curve + 0x30u, static_cast<u32>(second));
    put(game, curve + 0x34u, static_cast<u32>(second >> 32));
    const float next_start = start + 1.0f;
    const u64 third = probe_surface_contact(game, curve, word(game, frame.at(0xC4u)),
                                     static_cast<u32>(second), static_cast<u32>(second >> 32),
                                     frame.at(0x60u), 0u, 0.0f, next_start);
    put(game, curve + 0x30u, static_cast<u32>(third));
    put(game, curve + 0x34u, static_cast<u32>(third >> 32));
}

// Writes 21 samples of the spline mesh by stepping the frame vectors through the helper functions.
void write_samples(Game &game, u32 curve, const Frame &frame, u32 difference, u32 step, u32 offset, u32 samples, u32 row) {
    copy_quad(game, frame.at(0x80u), frame.at(difference));
    subtract_vector4(game, frame.at(difference), frame.at(difference), frame.at(0x70u));
    const u32 direction = frame.at(0xA0u);
    copy_quad(game, frame.at(difference), direction);
    const float length = get_squared_length_vector4(game, direction);
    const float spacing = std::sqrt(length) / 20.0f;
    const float length_again = get_squared_length_vector4(game, direction);
    scale_vector4(game, direction, 1.0f / std::sqrt(length_again));
    const u32 point = frame.at(0xB0u);
    for (s32 index = 0; index < 21; ++index) {
        copy_quad(game, direction, frame.at(step));
        scale_vector4(game, frame.at(step), spacing);
        copy_quad(game, frame.at(step), frame.at(offset));
        scale_vector4(game, frame.at(offset), static_cast<float>(index));
        copy_quad(game, frame.at(0x70u), point);
        add_vector4(game, point, point, frame.at(offset));
        const u64 next = snap_point_to_surface(game, curve, row, word(game, curve + 0x30u),
                                        word(game, curve + 0x34u), point);
        const u32 entry = samples + static_cast<u32>(index) * 0x18u;
        const u32 x = word(game, point);
        const float y = float_at(game, point + 4u) + float_of(0x3D4CCCCDu);
        const u32 z = word(game, point + 8u);
        put(game, curve + 0x30u, static_cast<u32>(next));
        put(game, curve + 0x34u, static_cast<u32>(next >> 32));
        put(game, entry, x);
        put_float(game, entry + 4u, y);
        put(game, entry + 8u, z);
    }
}

} // namespace

// Fills two interleaved runs of 21 points of a spline mesh in the curve (a0) at +0xAB0, for row a1 and column a2, from
// parameter f12 and from f12 + 0.3. The object at curve+0xC says which interpolation modes it supports.
GT_FUNCTION(0x088CAC4Cu, fill_spline_mesh_points, Void, (Game &game, Ptr<Object_088C969C> curve, u32 row, u32 column, float start)) {
    Frame frame(game, 0x110u);
    const auto supports = [&](u32 mode) {
        const u32 provider = curve->world;
        return call_virtual(game, provider, 0x18u, {provider, mode}).v0 != 0u;
    };
    put(game, frame.at(0xC4u), 9u);
    if (!supports(9u)) {
        put(game, frame.at(0xC4u), 2u);
        const bool supported = supports(2u);
        put(game, frame.at(0xC4u), supported ? word(game, frame.at(0xC4u)) : 6u);
    }
    put(game, frame.at(0xC0u), 8u);
    if (!supports(8u)) {
        put(game, frame.at(0xC0u), 1u);
        const bool supported = supports(1u);
        put(game, frame.at(0xC0u), supported ? word(game, frame.at(0xC0u)) : 6u);
    }

    const Ptr<Object_088CAC4C_samples> samples = curve + 0xAB0u + column * 504u + row * 1008u;
    load_control_vectors(game, curve, frame, start);
    write_samples(game, curve, frame, 0x50u, 0x30u, 0x40u, samples, row);
    load_control_vectors(game, curve, frame, start + float_of(0x3E99999Au));
    write_samples(game, curve, frame, 0x20u, 0x00u, 0x10u, samples + 0xCu, row);
}

} // namespace gt::game
