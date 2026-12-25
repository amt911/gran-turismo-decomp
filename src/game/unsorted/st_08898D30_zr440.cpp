// Structured rewrites of functions from 08898D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08898D30_zr440 {

using namespace gt::game::structured;

// Fills the four words of buffer with 0xDEADBEEF, asks 0x088F93EC(self) for a count, calls virtual +0x40 of the object
// at self->+0x40 with (object, count), and returns 0x08898874(x) + buffer.
void func_08898D30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 x = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    for (u32 i = 0u; i < 4u; ++i) put(rt, buffer + i * 4u, 0xDEADBEEFu);
    const u32 count = call(rt, ctx, 0x088F93ECu, {self, buffer + 0x10u, x, argument(ctx, 3)});
    const u32 object = word(rt, self + 0x40u);
    call_virtual(rt, ctx, object, 0x40u, {object, count});
    const u32 result = call(rt, ctx, 0x08898874u, {x});
    give(ctx, result + buffer);
}

// Builds a query from position and the caller's stack request, asks the provider at self->+0xC for a node, runs the query,
// and writes the vector and the distance to out_vec / out_distance. Returns 1 on success, 0 otherwise.
void func_0889914C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = argument(ctx, 0);
    const u32 spare_arg = argument(ctx, 1);
    const u32 position = argument(ctx, 2);
    const u32 out_vec = argument(ctx, 3);
    const u32 out_distance = argument(ctx, 4);
    u32 holder = word(rt, self + 0xCu);
    u32 spare = spare_arg;
    const u32 shape = word(rt, holder + 0x38u);
    float along = 0.0f;
    if (shape != 0u) {
        const float x = float_at(rt, position);
        const float z = float_at(rt, position + 8u) + 0.5f;
        const float y = -float_at(rt, position + 4u);
        put(rt, frame.at(0u), 0xFFFFFFFFu);
        put(rt, frame.at(4u), 0xFFFFFFFFu);
        put_float(rt, frame.at(0xCu), z);
        put_float(rt, frame.at(8u), x);
        put_float(rt, frame.at(0x10u), y);
        const u32 table = word(rt, shape);
        along = call_float(rt, ctx, word(rt, table + 8u), {shape, frame.at(0u)});
        holder = word(rt, self + 0xCu);
        spare = frame.at(0u);
    }
    const u32 provider = call_virtual(rt, ctx, holder, 0x2Cu, {holder, spare, 0u});
    if (provider == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 query = call_virtual(rt, ctx, provider, 0x1Cu, {provider});
    if (call_virtual(rt, ctx, provider, 0x18u, {provider, 5u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const float x = float_at(rt, position);
    const float y = float_at(rt, position + 4u);
    const float z = float_at(rt, position + 8u);
    put(rt, frame.at(0u), 0x55u);
    put(rt, frame.at(8u), 5u);
    put_float(rt, frame.at(0x10u), along);
    put_float(rt, frame.at(0x28u), x);
    put_float(rt, frame.at(0x2Cu), y);
    put_float(rt, frame.at(0x30u), z);
    put(rt, frame.at(4u), 0u);
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x14u), 0u);
    call_virtual(rt, ctx, query, 8u, {query, provider, frame.at(0u)});
    if (out_vec == 0u || out_distance == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 point = word(rt, frame.at(0x4Cu));
    if (point == 0u) {
        give(ctx, 0u);
        return;
    }
    const float vec_y = float_at(rt, frame.at(0x38u));
    const float vec_x = float_at(rt, frame.at(0x34u));
    put_float(rt, out_vec + 4u, vec_y);
    put_float(rt, out_vec, vec_x);
    float distance = 0.0f;
    if (u8_at(rt, point) != 0u) {
        const float px = float_at(rt, position);
        const float py = float_at(rt, position + 4u);
        distance = float_at(rt, point + 0x18u);
        const float dx = float_at(rt, frame.at(0x28u)) - px;
        const float dy = float_at(rt, frame.at(0x2Cu)) - py;
        const float length = call_float(rt, ctx, 0x08B49D7Cu, {}, {dx * dx + dy * dy});
        if (0.0f < length) {
            const float cross = dx * float_at(rt, out_vec + 4u) - dy * float_at(rt, out_vec);
            if (0.0f < cross) {
                if (0.0f < distance && distance < length) {
                    give(ctx, 0u);
                    return;
                }
                distance -= length;
            } else {
                if (distance < 0.0f && -length < distance) {
                    give(ctx, 0u);
                    return;
                }
                distance += length;
            }
        }
    }
    put_float(rt, out_distance, distance);
    give(ctx, 1u);
}

// Calls virtual +0x44 of object; if it returns a child, calls virtual +8 of the child (its f0) and calls 0x08B56128 with
// (f12 = f0 * 57.2958f). Leaves v0 untouched when the first call returns null.
void func_08899D84(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    float value;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 child = call_virtual(rt, ctx, object, 0x44u, {object});
        if (child == 0u) return;
        const u32 table = word(rt, child);
        give(ctx, table);
        value = call_float(rt, ctx, word(rt, table + 8u), {child});
    }
    call(rt, ctx, 0x08B56128u, {}, {value * float_of(0x42652EE0u)});
}

} // namespace st_08898D30_zr440
} // namespace gt::game

GT_DECOMP(0x08898D30u, gt::game::st_08898D30_zr440::func_08898D30, gt::ReturnKind::Word);
GT_DECOMP(0x0889914Cu, gt::game::st_08898D30_zr440::func_0889914C, gt::ReturnKind::Word);
GT_DECOMP(0x08899D84u, gt::game::st_08898D30_zr440::func_08899D84, gt::ReturnKind::Word);
