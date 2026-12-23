// Structured rewrites of functions from 08C333A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C333A0 {

using namespace gt::game::structured;

// Inserts the text holder a3 into the list of the owner a0 as a new 0x18-byte node (sorted by 0x08B36170 when the flag a1 is clear and
// the node a2 is not the list head); returns the new node.
void func_08C333A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(rt, holder);
        const u32 node_head = word(rt, node + 0x10u);
        const u32 holder_length = word(rt, holder_head - 0xCu);
        const u32 node_length = word(rt, node_head - 0xCu);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Same insert as 0x08C333A0 for the owner a0, flag a1, node a2 and text holder a3; returns the new node.
void func_08C339E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(rt, holder);
        const u32 node_head = word(rt, node + 0x10u);
        const u32 holder_length = word(rt, holder_head - 0xCu);
        const u32 node_length = word(rt, node_head - 0xCu);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Fills the container a1 from the source a2 (its first object is virtual slot 0x94, 0x08C31A00 records its kind) and walks the
// iterator holder built by virtual slot 0xA8, appending two holder pairs per item through 0x08C34248.
void func_08C34358(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1), args = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 first_slot = frame.at(0u), second_slot = frame.at(4u), iterator_slot = frame.at(8u), holder_slot = frame.at(0xCu);
    constexpr u32 kNull = 0x08CB30B8u, kIterNull = 0x08CB3150u;
    u32 object = word(rt, args);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
    const u32 kind = call_virtual(rt, ctx, object, 0x94u, {object});
    call(rt, ctx, 0x08C31A00u, {out, kind});
    object = word(rt, args);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
    call_virtual(rt, ctx, object, 0xA8u, {iterator_slot, object});
    for (;;) {
        u32 holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        u32 cursor = word(rt, holder + 0x14u);
        if (call_virtual(rt, ctx, cursor, 8u, {cursor}) == 0u) break;
        holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        cursor = word(rt, holder + 0x14u);
        call_virtual(rt, ctx, cursor, 0xCu, {cursor});
        holder = word(rt, iterator_slot);
        if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {kIterNull});
        const u32 item = word(rt, holder + 0x14u);
        call(rt, ctx, 0x08A76ABCu, {holder_slot, item + 4u});
        for (u32 flag = 0u; flag < 2u; ++flag) {
            const u32 target = flag == 0u ? second_slot : first_slot;
            const u32 source = word(rt, holder_slot);
            if (source == 0u) call(rt, ctx, 0x08A5BB7Cu, {kNull});
            call_virtual(rt, ctx, source, 0x84u, {target, source, flag});
            call(rt, ctx, 0x08C34248u, {out, target});
            call(rt, ctx, 0x08A5B9ECu, {target});
        }
        call(rt, ctx, 0x08A5B9ECu, {holder_slot});
    }
    call(rt, ctx, 0x08A5B9ECu, {iterator_slot});
}

// Searches the binary tree rooted at self[8] (sentinel self + 4) for the key: the node with the same word +0x14 and the same
// text as the key, or the sentinel when there is none.
void func_08C34FE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = self + 4u;
    u32 node = word(rt, self + 8u);
    u32 candidate = end;
    if (node != 0u) {
        const u32 wanted = word(rt, key + 4u);
        for (;;) {
            const u32 current = word(rt, node + 0x14u);
            u32 next;
            if (current < wanted) {
                next = word(rt, node + 0xCu);
            } else if (wanted < current) {
                next = word(rt, node + 8u);
                candidate = node;
            } else {
                const u32 node_text = word(rt, node + 0x10u);
                const u32 key_text = word(rt, key);
                const u32 node_length = word(rt, node_text - 0xCu);
                const u32 key_length = word(rt, key_text - 0xCu);
                const u32 shorter = key_length < node_length ? key_length : node_length;
                const u32 order = call(rt, ctx, 0x08B36170u, {node_text, key_text, shorter});
                if (signed_of(order != 0u ? order : node_length - key_length) < 0) {
                    next = word(rt, node + 0xCu);
                } else {
                    next = word(rt, node + 8u);
                    candidate = node;
                }
            }
            node = next;
            if (next == 0u) break;
        }
    }
    if (candidate == end) {
        give(ctx, end);
        return;
    }
    const u32 wanted = word(rt, key + 4u);
    const u32 found = word(rt, candidate + 0x14u);
    if (wanted < found) {
        give(ctx, end);
        return;
    }
    if (found < wanted) {
        give(ctx, candidate);
        return;
    }
    const u32 key_text = word(rt, key);
    const u32 candidate_text = word(rt, candidate + 0x10u);
    const u32 key_length = word(rt, key_text - 0xCu);
    const u32 candidate_length = word(rt, candidate_text - 0xCu);
    const u32 shorter = candidate_length < key_length ? candidate_length : key_length;
    const u32 order = call(rt, ctx, 0x08B36170u, {key_text, candidate_text, shorter});
    give(ctx, signed_of(order != 0u ? order : key_length - candidate_length) < 0 ? end : candidate);
}

// Destroys each 4-byte holder element in [first, last).
void func_08C351DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != last; element += 4u) {
        call(rt, ctx, 0x08A5B9ECu, {element});
    }
}

// Copies the 0xC-byte records in [source, end) to destination (the word at +0, the string through 0x08AAE214 at +4 and the
// byte at +8); returns the destination after the last record.
void func_08C3564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0), end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 from = source; from != end; from += 0xCu, destination += 0xCu) {
        if (destination != 0u) {
            put(rt, destination, word(rt, from));
            call(rt, ctx, 0x08AAE214u, {destination + 4u, from + 4u});
            put8(rt, destination + 8u, u8_at(rt, from + 8u));
        }
    }
    give(ctx, destination);
}

