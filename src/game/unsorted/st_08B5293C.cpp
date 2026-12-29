// Structured rewrites of functions from 08B5293C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D6E.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/screen.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/commands.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B5293C {

using namespace gt::game::structured;

namespace {

// Appends to the list the four commands that draw the vertices at `vertices` (BASE, VADDR, the
// vertex type and the primitive), moves the write pointer past them and returns where they were written.
static u32 append_draw_644(Ptr<render::State> state, u32 vertices, u32 vertex_type, u32 primitive) {
    const Ptr<render::List> list = state->list;
    list->word[0] = render::base_of(vertices);
    list->word[1] = render::command(render::Command::Vertices, vertices);
    list->word[2] = vertex_type;
    list->word[3] = primitive;
    state->list = list + 0x10u;
    return list;
}

} // namespace

} // namespace st_08B5293C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;
using namespace st_08B5293C;

// Stores a rectangle in the object a0: the origin (a1, a2) at +0x10/+0x14 and the far corner origin + (a3, t0) at
// +0x18/+0x1C.
GT_FUNCTION(0x08B5293Cu, func_08B5293C, Void, (Game &game, Ptr<Object_08B5284C> object, u32 x, u32 y, u32 a3, u32 a4)) {
    const u32 right = x + a3;
    const u32 bottom = y + a4;
    object->f1C = bottom;
    object->f18 = right;
    object->f10 = x;
    object->f14 = y;
}

// Uploads a texture for the graphics object a0 (a1 = size, a2 = data, t0 = kind, t3 = flags, ninth argument on the stack).
// Returns 0 when 0x08B52870 refuses, else 1.
GT_FUNCTION(0x08B52B70u, func_08B52B70, Word, (Game &game, Ptr<Object_08B5284C> object, u32 size, u32 data, u32, u32 kind, u32, u32, u32 flags)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08AF6D2C_1> library = address_of(object->f20);
    const u32 rounded_size = (size + 0x3Fu) & ~0x3Fu;
    const u32 accepted = func_08B52870(game, object, size, data, kind);
    if (accepted == 0u) {
        return 0u;
    }
    func_08B54808(game, library);
    const u32 scale = kind == 3u ? 4u : 2u;
    const u32 bytes = scale * rounded_size;
    const u32 format = kind != 0xBu ? kind : 0u;
    func_08B5236C(game, pointer_cast<Object_08B52308>(library), object->f0, format, 0u, size, data, 0u, bytes);
    for (u32 setting = 3u; setting <= 6u; ++setting) func_08B52560(game, library, setting, 1u);
    return 1u;
}

// Render state a0: pushes the words a1, a2, a3, t0 and the state's two words at +0x2C0 as vertex data below the pointer
// at +0x60, then appends the draw commands for them. Returns the address of the commands.
GT_FUNCTION(0x08B552ECu, func_08B552EC, Void, (Game &game, Ptr<render::State> state, u32 a1, u32 a2, u32 a3, u32 a4)) {
    const Ptr<Object_08B552EC_end> end = Ptr<Object_08B552EC_end>(state->vertices_top);
    const Ptr<Object_08B552EC_end> vertices = end - 0x20u;
    const u32 first_color = state->flat_depth;
    const u32 second_color = state->colour;
    state->vertices_top = vertices;
    put(game, end - 0x20u, a3);
    put(game, end - 0x18u, a1);
    put(game, end - 4u, first_color);
    put(game, end - 0x10u, a4);
    put(game, end - 0xCu, second_color);
    put(game, end - 8u, a2);
    put(game, end - 0x1Cu, second_color);
    put(game, end - 0x14u, first_color);
    (void)(append_draw_644(state, vertices, render::command(Command::VertexFormat, 0x80011Eu), render::draw(6u, 2u)));
}

// Draws the line from the 3-float point a0 to the point a1 with the current colour: two vertices below the pointer at
// state+0x60 and their draw commands. Returns the address of the commands.
GT_FUNCTION(0x08B556C0u, func_08B556C0, Void, (Game &game, Ptr<Vector3> from, Ptr<Vector3> to)) {
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    const u32 dirty = state->pending;
    if (dirty != 0u) func_08B59118(game, state, dirty);
    const Ptr<Object_08B552EC_end> end = Ptr<Object_08B552EC_end>(state->vertices_top);
    const u32 color = state->colour;
    const Ptr<Object_08B552EC_end> first = end - 0x20u;
    const Ptr<Object_08B556C0_second> second = end - 0x10u;
    state->vertices_top = first;
    first->f0 = color;
    first->f4 = from->x;
    first->f8 = from->y;
    const float from_z = from->z;
    second->f0 = color;
    first->fC = from_z;
    second->f4 = to->x;
    second->f8 = to->y;
    second->fC = to->z;
    (void)(append_draw_644(state, first, render::command(Command::VertexFormat, 0x00019Cu), render::draw(1u, 2u)));
}

