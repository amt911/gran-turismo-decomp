// Functions that share the helpers of this file.
#include "gt/globals/08D75.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B6.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

void release_string(Game &game, u32 string, u32 frame_slot) {
    const u32 body = string - 0xCu;
    if (body == data_shared_empty_cell) return;
    const u32 references = exchange_and_add(game, string - 4u, 0xFFFFFFFFu);
    if (static_cast<s32>(references) <= 0) free_memory_3(game, body);
}

// A vector of words at self + `offset` (begin / end pointers) resized to a1 elements: 0x08B85798 trims the tail when it is longer,
// 0x08B85F30 appends the difference, filling with a temporary built at frame +0 (0x08A76AA0, released after).
u32 resize_word_vector(Game &game, u32 self, u32 count, u32 offset) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 vector = self + offset;
    Holder_make_empty(game, address_of(local_0));
    const u32 begin = word(game, self + offset);
    const u32 end = word(game, vector + 4u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (count < size) {
        erase_holder_range(game, vector, begin + count * 4u, end);
    } else {
        fill_insert_holder_copies(game, vector, end, count - size, &local_0);
    }
    return gt_core_holder_destroy(game, &local_0);
}

u32 release_counted(Game &game, u32 counted) {
    u32 answer = 0u;
    if (counted == 0u) return 0u;
    const u32 uses = word(game, counted + 4u);
    put(game, counted + 4u, uses - 1u);
    if (uses != 1u) return 0u;
    call_pointer(game, word(game, word(game, counted) + 8u), {counted});
    const u32 weak = word(game, counted + 8u);
    put(game, counted + 8u, weak - 1u);
    if (weak != 1u) return 0u;
    answer = word(game, counted);
    const u32 destroy = word(game, answer + 0xCu);
    return destroy;
}

} // namespace

GT_FUNCTION(0x08876D70u, func_08876D70, Void, (Game &game, Ptr<Object_08876D70> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, text, 4u);
    Tokenizer_start(game, &text, source);
    const Ptr<s8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    func_08B77BFC(game, name);
    func_0886AFA8(game, self->f0);
    func_0887C968(game);
    release_string(game, text.f0, frame.at(0u));
}

GT_FUNCTION(0x08877964u, parse_and_set_fourth_flag, Void, (Game &game, Ptr<Object_08877964> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, text, 4u);
    Tokenizer_start(game, &text, source);
    const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    const u32 found = parse_text_or_one(game, self, name);
    set_flag_bit(game, self->target, 3u, (found ^ 1u) & 0xFFu);
    release_string(game, text.f0, frame.at(0u));
}

GT_FUNCTION(0x088781B4u, parse_and_set_fifth_flag, Void, (Game &game, Ptr<Object_088781B4> self, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08AB85F0, text, 4u);
    Tokenizer_start(game, &text, source);
    const Ptr<u8> name = Tokenizer_next_word(game, pointer_cast<Object_088755E4_2>(&text));
    const u32 found = parse_text_or_one(game, self, name);
    set_flag_bit(game, self->target, 4u, (found ^ 1u) & 0xFFu);
    release_string(game, text.f0, frame.at(0u));
}

GT_FUNCTION(0x088FC630u, Class_08CC4200_reset_shared_reference, Void, (Game &game, Ptr<Object_088FBC1C> self)) {
    u32 target = 0u;
    Ptr<Object_088FC630_counted> counted = 0u;
    {
        GT_FRAME(0x10u);
        counted = self->counted_block;
        self->f10 = 0u;
        self->counted_block = 0u;
        target = release_counted(game, counted);
    }
    if (target != 0u) call_address(game, target, {counted});
}

GT_FUNCTION(0x08B64DB0u, Ctype_do_toupper_range, Word, (Game &game, Ptr<Object_08B64DB0> facet, Ptr<u8> first, u32 last)) {
    GT_FRAME(0x20u);
    if (first < last) {
        for (u32 at = first; at != last; ++at) {
            const u32 character = sext(*Ptr<u8>{at}, 8);
            const u32 converted = call_pointer(game, facet->method_table->f8, {facet, character}).v0;
            *Ptr<u8>{at} = static_cast<u8>(converted);
        }
    }
    return last;
}

GT_FUNCTION(0x08B64E74u, Ctype_do_tolower_range, Word, (Game &game, Ptr<Object_08B64E74> facet, Ptr<u8> first, u32 last)) {
    GT_FRAME(0x20u);
    if (first < last) {
        for (u32 at = first; at != last; ++at) {
            const u32 character = sext(*Ptr<u8>{at}, 8);
            const u32 converted = call_pointer(game, facet->method_table->f10, {facet, character}).v0;
            *Ptr<u8>{at} = static_cast<u8>(converted);
        }
    }
    return last;
}

GT_FUNCTION(0x08B861C0u, hArray_resize, Word, (Game &game, Ptr<hArray> self, u32 count)) {
    return resize_word_vector(game, self, count, 0x14u);
}

} // namespace gt::game
