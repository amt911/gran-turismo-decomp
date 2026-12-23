// Structured rewrites of functions from 08AB6A50 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Has 0x08B0EC60 build a 0x3C-byte record from the word at `source`, copies it and returns its words +0x10 / +0x14.
void func_08AB6A50(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    call(rt, ctx, 0x08B0EC60u, {frame.at(0x40u), word(rt, source)});
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(rt, frame.at(offset), word(rt, frame.at(0x40u + offset)));
    }
    give_pair(ctx, word(rt, frame.at(0x10u)), word(rt, frame.at(0x14u)));
}

// Marks the object *element (byte +0x10) and appends the element to the pointer vector at self + 0x14; a full vector
// goes to 0x08C3BBB8, which grows it.
void func_08AB70EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 element = argument(ctx, 1);
    const u32 vector = self + 0x14u;
    u32 end;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, element);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB4274u});
        put8(rt, object + 0x10u, 1u);
        end = word(rt, vector + 4u);
        const u32 capacity = word(rt, vector + 8u);
        give(ctx, capacity);
        if (end != capacity) {
            u32 slot = end;
            if (slot != 0u) {
                call(rt, ctx, 0x08AB6F6Cu, {slot, element, element});
                slot = word(rt, vector + 4u);
            }
            put(rt, vector + 4u, slot + 4u);
            return;
        }
    }
    tail_call(ctx, 0x08C3BBB8u, {vector, end, element});
}

// Compares the string at self + 0x14 with the one 0x08AB7004 gives for self, and formats a message into `output`:
// 0x08CB428C with both strings when they differ, 0x08CB42A0 with one when they are equal.
void func_08AB7260(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08AB7004u, {frame.at(0xCu), self});
    const u32 current = word(rt, self + 0x14u);
    const u32 other = word(rt, frame.at(0xCu));
    const u32 current_length = word(rt, current - 0xCu);
    const u32 other_length = word(rt, other - 0xCu);
    const u32 shorter = other_length < current_length ? other_length : current_length;
    u32 difference = current_length - other_length;
    const u32 compared = call(rt, ctx, guest::memcmp, {current, other, shorter});
    if (compared != 0u) difference = compared;
    release_string_105(rt, ctx, other, frame.at(2u));
    if (difference != 0u) {
        call(rt, ctx, 0x08AB6F7Cu, {frame.at(8u), self});
        const u32 value = word(rt, self + 0x14u);
        call(rt, ctx, 0x08A767ECu, {output, 0x08CB428Cu, word(rt, frame.at(8u)), value});
        release_string_105(rt, ctx, word(rt, frame.at(8u)), frame.at(1u));
    } else {
        call(rt, ctx, 0x08AB6F7Cu, {frame.at(4u), self});
        call(rt, ctx, 0x08A767ECu, {output, 0x08CB42A0u, word(rt, frame.at(4u))});
        release_string_105(rt, ctx, word(rt, frame.at(4u)), frame.at(0u));
    }
}

// Sets the 32-byte record and 4-byte tag of `key` in a table of up to 32 entries of 0xA4 bytes (count at +0x1480),
// adding the entry when it is new. Returns 1, or 0 when the table is full.
void func_08AB8104(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 record = argument(ctx, 2);
    const u32 tag = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const s32 count = s32_at(rt, table + 0x1480u);
    if (count >= 32) {
        give(ctx, 0u);
        return;
    }
    s32 found = -1;
    for (s32 index = 0; index < count; ++index) {
        if (call(rt, ctx, guest::strcmp, {table + static_cast<u32>(index) * 0xA4u, key}) == 0u) {
            found = index;
            break;
        }
    }
    u32 fields[8];
    if (found >= 0) {
        const u32 entry = table + static_cast<u32>(found) * 0xA4u;
        for (u32 i = 0u; i < 8u; ++i) fields[i] = unaligned_word(rt, record + i * 4u);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(rt, entry + 0x80u + i * 4u, fields[i]);
        put_unaligned(rt, entry + 0xA0u, unaligned_word(rt, tag));
    } else {
        call(rt, ctx, 0x08B7C830u, {table + static_cast<u32>(count) * 0xA4u, key, 0x80u});
        const u32 entry = table + word(rt, table + 0x1480u) * 0xA4u;
        for (u32 i = 0u; i < 8u; ++i) fields[i] = unaligned_word(rt, record + i * 4u);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(rt, entry + 0x80u + i * 4u, fields[i]);
        const u32 tagged = table + word(rt, table + 0x1480u) * 0xA4u;
        put_unaligned(rt, tagged + 0xA0u, unaligned_word(rt, tag));
        put(rt, table + 0x1480u, word(rt, table + 0x1480u) + 1u);
    }
    give(ctx, 1u);
}

