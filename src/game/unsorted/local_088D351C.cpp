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
GT_FUNCTION(0x088D351Cu, sweep_against_track_edges, Void, (Game &game, Ptr<Object_088D351C> result, Ptr<Object_088C9544_1> holder, Ptr<Object_088D351C_2> from, Ptr<Object_088D351C_3> to)) {
    const Ptr<Vector3> side = address_of(result->fC);
    GT_FRAME(0x110u);
    const u32 relative = frame.at(0u);    // 2D: edge start - from
    GT_LOCAL(float[2], sweep, 8u);       // 2D: to - from
    const u32 edge = frame.at(0x10u);     // 2D: edge end - edge start
    GT_LOCAL(float[3], projected, 0x18u);  // the unit normal, projected
    GT_LOCAL(float, offset, 0x24u);
    GT_LOCAL(float, sum, 0x30u);
    GT_LOCAL(Vector3, middle, 0x3Cu);
    GT_LOCAL(u32[3], list, 0x48u);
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
    if (func_088DB5C4(game, holder->course) == 0u) return;
    copy_vector(game, address_of(sum), from);
    put(game, query + 4u, 0xFFFFFFFFu);
    put(game, query, 0u);
    add_vector3(game, &sum, &sum, address_of(to->x));
    copy_vector(game, address_of(middle), address_of(sum));
    scale_vector3(game, &middle.x, 0.5f);
    middle.y = middle.y + 2.0f;
    const Ptr<Object_08898918_1> ground_owner = func_088DB5C4(game, holder->course);
    if (cast_down_to_floor(game, ground_owner, ground, &middle) == 0u) return;
    const Ptr<Object_088FAD1C_1> list_owner = func_088DB5C4(game, holder->course);
    get_entry_index_range_2(game, found, list_owner, query);
    Ptr<s16> cursor = word(game, found + 4u);
    const Ptr<Object_088D351C_vertices> vertices = word(game, found);
    const u32 end = word(game, found + 8u);
    put(game, direction_slot, result + 0x18u);
    list[0] = vertices;
    list[1] = cursor;
    list[2] = end;

    while (cursor < end && vertices != 0u) {
        const s32 index = *cursor;
        ++cursor;
        const u32 vertex = vertices + (static_cast<u32>(index) << 4);
        const s32 link = vertices->vertex_entries[index].fC;
        u32 next = vertex + 0x10u;
        if (link < 0) next += static_cast<u32>(link) << 4;

        sweep[0] = to->x - from->f0;
        sweep[1] = to->f8 - from->f8;
        put_float(game, edge, float_at(game, next) - vertices->vertex_entries[index].f0);
        put_float(game, edge + 4u, float_at(game, next + 8u) - vertices->vertex_entries[index].f8);
        const float denominator = cross_vector2(game, pointer_cast<Object_088AB868_2>(&sweep[0]), edge);
        if (denominator == 0.0f) continue;
        put_float(game, relative, vertices->vertex_entries[index].f0 - from->f0);
        put_float(game, relative + 4u, vertices->vertex_entries[index].f8 - from->f8);
        const float along_sweep = cross_vector2(game, relative, pointer_cast<Object_088AB868_2>(&sweep[0]));
        const float along_edge = cross_vector2(game, relative, edge);
        const float fraction = along_edge / denominator;
        if (fraction <= 0.0f) continue;
        const float across = along_sweep / denominator;
        if (1.0f <= fraction) continue;
        if (across <= 0.0f) continue;
        if (1.0f <= across) continue;

        result->f2C = 1u;
        copy_vector(game, address_of(offset), to);
        subtract_vector3(game, &offset, &offset, address_of(from->f0));
        copy_vector(game, result, address_of(offset));
        scale_vector3(game, address_of(result->f0.x), fraction);
        result->f28 = fraction;
        const float length = std::sqrt(get_squared_length_vector3(game, address_of(result->f0)));
        result->f24 = length;
        add_vector3(game, address_of(result->f0.x), address_of(result->f0.x), address_of(from->f0));

        const float edge_z = float_at(game, edge + 4u);
        const float edge_x = float_at(game, edge);
        side->y = 0.0f;
        side->z = edge_x;
        side->x = -edge_z;
        const float side_length = std::sqrt(get_squared_length_vector3(game, side));
        scale_vector3(game, address_of(side->x), 1.0f / side_length);
        copy_vector(game, normal, side);
        scale_vector2(game, &sweep[0], fraction - 1.0f);

        const float dot_x = psp_mul(float_at(game, normal), sweep[0]);
        const float dot_z = psp_mul(float_at(game, normal + 8u), sweep[1]);
        copy_vector(game, address_of(projected[0]), side);
        scale_vector3(game, &projected[0], dot_x + dot_z);
        const float x = projected[0];
        const float y = projected[1];
        const float z = projected[2];
        put_float(game, normal, x);
        result->f18 = -x;
        const Ptr<Object_088D351C_direction> direction = word(game, direction_slot);
        direction->z = -z;
        direction->y = -y;
        put_float(game, normal + 4u, y);
        put_float(game, normal + 8u, z);
        break;
    }
}

} // namespace gt::game
