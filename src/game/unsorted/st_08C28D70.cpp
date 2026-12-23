// Structured rewrites of functions from 08C28D70 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C28D70 {

using namespace gt::game::structured;

// Inserts a script value (a2) into a red-black tree (a0) with a position hint (a1), as libstdc++'s insert_unique with a
// hint: compares through the comparator (tree->0)->0x2C, appends after the rightmost, checks the hint on either side,
// else falls back to the plain insert 0x08C28AC0; returns the node (or hint) the value ended up at.
void func_08C28D70(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 hint = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    const u32 result = frame.at(0u);
    const u32 arguments = frame.at(0x1Cu);
    const u32 comparator_owner = word(rt, tree);
    const auto less = [&](u32 left, u32 right) {
        call(rt, ctx, 0x08A76AA0u, {result});
        call(rt, ctx, 0x08A76AA0u, {arguments});
        call(rt, ctx, 0x08A76AA0u, {arguments + 4u});
        if (arguments != left) call(rt, ctx, 0x08A5BAD8u, {arguments, word(rt, left)});
        if (arguments + 4u != right) call(rt, ctx, 0x08A5BAD8u, {arguments + 4u, word(rt, right)});
        const u32 comparator = word(rt, comparator_owner + 0x2Cu);
        if (comparator == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15A0u});
        call_virtual(rt, ctx, comparator, 0xCCu, {comparator, result, 2u, arguments});
        const u32 answer_object = word(rt, result);
        if (answer_object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB15A0u});
        const u32 answer = call_virtual(rt, ctx, answer_object, 0x30u, {answer_object});
        call(rt, ctx, guest::holder_destroy, {arguments + 4u});
        call(rt, ctx, guest::holder_destroy, {arguments});
        call(rt, ctx, guest::holder_destroy, {result});
        return answer != 0u;
    };
    if (hint == tree + 4u) {
        if (word(rt, tree + 0x14u) != 0u && less(word(rt, tree + 0x10u) + 0x10u, value)) {
            const u32 parent = word(rt, tree + 0x10u);
            give(ctx, call(rt, ctx, 0x08C28918u, {tree, 0u, parent, value}));
            return;
        }
        give(ctx, call(rt, ctx, 0x08C28AC0u, {tree, value}));
        return;
    }
    if (less(value, hint + 0x10u)) {
        if (word(rt, tree + 0xCu) == hint) {
            give(ctx, call(rt, ctx, 0x08C28918u, {tree, hint, hint, value}));
            return;
        }
        const u32 before = call(rt, ctx, 0x08B5F174u, {hint, hint});
        if (!less(before + 0x10u, value)) {
            give(ctx, call(rt, ctx, 0x08C28AC0u, {tree, value}));
            return;
        }
        if (word(rt, before + 0xCu) != 0u) {
            give(ctx, call(rt, ctx, 0x08C28918u, {tree, hint, hint, value}));
            return;
        }
        give(ctx, call(rt, ctx, 0x08C28918u, {tree, 0u, before, value}));
        return;
    }
    if (!less(hint + 0x10u, value)) {
        give(ctx, hint);
        return;
    }
    if (word(rt, tree + 0x10u) == hint) {
        give(ctx, call(rt, ctx, 0x08C28918u, {tree, 0u, hint, value}));
        return;
    }
    const u32 after = call(rt, ctx, 0x08B5F100u, {hint});
    if (!less(value, after + 0x10u)) {
        give(ctx, call(rt, ctx, 0x08C28AC0u, {tree, value}));
        return;
    }
    if (word(rt, hint + 0xCu) != 0u) {
        give(ctx, call(rt, ctx, 0x08C28918u, {tree, after, after, value}));
        return;
    }
    give(ctx, call(rt, ctx, 0x08C28918u, {tree, 0u, hint, value}));
}

// Destructor of an object (a0): stores vtable 0x08CD41C8 at +0, destroys the holder at +8, stores vtable 0x08CD1F30
// at +0 and tail-calls the holder destructor on +4.
void func_08C29860(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD41C8u);
        call(rt, ctx, guest::holder_destroy, {self + 8u});
        put(rt, self, 0x08CD1F30u);
    }
    tail_call(ctx, guest::holder_destroy, {self + 4u});
}

