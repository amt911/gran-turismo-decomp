// Functions that share the helpers of this file.
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds the stream reader descriptor: its type, the static empty name, no limit, and where the value goes.
void make_reader_r2258(Game &game, u32 reader, u32 type, u32 destination) {
    put(game, reader + 4u, &g_empty_string_table);
    put(game, reader + 8u, 0xFFFFFFFFu);
    put(game, reader + 0xCu, destination);
    put(game, reader, type);
}
// Destroys a reader descriptor: drops its reference to the name unless it is the static empty string.
void destroy_reader_r2258(Game &game, u32 reader) {
    const u32 name = word(game, reader + 4u);
    const u32 header = name - 0xCu;
    put(game, reader, methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    const s32 uses = signed_of(exchange_and_add(game, name - 4u, 0xFFFFFFFFu));
    if (uses <= 0) String_free_block(game, header);
}

} // namespace

// Looks the record up (id 0x29), copies its five floats and six fields through out, and answers 1 on success, 0 otherwise.
GT_FUNCTION(0x089313D0u, get_record_details, Word, (Game &game, u32 id, Ptr<Object_089313D0_1> out)) {
    GT_FRAME(0x50u);
    const GuestResult opened = call_address(game, 0x08930074u, {0x29u, id});
    u32 result = 0u;
    if (opened.v0 != 0xFFFFFFFFu || opened.v1 != 0xFFFFFFFFu) {
        const Ptr<Object_089364AC> context = SpecDB_instance(game);
        const u32 found = load_record_by_key(game, context, opened.a1, opened.v0, opened.v1, frame.at(0u));
        if (found != 0u) {
            const u32 record = word(game, frame.at(0u));
            out->f4 = float_at(game, frame.at(4u));
            out->f8 = float_at(game, frame.at(8u));
            out->fC = float_at(game, frame.at(0xCu));
            out->f10 = float_at(game, frame.at(0x10u));
            out->f14 = float_at(game, frame.at(0x14u));
            out->f0 = record;
            for (u32 i = 0u; i < 6u; ++i) {
                const Ptr<Object_089313D0_current> current = SpecDB_instance(game);
                const u32 converted = get_string_by_index(game, current->string_table, word(game, frame.at(0x18u + 4u * i)));
                libc_strcpy(game, out + 0x18u + 8u * i, converted);
            }
            const u32 half = u16_at(game, frame.at(0x34u));
            const u32 byte36 = u8_at(game, frame.at(0x36u));
            const u32 byte37 = u8_at(game, frame.at(0x37u));
            const u32 byte38 = u8_at(game, frame.at(0x38u));
            const u32 byte39 = u8_at(game, frame.at(0x39u));
            const u32 byte3A = u8_at(game, frame.at(0x3Au));
            out->f4E = half;
            out->f48 = byte36;
            out->f49 = byte37;
            out->f4A = byte38;
            out->f4B = byte39;
            out->f4C = byte3A;
            result = 1u;
        }
    }
    return result;
}

// Reads one value from the stream (a1) through its virtual +8 into a frame slot with a temporary reader, then drops the reader.
GT_FUNCTION(0x08970938u, mWidget_load_me_h_grid, Void, (Game &game, u32, Ptr<Object_08970938_1> stream)) {
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    const u32 reader = frame.at(8u);
    const Ptr<Object_08970938_table> table = stream->table;
    make_reader_r2258(game, reader, methods_08CCD978, frame.at(4u));
    call_pointer(game, table->callback, {stream, reader, table});
    destroy_reader_r2258(game, reader);
}

// Reads a word from the stream (a1) through its virtual +8 and passes it to 0x08965DF8(object, 2, value); marks flag 0x20 of
// object+0xE4, and the first time sets bits 4-7 of object+0xE0. Returns the flags word.
GT_FUNCTION(0x08970B80u, mWidget_load_cond_focus, Word, (Game &game, Ptr<mWidget> object, Ptr<Object_08970B80_1> stream)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {31u, 0x2Cu}});
    if ((object->control_flags & 0x20u) == 0u) {
        object->fE0 = with_bit_field(object->fE0, 0xFu, 4u, 4u);
    }
    const u32 reader = frame.at(8u);
    const Ptr<Object_08970B80_table> table = stream->table;
    make_reader_r2258(game, reader, methods_08CCD978, address_of(local_4));
    call_pointer(game, table->callback, {stream, reader, table});
    destroy_reader_r2258(game, reader);
    edit_two_flag_fields(game, object, 2u, local_4);
    const u32 flags = object->control_flags | 0x20u;
    object->control_flags = flags;
    return flags;
}

} // namespace gt::game
