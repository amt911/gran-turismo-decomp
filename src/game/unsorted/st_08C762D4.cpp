// Structured rewrites of functions from 08C762D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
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

namespace gt::game {

using namespace structured;
using namespace st_08C762D4;

// Runs 0x08C7464C on the object (a0), then 0x08C75D90(object, source = a2); returns the object.
GT_FUNCTION(0x08C76554u, func_08C76554, Word, (Game &game, u32 object, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    func_08C7464C(game, object, a1);
    func_08C75D90(game, object, source);
    return object;
}

// Constructor of the object at a0: installs its tables, builds the parts at +0xC and +0xB0 and tail calls 0x08B64654(object).
GT_FUNCTION(0x08C78744u, func_08C78744, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        put(game, object, 0x08CDC454u);
        put(game, object + 0xB0u, 0x08CDC47Cu);
        put(game, object + 8u, 0x08CDC468u);
        func_08C786B4(game, object + 0xCu);
        func_08C553B0(game, object, 0x08CDC424u);
        put(game, object + 0xB0u, 0x08CDB088u);
        func_08B6543C(game, object + 0xB0u);
    }
    func_08B64654(game, object);
}

// setbuf(buffer = a0, area = a1, size = a2): only while no file is open. Records the area and its size, or size 1 for (0, 0).
// Returns the buffer.
GT_FUNCTION(0x08C78960u, func_08C78960, Word, (Game &game, u32 buffer, u32 area, u32 size)) {
    Frame frame(game, 0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    if (func_08B61534(game, buffer + 0x24u) == 0u) {
        if (area != 0u) {
            if (signed_of(size) > 0) {
                put(game, buffer + 0x78u, area);
                put(game, buffer + 0x7Cu, size);
            }
        } else if (size == 0u) {
            put(game, buffer + 0x7Cu, 1u);
        }
    }
    return buffer;
}

// Stream constructor from a 4-word table record (object = a0, record = a1): installs the four words, builds the buffer at
// +8 and attaches it to the base through 0x08C54A7C.
GT_FUNCTION(0x08C792ECu, func_08C792EC, Word, (Game &game, u32 object, u32 record)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const u32 second = word(game, record + 4u);
    const u32 first = word(game, record);
    const u32 fourth = word(game, record + 0xCu);
    const u32 third_offset = word(game, second - 0xCu);
    put(game, object + 4u, 0u);
    const u32 fourth_offset = word(game, first - 0xCu);
    const u32 third = word(game, record + 8u);
    put(game, object + third_offset, third);
    put(game, object, first);
    put(game, object + fourth_offset, fourth);
    const u32 buffer = object + 8u;
    func_08C771D4(game, buffer);
    const u32 table = word(game, object);
    const u32 base = object + word(game, table - 0xCu);
    return func_08C54A7C(game, base, buffer);
}

// Default constructor of a file stream (object = a0): base at +0xAC, buffer at +8.
GT_FUNCTION(0x08C793C0u, func_08C793C0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const u32 part = object + 0xACu;
    const u32 buffer = object + 8u;
    func_08B65660(game, part);
    construct_stream_tables_213(game.rt, game.ctx, object, part, 0x08CDC2F8u, 0x08CDC314u, 0x08CDC328u);
    put(game, object + 4u, 0u);
    func_08C771D4(game, buffer);
    return func_08C54A7C(game, part, buffer);
}

} // namespace gt::game

GT_DECOMP(0x08C794CCu, gt::game::st_08C762D4::func_08C794CC, gt::ReturnKind::Word);
GT_DECOMP(0x08C79610u, gt::game::st_08C762D4::func_08C79610, gt::ReturnKind::Word);
GT_DECOMP(0x08C79B94u, gt::game::st_08C762D4::func_08C79B94, gt::ReturnKind::Word);
GT_DECOMP(0x08C79CD0u, gt::game::st_08C762D4::func_08C79CD0, gt::ReturnKind::Word);
