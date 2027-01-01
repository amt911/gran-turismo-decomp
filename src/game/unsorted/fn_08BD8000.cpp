// Functions from 08BD8000 on, in address order.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Replaces an object's vtable, releases its member shared pointers and the buffer it owns, then runs its finalizer.
GT_FUNCTION(0x08BD972Cu, Class_08CC5608_destroy, Word, (Game &game, Ptr<Object_08BD668C_2> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_08BD5ED8_table>(methods_08CC5608);
    release_block(game, object->f148);
    release_block(game, object->f140);
    const Ptr<u8> buffer = object->built_string.string_data;
    const u32 inner = buffer - 0xCu;
    if (inner != data_shared_empty_cell) {
        const u32 users = exchange_and_add(game, buffer - 4u, 0xFFFFFFFFu);
        if (!(static_cast<s32>(users) > 0)) free_memory_3(game, inner);
    }
    release_block(game, object->f44.second_counted);
    release_block(game, object->f44.first_counted);
    release_block(game, object->body);
    return destroy_shared_pointer_members(game, pointer_cast<Object_08BAEC24>(object));
}

// Destroys the chain owned by the object: clears its vtable, releases its holders and string, then frees it.
GT_FUNCTION(0x08BD9C44u, Class_08CC5588_destroy, Word, (Game &game, Ptr<Object_08BD0B30> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_08BD5EFC_table>(methods_08CC5588);
    release_block(game, object->f168);
    release_block(game, object->f160);
    release_block(game, object->f154);
    release_block(game, object->f14C);
    release_block(game, object->f144);
    const Ptr<u8> data = object->f54.string_data;
    const u32 header = data - 0xCu;
    if (header != data_shared_empty_cell && static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) {
        free_memory_3(game, header);
    }
    release_block(game, object->f50);
    release_block(game, object->f48);
    release_block(game, object->f3C);
    return release_held_members_2(game, object);
}

GT_FUNCTION(0x08BDA3CCu, func_08BDA3CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5678;
    return methods_08CC5678;
}

GT_FUNCTION(0x08BDA3DCu, func_08BDA3DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5678;
    operator_delete(game, self);
}

// 0x08BDA6D8 (a0 = a range, a1 = the range's end, a2 = a key holder, value = a byte): a partition step. The left cursor
// advances while gt_libc_strcmp(range's word, key) < 0, the right one steps back while gt_libc_strcmp(key, its word) < 0;
// while the left is below the right the two 8-byte elements are swapped and the walk goes on. v0 = the left cursor
// when it reaches the right one.
GT_FUNCTION(0x08BDA6D8u, partition_pairs_by_string, Word, (Game &game, Ptr<Object_08BDA6D8> holder, Ptr<Object_08BDA4F0> end, Ptr<Object_08BDA6D8_2> key_holder, Ptr<u8> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_0, 0u);
    local_0 = value;
    const Ptr<u8> key = key_holder->key;
    Ptr<Object_08BDA6D8> left = holder;
    u32 right = end;
    for (;;) {
        u32 pivot;
        for (;;) {
            pivot = left->key;
            if (signed_of(gt_libc_strcmp(game, pivot, key)) >= 0) break;
            ++left;
        }
        u32 right_value;
        for (;;) {
            right -= 8u;
            right_value = word(game, right);
            if (signed_of(gt_libc_strcmp(game, key, right_value)) >= 0) break;
        }
        if (left >= right) {
            return left;
        }
        const u32 right_word = word(game, right + 4u);
        const u32 left_word = left->f4;
        left->key = right_value;
        left->f4 = right_word;
        ++left;
        put(game, right + 4u, left_word);
        put(game, right, pivot);
    }
}

GT_FUNCTION(0x08BDA9A8u, func_08BDA9A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5678;
    return methods_08CC5678;
}

GT_FUNCTION(0x08BDA9B8u, func_08BDA9B8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5678;
    operator_delete(game, self);
}

// Class_08CC5660_destroy(a0, this): nothing when this is null; else this[2] = 0x08CC57B0, func_08AF20E8(this + 8), then operator delete(this) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null this (returns, v0 untouched).
GT_FUNCTION(0x08BDADACu, Class_08CC5660_destroy, Void, (Game &game, Ptr<u32>, Ptr<Object_08BDADAC_1> self)) {
    if (self == 0u) return;
    self->method_table = methods_08CC57B0;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// call_child_virtual(this): v0 = 0, or vtable[8] of the child this[5] called on it (a1 passed on) when it is set.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null child (v0 = 0).
GT_FUNCTION(0x08BDADF8u, call_child_virtual, Word, (Game &game, Ptr<Object_08BDADF8> self)) {
    const Ptr<Object_08BDADF8_child> child = self->child;
    if (child == 0u) return 0u;
    GT_FRAME(0x10u);
    return call_pointer(game, child->method_table->f8, {child}).v0;
}

// func_XXXXXXXX (init with a vtable, then tail call): see init_vtable_tail.
GT_FUNCTION(0x08BDAE2Cu, Class_08CC5690_construct, Word, (Game &game, Ptr<Object_08BDAE2C> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CC5690;
        self->f14 = 0u;
    }
    return apply_item_if_enabled(game, self);
}

GT_FUNCTION(0x08BDAE64u, func_08BDAE64, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BDAE6Cu, func_08BDAE6C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56F0;
    return methods_08CC56F0;
}

GT_FUNCTION(0x08BDAE7Cu, func_08BDAE7C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56F0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDAE8Cu, func_08BDAE8C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5720;
    return methods_08CC5720;
}

GT_FUNCTION(0x08BDAE9Cu, func_08BDAE9C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5720;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDAEACu, Class_08CC5690_destroy, Word, (Game &game, Ptr<Object_08BDAE2C> self)) {
    self->method_table = methods_08CC5690;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08BDAEDCu, Class_08CC5690_destroy_and_free, Void, (Game &game, Ptr<Object_08BDAE2C> self)) {
    self->method_table = methods_08CC5690;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDAF10u, func_08BDAF10, Void, (Game &game, Ptr<Object_08BDAE2C> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08BDAF74u, Class_08CC56C0_construct, Void, (Game &game, Ptr<u32> self, u32 value)) {
    GT_FRAME(0x10u);
    Class_08CD9360_construct_2(game, pointer_cast<Object_08B1E0C0>(self), value);
    *self = methods_08CC56C0;
}

GT_FUNCTION(0x08BDAFA4u, func_08BDAFA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56C0;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

// Calls Class_08CC56C0_construct on the start of `object`, then stores the low byte of `value` at 0x10 and the vtable D_08CC56A8 at 0.
GT_FUNCTION(0x08BDAFB4u, Class_08CC56A8_construct, Void, (Game &game, Ptr<Object_08BDAFB4> object, u32 source, u32 value)) {
    const u32 extended = static_cast<u32>(static_cast<s32>(static_cast<s8>(value & 0xFFu)));
    GT_FRAME(0x10u);
    Class_08CC56C0_construct(game, address_of(object->method_table), source);
    object->extended_flag = static_cast<u8>(extended);
    object->method_table = methods_08CC56A8;
}

GT_FUNCTION(0x08BDAFF4u, Class_08CC5690_create_object_from_source, Word, (Game &game, Ptr<Object_08BDAE2C> self)) {
    GT_FRAME(0x10u);
    {
        const u32 source = self->source;
        const Ptr<Object_08BDAFB4> object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CC56A8_construct(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08BDB03Cu, Class_08CC56C0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56C0;
    return func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
}

GT_FUNCTION(0x08BDB04Cu, Class_08CC56C0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56C0;
    {
        GT_FRAME(0x10u);
        func_08B1E0EC(game, pointer_cast<Object_08B1E0C0>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB080u, Class_08CC56A8_destroy, Word, (Game &game, Ptr<Object_08BDAFB4> self)) {
    self->method_table = methods_08CC56A8;
    return func_08BDAFA4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BDB090u, Class_08CC56A8_destroy_and_free, Void, (Game &game, Ptr<Object_08BDAFB4> self)) {
    self->method_table = methods_08CC56A8;
    {
        GT_FRAME(0x10u);
        func_08BDAFA4(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB0CCu, func_08BDB0CC, Void, (Game &game, Ptr<Object_08BDAFB4> self, u32 value)) {
    self->extended_flag = value;
}

GT_FUNCTION(0x08BDB0D4u, func_08BDB0D4, Void, (Game &)) {
}

GT_FUNCTION(0x08BDB1CCu, Class_08CC5798_call_child_virtual, Word, (Game &game, Ptr<Object_08BDB1CC> self)) {
    const Ptr<Object_08BDB1CC_result> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BDB1CC_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BDB1F0u, Class_08CC5780_call_child_virtual, Word, (Game &game, Ptr<Object_08BDB1F0> self)) {
    const Ptr<Object_08BDB1F0_result> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BDB1F0_table> table = child->method_table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BDB214u, Class_08CC5750_call_child_virtual, Word, (Game &game, Ptr<Object_08BDB214> self)) {
    const Ptr<Object_08AF219C> child = self->child;
    if (child == 0u) return child;
    const Ptr<Object_08BDB214_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {child}).v0;
}

GT_FUNCTION(0x08BDB238u, Class_08CC5768_call_child_virtual, Word, (Game &game, Ptr<Object_08BDB238> self)) {
    const Ptr<Object_08AF22A4> child = self->child;
    if (child == 0u) return child;
    const Ptr<Object_08BDB238_table> table = child->method_table;
    const u32 method = table->method;
    low_word_before(game, table);
    return call_address(game, method, {child}).v0;
}

GT_FUNCTION(0x08BDB25Cu, Class_08CC5738_call_child_virtual, Word, (Game &game, Ptr<Object_08BDB25C> self)) {
    const Ptr<Object_08BDB25C_result> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08BDB25C_table> table = child->table;
        const u32 method = table->method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

GT_FUNCTION(0x08BDB280u, func_08BDB280, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56F0;
    return methods_08CC56F0;
}

GT_FUNCTION(0x08BDB290u, func_08BDB290, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC56F0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB2A0u, func_08BDB2A0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5720;
    return methods_08CC5720;
}

GT_FUNCTION(0x08BDB2B0u, func_08BDB2B0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5720;
    operator_delete(game, self);
}

// copy_counted_pointer(to, from): to = from (two words); the second is a counted object whose count (+4) is incremented; v0 = that word, or 1 after the
// increment. Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null counted object (nothing
// incremented, v0 = 0).
GT_FUNCTION(0x08BDB2C0u, copy_counted_pointer, Void, (Game &game, Ptr<Object_08BDB2C0> to, Ptr<Object_08BDB2C0_1> from)) {
    to->f0 = from->f0;
    const Ptr<Object_08BDB2C0_counted> counted = from->counted;
    to->f4 = counted;
    if (counted == 0u) return;
    counted->reference_count += 1u;
}

// Class_08CD70E0_construct(this, a, b): vtable 0x08CD70E0, +4 and its +4, +8 cleared, the bytes +0x14 and +0x15 = a, b.
GT_FUNCTION(0x08BDB2F4u, Class_08CD70E0_construct, Void, (Game &game, Ptr<Object_08AF23FC> self, u32 value, u32 a2)) {
    self->fC = 0u;
    self->f8 = 0u;
    self->f4 = 0u;
    self->method_table = methods_08CD70E0;
    self->f14 = static_cast<u8>(value);
    self->f15 = static_cast<u8>(a2);
}

GT_FUNCTION(0x08BDB31Cu, func_08BDB31C, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BDB32Cu, func_08BDB32C, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB3A0u, func_08BDB3A0, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BDB3B0u, func_08BDB3B0, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB424u, func_08BDB424, Word, (Game &game, Ptr<Object_08BDB238> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BDB434u, func_08BDB434, Void, (Game &game, Ptr<Object_08BDB238> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB444u, func_08BDB444, Word, (Game &game, Ptr<Object_08BDB214> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BDB454u, func_08BDB454, Void, (Game &game, Ptr<Object_08BDB214> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB464u, func_08BDB464, Word, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08BDB474u, func_08BDB474, Void, (Game &game, Ptr<Object_08B8E338> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDB4E8u, func_08BDB4E8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC57B0;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BDB4F8u, Class_08CC57B0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC57B0;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

// Sifts the hole at `index` down the heap of `count` 8-byte entries in `table`: of the two children the one with the larger word at +4 (signed; on a tie
// the one with the smaller word at +0, unsigned) moves into the hole, and the walk continues. When the hole ends where count == 2 * hole + 2 the last
// entry moves up and the hole becomes count - 1. It ends in the call of push_heap_int64 with the hole and the original index.
GT_FUNCTION(0x08BDB668u, adjust_heap_int64, Void, (Game &game, Ptr<Object_08BDB598> table, u32 index, s32 count, u32 spare, u32 low, u32 high)) {
    u32 hole = index;
    u32 child = index * 2u + 2u;  // the second of the two children
    if (static_cast<s32>(child) < count) {
        for (;;) {
            const Ptr<Object_08BDB598> slot = table + (child << 3);
            const u32 first_key = word(game, slot - 4u);
            const u32 second_key = slot->second_key;
            if (static_cast<s32>(second_key) < static_cast<s32>(first_key)) {
                --child;
            } else if (first_key == second_key && slot->f0 < word(game, slot - 8u)) {
                --child;
            }
            const Ptr<Object_08BDB598> chosen = table + (child << 3);
            const u32 value = chosen->f0;
            table[hole].f0 = value;
            table[hole].second_key = chosen->second_key;
            hole = child;
            const u32 next_child = child * 2u + 2u;
            if (static_cast<s32>(next_child) >= count) break;
            child = next_child;
        }
    }
    const u32 past_children = hole * 2u + 2u;
    if (count == static_cast<s32>(past_children)) {
        const Ptr<Object_08BDB598> end = table + (static_cast<u32>(count) << 3);
        table[hole].f0 = word(game, end - 8u);
        table[hole].second_key = word(game, end - 4u);
        hole = static_cast<u32>(count - 1);
    }
    push_heap_int64(game, table, hole, index, spare, low, high);
}

// 0x08BDB7D4: the partition step of a quicksort over 8-byte records (key at +4, value at +0) with the pivot
// (key a2, value a3): advance a0 while its record sorts before the pivot (key, then value), pull a1 back one record
// while the pivot sorts before that record, swap the two records and repeat until a0 >= a1; v0 = a0.
GT_FUNCTION(0x08BDB7D4u, partition_records_by_pivot, Word, (Game &game, Ptr<Object_08BDB7D4> first, u32 last, u32 pivot_value, u32 pivot_key)) {
    for (;;) {
        u32 first_key = 0u;
        u32 first_value = 0u;
        for (;;) {
            first_key = first->f4;
            first_value = first->f0;
            if (static_cast<s32>(first_key) < static_cast<s32>(pivot_key)) {
                ++first;
                continue;
            }
            if (first_key == pivot_key && first_value < pivot_value) {
                ++first;
                continue;
            }
            last -= 8u;
            break;
        }
        u32 last_key = 0u;
        u32 last_value = 0u;
        for (;;) {
            last_key = Ptr<Object_08BDB740_1>(last)->high;
            last_value = Ptr<Object_08BDB740_1>(last)->low;
            if (static_cast<s32>(pivot_key) < static_cast<s32>(last_key)) {
                last -= 8u;
                continue;
            }
            if (pivot_key == last_key && pivot_value < last_value) {
                last -= 8u;
                continue;
            }
            break;
        }
        if (first >= last) break;
        first->f0 = last_value;
        first->f4 = last_key;
        ++first;
        Ptr<Object_08BDB740_1>(last)->low = first_value;
        Ptr<Object_08BDB740_1>(last)->high = first_key;
    }
    return first;
}

// introsort_by_int64_key(first = a0, last = a1, depth = a2): the same introsort loop for 8-byte elements keyed by a 64-bit value (low word at +0 unsigned, high word at +4 signed): fewer than 0x88 bytes: return 1; depth zero or iteration count == depth: the tail jump partial_sort_int64(first, last, last) (v0 = 0); the pivot (median of the first, middle and last by key) goes by value (low, high) to partition_records_by_pivot(first, last, low, high), whose answer s0 bounds the next round; introsort_by_int64_key(s0, last, depth - 1) sorts the upper part. v0 = 1 when the next round is small.
// Branches the routes do not take (checked against the asm by hand): the whole loop: every compared case was under 0x88 bytes, so the pivot choice, the split calls, the recursion and both tail jumps were read from the asm only.
GT_FUNCTION(0x08BDBB44u, introsort_by_int64_key, Void, (Game &game, Ptr<Object_08BDB740> first, Ptr<Object_08BDB740_1> last, u32 limit)) {
    GT_FRAME(0x20u);
    u32 bytes = last - first;
    if (signed_of(bytes) < 0x88) {
        return;
    }
    u32 depth = limit;
    u32 iteration = 0u;
    if (limit == 0u) { partial_sort_int64(game, first, last, last); return; }
    const auto less = [&](Ptr<Object_08BDB740> a, Ptr<Object_08BDB740> b) {
        const s32 a_high = signed_of(a->high), b_high = signed_of(b->high);
        return a_high < b_high || (a_high == b_high && a->low < b->low);
    };
    while (true) {
        const s32 count = signed_of(bytes) >> 3;
        const u32 half = static_cast<u32>(signed_of(static_cast<u32>(count) + (static_cast<u32>(count) >> 31)) >> 1);
        const Ptr<Object_08BDB740> middle = first + (half << 3);
        const Ptr<Object_08BDB740> end = last - 8u;
        --depth;
        u32 pivot;
        if (less(first, middle)) {
            if (less(middle, end)) pivot = middle;
            else if (less(first, end)) pivot = end;
            else pivot = first;
        } else {
            if (less(first, end)) pivot = first;
            else if (less(middle, end)) pivot = end;
            else pivot = middle;
        }
        const u32 pivot_low = Ptr<Object_08BDB740>(pivot)->low;
        const u32 pivot_high = Ptr<Object_08BDB740>(pivot)->high;
        const Ptr<Object_08BDB740_1> split = partition_records_by_pivot(game, pointer_cast<Object_08BDB7D4>(first), last, pivot_low, pivot_high);
        introsort_by_int64_key(game, pointer_cast<Object_08BDB740>(split), last, depth);
        bytes = split - first;
        last = split;
        ++iteration;
        const bool small = signed_of(bytes) < 0x88;
        if (small) return;
        if (iteration == limit) { partial_sort_int64(game, first, last, last); return; }
    }
}

GT_FUNCTION(0x08BDBD10u, func_08BDBD10, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC57E0;
    return methods_08CC57E0;
}

GT_FUNCTION(0x08BDBD20u, func_08BDBD20, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC57E0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDBDECu, func_08BDBDEC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC57E0;
    return methods_08CC57E0;
}

GT_FUNCTION(0x08BDBDFCu, func_08BDBDFC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC57E0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDBE0Cu, func_08BDBE0C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5828;
    return methods_08CC5828;
}

GT_FUNCTION(0x08BDBE1Cu, func_08BDBE1C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5828;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDBEA4u, func_08BDBEA4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5828;
    return methods_08CC5828;
}

GT_FUNCTION(0x08BDBEB4u, func_08BDBEB4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC5828;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDBF08u, func_08BDBF08, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BDBF18u, func_08BDBF18, Void, (Game &)) {
}

GT_FUNCTION(0x08BDBF20u, func_08BDBF20, Void, (Game &)) {
}

GT_FUNCTION(0x08BDBF28u, func_08BDBF28, Void, (Game &)) {
}

GT_FUNCTION(0x08BDBF30u, func_08BDBF30, Void, (Game &)) {
}

GT_FUNCTION(0x08BDBF38u, func_08BDBF38, Void, (Game &)) {
}

GT_FUNCTION(0x08BDBF40u, func_08BDBF40, Word, (Game &game)) {
    return get_static_zero_flag_instance(game);
}

GT_FUNCTION(0x08BDBF48u, func_08BDBF48, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BDBF58u, func_08BDBF58, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BDBF68u, Class_08CC5870_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, self);
    }
    operator_delete(game, self);
}

} // namespace gt::game