// Insertion-sort step: shifts the 0xC-byte records before the slot a0 up by one while they sort before the record a1 (by the
// signed key at holder +0x14, then by 0x08B35FD8 of the word at +0), then stores the record a1 at the hole; returns its byte +8.
void func_08C35920(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kError = 0x08CB39CCu;
    u32 slot = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 previous = slot - 0xCu;
    for (;;) {
        const u32 value_string = word(rt, value + 4u);
        if (value_string == 0u) call(rt, ctx, 0x08A5BB7Cu, {kError});
        const u32 previous_string = word(rt, previous + 4u);
        if (previous_string == 0u) call(rt, ctx, 0x08A5BB7Cu, {kError});
        const s32 value_key = s32_at(rt, value_string + 0x14u);
        const s32 previous_key = s32_at(rt, previous_string + 0x14u);
        bool shift = value_key < previous_key;
        if (!shift && !(previous_key < value_key)) {
            const u32 first = word(rt, value);
            const u32 second = word(rt, previous);
            shift = signed_of(call(rt, ctx, 0x08B35FD8u, {first, second})) < 0;
        }
        if (!shift) break;
        const u32 moved_word = word(rt, previous);
        put(rt, slot, moved_word);
        if (slot + 4u != previous + 4u) call(rt, ctx, 0x08A5BAD8u, {slot + 4u, word(rt, previous + 4u)});
        put8(rt, slot + 8u, u8_at(rt, previous + 8u));
        slot = previous;
        previous -= 0xCu;
    }
    const u32 value_word = word(rt, value);
    put(rt, slot, value_word);
    if (slot + 4u != value + 4u) call(rt, ctx, 0x08A5BAD8u, {slot + 4u, word(rt, value + 4u)});
    const u32 last_byte = u8_at(rt, value + 8u);
    put8(rt, slot + 8u, last_byte);
    give(ctx, last_byte);
}

// Sift-up in the binary heap of 0xC-byte records at base a0: while the hole a1 is above the top a2, moves the parent
// (a smaller one by the key at holder +0x14, ties by 0x08B35FD8 of the word at +0) down, then stores the record a3 at the hole.
void func_08C35F34(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kError = 0x08CB39CCu;
    const u32 base = argument(ctx, 0);
    const u32 top = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    u32 hole = argument(ctx, 1);
    s32 parent = (signed_of(hole) - 1) / 2;
    bool has_parent = signed_of(top) < signed_of(hole);
    if (has_parent) {
        for (;;) {
            const u32 parent_record = base + static_cast<u32>(parent) * 0xCu;
            const u32 parent_string = word(rt, parent_record + 4u);
            if (parent_string == 0u) call(rt, ctx, 0x08A5BB7Cu, {kError});
            const u32 value_string = word(rt, value + 4u);
            const s32 parent_key = s32_at(rt, parent_string + 0x14u);
            if (value_string == 0u) call(rt, ctx, 0x08A5BB7Cu, {kError});
            const s32 value_key = s32_at(rt, value_string + 0x14u);
            bool move_parent = parent_key < value_key;
            if (!move_parent && !(value_key < parent_key)) {
                const u32 parent_word = word(rt, parent_record);
                const u32 value_word = word(rt, value);
                move_parent = signed_of(call(rt, ctx, 0x08B35FD8u, {parent_word, value_word})) < 0;
            }
            if (!move_parent) break;
            const u32 parent_word = word(rt, parent_record);
            const u32 hole_record = base + hole * 0xCu;
            put(rt, hole_record, parent_word);
            if (hole_record + 4u != parent_record + 4u) call(rt, ctx, 0x08A5BAD8u, {hole_record + 4u, word(rt, parent_record + 4u)});
            put8(rt, hole_record + 8u, u8_at(rt, parent_record + 8u));
            has_parent = signed_of(top) < parent;
            hole = static_cast<u32>(parent);
            if (!has_parent) break;
            parent = (parent - 1) / 2;
        }
    }
    const u32 hole_record = base + hole * 0xCu;
    const u32 value_word = word(rt, value);
    put(rt, hole_record, value_word);
    if (hole_record + 4u != value + 4u) call(rt, ctx, 0x08A5BAD8u, {hole_record + 4u, word(rt, value + 4u)});
    const u32 last_byte = u8_at(rt, value + 8u);
    put8(rt, hole_record + 8u, last_byte);
    give(ctx, last_byte);
}

} // namespace st_08C333A0
} // namespace gt::game

GT_DECOMP(0x08C333A0u, gt::game::st_08C333A0::func_08C333A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C339E8u, gt::game::st_08C333A0::func_08C339E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C34358u, gt::game::st_08C333A0::func_08C34358, gt::ReturnKind::Word);
GT_DECOMP(0x08C34FE8u, gt::game::st_08C333A0::func_08C34FE8, gt::ReturnKind::Word);
GT_DECOMP(0x08C351DCu, gt::game::st_08C333A0::func_08C351DC, gt::ReturnKind::Word);
GT_DECOMP(0x08C3564Cu, gt::game::st_08C333A0::func_08C3564C, gt::ReturnKind::Word);
GT_DECOMP(0x08C35920u, gt::game::st_08C333A0::func_08C35920, gt::ReturnKind::Word);
GT_DECOMP(0x08C35F34u, gt::game::st_08C333A0::func_08C35F34, gt::ReturnKind::Word);