// Copies the words in [first, last) (a0, a1) to the address at cursor (a2), advancing the cursor; a null cursor skips the
// stores; returns the advanced cursor.
void func_08C2AA50(Runtime &rt, AllegrexContext &ctx) {
    u32 first = argument(ctx, 0);
    const u32 last = argument(ctx, 1);
    u32 cursor = argument(ctx, 2);
    while (first != last) {
        if (cursor != 0u) put(rt, cursor, word(rt, first));
        first += 4u;
        cursor += 4u;
    }
    give(ctx, cursor);
}

// Copies the 0x10-byte record at a2 into the one at a0: 0x08A6972C(a0) first, then the words at +0 and +4, the
// 0x08B88F44(a0+0xC, a2+8) copy, and the word at +0xC.
void func_08C2BB2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    call(rt, ctx, 0x08A6972Cu, {record});
    const u32 first = word(rt, source);
    const u32 second = word(rt, source + 4u);
    put(rt, record + 4u, first);
    put(rt, record + 8u, second);
    call(rt, ctx, 0x08B88F44u, {record + 0xCu, source + 8u});
    const u32 tail_word = word(rt, source + 0xCu);
    put(rt, record + 0x10u, tail_word);
    give(ctx, tail_word);
}

// Destructor of an object (a0): stores vtable 0x08CD48A8 at +0, destroys the holder at +4, stores vtable 0x08CBE7C8
// at +0 and tail-calls 0x08B64654(self).
void func_08C2DE90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD48A8u);
        call(rt, ctx, guest::holder_destroy, {self + 4u});
        put(rt, self, 0x08CBE7C8u);
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// Destroys a circular list whose head is a0 (the last node points back at the head): every node but the head is
// released with 0x08A5BC54(node, 0xC, 4), reading the next node before the call.
void func_08C2F9A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, head);
    while (node != head) {
        const u32 next = word(rt, node);
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    }
}

// Divides the 64-bit value out[4]:out[0] by d = hi:lo (a3:a2) in steps of 4d, 4d, 2d and d: writes the remainder
// back to out[0] and out[4] and returns the quotient (v0) and the high word of the remainder (v1).
void func_08C3029C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 lo = argument(ctx, 2);
    const u32 hi = argument(ctx, 3);
    const u64 d = (static_cast<u64>(hi) << 32) | lo;
    const u64 d4 = d << 2;
    const u64 d2 = d << 1;
    u64 n = (static_cast<u64>(word(rt, out + 4u)) << 32) | word(rt, out);
    u32 quotient = 0u;
    if (n >= d4) {
        n -= d4;
        quotient = 4u;
        if (n >= d4) {
            n -= d4;
            quotient = 8u;
        }
    }
    if (n >= d2) {
        n -= d2;
        quotient += 2u;
    }
    if (n >= d) {
        n -= d;
        quotient += 1u;
    }
    give_pair(ctx, quotient, static_cast<u32>(n >> 32));
    put(rt, out, static_cast<u32>(n));
    put(rt, out + 4u, static_cast<u32>(n >> 32));
}

// For count (a1) entries 4 bytes apart starting at address (a0), calls 0x08B88F44(entry, argument a2) for each non-null
// entry; a zero count returns at once.
void func_08C30E0C(Runtime &rt, AllegrexContext &ctx) {
    u32 entry = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 argument_value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (count == 0u) return;
    u32 index = 0u;
    do {
        ++index;
        if (entry != 0u) call(rt, ctx, 0x08B88F44u, {entry, argument_value});
        entry += 4u;
    } while (count != index);
}

// Tail jump to 0x08AA195C(a0, sign-extended low byte of a1).
void func_08C31304(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    tail_call(ctx, 0x08AA195Cu, {argument(ctx, 0), static_cast<u32>(static_cast<s32>(static_cast<s8>(value)))});
}

