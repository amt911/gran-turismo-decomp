// Structured rewrites of functions from 08AB6A50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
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
    if (header == &g_empty_string_sentinel) return;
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
GT_FUNCTION(0x08AB6A50u, get_file_status_word_pair, DoubleWord, (Game &game, Ptr<Object_08AB6A50> source)) {
    GT_FRAME(0x90u);
    get_file_status(game, frame.at(0x40u), source->file_status);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) {
        put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    }
    return pair(word(game, frame.at(0x10u)), word(game, frame.at(0x14u)));
}

// Marks the object *element (byte +0x10) and appends the element to the pointer vector at self + 0x14; a full vector
// goes to 0x08C3BBB8, which grows it.
GT_FUNCTION(0x08AB70ECu, mark_and_append_element, Void, (Game &game, Ptr<Object_0881B068> self, Ptr<u32> element)) {
    const Ptr<Object_08B8A03C> vector = address_of(self->interface_objects[1u]);
    u32 end;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0897783C_object> object = *element;
        if (object == 0u) gt_core_null_object_check(game);
        object->marked = 1u;
        end = vector->end;
        const u32 capacity = vector->capacity;
        if (end != capacity) {
            Ptr<Object_08B859C4_1> slot = end;
            if (slot != 0u) {
                func_08AB6F6C(game, slot, element);
                slot = vector->end;
            }
            vector->end = slot + 4u;
            return;
        }
    }
    insert_holder_at(game, vector, end, element);
}

// Sets the 32-byte record and 4-byte tag of `key` in a table of up to 32 entries of 0xA4 bytes (count at +0x1480),
// adding the entry when it is new. Returns 1, or 0 when the table is full.
GT_FUNCTION(0x08AB8104u, set_entry_by_key, Word, (Game &game, Ptr<Object_08AB8104> table, Ptr<u8> key, u32 record, u32 tag)) {
    GT_FRAME(0x30u);
    const s32 count = signed_of(table->entry_count);
    if (count >= 32) {
        return 0u;
    }
    s32 found = -1;
    for (s32 index = 0; index < count; ++index) {
        if (gt_libc_strcmp(game, address_of(table->entries[index].f0), key) == 0u) {
            found = index;
            break;
        }
    }
    u32 fields[8];
    if (found >= 0) {
        const Ptr<Object_08AB8104_entry> entry = address_of(table->entries[found]);
        for (u32 i = 0u; i < 8u; ++i) fields[i] = unaligned_word(game, record + i * 4u);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(game, entry + 0x80u + i * 4u, fields[i]);
        put_unaligned(game, entry + 0xA0u, unaligned_word(game, tag));
    } else {
        libc_strncpy(game, address_of(table->entries[count].f0), key, 0x80u);
        const Ptr<Object_08AB8104_entry> entry = address_of(table->entries[table->entry_count]);
        for (u32 i = 0u; i < 8u; ++i) fields[i] = unaligned_word(game, record + i * 4u);
        for (u32 i = 0u; i < 8u; ++i) put_unaligned(game, entry + 0x80u + i * 4u, fields[i]);
        const Ptr<Object_08AB8104_entry> tagged = address_of(table->entries[table->entry_count]);
        put_unaligned(game, tagged + 0xA0u, unaligned_word(game, tag));
        table->entry_count += 1u;
    }
    return 1u;
}

// For an `object` not yet marked at +0xA8: takes a slot from its member at +0x54, fills it from the record at
// self + 0x10 and calls 0x08AB9168. Then tail-calls the callback at self + 0x14 (with self + 0x18 and object), if any.
GT_FUNCTION(0x08AB930Cu, prepare_object_slot_from_record, Void, (Game &game, Ptr<Object_08AB930C> self, Ptr<Object_08AB930C_1> object)) {
    u32 callback;
    {
        GT_FRAME(0x10u);
        if (object != 0u) {
            const u32 state = object->state;
            if (state == 0u) {
                const u32 member = object->member;
                const Ptr<Object_08AB930C_slot> slot = call_virtual(game, member, 8u, {member, object}).v0;
                const Ptr<Object_08AB9168> source = self->source;
                slot->f30 = 0u;
                const u32 field_8 = source->plus_amount;
                const u32 field_C = source->minus_amount;
                slot->f28 = field_8;
                slot->f2C = field_C;
                const u32 bytes = object->fB8;
                const u32 size = (bytes + 0xFu) & ~0xFu;
                transfer_amount_between_fields(game, source, size);
            }
        }
        callback = self->callback;
    }
    if (callback != 0u) call_address(game, callback, {self->f18, object});
}

