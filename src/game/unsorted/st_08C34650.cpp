// Structured rewrites of functions from 08C34650 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C34650 {

using namespace gt::game::structured;

namespace {

// Copies a 0x54-byte element in the original's order (four words read, then written; then the last word) and returns that
// last word.
static u32 copy_element_r15(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0x50u; offset += 0x10u) {
        const u32 first = word(rt, from + offset), second = word(rt, from + offset + 4u);
        const u32 third = word(rt, from + offset + 8u), fourth = word(rt, from + offset + 12u);
        put(rt, to + offset, first);
        put(rt, to + offset + 4u, second);
        put(rt, to + offset + 8u, third);
        put(rt, to + offset + 12u, fourth);
    }
    const u32 last = word(rt, from + 0x50u);
    put(rt, to + 0x50u, last);
    return last;
}

} // namespace

// Erases the nodes [a1, a2) of the list a0: the whole list through 0x08C345A8 when a1 is the first node and a2 the sentinel,
// otherwise unlinks each node, releases its record and frees it while counting a0's +0x14 down.
void func_08C34650(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0), first = argument(ctx, 1), end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    const u32 sentinel = list + 4u;
    if (word(rt, list + 0xCu) == first && end == sentinel) {
        call(rt, ctx, 0x08C345A8u, {list, word(rt, list + 8u), end});
        put(rt, list + 0x10u, sentinel);
        put(rt, list + 0x14u, 0u);
        put(rt, list + 0xCu, sentinel);
        put(rt, list + 8u, 0u);
        return;
    }
    give(ctx, 0x08D70000u);
    if (first == end) return;
    constexpr u32 kRecordSentinel = 0x08D74FD0u;
    u32 node = first;
    u32 remaining;
    do {
        const u32 next = call(rt, ctx, 0x08B5F100u, {node});
        const u32 removed = call(rt, ctx, 0x08B5F444u, {node, sentinel});
        const u32 record = word(rt, removed + 0x10u);
        const u32 block = record - 0xCu;
        if (block != kRecordSentinel) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {record - 4u, 0xFFFFFFFFu})) <= 0) {
                call(rt, ctx, 0x08B8542Cu, {block, frame.at(0u)});
            }
        }
        call(rt, ctx, 0x08A5BC54u, {removed, 0x1Cu, 4u});
        remaining = word(rt, list + 0x14u) - 1u;
        put(rt, list + 0x14u, remaining);
        node = next;
    } while (end != node);
    give(ctx, remaining);
}

// Inserts the text holder a3 into the list of the owner a0 as a 0x1C-byte node (ordered by the keys at +4 and the texts),
// flags it when the flag a1 is clear and the node a2 is not the head, links it through 0x08B5F2B8 and returns the node.
void func_08C34990(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_key = word(rt, holder + 4u);
        const u32 node_key = word(rt, node + 0x14u);
        if (holder_key >= node_key) {
            if (node_key < holder_key) {
                mark = false;
            } else {
                const u32 holder_head = word(rt, holder);
                const u32 node_head = word(rt, node + 0x10u);
                const u32 holder_length = word(rt, holder_head - 0xCu);
                const u32 node_length = word(rt, node_head - 0xCu);
                const u32 shorter = node_length < holder_length ? node_length : holder_length;
                const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
                if (signed_of(compared != 0u ? compared : holder_length - node_length) >= 0) mark = false;
            }
        }
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
        put(rt, part + 8u, word(rt, holder + 8u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Destroys the array [begin, end) of 0xC-byte records: fewer than 17 records go straight to 0x08C35A60, otherwise the first
// 0xC0 bytes do, then each later record is moved to a temporary record, inserted with 0x08C35920 and its string released.
void func_08C35C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0), end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu);
    if (count < 17) {
        give(ctx, 1u);
        call(rt, ctx, 0x08C35A60u, {begin, end});
        return;
    }
    u32 cursor = begin + 0xC0u;
    give(ctx, 0u);
    call(rt, ctx, 0x08C35A60u, {begin, cursor});
    while (cursor != end) {
        const u32 record_word = word(rt, cursor);
        put(rt, frame.at(0u), record_word);
        give(ctx, record_word);
        call(rt, ctx, 0x08AAE214u, {frame.at(4u), cursor + 4u});
        const u32 record_byte = u8_at(rt, cursor + 8u);
        put8(rt, frame.at(8u), record_byte);
        give(ctx, record_byte);
        call(rt, ctx, 0x08C35920u, {cursor, frame.at(0u), cursor});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        cursor += 0xCu;
    }
}