// For an `object` not yet marked at +0xA8: takes a slot from its member at +0x54, fills it from the record at
// self + 0x10 and calls 0x08AB9168. Then tail-calls the callback at self + 0x14 (with self + 0x18 and object), if any.
void func_08AB930C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    u32 callback;
    {
        GuestFrame frame(ctx, 0x10u);
        if (object != 0u) {
            const u32 state = word(rt, object + 0xA8u);
            give(ctx, state);
            if (state == 0u) {
                const u32 member = word(rt, object + 0x54u);
                const u32 slot = call_virtual(rt, ctx, member, 8u, {member, object});
                const u32 source = word(rt, self + 0x10u);
                put8(rt, slot + 0x30u, 0u);
                const u32 field_8 = word(rt, source + 8u);
                const u32 field_C = word(rt, source + 0xCu);
                put(rt, slot + 0x28u, field_8);
                put(rt, slot + 0x2Cu, field_C);
                const u32 bytes = word(rt, object + 0xB8u);
                const u32 size = (bytes + 0xFu) & ~0xFu;
                give(ctx, bytes);
                call(rt, ctx, 0x08AB9168u, {source, size, size});
            }
        }
        callback = word(rt, self + 0x14u);
    }
    if (callback != 0u) tail_call(ctx, callback, {word(rt, self + 0x18u), object});
}

// Static constructor (initialize == 1) and destructor (initialize == 0) of four globals, run for priority 0xFFFF.
void func_08AB9D48(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialize = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    u32 last;
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        if (initialize == 1u) {
            give(ctx, 0xFFFFu);
            if (priority != 0xFFFFu) return;
            call(rt, ctx, 0x08C3C050u, {0x08CFFA10u});
            call(rt, ctx, 0x08B1C548u, {0x08CFF9F0u});
            call(rt, ctx, 0x08C3C080u, {0x08CFF9BCu});
            last = 0x08C3C080u;
            object = 0x08CFF988u;
        } else {
            if (initialize != 0u) {
                give(ctx, 0x08CD0000u);
                return;
            }
            give(ctx, 0xFFFFu);
            if (priority != 0xFFFFu) return;
            put(rt, 0x08CFF988u, 0x08CD5FA8u);
            call(rt, ctx, 0x08B1F878u, {0x08CFF988u});
            give(ctx, 0x08D00000u);
            put(rt, 0x08CFF9BCu, 0x08CD5FA8u);
            call(rt, ctx, 0x08B1F878u, {0x08CFF9BCu});
            call(rt, ctx, 0x08B1C7A8u, {0x08CFF9F0u});
            give(ctx, 0x08CD5F98u);
            put(rt, 0x08CFFA10u, 0x08CD5F98u);
            last = 0x08B1FD74u;
            object = 0x08CFFA10u;
        }
    }
    tail_call(ctx, last, {object});
}

// Inserts every item of the pending chain (0x08D77180) into the list at 0x08CFFA20, ordered by the key at +0x18, then
// calls virtual +8 of every entry of that list.
void func_08ABA264(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    for (u32 pending = word(rt, 0x08D77180u); pending != 0u; pending = word(rt, pending)) {
        const u32 item = word(rt, pending + 4u);
        u32 position = word(rt, 0x08CFFA24u);
        const u32 key = word(rt, item + 0x18u);
        while (position != 0u && key >= word(rt, word(rt, position) + 0x18u)) position = word(rt, position + 8u);
        call(rt, ctx, 0x08B1FC10u, {0x08CFFA20u, position, item + 0xCu});
    }
    give(ctx, 0x08CFFA20u);
    for (u32 node = word(rt, 0x08CFFA24u); node != 0u; node = word(rt, node + 8u)) {
        const u32 entry = word(rt, node);
        call_virtual(rt, ctx, entry, 8u, {entry});
    }
}

