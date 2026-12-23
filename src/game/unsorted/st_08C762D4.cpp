// Structured rewrites of functions from 08C762D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C762D4 {

using namespace gt::game::structured;

namespace {

// The start shared by the file stream constructors: builds the file buffer part and installs the tables named by `vtt`.
static void construct_stream_tables_213(Runtime &rt, AllegrexContext &ctx, u32 object, u32 part, u32 vtt, u32 table, u32 part_table) {
    const u32 base_table = word(rt, vtt + 4u);
    put8(rt, part + 0x74u, 0u);
    const u32 base_offset = word(rt, base_table - 0xCu);
    const u32 base_value = word(rt, vtt + 8u);
    put(rt, part + 0x70u, 0u);
    put(rt, object + base_offset, base_value);
    put(rt, object, table);
    put(rt, part, part_table);
    put8(rt, part + 0x75u, 0u);
    put(rt, part + 0x78u, 0u);
    put(rt, part + 0x7Cu, 0u);
    put(rt, part + 0x80u, 0u);
    put(rt, part + 0x84u, 0u);
    give(ctx, part_table);
}

// The end shared by the open-by-name constructors: 0x08C54CFC gets state 0 when the open worked, else the state with bit 2 set.
static void set_open_state_213(Runtime &rt, AllegrexContext &ctx, u32 object, bool opened) {
    const u32 table = word(rt, object);
    const u32 stream = object + word(rt, table - 0xCu);
    const u32 state = opened ? 0u : word(rt, stream + 0x14u) | 4u;
    give(ctx, table);
    call(rt, ctx, 0x08C54CFCu, {stream, state});
}

} // namespace

// Clamps `count` to what is left of the string at *a3 past `position` (t0) and tail calls 0x08C75FF8(a0, a1, a2, data, length).
// A position past the end goes to the error report 0x08B5AEDC, which is taken not to return.
void func_08C762D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 4);
    const u32 count = argument(ctx, 5);
    u32 data = 0u;
    u32 length = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{31u, 0x0u}});
        const u32 text = word(rt, argument(ctx, 3));
        const u32 size = word(rt, text - 0xCu);
        if (size < position) {
            give(ctx, 1u);  // the `size < position` test
            call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
            return;
        }
        const u32 remaining = size - position;
        const bool fits = count < remaining;
        data = text + position;
        length = fits ? count : remaining;
        give(ctx, fits ? 1u : 0u);
    }
    tail_call(ctx, 0x08C75FF8u, {argument(ctx, 0), argument(ctx, 1), argument(ctx, 2), data, length, count, position});
}

// Runs 0x08C7464C on the object (a0), then 0x08C75D90(object, source = a2); returns the object.
void func_08C76554(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    call(rt, ctx, 0x08C7464Cu, {object, argument(ctx, 1), source, argument(ctx, 3)});
    call(rt, ctx, 0x08C75D90u, {object, source});
    give(ctx, object);
}

// File buffer open(buffer = a0, name = a1, mode = a2): returns the buffer, or 0 when already open, when the open fails or
// when the seek to the end asked by mode bit 1 fails (the file is then closed again).
void func_08C7835C(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    const Saved callers(rt, ctx, frame, {{16u, 0x40u}, {17u, 0x44u}, {18u, 0x48u}, {19u, 0x4Cu}, {31u, 0x50u}});
    const u32 file = buffer + 0x24u;
    if (call(rt, ctx, 0x08B61534u, {file}) != 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B615E0u, {file, name, mode, 0x1B4u});
    if (call(rt, ctx, 0x08B61534u, {file}) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08C76AA4u, {buffer});
    const u32 start = word(rt, buffer + 0x78u);
    u32 area[6];
    for (u32 i = 0u; i < 6u; ++i) area[i] = word(rt, buffer + 0x30u + i * 4u);
    put(rt, buffer + 0xCu, start);
    for (u32 i = 0u; i < 6u; ++i) put(rt, buffer + 0x60u + i * 4u, area[i]);
    put(rt, buffer + 0x2Cu, mode);
    put8(rt, buffer + 0x81u, 0u);
    put8(rt, buffer + 0x82u, 0u);
    put(rt, buffer + 4u, start);
    put(rt, buffer + 8u, start);
    put(rt, buffer + 0x14u, 0u);
    put(rt, buffer + 0x10u, 0u);
    put(rt, buffer + 0x18u, 0u);
    for (u32 i = 0u; i < 6u; ++i) put(rt, buffer + 0x48u + i * 4u, area[i]);
    if ((mode & 2u) != 0u) {
        // seekoff(result, buffer, offset 0, from the end = 2, mode)
        call_virtual(rt, ctx, buffer, 0x10u, {frame.at(0x20u), buffer, 0u, 0u, 2u, mode});
        const u32 position = word(rt, frame.at(0x20u));
        const u32 state = word(rt, frame.at(0x24u));
        if (position == 0xFFFFFFFFu && state == 0xFFFFFFFFu) {
            call(rt, ctx, 0x08C78130u, {buffer});
            give(ctx, 0u);
            return;
        }
    }
    give(ctx, buffer);
}

