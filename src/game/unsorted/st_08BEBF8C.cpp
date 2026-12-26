// Structured rewrites of functions from 08BEBF8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BEBF8C {

using namespace gt::game::structured;

namespace {

// The byte size of a vector's storage from its begin and end, in whole words (`subu`, `sra 2`, `sll 2`).
static u32 storage_bytes_439(u32 begin, u32 end) { return static_cast<u32>(signed_of(end - begin) >> 2) << 2; }

} // namespace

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

} // namespace st_08BEBF8C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BEBF8C;

// Calls the two tagged targets of the holder's pairs (+0x14/+0x18 and +0x1C/+0x20): an odd tag calls the word the argument
// points at, an even one calls the base; the first answer is the second call's argument. Copies the second answer's two words
// to self and returns self.
GT_FUNCTION(0x08BEBF8Cu, func_08BEBF8C, Word, (Game &game, u32 self, u32 holder, u32 base)) {
    Frame frame(game, 0x10u);
    const u32 first_tag = word(game, holder + 0x18u);
    const u32 first_base = word(game, holder + 0x14u);
    const u32 first_argument = base + static_cast<u32>(signed_of(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(game, word(game, first_argument) + first_base);
    const u32 first = call_address(game, first_target, {first_argument, first_base}).v0;
    const u32 second_tag = word(game, holder + 0x20u);
    const u32 second_base = word(game, holder + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(signed_of(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(game, word(game, second_argument) + second_base);
    const u32 second = call_address(game, second_target, {second_argument, first}).v0;
    const u32 second_first_word = word(game, second);
    put(game, self, second_first_word);
    put(game, self + 4u, word(game, second + 4u));
    return self;
}

// Destroys the 12-byte object at a1: 0x08B5C094 on it, holder_destroy on object + 8, then 0x08A5BC54 frees the block
// (alignment 4). Returns the object's first word, read before the calls.
GT_FUNCTION(0x08BEDE24u, func_08BEDE24, Void, (Game &game, u32, u32 object)) {
    Frame frame(game, 0x10u);
    func_08B5C094(game, object);
    gt_core_holder_destroy(game, object + 8u);
    func_08A5BC54(game, object);
}

// Walks the circular list whose head is `head` (links at +0). A node whose owner (+8) answers isInstanceOf(owner, key) with
// a non-zero value is destroyed: 0x08B5C094 on the node, holder_destroy on node + 8, and 0x08A5BC54 frees it. A null owner
// first calls null_object_check with the class name 0x08CA2F7C. An empty list returns with v0 as it was.
GT_FUNCTION(0x08BEE778u, func_08BEE778, Void, (Game &game, u32 head, u32 key)) {
    Frame frame(game, 0x20u);
    u32 node = word(game, head);
    if (node == head) return;
    do {
        const u32 owner = word(game, node + 8u);
        const u32 next = word(game, node);
        if (owner == 0u) gt_core_null_object_check(game);
        if (gt_game_isInstanceOf(game, owner, key) != 0u) {
            func_08B5C094(game, node);
            gt_core_holder_destroy(game, node + 8u);
            func_08A5BC54(game, node);
        }
        node = next;
    } while (node != head);
}

// Builds the string `out` from `text` and `other`: out gets the header 0x08D74FD0 + 0xC, 0x08B864EC reserves text's length plus
// other's representation length (the word before its data), 0x08BEED1C appends text and 0x08B89054 appends other. Returns out.
GT_FUNCTION(0x08BEEED0u, func_08BEEED0, Void, (Game &game, u32 out, u32 text, u32 other)) {
    Frame frame(game, 0x20u);
    const u32 length = gt_libc_strlen(game, text);
    put(game, out, 0x08D74FD0u + 0xCu);
    const u32 other_data = word(game, other);
    const u32 total = length + word(game, other_data - 0xCu);
    func_08B864EC(game, out, total);
    func_08BEED1C(game, out, text, length);
    func_08B89054(game, out, other);
}

// Copies the first 0x24 bytes of `source` (nine words) into each record of the array at a0 (0x24 bytes apart), `count` records
// in all; a null record is skipped. After a copy v0 is source + 0x20, as the asm leaves it; with count 0 v0 is not touched.
GT_FUNCTION(0x08BF0EF0u, func_08BF0EF0, Void, (Game &game, u32 records, u32 count, u32 source)) {
    if (count == 0u) return;
    u32 record = records;
    u32 index = 0u;
    do {
        if (record != 0u) {
            for (u32 k = 0u; k < 9u; ++k) put(game, record + 4u * k, word(game, source + 4u * k));
        }
        ++index;
        record += 0x24u;
    } while (index != count);
}

// Erases the elements from `from` to the end of the vector at a0 (8-byte elements, end at +4): the ones after `from` move down
// to `to`, 0x08BF1070 is called with the new end, the old end and a frame slot, and the end drops by (from - to) rounded down
// to 8. Returns to.
GT_FUNCTION(0x08BF1080u, func_08BF1080, Void, (Game &game, u32 vector, u32 to, u32 from)) {
    Frame frame(game, 0x20u);
    const s32 count = signed_of(word(game, vector + 4u) - from) >> 3;
    u32 out = to;
    if (count > 0) {
        u32 source = from;
        for (s32 index = 0; index < count; ++index) {
            put(game, out, word(game, source));
            put(game, out + 4u, word(game, source + 4u));
            source += 8u;
            out += 8u;
        }
    }
    func_08BF1070(game, out, word(game, vector + 4u));
    put(game, vector + 4u, word(game, vector + 4u) - ((from - to) & ~7u));
}

// Inserts the pair at a2 (two words) before the pair at slot a1 in the vector at a0 = {begin, end, capacity}. With room, the pairs
// from the slot up move one place and the end grows by a pair. Without room the storage grows: 0x08B35840 gives the new block,
// 0x08BF114C copies the pairs before the slot, the pair goes in, 0x08BF114C copies the pairs after it, the old block is freed
// when it was not empty, and the vector takes the new begin, end and capacity. Returns v0 as the asm leaves it.
GT_FUNCTION(0x08BF15D4u, func_08BF15D4, Void, (Game &game, u32 vector, u32 slot, u32 pair)) {
    Frame frame(game, 0x30u);
    const u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    if (end != capacity) {
        if (end != 0u) {
            put(game, end, word(game, end - 8u));
            put(game, end + 4u, word(game, end - 4u));
        }
        put(game, vector + 4u, end + 8u);
        const u32 pair_low = word(game, pair);
        const u32 pair_high = word(game, pair + 4u);
        const s32 shift = signed_of(end - 8u - slot) >> 3;
        if (shift > 0) {
            u32 from = end - 0x10u;
            u32 to = end - 8u;
            for (s32 index = 0; index < shift; ++index) {
                put(game, to, word(game, from));
                put(game, to + 4u, word(game, from + 4u));
                from -= 8u;
                to -= 8u;
            }
        }
        put(game, slot + 4u, pair_high);
        put(game, slot, pair_low);
        return;
    }
    u32 count = static_cast<u32>(signed_of(end - word(game, vector)) >> 3);
    if (count == 0x1FFFFFFFu) count = static_cast<u32>(func_08B5ADDC(game, 0x08CA43E0u));
    u32 bytes = 8u;
    if (count != 0u) {
        const u32 doubled = count << 1;
        bytes = doubled < count ? 0xFFFFFFF8u : doubled << 3;
    }
    const u32 storage = static_cast<u32>(gt_libc_memalign(game, 0x10u, bytes));
    const u32 position = func_08BF114C(game, word(game, vector), slot, storage);
    if (position != 0u) {
        put(game, position, word(game, pair));
        put(game, position + 4u, word(game, pair + 4u));
    }
    const u32 moved_end = func_08BF114C(game, slot, word(game, vector + 4u), position + 8u);
    func_08BF1070(game, word(game, vector), word(game, vector + 4u));
    const u32 old_begin = word(game, vector);
    if (old_begin != 0u) gt_libc_free(game, old_begin);
    const u32 new_capacity = storage + bytes;
    put(game, vector + 8u, new_capacity);
    put(game, vector + 4u, moved_end);
    put(game, vector, storage);
}

// Looks up the two indexed targets of the lookup object `self` through the words of `source` and calls the second with the
// conversion of t0. Its float answer is formatted into the frame's text by 0x08B8C5AC; the text is assigned to `destination`
// (holder_reset) unless it already is the destination, and then destroyed (holder_destroy). Returns that call's v0.
GT_FUNCTION(0x08BF4728u, func_08BF4728, Word, (Game &game, u32 self, u32 destination, u32 source, u32, u32 a4)) {
    Frame frame(game, 0x30u);
    const u32 converted = func_08AA2A30(game, a4);
    const u32 base = word(game, source);
    const u32 first_tag = word(game, self + 0x18u);
    const u32 first_base = word(game, self + 0x14u);
    const u32 first_argument = base + static_cast<u32>(signed_of(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(game, word(game, first_argument) + first_base);
    const u32 first = call_address(game, first_target, {first_argument, first_tag, first_base, first_target}).v0;
    const u32 second_tag = word(game, self + 0x20u);
    const u32 second_base = word(game, self + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(signed_of(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(game, word(game, second_argument) + second_base);
    low_word_before(game, second_target);
    const float picked = call_address(game, second_target, {second_argument, converted}).f0;
    const u32 text = frame.at(0u);
    func_08B8C5AC(game, text, picked);
    if (destination != text) gt_core_holder_reset(game, destination, word(game, text));
    return gt_core_holder_destroy(game, text);
}

} // namespace gt::game

GT_DECOMP(0x08BEF6F4u, gt::game::st_08BEBF8C::func_08BEF6F4, gt::ReturnKind::Word);
