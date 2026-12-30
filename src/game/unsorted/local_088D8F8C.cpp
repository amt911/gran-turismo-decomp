// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Gives the slot a new shared pointer block: retains the incoming one, releases the old one, then stores it.
void assign_counted(Game &game, u32 slot, u32 incoming) {
    retain_block(game, incoming);
    release_block(game, word(game, slot));
    put(game, slot, incoming);
}

// Copy-assigns a holder (a vector at +0, a word at +0xC, then two shared pointer blocks around a word) from source.
void assign_holder(Game &game, u32 holder, u32 source) {
    GT_FRAME(0x30u);
    if (holder == source) return;
    const u32 begin = word(game, holder);
    const u32 end = word(game, holder + 4u);
    const u32 capacity = word(game, holder + 8u);
    put(game, holder, 0u);
    put(game, holder + 4u, 0u);
    put(game, holder + 8u, 0u);
    put(game, frame.at(0xCu), capacity);
    put(game, frame.at(4u), begin);
    put(game, frame.at(8u), end);
    destroy_shared_entry_range_2(game, begin, end, frame.at(0u));
    const u32 buffer = word(game, frame.at(4u));
    if (buffer != 0u) gt_libc_free(game, buffer);
    assign_shared_entry_vector(game, holder, source);
    const u32 word_c = word(game, source + 0xCu);
    const u32 current_first = word(game, holder + 0x10u);
    put(game, holder + 0xCu, word_c);
    const u32 first = word(game, source + 0x10u);
    if (first != current_first) assign_counted(game, holder + 0x10u, first);
    const u32 word_14 = word(game, source + 0x14u);
    const u32 current_second = word(game, holder + 0x18u);
    put(game, holder + 0x14u, word_14);
    const u32 second = word(game, source + 0x18u);
    if (second != current_second) assign_counted(game, holder + 0x18u, second);
}

} // namespace

// Copy-assigns the holder at +0x65C of the object from source.
GT_FUNCTION(0x088D8F8Cu, assign_holder_2, Void, (Game &game, Ptr<Object_08865F04_2> object, Ptr<Object_088D8F8C_1> source)) {
    assign_holder(game, object + 0x65Cu, source);
}

// Copy-assigns the holder from source.
GT_FUNCTION(0x08B9A958u, copy_assign_holder, Void, (Game &game, Ptr<Object_08B9A958> holder, Ptr<Object_088D8F8C_1> source)) {
    assign_holder(game, holder, source);
}

} // namespace gt::game
