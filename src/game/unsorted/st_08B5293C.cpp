// Structured rewrites of functions from 08B5293C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Stores a rectangle in the object a0: the origin (a1, a2) at +0x10/+0x14 and the far corner origin + (a3, t0) at
// +0x18/+0x1C.
void func_08B5293C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    const u32 right = x + argument(ctx, 3);
    const u32 bottom = y + argument(ctx, 4);
    put(rt, object + 0x1Cu, bottom);
    put(rt, object + 0x18u, right);
    put(rt, object + 0x10u, x);
    put(rt, object + 0x14u, y);
}

// Uploads a texture for the graphics object a0 (a1 = size, a2 = data, t0 = kind, t3 = flags, ninth argument on the stack).
// Returns 0 when 0x08B52870 refuses, else 1.
void func_08B52B70(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 size = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 kind = argument(ctx, 4);
    const u32 flags = argument(ctx, 7);
    GuestFrame frame(ctx, 0x20u);
    const u32 ninth = word(rt, frame.at(0x20u));
    const u32 library = object + 0x20u;
    const u32 rounded_size = (size + 0x3Fu) & ~0x3Fu;
    const u32 accepted = call(rt, ctx, 0x08B52870u, {object, size, data, kind, flags, ninth});
    if (accepted == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B54808u, {library});
    const u32 scale = kind == 3u ? 4u : 2u;
    const u32 bytes = scale * rounded_size;
    const u32 format = kind != 0xBu ? kind : 0u;
    call(rt, ctx, 0x08B5236Cu, {library, word(rt, object), format, 0u, size, data, 0u, bytes});
    for (u32 setting = 3u; setting <= 6u; ++setting) call(rt, ctx, 0x08B52560u, {library, setting, 1u});
    give(ctx, 1u);
}

// Render state a0: pushes the words a1, a2, a3, t0 and the state's two words at +0x2C0 as vertex data below the pointer
// at +0x60, then appends the draw commands for them. Returns the address of the commands.
void func_08B552EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = argument(ctx, 0);
    const u32 end = word(rt, state + 0x60u);
    const u32 vertices = end - 0x20u;
    const u32 first_color = word(rt, state + 0x2C0u);
    const u32 second_color = word(rt, state + 0x2C4u);
    put(rt, state + 0x60u, vertices);
    put(rt, end - 0x20u, argument(ctx, 3));
    put(rt, end - 0x18u, argument(ctx, 1));
    put(rt, end - 4u, first_color);
    put(rt, end - 0x10u, argument(ctx, 4));
    put(rt, end - 0xCu, second_color);
    put(rt, end - 8u, argument(ctx, 2));
    put(rt, end - 0x1Cu, second_color);
    put(rt, end - 0x14u, first_color);
    give(ctx, append_draw_644(rt, state, vertices, 0x1280011Eu, 0x04060002u));
}

// Draws the line from the 3-float point a0 to the point a1 with the current colour: two vertices below the pointer at
// state+0x60 and their draw commands. Returns the address of the commands.
void func_08B556C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = argument(ctx, 0);
    const u32 to = argument(ctx, 1);
    const u32 state = 0x08D6CE00u;
    GuestFrame frame(ctx, 0x10u);
    const u32 dirty = word(rt, state + 0x6Cu);
    if (dirty != 0u) call(rt, ctx, 0x08B59118u, {state, dirty});
    const u32 end = word(rt, state + 0x60u);
    const u32 color = word(rt, state + 0x2C4u);
    const u32 first = end - 0x20u;
    const u32 second = end - 0x10u;
    put(rt, state + 0x60u, first);
    put(rt, first, color);
    put_float(rt, first + 4u, float_at(rt, from));
    put_float(rt, first + 8u, float_at(rt, from + 4u));
    const float from_z = float_at(rt, from + 8u);
    put(rt, second, color);
    put_float(rt, first + 0xCu, from_z);
    put_float(rt, second + 4u, float_at(rt, to));
    put_float(rt, second + 8u, float_at(rt, to + 4u));
    put_float(rt, second + 0xCu, float_at(rt, to + 8u));
    give(ctx, append_draw_644(rt, state, first, 0x1200019Cu, 0x04010002u));
}

// Calls 0x08B566F8 on the command block 0x08D6D0E0 with a1, the low bytes of a2 and a3 as booleans, and a0 last.
void func_08B56790(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    const u32 first_flag = (argument(ctx, 2) & 0xFFu) != 0u ? 1u : 0u;
    const u32 second_flag = (argument(ctx, 3) & 0xFFu) != 0u ? 1u : 0u;
    tail_call(ctx, 0x08B566F8u, {0x08D6D0E0u, argument(ctx, 1), first_flag, second_flag, value});
}

