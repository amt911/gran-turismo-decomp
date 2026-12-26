// Structured rewrites of functions from 08B5293C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5293C {

using namespace gt::game::structured;

namespace {

// Appends to the display list at state+0x5C the four GE words that draw the vertices at `vertices` (BASE, VADDR, the
// vertex type and the primitive), moves the write pointer past them and returns where they were written.
static u32 append_draw_644(Runtime &rt, u32 state, u32 vertices, u32 vertex_type, u32 primitive) {
    const u32 packet = word(rt, state + 0x5Cu);
    put(rt, packet, 0x10000000u | ((vertices >> 24) << 16));
    put(rt, packet + 4u, 0x01000000u | (vertices & 0x00FFFFFFu));
    put(rt, packet + 8u, vertex_type);
    put(rt, packet + 0xCu, primitive);
    put(rt, state + 0x5Cu, packet + 0x10u);
    return packet;
}

} // namespace

} // namespace st_08B5293C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B5293C;

// Stores a rectangle in the object a0: the origin (a1, a2) at +0x10/+0x14 and the far corner origin + (a3, t0) at
// +0x18/+0x1C.
GT_FUNCTION(0x08B5293Cu, func_08B5293C, Void, (Game &game, u32 object, u32 x, u32 y, u32 a3, u32 a4)) {
    const u32 right = x + a3;
    const u32 bottom = y + a4;
    put(game, object + 0x1Cu, bottom);
    put(game, object + 0x18u, right);
    put(game, object + 0x10u, x);
    put(game, object + 0x14u, y);
}

// Uploads a texture for the graphics object a0 (a1 = size, a2 = data, t0 = kind, t3 = flags, ninth argument on the stack).
// Returns 0 when 0x08B52870 refuses, else 1.
GT_FUNCTION(0x08B52B70u, func_08B52B70, Word, (Game &game, u32 object, u32 size, u32 data, u32, u32 kind, u32, u32, u32 flags)) {
    Frame frame(game, 0x20u);
    const u32 library = object + 0x20u;
    const u32 rounded_size = (size + 0x3Fu) & ~0x3Fu;
    const u32 accepted = func_08B52870(game, object, size, data, kind);
    if (accepted == 0u) {
        return 0u;
    }
    func_08B54808(game, library);
    const u32 scale = kind == 3u ? 4u : 2u;
    const u32 bytes = scale * rounded_size;
    const u32 format = kind != 0xBu ? kind : 0u;
    func_08B5236C(game, library, word(game, object), format, 0u, size, data, 0u, bytes);
    for (u32 setting = 3u; setting <= 6u; ++setting) func_08B52560(game, library, setting, 1u);
    return 1u;
}

// Render state a0: pushes the words a1, a2, a3, t0 and the state's two words at +0x2C0 as vertex data below the pointer
// at +0x60, then appends the draw commands for them. Returns the address of the commands.
GT_FUNCTION(0x08B552ECu, func_08B552EC, Void, (Game &game, u32 state, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const u32 end = word(game, state + 0x60u);
    const u32 vertices = end - 0x20u;
    const u32 first_color = word(game, state + 0x2C0u);
    const u32 second_color = word(game, state + 0x2C4u);
    put(game, state + 0x60u, vertices);
    put(game, end - 0x20u, a3);
    put(game, end - 0x18u, a1);
    put(game, end - 4u, first_color);
    put(game, end - 0x10u, a4);
    put(game, end - 0xCu, second_color);
    put(game, end - 8u, a2);
    put(game, end - 0x1Cu, second_color);
    put(game, end - 0x14u, first_color);
    (void)(append_draw_644(game, state, vertices, 0x1280011Eu, 0x04060002u));
}

// Draws the line from the 3-float point a0 to the point a1 with the current colour: two vertices below the pointer at
// state+0x60 and their draw commands. Returns the address of the commands.
GT_FUNCTION(0x08B556C0u, func_08B556C0, Void, (Game &game, u32 from, u32 to)) {
    const u32 state = 0x08D6CE00u;
    Frame frame(game, 0x10u);
    const u32 dirty = word(game, state + 0x6Cu);
    if (dirty != 0u) func_08B59118(game, state, dirty);
    const u32 end = word(game, state + 0x60u);
    const u32 color = word(game, state + 0x2C4u);
    const u32 first = end - 0x20u;
    const u32 second = end - 0x10u;
    put(game, state + 0x60u, first);
    put(game, first, color);
    put_float(game, first + 4u, float_at(game, from));
    put_float(game, first + 8u, float_at(game, from + 4u));
    const float from_z = float_at(game, from + 8u);
    put(game, second, color);
    put_float(game, first + 0xCu, from_z);
    put_float(game, second + 4u, float_at(game, to));
    put_float(game, second + 8u, float_at(game, to + 4u));
    put_float(game, second + 0xCu, float_at(game, to + 8u));
    (void)(append_draw_644(game, state, first, 0x1200019Cu, 0x04010002u));
}

// Calls 0x08B566F8 on the command block 0x08D6D0E0 with a1, the low bytes of a2 and a3 as booleans, and a0 last.
GT_FUNCTION(0x08B56790u, func_08B56790, Void, (Game &game, u32 value, u32 a1, u32 a2, u32 a3)) {
    const u32 first_flag = (a2 & 0xFFu) != 0u ? 1u : 0u;
    const u32 second_flag = (a3 & 0xFFu) != 0u ? 1u : 0u;
    func_08B566F8(game, 0x08D6D0E0u, a1, first_flag, second_flag, value);
}

// Returns the 0x40-byte item a1 of the object a0 (item 15 is the one at +0x8C0). When the item's bit is pending in the
// mask at +0xD1C, clears it and refreshes the item first.
GT_FUNCTION(0x08B56EC0u, func_08B56EC0, Word, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x10u);
    const u32 item = object + index * 0x40u + 0x900u;
    const u32 bit = 1u << ((index + 0x10u) & 31u);
    if (index == 0xFu) {
        return object + 0x8C0u;
    }
    const u32 pending = word(game, object + 0xD1Cu);
    if ((bit & pending) != 0u) {
        put(game, object + 0xD1Cu, pending & ~bit);
        const u32 source = func_08B56E20(game, object, index);
        func_08B57F2C(game, item, source);
    }
    return item;
}

