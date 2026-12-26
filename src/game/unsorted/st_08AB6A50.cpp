// Structured rewrites of functions from 08AB6A50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB6A50 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the counted string whose characters start at `text` (header of 0xC bytes, count at +8) and
// frees it on the last one. The static empty string is never counted.
static void release_string_105(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

// Destroys the 32-byte elements of the counted array (count at array - 4) from the last down, through slot 0 of their
// tables, and frees the block. The array pointer at pool + 8 is read again after each destructor.
static void destroy_array_105(Runtime &rt, AllegrexContext &ctx, u32 pool, u32 array) {
    u32 element = array + word(rt, array - 4u) * 0x20u;
    if (array != element) {
        do {
            element -= 0x20u;
            call_virtual(rt, ctx, element, 0u, {element});
        } while (element != word(rt, pool + 8u));
    }
    call(rt, ctx, 0x08B61FC0u, {element - 4u});
}

} // namespace

} // namespace st_08AB6A50
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB6A50;

// Has 0x08B0EC60 build a 0x3C-byte record from the word at `source`, copies it and returns its words +0x10 / +0x14.
GT_FUNCTION(0x08AB6A50u, func_08AB6A50, DoubleWord, (Game &game, u32 source)) {
    Frame frame(game, 0x90u);
    func_08B0EC60(game, frame.at(0x40u), word(game, source));
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    }
    return pair(word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
}

// Marks the object *element (byte +0x10) and appends the element to the pointer vector at self + 0x14; a full vector
// goes to 0x08C3BBB8, which grows it.
GT_FUNCTION(0x08AB70ECu, func_08AB70EC, Void, (Game &game, u32 self, u32 element)) {
    const u32 vector = self + 0x14u;
    u32 end;
    {
        Frame frame(game, 0x10u);
        const u32 object = word(game, element);
        if (object == 0u) gt_core_null_object_check(game);
        put8(game, object + 0x10u, 1u);
        end = word(game, vector + 4u);
        const u32 capacity = word(game, vector + 8u);
        if (end != capacity) {
            u32 slot = end;
            if (slot != 0u) {
                func_08AB6F6C(game, slot, element);
                slot = word(game, vector + 4u);
            }
            put(game, vector + 4u, slot + 4u);
            return;
        }
    }
    func_08C3BBB8(game, vector, end, element);
}

// Sets the 32-byte record and 4-byte tag of `key` in a table of up to 32 entries of 0xA4 bytes (count at +0x1480),
// adding the entry when it is new. Returns 1, or 0 when the table is full.
GT_FUNCTION(0x08AB8104u, func_08AB8104, Word, (Game &game, u32 table, u32 key, u32 record, u32 tag)) {
    Frame frame(game, 0x30u);
    const s32 count = s32_at(game, table + 0x1480u);
    if (count >= 32) {
        return 0u;
    }
    s32 found = -1;
    for (s32 index = 0; index < count; ++index) {
        if (gt_libc_strcmp(game, table + static_cast<u32>(index) * 0xA4u, key) == 0u) {
            found = index;
            break;
        }
    }
    u32 fields[8];
    if (found >= 0) {
        const u32 entry = table + static_cast<u32>(found) * 0xA4u;
        for (u32 i = 0u; i < 8u; ++i) fields[i] = unaligned_word(game, record + i * 4u);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(game, entry + 0x80u + i * 4u, fields[i]);
        put_unaligned(game, entry + 0xA0u, unaligned_word(game, tag));
    } else {
        func_08B7C830(game, table + static_cast<u32>(count) * 0xA4u, key, 0x80u);
        const u32 entry = table + word(game, table + 0x1480u) * 0xA4u;
        for (u32 i = 0u; i < 8u; ++i) fields[i] = unaligned_word(game, record + i * 4u);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(game, entry + 0x80u + i * 4u, fields[i]);
        const u32 tagged = table + word(game, table + 0x1480u) * 0xA4u;
        put_unaligned(game, tagged + 0xA0u, unaligned_word(game, tag));
        put(game, table + 0x1480u, word(game, table + 0x1480u) + 1u);
    }
    return 1u;
}

// For an `object` not yet marked at +0xA8: takes a slot from its member at +0x54, fills it from the record at
// self + 0x10 and calls 0x08AB9168. Then tail-calls the callback at self + 0x14 (with self + 0x18 and object), if any.
GT_FUNCTION(0x08AB930Cu, func_08AB930C, Void, (Game &game, u32 self, u32 object)) {
    u32 callback;
    {
        Frame frame(game, 0x10u);
        if (object != 0u) {
            const u32 state = word(game, object + 0xA8u);
            if (state == 0u) {
                const u32 member = word(game, object + 0x54u);
                const u32 slot = call_virtual(game, member, 8u, {member, object}).v0;
                const u32 source = word(game, self + 0x10u);
                put8(game, slot + 0x30u, 0u);
                const u32 field_8 = word(game, source + 8u);
                const u32 field_C = word(game, source + 0xCu);
                put(game, slot + 0x28u, field_8);
                put(game, slot + 0x2Cu, field_C);
                const u32 bytes = word(game, object + 0xB8u);
                const u32 size = (bytes + 0xFu) & ~0xFu;
                func_08AB9168(game, source, size);
            }
        }
        callback = word(game, self + 0x14u);
    }
    if (callback != 0u) call_address(game, callback, {word(game, self + 0x18u), object});
}