// Constructor: sets the table and fields of `self`, initialises the member at +0x20, clears the 32 bytes at +0x64 and
// hands them to 0x08B24D20 under the lock at +0x3C.
void func_08ABD2E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 member = self + 0x20u;
    const u32 buffer = self + 0x64u;
    const u32 lock = member + 0x1Cu;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD6308u);
        put(rt, self + 0x10u, 0xFFFFFFFFu);
        put(rt, self + 0x18u, 1u);
        put(rt, self + 4u, 0u);
        put(rt, self + 8u, 0u);
        put(rt, self + 0xCu, 0u);
        put8(rt, self + 0x14u, 0u);
        put8(rt, self + 0x15u, 0u);
        put(rt, self + 0x1Cu, 0u);
        call(rt, ctx, 0x08C3C47Cu, {member, 1u});
        for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
            put(rt, buffer + offset, 0u);
            put(rt, buffer + offset + 4u, 0u);
        }
        call(rt, ctx, guest::heap_lock, {lock});
        call(rt, ctx, 0x08B24D20u, {member, buffer, 8u, 4u});
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Splits a copy of the text of 0x08CFFAC4 into tokens and stores the language index of each in array[0..count); the
// entries without a token get -1. Returns the number of tokens read.
void func_08ABD5EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 array = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0xA0u);
    const u32 text = call(rt, ctx, 0x08C1A0C4u, {0x08CFFAC4u});
    call(rt, ctx, 0x08B7C830u, {frame.at(0u), text, 0x80u});
    s32 found = 0;
    u32 input = frame.at(0u);
    while (found < count) {
        const u32 token = call(rt, ctx, 0x08B7DCA4u, {input, 0x08CB43B8u});
        if (token == 0u) {
            for (s32 index = found; index < count; ++index) put(rt, array + static_cast<u32>(index) * 4u, 0xFFFFFFFFu);
            break;
        }
        const u32 language = call(rt, ctx, guest::get_language_index, {token});
        put(rt, array + static_cast<u32>(found) * 4u, language);
        ++found;
        input = 0u;
    }
    give(ctx, static_cast<u32>(found));
}

// Walks the node list at self + 0x144; each node with bit 15 of +4 set is unlinked and pushed back on the free stack
// of its pool (self + 0x1C, 16 bytes each). A pool whose count reaches 0 is torn down.
void func_08ABED84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 list = self + 0x144u;
    GuestFrame frame(ctx, 0x20u);
    u32 node = call(rt, ctx, 0x08ABF868u, {list});
    if (node == 0u) return;
    const u32 lock = self + 0x11Cu;
    const u32 pools = self + 0x1Cu;
    while (node != 0u) {
        const u32 next = call(rt, ctx, 0x08ABF6F0u, {list, node});
        const u32 released = bit_field(word(rt, node + 4u), 15u, 1u);
        give(ctx, released);
        if (released != 0u) {
            call(rt, ctx, 0x08ABF7ECu, {list, node});
            const u32 kind = u8_at(rt, node + 4u);
            call(rt, ctx, guest::heap_lock, {lock});
            const u32 pool = pools + kind * 0x10u;
            const u32 used = word(rt, pool + 4u) - 1u;
            const u32 stack = word(rt, pool + 0xCu);
            put(rt, pool + 4u, used);
            put(rt, stack + used * 4u, node);
            if (word(rt, pool + 4u) == 0u) {
                const u32 free_stack = word(rt, pool + 0xCu);
                put(rt, pool + 4u, 0u);
                if (free_stack != 0u) {
                    const u32 array = word(rt, pool + 8u);
                    if (array != 0u) {
                        destroy_array_105(rt, ctx, pool, array);
                        const u32 block = word(rt, pool + 0xCu);
                        if (block != 0u) call(rt, ctx, 0x08B61FC0u, {block});
                        put(rt, pool + 0xCu, 0u);
                        put(rt, pool + 8u, 0u);
                    }
                }
            }
            call(rt, ctx, guest::heap_unlock, {lock});
        }
        node = next;
    }
}

