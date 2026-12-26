// Structured rewrites of functions from 08C1B4D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Destroys a subtree of the tree `tree`: recurses into each node's +0xC child, frees the node (0x18 bytes) and goes on along +8.
GT_FUNCTION(0x08C1EC60u, func_08C1EC60, Void, (Game &game, u32 tree, u32 node)) {
    Frame frame(game, 0x10u);
    while (node != 0u) {
        func_08C1EC60(game, tree, word(game, node + 0xCu));
        const u32 next = word(game, node + 8u);
        func_08A5BC54(game, node);
        node = next;
    }
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Tears down an object: calls 0x08C1B474 on it, installs the table 0x08CD1E60 and continues with 0x08B28DCC on its member at +0x110.
GT_FUNCTION(0x08C1B4D8u, func_08C1B4D8, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08C1B474(game, object);
        put(game, object, 0x08CD1E60u);
    }
    return func_08B28DCC(game, object + 0x110u);
}

// Takes the bounds of a range from 0x08C1B7AC and 0x08C1BC9C (object, key), counts the steps between them and passes the range to
// 0x08C1C304. Returns the count.
GT_FUNCTION(0x08C1C42Cu, func_08C1C42C, Void, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 first = func_08C1B7AC(game, object, key);
    const u32 last = func_08C1BC9C(game, object, key);
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            cursor = func_08B5F100(game, cursor);
            ++count;
        } while (cursor != last);
    }
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), last);
    func_08C1C304(game, object, first, last);
}

// Takes the bounds of a range from 0x08C1BAF8 and 0x08C1BA58 (object, key), counts the steps between them and passes the range to
// 0x08C1C4B8. Returns the count.
GT_FUNCTION(0x08C1C5E0u, func_08C1C5E0, Void, (Game &game, u32 object, u32 key)) {
    Frame frame(game, 0x30u);
    const u32 first = func_08C1BAF8(game, object, key);
    const u32 last = func_08C1BA58(game, object, key);
    u32 count = 0u;
    if (first != last) {
        u32 cursor = first;
        do {
            cursor = func_08B5F100(game, cursor);
            ++count;
        } while (cursor != last);
    }
    put(game, frame.at(0u), first);
    put(game, frame.at(4u), last);
    func_08C1C4B8(game, object, first, last);
}

// std::string::find(character, position): the offset of the character (searched by 0x08B79998) from the start of the string, or -1.
// The string's length is the word 0xC bytes before its characters.
GT_FUNCTION(0x08C1C89Cu, func_08C1C89C, Word, (Game &game, u32 string, u32 character, u32 position)) {
    Frame frame(game, 0x10u);
    const u32 text = word(game, string);
    const u32 length = word(game, text - 0xCu);
    if (position < length) {
        const u32 extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
        const u32 found = func_08B79998(game, text + position, extended, length - position);
        if (found != 0u) {
            return found - text;
        }
    }
    return 0xFFFFFFFFu;
}

// Inserts a new 0x14-byte node holding *value_slot into the tree of `tree` next to `parent`; it goes left when forced, at the
// header, or when its string compares lower. Returns the node (and the new size in v1).
GT_FUNCTION(0x08C1CF0Cu, func_08C1CF0C, Word, (Game &game, u32 tree, u32 force_left, u32 parent, u32 value_slot)) {
    const u32 header = tree + 4u;
    Frame frame(game, 0x20u);
    bool left = true;
    if (force_left == 0u && parent != header) {
        const u32 value = word(game, value_slot);
        const u32 parent_value = word(game, parent + 0x10u);
        const u32 text = word(game, value);
        const u32 parent_text = word(game, parent_value);
        left = signed_of(gt_libc_strcmp(game, text, parent_text)) < 0;
    }
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x14u));
    if (node + 0x10u != 0u) put(game, node + 0x10u, word(game, value_slot));
    func_08B5F2B8(game, left ? 1u : 0u, node, parent, header);
    const u32 size = word(game, tree + 0x14u) + 1u;
    put(game, tree + 0x14u, size);
    return node;
}

