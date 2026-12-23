// Structured rewrites of functions from 08BEBF8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEBF8C {

using namespace gt::game::structured;

namespace {

// The byte size of a vector's storage from its begin and end, in whole words (`subu`, `sra 2`, `sll 2`).
static u32 storage_bytes_439(u32 begin, u32 end) { return static_cast<u32>(signed_of(end - begin) >> 2) << 2; }

} // namespace

// Calls the two tagged targets of the holder's pairs (+0x14/+0x18 and +0x1C/+0x20): an odd tag calls the word the argument
// points at, an even one calls the base; the first answer is the second call's argument. Copies the second answer's two words
// to self and returns self.
void func_08BEBF8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 base = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_tag = word(rt, holder + 0x18u);
    const u32 first_base = word(rt, holder + 0x14u);
    const u32 first_argument = base + static_cast<u32>(signed_of(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(rt, word(rt, first_argument) + first_base);
    const u32 first = call(rt, ctx, first_target, {first_argument, first_base});
    const u32 second_tag = word(rt, holder + 0x20u);
    const u32 second_base = word(rt, holder + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(signed_of(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(rt, word(rt, second_argument) + second_base);
    const u32 second = call(rt, ctx, second_target, {second_argument, first});
    const u32 second_first_word = word(rt, second);
    put(rt, self, second_first_word);
    put(rt, self + 4u, word(rt, second + 4u));
    give(ctx, self);
}

// Destroys the 12-byte object at a1: 0x08B5C094 on it, holder_destroy on object + 8, then 0x08A5BC54 frees the block
// (alignment 4). Returns the object's first word, read before the calls.
void func_08BEDE24(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 first_word = word(rt, object);
    call(rt, ctx, 0x08B5C094u, {object});
    call(rt, ctx, guest::holder_destroy, {object + 8u});
    call(rt, ctx, 0x08A5BC54u, {object, 0xCu, 4u});
    give(ctx, first_word);
}

// Walks the circular list whose head is `head` (links at +0). A node whose owner (+8) answers isInstanceOf(owner, key) with
// a non-zero value is destroyed: 0x08B5C094 on the node, holder_destroy on node + 8, and 0x08A5BC54 frees it. A null owner
// first calls null_object_check with the class name 0x08CA2F7C. An empty list returns with v0 as it was.
void func_08BEE778(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 node = word(rt, head);
    if (node == head) return;
    do {
        const u32 owner = word(rt, node + 8u);
        const u32 next = word(rt, node);
        if (owner == 0u) call(rt, ctx, guest::null_object_check, {0x08CA2F7Cu});
        if (call(rt, ctx, guest::isInstanceOf, {owner, key}) != 0u) {
            call(rt, ctx, 0x08B5C094u, {node});
            call(rt, ctx, guest::holder_destroy, {node + 8u});
            call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        }
        node = next;
    } while (node != head);
}

// Destroys the circular list whose head is `head`. Each node's characters (+8) belong to the string representation
// characters - 0xC; unless that is the shared empty one (0x08D74FD0) it is released by 0x08B60804 (with -1), and an answer of
// 0 or less makes 0x08B8542C destroy it. Each node is then freed by 0x08A5BC54 (12 bytes, alignment 4). Returns the last call's v0.
void func_08BEEE28(Runtime &rt, AllegrexContext &ctx) {
    const u32 head = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    u32 node = word(rt, head);
    if (node == head) return;
    do {
        const u32 characters = word(rt, node + 8u);
        const u32 next = word(rt, node);
        const u32 representation = characters - 0xCu;
        if (representation != 0x08D74FD0u) {
            const u32 released = call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu});
            if (signed_of(released) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
        }
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    } while (node != head);
}

// Builds the string `out` from `text` and `other`: out gets the header 0x08D74FD0 + 0xC, 0x08B864EC reserves text's length plus
// other's representation length (the word before its data), 0x08BEED1C appends text and 0x08B89054 appends other. Returns out.
void func_08BEEED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 other = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 length = call(rt, ctx, guest::strlen, {text});
    put(rt, out, 0x08D74FD0u + 0xCu);
    const u32 other_data = word(rt, other);
    const u32 total = length + word(rt, other_data - 0xCu);
    call(rt, ctx, 0x08B864ECu, {out, total});
    call(rt, ctx, 0x08BEED1Cu, {out, text, length});
    call(rt, ctx, 0x08B89054u, {out, other});
    give(ctx, out);
}

// Tears down the object at a0: its vtable becomes 0x08CCE158; the vectors at +0xE4 and +0xCC each go through 0x08BEEA84 and free
// their storage (0x08A5BC54, the byte size in whole words) when the begin is not null; the owner at +0x30 is released by
// 0x08B60804 (and 0x08B8542C when that answers 0 or less) unless it is the shared empty one. Returns 0x0897D548(object).
void func_08BEF6F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, object, 0x08CCE158u);
    const u32 list_e4 = object + 0xE4u;
    call(rt, ctx, 0x08BEEA84u, {word(rt, list_e4), word(rt, list_e4 + 4u), frame.at(2u)});
    const u32 begin_e4 = word(rt, list_e4);
    if (begin_e4 != 0u) call(rt, ctx, 0x08A5BC54u, {begin_e4, storage_bytes_439(begin_e4, word(rt, list_e4 + 8u)), 4u});
    const u32 list_cc = object + 0xCCu;
    call(rt, ctx, 0x08BEEA84u, {word(rt, list_cc), word(rt, list_cc + 4u), frame.at(1u)});
    const u32 begin_cc = word(rt, list_cc);
    if (begin_cc != 0u) call(rt, ctx, 0x08A5BC54u, {begin_cc, storage_bytes_439(begin_cc, word(rt, list_cc + 8u)), 4u});
    const u32 owner = word(rt, object + 0x30u);
    const u32 header = owner - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 released = call(rt, ctx, 0x08B60804u, {owner - 4u, 0xFFFFFFFFu});
        if (signed_of(released) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    call(rt, ctx, 0x0897D548u, {object});
}

// Copies the first 0x24 bytes of `source` (nine words) into each record of the array at a0 (0x24 bytes apart), `count` records
// in all; a null record is skipped. After a copy v0 is source + 0x20, as the asm leaves it; with count 0 v0 is not touched.
void func_08BF0EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    if (count == 0u) return;
    u32 record = records;
    u32 index = 0u;
    do {
        if (record != 0u) {
            for (u32 k = 0u; k < 9u; ++k) put(rt, record + 4u * k, word(rt, source + 4u * k));
            give(ctx, source + 0x20u);
        }
        ++index;
        record += 0x24u;
    } while (index != count);
}