// Static constructor (initialize == 1) and destructor (initialize == 0) of four globals, run for priority 0xFFFF.
GT_FUNCTION(0x08AB9D48u, func_08AB9D48, Word, (Game &game, u32 initialize, u32 priority)) {
    u32 last;
    u32 object;
    {
        Frame frame(game, 0x10u);
        if (initialize == 1u) {
            if (priority != 0xFFFFu) return 0xFFFFu;
            func_08C3C050(game, 0x08CFFA10u);
            func_08B1C548(game, 0x08CFF9F0u);
            func_08C3C080(game, 0x08CFF9BCu);
            last = 0x08C3C080u;
            object = 0x08CFF988u;
        } else {
            if (initialize != 0u) {
                return 0x08CD0000u;
            }
            if (priority != 0xFFFFu) return 0xFFFFu;
            put(game, 0x08CFF988u, 0x08CD5FA8u);
            func_08B1F878(game, 0x08CFF988u);
            put(game, 0x08CFF9BCu, 0x08CD5FA8u);
            func_08B1F878(game, 0x08CFF9BCu);
            func_08B1C7A8(game, 0x08CFF9F0u);
            low_word_before(game, 0x08CD5F98u);
            put(game, 0x08CFFA10u, 0x08CD5F98u);
            last = 0x08B1FD74u;
            object = 0x08CFFA10u;
        }
    }
    return call_address(game, last, {object}).v0;
}

// Inserts every item of the pending chain (0x08D77180) into the list at 0x08CFFA20, ordered by the key at +0x18, then
// calls virtual +8 of every entry of that list.
GT_FUNCTION(0x08ABA264u, func_08ABA264, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    for (u32 pending = word(game, 0x08D77180u); pending != 0u; pending = word(game, pending)) {
        const u32 item = word(game, pending + 4u);
        u32 position = word(game, 0x08CFFA24u);
        const u32 key = word(game, item + 0x18u);
        while (position != 0u && key >= word(game, word(game, position) + 0x18u)) position = word(game, position + 8u);
        func_08B1FC10(game, 0x08CFFA20u, position, item + 0xCu);
    }
    for (u32 node = word(game, 0x08CFFA24u); node != 0u; node = word(game, node + 8u)) {
        const u32 entry = word(game, node);
        call_virtual(game, entry, 8u, {entry});
    }
}