// Partial sort of the 12-byte records (word, counted string, byte): arguments are first, middle, last. Makes a heap of
// [first, middle), sifts in every later record that orders before the top, then sorts the heap (0x08C36358).
void func_08C36494(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 middle = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    // Exact division by 12: a shift, then the inverse of 3.
    const s32 count = signed_of(static_cast<u32>(signed_of(middle - first) >> 2) * 0xAAAAAAABu);
    // The third argument of the final call: whatever record or string the loops looked at last.
    u32 leftover = 0u;
    if (count >= 2) {
        const u32 value = frame.at(0xCu), value_text = frame.at(0x10u), value_byte = frame.at(0x14u);
        const s32 parent = (count - 2) / 2;
        u32 record = first + static_cast<u32>(parent) * 12u;
        for (s32 hole = parent; hole >= 0; --hole) {
            put(rt, value, word(rt, record));
            call(rt, ctx, 0x08AAE214u, {value_text, record + 4u});
            put8(rt, value_byte, u8_at(rt, record + 8u));
            call(rt, ctx, 0x08C36114u, {first, static_cast<u32>(hole), static_cast<u32>(count), value, record});
            call(rt, ctx, guest::holder_destroy, {value_text});
            record -= 12u;
        }
        leftover = record;
    }
    // The sort keys (+0x14 of the string) of a record and of the top of the heap.
    const auto read_keys = [&](u32 element, s32 &element_key, s32 &top_key) {
        const u32 text = word(rt, element + 4u);
        if (text == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        const u32 top_text = word(rt, first + 4u);
        leftover = top_text;
        element_key = s32_at(rt, text + 0x14u);
        if (top_text == 0u) call(rt, ctx, guest::null_object_check, {0x08CB39CCu});
        top_key = s32_at(rt, top_text + 0x14u);
    };
    for (u32 element = middle; element < last; element += 12u) {
        s32 element_key, top_key;
        read_keys(element, element_key, top_key);
        if (element_key >= top_key) {
            read_keys(element, element_key, top_key);
            if (top_key < element_key) continue;
            if (signed_of(call(rt, ctx, guest::strcmp, {word(rt, element), word(rt, first)})) >= 0) continue;
        }
        const u32 value = frame.at(0u), value_text = frame.at(4u), value_byte = frame.at(8u);
        const u32 displaced = frame.at(0x18u), displaced_text = frame.at(0x1Cu), displaced_byte = frame.at(0x20u);
        const u32 text_field = element + 4u;
        leftover = text_field;
        const u32 element_word = word(rt, element);
        put(rt, displaced, element_word);
        call(rt, ctx, 0x08AAE214u, {displaced_text, text_field});
        const u32 element_byte = u8_at(rt, element + 8u);
        const u32 top_word = word(rt, first);
        put8(rt, displaced_byte, element_byte);
        put(rt, element, top_word);
        if (text_field != first + 4u) call(rt, ctx, guest::holder_reset, {text_field, word(rt, first + 4u)});
        put8(rt, element + 8u, u8_at(rt, first + 8u));
        put(rt, value, word(rt, displaced));
        call(rt, ctx, 0x08AAE214u, {value_text, displaced_text});
        put8(rt, value_byte, u8_at(rt, displaced_byte));
        call(rt, ctx, 0x08C36114u, {first, 0u, static_cast<u32>(count), value, text_field});
        call(rt, ctx, guest::holder_destroy, {value_text});
        call(rt, ctx, guest::holder_destroy, {displaced_text});
    }
    give(ctx, 0u);  // the failed `element < last` test
    call(rt, ctx, 0x08C36358u, {first, middle, leftover});
}

// Inserts the 0x54-byte element *value before `position` in the vector {begin, end, capacity end}, doubling the storage
// when it is full.
void func_08C47924(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0), position = argument(ctx, 1), value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x80u);
    // Exact divisions by 0x54: a shift, then the inverse of 21.
    constexpr u32 kInverse21 = 0x3CF3CF3Du;
    u32 end = word(rt, vector + 4u);
    if (end != word(rt, vector + 8u)) {
        if (end != 0u) {
            copy_element_r15(rt, end, end - 0x54u);
            end = word(rt, vector + 4u);
        }
        const u32 kept = frame.at(4u);
        put(rt, vector + 4u, end + 0x54u);
        copy_element_r15(rt, kept, value);
        u32 to = end - 0x54u;
        const s32 moves = signed_of(static_cast<u32>(signed_of(to - position) >> 2) * kInverse21);
        u32 from = to;
        for (s32 i = 0; i < moves; ++i) {
            from -= 0x54u;
            copy_element_r15(rt, to, from);
            to -= 0x54u;
        }
        give(ctx, copy_element_r15(rt, position, kept));
        return;
    }
    const u32 begin = word(rt, vector);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * kInverse21;
    if (size == 0x030C30C3u) call(rt, ctx, 0x08B5ADDCu, {0x08CB4AD4u});
    u32 bytes = 0x54u;
    if (size != 0u) {
        const u32 doubled = size * 2u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled * 0x54u;
    }
    u32 block = 0u;
    u32 old_begin = begin;
    if (bytes != 0u) {
        block = call(rt, ctx, guest::malloc, {bytes});
        old_begin = word(rt, vector);
    }
    const u32 slot = call(rt, ctx, 0x08C47034u, {old_begin, position, block, frame.at(2u)});
    if (slot != 0u) copy_element_r15(rt, slot, value);
    const u32 new_end = call(rt, ctx, 0x08C47034u, {position, word(rt, vector + 4u), slot + 0x54u, frame.at(1u)});
    call(rt, ctx, 0x08C47024u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 stale = word(rt, vector);
    if (stale != 0u) {
        give(ctx, block + bytes);
        call(rt, ctx, guest::free, {stale});
    }
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, new_end);
    put(rt, vector, block);
    give(ctx, block + bytes);
}