// Erases the elements from `from` to the end of the vector at a0 (8-byte elements, end at +4): the ones after `from` move down
// to `to`, 0x08BF1070 is called with the new end, the old end and a frame slot, and the end drops by (from - to) rounded down
// to 8. Returns to.
void func_08BF1080(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 to = argument(ctx, 1);
    const u32 from = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(word(rt, vector + 4u) - from) >> 3;
    u32 out = to;
    if (count > 0) {
        u32 source = from;
        for (s32 index = 0; index < count; ++index) {
            put(rt, out, word(rt, source));
            put(rt, out + 4u, word(rt, source + 4u));
            source += 8u;
            out += 8u;
        }
    }
    call(rt, ctx, 0x08BF1070u, {out, word(rt, vector + 4u), frame.at(0u)});
    put(rt, vector + 4u, word(rt, vector + 4u) - ((from - to) & ~7u));
    give(ctx, to);
}

// Inserts the pair at a2 (two words) before the pair at slot a1 in the vector at a0 = {begin, end, capacity}. With room, the pairs
// from the slot up move one place and the end grows by a pair. Without room the storage grows: 0x08B35840 gives the new block,
// 0x08BF114C copies the pairs before the slot, the pair goes in, 0x08BF114C copies the pairs after it, the old block is freed
// when it was not empty, and the vector takes the new begin, end and capacity. Returns v0 as the asm leaves it.
void func_08BF15D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 pair = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 end = word(rt, vector + 4u);
    const u32 capacity = word(rt, vector + 8u);
    if (end != capacity) {
        if (end != 0u) {
            put(rt, end, word(rt, end - 8u));
            put(rt, end + 4u, word(rt, end - 4u));
        }
        put(rt, vector + 4u, end + 8u);
        const u32 pair_low = word(rt, pair);
        const u32 pair_high = word(rt, pair + 4u);
        const s32 shift = signed_of(end - 8u - slot) >> 3;
        u32 left = end - 8u - slot;
        if (shift > 0) {
            u32 from = end - 0x10u;
            u32 to = end - 8u;
            for (s32 index = 0; index < shift; ++index) {
                put(rt, to, word(rt, from));
                put(rt, to + 4u, word(rt, from + 4u));
                from -= 8u;
                to -= 8u;
            }
            left = to;
        }
        put(rt, slot + 4u, pair_high);
        put(rt, slot, pair_low);
        give(ctx, left);
        return;
    }
    u32 count = static_cast<u32>(signed_of(end - word(rt, vector)) >> 3);
    if (count == 0x1FFFFFFFu) count = call(rt, ctx, 0x08B5ADDCu, {0x08CA43E0u});
    u32 bytes = 8u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        bytes = doubled < count ? 0xFFFFFFF8u : doubled << 3;
    }
    const u32 storage = call(rt, ctx, guest::memalign, {0x10u, bytes});
    const u32 position = call(rt, ctx, 0x08BF114Cu, {word(rt, vector), slot, storage, frame.at(2u)});
    if (position != 0u) {
        put(rt, position, word(rt, pair));
        put(rt, position + 4u, word(rt, pair + 4u));
    }
    const u32 moved_end = call(rt, ctx, 0x08BF114Cu, {slot, word(rt, vector + 4u), position + 8u, frame.at(1u)});
    call(rt, ctx, 0x08BF1070u, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const u32 old_begin = word(rt, vector);
    if (old_begin != 0u) call(rt, ctx, guest::free, {old_begin});
    const u32 new_capacity = storage + bytes;
    put(rt, vector + 8u, new_capacity);
    put(rt, vector + 4u, moved_end);
    put(rt, vector, storage);
    give(ctx, new_capacity);
}

