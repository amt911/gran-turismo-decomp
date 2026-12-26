// Structured rewrites of functions from 089BA6B0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Links `node` (a1) into the list headed by object+0x44 (a0): node->next = old head, old head->prev = node when non-null,
// head = node. v0 = the old head.
GT_FUNCTION(0x089BA6B0u, func_089BA6B0, Word, (Game &game, u32 object, u32 node)) {
    const u32 head = word(game, object + 0x44u);
    put(game, node + 0x18u, head);
    if (head != 0u) put(game, head + 0x14u, node);
    put(game, object + 0x44u, node);
    return head;
}

// Tail call 0x089BA75C(1, 0xFFFF).
GT_FUNCTION(0x089BA91Cu, func_089BA91C, Word, (Game &game)) {
    return func_089BA75C(game, 0x1u, 0xFFFFu);
}

// Whether object (a0) +0x58 differs from the word at 0x08CF6FDC.
GT_FUNCTION(0x089BAF28u, func_089BAF28, Word, (Game &game, u32 object)) {
    const u32 stored = word(game, 0x08CF6FDCu);
    const u32 field = word(game, object + 0x58u);
    return (field ^ stored) != 0u ? 1u : 0u;
}

// Maintains a map (a2) of nodes keyed by the text the model at self+0x3C names (a0 self, a1 context, a2 map, a3 list):
// with the list empty it inserts or replaces the model's entry; otherwise it compares the head's text against the literal
// and, when equal, calls the model's virtual +0x100 and appends a new node to the list.
GT_FUNCTION(0x089BC7E4u, func_089BC7E4, Void, (Game &game, u32 self, u32 context, u32 map, u32 list)) {
    Frame frame(game, 0x70u);
    func_08A7F3D0(game, self, context, map, list);
    const u32 first = word(game, list);
    if (first == list) {
        u32 model = word(game, self + 0x3Cu);
        if (model == 0u) return;
        if (word(game, model + 4u) == 0u) return;
        const u32 key = frame.at(0x20u);
        func_08A6972C(game, key, 0x08CF6F10u);
        const u32 found = func_08BFE7D0(game, map, key);
        u32 entry = found;
        bool insert = found == map + 4u;
        if (!insert) insert = word(game, key) < word(game, found + 0x10u);
        if (insert) {
            const u32 blank = frame.at(0x0Cu);
            const u32 copy = frame.at(0x2Cu);
            const u32 pair_value = frame.at(0x30u);
            func_08A5D438(game, blank);
            func_08A6972C(game, copy, key);
            func_08A5D424(game, pair_value, blank);
            entry = func_08BFEBAC(game, map, found, copy);
            gt_core_holder_destroy(game, pair_value);
            func_08A69D68(game, copy);
            gt_core_holder_destroy(game, blank);
        }
        const u32 value_slot = entry + 0x14u;
        model = word(game, self + 0x3Cu);
        u32 valid = 0u;
        if (model != 0u && word(game, model + 4u) != 0u) valid = model;
        put(game, frame.at(0x14u), valid);
        func_08A7C0E0(game, frame.at(0x18u), frame.at(0x14u));
        func_08A7B544(game, frame.at(0x1Cu), key, frame.at(0x18u));
        if (value_slot != frame.at(0x1Cu)) gt_core_holder_reset(game, value_slot, word(game, frame.at(0x1Cu)));
        gt_core_holder_destroy(game, frame.at(0x1Cu));
        gt_core_holder_destroy(game, frame.at(0x18u));
        func_08A69D68(game, key);
        return;
    }

    // The first string of the list against the literal.
    const u32 literal = frame.at(8u);
    func_08B85EB8(game, literal, 0x08CA5D44u, frame.at(3u));
    const u32 ours = word(game, literal);
    const u32 theirs = word(game, first + 8u);
    const u32 their_length = word(game, theirs - 0xCu);
    put(game, frame.at(0x24u), their_length);
    const u32 our_length = word(game, ours - 0xCu);
    put(game, frame.at(0x28u), our_length);
    const u32 shortest = our_length < their_length ? frame.at(0x28u) : frame.at(0x24u);
    s32 order = static_cast<s32>(their_length - our_length);
    const u32 compared = gt_libc_memcmp(game, theirs, ours, word(game, shortest));
    if (compared != 0u) order = static_cast<s32>(compared);
    const u32 string_block = ours - 0xCu;
    if (string_block != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, ours - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, string_block);
    if (order != 0) return;

    u32 model = word(game, self + 0x3Cu);
    if (model == 0u) return;
    if (word(game, model + 4u) == 0u) return;
    const u32 head = word(game, list);
    func_08B5C094(game, head);
    const u32 head_string = word(game, head + 8u);
    const u32 head_block = head_string - 0xCu;
    if (head_block != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, head_string - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, head_block);
    func_08A5BC54(game, head);

    model = word(game, self + 0x3Cu);
    u32 target = 0u;
    if (model != 0u && word(game, model + 4u) != 0u) target = model;
    const u32 table = word(game, target);
    const u32 method = word(game, table + 0x100u);
    call_pointer(game, method, {target, context, map, list});

    const u32 added = frame.at(0x10u);
    func_08B85EB8(game, added, 0x08CA5D44u, frame.at(4u));
    const u32 position = word(game, list);
    const u32 node = func_08A5BC20(game, 0x0Cu, 4u);
    if (node + 8u != 0u) func_08B88F44(game, node + 8u, added);
    func_08B5C078(game, node, position);
    const u32 added_string = word(game, added);
    const u32 added_block = added_string - 0xCu;
    if (added_block == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, added_string - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, added_block);
}

// Tail call 0x089BE4BC(word at 0x08CF4CE4), with v0 = 0x08CF0000.
GT_FUNCTION(0x089BE7E4u, func_089BE7E4, Word, (Game &game)) {
    return func_089BE4BC(game, word(game, 0x08CF4CE4u));
}

// Stores value (a1) at object+0x2A8 and tail-calls 0x08B7BB6C(object+0x268, a2).
GT_FUNCTION(0x089BE874u, func_089BE874, Void, (Game &game, u32 object, u32 value, u32 next)) {
    put(game, object + 0x2A8u, value);
    func_08B7BB6C(game, object + 0x268u, next);
}

// Tail call 0x089BE978(1, 0xFFFF).
GT_FUNCTION(0x089BEA08u, func_089BEA08, Word, (Game &game)) {
    return func_089BE978(game, 0x1u, 0xFFFFu);
}

// Tail call 0x089C09AC(word at 0x08CF4D74), with v0 = 0x08CF0000.
GT_FUNCTION(0x089C0D9Cu, func_089C0D9C, Word, (Game &game)) {
    return func_089C09AC(game, word(game, 0x08CF4D74u));
}

} // namespace gt::game