// Constructor of the object at a0: installs its tables, builds the parts at +0xC and +0xB0 and tail calls 0x08B64654(object).
void func_08C78744(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(rt, object, 0x08CDC454u);
        put(rt, object + 0xB0u, 0x08CDC47Cu);
        put(rt, object + 8u, 0x08CDC468u);
        give(ctx, 0x08CDC47Cu);
        call(rt, ctx, 0x08C786B4u, {object + 0xCu, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
        call(rt, ctx, 0x08C553B0u, {object, 0x08CDC424u});
        put(rt, object + 0xB0u, 0x08CDB088u);
        give(ctx, 0x08CDB088u);
        call(rt, ctx, 0x08B6543Cu, {object + 0xB0u});
    }
    tail_call(ctx, 0x08B64654u, {object});
}

// setbuf(buffer = a0, area = a1, size = a2): only while no file is open. Records the area and its size, or size 1 for (0, 0).
// Returns the buffer.
void func_08C78960(Runtime &rt, AllegrexContext &ctx) {
    const u32 buffer = argument(ctx, 0);
    const u32 area = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    if (call(rt, ctx, 0x08B61534u, {buffer + 0x24u}) == 0u) {
        if (area != 0u) {
            if (signed_of(size) > 0) {
                put(rt, buffer + 0x78u, area);
                put(rt, buffer + 0x7Cu, size);
            }
        } else if (size == 0u) {
            put(rt, buffer + 0x7Cu, 1u);
        }
    }
    give(ctx, buffer);
}

// Stream constructor from a 4-word table record (object = a0, record = a1): installs the four words, builds the buffer at
// +8 and attaches it to the base through 0x08C54A7C.
void func_08C792EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const u32 second = word(rt, record + 4u);
    const u32 first = word(rt, record);
    const u32 fourth = word(rt, record + 0xCu);
    const u32 third_offset = word(rt, second - 0xCu);
    put(rt, object + 4u, 0u);
    const u32 fourth_offset = word(rt, first - 0xCu);
    const u32 third = word(rt, record + 8u);
    put(rt, object + third_offset, third);
    put(rt, object, first);
    put(rt, object + fourth_offset, fourth);
    const u32 buffer = object + 8u;
    give(ctx, object + third_offset);
    call(rt, ctx, 0x08C771D4u, {buffer, record, fourth, first});
    const u32 table = word(rt, object);
    const u32 base = object + word(rt, table - 0xCu);
    give(ctx, table);
    call(rt, ctx, 0x08C54A7Cu, {base, buffer});
}

// Default constructor of a file stream (object = a0): base at +0xAC, buffer at +8.
void func_08C793C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const u32 part = object + 0xACu;
    const u32 buffer = object + 8u;
    call(rt, ctx, 0x08B65660u, {part, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)});
    construct_stream_tables_213(rt, ctx, object, part, 0x08CDC2F8u, 0x08CDC314u, 0x08CDC328u);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C771D4u, {buffer, 0x08CDC2F8u});
    call(rt, ctx, 0x08C54A7Cu, {part, buffer});
}

// Opening stream constructor from a 4-word table record (object = a0, record = a1, name = a2, mode = a3): buffer at +8,
// opened with mode | 8; a failed open sets state bit 2.
void func_08C794CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    const u32 second = word(rt, record + 4u);
    const u32 first = word(rt, record);
    const u32 fourth = word(rt, record + 0xCu);
    const u32 third_offset = word(rt, second - 0xCu);
    put(rt, object + 4u, 0u);
    const u32 fourth_offset = word(rt, first - 0xCu);
    const u32 third = word(rt, record + 8u);
    put(rt, object + third_offset, third);
    put(rt, object, first);
    put(rt, object + fourth_offset, fourth);
    const u32 buffer = object + 8u;
    give(ctx, object + third_offset);
    call(rt, ctx, 0x08C771D4u, {buffer, record});
    const u32 table = word(rt, object);
    const u32 base = object + word(rt, table - 0xCu);
    give(ctx, table);
    call(rt, ctx, 0x08C54A7Cu, {base, buffer});
    const bool opened = call(rt, ctx, 0x08C7835Cu, {buffer, name, mode | 8u}) != 0u;
    set_open_state_213(rt, ctx, object, opened);
}