// Returns the 0x40-byte item a1 of the object a0 (item 15 is the one at +0x8C0). When the item's bit is pending in the
// mask at +0xD1C, clears it and refreshes the item first.
void func_08B56EC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 item = object + index * 0x40u + 0x900u;
    const u32 bit = 1u << ((index + 0x10u) & 31u);
    if (index == 0xFu) {
        give(ctx, object + 0x8C0u);
        return;
    }
    const u32 pending = word(rt, object + 0xD1Cu);
    if ((bit & pending) != 0u) {
        put(rt, object + 0xD1Cu, pending & ~bit);
        const u32 source = call(rt, ctx, 0x08B56E20u, {object, index, bit});
        call(rt, ctx, 0x08B57F2Cu, {item, source});
    }
    give(ctx, item);
}

// Handles the settings commands 6..10 (a1) for slot a0 - 0x65; f12 is the value of command 7, which sets the slot's flag
// byte (0 when the value equals the constant at 0x08CB61C4) and raises the state's dirty bit 0x400.
void func_08B57968(Runtime &rt, AllegrexContext &ctx) {
    const u32 command = argument(ctx, 1) - 6u;
    const u32 index = argument(ctx, 0) - 0x65u;
    const float value = float_argument(ctx, 0);
    const u32 state = 0x08D6CE00u;
    {
        GuestFrame frame(ctx, 0x10u);
        if (command >= 5u) {
            give(ctx, 0u);
            return;
        }
        if (command == 1u) {
            const u32 enabled = state + index * 0x28u + 0x1C1u;
            if (value == float_at(rt, 0x08CB61C4u)) {
                put8(rt, enabled, 0u);
            } else {
                put8(rt, enabled, 1u);
                // a0 still holds this case's own address, taken from the jump table.
                const float scaled = call_float(rt, ctx, 0x08B58178u, {0x08B579D0u, command}, {value});
                call(rt, ctx, 0x08B577F8u, {state, 0x8Bu, index}, {scaled});
            }
            const u32 dirty = word(rt, state + 0x6Cu) | 0x400u;
            put(rt, state + 0x6Cu, dirty);
            give(ctx, dirty);
            return;
        }
    }
    give(ctx, 0x08C95728u + command * 4u);  // the jump-table entry's address
    if (command == 0u) {
        tail_call(ctx, 0x08B577F8u, {state, 0x87u, index});
    } else if (command == 2u) {
        tail_call(ctx, 0x08B57938u, {state, 0x7Bu, index});
    } else if (command == 3u) {
        tail_call(ctx, 0x08B57938u, {state, 0x7Cu, index});
    } else {
        tail_call(ctx, 0x08B57938u, {state, 0x7Du, index});
    }
}

// Restarts the display list for the object a0 (or, when a0 is null, the one the graphics state keeps at +0x2D4) and
// stores what 0x08C7AC40 answers at state+0x34.
void func_08B58E84(Runtime &rt, AllegrexContext &ctx) {
    u32 object = argument(ctx, 0);
    const u32 state = 0x08D6CE00u;
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) object = word(rt, state + 0x2D4u);
    give(ctx, state);
    call(rt, ctx, 0x08C7AAD8u);
    call(rt, ctx, 0x08C7AC48u, {0u});
    const u32 list_id = call(rt, ctx, 0x08C7AC40u, {word(rt, object + 8u), 0u, word(rt, state + 0x30u), 0u});
    put(rt, state + 0x34u, list_id);
}

// Closes the display list with FINISH and END and moves on to the next buffer of the chain, pointing its command object
// at the new write position. Calls 0x08C7AAD8 when the word at state+0x64 is 0.
void func_08B58EE4(Runtime &rt, AllegrexContext &ctx) {
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B59ED0u, {0x08D6DE70u});
        const u32 state = 0x08D6CE00u;
        const u32 current = word(rt, state + 0x2D0u);
        const u32 list = word(rt, state + 0x5Cu);
        put(rt, state + 0x2D4u, current);
        const u32 end = list + 8u;
        put(rt, list, 0x0F000000u);
        put(rt, list + 4u, 0x0C000000u);
        const u32 next = word(rt, word(rt, state + 0x2D0u) + 4u);
        put(rt, state + 0x2D0u, next);
        if (next != 0u) {
            const u32 target = word(rt, next + 0xCu);
            put(rt, target + 4u, 0x08000000u | (end & 0x00FFFFFFu));
            put(rt, target, 0x10000000u | ((end >> 24) << 16));
        }
        const u32 mode = word(rt, state + 0x64u);
        put(rt, state + 0x5Cu, end);
        give(ctx, mode);
        if (mode != 0u) return;
    }
    tail_call(ctx, 0x08C7AAD8u, {});
}

