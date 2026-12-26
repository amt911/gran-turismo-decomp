// Functions that share the helpers of this file.
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void copy_vector(Game &game, u32 destination, u32 source) {
    const u32 x = word(game, source);
    const u32 y = word(game, source + 4u);
    const u32 z = word(game, source + 8u);
    put(game, destination, x);
    put(game, destination + 4u, y);
    put(game, destination + 8u, z);
}

} // namespace

// Sweeps the segment from -> to against the edges of the track list found under its middle. For the first edge crossed it
// fills result: hit point (+0), side push (+0x18), distance (+0x24), fraction of the sweep (+0x28) and the hit flag (+0x2C).
GT_FUNCTION(0x088D351Cu, func_088D351C, Void, (Game &game, u32 result, u32 holder, u32 from, u32 to)) {
    const u32 side = result + 0xCu;
    Frame frame(game, 0x110u);
    const u32 relative = frame.at(0u);    // 2D: edge start - from
    const u32 sweep = frame.at(8u);       // 2D: to - from
    const u32 edge = frame.at(0x10u);     // 2D: edge end - edge start
    const u32 projected = frame.at(0x18u);  // the unit normal, projected
    const u32 offset = frame.at(0x24u);
    const u32 sum = frame.at(0x30u);
    const u32 middle = frame.at(0x3Cu);
    const u32 list = frame.at(0x48u);
    const u32 normal = frame.at(0x54u);
    const u32 ground = frame.at(0x60u);
    const u32 query = frame.at(0x90u);
    const u32 found = frame.at(0xA0u);
    const u32 direction_slot = frame.at(0xB0u);

    put(game, result, 0u);
    put(game, result + 4u, 0u);
    put(game, result + 8u, 0u);
    put(game, result + 0xCu, 0u);
    put(game, side + 4u, 0u);
    put(game, side + 8u, 0u);
    put8(game, result + 0x2Cu, 0u);
    if (func_088DB5C4(game, word(game, holder)) == 0u) return;
    copy_vector(game, sum, from);
    put(game, query + 4u, 0xFFFFFFFFu);
    put(game, query, 0u);
    func_08B4AA34(game, sum, sum, to);
    copy_vector(game, middle, sum);
    func_08B4A5E8(game, middle, 0.5f);
    put_float(game, middle + 4u, float_at(game, middle + 4u) + 2.0f);
    const u32 ground_owner = func_088DB5C4(game, word(game, holder));
    if (func_088FAB84(game, ground_owner, ground, middle) == 0u) return;
    const u32 list_owner = func_088DB5C4(game, word(game, holder));
    func_088FAD1C(game, found, list_owner, query);
    u32 cursor = word(game, found + 4u);
    const u32 vertices = word(game, found);
    const u32 end = word(game, found + 8u);
    put(game, direction_slot, result + 0x18u);
    put(game, list, vertices);
    put(game, list + 4u, cursor);
    put(game, list + 8u, end);

    while (cursor < end && vertices != 0u) {
        const s32 index = s16_at(game, cursor);
        cursor += 2u;
        const u32 vertex = vertices + (static_cast<u32>(index) << 4);
        const s32 link = s16_at(game, vertex + 0xCu);
        u32 next = vertex + 0x10u;
        if (link < 0) next += static_cast<u32>(link) << 4;

        put_float(game, sweep, float_at(game, to) - float_at(game, from));
        put_float(game, sweep + 4u, float_at(game, to + 8u) - float_at(game, from + 8u));
        put_float(game, edge, float_at(game, next) - float_at(game, vertex));
        put_float(game, edge + 4u, float_at(game, next + 8u) - float_at(game, vertex + 8u));
        const float denominator = func_08B4ABEC(game, sweep, edge);
        if (denominator == 0.0f) continue;
        put_float(game, relative, float_at(game, vertex) - float_at(game, from));
        put_float(game, relative + 4u, float_at(game, vertex + 8u) - float_at(game, from + 8u));
        const float along_sweep = func_08B4ABEC(game, relative, sweep);
        const float along_edge = func_08B4ABEC(game, relative, edge);
        const float fraction = along_edge / denominator;
        if (fraction <= 0.0f) continue;
        const float across = along_sweep / denominator;
        if (1.0f <= fraction) continue;
        if (across <= 0.0f) continue;
        if (1.0f <= across) continue;

        put8(game, result + 0x2Cu, 1u);
        copy_vector(game, offset, to);
        func_08B4AA68(game, offset, offset, from);
        copy_vector(game, result, offset);
        func_08B4A5E8(game, result, fraction);
        put_float(game, result + 0x28u, fraction);
        const float length = std::sqrt(func_08B4A720(game, result));
        put_float(game, result + 0x24u, length);
        func_08B4AA34(game, result, result, from);

        const float edge_z = float_at(game, edge + 4u);
        const float edge_x = float_at(game, edge);
        put_float(game, side + 4u, 0.0f);
        put_float(game, side + 8u, edge_x);
        put_float(game, side, -edge_z);
        const float side_length = std::sqrt(func_08B4A720(game, side));
        func_08B4A5E8(game, side, 1.0f / side_length);
        copy_vector(game, normal, side);
        func_08B4A560(game, sweep, fraction - 1.0f);

        const float dot_x = psp_mul(float_at(game, normal), float_at(game, sweep));
        const float dot_z = psp_mul(float_at(game, normal + 8u), float_at(game, sweep + 4u));
        copy_vector(game, projected, side);
        func_08B4A5E8(game, projected, dot_x + dot_z);
        const float x = float_at(game, projected);
        const float y = float_at(game, projected + 4u);
        const float z = float_at(game, projected + 8u);
        put_float(game, normal, x);
        put_float(game, result + 0x18u, -x);
        const u32 direction = word(game, direction_slot);
        put_float(game, direction + 8u, -z);
        put_float(game, direction + 4u, -y);
        put_float(game, normal + 4u, y);
        put_float(game, normal + 8u, z);
        break;
    }
}

} // namespace gt::game