// Takes a slot index from source[+8] (0x08C46D74), counts pool[+4] down, links the node source[+0xC] to it (or records
// the index in the pool's halfwords), and fills out = {source byte, source[+4], slot address or 0, node}. Returns out.
void func_08C48004(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0), pool = argument(ctx, 1), source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 links = pool + 0xCu;
    const u32 node = word(rt, source + 0xCu);
    const u32 found = call(rt, ctx, 0x08C46D74u, {word(rt, source + 8u), links});
    const s32 index = static_cast<s16>(found);
    put(rt, pool + 4u, word(rt, pool + 4u) - 1u);
    if (node != 0u) {
        call(rt, ctx, 0x08C46DACu, {node, static_cast<u32>(index), links, links});
        if (index == -1) {
            const u32 first_node = word(rt, word(rt, pool + 8u));
            // Exact division by 240: a shift, then the inverse of 15.
            put16(rt, pool + 2u, static_cast<u32>(signed_of(node - first_node) >> 4) * 0xEEEEEEEFu);
        }
    } else {
        put16(rt, pool, static_cast<u32>(index));
        if (index == -1) put16(rt, pool + 2u, static_cast<u32>(index));
    }
    u32 slot = 0u;
    if (index >= 0) slot = word(rt, word(rt, pool + 8u)) + static_cast<u32>(index) * 240u;
    const u32 kind = u8_at(rt, source), next = word(rt, source + 4u);
    put(rt, out + 8u, slot);
    put8(rt, out, kind);
    put(rt, out + 4u, next);
    put(rt, out + 0xCu, node);
    give(ctx, out);
}

} // namespace st_08C34650
} // namespace gt::game

GT_DECOMP(0x08C34650u, gt::game::st_08C34650::func_08C34650, gt::ReturnKind::Word);
GT_DECOMP(0x08C34990u, gt::game::st_08C34650::func_08C34990, gt::ReturnKind::Word);
GT_DECOMP(0x08C35C80u, gt::game::st_08C34650::func_08C35C80, gt::ReturnKind::Word);
GT_DECOMP(0x08C36494u, gt::game::st_08C34650::func_08C36494, gt::ReturnKind::Word);
GT_DECOMP(0x08C47924u, gt::game::st_08C34650::func_08C47924, gt::ReturnKind::Word);
GT_DECOMP(0x08C48004u, gt::game::st_08C34650::func_08C48004, gt::ReturnKind::Word);