// Looks up the slot of value a1 in the table a0; unless it is 0xFF, prepares that record and returns its word at
// table + slot * 16 + 8. Returns 0 for slot 0xFF.
void func_08B5A270(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = call(rt, ctx, 0x08B5A018u, {table, argument(ctx, 1)});
    u32 result = 0u;
    if (slot != 0xFFu) {
        call(rt, ctx, 0x08B59B38u, {table, table + 0x202u, 2u, slot});
        result = word(rt, table + slot * 16u + 8u);
    }
    give(ctx, result);
}

// Shuts down the graphics library (state block 0x08D6CE00) and clears the byte at 0x08D6E0F0.
void func_08B5A4FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 state = 0x08D6CE00u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7AA38u, {state});
    call(rt, ctx, 0x08C7AC28u, {word(rt, state + 0x30u)});
    call(rt, ctx, 0x08B84B5Cu, {word(rt, state + 0x24u), 0u, 0u});
    put8(rt, 0x08D6E0F0u, 0u);
}

// Draws with the current colour between the 2D points a0 and a1 (two floats each, z = 0): two vertices below the pointer
// at state+0x60 and their draw commands. Returns the address of the commands.
void func_08B5A878(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = argument(ctx, 0);
    const u32 to = argument(ctx, 1);
    const u32 state = 0x08D6CE00u;
    GuestFrame frame(ctx, 0x10u);
    const u32 dirty = word(rt, state + 0x6Cu);
    if (dirty != 0u) call(rt, ctx, 0x08B59118u, {state, dirty});
    const u32 end = word(rt, state + 0x60u);
    const u32 color = word(rt, state + 0x2C4u);
    const u32 first = end - 0x20u;
    const u32 second = end - 0x10u;
    put(rt, state + 0x60u, first);
    put(rt, first, color);
    put_float(rt, first + 4u, float_at(rt, from));
    const float from_y = float_at(rt, from + 4u);
    put(rt, first + 0xCu, 0u);
    put_float(rt, first + 8u, from_y);
    put(rt, second, color);
    put_float(rt, second + 4u, float_at(rt, to));
    const float to_y = float_at(rt, to + 4u);
    put(rt, second + 0xCu, 0u);
    put_float(rt, second + 8u, to_y);
    give(ctx, append_draw_644(rt, state, first, 0x1200019Cu, 0x04060002u));
}

} // namespace st_08B5293C
} // namespace gt::game

GT_DECOMP(0x08B5293Cu, gt::game::st_08B5293C::func_08B5293C, gt::ReturnKind::Word);
GT_DECOMP(0x08B52B70u, gt::game::st_08B5293C::func_08B52B70, gt::ReturnKind::Word);
GT_DECOMP(0x08B552ECu, gt::game::st_08B5293C::func_08B552EC, gt::ReturnKind::Word);
GT_DECOMP(0x08B556C0u, gt::game::st_08B5293C::func_08B556C0, gt::ReturnKind::Word);
GT_DECOMP(0x08B56790u, gt::game::st_08B5293C::func_08B56790, gt::ReturnKind::Word);
GT_DECOMP(0x08B56EC0u, gt::game::st_08B5293C::func_08B56EC0, gt::ReturnKind::Word);
GT_DECOMP(0x08B57968u, gt::game::st_08B5293C::func_08B57968, gt::ReturnKind::Word);
GT_DECOMP(0x08B58E84u, gt::game::st_08B5293C::func_08B58E84, gt::ReturnKind::Word);
GT_DECOMP(0x08B58EE4u, gt::game::st_08B5293C::func_08B58EE4, gt::ReturnKind::Word);
GT_DECOMP(0x08B5A270u, gt::game::st_08B5293C::func_08B5A270, gt::ReturnKind::Word);
GT_DECOMP(0x08B5A4FCu, gt::game::st_08B5293C::func_08B5A4FC, gt::ReturnKind::Word);
GT_DECOMP(0x08B5A878u, gt::game::st_08B5293C::func_08B5A878, gt::ReturnKind::Word);
