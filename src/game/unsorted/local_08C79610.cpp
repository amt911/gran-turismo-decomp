// Functions that share the helpers of this file.
#include "gt/globals/08CDC.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

u32 construct_stream_tables_213(Game &game, u32 object, u32 part, u32 vtt, u32 table, u32 part_table) {
    const u32 base_table = word(game, vtt + 4u);
    put8(game, part + 0x74u, 0u);
    const u32 base_offset = word(game, base_table - 0xCu);
    const u32 base_value = word(game, vtt + 8u);
    put(game, part + 0x70u, 0u);
    put(game, object + base_offset, base_value);
    put(game, object, table);
    put(game, part, part_table);
    put8(game, part + 0x75u, 0u);
    put(game, part + 0x78u, 0u);
    put(game, part + 0x7Cu, 0u);
    put(game, part + 0x80u, 0u);
    put(game, part + 0x84u, 0u);
    return part_table;
}
u32 set_open_state_213(Game &game, u32 object, bool opened) {
    const u32 table = word(game, object);
    const u32 stream = object + word(game, table - 0xCu);
    const u32 state = opened ? 0u : word(game, stream + 0x14u) | 4u;
    return Ios_clear(game, stream, state);
}

} // namespace

// Opening file stream constructor (object = a0, name = a1, mode = a2): base at +0xAC, buffer at +8, opened with mode | 8.
GT_FUNCTION(0x08C79610u, construct_open_file_stream_mode_8, Word, (Game &game, Ptr<Object_08C79610> object, u32 name, u32 mode)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B6534C> part = address_of(object->fAC);
    const u32 buffer = object + 8u;
    IosBase_construct(game, part);
    construct_stream_tables_213(game, object, part, &g_ifstream_table, methods_08CDC314, methods_08CDC328);
    object->f4 = 0u;
    construct_with_lookup_3(game, buffer);
    Ios_init(game, pointer_cast<Object_08B658FC>(part), buffer);
    const bool opened = open_file_buffer(game, buffer, name, mode | 8u) != 0u;
    return set_open_state_213(game, object, opened);
}

// Opening file stream constructor (object = a0, name = a1, mode = a2): base at +0xA8, buffer at +4, opened with mode | 0x10.
GT_FUNCTION(0x08C79CD0u, construct_open_file_stream_mode_16, Word, (Game &game, Ptr<Object_08C79CD0> object, u32 name, u32 mode)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B6534C> part = address_of(object->fA8);
    const u32 buffer = object + 4u;
    IosBase_construct(game, part);
    construct_stream_tables_213(game, object, part, &g_ofstream_table, methods_08CDC374, methods_08CDC388);
    construct_with_lookup_3(game, buffer);
    Ios_init(game, pointer_cast<Object_08B658FC>(part), buffer);
    const bool opened = open_file_buffer(game, buffer, name, mode | 0x10u) != 0u;
    return set_open_state_213(game, object, opened);
}

} // namespace gt::game