// Handles the settings commands 6..10 (a1) for slot a0 - 0x65; f12 is the value of command 7, which sets the slot's flag
// byte (0 when the value equals the constant at 0x08CB61C4) and raises the state's dirty bit 0x400.
GT_FUNCTION(0x08B57968u, func_08B57968, Void, (Game &game, u32 a0, u32 a1, float value)) {
    const u32 command = a1 - 6u;
    const u32 index = a0 - 0x65u;
    const u32 state = 0x08D6CE00u;
    {
        Frame frame(game, 0x10u);
        if (command >= 5u) {
            return;
        }
        if (command == 1u) {
            const u32 enabled = state + index * 0x28u + 0x1C1u;
            if (value == float_at(game, 0x08CB61C4u)) {
                put8(game, enabled, 0u);
            } else {
                put8(game, enabled, 1u);
                // a0 still holds this case's own address, taken from the jump table.
                const float scaled = func_08B58178(game, value);
                func_08B577F8(game, state, 0x8Bu, index, scaled);
            }
            const u32 dirty = word(game, state + 0x6Cu) | 0x400u;
            put(game, state + 0x6Cu, dirty);
            return;
        }
    }
      // the jump-table entry's address
    if (command == 0u) {
        func_08B577F8(game, state, 0x87u, index, value);
    } else if (command == 2u) {
        func_08B57938(game, state, 0x7Bu, index, value);
    } else if (command == 3u) {
        func_08B57938(game, state, 0x7Cu, index, value);
    } else {
        func_08B57938(game, state, 0x7Du, index, value);
    }
}

// Restarts the display list for the object a0 (or, when a0 is null, the one the graphics state keeps at +0x2D4) and
// stores what 0x08C7AC40 answers at state+0x34.
GT_FUNCTION(0x08B58E84u, func_08B58E84, Void, (Game &game, u32 a0)) {
    u32 object = a0;
    const u32 state = 0x08D6CE00u;
    Frame frame(game, 0x10u);
    if (object == 0u) object = word(game, state + 0x2D4u);
    call_address(game, 0x08C7AAD8u, {a0});
    call_address(game, 0x08C7AC48u, {0u});
    const u32 list_id = call_address(game, 0x08C7AC40u, {word(game, object + 8u), 0u, word(game, state + 0x30u), 0u}).v0;
    put(game, state + 0x34u, list_id);
}

// Looks up the slot of value a1 in the table a0; unless it is 0xFF, prepares that record and returns its word at
// table + slot * 16 + 8. Returns 0 for slot 0xFF.
GT_FUNCTION(0x08B5A270u, func_08B5A270, Word, (Game &game, u32 table, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 slot = func_08B5A018(game, table, a1);
    u32 result = 0u;
    if (slot != 0xFFu) {
        func_08B59B38(game, table, table + 0x202u, 2u, slot);
        result = word(game, table + slot * 16u + 8u);
    }
    return result;
}

// Shuts down the graphics library (state block 0x08D6CE00) and clears the byte at 0x08D6E0F0.
GT_FUNCTION(0x08B5A4FCu, func_08B5A4FC, Word, (Game &game)) {
    u32 result = 0u;
    const u32 state = 0x08D6CE00u;
    Frame frame(game, 0x10u);
    call_address(game, 0x08C7AA38u, {state});
    call_address(game, 0x08C7AC28u, {word(game, state + 0x30u)});
    result = func_08B84B5C(game, word(game, state + 0x24u), 0u, 0u);
    put8(game, 0x08D6E0F0u, 0u);
    return result;
}

// Draws with the current colour between the 2D points a0 and a1 (two floats each, z = 0): two vertices below the pointer
// at state+0x60 and their draw commands. Returns the address of the commands.
GT_FUNCTION(0x08B5A878u, func_08B5A878, Word, (Game &game, u32 from, u32 to)) {
    const u32 state = 0x08D6CE00u;
    Frame frame(game, 0x10u);
    const u32 dirty = word(game, state + 0x6Cu);
    if (dirty != 0u) func_08B59118(game, state, dirty);
    const u32 end = word(game, state + 0x60u);
    const u32 color = word(game, state + 0x2C4u);
    const u32 first = end - 0x20u;
    const u32 second = end - 0x10u;
    put(game, state + 0x60u, first);
    put(game, first, color);
    put_float(game, first + 4u, float_at(game, from));
    const float from_y = float_at(game, from + 4u);
    put(game, first + 0xCu, 0u);
    put_float(game, first + 8u, from_y);
    put(game, second, color);
    put_float(game, second + 4u, float_at(game, to));
    const float to_y = float_at(game, to + 4u);
    put(game, second + 0xCu, 0u);
    put_float(game, second + 8u, to_y);
    return append_draw_644(game, state, first, 0x1200019Cu, 0x04060002u);
}

} // namespace gt::game
