// Functions from 08BE0000 on, in address order.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BE0548u, func_08BE0548, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BE09C0u);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BE08B4u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BE08B4u;
}

GT_FUNCTION(0x08BE0578u, func_08BE0578, Word, (Game &)) {
    return 0x08BE16D0u;
}

GT_FUNCTION(0x08BE0584u, func_08BE0584, Word, (Game &)) {
    return 0x08BE1430u;
}

GT_FUNCTION(0x08BE0590u, func_08BE0590, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BE10C4u);
        put(game, target + 0x74u, 0x08BE0EB8u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BE0EB8u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BE0EB8u;
}

GT_FUNCTION(0x08BE05E4u, func_08BE05E4, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BE0FC4u);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BE0EB8u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BE0EB8u;
}

GT_FUNCTION(0x08BE0614u, func_08BE0614, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BE0AC0u);
        put(game, target + 0x74u, 0x08BE08B4u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BE08B4u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BE08B4u;
}

GT_FUNCTION(0x08BE0668u, func_08BE0668, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BE068Cu, func_08BE068C, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    {
        const u32 table = word(game, child);
        const u32 method = word(game, table + 4u);
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BE13DCu, func_08BE13DC, Void, (Game &game, u32 out, u32 source)) {
    const u32 control = word(game, source + 0x24u);
    put(game, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(game, control + 4u);
            if (uses == 0u) break;
            if (word(game, control + 4u) == uses) {
                put(game, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(game, source + 0x20u);
    put(game, out, object);
}

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BE1528u, func_08BE1528, Void, (Game &game, u32 out, u32 source)) {
    const u32 control = word(game, source + 0x24u);
    put(game, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(game, control + 4u);
            if (uses == 0u) break;
            if (word(game, control + 4u) == uses) {
                put(game, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(game, source + 0x20u);
    put(game, out, object);
}

// Destroys the members of the object: releases its shared and weak blocks, frees its text, then resets its vtable.
GT_FUNCTION(0x08BE1AD4u, func_08BE1AD4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CC68D0u);
    const u32 first = word(game, object + 0x68u);
    if (first != 0u) release_block(game, first);
    const u32 text = word(game, object + 0x50u);
    if (text - 0xCu != 0x08D75298u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, text - 0xCu);
    }
    const u32 offsets[4] = {0x4Cu, 0x44u, 0x3Cu, 0x2Cu};
    for (const u32 offset : offsets) {
        if (offset == 0x2Cu) put(game, object, 0x08CC68F0u);
        const u32 block = word(game, object + offset);
        if (block != 0u) release_block(game, block);
    }
    const u32 weak = word(game, object + 0x24u);
    if (weak != 0u && count_down(game, weak + 8u)) call_virtual(game, weak, 0xCu, {weak});
    put(game, object, 0x08CC3000u);
    return 0x08CC3000u;
}

// Destructor of `self`: releases its shared blocks, its text (at +0x50, unless it is the empty one) and its weak block (+0x24),
// then calls 0x08B64654 on it.
GT_FUNCTION(0x08BE1DA4u, func_08BE1DA4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC68D0u);
    release_block(game, word(game, self + 0x68u));
    const u32 text = word(game, self + 0x50u);
    if (text - 0xCu != 0x08D75298u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B93554(game, text - 0xCu);
    }
    release_block(game, word(game, self + 0x4Cu));
    release_block(game, word(game, self + 0x44u));
    release_block(game, word(game, self + 0x3Cu));
    const u32 base_block = word(game, self + 0x2Cu);
    put(game, self, 0x08CC68F0u);
    release_block(game, base_block);
    const u32 weak = word(game, self + 0x24u);
    if (weak != 0u && count_down(game, weak + 8u)) call_virtual(game, weak, 0xCu, {weak});
    put(game, self, 0x08CC3000u);
    func_08B64654(game, self);
}

// Calls the function pointer at +0x10 with the word at +0xC.
GT_FUNCTION(0x08BE3BC0u, func_08BE3BC0, Word, (Game &game, u32 self)) {
    const u32 method = word(game, self + 0x10u);
    const u32 argument_value = word(game, self + 0xCu);
    low_word_before(game, self);
    return call_address(game, method, {argument_value}).v0;
}

// 0x08BE3BD0 (a1 = a list node, a2 = an amount): allocates a 0x1C-byte record (0x08B62344), copies the node's +0xC and +0x14 links into it
// with the amount at +0x18, moves the amount from the node's +0x18 to its +0x14, and links the record in as the node's new first entry
// (the node's list head at +0, and the record's owner at +0x10). v0 is the record, or 0 when the allocation failed.
GT_FUNCTION(0x08BE3BD0u, func_08BE3BD0, Word, (Game &game, u32, u32 node, u32 amount)) {
    Frame frame(game, 0x10u);
    const u32 record = static_cast<u32>(func_08B62344(game, 0x1Cu));
    if (record != 0u) {
        put(game, record + 0x18u, amount);
        put(game, record + 0x14u, word(game, node + 0x14u));
        put(game, record + 0xCu, word(game, node + 0xCu));
        const u32 owner_link = word(game, node + 0xCu);
        put(game, node + 0x14u, word(game, node + 0x14u) + amount);
        put(game, node + 0x18u, word(game, node + 0x18u) - amount);
        put(game, record + 0x10u, node);
        if (owner_link != 0u) put(game, owner_link + 0x10u, record);
        const u32 head = word(game, node);
        put(game, node + 0xCu, record);
        if (head == 0u) {
            put(game, record, 0u);
        } else {
            put(game, record + 4u, 0u);
            put(game, record, head);
            put(game, record + 8u, word(game, head));
            const u32 head_next = word(game, head);
            if (head_next != 0u) put(game, head_next + 4u, record);
            put(game, head, record);
        }
    }
    return record;
}

} // namespace gt::game