// Static constructor (initialize == 1) and destructor (initialize == 0) of four globals, run for priority 0xFFFF.
GT_FUNCTION(0x08AB9D48u, init_or_destroy_globals_2, Word, (Game &game, u32 initialize, u32 priority)) {
    u32 last;
    u32 object;
    {
        GT_FRAME(0x10u);
        if (initialize == 1u) {
            if (priority != 0xFFFFu) return 0xFFFFu;
            Class_08CD5F98_construct(game, &g_module_table);
            Class_08CD9340_construct_2(game, &g_counter_object);
            Class_08CD5FA8_construct(game, pointer_cast<u32>(&g_08CFF9BC));
            last = 0x08C3C080u;
            object = pointer_cast<Object_08AB930C_1>(&g_08CFF988);
        } else {
            if (initialize != 0u) {
                return 0x08CD0000u;
            }
            if (priority != 0xFFFFu) return 0xFFFFu;
            g_08CFF988->method_table = methods_08CD5FA8;
            destroy_class_base_with_light_mutex(game, &g_08CFF988);
            g_08CFF9BC->method_table = methods_08CD5FA8;
            destroy_class_base_with_light_mutex(game, &g_08CFF9BC);
            Class_08CD9340_destroy(game, &g_counter_object);
            low_word_before(game, methods_08CD5F98);
            g_module_table = methods_08CD5F98;
            last = 0x08B1FD74u;
            object = pointer_cast<Object_08AB930C_1>(&g_module_table);
        }
    }
    return call_address(game, last, {object}).v0;
}

// Inserts every item of the pending chain (0x08D77180) into the list at 0x08CFFA20, ordered by the key at +0x18, then
// calls virtual +8 of every entry of that list.
GT_FUNCTION(0x08ABA264u, register_pending_items, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABA264_pending> pending = g_pending_items_list_head; pending != 0u; pending = pending->f0) {
        const Ptr<Object_08ABA264_item> item = pending->item;
        Ptr<Object_08ABA264_position> position = g_first_list_head;
        const u32 key = item->fC.key[0u];
        while (position != 0u && key >= position->f0->f18) position = position->next;
        insert_node_before_2(game, pointer_cast<Object_08B1FC10>(&g_pending_item_list_head), pointer_cast<Object_0886B5A4>(position), address_of(item->fC));
    }
    for (Ptr<Object_08ABA264_node> node = g_first_list_head; node != 0u; node = node->next) {
        const u32 entry = node->f0;
        call_virtual(game, entry, 8u, {entry});
    }
}

