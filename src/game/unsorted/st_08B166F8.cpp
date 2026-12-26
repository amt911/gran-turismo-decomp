// Structured rewrites of functions from 08B166F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B166F8 {

using namespace gt::game::structured;

namespace {

static void copy_words_121(Runtime &rt, u32 from, u32 to, u32 count) {
    for (u32 i = 0u; i < count; ++i) put(rt, to + i * 4u, word(rt, from + i * 4u));
}

} // namespace

// Static constructor / destructor entry of the array of 0x130-byte objects in [0x08D63C88, 0x08D68888): mode (argument 0) 1
// constructs them and 0 destroys them in reverse, only for priority (argument 1) 0xFFFF.
void func_08B187E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0xFFFFu);
    if (priority != 0xFFFFu) return;
    const u32 begin = 0x08D63C88u;
    const u32 end = 0x08D68888u;
    if (mode == 1u) {
        give(ctx, 0x08D60000u);
        for (u32 object = begin; object != end; object += 0x130u) call(rt, ctx, 0x08B0DC34u, {object});
    } else if (mode == 0u) {
        u32 object = end;
        do {
            object -= 0x130u;
            call_virtual(rt, ctx, object, 0u, {object});
        } while (object != begin);
    }
}

} // namespace st_08B166F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B166F8;

// Attaches a node (argument 2, created when null) to the object, builds a string of the object's text at +0xA0 joined with `text`,
// hands it to the object's virtual +0x9C and returns the node (0 when none could be created).
GT_FUNCTION(0x08B166F8u, func_08B166F8, Word, (Game &game, u32 self, u32 text, u32 node)) {
    Frame frame(game, 0x30u);
    if (node == 0u) {
        node = func_08B17B84(game);
        if (node == 0u) {
            return node;
        }
    } else {
        func_08B17A20(game, node);
    }
    put(game, node + 0x38u, self);
    const u32 prefix_length = gt_libc_strlen(game, word(game, self + 0xA0u));
    const u32 text_length = gt_libc_strlen(game, text);
    const u32 length = prefix_length + 2u + text_length;
    const u32 block = func_08B17A88(game, length);
    func_08B17AE4(game, node, block);
    const u32 data = func_08B17A98(game, block);
    // The string builder on the stack: {buffer, capacity, length}.
    put(game, frame.at(0u), data);
    put(game, frame.at(4u), length);
    put(game, frame.at(8u), 0u);
    put8(game, data, 0u);
    func_08B23928(game, frame.at(0u), word(game, self + 0xA0u));
    const u32 found = func_08B237D8(game, word(game, self + 0xA4u), text);
    func_08B23A70(game, frame.at(0u), found);
    call_virtual(game, self, 0x9Cu, {self, data, word(game, frame.at(8u))});
    func_08B17AA8(game, block);
    func_08B10BB4(game, self, node);
    return node;
}

// Asks the object (argument 0) for a 60-byte record through its virtual +0xA4, using the value of its virtual +0xA0, and stores
// the record at +0xA8 of the destination (argument 1).
GT_FUNCTION(0x08B168B8u, func_08B168B8, Word, (Game &game, u32 self, u32 destination)) {
    Frame frame(game, 0xA0u);
    const u32 handle = call_virtual(game, self, 0xA0u, {self}).v0;
    const u32 data = func_08B17A98(game, handle);
    call_virtual(game, self, 0xA4u, {frame.at(0x40u), self, data});
    copy_words_121(game, frame.at(0x40u), frame.at(0u), 15u);
    copy_words_121(game, frame.at(0u), destination + 0xA8u, 15u);
    return func_08B17AA8(game, handle);
}

// Takes a value of the object (argument 0) for itself and one for the field +0xA0 of argument 1, combines both through the
// virtual +0xB4, stores the answer at +0xA8 of argument 1 and releases both values.
GT_FUNCTION(0x08B16BB0u, func_08B16BB0, Word, (Game &game, u32 self, u32 other)) {
    u32 second = 0u;
    {
        Frame frame(game, 0x20u);
        const u32 other_field = word(game, other + 0xA0u);
        const u32 first = call_virtual(game, self, 0xA0u, {self}).v0;
        second = call_virtual(game, self, 0xA0u, {self, other_field}).v0;
        const u32 first_data = func_08B17A98(game, first);
        const u32 second_data = func_08B17A98(game, second);
        const u32 method = word(game, word(game, self) + 0xB4u);
        const u32 answer = call_address(game, method, {self, first_data, second_data}).v0;
        put(game, other + 0xA8u, answer);
        func_08B17AA8(game, first);
    }
    return func_08B17AA8(game, second);
}

// Like 0x08B168B8, but the record comes from the virtual +0xA8, which also gets the fields +0x98, +0x9C and whether +0x7C is 3
// of argument 1; the record is stored at +0xA8 of argument 1.
GT_FUNCTION(0x08B16DA4u, func_08B16DA4, Word, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0xA0u);
    const u32 handle = call_virtual(game, self, 0xA0u, {self}).v0;
    const u32 data = func_08B17A98(game, handle);
    const u32 vtable = word(game, self);
    const u32 is_three = word(game, other + 0x7Cu) == 3u ? 1u : 0u;
    const u32 field_9C = word(game, other + 0x9Cu);
    const u32 field_98 = word(game, other + 0x98u);
    call_address(game, word(game, vtable + 0xA8u), {frame.at(0x40u), self, data, field_98, field_9C, is_three});
    copy_words_121(game, frame.at(0x40u), frame.at(0u), 15u);
    copy_words_121(game, frame.at(0u), other + 0xA8u, 15u);
    return func_08B17AA8(game, handle);
}

