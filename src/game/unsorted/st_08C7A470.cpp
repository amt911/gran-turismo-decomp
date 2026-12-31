// Structured rewrites of functions from 08C7A470 on, in address order (each was a register-style body before; same address, same behaviour).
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

using namespace structured;

// Constructor of a file stream with a virtual base at +0xB0: a0 = the stream, a1 = the file name, a2 = the open mode.
// Sets the vtables, builds the file buffer at +0xC and opens the file; on failure bit 2 (failbit) is added to the state.
GT_FUNCTION(0x08C7A470u, construct_virtual_base_file_stream, Word, (Game &game, Ptr<Object_08C553B0> stream, u32 name, u32 mode)) {
    const Ptr<Object_08C78724> ios = address_of(stream->stream_block);
    GT_FRAME(0x20u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    IosBase_construct(game, pointer_cast<Object_08B6534C>(ios));

    // Construction vtables from the table of vtables, placed at the virtual-base offsets each of them names.
    const Ptr<Object_08C7A470_vtables> vtables = &g_file_stream_vtables;
    const u32 second = vtables->f8;
    const u32 first = vtables->f4;
    const u32 third = vtables->f10;
    ios->f74 = 0u;
    const u32 second_offset = word(game, second - 0xCu);
    stream->f4 = 0u;
    const Ptr<Object_08C7A470_second_base> second_base = stream + second_offset;
    const Ptr<Object_08C7A470_third_base> third_base = stream + 0x8u + word(game, third - 0xCu);
    const Ptr<Object_08C7A470_first_base> first_base = stream + word(game, first - 0xCu);
    const u32 second_virtual = vtables->fC;
    const u32 third_virtual = vtables->f14;
    const u32 first_virtual = vtables->first_virtual;
    stream->stream_block.method_table = methods_08CDB088;
    second_base->second_virtual = second_virtual;
    third_base->third_virtual = third_virtual;
    stream->method_table = first;
    first_base->first_virtual = first_virtual;

    const u32 vtable_now = stream->method_table;
    const u32 output_vtable = vtables->output_vtable;
    ios->f70 = 0u;
    const u32 base_offset = word(game, vtable_now - 0xCu);
    stream->secondary_method_table = output_vtable;
    ios->f75 = 0u;
    ios->f78 = 0u;
    ios->f7C = 0u;
    ios->f80 = 0u;
    ios->f84 = 0u;
    Ios_init(game, stream + base_offset, 0u);

    stream->method_table = methods_08CDC454;
    stream->stream_block.method_table = methods_08CDC47C;
    stream->secondary_method_table = methods_08CDC468;
    const Ptr<Object_08C7863C> buffer = address_of(stream->file_buffer);
    construct_with_lookup_3(game, pointer_cast<Object_08C53F94>(buffer));
    Ios_init(game, pointer_cast<Object_08B658FC>(ios), buffer);
    const Ptr<Object_08C53F94> opened = open_file_buffer(game, pointer_cast<Object_08C53F94>(buffer), name, mode);

    const u32 vtable = stream->method_table;
    const Ptr<Object_08C7A470_state_base> state_base = stream + word(game, vtable - 0xCu);
    const u32 state = opened != 0u ? 0u : state_base->state | 0x4u;
    return Ios_clear(game, pointer_cast<Object_08C54CFC>(state_base), state);
}

} // namespace gt::game