// Inserts a new 0x18-byte node holding the two words at `source` into the tree of `tree` next to `parent`; it goes left when
// forced, at the header, or when its signed key is lower. Returns the node (and the new size in v1).
GT_FUNCTION(0x08C1ED4Cu, func_08C1ED4C, Word, (Game &game, u32 tree, u32 force_left, u32 parent, u32 source)) {
    const u32 header = tree + 4u;
    Frame frame(game, 0x20u);
    bool left = true;
    if (force_left == 0u && parent != header) left = s32_at(game, source) < s32_at(game, parent + 0x10u);
    const u32 node = func_08A5BC20(game, 0x18u, 4u);
    if (node + 0x10u != 0u) {
        const u32 high = word(game, source + 4u);
        const u32 low = word(game, source);
        put(game, node + 0x10u, low);
        put(game, node + 0x14u, high);
    }
    func_08B5F2B8(game, left ? 1u : 0u, node, parent, header);
    const u32 size = word(game, tree + 0x14u) + 1u;
    put(game, tree + 0x14u, size);
    return node;
}

// Empties the list with sentinel `list`: destroys the holder at +8 of each node and frees the node (0xC bytes).
GT_FUNCTION(0x08C1F510u, func_08C1F510, Void, (Game &game, u32 list)) {
    Frame frame(game, 0x10u);
    u32 node = word(game, list);
    if (node == list) return;
    u32 next = word(game, node);
    for (;;) {
        gt_core_holder_destroy(game, node + 8u);
        func_08A5BC54(game, node);
        node = next;
        if (node == list) break;
        next = word(game, node);
    }
}

// Converts `source` with 0x08A61624 and hands the result, with the object's member at +8, to 0x08A7DF34.
GT_FUNCTION(0x08C1F830u, func_08C1F830, Void, (Game &game, u32 object, u32 source)) {
    u32 converted;
    {
        Frame frame(game, 0x10u);
        converted = func_08A61624(game, source);
    }
    func_08A7DF34(game, converted, object + 8u);
}

// Builds three temporary holders from `source` and `context`, gives the last one to the object (0x08A7C5C8) and destroys them.
GT_FUNCTION(0x08C203C8u, func_08C203C8, Void, (Game &game, u32 object, u32 context, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 first = frame.at(0u);
    const u32 second = frame.at(4u);
    const u32 third = frame.at(8u);
    func_08A76ABC(game, first, source);
    func_08BF7C60(game, second, first);
    func_08A758BC(game, third, context, object, second);
    func_08A7C5C8(game, object, third);
    gt_core_holder_destroy(game, third);
    gt_core_holder_destroy(game, second);
    gt_core_holder_destroy(game, first);
}

// Makes a temporary holder from the object's word at +8 (0x08A5FA8C), passes it to 0x08A61584 on `target` and destroys it.
GT_FUNCTION(0x08C211D0u, func_08C211D0, Word, (Game &game, u32 object, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 holder = frame.at(0u);
    func_08A5FA8C(game, holder, word(game, object + 8u));
    func_08A61584(game, target, holder);
    return gt_core_holder_destroy(game, holder);
}

// Describes `object` into the three words at `out` (its +8 pointer, an index from 0x08A905B4, its +0x10 word) and returns 1;
// returns 0 when the +8 pointer is null.
GT_FUNCTION(0x08C213F0u, func_08C213F0, Word, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x20u);
    u32 owner = word(game, object + 8u);
    if (owner == 0u) {
        return 0u;
    }
    const u32 record = word(game, owner + 0x30u);
    const u32 end = word(game, object + 0xCu);
    if (record == 0u) {
        gt_core_null_object_check(game);
        owner = word(game, object + 8u);
    }
    const s32 index = (signed_of(end - word(game, record + 0x1Cu)) >> 2) - 1;
    put(game, out, func_08A905B4(game, owner, static_cast<u32>(index)));
    put(game, out + 4u, word(game, object + 8u));
    put(game, out + 8u, word(game, object + 0x10u));
    return 1u;
}

} // namespace gt::game