// Constructor: sets the table and fields of `self`, initialises the member at +0x20, clears the 32 bytes at +0x64 and
// hands them to 0x08B24D20 under the lock at +0x3C.
GT_FUNCTION(0x08ABD2E4u, Class_08CD6308_construct, Void, (Game &game, Ptr<Object_08ABD208> self)) {
    const Ptr<Object_08B240C0> member = address_of(self->f20);
    const Ptr<Object_08ABD2E4_buffer> buffer = self + 0x64u;
    const Ptr<Object_08ACD7F4_1> lock = address_of(member->lock);
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD6308;
        self->f10 = 0xFFFFFFFFu;
        self->f18 = 1u;
        self->f4 = 0u;
        self->f8 = 0u;
        self->fC = 0u;
        self->f14 = 0u;
        self->f15 = 0u;
        self->f1C = 0u;
        Class_08CD6360_construct(game, address_of(member->method_table));
        for (u32 offset = 0u; offset < 0x20u; offset += 8u) {
            put(game, buffer + offset, 0u);
            put(game, buffer + offset + 4u, 0u);
        }
        gt_libc_page_heap_heap_lock(game, lock);
        set_buffer(game, member, buffer, 8u, 4u);
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Splits a copy of the text of 0x08CFFAC4 into tokens and stores the language index of each in array[0..count); the
// entries without a token get -1. Returns the number of tokens read.
GT_FUNCTION(0x08ABD5ECu, parse_language_list, Word, (Game &game, Ptr<u32> array, s32 count)) {
    GT_FRAME(0xA0u);
    const Ptr<u8> text = get_dynres_string_member_value(game, pointer_cast<Object_08C1A0C4>(&g_language_list_object));
    libc_strncpy(game, frame.at(0u), text, 0x80u);
    s32 found = 0;
    u32 input = frame.at(0u);
    while (found < count) {
        const Ptr<Object_08B7DCA4> token = get_next_token_2(game, input, data_08CB43B8);
        if (token == 0u) {
            for (s32 index = found; index < count; ++index) array[index] = 0xFFFFFFFFu;
            break;
        }
        const u32 language = UnitSystem_get_language_index(game, address_of(token->f0));
        array[found] = language;
        ++found;
        input = 0u;
    }
    return static_cast<u32>(found);
}

// Walks the node list at self + 0x144; each node with bit 15 of +4 set is unlinked and pushed back on the free stack
// of its pool (self + 0x1C, 16 bytes each). A pool whose count reaches 0 is torn down.
GT_FUNCTION(0x08ABED84u, release_flagged_nodes, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    const Ptr<Object_08ABF6E0> list = self + 0x144u;
    GT_FRAME(0x20u);
    Ptr<Object_08ABF7EC_1> node = func_08ABF868(game, list);
    Ptr<Object_08ABF7EC_1> result = node;
    if (node == 0u) return result;
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->pools.tail);
    const Ptr<Object_08ABEAEC_slot_base> pools = address_of(self->pools);
    while (node != 0u) {
        const Ptr<Object_08ABF7EC_1> next = func_08ABF6F0(game, list, node);
        const Ptr<Object_08ABF7EC_1> released = bit_field(node->flags, 15u, 1u);
        result = released;
        if (released != 0u) {
            unlink_node_2(game, list, node);
            const u32 kind = u8_at(game, node + 4u);
            gt_libc_page_heap_heap_lock(game, lock);
            const Ptr<Object_08ABEAEC_slot> pool = address_of(pools->slots[kind]);
            const u32 used = pool->used_count - 1u;
            const Ptr<u32> stack = pool->stack;
            pool->used_count = used;
            stack[used] = node;
            if (pool->used_count == 0u) {
                const Ptr<u32> free_stack = pool->stack;
                pool->used_count = 0u;
                if (free_stack != 0u) {
                    const Ptr<Object_08ABEAEC_buffer> array = pool->buffer;
                    if (array != 0u) {
                        destroy_array_105(game.rt, game.ctx, pool, array);
                        const Ptr<u32> block = pool->stack;
                        if (block != 0u) operator_delete_array(game, block);
                        pool->stack = 0u;
                        pool->buffer = 0u;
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
GT_FUNCTION(0x08ABF590u, Class_08CD6390_free_all_pools, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->pools.tail);
    {
        GT_FRAME(0x20u);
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
            if (block != 0u) operator_delete_array(game, block);
            put(game, pool + 8u, 0u);
            put(game, pool + 0xCu, 0u);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

// Allocates a request with 0x08B0EA48, fills it from `pair`, `flag` and the four words of `block`, and passes it on to
// `self`. Without one, tail-calls the function at block + 8 (if any) with the word at block + 0xC.
GT_FUNCTION(0x08AC0F08u, submit_request, Word, (Game &game, Ptr<Object_08AC0248_1> self, u32 a1, Ptr<Object_08AC04B4_4> value, Ptr<Object_08AC0F08_3> pair, Ptr<Object_08AC0880_2> block, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    u32 request;
    {
        GT_FRAME(0x20u);
        request = func_08B0EA48(game, 0u, a1);
        if (request != 0u) {
            const Ptr<Object_08C3C65C> header = address_of(Ptr<Object_08AC0248_1>(request)->child_list);
            header->f30 = 0u;
            const u32 pair_low = pair->low;
            const u32 pair_high = pair->high;
            header->flags = flag;
            header->pair_low = pair_low;
            header->pair_high = pair_high;
            put8(game, request + 0x68u, 1u);
            put(game, request + 0x7Cu, 0u);
            const u32 field_C = block->upper_second;
            const u32 field_0 = block->lower_first;
            const u32 field_4 = block->lower_second;
            const u32 field_8 = block->upper_first;
            put(game, request + 0x6Cu, field_0);
            put(game, request + 0x70u, field_4);
            put(game, request + 0x74u, field_8);
            put(game, request + 0x78u, field_C);
            set_optional_three_words(game, request, value);
        }
    }
    if (request != 0u) {
        return attach_child(game, self, request);
    }
    const u32 callback = block->upper_first;
    low_word_before(game, block + 8u);
    if (callback != 0u) return call_address(game, callback, {block->upper_second, 0u, 0xF8u}).v0;
    return block + 8u;
}

} // namespace gt::game
