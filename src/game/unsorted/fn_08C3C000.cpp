// Functions from 08C3C000 on, in address order.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C3C040u, func_08C3C040, Void, (Game &game, Ptr<Object_0886B5A4> self, u32 value)) {
    func_08B1FD24(game, self, value);
}

GT_FUNCTION(0x08C3C048u, func_08C3C048, Void, (Game &game, Ptr<Object_0886B5A4> self, Ptr<Object_08AB94E4> value)) {
    func_08B1FD24(game, self, pointer_cast<Object_08B1FD24_1>(value));
}

GT_FUNCTION(0x08C3C050u, Class_08CD5F98_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    *self = methods_08CD5F98;
}

GT_FUNCTION(0x08C3C080u, Class_08CD5FA8_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9488_construct(game, pointer_cast<Object_08B1F810>(self));
    *self = methods_08CD5FA8;
    return methods_08CD5FA8;
}

GT_FUNCTION(0x08C3C0B0u, Class_08CD5FA8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5FA8;
    return destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
}

GT_FUNCTION(0x08C3C0C0u, Class_08CD5F98_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5F98;
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08C3C0D0u, Class_08CD5FA8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5FA8;
    {
        GT_FRAME(0x10u);
        destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C104u, Class_08CD5F98_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5F98;
    {
        GT_FRAME(0x10u);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C138u, func_08C3C138, Void, (Game &game, Ptr<Object_0886B5A4> self, Ptr<Object_08AB9E30> value)) {
    func_08B1FD24(game, self, pointer_cast<Object_08B1FD24_1>(value));
}

GT_FUNCTION(0x08C3C140u, Class_08CD6008_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    *self = methods_08CD6008;
    return methods_08CD6008;
}

GT_FUNCTION(0x08C3C170u, Class_08CD6008_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6008;
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08C3C180u, Class_08CD6008_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6008;
    {
        GT_FRAME(0x10u);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C1B4u, Class_08CD60A8_construct, Void, (Game &game, Ptr<Object_08C3C1B4> self)) {
    GT_FRAME(0x10u);
    Class_08CDA6F0_construct(game, address_of(self->method_table));
    self->method_table = methods_08CD60A8;
}

GT_FUNCTION(0x08C3C1E4u, func_08C3C1E4, Word, (Game &game, Ptr<Object_08C1A28C> self)) {
    self->method_table = methods_08CD1DB8;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C3C230u, Class_08CD6090_construct, Void, (Game &game, Ptr<Object_08C3C230> self, u32 key, u32 extra)) {
    GT_FRAME(0x10u);
    (void)Class_08CD1DB8_construct_2(game, pointer_cast<Object_08C1A28C>(self), key, 1u);
    self->extra = extra;
    self->method_table = methods_08CD6090;
}

GT_FUNCTION(0x08C3C274u, Class_08CD60A8_destroy, Word, (Game &game, Ptr<Object_08C3C1B4> self)) {
    self->method_table = methods_08CD60A8;
    return func_08B2B70C(game, pointer_cast<Object_08AD68C8>(self));
}

GT_FUNCTION(0x08C3C284u, Class_08CD6090_destroy, Word, (Game &game, Ptr<Object_08C3C230> self)) {
    self->method_table = methods_08CD6090;
    return func_08C3C1E4(game, pointer_cast<Object_08C1A28C>(self));
}

GT_FUNCTION(0x08C3C294u, Class_08CD60A8_destroy_and_free, Void, (Game &game, Ptr<Object_08C3C1B4> self)) {
    self->method_table = methods_08CD60A8;
    {
        GT_FRAME(0x10u);
        func_08B2B70C(game, pointer_cast<Object_08AD68C8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C2C8u, Class_08CD6090_destroy_and_free, Void, (Game &game, Ptr<Object_08C3C230> self)) {
    self->method_table = methods_08CD6090;
    {
        GT_FRAME(0x10u);
        func_08C3C1E4(game, pointer_cast<Object_08C1A28C>(self));
    }
    operator_delete(game, self);
}

// func_XXXXXXXX (alloc then call): see alloc_then_call.
GT_FUNCTION(0x08C3C2FCu, Class_08CD6090_clone, Word, (Game &game, Ptr<Object_08C3C230> self)) {
    GT_FRAME(0x10u);
    const u32 second = self->fC;
    const u32 block = static_cast<u32>(operator_new(game, 0x14u));
    (void)Class_08CB6AF8_construct(game, block, second, self->extra);
    return block;
}

GT_FUNCTION(0x08C3C350u, Class_08CD60A8_init_free_list, Void, (Game &game, Ptr<Object_08C3C1B4> self)) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 start = self->base_address;
    const u32 size = self->entry_size;
    const u32 length = self->area_size;
    Ptr<Object_08C3C350_after> block = (start + 0x7F) & ~0x7Fu;
    const u32 stride = (size + 0x7F) & ~0x7Fu;
    const u32 end = start + length;
    Ptr<Object_08C3C350_after> next = stride + block;
    self->f14 = 0;
    self->f18 = 0;
    Ptr<Object_08C3C350_after> head = 0;
    if (!(end < next)) {
        Ptr<Object_08C3C350_after> previous = 0;
        for (;;) {
            block->previous = previous;
            const Ptr<Object_08C3C350_after> after = stride + next;
            const u32 count = self->f18 + 1;
            previous = block;
            self->f18 = count;
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    self->free_list_head = head;
}

// Index of the element (size rounded up to 128) that starts at address a1, or -1.
GT_FUNCTION(0x08C3C418u, Class_08CD60A8_get_block_index, Word, (Game &game, Ptr<Object_08C3C1B4> self, u32 address)) {
    const u32 base = self->base_address;
    const u32 first = (base + 0x7Fu) & ~0x7Fu;
    if (address < first || !(address < base + self->area_size)) {
        if (!(address < first)) ;
        return 0xFFFFFFFFu;
    }
    const u32 offset = address - first;
    const u32 stride = (self->entry_size + 0x7Fu) & ~0x7Fu;
    const u32 quotient = stride == 0u ? 0xFFFFFFFFu : offset / stride;
    const u32 remainder = stride == 0u ? offset : offset % stride;
    return remainder == 0u ? quotient : 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C3C46Cu, Class_08CD6360_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6360;
    return destroy_base_for_class_08(game, pointer_cast<Object_08B2477C>(self));
}

GT_FUNCTION(0x08C3C47Cu, Class_08CD6360_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9610_construct(game, pointer_cast<Object_08B2477C>(self));
    *self = methods_08CD6360;
}

GT_FUNCTION(0x08C3C4ACu, Class_08CD6360_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6360;
    {
        GT_FRAME(0x10u);
        destroy_base_for_class_08(game, pointer_cast<Object_08B2477C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C518u, Class_08CD6350_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6350;
    return func_08B24A0C(game, self);
}

GT_FUNCTION(0x08C3C528u, Class_08CD6350_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6350;
    {
        GT_FRAME(0x10u);
        func_08B24A0C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C55Cu, func_08C3C55C, Word, (Game &game, Ptr<Object_08C3C55C> self)) {
    self->method_table = methods_08CD63D8;
    return methods_08CD63D8;
}

GT_FUNCTION(0x08C3C56Cu, func_08C3C56C, Void, (Game &game, Ptr<Object_08C3C55C> self)) {
    self->method_table = methods_08CD63D8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C57Cu, func_08C3C57C, Void, (Game &game, Ptr<Object_08869CCC_1> self, float value)) {
    self->f8 = value;
}

// Stores value into slot `index` (below 4) of the word array at +0xC.
GT_FUNCTION(0x08C3C584u, Class_08CD6390_set_slot, Word, (Game &game, Ptr<Object_08869CCC_1> self, u32 index, u32 value)) {
    const u32 entry = index * 4u + self;
    if (index < 4u) self->slots[index] = value;
    return entry;
}

GT_FUNCTION(0x08C3C5A0u, func_08C3C5A0, Float, (Game &game, Ptr<Object_08869CCC_1> self)) {
    return self->f8;
}

// get_child with other constants:
GT_FUNCTION(0x08C3C5A8u, Class_08CD6390_get_slot, Word, (Game &game, Ptr<Object_08869CCC_1> self, u32 index)) {
    return index < 4u ? u32(self->slots[index]) : 0u;
}

GT_FUNCTION(0x08C3C5C8u, func_08C3C5C8, Void, (Game &game, Ptr<Object_08869CCC_1> self, u32 value)) {
    self->f4 = value;
}

GT_FUNCTION(0x08C3C5D0u, func_08C3C5D0, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    return self->f4;
}

GT_FUNCTION(0x08C3C5D8u, func_08C3C5D8, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    return self->f4;
}

GT_FUNCTION(0x08C3C5E0u, Class_08CD64A8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD64A8;
    return destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
}

GT_FUNCTION(0x08C3C5F0u, Class_08CD64A8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD64A8;
    {
        GT_FRAME(0x10u);
        destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C624u, Class_08CD64A8_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9488_construct(game, pointer_cast<Object_08B1F810>(self));
    *self = methods_08CD64A8;
}

GT_FUNCTION(0x08C3C654u, func_08C3C654, Void, (Game &game, Ptr<Object_0886B5A4> self, u32 value)) {
    func_08B1FD24(game, self, value);
}

// Constructor: base class, then the handler at +0x18.
GT_FUNCTION(0x08C3C65Cu, Class_08CD64E8_construct, Word, (Game &game, Ptr<Object_08C3C65C> self)) {
    GT_FRAME(0x10u);
    Class_08CD7B68_construct(game, pointer_cast<Object_08B0C23C>(self));
    self->f18 = 0x08AC0290u;
    self->f1C = 0u;
    return 0x08AC0290u;
}

GT_FUNCTION(0x08C3C690u, Class_08CD64E8_destroy, Word, (Game &game, Ptr<Object_08C3C65C> self)) {
    self->method_table = methods_08CD64E8;
    return func_08B0C23C(game, pointer_cast<Object_08B0C23C>(self));
}

GT_FUNCTION(0x08C3C6A0u, Class_08CD64E8_destroy_and_free, Void, (Game &game, Ptr<Object_08C3C65C> self)) {
    self->method_table = methods_08CD64E8;
    {
        GT_FRAME(0x10u);
        func_08B0C23C(game, pointer_cast<Object_08B0C23C>(self));
    }
    operator_delete(game, self);
}

// Installs the vtables at +0 and +0xF8, constructs the member at +0xF8, then tail-calls the base destructor with self.
GT_FUNCTION(0x08C3C740u, Class_08CD64B8_destroy, Void, (Game &game, Ptr<Object_08AC0248_1> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08B0E358_table>(methods_08CD64B8);
        self->child_list.method_table = methods_08CD64E8;
        func_08B0C23C(game, self + 0xF8u);
    }
    func_08B0DDDC(game, pointer_cast<u32>(self));
}

// Class_08CD64B8_destroy_and_free(object): object[0] = D_08CD64B8, object[0x3E] = D_08CD64E8, func_08B0C23C(object + 0xF8), func_08B0DDDC(object) and the tail call operator_delete(object).
GT_FUNCTION(0x08C3C784u, Class_08CD64B8_destroy_and_free, Void, (Game &game, Ptr<Object_08AC0248_1> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = pointer_cast<Object_08B0E358_table>(methods_08CD64B8);
        object->child_list.method_table = methods_08CD64E8;
        func_08B0C23C(game, object + 0xF8u);
        func_08B0DDDC(game, pointer_cast<u32>(object));
    }
    operator_delete(game, object);
}

GT_FUNCTION(0x08C3C7D0u, Class_08CD6578_destroy, Word, (Game &game, Ptr<Object_08AC1FE0> self)) {
    self->method_table = methods_08CD6578;
    return methods_08CD6578;
}

GT_FUNCTION(0x08C3C7E0u, Class_08CD6578_destroy_and_free, Void, (Game &game, Ptr<Object_08AC1FE0> self)) {
    self->method_table = methods_08CD6578;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3C7F0u, func_08C3C7F0, Void, (Game &, Ptr<Object_08C3C7F0> cursor, Ptr<Object_08C3C7F0_1> last)) {
    while (cursor != last) ++cursor;
}

// Same record copy as 0x08C1FC50 (12-byte records, destination in a2); v0 is the destination's end.
GT_FUNCTION(0x08C3C800u, copy_twelve_byte_record_range, Word, (Game &game, Ptr<Object_08C3C7F0> source, u32 end, Ptr<Object_08C3C7F0> destination)) {
    if (source != end) {
        do {
            const Ptr<Object_08C3C7F0> next = source + 0xCu;
            if (destination != 0u) {
                const u32 word_at_8 = source->records[0u].f8;
                const u32 word_at_0 = source->records[0u].f0;
                const u32 word_at_4 = source->records[0u].f4;
                destination->records[0u].f8 = word_at_8;
                destination->records[0u].f0 = word_at_0;
                destination->records[0u].f4 = word_at_4;
            }
            source = next;
            ++destination;
        } while (source != end);
    }
    return destination;
}

GT_FUNCTION(0x08C3C840u, func_08C3C840, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0xCu;
}

// Calls the virtual slot +0 of *(word at +0xC) when that word is non-null; v0 is the call's answer.
GT_FUNCTION(0x08C3C850u, Class_08CD65C0_call_child_first_method, Void, (Game &game, Ptr<Object_08C3C850> self)) {
    const Ptr<Object_0887D38C> object = self->child;
    if (object != 0u) {
        const Ptr<Object_08C3C850_vtable> vtable = object->method_table;
        const u32 fn = vtable->first_method;
        call_address(game, fn, {object});
    }
}

GT_FUNCTION(0x08C3C874u, Class_08CD65D8_call_child_second_method, Word, (Game &game, Ptr<Object_08C3C874> self)) {
    const Ptr<Object_0887D38C> child = self->child;
    if (child == 0u) return child;
    {
        const Ptr<Object_08C3C850_vtable> table = child->method_table;
        const u32 method = table->second_method;
        low_word_before(game, table);
        return call_address(game, method, {child}).v0;
    }
}

// Inserts a copy of the 0x0C-byte element at value before position in the vector self (begin/end/capacity at
// +0/+4/+8), moving the tail right when there is room and reallocating to twice the element count when full.
GT_FUNCTION(0x08C3C898u, insert_record_at_2, Void, (Game &game, Ptr<Object_08C3C898> self, Ptr<Object_08C3C7F0> position, Ptr<Object_08C3C898_2> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    const s32 magic = static_cast<s32>(0xAAAAAAABu);
    Ptr<Object_08C3C7F0_1> end = self->end;

    if (end != self->capacity) {
        if (end != 0u) {
            const Ptr<Object_08C3C898_last> last = end - 0xCu;
            end->f8 = last->f8;
            end->f0 = last->f0;
            end->f4 = last->f4;
            end = self->end;
        }
        u32 destination = end - 0xCu;
        const s32 shifted = static_cast<s32>(destination - position) >> 2;
        const s32 shift = static_cast<s32>(
            static_cast<u32>(static_cast<std::int64_t>(shifted) * static_cast<std::int64_t>(magic)));
        self->end = end + 0xCu;
        const u32 value_first = value->first_string;
        local_C = value->record;
        local_4 = value_first;
        local_8 = value->second_string;
        for (s32 moved = 0; moved < shift; ++moved) {
            destination -= 0xCu;
            for (u32 i = 0; i < 0xCu; i += 4u) put(game, destination + 0xCu + i, word(game, destination + i));
        }
        position->records[0u].f4 = local_8;
        position->records[0u].f0 = local_4;
        position->records[0u].f8 = local_C;
        return;
    }

    const Ptr<Object_08C3C7F0> begin = self->begin;
    const s32 difference = static_cast<s32>(end - begin) >> 2;
    const u32 count = static_cast<u32>(
        static_cast<std::int64_t>(difference) * static_cast<std::int64_t>(magic));
    if (count == 0x15555555u) throw_length_error(game, text_08CB46E0);
    u32 new_capacity = 1u;
    u32 bytes = (new_capacity << 4) - (new_capacity << 2);
    bool allocate = true;
    if (count != 0u) {
        new_capacity = count << 1;
        if (new_capacity < count) {
            bytes = 0xFFFFFFFCu;
        } else if (new_capacity == 0u) {
            allocate = false;
        } else {
            bytes = (new_capacity << 4) - (new_capacity << 2);
        }
    }
    Ptr<Object_08C3C7F0> buffer = 0u;
    if (allocate) buffer = static_cast<u32>(gt_libc_malloc(game, bytes));
    const Ptr<Object_08C3C898_slot> slot = copy_twelve_byte_record_range(game, self->begin, position, buffer);
    if (slot != 0u) {
        slot->f8 = value->record;
        slot->f0 = value->first_string;
        slot->f4 = value->second_string;
    }
    const Ptr<Object_08C3C7F0_1> new_end = copy_twelve_byte_record_range(game, position, self->end, address_of(slot->fC));
    func_08C3C7F0(game, self->begin, self->end);
    const Ptr<Object_08C3C7F0> old = self->begin;
    if (old != 0u) gt_libc_free(game, old);
    self->capacity = buffer + bytes;
    self->end = new_end;
    self->begin = buffer;
}

GT_FUNCTION(0x08C3CA9Cu, func_08C3CA9C, Word, (Game &game, Ptr<Object_08C3C874> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08C3CAACu, func_08C3CAAC, Void, (Game &game, Ptr<Object_08C3C874> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CABCu, func_08C3CABC, Word, (Game &game, Ptr<Object_08C3C850> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08C3CACCu, func_08C3CACC, Void, (Game &game, Ptr<Object_08C3C850> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CADCu, Class_08CD6628_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6628;
    return methods_08CD6628;
}

GT_FUNCTION(0x08C3CAECu, Class_08CD6628_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6628;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CAFCu, func_08C3CAFC, Word, (Game &game, Ptr<Object_08C3CAFC> self)) {
    return self->f24;
}

GT_FUNCTION(0x08C3CB04u, func_08C3CB04, Void, (Game &game, Ptr<Object_08C3CB04> self, u32 value)) {
    self->f24 = value;
}

GT_FUNCTION(0x08C3CB0Cu, func_08C3CB0C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6678;
    return methods_08CD6678;
}

GT_FUNCTION(0x08C3CB1Cu, func_08C3CB1C, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6678;
    operator_delete(game, self);
}

// Deletes a1: its two members, then the memory.
GT_FUNCTION(0x08C3CB2Cu, Class_08CD6660_delete_with_members, Void, (Game &game, Ptr<u32>, u32 self)) {
    {
        GT_FRAME(0x10u);
        if (self == 0u) return;
        LightMutex_delete_mutex(game, self + 0xB68u);
        func_08AC2D08(game, self + 0x9DCu);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CC00u, func_08C3CC00, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6678;
    return methods_08CD6678;
}

GT_FUNCTION(0x08C3CC10u, func_08C3CC10, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6678;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CC20u, Class_08CD6718_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6718;
    return methods_08CD6718;
}

GT_FUNCTION(0x08C3CC30u, Class_08CD6718_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6718;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CC40u, func_08C3CC40, DoubleWord, (Game &game, Ptr<Object_08AC43FC> self)) {
    return pair(self->stream.archive_data.file_request.method_table, self->stream.archive_data.file_request.f4);
}

GT_FUNCTION(0x08C3CC4Cu, func_08C3CC4C, Word, (Game &game, Ptr<Object_08AC43FC> self)) {
    return self->stream.stream;
}

GT_FUNCTION(0x08C3CC54u, Class_08CD6708_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6708;
    return func_08B24A0C(game, self);
}

GT_FUNCTION(0x08C3CC9Cu, Class_08CD6708_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6708;
    {
        GT_FRAME(0x10u);
        func_08B24A0C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CCD0u, Class_08CD6790_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6790;
    return func_08B24A0C(game, self);
}

GT_FUNCTION(0x08C3CD18u, Class_08CD6790_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6790;
    {
        GT_FRAME(0x10u);
        func_08B24A0C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CD4Cu, Class_08CD6870_construct, Void, (Game &game, Ptr<Object_08C3CD4C> self)) {
    GT_FRAME(0x10u);
    Class_08CDA6F0_construct(game, address_of(self->method_table));
    self->method_table = methods_08CD6870;
}

GT_FUNCTION(0x08C3CD7Cu, Class_08CD6870_destroy, Word, (Game &game, Ptr<Object_08C3CD4C> self)) {
    self->method_table = methods_08CD6870;
    return func_08B2B70C(game, pointer_cast<Object_08AD68C8>(self));
}

GT_FUNCTION(0x08C3CD8Cu, Class_08CD6870_destroy_and_free, Void, (Game &game, Ptr<Object_08C3CD4C> self)) {
    self->method_table = methods_08CD6870;
    {
        GT_FRAME(0x10u);
        func_08B2B70C(game, pointer_cast<Object_08AD68C8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CDC0u, Class_08CD6870_init_free_list, Void, (Game &game, Ptr<Object_08C3CD4C> self)) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 start = self->base_address;
    const u32 size = self->entry_size;
    const u32 length = self->area_size;
    Ptr<Object_08C3CDC0_after> block = (start + 0xF) & ~0xFu;
    const u32 stride = (size + 0xF) & ~0xFu;
    const u32 end = start + length;
    Ptr<Object_08C3CDC0_after> next = stride + block;
    self->f14 = 0;
    self->f18 = 0;
    Ptr<Object_08C3CDC0_after> head = 0;
    if (!(end < next)) {
        Ptr<Object_08C3CDC0_after> previous = 0;
        for (;;) {
            block->previous = previous;
            const Ptr<Object_08C3CDC0_after> after = stride + next;
            const u32 count = self->f18 + 1;
            previous = block;
            self->f18 = count;
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    self->free_list_head = head;
}

// Address of element a1 (size rounded up to 16) if it lies inside the block, else 0.
GT_FUNCTION(0x08C3CE38u, Class_08CD6870_get_block_address, Word, (Game &game, Ptr<Object_08C3CD4C> self, s32 index)) {
    if (index < 0) {
        return 0u;
    }
    const u32 base = self->base_address;
    const u32 stride = self->entry_size;
    const u32 size = self->area_size;
    const u32 address = ((base + 0xFu) & ~0xFu) + static_cast<u32>(index) * ((stride + 0xFu) & ~0xFu);
    return address < base + size ? address : 0u;
}

// Index of the element (size rounded up to 16) that starts at address a1, or -1.
GT_FUNCTION(0x08C3CE88u, Class_08CD6870_get_block_index, Word, (Game &game, Ptr<Object_08C3CD4C> self, u32 address)) {
    const u32 base = self->base_address;
    const u32 first = (base + 0xFu) & ~0xFu;
    if (address < first || !(address < base + self->area_size)) {
        if (!(address < first)) ;
        return 0xFFFFFFFFu;
    }
    const u32 offset = address - first;
    const u32 stride = (self->entry_size + 0xFu) & ~0xFu;
    const u32 quotient = stride == 0u ? 0xFFFFFFFFu : offset / stride;
    const u32 remainder = stride == 0u ? offset : offset % stride;
    return remainder == 0u ? quotient : 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C3CF04u, Class_08CD6918_construct, Void, (Game &game, Ptr<Object_08C3CF04> self, u32 value)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD9370_construct_2(game, pointer_cast<Object_08B1E11C>(self), value);
        self->method_table = methods_08CD6918;
        self->f14 = 0u;
    }
    apply_item_if_enabled(game, self);
}

GT_FUNCTION(0x08C3CF3Cu, Class_08CD6930_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    func_08B1FD44(game, pointer_cast<Object_08B1FD44>(self));
    *self = methods_08CD6930;
    return methods_08CD6930;
}

GT_FUNCTION(0x08C3CF94u, func_08C3CF94, Void, (Game &game, Ptr<u32> destination, u32 count, Ptr<Object_08C3CF6C_2> value)) {
    fill_words(game, destination, count, value);
}

GT_FUNCTION(0x08C3CF9Cu, Class_08CD6930_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6930;
    return func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
}

GT_FUNCTION(0x08C3CFACu, Class_08CD6918_destroy, Word, (Game &game, Ptr<Object_08C3CF04> self)) {
    self->method_table = methods_08CD6918;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C3CFBCu, Class_08CD6930_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6930;
    {
        GT_FRAME(0x10u);
        func_08B1FD74(game, pointer_cast<Object_08B1F928>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3CFF0u, Class_08CD6918_destroy_and_free, Void, (Game &game, Ptr<Object_08C3CF04> self)) {
    self->method_table = methods_08CD6918;
    {
        GT_FRAME(0x10u);
        func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D024u, func_08C3D024, Void, (Game &game, Ptr<Object_08C3CF04> self, u32 value)) {
    self->f14 = value;
}

GT_FUNCTION(0x08C3D02Cu, Class_08CD6918_create_from_member, Word, (Game &game, Ptr<Object_08C3CF04> self)) {
    GT_FRAME(0x10u);
    {
        const u32 source = self->source;
        const u32 object = static_cast<u32>(operator_new(game, 0x14u));
        Class_08CB6B58_construct(game, object, source, 0u);
        return object;
    }
}

GT_FUNCTION(0x08C3D09Cu, func_08C3D09C, Void, (Game &game, Ptr<u32> destination, u32 count, Ptr<Object_08C3D074_2> value)) {
    fill_words_2(game, destination, count, value);
}

// 0x08C3D12C (a0 = vector object {+0 begin, +4 end, +8 capacity end}, a1 = position, a2 = pointer to the value): an insert of one
// word. With room left: the last element moves up (when end is non-null), end += 4, the tail from `position` is moved up by
// 0x08B79BAC(end - bytes, position, bytes) and the value is stored at position. Without room: length_error 0x08B5ADDC(0x08CB4918)
// when the size is 0x3FFFFFFF elements, a new block of twice the elements (1 for an empty vector) from 0x08B62344, the head and
// tail copied with 0x08B79BAC around the new value, the old block released with 0x08B64654 and the three words updated.
GT_FUNCTION(0x08C3D12Cu, insert_single_word_into_vector, Void, (Game &game, Ptr<Object_08C3D0C8> self, Ptr<Object_08C3D0A4_1> position, Ptr<Object_08C3D12C_2> value_pointer)) {
    constexpr u32 kMaxElements = 0x3FFFFFFFu;
    GT_FRAME(0x20u);
    Ptr<Object_08C3D0A4_1> end = self->end;
    const u32 capacity_end = self->capacity;
    if (end != capacity_end) {
        if (end != 0u) {
            put(game, end, word(game, end - 4u));
            end = self->end;
        }
        self->end = end + 4u;
        const u32 bytes = (end - 4u - position) & ~3u;
        const Ptr<Object_08AD5358> value = value_pointer->f0;
        gt_libc_memmove(game, end - bytes, address_of(position->f0), bytes);
        put(game, position, value);
        return;
    }
    const u32 elements = static_cast<u32>(static_cast<s32>(end - self->begin) >> 2);
    if (elements == kMaxElements) {
        throw_length_error(game, text_08CB4918);
    }
    u32 capacity = 1u;
    if (elements != 0u) {
        capacity = elements << 1;
        if (capacity < elements) capacity = kMaxElements;
    }
    const u32 block_bytes = capacity << 2;
    if (kMaxElements < capacity) throw_bad_alloc(game);
    const Ptr<Object_08AC9CC8_begin> block = static_cast<u32>(operator_new(game, block_bytes));
    const Ptr<Object_08AC9CC8_begin> begin = self->begin;
    const u32 head_bytes = position - begin;
    Ptr<Object_08C3D12C_cursor> cursor = block + head_bytes;
    gt_libc_memmove(game, pointer_cast<u8>(block), pointer_cast<u8>(begin), head_bytes);
    if (cursor != 0u) cursor->f0[0u] = value_pointer->f0;
    const u32 tail_bytes = self->end - position;
    ++cursor;
    gt_libc_memmove(game, pointer_cast<u8>(cursor), address_of(position->f0), tail_bytes);
    const Ptr<Object_08AC9CC8_begin> old_block = self->begin;
    const Ptr<Object_08C3D0A4_1> new_end = cursor + tail_bytes;
    if (old_block != 0u) operator_delete(game, old_block);
    self->capacity = block + block_bytes;
    self->end = new_end;
    self->begin = block;
}

// insert_word_copies(self, position, count, value): the insertion of `count` copies of the word *value before `position` into a vector of words {begin, end, capacity}. Nothing happens for count == 0 (v0 untouched). With room (capacity - end >= count words) the value is copied to sp + 4 and, with tail = (end - position) >> 2 words behind `position`: count < tail moves the last `count` words up
// (gt_libc_memmove(end, end - 4 * count, 4 * count)), the overlap (end - 4 * count - position, low two bits cleared) up to end with gt_libc_memmove(end - bytes, position, bytes) and fills [position, position + 4 * count) with fill_word_range_3; otherwise func_08C3CF94(end, count - tail, &copy, sp + 1) fills past the end, the tail moves to end + 4 * (count - tail) and [position, end) is filled. The end moves in step.
// Without room: size = (end - begin) >> 2 (more than 0x3FFFFFFF - count calls throw_length_error(D_08CB4930)), n = size + max(size, count) (0x3FFFFFFF on overflow; above 0x3FFFFFFF throw_bad_alloc() runs), block = operator_new(4 * n), the head is copied, func_08C3D09C(block + head, count, value, sp) fills, the tail is copied behind it, the old block is freed with operator_delete and the vector becomes {block, last, block + 4 * n}; v0 = block + 4 * n.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (!(room < count)) {`; `if (count < tail) {`; `if (0x3FFFFFFFu - size < count) (void)call_set(rt, ctx, 0x08B5ADDCu, {0x08CB4930u});`; `const u32 larger = size < count ? count : size;`; `if (total < size) total = 0x3FFFFFFFu;`; `if (0x3FFFFFFFu < total) (void)call_set(rt, ctx, 0x08B5A9C8u, {});`; `if (old_block != 0u) (void)call_set(rt, ctx, 0x08B64654u, {old_block});`
GT_FUNCTION(0x08C3D298u, insert_word_copies, Void, (Game &game, Ptr<Object_08C3D0C8> self, Ptr<Object_08C3D0A4_1> position, u32 count, Ptr<Object_08C3D074_2> value)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_10, 0x10u);
    local_10 = count;  // the delay slot of the beqz
    if (count == 0u) return;
    const Ptr<Object_08C3D0A4_1> end = self->end;
    const u32 room = static_cast<u32>(signed_of(self->capacity - end) >> 2);
    if (!(room < count)) {
        GT_LOCAL(Object_08C3D0A4_2, copy, 4u);
        copy.f0 = value->f0;
        const u32 tail_bytes = end - position;
        const u32 tail = static_cast<u32>(signed_of(tail_bytes) >> 2);
        if (count < tail) {
            const u32 step = count << 2;
            gt_libc_memmove(game, address_of(end->f0), end - step, step);
            self->end = self->end + step;  // the delay slot of the jal
            const u32 overlap = (end - step - position) & ~3u;
            gt_libc_memmove(game, end - overlap, address_of(position->f0), overlap);
            fill_word_range_3(game, pointer_cast<u32>(position), position + step, &copy);
        } else {
            func_08C3CF94(game, pointer_cast<u32>(end), count - tail, pointer_cast<Object_08C3CF6C_2>(&copy));
            const Ptr<Object_08C3D0A4_1> grown = self->end + ((count - tail) << 2);
            self->end = grown;
            gt_libc_memmove(game, address_of(grown->f0), address_of(position->f0), tail_bytes);
            self->end = self->end + (tail << 2);
            fill_word_range_3(game, pointer_cast<u32>(position), end, &copy);
        }
        return;
    }
    const Ptr<Object_08AC9CC8_begin> begin = self->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    local_4 = size;
    if (0x3FFFFFFFu - size < count) (void)throw_length_error(game, text_08CB4930);
    const u32 larger = size < count ? count : size;
    u32 total = size + larger;
    if (total < size) total = 0x3FFFFFFFu;  // the movn on the overflow
    const u32 bytes = total << 2;
    if (0x3FFFFFFFu < total) (void)throw_bad_alloc(game);
    const Ptr<Object_08AC9CC8_begin> block = static_cast<u32>(operator_new(game, bytes));
    u32 head = position - self->begin;
    gt_libc_memmove(game, pointer_cast<u8>(block), pointer_cast<u8>(self->begin), head);
    Ptr<u8> cursor = block + head;
    func_08C3D09C(game, pointer_cast<u32>(cursor), local_10, value);
    const Ptr<Object_08C3D0A4_1> current_end = self->end;
    cursor += local_10 << 2;
    const u32 rest = current_end - position;
    gt_libc_memmove(game, cursor, address_of(position->f0), rest);
    const Ptr<Object_08AC9CC8_begin> old_block = self->begin;
    cursor += rest;  // the delay slot of the beqz
    if (old_block != 0u) (void)operator_delete(game, old_block);
    self->capacity = block + bytes;
    self->end = pointer_cast<Object_08C3D0A4_1>(cursor);
    self->begin = block;
}

GT_FUNCTION(0x08C3D4D8u, func_08C3D4D8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6958;
    return methods_08CD6958;
}

GT_FUNCTION(0x08C3D4E8u, func_08C3D4E8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6958;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D588u, func_08C3D588, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6958;
    return methods_08CD6958;
}

GT_FUNCTION(0x08C3D598u, func_08C3D598, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6958;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D5A8u, Class_08CD69C8_construct, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD6430_construct(game, self);
    *self = methods_08CD69C8;
}

GT_FUNCTION(0x08C3D5D8u, Class_08CD69D8_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD6440_construct(game, self);
    *self = methods_08CD69D8;
    return methods_08CD69D8;
}

GT_FUNCTION(0x08C3D608u, func_08C3D608, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A00;
    return methods_08CD6A00;
}

GT_FUNCTION(0x08C3D618u, func_08C3D618, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A00;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D628u, Class_08CD69D8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD69D8;
    return func_08AC0228(game, self);
}

GT_FUNCTION(0x08C3D638u, Class_08CD69C8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD69C8;
    return func_08ABF8D0(game, self);
}

GT_FUNCTION(0x08C3D648u, Class_08CD6970_destroy, Void, (Game &game, Ptr<Object_08ACB168> self)) {
    self->method_table = methods_08CD6970;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
}

GT_FUNCTION(0x08C3D680u, Class_08CD6970_destroy_and_delete, Void, (Game &game, Ptr<Object_08ACB168> self)) {
    self->method_table = methods_08CD6970;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
        func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D6E0u, Class_08CD69D8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD69D8;
    {
        GT_FRAME(0x10u);
        func_08AC0228(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D714u, Class_08CD69C8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD69C8;
    {
        GT_FRAME(0x10u);
        func_08ABF8D0(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D7C0u, func_08C3D7C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A00;
    return methods_08CD6A00;
}

GT_FUNCTION(0x08C3D7D0u, func_08C3D7D0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A00;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D7E0u, Class_08CD6A18_destroy, Void, (Game &game, Ptr<Object_08ACB73C> self)) {
    self->method_table = methods_08CD6A18;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
}

// ---- 0x08C3D818 ----
// vtable 0x08CD6A18 at +0; the member at +0xA8 is destroyed (0x08B28BE0 tail-jumps to 0x08B346B4), 0x08AC0194(this)
// runs, then 0x08B64654(this).
GT_FUNCTION(0x08C3D818u, Class_08CD6A18_destroy_and_delete, Void, (Game &game, Ptr<Object_08ACB73C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD6A18;
        func_08B28BE0(game);
        func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D858u, func_08C3D858, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A88;
    return methods_08CD6A88;
}

GT_FUNCTION(0x08C3D868u, func_08C3D868, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D910u, func_08C3D910, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A88;
    return methods_08CD6A88;
}

GT_FUNCTION(0x08C3D920u, func_08C3D920, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6A88;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D930u, func_08C3D930, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6B10;
    return methods_08CD6B10;
}

GT_FUNCTION(0x08C3D940u, func_08C3D940, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6B10;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3D950u, Class_08CD6AA0_destroy, Void, (Game &game, Ptr<Object_08ACC2BC> self)) {
    self->method_table = methods_08CD6AA0;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
}

GT_FUNCTION(0x08C3D988u, Class_08CD6AA0_destroy_and_delete, Void, (Game &game, Ptr<Object_08ACC2BC> self)) {
    self->method_table = methods_08CD6AA0;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
        func_08AC0194(game, pointer_cast<Object_08A1AA24>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3DA60u, func_08C3DA60, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6B10;
    return methods_08CD6B10;
}

GT_FUNCTION(0x08C3DA70u, func_08C3DA70, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6B10;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3DA80u, Class_08CD6BE8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6BE8;
    return methods_08CD6BE8;
}

GT_FUNCTION(0x08C3DA90u, Class_08CD6BE8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6BE8;
    operator_delete(game, self);
}

// 0x08C3DAA0: resets the table at a0: the halfwords +0, +2, +6 to -1 and +4, +8 to 0; the 0x80 records of 0x7C bytes from a0
// (record k at a0+0x7C*k) get k+1 at +0x14 and -1 at +0x10, +0x12, +0x18, +0x1A and 0 at +0x16; -1 at +0x3D98. v0 = -1, v1 = the
// address after the last record.
GT_FUNCTION(0x08C3DAA0u, reset_record_pool, Void, (Game &game, Ptr<Object_08C3DAA0> table)) {
    put16(game, table + 6u, 0xFFFFFFFFu);
    put16(game, table, 0xFFFFFFFFu);
    put16(game, table + 2u, 0xFFFFFFFFu);
    put16(game, table + 4u, 0u);
    put16(game, table + 8u, 0u);
    u32 record = table;
    for (u32 id = 1u; id != 0x81u; ++id, record += 0x7Cu) {
        put16(game, record + 0x14u, id);
        put16(game, record + 0x10u, 0xFFFFFFFFu);
        put16(game, record + 0x12u, 0xFFFFFFFFu);
        put16(game, record + 0x18u, 0xFFFFFFFFu);
        put16(game, record + 0x1Au, 0xFFFFFFFFu);
        put16(game, record + 0x16u, 0u);
    }
    table->f3D98 = 0xFFFFFFFFu;
}

GT_FUNCTION(0x08C3DAF4u, func_08C3DAF4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D08;
    return methods_08CD6D08;
}

GT_FUNCTION(0x08C3DB04u, func_08C3DB04, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D08;
    operator_delete(game, self);
}

// func_08BE3BC0 with other constants:
GT_FUNCTION(0x08C3DB14u, func_08C3DB14, Word, (Game &game, Ptr<Object_08C3DB14> self)) {
    const u32 method = self->method;
    const Ptr<Object_08AD230C> argument_value = self->fC;
    low_word_before(game, self);
    return call_address(game, method, {argument_value}).v0;
}

// release_slot_2(pool, node) -> returns a node of the pool of 124-byte elements (starting at pool + 12) to its free list, unless its halfword +10 is
// already set: that halfword becomes 1, the node remembers the free list's head (halfword +14, the head at pool + 6), the old head's halfword +24 (when
// the head is not negative) and the head itself take the node's index. v0 = the old head's address, or node - (pool + 12) when it was already set.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the halfword +10 already set (returns node - (pool + 12)).
GT_FUNCTION(0x08C3DBECu, release_slot_2, Void, (Game &game, Ptr<Object_08C3DBEC> pool, Ptr<Object_08AD1BE4> node)) {
    const u32 difference = node - (pool + 12u);
    if (node->reference_count != 0) return;
    // index = difference / 124 (exact): (difference >> 2) times the inverse of 31 modulo 2^32.
    const u32 index = static_cast<u32>(static_cast<s32>(difference) >> 2) * 0xBDEF7BDFu;
    const s32 head = pool->head;
    node->reference_count = 1u;
    const Ptr<Object_08C3DBEC> head_element = static_cast<u32>(head) * 124u + pool;
    node->fE = static_cast<u32>(head);
    if (head >= 0) head_element->f18 = index;
    pool->head = index;
}

// Class_08CD6FA8_get_slot_address(pool, n) -> the address of slot n of a pool, or 0: base = (pool[1] + 3) & ~3, stride (pool[3] + 3) & ~3,
// answer = base + n * stride when it is below pool[1] + pool[2], else 0; a negative n answers 0.
// Branches the routes do not take (checked against the asm by hand): a negative n (0), a slot past the pool (0).
GT_FUNCTION(0x08C3DCC4u, Class_08CD6FA8_get_slot_address, Word, (Game &game, Ptr<Object_08AD6334> pool, u32 value)) {
    const auto n = static_cast<s32>(value);
    if (n < 0) {
        return 0u;
    }
    const u32 start = pool->pool_start;
    const u32 size = pool->size;
    const u32 stride = (pool->slot_size + 3u) & ~3u;
    const u32 slot = ((start + 3u) & ~3u) + static_cast<u32>(n) * stride;
    const bool inside = slot < start + size;
    return inside ? slot : 0u;
}

// unlink_node_3(pool, node) -> takes a node of the pool (124-byte elements at pool + 12, as release_slot_2) out of its doubly linked list of 16-bit
// indices (halfwords +12 next, +14 previous; -1 ends): the halfword +10 is cleared, +12 and +14 become -1, the neighbours (or the head at pool + 6)
// are linked to each other. v0 = the next node's address, else the previous one's, else 0 (also 0 when +10 was already clear).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the halfword +10 clear (returns 0), a negative previous index, and both neighbours negative (answers 0).
GT_FUNCTION(0x08C3DD14u, unlink_node_3, Word, (Game &game, Ptr<Object_08C3DAA0> pool, Ptr<Object_08AD1BE4> node)) {
    if (node->reference_count == 0) {
        return 0u;
    }
    const s32 next = node->fC, previous = node->fE;
    node->reference_count = 0u;
    node->fC = 0xFFFFu;
    node->fE = 0xFFFFu;
    if (next >= 0) put16(game, pool + static_cast<u32>(next) * 124u + 26u, static_cast<u32>(previous));
    else put16(game, pool + 6u, static_cast<u32>(previous));
    if (previous >= 0) put16(game, pool + static_cast<u32>(previous) * 124u + 24u, static_cast<u32>(next));
    if (next >= 0) return pool + static_cast<u32>(next) * 124u + 12u;
    else if (previous >= 0) return pool + static_cast<u32>(previous) * 124u + 12u;
    else return 0u;
}

// release_pool_node(pool, node): unlinks node from the pool's doubly linked list of 0x7C-byte nodes at pool + 0xC (halfword
// links: prev +4, next +6; head pool->+0, tail pool->+2), pushes it on the free list (+8 = the old pool->+4, pool->+4 =
// its index, found as (node - (pool + 0xC)) / 4 times the inverse of 31, 0xBDEF7BDF) and counts it out of pool->+8; a tail
// jump to reset_record_pool(pool) when that count reaches 0. unlink_node_3(pool, node) runs first.
GT_FUNCTION(0x08C3DDB8u, release_pool_node, Void, (Game &game, Ptr<Object_08C3DAA0> pool, Ptr<Object_08AD1BE4> node)) {
    GT_FRAME(0x10u);
    unlink_node_3(game, pool, node);
    const u32 prev = node->prev_index;
    if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(prev)))) >= 0) put16(game, pool + static_cast<u32>(static_cast<s32>(static_cast<s16>(prev))) * 0x7Cu + 0x12u, node->next_index);
    const u32 next = node->next_index;
    if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s16>(next)))) >= 0) put16(game, pool + static_cast<u32>(static_cast<s32>(static_cast<s16>(next))) * 0x7Cu + 0x10u, prev);
    const u32 index = static_cast<u32>(signed_of(node - (pool + 0xCu)) >> 2) * 0xBDEF7BDFu;
    if (index == static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, pool))))) put16(game, pool, next);
    if (index == static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, pool + 2u))))) put16(game, pool + 2u, node->prev_index);
    node->next_index = 0xFFFFu;
    node->prev_index = 0xFFFFu;
    node->f8 = u16_at(game, pool + 4u);
    put16(game, pool + 4u, index);
    const u32 count = static_cast<u32>(static_cast<s32>(static_cast<s16>((u16_at(game, pool + 8u) - 1u))));
    put16(game, pool + 8u, count);
    if (count == 0u) { frame.close(); reset_record_pool(game, pool); }
}

GT_FUNCTION(0x08C3DEACu, func_08C3DEAC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D08;
    return methods_08CD6D08;
}

GT_FUNCTION(0x08C3DEBCu, func_08C3DEBC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D08;
    operator_delete(game, self);
}

// func_08C3DECC(this): Class_08CD6C70_construct_2(p) for 128 slots of 0x7C bytes from this + 0xC, then a tail call of reset_record_pool(this).
GT_FUNCTION(0x08C3DECCu, func_08C3DECC, Void, (Game &game, Ptr<Object_08C3DAA0> self)) {
    Ptr<Object_08AD1BE4> p = self + 0xCu;
    {
        GT_FRAME(0x10u);
        for (u32 i = 0; i < 128u; ++i) {
            Class_08CD6C70_construct_2(game, p);
            ++p;
        }
    }
    reset_record_pool(game, self);
}

GT_FUNCTION(0x08C3DF1Cu, func_08C3DF1C, Word, (Game &game, Ptr<Object_08C3DB14> self)) {
    self->method_table = methods_08CBF488;
    return methods_08CBF488;
}

GT_FUNCTION(0x08C3DF2Cu, func_08C3DF2C, Void, (Game &game, Ptr<Object_08C3DB14> self)) {
    self->method_table = methods_08CBF488;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3DF78u, func_08C3DF78, Word, (Game &game, Ptr<Object_08C1A21C> self)) {
    self->method_table = methods_08CD1D88;
    return func_08B1E11C(game, pointer_cast<Object_08B1E11C>(self));
}

GT_FUNCTION(0x08C3DF88u, Class_08CD6D20_construct, Word, (Game &game, Ptr<Object_08C3DF88> self, u32 text_08CB4A20, u32 extra)) {
    GT_FRAME(0x10u);
    (void)Class_08CD1D88_construct_2(game, pointer_cast<Object_08C1A21C>(self), text_08CB4A20, 1u);
    self->extra = extra;
    self->method_table = methods_08CD6D20;
    return methods_08CD6D20;
}

GT_FUNCTION(0x08C3DFCCu, Class_08CD6D20_destroy, Word, (Game &game, Ptr<Object_08C3DF88> self)) {
    self->method_table = methods_08CD6D20;
    return func_08C3DF78(game, pointer_cast<Object_08C1A21C>(self));
}

GT_FUNCTION(0x08C3DFDCu, Class_08CD6D20_destroy_and_free, Void, (Game &game, Ptr<Object_08C3DF88> self)) {
    self->method_table = methods_08CD6D20;
    {
        GT_FRAME(0x10u);
        func_08C3DF78(game, pointer_cast<Object_08C1A21C>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3E010u, Class_08CD6D20_clone, Word, (Game &game, Ptr<Object_08C3DF88> self)) {
    GT_FRAME(0x10u);
    const u32 second = self->fC;
    const u32 block = static_cast<u32>(operator_new(game, 0x14u));
    (void)Class_08CB6B28_construct(game, block, second, self->extra);
    return block;
}

GT_FUNCTION(0x08C3E064u, func_08C3E064, Void, (Game &game, Ptr<Object_0886B5A4> self, u32 value)) {
    func_08B1FD24(game, self, value);
}

GT_FUNCTION(0x08C3E06Cu, Class_08CD6D70_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D70;
    return methods_08CD6D70;
}

GT_FUNCTION(0x08C3E07Cu, Class_08CD6D70_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6D70;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3E08Cu, Class_08CD6ED8_construct, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD9488_construct(game, pointer_cast<Object_08B1F810>(self));
    *self = methods_08CD6ED8;
    return methods_08CD6ED8;
}

GT_FUNCTION(0x08C3E0BCu, func_08C3E0BC, Void, (Game &game, Ptr<Object_0886B5A4> self, Ptr<Object_08AD5834> value)) {
    func_08B1FD24(game, self, pointer_cast<Object_08B1FD24_1>(value));
}

GT_FUNCTION(0x08C3E0C4u, Class_08CD6ED8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6ED8;
    return destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
}

GT_FUNCTION(0x08C3E0D4u, Class_08CD6ED8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6ED8;
    {
        GT_FRAME(0x10u);
        destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3E108u, Class_08CD6F68_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6F68;
    return methods_08CD6F68;
}

GT_FUNCTION(0x08C3E118u, Class_08CD6F68_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6F68;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3E128u, Class_08CD6FA8_destroy, Word, (Game &game, Ptr<Object_08AD6334> self)) {
    self->method_table = methods_08CD6FA8;
    return func_08B2B70C(game, pointer_cast<Object_08AD68C8>(self));
}

GT_FUNCTION(0x08C3E138u, Class_08CD6FA8_construct, Void, (Game &game, Ptr<Object_08AD6334> self)) {
    GT_FRAME(0x10u);
    Class_08CDA6F0_construct(game, address_of(self->method_table));
    self->method_table = methods_08CD6FA8;
}

GT_FUNCTION(0x08C3E168u, Class_08CD6FA8_destroy_and_free, Void, (Game &game, Ptr<Object_08AD6334> self)) {
    self->method_table = methods_08CD6FA8;
    {
        GT_FRAME(0x10u);
        func_08B2B70C(game, pointer_cast<Object_08AD68C8>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3E1CCu, func_08C3E1CC, Void, (Game &game, Ptr<Object_08C3E19C> destination, u32 count, Ptr<Object_08C3E19C_2> source)) {
    fill_pairs(game, destination, count, source);
}

GT_FUNCTION(0x08C3E1D4u, Class_08CD6FA8_build_free_list, Void, (Game &game, Ptr<Object_08AD6334> self)) {
    // Threads the pool's memory into a free list of aligned blocks.
    const u32 start = self->pool_start;
    const u32 size = self->slot_size;
    const u32 length = self->size;
    Ptr<Object_08B2B800_1> block = (start + 0x3) & ~0x3u;
    const u32 stride = (size + 0x3) & ~0x3u;
    const u32 end = start + length;
    Ptr<Object_08B2B800_1> next = stride + block;
    self->used_count = 0;
    self->free_count = 0;
    Ptr<Object_08B2B800_1> head = 0;
    if (!(end < next)) {
        Ptr<Object_08B2B800_1> previous = 0;
        for (;;) {
            block->next = previous;
            const Ptr<Object_08B2B800_1> after = stride + next;
            const u32 count = self->free_count + 1;
            previous = block;
            self->free_count = count;
            if (end < after) break;
            block = next;
            next = after;
        }
        head = block;
    }
    self->free_head = head;
}

// Sifts a hole down a min-heap of 8-byte (key, value) entries, then calls 0x08C3E2A0 to go back up. The children 2i+1 and 2i+2 are
// compared by their +4 word (signed, std::greater) with the +0 words as an unsigned tie-break; the winner moves into the hole while
// 2*(chosen)+2 < size. When the loop stopped with size == 2*chosen+2 the last entry (index size-1) also moves up.
GT_FUNCTION(0x08C3E380u, sift_down_heap_wide_key, Void, (Game &game, Ptr<Object_08AD6A00> base, u32 hole, u32 size, u32 spare, u32 low, u32 high)) {
    u32 empty = hole;
    u32 chosen = hole;
    u32 right_child = 2u * hole + 2u;
    while (static_cast<s32>(right_child) < static_cast<s32>(size)) {
        const Ptr<Object_08AD6A00> right = base + 8u * right_child;
        const u32 right_value = right->key_high;
        const u32 left_value = word(game, right - 4u);
        u32 selected;
        if (static_cast<s32>(left_value) < static_cast<s32>(right_value)) {
            chosen = right_child - 1u;
            selected = base + 8u * chosen;
        } else if (right_value != left_value) {
            chosen = right_child;
            selected = right;
        } else if (word(game, right - 8u) < right->key_low) {
            chosen = right_child - 1u;
            selected = base + 8u * chosen;
        } else {
            chosen = right_child;
            selected = right;
        }
        const u32 key = Ptr<Object_08AD6A00>(selected)->key_low;
        const u32 value = Ptr<Object_08AD6A00>(selected)->key_high;
        const Ptr<Object_08AD6A00> destination = base + 8u * empty;
        destination->key_low = key;
        empty = chosen;
        right_child = 2u * chosen + 2u;
        destination->key_high = value;
    }
    if (size == right_child) {
        const u32 key = word(game, base + 8u * size - 8u);
        const u32 value = word(game, base + 8u * size - 4u);
        const Ptr<Object_08AD6A00> destination = base + 8u * empty;
        destination->key_low = key;
        chosen = size - 1u;
        destination->key_high = value;
    }
    push_heap_wide_key(game, base, chosen, hole, spare, low, high);
}

// ---- 0x08C3E628 ----
// a0 = an array of 8-byte records (a float key at +4, a payload word at +0), a1 = the slot to fill, a2 = the heap's
// bottom index, a3 = the record being inserted. The record walks up towards the root while its key is larger than the
// parent's, moving each parent down; it stops at the first parent whose key is not smaller, or at the bottom index,
// and lands at that slot. v0 = the address it was written at.
GT_FUNCTION(0x08C3E628u, push_heap_float_key, Void, (Game &game, Ptr<Object_08C3E628> base, s32 start, s32 bottom, Ptr<Object_08C3E628_3> record)) {
    const u32 payload = record->payload;
    const float key = record->key;
    s32 slot = start;
    if (!(bottom < start)) {
        const Ptr<Object_08C3E628> address = base + 8u * static_cast<u32>(slot);
        address->key = key;
        address->f0 = payload;
        return;
    }
    for (s32 parent = (start - 1) / 2;; parent = (parent - 1) / 2) {
        const Ptr<Object_08C3E628> parent_at = base + 8u * static_cast<u32>(parent);
        if (!(key <= parent_at->key)) {
            const u32 parent_key = bits(parent_at->key);
            const u32 parent_payload = parent_at->f0;
            const Ptr<Object_08C3E628> here = base + 8u * static_cast<u32>(slot);
            bits(here->key) = parent_key;
            here->f0 = parent_payload;
            slot = parent;
            if (!(bottom < parent)) break;
            continue;
        }
        break;
    }
    const Ptr<Object_08C3E628> address = base + 8u * static_cast<u32>(slot);
    address->key = key;
    address->f0 = payload;
}

// One insertion step of a sort over 8-byte records (value at +0, float key at +4): the record at object is written into the slot
// a0 after the records above it whose float is greater, each of those moving up one slot.
GT_FUNCTION(0x08C3E7E0u, insert_record_by_float_key, Void, (Game &game, Ptr<Object_08C3E7E0> hole, Ptr<Object_08C3E7E0_1> object)) {
    u32 cursor = hole - 8u;
    const float inserted_key = object->inserted_key;
    float preceding_key = Ptr<Object_08C3E7E0>(cursor)->key;
    const bool less = inserted_key < preceding_key;
    const u32 key = object->f0;
    if (less) {
        u32 compare = hole - 0xCu;
        for (;;) {
            const u32 answer = Ptr<Object_08C3E7E0>(cursor)->f0;
            const u32 value = bits(Ptr<Object_08C3E7E0>(cursor)->key);
            const Ptr<Object_08C3E7E0> source = cursor;
            hole->f0 = answer;
            cursor -= 8u;
            bits(hole->key) = value;
            hole = source;
            preceding_key = Ptr<Object_08C3E7E0_compare>(compare)->f0;
            const bool more = inserted_key < preceding_key;
            compare -= 8u;
            if (!more) break;
        }
    }
    hole->key = inserted_key;
    hole->f0 = key;
}

// final_insertion_sort_by_float_key(first, last): the final insertion sort of a range of 8-byte elements. Fewer than 17 elements: the tail call sort_records_by_float_key(first, last) (v0 = 1).
// Otherwise sort_records_by_float_key(first, first + 0x80) sorts the first sixteen, and every later element is copied to the frame and inserted with
// insert_record_by_float_key(&element, &frame). v0 / v1 / f0 are the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): seventeen elements or more (the `bnez` falls through: the first sixteen are sorted
// with sort_records_by_float_key(first, first + 0x80), then each later element is stored on the frame and inserted with insert_record_by_float_key(&element, &frame); the loop's `bne` compares the advanced
// cursor, a0 is the old one). The routes only call it with short ranges, which take the tail call.
GT_FUNCTION(0x08C3E9B0u, final_insertion_sort_by_float_key, Void, (Game &game, Ptr<Object_08C3E8DC> first, Ptr<Object_08C3E840_1> last)) {
    if (static_cast<s32>(last - first) >> 3 < 0x11) {
        sort_records_by_float_key(game, first, last);
        return;
    }
    GT_FRAME(0x20u);
    Ptr<Object_08C3E9B0_cursor> cursor = address_of(first->f80);
    GuestResult result = call_address(game, 0x08C3E8DCu, {first, cursor});
    if (last != cursor) {
        do {
            const u32 high = cursor->high;
            const u32 low = cursor->low;
            put(game, frame.at(0u), low);
            put(game, frame.at(4u), high);
            const Ptr<Object_08C3E9B0_cursor> element = cursor;
            ++cursor;
              // the copy goes through v0 / v1, which 0x08C3E7E0 can leave alone
            result = call_address(game, 0x08C3E7E0u, {element, frame.at(0u)});
        } while (last != cursor);
    }
}

// Partition step of a sort over 8-byte records (float key at +4), from a0 up to a1, with the pivot key read from object + 4. Keys below
// the pivot are scanned up from the front and keys above it down from the back; each crossing pair is swapped. Returns (v0) the
// first record of the upper part.
GT_FUNCTION(0x08C3EA44u, partition_by_float_pivot, Word, (Game &game, Ptr<Object_08C3EA44> low, u32 high, Ptr<Object_08C3EA44_2> object)) {
    const float pivot = object->pivot;
    for (;;) {
        float low_key = low->low_key;
        while (low_key < pivot) {
            ++low;
            low_key = low->low_key;
        }
        u32 scan = high - 8u;
        float scan_key = Ptr<Object_08C3EA44_1>(scan)->f4;
        bool crossed = low < scan;
        if (pivot < scan_key) {
            high -= 0xCu;
            bool more = false;
            do {
                scan_key = float_at(game, high);
                scan -= 8u;
                more = pivot < scan_key;
                high -= 8u;
            } while (more);
            crossed = low < scan;
        }
        high = scan;
        if (!crossed) break;
        const u32 scan_word0 = Ptr<Object_08C3EA44_1>(scan)->f0;
        const u32 scan_word1 = bits(Ptr<Object_08C3EA44_1>(scan)->f4);
        const u32 low_word = low->low_word;
        low->low_word = scan_word0;
        bits(low->low_key) = scan_word1;
        ++low;
        Ptr<Object_08C3EA44_1>(scan)->f0 = low_word;
        Ptr<Object_08C3EA44_1>(scan)->f4 = low_key;
    }
    return low;
}

// call_entries_in_reverse(end*, begin*, x) -> x: while *begin != *end, the object stored 8 bytes below *end gets its vtable[0](object, x) and *end moves down by 8.
GT_FUNCTION(0x08C3EACCu, call_entries_in_reverse, Word, (Game &game, Ptr<Object_08C3EACC> end_slot, Ptr<u32> begin_slot, Ptr<Object_08AF1068_1> x)) {
    {
        GT_FRAME(0x10u);
        u32 current = end_slot->f0;
        if (current != *begin_slot) {
            do {
                const Ptr<Object_08C3EACC_object> object = word(game, current - 8u);
                call_pointer(game, *object->method_table, {object, x});
                current = end_slot->f0 - 8u;
                end_slot->f0 = current;
            } while (*begin_slot != current);
        }
    }
    return x;
}

// Heap sort step over 8-byte records (an int key at +0, a float at +4) from a0 to a1, as std::__sort_heap: while at least
// two records remain, the last record is saved, the first one moves to its place, and the rest is sifted down by 0x08C3E6F0.
GT_FUNCTION(0x08C3ED78u, sort_heap_float_key, Void, (Game &game, Ptr<Object_08C3E840> first, Ptr<Object_08C3E840_1> last)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08C3E6F0_3, local_0, 0u);
    const s32 size = static_cast<s32>(last - first);
    const bool small = (size >> 3) < 2;
    if (!small) {
        u32 hole = last;
        u32 pivot = last - 4u;
        s32 rest = size - 8;
        bool more = true;
        do {
            const u32 key_value = word(game, pivot - 4u);
            const float last_value = Ptr<Object_08C3ED78_pivot>(pivot)->f0;
            const u32 key = first->f0;
            local_0.payload = key_value;
            local_0.key = last_value;
            const s32 count = rest >> 3;
            hole -= 8u;
            const u32 second = bits(first->key);
            Ptr<Object_08C3E840_1>(hole)->f0 = key;
            bits(Ptr<Object_08C3E840_1>(hole)->key) = second;
            sift_down_heap_float_key(game, pointer_cast<Object_08C3E628>(first), 0u, static_cast<u32>(count), &local_0);
            pivot -= 8u;
            rest -= 8;
            more = count >= 2;
        } while (more);
    }
}

// The quick-sort loop of the library's introsort over 8-byte elements keyed by the float at +4. Fewer than 17 elements: return.
// Depth zero or the iteration count reaching the depth: the tail jump partial_sort_float_keys(first, last, last). Otherwise the pivot is the
// median of the first, middle ((count / 2) * 8 bytes in) and last element by float key (comparisons as c.lt.s, so a NaN key picks
// per the asm's order), copied to the frame at sp + 0..7; partition_by_float_pivot splits there; the upper part is sorted by recursion with
// depth - 1 and the loop goes on with the lower part.
// Branches the routes do not take (checked against the asm by hand): the whole loop: every compared case had at most 16 elements,
// so the pivot choice, the split calls, the recursion and both tail jumps were read from the asm only.
GT_FUNCTION(0x08C3EEE0u, introsort_by_float_key, Void, (Game &game, Ptr<Object_08C3E840> first, Ptr<Object_08C3E840_1> last, u32 limit)) {
    GT_FRAME(0x30);
    s32 count = signed_of(last - first) >> 3;
    if (count < 0x11) return;
    u32 depth = limit;
    u32 iteration = 0u;
    if (limit == 0u) { frame.close();
                       partial_sort_float_keys(game, first, last, last); return; }
    while (true) {
        const u32 half = static_cast<u32>(signed_of(static_cast<u32>(count) + (static_cast<u32>(count) >> 31)) >> 1);
        const Ptr<Object_08C3E840> middle = first + (half << 3);
        const Ptr<Object_08C3E840> tail = last - 8u;
        const float first_key = first->key, middle_key = middle->key, tail_key = tail->key;
        --depth;
        u32 pivot;
        if (first_key < middle_key) {
            if (middle_key < tail_key) pivot = middle;
            else if (first_key < tail_key) pivot = tail;
            else pivot = first;
        } else {
            if (first_key < tail_key) pivot = first;
            else if (middle_key < tail_key) pivot = tail;
            else pivot = middle;
        }
        put(game, frame.at(4u), bits(Ptr<Object_08C3E840>(pivot)->key));
        ++iteration;
        put(game, frame.at(0u), Ptr<Object_08C3E840>(pivot)->f0);
        const Ptr<Object_08C3E840_1> split = partition_by_float_pivot(game, pointer_cast<Object_08C3EA44>(first), last, frame.at(0u));
        introsort_by_float_key(game, pointer_cast<Object_08C3E840>(split), last, depth);
        count = signed_of(split - first) >> 3;
        last = split;
        if (count < 0x11) return;
        if (limit == iteration) { frame.close();
                                  partial_sort_float_keys(game, first, last, last); return; }
    }
}

GT_FUNCTION(0x08C3F080u, func_08C3F080, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7030;
    return methods_08CD7030;
}

GT_FUNCTION(0x08C3F090u, func_08C3F090, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F1E0u, func_08C3F1E0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7030;
    return methods_08CD7030;
}

GT_FUNCTION(0x08C3F1F0u, func_08C3F1F0, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7030;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F340u, Class_08CD7030_destroy, Void, (Game &game, Ptr<Object_08BA6068> self)) {
    self->method_table = methods_08CC1730;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F374u, func_08C3F374, Word, (Game &game, Ptr<Object_08BA6068> self)) {
    self->method_table = methods_08CC1730;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C3F384u, func_08C3F384, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C3F38Cu, func_08C3F38C, Void, (Game &game, Ptr<Object_08AF219C> self)) {
    self->method_table = pointer_cast<Object_08BDB214_table>(methods_08CD70B0);
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F39Cu, func_08C3F39C, Word, (Game &game, Ptr<Object_08AF219C> self)) {
    self->method_table = pointer_cast<Object_08BDB214_table>(methods_08CD70B0);
    return methods_08CD70B0;
}

GT_FUNCTION(0x08C3F3ACu, func_08C3F3AC, Void, (Game &game, Ptr<Object_08AF2238> self)) {
    self->method_table = methods_08CD70B0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F3BCu, func_08C3F3BC, Word, (Game &game, Ptr<Object_08AF2238> self)) {
    self->method_table = methods_08CD70B0;
    return methods_08CD70B0;
}

GT_FUNCTION(0x08C3F3CCu, func_08C3F3CC, Void, (Game &game, Ptr<Object_08AF22A4> self)) {
    self->method_table = pointer_cast<Object_08BDB238_table>(methods_08CD70B0);
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F3DCu, func_08C3F3DC, Word, (Game &game, Ptr<Object_08AF22A4> self)) {
    self->method_table = pointer_cast<Object_08BDB238_table>(methods_08CD70B0);
    return methods_08CD70B0;
}

GT_FUNCTION(0x08C3F3ECu, Class_08CD70B0_destroy, Word, (Game &game, Ptr<Object_08AF23C0> self)) {
    self->method_table = methods_08CD70B0;
    return methods_08CD70B0;
}

GT_FUNCTION(0x08C3F3FCu, Class_08CD70B0_destroy_and_free, Void, (Game &game, Ptr<Object_08AF23C0> self)) {
    self->method_table = methods_08CD70B0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F40Cu, func_08C3F40C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C3F414u, func_08C3F414, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C3F41Cu, func_08C3F41C, Void, (Game &game, Ptr<Object_08AF23FC> self)) {
    self->method_table = methods_08CD70B0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F4F4u, func_08C3F4F4, Word, (Game &game, Ptr<Object_08AF23C0> self)) {
    self->method_table = methods_08CD70B0;
    return methods_08CD70B0;
}

GT_FUNCTION(0x08C3F504u, func_08C3F504, Void, (Game &game, Ptr<Object_08AF23C0> self)) {
    self->method_table = methods_08CD70B0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F514u, func_08C3F514, Word, (Game &game, Ptr<Object_08AF23FC> self)) {
    self->method_table = methods_08CD70B0;
    return methods_08CD70B0;
}

GT_FUNCTION(0x08C3F588u, func_08C3F588, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C3F598u, erase_word_range_3, Void, (Game &game, Ptr<Object_08C3F598> vec, Ptr<u8> first, Ptr<u8> last)) {
    const u32 bytes = (last - first) & ~3u;
    const u32 tail = vec->end - last;
    GT_FRAME(0x30u);
    (void)gt_libc_memmove(game, first, last, tail);
    (void)func_08C3F588(game, tail + first, vec->end);
    vec->end -= bytes;
}

GT_FUNCTION(0x08C3F804u, Class_08CD7118_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7118;
    return methods_08CD7118;
}

GT_FUNCTION(0x08C3F814u, Class_08CD7118_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7118;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F824u, func_08C3F824, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7150;
    return methods_08CD7150;
}

GT_FUNCTION(0x08C3F834u, func_08C3F834, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7150;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F8BCu, func_08C3F8BC, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

GT_FUNCTION(0x08C3F8CCu, func_08C3F8CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7150;
    return methods_08CD7150;
}

GT_FUNCTION(0x08C3F8DCu, func_08C3F8DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7150;
    operator_delete(game, self);
}

// Destroys a tree node: its subtree, then its value, then the node itself.
GT_FUNCTION(0x08C3F8ECu, Class_08CD7138_destroy_tree_node, Void, (Game &game, Ptr<u32>, Ptr<Object_08C3F8EC_1> node)) {
    GT_FRAME(0x20u);
    if (node == 0u) return;
    const u32 child = node->child;
    func_08C3F8BC(game, child, node->f44);
    const u32 value = node->child;
    if (value != 0u) gt_libc_free(game, value);
    operator_delete(game, node);
}

GT_FUNCTION(0x08C3F93Cu, Class_08CD7168_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F970u, func_08C3F970, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3F980u, Class_08CD71A8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3F9B4u, func_08C3F9B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3F9C4u, Class_08CD71E8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD71E8;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3F9D4u, Class_08CD71E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD71E8;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3FA08u, Class_08CD7200_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3FA3Cu, func_08C3FA3C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3FA4Cu, Class_08CD7240_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3FA80u, func_08C3FA80, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3FA90u, Class_08CD7240_destroy_2, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3FAC4u, func_08C3FAC4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3FAD4u, Class_08CD72C0_destroy, Void, (Game &game, Ptr<Object_08872548_1> self)) {
    self->method_table = pointer_cast<Object_08872548_table>(methods_08CD7310);
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, pointer_cast<u32>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C3FB08u, func_08C3FB08, Word, (Game &game, Ptr<Object_08872548_1> self)) {
    self->method_table = pointer_cast<Object_08872548_table>(methods_08CD7310);
    return func_08AF484C(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08C3FB18u, Class_08CD7310_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    return func_08AF484C(game, self);
}

GT_FUNCTION(0x08C3FB28u, Class_08CD7310_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD7310;
    {
        GT_FRAME(0x10u);
        func_08AF484C(game, self);
    }
    operator_delete(game, self);
}

// dot_product(a3, b3) -> the dot product, left to right with a 0.0 added first (as the compiler emitted it).
GT_FUNCTION(0x08C3FB5Cu, dot_product, Float, (Game &game, Ptr<Vector3> self, Ptr<Vector3> object)) {
    float sum = hot::psp_mul(self->x, object->x) + 0.0f;
    sum = sum + hot::psp_mul(self->y, object->y);
    return sum + hot::psp_mul(self->z, object->z);
}

// 0x08C3FB94: same as 0x08BD2A58 — copies three floats from the object word(source) reads into dest, re-reading
// that word per element (v0 = the last re-read, f0 = the last float).
GT_FUNCTION(0x08C3FB94u, copy_referenced_vector, Void, (Game &game, Ptr<Vector3> dest, Ptr<Object_08C3FB94_1> source)) {
    bits(dest->x) = bits_of(source->vector->x);
    bits(dest->y) = bits_of(source->vector->y);
    const Ptr<Vector3> object = source->vector;
    const float z = object->z;
    bits(dest->z) = bits_of(z);
}

GT_FUNCTION(0x08C3FBBCu, copy_referenced_four_floats, Void, (Game &game, Ptr<Object_08AF5D60_4> self, Ptr<Object_08C3FBBC_1> object)) {
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) {
        const u32 answer = object->rotation;
        const float element = float_at(game, answer + offset);
        put(game, self + offset, bits_of(element)); }
}

GT_FUNCTION(0x08C3FBF0u, fill_eight_words, Void, (Game &game, u32 self, u32 fill_value)) {
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + offset, fill_value);
}

} // namespace gt::game
