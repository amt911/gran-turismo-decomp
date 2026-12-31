// Structured rewrites of functions from 08898D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills the four words of buffer with 0xDEADBEEF, asks 0x088F93EC(self) for a count, calls virtual +0x40 of the object
// at self->+0x40 with (object, count), and returns 0x08898874(x) + buffer.
GT_FUNCTION(0x08898D30u, save_selection_to_buffer, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08898D30_1> buffer, u32 x)) {
    GT_FRAME(0x10u);
    for (u32 i = 0u; i < 4u; ++i) buffer->f0[i] = 0xDEADBEEFu;
    const u32 count = get_selection_bytes(game, self, buffer + 0x10u);
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    call_virtual(game, object, 0x40u, {object, count});
    const u32 result = compute_aligned_total_size(game);
    return result + buffer;
}

// Builds a query from position and the caller's stack request, asks the provider at self->+0xC for a node, runs the query,
// and writes the vector and the distance to out_vec / out_distance. Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x0889914Cu, Class_08CC2220_query_provider_node_distance, Word, (Game &game, Ptr<Object_08898FF8> self, u32 spare_arg, Ptr<Vector3> position, Ptr<Object_0889914C_3> out_vec, Ptr<float> out_distance)) {
    GT_FRAME(0x90u);
    Ptr<Object_08865F04_2> holder = self->slot_list;
    u32 spare = spare_arg;
    const Ptr<Object_088C4D5C> shape = word(game, holder + 0x38u);
    float along = 0.0f;
    if (shape != 0u) {
        const float x = position->x;
        const float z = position->z + 0.5f;
        const float y = -position->y;
        put(game, frame.at(0u), 0xFFFFFFFFu);
        put(game, frame.at(4u), 0xFFFFFFFFu);
        put_float(game, frame.at(0xCu), z);
        put_float(game, frame.at(8u), x);
        put_float(game, frame.at(0x10u), y);
        const Ptr<Object_088983DC_table_v2> table = shape->method_table;
        along = call_pointer(game, table->f8, {shape, frame.at(0u)}).f0;
        holder = self->slot_list;
        spare = frame.at(0u);
    }
    const u32 provider = call_virtual(game, holder, 0x2Cu, {holder, spare, 0u}).v0;
    if (provider == 0u) {
        return 0u;
    }
    const u32 query = call_virtual(game, provider, 0x1Cu, {provider}).v0;
    if (call_virtual(game, provider, 0x18u, {provider, 5u}).v0 == 0u) {
        return 0u;
    }
    const float x = position->x;
    const float y = position->y;
    const float z = position->z;
    put(game, frame.at(0u), 0x55u);
    put(game, frame.at(8u), 5u);
    put_float(game, frame.at(0x10u), along);
    put_float(game, frame.at(0x28u), x);
    put_float(game, frame.at(0x2Cu), y);
    put_float(game, frame.at(0x30u), z);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x14u), 0u);
    call_virtual(game, query, 8u, {query, provider, frame.at(0u)});
    if (out_vec == 0u || out_distance == 0u) {
        return 0u;
    }
    const Ptr<Object_0889914C_point> point = word(game, frame.at(0x4Cu));
    if (point == 0u) {
        return 0u;
    }
    const float vec_y = float_at(game, frame.at(0x38u));
    const float vec_x = float_at(game, frame.at(0x34u));
    out_vec->y = vec_y;
    out_vec->x = vec_x;
    float distance = 0.0f;
    if (point->f0 != 0u) {
        const float px = position->x;
        const float py = position->y;
        distance = point->distance;
        const float dx = float_at(game, frame.at(0x28u)) - px;
        const float dy = float_at(game, frame.at(0x2Cu)) - py;
        const float length = sqrt_or_zero(game, dx * dx + dy * dy);
        if (0.0f < length) {
            const float cross = dx * out_vec->y - dy * out_vec->x;
            if (0.0f < cross) {
                if (0.0f < distance && distance < length) {
                    return 0u;
                }
                distance -= length;
            } else {
                if (distance < 0.0f && -length < distance) {
                    return 0u;
                }
                distance += length;
            }
        }
    }
    *out_distance = distance;
    return 1u;
}

// Calls virtual +0x44 of object; if it returns a child, calls virtual +8 of the child (its f0) and calls 0x08B56128 with
// (f12 = f0 * 57.2958f). Leaves v0 untouched when the first call returns null.
GT_FUNCTION(0x08899D84u, rotate_x_by_child_angle, Void, (Game &game, Ptr<Object_08899D84> object, u32 index)) {
    float value;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08899D84_child> child = call_virtual(game, object, 0x44u, {object, index}).v0;
        if (child == 0u) return;
        const Ptr<Object_08899D84_table> table = child->table;
        low_word_before(game, table);
        value = call_address(game, table->rotate_x_method, {child}).f0;
    }
    render::rotate_x(game, value * float_of(0x42652EE0u));
}

} // namespace gt::game