// Looks up the two indexed targets of the lookup object `self` through the words of `source` and calls the second with the
// conversion of t0. Its float answer is formatted into the frame's text by 0x08B8C5AC; the text is assigned to `destination`
// (holder_reset) unless it already is the destination, and then destroyed (holder_destroy). Returns that call's v0.
void func_08BF4728(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 converted = call(rt, ctx, 0x08AA2A30u, {argument(ctx, 4)});
    const u32 base = word(rt, source);
    const u32 first_tag = word(rt, self + 0x18u);
    const u32 first_base = word(rt, self + 0x14u);
    const u32 first_argument = base + static_cast<u32>(signed_of(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(rt, word(rt, first_argument) + first_base);
    const u32 first = call(rt, ctx, first_target, {first_argument, first_tag, first_base, first_target});
    const u32 second_tag = word(rt, self + 0x20u);
    const u32 second_base = word(rt, self + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(signed_of(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(rt, word(rt, second_argument) + second_base);
    give(ctx, second_target);
    const GuestResult picked = call_full(rt, ctx, second_target, {second_argument, converted});
    const u32 text = frame.at(0u);
    call(rt, ctx, 0x08B8C5ACu, {text}, {picked.f0});
    if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
    call(rt, ctx, guest::holder_destroy, {text});
}

} // namespace st_08BEBF8C
} // namespace gt::game

GT_DECOMP(0x08BEBF8Cu, gt::game::st_08BEBF8C::func_08BEBF8C, gt::ReturnKind::Word);
GT_DECOMP(0x08BEDE24u, gt::game::st_08BEBF8C::func_08BEDE24, gt::ReturnKind::Word);
GT_DECOMP(0x08BEE778u, gt::game::st_08BEBF8C::func_08BEE778, gt::ReturnKind::Word);
GT_DECOMP(0x08BEEE28u, gt::game::st_08BEBF8C::func_08BEEE28, gt::ReturnKind::Word);
GT_DECOMP(0x08BEEED0u, gt::game::st_08BEBF8C::func_08BEEED0, gt::ReturnKind::Word);
GT_DECOMP(0x08BEF6F4u, gt::game::st_08BEBF8C::func_08BEF6F4, gt::ReturnKind::Word);
GT_DECOMP(0x08BF0EF0u, gt::game::st_08BEBF8C::func_08BF0EF0, gt::ReturnKind::Word);
GT_DECOMP(0x08BF1080u, gt::game::st_08BEBF8C::func_08BF1080, gt::ReturnKind::Word);
GT_DECOMP(0x08BF15D4u, gt::game::st_08BEBF8C::func_08BF15D4, gt::ReturnKind::Word);
GT_DECOMP(0x08BF4728u, gt::game::st_08BEBF8C::func_08BF4728, gt::ReturnKind::Word);
