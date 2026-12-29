// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// 0x08AC44A0: the first NUL in [a0, a1): returns the pointer past it, or 0 when the range ends first.
u32 find_terminator_bounded(Game &game, u32 cursor, u32 end) {
    for (;;) {
        if (!(cursor < end)) {
            cursor = 0u;
            break;
        }
        const u32 character = static_cast<u32>(s8_at(game, cursor));
        ++cursor;
        if (character == 0u) break;
    }
    return cursor;
}

// 0x08B18B58: the first '.' or '[' of the string at a0 (null stays null), or 0 at the end of the string.
u32 find_dot_or_bracket(Game &game, u32 cursor) {
    if (cursor != 0u) {
        u32 character = static_cast<u32>(s8_at(game, cursor));
        for (;;) {
            if (character == 0u) {
                cursor = 0u;
                break;
            }
            if (character == 0x2Eu) break;
            if (character == 0x5Bu) break;
            ++cursor;
            character = static_cast<u32>(s8_at(game, cursor));
        }
    }
    return cursor;
}

// 0x08AD9CD4: a jump-table scale (table at 0x08C90AD8, 18 entries): codes whose entry is 0x08AD9D00 scale a1 by 16, 0x08AD9D08 by 4,
// 0x08AD9D10 return a3, any other entry (and any code of 0x12 or more) scale by 2.
u32 scale_by_code(Game &game, u32 code, u32 value, u32 a3) {
    u32 result = 0u;
    if (!(code < 0x12u)) {
        return value << 1;
    }
    const u32 entry = word(game, code * 4u + methods_08C90AD8);
    switch (entry) {
    case 0x08AD9D00u: result = value << 4; break;
    case 0x08AD9D08u: result = value << 2; break;
    case 0x08AD9D10u: result = a3; break;
    default: result = value << 1; break;
    }
    return result;
}

// 0x08B54940: inserts the node a1 into the list headed at a0 + 0x14 in key order (key at +8; the cursor holds the link to patch): the node
// is linked in, its own links (+0xC, +0x10, +0x14, +0) are cleared and a back pointer to the link goes to +0x18. v0 is the last key
// comparison (untouched when the list is empty).
void insert_sorted(Game &game, u32 head, u32 node) {
    u32 link = head + 0x14u;
    for (;;) {
        const u32 next = word(game, link);
        if (next == 0u) break;
        const bool before = word(game, node + 8u) < word(game, next + 8u);
        link = before ? next + 0x14u : next + 0x10u;
    }
    put(game, link, node);
    put(game, node + 0x18u, link);
    put(game, node + 0xCu, 0u);
    put(game, node + 0x10u, 0u);
    put(game, node + 0x14u, 0u);
    put(game, node, 0u);
}

// 0x08AD8BD0: 1 when the string at a0 contains '?' or '*', else 0.
u32 has_wildcard(Game &game, u32 cursor) {
    u32 character = static_cast<u32>(s8_at(game, cursor));
    if (character == 0u) {
        return 0u;
    }
    u32 found = 0u;
    for (;;) {
        ++cursor;
        found = 1u;
        if (character == 0x3Fu || character == 0x2Au) break;
        character = static_cast<u32>(s8_at(game, cursor));
        if (character == 0u) {
            found = 0u;
            break;
        }
    }
    return found;
}

// 0x08AE35BC: walks the chain from the node at +0x18 of a0 (links at +4; a node whose next link's word at +8 is negative ends the walk, the
// word being read even from address 8 for a null link) and returns 1 when a node's word at +8 equals a1, else 0.
u32 chain_contains(Game &game, u32 a0, u32 wanted) {
    u32 answer = 0u;
    u32 node = word(game, a0 + 0x18u);
    if (static_cast<s32>(word(game, node + 8u)) < 0) node = 0u;
    while (node != 0u) {
        if (word(game, node + 8u) == wanted) {
            return 1u;
        }
        u32 next = word(game, node + 4u);
        answer = static_cast<s32>(word(game, next + 8u)) < 0 ? 1u : 0u;
        if (answer != 0u) next = 0u;
        node = next;
    }
    return 0u;
}

// 0x08B80948: stores the first byte of the string at a2 as a wide char at a1 (a stack slot when a1 is null) when a3 is non-zero; returns
// 1, 0 for an empty string (also for a null a2), and -2 when a3 is zero.
u32 store_wide_char(Game &game, u32 destination, u32 source, u32 convert) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    const u32 slot = destination != 0u ? destination : frame.at(0u);
    if (source == 0u) {
        return 0u;
    }
    u32 result = 0xFFFFFFFEu;
    if (convert != 0u) {
        const u32 character = u8_at(game, source);
        put16(game, slot, static_cast<u16>(character));
        answer = u8_at(game, source);
        result = 1u;
        if (answer == 0u) result = 0u;
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08AC44A0u, func_08AC44A0, Word, (Game &game, Ptr<s8> cursor, u32 end)) {
    return find_terminator_bounded(game, cursor, end);
}

GT_FUNCTION(0x08AD8BD0u, func_08AD8BD0, Word, (Game &game, Ptr<s8> cursor)) {
    return has_wildcard(game, cursor);
}

GT_FUNCTION(0x08AD9CD4u, func_08AD9CD4, Word, (Game &game, u32 code, u32 value, u32, u32 a3)) {
    return scale_by_code(game, code, value, a3);
}

GT_FUNCTION(0x08AE35BCu, func_08AE35BC, Word, (Game &game, Ptr<Object_08AE3158> a0, u32 wanted)) {
    return chain_contains(game, a0, wanted);
}

GT_FUNCTION(0x08B18B58u, func_08B18B58, Word, (Game &game, Ptr<s8> cursor)) {
    return find_dot_or_bracket(game, cursor);
}

GT_FUNCTION(0x08B54940u, func_08B54940, Void, (Game &game, Ptr<Object_08B54810> head, Ptr<Object_08B54858_1> node)) {
    insert_sorted(game, head, node);
}

GT_FUNCTION(0x08B80948u, func_08B80948, Word, (Game &game, Ptr<u32>, Ptr<u16> destination, Ptr<u8> source, u32 convert)) {
    return store_wide_char(game, destination, source, convert);
}

} // namespace gt::game
