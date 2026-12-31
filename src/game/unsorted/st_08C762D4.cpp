// Structured rewrites of functions from 08C762D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDB.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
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

} // namespace st_08C762D4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C762D4;

// Runs 0x08C7464C on the object (a0), then 0x08C75D90(object, source = a2); returns the object.
GT_FUNCTION(0x08C76554u, construct_shared_buffer_with_suffix, Word, (Game &game, u32 object, u32 a1, u32 source)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    share_counted_buffer_3(game, object, a1);
    append_string_object(game, object, source);
    return object;
}

// Constructor of the object at a0: installs its tables, builds the parts at +0xC and +0xB0 and tail calls 0x08B64654(object).
GT_FUNCTION(0x08C78744u, Fstream_destroy_and_free, Void, (Game &game, Ptr<Object_08C553B0> object)) {
    {
        GT_FRAME(0x10u);
        const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        object->method_table = methods_08CDC454;
        object->stream_block.method_table = methods_08CDC47C;
        object->secondary_method_table = methods_08CDC468;
        Filebuf_destroy(game, address_of(object->file_buffer));
        install_vtable_pointers(game, object, &g_fstream_vtable);
        object->stream_block.method_table = methods_08CDB088;
        destroy_callback_list_and_reference(game, object + 0xB0u);
    }
    operator_delete(game, object);
}

// setbuf(buffer = a0, area = a1, size = a2): only while no file is open. Records the area and its size, or size 1 for (0, 0).
// Returns the buffer.
GT_FUNCTION(0x08C78960u, Filebuf_setbuf, Word, (Game &game, Ptr<Object_08C78960> buffer, u32 area, u32 size)) {
    GT_FRAME(0x10u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    if (func_08B61534(game, address_of(buffer->f24)) == 0u) {
        if (area != 0u) {
            if (signed_of(size) > 0) {
                buffer->area = area;
                buffer->f7C = size;
            }
        } else if (size == 0u) {
            buffer->f7C = 1u;
        }
    }
    return buffer;
}

// Stream constructor from a 4-word table record (object = a0, record = a1): installs the four words, builds the buffer at
// +8 and attaches it to the base through 0x08C54A7C.
GT_FUNCTION(0x08C792ECu, construct_stream_from_table_record, Word, (Game &game, Ptr<Object_08C792EC> object, Ptr<Object_08C792EC_1> record)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}, {16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const u32 second = record->f4;
    const u32 first = record->f0;
    const u32 fourth = record->fC;
    const u32 third_offset = word(game, second - 0xCu);
    object->f4 = 0u;
    const u32 fourth_offset = word(game, first - 0xCu);
    const u32 third = record->f8;
    put(game, object + third_offset, third);
    object->f0 = first;
    put(game, object + fourth_offset, fourth);
    const u32 buffer = object + 8u;
    construct_with_lookup_3(game, buffer);
    const u32 table = object->f0;
    const u32 base = object + word(game, table - 0xCu);
    return Ios_init(game, base, buffer);
}

// Default constructor of a file stream (object = a0): base at +0xAC, buffer at +8.
GT_FUNCTION(0x08C793C0u, construct_default_file_stream, Word, (Game &game, Ptr<Object_08C793C0> object)) {
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});
    const Ptr<Object_08B6534C> part = address_of(object->fAC);
    const u32 buffer = object + 8u;
    IosBase_construct(game, part);
    construct_stream_tables_213(game.rt, game.ctx, object, part, &g_ifstream_table, methods_08CDC314, methods_08CDC328);
    object->f4 = 0u;
    construct_with_lookup_3(game, buffer);
    return Ios_init(game, pointer_cast<Object_08B658FC>(part), buffer);
}

} // namespace gt::game

