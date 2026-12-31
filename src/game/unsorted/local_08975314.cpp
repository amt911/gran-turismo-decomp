// Functions that share the helpers of this file.
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Gives back one reference to a string's characters; the shared empty string is never counted.
void release_string(Game &game, u32 data) {
    const u32 block = data - 0xCu;
    if (block == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, block);
}

// Compares two strings as the original's inlined compare does: zero when equal. The two lengths are left in the frame.
u32 compare_strings(Game &game, u32 text, u32 literal, u32 text_slot, u32 literal_slot) {
    const u32 text_length = word(game, text - 0xCu);
    put(game, text_slot, text_length);
    const u32 literal_length = word(game, literal - 0xCu);
    put(game, literal_slot, literal_length);
    const u32 shortest = word(game, literal_length < text_length ? literal_slot : text_slot);
    const u32 answer = gt_libc_memcmp(game, text, literal, shortest);
    return answer != 0u ? answer : text_length - literal_length;
}

// When the name of `self` (+4) is one of the literals `first` or `second`, reads a braced block from `stream`,
// offering each item to the object at self+0xC and passing over those it does not take.
void scan_block(Game &game, u32 self, u32 stream, u32 first, u32 second) {
    GT_FRAME(0x50u);
    const u32 copy_a = frame.at(0x14u);
    const u32 copy_b = frame.at(0x10u);
    const u32 cell = frame.at(0x20u);
    String_copy(game, copy_a, self + 4u);
    String_from_text(game, frame.at(0xCu), first, frame.at(6u));
    const u32 literal = word(game, frame.at(0xCu));
    const u32 difference = compare_strings(game, word(game, copy_a), literal, frame.at(0x1Cu), frame.at(0x18u));
    release_string(game, literal);
    bool equal = true;
    if (difference != 0u) {
        String_copy(game, copy_b, self + 4u);
        String_from_text(game, frame.at(8u), second, frame.at(4u));
        const u32 other = word(game, frame.at(8u));
        const u32 difference_other = compare_strings(game, word(game, copy_b), other, frame.at(0x18u), frame.at(0x1Cu));
        release_string(game, other);
        equal = difference_other == 0u;
        release_string(game, word(game, copy_b));
    }
    release_string(game, word(game, copy_a));
    if (!equal) return;
    put(game, cell, &g_empty_string_table);
    read_and_store_token(game, stream, cell);
    while (true) {
        const u32 item = read_and_store_token(game, stream, cell);
        if (item == 0xFFFFFFFFu || item == 0x7Du) break;
        const u32 owner = word(game, self + 0xCu);
        if (call_virtual(game, owner, 8u, {owner, stream, cell}).v0 == 0u) skip_brace_block(game, stream, 0);
    }
    release_string(game, word(game, cell));
}

} // namespace

// Reads the block of `stream` for `self` when its name is one of the two literals of this class.
GT_FUNCTION(0x08975314u, Class_08CCDE38_read_named_block, Void, (Game &game, u32 self, Ptr<Object_08970758_1> stream)) {
    scan_block(game, self, stream, text_08CA2CE0, text_08CA2D58);
}

// Reads the block of `stream` for `self` when its name is one of the two literals of this class.
GT_FUNCTION(0x089A16CCu, Class_08CCE718_read_named_block, Void, (Game &game, Ptr<Object_089A16CC> self, Ptr<Object_08970758_1> stream)) {
    scan_block(game, self, stream, text_08CA4A7C, text_08CA4AF4);
}

// Reads the block of `stream` for `self` when its name is one of the two literals of this class.
GT_FUNCTION(0x089F8B2Cu, Class_08CCFCE0_read_matching_block, Void, (Game &game, u32 self, Ptr<Object_08970758_1> stream)) {
    scan_block(game, self, stream, text_08CA84EC, text_08CA856C);
}

// Reads the block of `stream` for `self` when its name is one of the two literals of this class.
GT_FUNCTION(0x08A05D3Cu, Class_08CCFFC0_read_named_block, Void, (Game &game, u32 self, Ptr<Object_08970758_1> stream)) {
    scan_block(game, self, stream, text_08CA8E4C, text_08CA8EC4);
}

} // namespace gt::game