// Static constructor / destructor entry: mode (argument 0) 1 constructs and 0 destroys, only for priority (argument 1) 0xFFFF.
GT_FUNCTION(0x08B17698u, func_08B17698, Word, (Game &game, u32 mode, u32 priority)) {
    if (mode == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        {
            Frame frame(game, 0x10u);
            func_08B1A8E4(game, 0x08D62B2Cu, 0x08B17044u, 0u);
            func_08B17604(game, 0x08D6112Cu);
        }
        return func_08B28D34(game, 0x08D61100u);
    } else if (mode == 0u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        {
            Frame frame(game, 0x10u);
            func_08B28BE0(game);
        }
        return func_08B17178(game, 0x08D6112Cu);
    } else {
        return 1u;
    }
}

// Static constructor / destructor entry: mode (argument 0) 1 constructs (and links the record at 0x08D62BD0 into the list head at
// 0x08D77350) and 0 destroys, only for priority (argument 1) 0xFFFF.
GT_FUNCTION(0x08B17D00u, func_08B17D00, Void, (Game &game, u32 mode, u32 priority)) {
    Frame frame(game, 0x20u);
    if (mode == 1u) {
        if (priority != 0xFFFFu) return;
        func_08B17C44(game, 0x08D62BD8u);
        const u32 head = word(game, 0x08D77350u);
        const u32 value = word(game, 0x08CE0A2Cu);
        put(game, 0x08D62BD0u, head);
        put(game, 0x08D77350u, 0x08D62BD0u);
        put(game, 0x08D62BD4u, 0x08D62BD8u);
        put(game, frame.at(0u), 0x08D62C88u);
        put(game, frame.at(4u), value);
        func_08B2B97C(game, 0x08D62B80u, frame.at(0u));
    } else if (mode == 0u) {
        if (priority != 0xFFFFu) return;
        func_08B2B910(game, 0x08D62B80u);
        func_08B17CBC(game, 0x08D62BD8u);
    }
}

// Fills the destination (argument 0: two words and a flag byte) from the source (argument 1) with argument 2, or zeroes it when
// the source's pointer or argument 2 is null. Returns the destination.
GT_FUNCTION(0x08B195ECu, func_08B195EC, Void, (Game &game, u32 destination, u32 source, u32 extra, u32 option)) {
    Frame frame(game, 0x20u);
    const u32 pointer = word(game, source);
    if (pointer != 0u && extra != 0u) {
        const u32 temporary = frame.at(0u);
        func_08B194E0(game, temporary, pointer, word(game, source + 4u), extra, option);
        func_08B18A58(game, destination, temporary);
        func_08B18A98(game, temporary);
    } else {
        put(game, destination, 0u);
        put(game, destination + 4u, 0u);
        put8(game, destination + 8u, 0u);
    }
}

// Writes the UTF-8 form (1 to 3 bytes) of the 16-bit character (argument 1) at argument 0; returns the position after it, or
// argument 0 itself when the flag byte (argument 2) is zero.
GT_FUNCTION(0x08B1AC90u, func_08B1AC90, Word, (Game &game, u32 out, u32 code, u32 a2)) {
    const u32 advance = a2 & 0xFFu;
    const u32 length = 3u - (code < 0x800u ? 1u : 0u) - (code < 0x80u ? 1u : 0u);
    const u32 last = (code & 0x3Fu) | 0xFFFFFF80u;
    if (length == 2u) {
        put8(game, out, bit_field(code, 6, 5) | 0xFFFFFFC0u);
        put8(game, out + 1u, last);
    } else if (length == 3u) {
        put8(game, out, bit_field(code, 12, 4) | 0xFFFFFFE0u);
        put8(game, out + 1u, bit_field(code, 6, 6) | 0xFFFFFF80u);
        put8(game, out + 2u, last);
    } else if (length == 1u) {
        put8(game, out, code);
    }
    return advance != 0u ? out + length : out;
}

// The 64-bit time elapsed since the start stored at +0x28 of the object (read under its lock); 0 when no start is set.
GT_FUNCTION(0x08B1B000u, func_08B1B000, DoubleWord, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 start_low = word(game, self + 0x28u);
    const u32 start_high = word(game, self + 0x2Cu);
    gt_libc_page_heap_heap_unlock(game, self);
    u64 elapsed = 0u;
    if ((start_low | start_high) != 0u) {
        const u64 start = static_cast<u64>(start_high) << 32 | start_low;
        elapsed = func_08B2E05C(game) - start;
    }
    return pair(static_cast<u32>(elapsed), static_cast<u32>(elapsed >> 32));
}

// The fraction of the object's 64-bit total at +0x30 that has elapsed (0x08B1B000); 0 when the total is not positive.
GT_FUNCTION(0x08B1B0F4u, func_08B1B0F4, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u64 elapsed = func_08B1B000(game, self);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 total_high = word(game, self + 0x34u);
    const u32 total_low = word(game, self + 0x30u);
    gt_libc_page_heap_heap_unlock(game, self);
    if (signed_of(total_high) <= 0 && (total_high != 0u || total_low == 0u)) {
        return 0.0f;
    }
    const float passed = func_08B6EF68(game, static_cast<u32>(elapsed), static_cast<u32>(elapsed >> 32));
    const float total = func_08B6EF68(game, total_low, total_high);
    return passed / total;
}

} // namespace gt::game

GT_DECOMP(0x08B187E4u, gt::game::st_08B166F8::func_08B187E4, gt::ReturnKind::Word);
