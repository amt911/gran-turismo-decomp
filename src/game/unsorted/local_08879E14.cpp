// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases one reference to the string whose characters are at word(slot); the header lies 0xC bytes before them.
void release_string(Game &game, u32 slot) {
    const u32 data = word(game, slot);
    const u32 header = data - 0xCu;
    if (header == data_shared_empty_cell) return;
    if (static_cast<s32>(exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu)) > 0) return;
    free_memory_3(game, header);
}

// Reads one record from `data`; when its count is positive, builds a 0x7C-byte object for it and attaches it to the owner.
void read_record(Game &game, u32 owner, u32 data, void (*attach)(Game &, u32, u32)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_0886C798, local_4, 4u);
    GT_LOCAL(Object_088755E4_2, reader, 8u);
    Tokenizer_start(game, pointer_cast<Object_08AB85F0>(&reader), data);
    const u32 name_index = Tokenizer_next_word(game, &reader);
    const u32 kind = Tokenizer_next_word(game, &reader);
    const u32 first = parse_text_or_one(game, owner, Tokenizer_next_word(game, &reader));
    const u32 second = parse_text_or_zero(game, owner, Tokenizer_next_word(game, &reader));
    const u32 flag = Tokenizer_next_word(game, &reader);
    if (static_cast<s32>(reader.count) > 0) {
        const u32 list = word(game, owner);
        const u32 object = static_cast<u32>(operator_new(game, 0x7Cu));
        construct_pair_holder_2(game, object, kind, list);
        configure_child_from_options(game, owner, object, first, second, flag);
        build_source_text_string(game, &local_4, word(game, owner), name_index);
        attach(game, object, local_4.text);
        apply_member_parts(game, object, 1u);
        func_0886B2E8(game, word(game, owner), object);
        release_string(game, address_of(local_4));
    }
    release_string(game, address_of(reader));
}

} // namespace

// Reads a record from `data` for `owner`; the new object is attached with set_member_source_from_text.
GT_FUNCTION(0x08879E14u, read_record_with_source_setter, Void, (Game &game, u32 owner, u32 data)) {
    read_record(game, owner, data, with_words<set_member_source_from_text>);
}

// Reads a record from `data` for `owner`; call_global_helper takes only the new object.
GT_FUNCTION(0x0887A0D8u, read_record_and_call_helper, Void, (Game &game, u32 owner, u32 data)) {
    read_record(game, owner, data, [](Game &inner, u32 object, u32) { call_global_helper(inner, object); });
}

} // namespace gt::game
