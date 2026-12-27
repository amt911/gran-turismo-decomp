// Functions that share the helpers of this file.
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/shared.hpp"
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
GT_FUNCTION(0x088D351Cu, func_088D351C, Void, (Game &game, Ptr<Object_088D351C> result, Ptr<Object_088C9544_1> holder, Ptr<Object_088D351C_2> from, Ptr<Object_088D351C_3> to)) {
    const Ptr<Vector3> side = address_of(result->fC);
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

    result->f0.x = 0.0f;
    result->f0.y = 0.0f;
    result->f0.z = 0.0f;
    result->fC.x = 0.0f;
    side->y = 0.0f;
    side->z = 0.0f;
    result->f2C = 0u;
    if (func_088DB5C4(game, holder->f0) == 0u) return;
    copy_vector(game, sum, from);
    put(game, query + 4u, 0xFFFFFFFFu);
    put(game, query, 0u);
    func_08B4AA34(game, sum, sum, address_of(to->f0));
    copy_vector(game, middle, sum);
    func_08B4A5E8(game, middle, 0.5f);
    put_float(game, middle + 4u, float_at(game, middle + 4u) + 2.0f);
    const Ptr<Object_08898918_1> ground_owner = func_088DB5C4(game, holder->f0);
    if (func_088FAB84(game, ground_owner, ground, middle) == 0u) return;
    const Ptr<Object_088FAD1C_1> list_owner = func_088DB5C4(game, holder->f0);
    func_088FAD1C(game, found, list_owner, query);
    Ptr<s16> cursor = word(game, found + 4u);
    const Ptr<Object_088D351C_vertices> vertices = word(game, found);
    const u32 end = word(game, found + 8u);
    put(game, direction_slot, result + 0x18u);
    put(game, list, vertices);
    put(game, list + 4u, cursor);
    put(game, list + 8u, end);

    while (cursor < end && vertices != 0u) {
        const s32 index = *cursor;
        ++cursor;
        const u32 vertex = vertices + (static_cast<u32>(index) << 4);
        const s32 link = vertices->f0[index].fC;
        u32 next = vertex + 0x10u;
        if (link < 0) next += static_cast<u32>(link) << 4;

        put_float(game, sweep, to->f0 - from->f0);
        put_float(game, sweep + 4u, to->f8 - from->f8);
        put_float(game, edge, float_at(game, next) - vertices->f0[index].f0);
        put_float(game, edge + 4u, float_at(game, next + 8u) - vertices->f0[index].f8);
        const float denominator = func_08B4ABEC(game, sweep, edge);
        if (denominator == 0.0f) continue;
        put_float(game, relative, vertices->f0[index].f0 - from->f0);
        put_float(game, relative + 4u, vertices->f0[index].f8 - from->f8);
        const float along_sweep = func_08B4ABEC(game, relative, sweep);
        const float along_edge = func_08B4ABEC(game, relative, edge);
        const float fraction = along_edge / denominator;
        if (fraction <= 0.0f) continue;
        const float across = along_sweep / denominator;
        if (1.0f <= fraction) continue;
        if (across <= 0.0f) continue;
        if (1.0f <= across) continue;

        result->f2C = 1u;
        copy_vector(game, offset, to);
        func_08B4AA68(game, offset, offset, address_of(from->f0));
        copy_vector(game, result, offset);
        func_08B4A5E8(game, address_of(result->f0.x), fraction);
        result->f28 = fraction;
        const float length = std::sqrt(func_08B4A720(game, address_of(result->f0)));
        result->f24 = length;
        func_08B4AA34(game, address_of(result->f0.x), address_of(result->f0.x), address_of(from->f0));

        const float edge_z = float_at(game, edge + 4u);
        const float edge_x = float_at(game, edge);
        side->y = 0.0f;
        side->z = edge_x;
        side->x = -edge_z;
        const float side_length = std::sqrt(func_08B4A720(game, side));
        func_08B4A5E8(game, address_of(side->x), 1.0f / side_length);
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
        result->f18 = -x;
        const Ptr<Object_088D351C_direction> direction = word(game, direction_slot);
        direction->f8 = -z;
        direction->f4 = -y;
        put_float(game, normal + 4u, y);
        put_float(game, normal + 8u, z);
        break;
    }
}

} // namespace gt::game
