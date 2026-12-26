// Structured rewrites of functions from 08898D30 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills the four words of buffer with 0xDEADBEEF, asks 0x088F93EC(self) for a count, calls virtual +0x40 of the object
// at self->+0x40 with (object, count), and returns 0x08898874(x) + buffer.
GT_FUNCTION(0x08898D30u, func_08898D30, Word, (Game &game, u32 self, u32 buffer, u32 x)) {
    Frame frame(game, 0x10u);
    for (u32 i = 0u; i < 4u; ++i) put(game, buffer + i * 4u, 0xDEADBEEFu);
    const u32 count = func_088F93EC(game, self, buffer + 0x10u);
    const u32 object = word(game, self + 0x40u);
    call_virtual(game, object, 0x40u, {object, count});
    const u32 result = func_08898874(game);
    return result + buffer;
}

// Builds a query from position and the caller's stack request, asks the provider at self->+0xC for a node, runs the query,
// and writes the vector and the distance to out_vec / out_distance. Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x0889914Cu, func_0889914C, Word, (Game &game, u32 self, u32 spare_arg, u32 position, u32 out_vec, u32 out_distance)) {
    Frame frame(game, 0x90u);
    u32 holder = word(game, self + 0xCu);
    u32 spare = spare_arg;
    const u32 shape = word(game, holder + 0x38u);
    float along = 0.0f;
    if (shape != 0u) {
        const float x = float_at(game, position);
        const float z = float_at(game, position + 8u) + 0.5f;
        const float y = -float_at(game, position + 4u);
        put(game, frame.at(0u), 0xFFFFFFFFu);
        put(game, frame.at(4u), 0xFFFFFFFFu);
        put_float(game, frame.at(0xCu), z);
        put_float(game, frame.at(8u), x);
        put_float(game, frame.at(0x10u), y);
        const u32 table = word(game, shape);
        along = call_pointer(game, word(game, table + 8u), {shape, frame.at(0u)}).f0;
        holder = word(game, self + 0xCu);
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
    const float x = float_at(game, position);
    const float y = float_at(game, position + 4u);
    const float z = float_at(game, position + 8u);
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
    const u32 point = word(game, frame.at(0x4Cu));
    if (point == 0u) {
        return 0u;
    }
    const float vec_y = float_at(game, frame.at(0x38u));
    const float vec_x = float_at(game, frame.at(0x34u));
    put_float(game, out_vec + 4u, vec_y);
    put_float(game, out_vec, vec_x);
    float distance = 0.0f;
    if (u8_at(game, point) != 0u) {
        const float px = float_at(game, position);
        const float py = float_at(game, position + 4u);
        distance = float_at(game, point + 0x18u);
        const float dx = float_at(game, frame.at(0x28u)) - px;
        const float dy = float_at(game, frame.at(0x2Cu)) - py;
        const float length = func_08B49D7C(game, dx * dx + dy * dy);
        if (0.0f < length) {
            const float cross = dx * float_at(game, out_vec + 4u) - dy * float_at(game, out_vec);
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
    put_float(game, out_distance, distance);
    return 1u;
}

// Calls virtual +0x44 of object; if it returns a child, calls virtual +8 of the child (its f0) and calls 0x08B56128 with
// (f12 = f0 * 57.2958f). Leaves v0 untouched when the first call returns null.
GT_FUNCTION(0x08899D84u, func_08899D84, Void, (Game &game, u32 object, u32 a1)) {
    float value;
    {
        Frame frame(game, 0x10u);
        const u32 child = call_virtual(game, object, 0x44u, {object, a1}).v0;
        if (child == 0u) return;
        const u32 table = word(game, child);
        low_word_before(game, table);
        value = call_address(game, word(game, table + 8u), {child}).f0;
    }
    func_08B56128(game, value * float_of(0x42652EE0u));
}

} // namespace gt::game