// Opening file stream constructor (object = a0, name = a1, mode = a2): base at +0xAC, buffer at +8, opened with mode | 8.
void func_08C79610(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    const u32 part = object + 0xACu;
    const u32 buffer = object + 8u;
    call(rt, ctx, 0x08B65660u, {part, name, mode, argument(ctx, 3)});
    construct_stream_tables_213(rt, ctx, object, part, 0x08CDC2F8u, 0x08CDC314u, 0x08CDC328u);
    put(rt, object + 4u, 0u);
    call(rt, ctx, 0x08C771D4u, {buffer, 0x08CDC2F8u});
    call(rt, ctx, 0x08C54A7Cu, {part, buffer});
    const bool opened = call(rt, ctx, 0x08C7835Cu, {buffer, name, mode | 8u}) != 0u;
    set_open_state_213(rt, ctx, object, opened);
}

// Opening stream constructor from a 4-word table record (object = a0, record = a1, name = a2, mode = a3): buffer at +4,
// opened with mode | 0x10; a failed open sets state bit 2.
void func_08C79B94(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    const u32 first = word(rt, record);
    const u32 second = word(rt, record + 4u);
    const u32 fourth = word(rt, record + 0xCu);
    const u32 fourth_offset = word(rt, first - 0xCu);
    const u32 third_offset = word(rt, second - 0xCu);
    const u32 third = word(rt, record + 8u);
    put(rt, object + third_offset, third);
    put(rt, object, first);
    put(rt, object + fourth_offset, fourth);
    const u32 buffer = object + 4u;
    give(ctx, object + third_offset);
    call(rt, ctx, 0x08C771D4u, {buffer, record});
    const u32 table = word(rt, object);
    const u32 base = object + word(rt, table - 0xCu);
    give(ctx, table);
    call(rt, ctx, 0x08C54A7Cu, {base, buffer});
    const bool opened = call(rt, ctx, 0x08C7835Cu, {buffer, name, mode | 0x10u}) != 0u;
    set_open_state_213(rt, ctx, object, opened);
}

// Opening file stream constructor (object = a0, name = a1, mode = a2): base at +0xA8, buffer at +4, opened with mode | 0x10.
void func_08C79CD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {31u, 0x18u}});
    const u32 part = object + 0xA8u;
    const u32 buffer = object + 4u;
    call(rt, ctx, 0x08B65660u, {part, name, mode, argument(ctx, 3)});
    construct_stream_tables_213(rt, ctx, object, part, 0x08CDC358u, 0x08CDC374u, 0x08CDC388u);
    call(rt, ctx, 0x08C771D4u, {buffer, 0x08CDC358u});
    call(rt, ctx, 0x08C54A7Cu, {part, buffer});
    const bool opened = call(rt, ctx, 0x08C7835Cu, {buffer, name, mode | 0x10u}) != 0u;
    set_open_state_213(rt, ctx, object, opened);
}

} // namespace st_08C762D4
} // namespace gt::game

GT_DECOMP(0x08C762D4u, gt::game::st_08C762D4::func_08C762D4, gt::ReturnKind::Word);
GT_DECOMP(0x08C76554u, gt::game::st_08C762D4::func_08C76554, gt::ReturnKind::Word);
GT_DECOMP(0x08C7835Cu, gt::game::st_08C762D4::func_08C7835C, gt::ReturnKind::Word);
GT_DECOMP(0x08C78744u, gt::game::st_08C762D4::func_08C78744, gt::ReturnKind::Word);
GT_DECOMP(0x08C78960u, gt::game::st_08C762D4::func_08C78960, gt::ReturnKind::Word);
GT_DECOMP(0x08C792ECu, gt::game::st_08C762D4::func_08C792EC, gt::ReturnKind::Word);
GT_DECOMP(0x08C793C0u, gt::game::st_08C762D4::func_08C793C0, gt::ReturnKind::Word);
GT_DECOMP(0x08C794CCu, gt::game::st_08C762D4::func_08C794CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C79610u, gt::game::st_08C762D4::func_08C79610, gt::ReturnKind::Word);
GT_DECOMP(0x08C79B94u, gt::game::st_08C762D4::func_08C79B94, gt::ReturnKind::Word);
GT_DECOMP(0x08C79CD0u, gt::game::st_08C762D4::func_08C79CD0, gt::ReturnKind::Word);