// Tears down the 16 pools at self + 0x1C (elements destroyed, both blocks freed) under the lock at self + 0x11C.
void func_08ABF590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 lock = self + 0x11Cu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {lock});
        u32 pool = self + 0x1Cu;
        for (u32 index = 0u; index < 16u; ++index, pool += 0x10u) {
            const u32 stack = word(rt, pool + 0xCu);
            put(rt, pool + 4u, 0u);
            if (stack == 0u) continue;
            const u32 array = word(rt, pool + 8u);
            if (array == 0u) continue;
            destroy_array_105(rt, ctx, pool, array);
            const u32 block = word(rt, pool + 0xCu);
            if (block != 0u) call(rt, ctx, 0x08B61FC0u, {block});
            put(rt, pool + 8u, 0u);
            put(rt, pool + 0xCu, 0u);
        }
    }
    tail_call(ctx, guest::heap_unlock, {lock});
}

// Allocates a request with 0x08B0EA48, fills it from `pair`, `flag` and the four words of `block`, and passes it on to
// `self`. Without one, tail-calls the function at block + 8 (if any) with the word at block + 0xC.
void func_08AC0F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 block = argument(ctx, 4);
    const u32 flag = argument(ctx, 5) & 0xFFu;
    u32 request;
    {
        GuestFrame frame(ctx, 0x20u);
        request = call(rt, ctx, 0x08B0EA48u, {0u});
        if (request != 0u) {
            const u32 header = request + 0xF8u;
            put8(rt, header + 0x30u, 0u);
            const u32 pair_low = word(rt, pair);
            const u32 pair_high = word(rt, pair + 4u);
            put8(rt, header + 0x14u, flag);
            put(rt, header + 0x28u, pair_low);
            put(rt, header + 0x2Cu, pair_high);
            put8(rt, request + 0x68u, 1u);
            put(rt, request + 0x7Cu, 0u);
            const u32 field_C = word(rt, block + 0xCu);
            const u32 field_0 = word(rt, block);
            const u32 field_4 = word(rt, block + 4u);
            const u32 field_8 = word(rt, block + 8u);
            put(rt, request + 0x6Cu, field_0);
            put(rt, request + 0x70u, field_4);
            put(rt, request + 0x74u, field_8);
            put(rt, request + 0x78u, field_C);
            give(ctx, field_0);
            call(rt, ctx, 0x08B0DE84u, {request, value, field_8, field_C});
        }
    }
    if (request != 0u) {
        tail_call(ctx, 0x08B0E560u, {self, request});
        return;
    }
    const u32 callback = word(rt, block + 8u);
    give(ctx, block + 8u);
    if (callback != 0u) tail_call(ctx, callback, {word(rt, block + 0xCu), 0u, 0xF8u});
}

} // namespace st_08AB6A50
} // namespace gt::game

GT_DECOMP(0x08AB6A50u, gt::game::st_08AB6A50::func_08AB6A50, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AB70ECu, gt::game::st_08AB6A50::func_08AB70EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AB7260u, gt::game::st_08AB6A50::func_08AB7260, gt::ReturnKind::Word);
GT_DECOMP(0x08AB8104u, gt::game::st_08AB6A50::func_08AB8104, gt::ReturnKind::Word);
GT_DECOMP(0x08AB930Cu, gt::game::st_08AB6A50::func_08AB930C, gt::ReturnKind::Word);
GT_DECOMP(0x08AB9D48u, gt::game::st_08AB6A50::func_08AB9D48, gt::ReturnKind::Word);
GT_DECOMP(0x08ABA264u, gt::game::st_08AB6A50::func_08ABA264, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD2E4u, gt::game::st_08AB6A50::func_08ABD2E4, gt::ReturnKind::Word);
GT_DECOMP(0x08ABD5ECu, gt::game::st_08AB6A50::func_08ABD5EC, gt::ReturnKind::Word);
GT_DECOMP(0x08ABED84u, gt::game::st_08AB6A50::func_08ABED84, gt::ReturnKind::Word);
GT_DECOMP(0x08ABF590u, gt::game::st_08AB6A50::func_08ABF590, gt::ReturnKind::Word);
GT_DECOMP(0x08AC0F08u, gt::game::st_08AB6A50::func_08AC0F08, gt::ReturnKind::Word);