// Calls 0x08B566F8 on the command block 0x08D6D0E0 with a1, the low bytes of a2 and a3 as booleans, and a0 last.
GT_FUNCTION(0x08B56790u, func_08B56790, Void, (Game &game, u32 value, u32 a1, u32 a2, u32 a3)) {
    const u32 first_flag = (a2 & 0xFFu) != 0u ? 1u : 0u;
    const u32 second_flag = (a3 & 0xFFu) != 0u ? 1u : 0u;
    func_08B566F8(game, address_of(render_state->matrices), a1, first_flag, second_flag, value);
}

// Returns the 0x40-byte item a1 of the object a0 (item 15 is the one at +0x8C0). When the item's bit is pending in the
// mask at +0xD1C, clears it and refreshes the item first.
GT_FUNCTION(0x08B56EC0u, func_08B56EC0, Word, (Game &game, Ptr<render::Matrices> object, u32 index)) {
    GT_FRAME(0x10u);
    const u32 item = object + index * 0x40u + 0x900u;
    const u32 bit = 1u << ((index + 0x10u) & 31u);
    if (index == 0xFu) {
        return address_of(object->identity);
    }
    const u32 pending = object->stale;
    if ((bit & pending) != 0u) {
        object->stale = pending & ~bit;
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
    const Ptr<render::State> state = &render_state;
    {
        GT_FRAME(0x10u);
        if (command >= 5u) {
            return;
        }
        if (command == 1u) {
            const Ptr<u8> enabled = state + index * 0x28u + 0x1C1u;
            if (value == g_08CB61C4) {
                *enabled = 0u;
            } else {
                *enabled = 1u;
                // a0 still holds this case's own address, taken from the jump table.
                const float scaled = func_08B58178(game, value);
                func_08B577F8(game, state, 0x8Bu, index, scaled);
            }
            const u32 dirty = state->pending | Pending::Lights;
            state->pending = dirty;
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
// stores what platform::ge_list_enqueue answers at state+0x34.
GT_FUNCTION(0x08B58E84u, func_08B58E84, Void, (Game &game, Ptr<render::OpenList> a0)) {
    Ptr<render::OpenList> object = a0;
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    if (object == 0u) object = state->ended_list;
    platform::dcache_writeback_all(game);
    platform::ge_draw_sync(game, 0u);
    const u32 list_id = platform::ge_list_enqueue(game, object->start, 0u, state->callback, 0u);
    state->sent_list = list_id;
}

// Looks up the slot of value a1 in the table a0; unless it is 0xFF, prepares that record and returns its word at
// table + slot * 16 + 8. Returns 0 for slot 0xFF.
GT_FUNCTION(0x08B5A270u, func_08B5A270, Word, (Game &game, Ptr<render::VideoMemory> table, u32 a1)) {
    GT_FRAME(0x10u);
    const u32 slot = func_08B5A018(game, table, a1);
    u32 result = 0u;
    if (slot != 0xFFu) {
        func_08B59B38(game, table, address_of(table->given), 2u, slot);
        result = table->pieces[slot].place;
    }
    return result;
}

// Shuts down the graphics library (state block 0x08D6CE00) and clears the byte at 0x08D6E0F0.
GT_FUNCTION(0x08B5A4FCu, func_08B5A4FC, Word, (Game &game)) {
    u32 result = 0u;
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    platform::delete_lw_mutex(game, state);
    platform::ge_unset_callback(game, state->callback);
    result = func_08B84B5C(game, state->vblank_handler, 0u, 0u);
    g_08D6E0F0 = 0u;
    return result;
}

// Draws with the current colour between the 2D points a0 and a1 (two floats each, z = 0): two vertices below the pointer
// at state+0x60 and their draw commands. Returns the address of the commands.
GT_FUNCTION(0x08B5A878u, func_08B5A878, Word, (Game &game, Ptr<Object_08B5A878> from, Ptr<Object_08B5A878_1> to)) {
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    const u32 dirty = state->pending;
    if (dirty != 0u) func_08B59118(game, state, dirty);
    const Ptr<Object_08B552EC_end> end = Ptr<Object_08B552EC_end>(state->vertices_top);
    const u32 color = state->colour;
    const Ptr<Object_08B552EC_end> first = end - 0x20u;
    const Ptr<Object_08B5A878_second> second = end - 0x10u;
    state->vertices_top = first;
    first->f0 = color;
    first->f4 = from->f0;
    const float from_y = from->f4;
    first->fC = 0.0f;
    first->f8 = from_y;
    second->f0 = color;
    second->f4 = to->f0;
    const float to_y = to->f4;
    second->fC = 0u;
    second->f8 = to_y;
    return append_draw_644(state, first, render::command(Command::VertexFormat, 0x00019Cu), render::draw(6u, 2u));
}

} // namespace gt::game