// Tail jump to 0x08AA19DC(a0, sign-extended low halfword of a1).
void func_08C3131C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 1);
    tail_call(ctx, 0x08AA19DCu, {argument(ctx, 0), static_cast<u32>(static_cast<s32>(static_cast<s16>(value)))});
}

// Looks up the key held by holder (a1) in the tree (a0) by memcmp of the strings at the key (length at key-0xC),
// inserting a new node (0x08C339E8) when the key is new; returns the node (v0) and whether it was inserted (v1).
void func_08C33AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 tree = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u}, {21u, 0x24u},
                            {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    u32 node = word(rt, tree + 8u);
    u32 parent = tree + 4u;
    bool below = true;
    while (node != 0u) {
        const u32 key = word(rt, holder);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_size);
        const u32 node_key = word(rt, node + 0x10u);
        const u32 node_size = word(rt, node_key - 0xCu);
        put(rt, frame.at(0u), node_size);
        const u32 shorter = node_size < key_size ? node_size : key_size;
        const u32 answer = call(rt, ctx, guest::memcmp, {key, node_key, shorter});
        const s32 order = signed_of(answer != 0u ? answer : key_size - node_size);
        below = order < 0;
        const u32 next = below ? word(rt, node + 8u) : word(rt, node + 0xCu);
        if (next == 0u) {
            parent = node;
            break;
        }
        node = next;
    }
    u32 inserted = 0u;
    if (below && parent == word(rt, tree + 0xCu)) {
        node = call(rt, ctx, 0x08C339E8u, {tree, 0u, parent, holder});
        inserted = 1u;
    } else {
        if (below) node = call(rt, ctx, 0x08B5F174u, {parent});
        const u32 key = word(rt, holder);
        const u32 node_key = word(rt, node + 0x10u);
        const u32 node_size = word(rt, node_key - 0xCu);
        put(rt, frame.at(0u), node_size);
        const u32 key_size = word(rt, key - 0xCu);
        put(rt, frame.at(4u), key_size);
        const u32 shorter = key_size < node_size ? key_size : node_size;
        const u32 answer = call(rt, ctx, guest::memcmp, {node_key, key, shorter});
        const s32 order = signed_of(answer != 0u ? answer : node_size - key_size);
        if (order < 0) {
            node = call(rt, ctx, 0x08C339E8u, {tree, 0u, parent, holder});
            inserted = 1u;
        }
    }
    put8(rt, frame.at(0xCu), inserted);
    give_pair(ctx, node, inserted);
}

} // namespace st_08C28D70
} // namespace gt::game

GT_DECOMP(0x08C28D70u, gt::game::st_08C28D70::func_08C28D70, gt::ReturnKind::Word);
GT_DECOMP(0x08C29860u, gt::game::st_08C28D70::func_08C29860, gt::ReturnKind::Word);
GT_DECOMP(0x08C2AA50u, gt::game::st_08C28D70::func_08C2AA50, gt::ReturnKind::Word);
GT_DECOMP(0x08C2BB2Cu, gt::game::st_08C28D70::func_08C2BB2C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2DE90u, gt::game::st_08C28D70::func_08C2DE90, gt::ReturnKind::Word);
GT_DECOMP(0x08C2F9A4u, gt::game::st_08C28D70::func_08C2F9A4, gt::ReturnKind::Word);
GT_DECOMP(0x08C3029Cu, gt::game::st_08C28D70::func_08C3029C, gt::ReturnKind::Word);
GT_DECOMP(0x08C30E0Cu, gt::game::st_08C28D70::func_08C30E0C, gt::ReturnKind::Word);
GT_DECOMP(0x08C31304u, gt::game::st_08C28D70::func_08C31304, gt::ReturnKind::Word);
GT_DECOMP(0x08C3131Cu, gt::game::st_08C28D70::func_08C3131C, gt::ReturnKind::Word);
GT_DECOMP(0x08C33AE8u, gt::game::st_08C28D70::func_08C33AE8, gt::ReturnKind::Word);