// Constructor: sets the table and fields of `self`, initialises the member at +0x20, clears the 32 bytes at +0x64 and
// hands them to 0x08B24D20 under the lock at +0x3C.
GT_FUNCTION(0x08ABD2E4u, func_08ABD2E4, Void, (Game &game, u32 self)) {
    const u32 member = self + 0x20u;
    const u32 buffer = self + 0x64u;
    const u32 lock = member + 0x1Cu;
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD6308u);
        put(game, self + 0x10u, 0xFFFFFFFFu);
        put(game, self + 0x18u, 1u);
        put(game, self + 4u, 0u);
        put(game, self + 8u, 0u);
        put(game, self + 0xCu, 0u);
        put8(game, self + 0x14u, 0u);
        put8(game, self + 0x15u, 0u);
        put(game, self + 0x1Cu, 0u);
        func_08C3C47C(game, member);
        for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
            put(game, buffer + offset, 0u);
            put(game, buffer + offset + 4u, 0u);
        }
        gt_libc_page_heap_heap_lock(game, lock);
        func_08B24D20(game, member, buffer, 8u, 4u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Splits a copy of the text of 0x08CFFAC4 into tokens and stores the language index of each in array[0..count); the
// entries without a token get -1. Returns the number of tokens read.
GT_FUNCTION(0x08ABD5ECu, func_08ABD5EC, Word, (Game &game, u32 array, s32 count)) {
    Frame frame(game, 0xA0u);
    const u32 text = func_08C1A0C4(game, 0x08CFFAC4u);
    func_08B7C830(game, frame.at(0u), text, 0x80u);
    s32 found = 0;
    u32 input = frame.at(0u);
    while (found < count) {
        const u32 token = func_08B7DCA4(game, input, 0x08CB43B8u);
        if (token == 0u) {
            for (s32 index = found; index < count; ++index) put(game, array + static_cast<u32>(index) * 4u, 0xFFFFFFFFu);
            break;
        }
        const u32 language = UnitSystem_get_language_index(game, token);
        put(game, array + static_cast<u32>(found) * 4u, language);
        ++found;
        input = 0u;
    }
    return static_cast<u32>(found);
}

// Walks the node list at self + 0x144; each node with bit 15 of +4 set is unlinked and pushed back on the free stack
// of its pool (self + 0x1C, 16 bytes each). A pool whose count reaches 0 is torn down.
GT_FUNCTION(0x08ABED84u, func_08ABED84, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    const u32 list = self + 0x144u;
    Frame frame(game, 0x20u);
    u32 node = func_08ABF868(game, list); result = node;
    if (node == 0u) return result;
    const u32 lock = self + 0x11Cu;
    const u32 pools = self + 0x1Cu;
    while (node != 0u) {
        const u32 next = func_08ABF6F0(game, list, node);
        const u32 released = bit_field(word(game, node + 4u), 15u, 1u);
        result = released;
        if (released != 0u) {
            func_08ABF7EC(game, list, node);
            const u32 kind = u8_at(game, node + 4u);
            gt_libc_page_heap_heap_lock(game, lock);
            const u32 pool = pools + kind * 0x10u;
            const u32 used = word(game, pool + 4u) - 1u;
            const u32 stack = word(game, pool + 0xCu);
            put(game, pool + 4u, used);
            put(game, stack + used * 4u, node);
            if (word(game, pool + 4u) == 0u) {
                const u32 free_stack = word(game, pool + 0xCu);
                put(game, pool + 4u, 0u);
                if (free_stack != 0u) {
                    const u32 array = word(game, pool + 8u);
                    if (array != 0u) {
                        destroy_array_105(game.rt, game.ctx, pool, array);
                        const u32 block = word(game, pool + 0xCu);
                        if (block != 0u) func_08B61FC0(game, block);
                        put(game, pool + 0xCu, 0u);
                        put(game, pool + 8u, 0u);
                    }
                }
            }
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        }
        node = next;
    }
    return result;
}

// Tears down the 16 pools at self + 0x1C (elements destroyed, both blocks freed) under the lock at self + 0x11C.
GT_FUNCTION(0x08ABF590u, func_08ABF590, Word, (Game &game, u32 self)) {
    const u32 lock = self + 0x11Cu;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, lock);
        u32 pool = self + 0x1Cu;
        for (u32 index = 0u; index < 16u; ++index, pool += 0x10u) {
            const u32 stack = word(game, pool + 0xCu);
            put(game, pool + 4u, 0u);
            if (stack == 0u) continue;
            const u32 array = word(game, pool + 8u);
            if (array == 0u) continue;
            destroy_array_105(game.rt, game.ctx, pool, array);
            const u32 block = word(game, pool + 0xCu);
            if (block != 0u) func_08B61FC0(game, block);
            put(game, pool + 8u, 0u);
            put(game, pool + 0xCu, 0u);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Allocates a request with 0x08B0EA48, fills it from `pair`, `flag` and the four words of `block`, and passes it on to
// `self`. Without one, tail-calls the function at block + 8 (if any) with the word at block + 0xC.
GT_FUNCTION(0x08AC0F08u, func_08AC0F08, Word, (Game &game, u32 self, u32 a1, u32 value, u32 pair, u32 block, u32 a5)) {
    const u32 flag = a5 & 0xFFu;
    u32 request;
    {
        Frame frame(game, 0x20u);
        request = func_08B0EA48(game, 0u, a1);
        if (request != 0u) {
            const u32 header = request + 0xF8u;
            put8(game, header + 0x30u, 0u);
            const u32 pair_low = word(game, pair);
            const u32 pair_high = word(game, pair + 4u);
            put8(game, header + 0x14u, flag);
            put(game, header + 0x28u, pair_low);
            put(game, header + 0x2Cu, pair_high);
            put8(game, request + 0x68u, 1u);
            put(game, request + 0x7Cu, 0u);
            const u32 field_C = word(game, block + 0xCu);
            const u32 field_0 = word(game, block);
            const u32 field_4 = word(game, block + 4u);
            const u32 field_8 = word(game, block + 8u);
            put(game, request + 0x6Cu, field_0);
            put(game, request + 0x70u, field_4);
            put(game, request + 0x74u, field_8);
            put(game, request + 0x78u, field_C);
            func_08B0DE84(game, request, value);
        }
    }
    if (request != 0u) {
        return func_08B0E560(game, self, request);
    }
    const u32 callback = word(game, block + 8u);
    low_word_before(game, block + 8u);
    if (callback != 0u) return call_address(game, callback, {word(game, block + 0xCu), 0u, 0xF8u}).v0;
    return block + 8u;
}

} // namespace gt::game
