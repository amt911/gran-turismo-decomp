// Functions from 08BA8000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08BA8C48 (a0 = this): the vtable 0x08CC1918 is stored, the array ending at this + 0x28 (records of 0xC before
// this + 0x4C) is walked from the end with 0x08BA76B8(record, record + 4, &flag) and each held object released with
// 0x08B35254; then the vtable 0x08CC18E0, the reference counts at node + 4 and node + 8 of the node at this + 0x1C
// (each one released with the virtual at +8 / +0xC when it drops to zero), 0x08B8E5D8(word + 8, word + 0xC, sp),
// 0x08B35254(word(this + 8)) and the vtable 0x08CBF518 finish. v0 = 0x08CBF518.
GT_FUNCTION(0x08BA8C48u, Class_08CC1918_destroy, Word, (Game &game, Ptr<Object_0888712C> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BA7D2C> begin = address_of(self->slot_element_lists[0u]);
    self->method_table = methods_08CC1918;
    if (begin != 0u) {
        u32 node = self + 0x40u;
        if (self + 0x4Cu != begin) {
            for (;;) {
                release_shared_handle_range(game, Ptr<Object_08BA7990_node>(node)->f0, Ptr<Object_08BA7990_node>(node)->f4, frame.at(1u));
                const u32 held = Ptr<Object_08BA7990_node>(node)->f0;
                if (held != 0u) gt_libc_free(game, held);
                if (node == begin) break;
                node -= 0xCu;
            }
        }
    }
    const Ptr<Object_08BA7990_element> element = self->element;
    self->method_table = methods_08CC18E0;
    if (element != 0u) {
        const u32 count = element->count;
        element->count = count - 1u;
        if (count == 1u) {
            call_pointer(game, element->f0->f8, {element});
            const u32 other = element->f8;
            element->f8 = other - 1u;
            if (other == 1u) call_pointer(game, element->f0->fC, {element});
        }
    }
    release_object_block_range_2(game, self->block_begin, self->block_end, frame.at(0u));
    const u32 member = self->block_begin;
    if (member != 0u) gt_libc_free(game, member);
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BA8D78u, func_08BA8D78, Void, (Game &)) {
}

GT_FUNCTION(0x08BA8D80u, func_08BA8D80, Word, (Game &game, u32 self)) {
    return func_088884E8(game, self + 0xFFFFFFF8u);
}

GT_FUNCTION(0x08BA8D88u, func_08BA8D88, Word, (Game &game, u32 self)) {
    return func_088884F0(game, self + 0xFFFFFFF8u);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA8E48u, func_08BA8E48, Word, (Game &game, u32 out, u32 object_part, u32 second)) {
    const u32 object = object_part - 0x8u;
    return Class_08CC1950_get_item_ref(game, out, object, second);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA8E50u, func_08BA8E50, Word, (Game &game, u32 out, u32 self_part, u32 index)) {
    const Ptr<Object_08888640_1> self = self_part - 0x8u;
    return Class_08CC19B0_get_current_group_item(game, out, self, index);
}

// Adjustor thunk: moves the second argument back to the object start.
GT_FUNCTION(0x08BA8E58u, func_08BA8E58, Word, (Game &game, Ptr<Object_08888694> out, u32 object_part, u32 second)) {
    const u32 object = object_part - 0x8u;
    return get_item_ref(game, out, object, second);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BA8E60u, Class_08CC19B0_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC19B0_destroy_and_free(game, self - 8u);
}

// Deleting destructor (this is 8 bytes into the object): releases three entries and a buffer.
GT_FUNCTION(0x08BA8E68u, Class_08CC19B0_destroy_and_free, Void, (Game &game, Ptr<Object_08888640> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BA9710> first = address_of(self->slot_item_lists[0u]);
    self->method_table = methods_08CC19B0;
    self->second_method_table = methods_08CC19EC;
    if (first != 0u && first != self + 0x40u) {
        u32 entry = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left) {
            release_shared_handle_range_2(game, Ptr<Object_08BA9710>(entry)->begin, Ptr<Object_08BA9710>(entry)->end, frame.at(1u));
            const u32 block = Ptr<Object_08BA9710>(entry)->begin;
            if (block != 0u) gt_libc_free(game, block);
            entry -= 0xCu;
        }
    }
    self->method_table = methods_08CC1950;
    const u32 buffer = self->buffer;
    const u32 size = self->size;
    self->second_method_table = methods_08CC198C;
    release_object_block_range(game, buffer, size, frame.at(0u));
    const u32 block = self->buffer;
    if (block != 0u) gt_libc_free(game, block);
    self->second_method_table = methods_08CBF578;
    self->method_table = methods_08CBF518;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BA8F6Cu, destroy_element_range, Void, (Game &game, Ptr<Object_0888879C> at, u32 last, u32)) {
    if (last == at) return;
    GT_FRAME(0x10u);
    do {
        release_object_and_block_3(game, at);
        ++at;
    } while (last != at);
}

GT_FUNCTION(0x08BAA16Cu, func_08BAA16C, Word, (Game &game, u32 self)) {
    return func_088899CC(game, self + 0xFFFFFFF8u);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAA174u, Class_08CC1950_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC1950_destroy(game, self - 8u);
}

GT_FUNCTION(0x08BAA17Cu, Class_08CC1950_destroy, Word, (Game &game, Ptr<Object_088884F0> self)) {
    // Destructor.
    GT_FRAME(0x20);
    const u32 holder = self->entries.begin;
    const Ptr<Object_08BA9498_2> item = pointer_cast<Object_08BA9498_2>(self->entries.end);
    self->method_table = methods_08CC1950;
    self->secondary_method_table = methods_08CC198C;
    release_object_block_range(game, holder, item, frame.at(0));
    const u32 owned = self->entries.begin;
    if (owned != 0) gt_libc_free(game, owned);
    self->method_table = methods_08CBF518;
    self->secondary_method_table = methods_08CBF578;
    return methods_08CBF518;
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAA1F0u, Class_08CC1950_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    Class_08CC1950_destroy_and_free(game, self - 8u);
}

GT_FUNCTION(0x08BAA1F8u, Class_08CC1950_destroy_and_free, Void, (Game &game, Ptr<Object_088884F0> self)) {
    // Deleting destructor.
    GT_FRAME(0x20);
    const u32 holder = self->entries.begin;
    const Ptr<Object_08BA9498_2> item = pointer_cast<Object_08BA9498_2>(self->entries.end);
    self->method_table = methods_08CC1950;
    self->secondary_method_table = methods_08CC198C;
    release_object_block_range(game, holder, item, frame.at(0));
    const u32 owned = self->entries.begin;
    if (owned != 0) gt_libc_free(game, owned);
    self->secondary_method_table = methods_08CBF578;
    self->method_table = methods_08CBF518;
    operator_delete(game, self);
}

// The entry of a secondary base: `this` moved to the whole object, then the function itself.
GT_FUNCTION(0x08BAA274u, Class_08CC19B0_destroy_from_part, Word, (Game &game, u32 self)) {
    return Class_08CC19B0_destroy(game, self - 8u);
}

// Destructor (this is 8 bytes into the object): releases three entries and a buffer.
GT_FUNCTION(0x08BAA27Cu, Class_08CC19B0_destroy, Word, (Game &game, Ptr<Object_08888640> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08BA9710> first = address_of(self->slot_item_lists[0u]);
    self->method_table = methods_08CC19B0;
    self->second_method_table = methods_08CC19EC;
    if (first != 0u && first != self + 0x40u) {
        u32 entry = self + 0x34u;
        for (u32 left = 3u; left != 0u; --left) {
            release_shared_handle_range_2(game, Ptr<Object_08BA9710>(entry)->begin, Ptr<Object_08BA9710>(entry)->end, frame.at(1u));
            const u32 block = Ptr<Object_08BA9710>(entry)->begin;
            if (block != 0u) gt_libc_free(game, block);
            entry -= 0xCu;
        }
    }
    self->method_table = methods_08CC1950;
    const u32 buffer = self->buffer;
    const u32 size = self->size;
    self->second_method_table = methods_08CC198C;
    release_object_block_range(game, buffer, size, frame.at(0u));
    const u32 block = self->buffer;
    if (block != 0u) gt_libc_free(game, block);
    self->method_table = methods_08CBF518;
    self->second_method_table = methods_08CBF578;
    return methods_08CBF518;
}

GT_FUNCTION(0x08BAA378u, func_08BAA378, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BAA380u, func_08BAA380, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BAA388u, Class_08CC1AA8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1AA8;
    return methods_08CC1AA8;
}

GT_FUNCTION(0x08BAA398u, Class_08CC1AA8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1AA8;
    operator_delete(game, self);
}

// func_08BAA3A8(this, value) -> whether it changed: sets this[0] = value.
GT_FUNCTION(0x08BAA3A8u, func_08BAA3A8, Word, (Game &game, Ptr<Object_08BAA3A8> self, u32 index)) {
    const u32 old = self->f0;
    self->f0 = index;
    return (old ^ index) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08BAA3BCu, Class_08CC1A10_invoke_first_group_item_method, Word, (Game &game, Ptr<Object_088CE240> self, u32 index)) {
    const Ptr<Object_08888578> member = word(game, self + 272u);
    if (member == 0u) return 0u;
    return invoke_group_item_method_2(game, member, index);
}

GT_FUNCTION(0x08BAA3DCu, Class_08CC1A10_invoke_second_group_alternate_method, Word, (Game &game, Ptr<Object_088CE240> self, u32 index)) {
    const Ptr<Object_088870C0> member = word(game, self + 276u);
    if (member == 0u) return 0u;
    return invoke_group_item_alternate_method(game, member, index);
}

GT_FUNCTION(0x08BAA3FCu, Class_08CC1A10_invoke_second_group_item_method, Word, (Game &game, Ptr<Object_088CE240> self, u32 index)) {
    const Ptr<Object_088870C0> member = word(game, self + 276u);
    if (member == 0u) return 0u;
    return invoke_group_item_method(game, member, index);
}

GT_FUNCTION(0x08BAA41Cu, Class_08CC1A10_query_member_if_present, Word, (Game &game, Ptr<Object_088CE240> self)) {
    const Ptr<Object_088F9538> member = word(game, self + 280u);
    if (member == 0u) return 0u;
    return func_088F9538(game, member);
}

GT_FUNCTION(0x08BAA43Cu, func_08BAA43C, Word, (Game &)) {
    return 0u;
}

// construct_ordered_pair_fields(this, a, b, p*) -> this: this[0] = a, this[1] = b, this[2] = p[0], this[3] = p[1].
GT_FUNCTION(0x08BAA444u, construct_ordered_pair_fields, Void, (Game &game, Ptr<Object_08BAA444> self, Ptr<Object_08889D90_1> first, Ptr<Object_08867D0C_1> second, Ptr<Object_08BAA444_3> pair)) {
    const u32 third = pair->f0;
    const u32 fourth = pair->f4;
    self->f0 = first;
    self->f4 = second;
    self->fC = fourth;
    self->f8 = third;
}

GT_FUNCTION(0x08BAA504u, func_08BAA504, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B60;
    return methods_08CC1B60;
}

GT_FUNCTION(0x08BAA514u, func_08BAA514, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B60;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAA524u, func_08BAA524, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B30;
    return methods_08CC1B30;
}

GT_FUNCTION(0x08BAA534u, func_08BAA534, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B30;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAA544u, Class_08CC1B18_call_object_virtual, Void, (Game &game, Ptr<u32>, Ptr<Object_08BAA544_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->method_table->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x08BAA564u, func_08BAA564, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    operator_delete(game, ptr);
}

// call_method_on_each(begin, end, pair): for_each over the circular list that starts at *begin and ends at *end (the next element of e is *(e + 4)), calling the pointer to member function
// {pair[0], pair[1]} (adjust bit 0: virtual, pair[0] an offset into the vtable) on e + (adjust >> 1) with no further argument. v0 = pair[0], v1 = pair[1].
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the plain (non-virtual) form of the pointer to member (adjust bit 0 clear), and an element 0 (`movz`: the next pointer is read from address 0). The compared cases walk non-empty lists with the virtual form.
GT_FUNCTION(0x08BAA56Cu, call_method_on_each, Word, (Game &game, Ptr<Object_08BAA56C> begin, Ptr<Object_08BAA56C_1> end_pointer, Ptr<Object_08BAA56C_2> pair)) {
    GT_FRAME(0x40u);
    u32 element = begin->element;
    const u32 end = end_pointer->end;
    const u32 function_word = pair->function_word;
    const u32 adjust = pair->adjust;
    low_word_before(game, element);
    if (element != end) {
        for (;;) {
            const Ptr<Object_08BAA56C_receiver> receiver = element + static_cast<u32>((static_cast<s32>(adjust) >> 1));
            const u32 function = (adjust & 1u) != 0u ? word(game, receiver->function_base + function_word) : function_word;
            call_address(game, function, {receiver});
            const u32 next = word(game, element == 0u ? 0u : element + 4u);
            if (next == end) break;
            element = next;
        }
    }
    return function_word;
}

// 0x08BAA61C
GT_FUNCTION(0x08BAA61Cu, func_08BAA61C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_methods_table_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_methods_table_is_ready)) != 0u) {
        g_methods_table = methods_08CC1B18;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_methods_table_is_ready));
    }
    return &g_methods_table;
}

// 0x08BAA694
GT_FUNCTION(0x08BAA694u, func_08BAA694, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_default_object_pair_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_default_object_pair_is_ready)) != 0u) {
        g_default_object_pair = methods_08CC1B48;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_default_object_pair_is_ready));
    }
    return &g_default_object_pair;
}

// call_method_on_each_with_args(out, begin, end, functor): for_each over the circular list that starts at *begin and ends at *end (the next element of e is *(e + 4)); each element e runs the
// pointer-to-member function {functor[2], functor[3]} (adjust bit 0: virtual, so functor[2] is an offset into the vtable) on e + (adjust >> 1) with (functor[0], functor[1]); the functor's four
// words are then copied to out. v0 = out.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the plain (non-virtual) form of the pointer to member (adjust bit 0 clear: v1 stays the function word), and an element 0 (`movz`: the next pointer is read from address 0). The compared cases walk non-empty lists with the virtual form.
GT_FUNCTION(0x08BAA778u, call_method_on_each_with_args, Word, (Game &game, Ptr<Object_08BAA778> out, Ptr<Object_08BAA778_1> begin, Ptr<Object_08BAA778_2> end_pointer, Ptr<Object_08BAA778_3> functor)) {
    GT_FRAME(0x30u);
    u32 element = begin->element;
    const u32 end = end_pointer->f0;
    const u32 adjust = functor->adjust;
    const u32 second = functor->f4;
    const u32 first = functor->f0;
    const u32 function_word = functor->function_word;
    low_word_before(game, element);
    if (element != end) {
        for (;;) {
            const Ptr<Object_08BAA778_receiver> receiver = element + static_cast<u32>((static_cast<s32>(adjust) >> 1));
            const u32 function = (adjust & 1u) != 0u ? word(game, receiver->function_base + function_word) : function_word;
            call_address(game, function, {receiver, first, second});
            const u32 next = word(game, element == 0u ? 0u : element + 4u);
            if (next == end) break;
            element = next;
        }
    }
    out->f4 = second;
    out->f0 = first;
    out->function_word = function_word;
    out->fC = adjust;
    return out;
}

GT_FUNCTION(0x08BAAA28u, func_08BAAA28, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B60;
    return methods_08CC1B60;
}

GT_FUNCTION(0x08BAAA38u, func_08BAAA38, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B60;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAAA48u, func_08BAAA48, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B30;
    return methods_08CC1B30;
}

GT_FUNCTION(0x08BAAA58u, func_08BAAA58, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1B30;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAAA68u, Class_08CC1A10_get_current_group_item_member, Word, (Game &game, Ptr<Object_088CE240> self, u32 index)) {
    // Address of a 0xAC-byte item of the current group's vector, or 0.
    const u32 group = self->f100.f8;
    const Ptr<Object_08BAAA68_record> record = self + (group << 4) + (group << 6) + 0x10;
    u32 item = 0;
    if (static_cast<s32>(group) >= 0 && record != 0 && static_cast<s32>(index) >= 0) {
        const u32 end = record->end;
        const Ptr<Object_08BAAA68_begin> begin = record->begin;
        const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 2) * 0x2FA0BE83u;
        if (static_cast<s32>(index) < static_cast<s32>(count)) item = begin + index * 0xAC + 0xA4;
    }
    return item;
}

// ---- 0x08BAAAE0 ----
// (a0, a1, a2) = source begin / source end / destination: copies 0xAC-byte records (0xA4 payload bytes, 0x08CC3528 at
// +0xA4, the source's +0xA8 word at +0xA8) until the source reaches its end; a null destination only advances. The
// original's lwl/lwr half copies blocks, which is the same bytes as the word copy below. v0 = the final destination.
GT_FUNCTION(0x08BAAAE0u, copy_record_range_wordwise, Void, (Game &game, Ptr<Object_08BAAAE0> source_begin, Ptr<Object_08BAA4E0_1> source_end, Ptr<Object_08BAAAE0_2> destination)) {
    Ptr<Object_08BAAAE0> source = source_begin;
    if (source_begin != source_end) {
        do {
            if (destination != 0u) {
                for (u32 offset = 0u; offset <= 0xA0u; offset += 4u)
                    put(game, destination + offset, word(game, source + offset));
                const u32 carried = source->fA8;
                destination->method_table = methods_08CC3528;
                destination->fA8 = carried;
            }
            ++source;
            ++destination;
        } while (source != source_end);
    }
}

// last word handled separately, then advances the cursor through 0x08BAAD78. Returns the original a1.
GT_FUNCTION(0x08BAAD9Cu, erase_record_range_set_vtables, Void, (Game &game, Ptr<Object_08BAAD9C> self, Ptr<Object_08BAA4E0> destination, Ptr<Object_08BAAD78_1> source)) {
    GT_FRAME(0x20u);
    // the distance in elements of 172 bytes; the product wraps, so it is made of unsigned numbers
    const u32 count = static_cast<u32>(static_cast<s32>(self->end - source) >> 2) * 0x2FA0BE83u;
    const s32 records = static_cast<s32>(count);
    Ptr<Object_08BAA4E0> to = destination;
    Ptr<Object_08BAAD78_1> from = source;
    for (s32 i = 0; i < records; ++i) {
        for (u32 k = 0u; k < 0xA0u; k += 4u) put(game, to + k, word(game, from + k));
        to->fA0 = from->fA0;
        to->fA8 = from->fA8;
        ++from;
        ++to;
    }
    set_record_vtables_2(game, to, pointer_cast<Object_08BAAD78_1>(self->end));
    self->end = self->end - ((source - destination) & ~3u);
}

// Copies a run of 0xAC-byte records: each record moves 0xA0 bytes in 0x10-byte pieces plus one trailing word,
// word by word when both pointers are word-aligned and byte by byte (the original's unaligned `swl`/`swr`
// pair) when they are not, and then gets the type word 0x08CC3528 at +0xA4 with the source's +0xA8 word.
// Answers the advanced destination pointer.
GT_FUNCTION(0x08BAAFC8u, copy_record_range_conditional_alignment, Word, (Game &game, Ptr<Object_08BAA4E0_1> source, u32 source_end, Ptr<Object_08BAA4E0> destination)) {
    if (source == source_end) {
        return destination;
    }
    Ptr<Object_08BAA4E0_1> cursor = source;
    Ptr<Object_08BAA4E0> output = destination;
    do {
        if (output != 0u) {
            const bool unaligned = ((cursor | output) & 0x3u) != 0u;
            // an unaligned 32-bit store is the original's `swl`/`swr` pair: four bytes, little-endian
            auto store_word = [&](u32 to, u32 value) {
                if (unaligned) {
                    for (unsigned byte = 0; byte < 4u; ++byte) put8(game, to + byte, value >> (byte * 8u));
                } else {
                    put(game, to, value);
                }
            };
            u32 from = cursor;
            u32 to = output;
            for (;;) {
                const u32 first = word(game, from);
                const u32 second = word(game, from + 0x4u);
                const u32 third = word(game, from + 0x8u);
                const u32 fourth = word(game, from + 0xCu);
                store_word(to, first);
                store_word(to + 0x4u, second);
                store_word(to + 0x8u, third);
                store_word(to + 0xCu, fourth);
                from += 0x10u;
                to += 0x10u;
                if (from == cursor + 0xA0u) break;
            }
            store_word(to, word(game, from));
            output->method_table = methods_08CC3528;
            output->fA8 = cursor->fA8;
        }
        ++cursor;
        ++output;
    } while (cursor != source_end);
    return output;
}

GT_FUNCTION(0x08BAB0A0u, insert_n_records, Void, (Game &game, Ptr<Object_08BAAD9C> self, Ptr<Object_08BAA4E0_1> position, u32 count, Ptr<Object_08BAACA0_2> value)) {
    GT_FRAME(0x100u);
    GT_LOCAL(u32, local_8, 8u);
    if (count == 0u) return;
    const Ptr<Object_08BAA4E0_1> finish = self->end;
    const u32 capacity = self->capacity;
    if (((static_cast<u32>(static_cast<s32>(((capacity - finish))) >> 2) * 0x2FA0BE83u) < count)) {
        // No room after `finish`: rebuild the vector with room for max(existing, count) more elements.
        const Ptr<Object_08BAA4E0> begin = self->begin;
        const u32 existing = (static_cast<u32>(static_cast<s32>(((finish - begin))) >> 2) * 0x2FA0BE83u);
        local_8 = existing;
        if (0x017D05F4u - existing < count) throw_length_error(game, text_08CA0758);
        const u32 wanted = existing + (existing < count ? count : existing);
        u32 new_bytes = 0u;
        Ptr<Object_08BAA4E0> new_begin = 0u;
        if (wanted < existing || wanted != 0u) {
            new_bytes = wanted < existing ? 0xFFFFFFF0u : wanted * 0xACu;
            new_begin = static_cast<u32>(gt_libc_malloc(game, new_bytes));
        }
        const u32 source = self->begin;
        const Ptr<Object_08BAA4E0> middle = copy_record_range_conditional_alignment(game, pointer_cast<Object_08BAA4E0_1>(Ptr<Object_08BAA4E0>(source)), position, new_begin);
        construct_record_copies_skip_null(game, middle, count, value);
        // The third range's destination is the first copy's end plus the inserted run (s0 still holds the first result).
        // Its end is `self->f4` as it is now, after the calls.
        const Ptr<Object_08BAA4E0_1> third = copy_record_range_conditional_alignment(game, position, self->end, middle + count * 0xACu);
        set_record_vtables(game, self->begin, self->end);
        const u32 end_value = new_begin + new_bytes;
        if (self->begin != 0u) gt_libc_free(game, self->begin);
        self->capacity = end_value;
        self->end = third;
        self->begin = new_begin;
        return;
    }
    // Room enough: the temporary element is a copy of `value` whose +0xA4 word is the empty static.
    const u32 temporary = frame.at(0xCu);
    for (u32 offset = 0u; offset != 0xA0u; offset += 0x10u) {
        for (u32 index = 0u; index != 4u; ++index)
            put(game, temporary + offset + 4u * index, word(game, value + offset + 4u * index));
    }
    put(game, temporary + 0xA0u, value->fA0);
    const u32 tail_words = static_cast<u32>(static_cast<s32>((finish - position)) >> 2);  // s5, the tail in words
    const u32 after = (static_cast<u32>(static_cast<s32>(((finish - position))) >> 2) * 0x2FA0BE83u);
    put(game, frame.at(0xB0u), methods_08CC3528);
    put(game, temporary + 0xA8u, value->fA8);
    if (count >= after) {
        // The tail is shorter than the inserted run: fill past the end, then move the tail after it.
        construct_record_copies(game, finish, count - after, temporary);
        const Ptr<Object_08BAA4E0_1> middle = self->end + (count - after) * 0xACu;
        self->end = middle;  // stored before the move (the `sw` in the jal's delay slot)
        copy_record_range_unaligned(game, pointer_cast<Object_08BAABC8>(position), finish, pointer_cast<Object_08BAABC8_2>(middle));
        const Ptr<Object_08BAA4E0_1> new_finish = self->end + tail_words * 4u;
        self->end = new_finish;
        fill_record_rows_from_value(game, pointer_cast<Object_08BAA70C>(position), finish, temporary);
    } else {
        // The tail covers the inserted run: move it forward first, then fill the gap.
        copy_record_range_wordwise(game, finish - count * 0xACu, finish, pointer_cast<Object_08BAAAE0_2>(finish));
        const u32 split = finish - count * 0xACu;
        const u32 moved = (static_cast<u32>(static_cast<s32>(((split - position))) >> 2) * 0x2FA0BE83u);
        self->end = self->end + count * 0xACu;
        // Backward copy of the elements before the split, one whole element per step.
        u32 source = split - 0xACu;
        u32 destination = finish - 0xACu;
        s32 remaining = static_cast<s32>(moved);
        while (remaining > 0) {  // `blez`: an end that is not a whole element can make this negative
            for (u32 offset = 0u; offset != 0xA0u; offset += 0x10u) {
                for (u32 index = 0u; index != 4u; ++index)
                    put(game, destination + offset + 4u * index, word(game, source + offset + 4u * index));
            }
            Ptr<Object_08BAB0A0_destination>(destination)->fA0 = Ptr<Object_08BAB0A0_source>(source)->fA0;
            Ptr<Object_08BAB0A0_destination>(destination)->fA8 = Ptr<Object_08BAB0A0_source>(source)->fA8;
            source -= 0xACu;
            destination -= 0xACu;
            --remaining;
        }
        fill_record_rows_from_value(game, pointer_cast<Object_08BAA70C>(position), position + count * 0xACu, temporary);
    }
    put(game, frame.at(0xB0u), methods_08CC1AA8);
}

// 0x08BAB554 (a0 = object): the destructor. Vtable 0x08CC1A10 at +0; the three 0x50-byte records from +0x10
// (ignored when the object is at 0xFFFFFFF0) run set_record_vtables(word(+0x40), word(+0x44), sp) and release their
// +0x40 through gt_libc_free; the member at +0xC gets its virtual 0 (a1 = the word at +8) and both slots are
// cleared; the vtable 0x08CBF368 goes to +0 and the tail call operator_delete(a0) ends it.
GT_FUNCTION(0x08BAB554u, Class_08CC1A10_destroy_and_free, Void, (Game &game, Ptr<Object_088CE240> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC1A10;
    const Ptr<Object_08BAB554_first> first = address_of(self->f10[0u]);
    const Ptr<Object_08889BB4> slot = address_of(self->f8);
    if (first != 0u && first != self + 0x100u) {
        u32 record = self + 0x100u;
        u32 counter = 3u;
        for (;;) {
            record -= 0x50u;
            set_record_vtables(game, Ptr<Object_08B1C2BC>(record)->f40, Ptr<Object_08B1C2BC>(record)->f44);
            const u32 member = Ptr<Object_08B1C2BC>(record)->f40;
            if (member != 0u) gt_libc_free(game, member);
            if (--counter == 0u) break;
        }
    }
    const Ptr<Object_08BBB6C8> member = slot->deleter;
    if (member != 0u) {
        call_pointer(game, *member->method_table, {member, self->f8.f0});
        slot->deleter = 0u;
        self->f8.f0 = 0u;
    }
    self->method_table = methods_08CBF368;
    // A plain jal, not a tail jump: the epilogue follows it, so the callee runs with the frame still allocated.
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAB624u, Class_08CC1C48_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1C48;
    return methods_08CC1C48;
}

GT_FUNCTION(0x08BAB634u, Class_08CC1C48_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1C48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAB644u, func_08BAB644, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB64Cu, func_08BAB64C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BAB654u, func_08BAB654, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB65Cu, func_08BAB65C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB664u, func_08BAB664, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB66Cu, func_08BAB66C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB674u, func_08BAB674, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB67Cu, func_08BAB67C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB684u, func_08BAB684, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB68Cu, func_08BAB68C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB694u, func_08BAB694, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB69Cu, func_08BAB69C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6A4u, func_08BAB6A4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6ACu, func_08BAB6AC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6B4u, func_08BAB6B4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6BCu, func_08BAB6BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6C4u, func_08BAB6C4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6CCu, func_08BAB6CC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6D4u, func_08BAB6D4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6DCu, func_08BAB6DC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6E4u, func_08BAB6E4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6ECu, func_08BAB6EC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6F4u, func_08BAB6F4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB6FCu, func_08BAB6FC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB704u, func_08BAB704, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB70Cu, func_08BAB70C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB714u, func_08BAB714, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB71Cu, func_08BAB71C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB724u, func_08BAB724, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB72Cu, func_08BAB72C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB734u, func_08BAB734, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB73Cu, func_08BAB73C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB744u, func_08BAB744, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB74Cu, func_08BAB74C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB754u, func_08BAB754, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB75Cu, func_08BAB75C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB764u, func_08BAB764, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB76Cu, func_08BAB76C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB774u, func_08BAB774, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB77Cu, func_08BAB77C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB784u, func_08BAB784, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB78Cu, func_08BAB78C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB794u, func_08BAB794, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB79Cu, func_08BAB79C, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7A4u, func_08BAB7A4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7ACu, func_08BAB7AC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7B4u, func_08BAB7B4, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7BCu, func_08BAB7BC, Void, (Game &)) {
}

GT_FUNCTION(0x08BAB7C4u, func_08BAB7C4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D30;
    return methods_08CC1D30;
}

GT_FUNCTION(0x08BAB7D4u, func_08BAB7D4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D30;
    operator_delete(game, self);
}

// Deletes a1: its base and members, then the memory.
GT_FUNCTION(0x08BAB7E4u, Class_08CC1D18_destroy_and_delete, Void, (Game &game, Ptr<u32>, Ptr<Object_0888EA68> self)) {
    {
        GT_FRAME(0x10u);
        if (self == 0u) return;
        release_loaded_objects(game, self);
        release_object_and_payload(game, address_of(self->array));
        release_handle_2(game, address_of(self->block));
        release_owned_object(game, address_of(self->front_part));
    }
    operator_delete(game, self);
}

// 0x08BAB840
GT_FUNCTION(0x08BAB840u, func_08BAB840, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (s8_at(game, &g_singleton_object_is_ready) == 0 && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_singleton_object_is_ready))) != 0u) {
        g_singleton_object = methods_08CC1D18;
        cxa_guard_release(game, &g_singleton_object_is_ready);
    }
    return &g_singleton_object;
}

GT_FUNCTION(0x08BAB8B8u, func_08BAB8B8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D30;
    return methods_08CC1D30;
}

GT_FUNCTION(0x08BAB8C8u, func_08BAB8C8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D30;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAB8D8u, func_08BAB8D8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D60;
    return methods_08CC1D60;
}

GT_FUNCTION(0x08BAB8E8u, func_08BAB8E8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D60;
    operator_delete(game, self);
}

// Deletes a1: clears it when in use, destroys its members, then the memory.
GT_FUNCTION(0x08BAB8F8u, Class_08CC1D48_destroy_and_free_object, Void, (Game &game, Ptr<u32>, Ptr<Object_08891650> self)) {
    {
        GT_FRAME(0x10u);
        if (self == 0u) return;
        const Ptr<Object_0880D054_2> used = self->buffer;
        if (used != 0u) clear_and_free_data(game, self);
        delete_owned_objects(game, address_of(self->owned_objects));
        func_0888F3E0(game);
    }
    operator_delete(game, self);
}

// 0x08BAB954
GT_FUNCTION(0x08BAB954u, func_08BAB954, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75E98 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75E98)) != 0u) {
        g_08D75EA0 = methods_08CC1D48;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75E98));
    }
    return &g_08D75EA0;
}

GT_FUNCTION(0x08BAB9CCu, func_08BAB9CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D60;
    return methods_08CC1D60;
}

GT_FUNCTION(0x08BAB9DCu, func_08BAB9DC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D60;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BAB9ECu, func_08BAB9EC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D90;
    return methods_08CC1D90;
}

GT_FUNCTION(0x08BAB9FCu, func_08BAB9FC, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D90;
    operator_delete(game, self);
}

// Deletes a non-null object: destroys the member at +4 and frees it.
GT_FUNCTION(0x08BABA0Cu, Class_08CC1D78_destroy_and_free, Void, (Game &game, Ptr<u32>, u32 object)) {
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        LightMutex_delete_mutex(game, object + 0x4u);
    }
    operator_delete(game, object);
}

// 0x08BABA50
GT_FUNCTION(0x08BABA50u, func_08BABA50, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (g_08D75EA8 == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_08D75EA8)) != 0u) {
        g_08D75EB0->method_table = methods_08CC1D78;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_08D75EA8));
    }
    return &g_08D75EB0;
}

GT_FUNCTION(0x08BABAC8u, func_08BABAC8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D90;
    return methods_08CC1D90;
}

GT_FUNCTION(0x08BABAD8u, func_08BABAD8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1D90;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABAE8u, func_08BABAE8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DC0;
    return methods_08CC1DC0;
}

GT_FUNCTION(0x08BABAF8u, func_08BABAF8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABB08u, func_08BABB08, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08BABB88u, func_08BABB88, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DC0;
    return methods_08CC1DC0;
}

GT_FUNCTION(0x08BABB98u, func_08BABB98, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABBA8u, func_08BABBA8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DF0;
    return methods_08CC1DF0;
}

GT_FUNCTION(0x08BABBB8u, func_08BABBB8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DF0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABBC8u, func_08BABBC8, Void, (Game &game, u32, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08BABC48u, func_08BABC48, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DF0;
    return methods_08CC1DF0;
}

GT_FUNCTION(0x08BABC58u, func_08BABC58, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1DF0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABC68u, func_08BABC68, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08BABC70u, func_08BABC70, Void, (Game &)) {
}

GT_FUNCTION(0x08BABC78u, func_08BABC78, Void, (Game &)) {
}

GT_FUNCTION(0x08BABC80u, func_08BABC80, Void, (Game &)) {
}

GT_FUNCTION(0x08BABC88u, func_08BABC88, Word, (Game &game, Ptr<Object_08BABC88> self)) {
    return self->f50;
}

// add_packed_value_to_halfword(self, p): the signed half at p += read_packed_halfword(self, p).
GT_FUNCTION(0x08BABD2Cu, add_packed_value_to_halfword, Void, (Game &game, Ptr<Object_08894B70> self, Ptr<u16> p)) {
    const u32 before = static_cast<u32>(static_cast<s32>(static_cast<s16>(*p)));
    GT_FRAME(0x10u);
    const u32 delta = read_packed_halfword(game, self);
    *p = before + delta;
}

GT_FUNCTION(0x08BABD64u, func_08BABD64, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1F48;
    return methods_08CC1F48;
}

GT_FUNCTION(0x08BABD74u, func_08BABD74, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1F48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABD84u, func_08BABD84, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08BABE04u, func_08BABE04, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1F48;
    return methods_08CC1F48;
}

GT_FUNCTION(0x08BABE14u, func_08BABE14, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC1F48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABE24u, func_08BABE24, Word, (Game &game, Ptr<Object_08895E74> self)) {
    return self->fFC;
}

GT_FUNCTION(0x08BABE2Cu, func_08BABE2C, Void, (Game &game, Ptr<Object_08895E74> self)) {
    self->fFC = 0u;
}

GT_FUNCTION(0x08BABE34u, func_08BABE34, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2008;
    return methods_08CC2008;
}

GT_FUNCTION(0x08BABE44u, func_08BABE44, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2008;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABE54u, func_08BABE54, Void, (Game &game, Ptr<u32>, u32 ptr)) {
    operator_delete(game, ptr);
}

GT_FUNCTION(0x08BABED4u, func_08BABED4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2008;
    return methods_08CC2008;
}

GT_FUNCTION(0x08BABEE4u, func_08BABEE4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2008;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABEF4u, func_08BABEF4, Void, (Game &)) {
}

GT_FUNCTION(0x08BABF40u, Class_08CC2020_destroy, Word, (Game &game, Ptr<Object_08BABEFC> self)) {
    self->method_table = methods_08CC2020;
    {
        GT_FRAME(0x10u);
        release_held_object_2(game, address_of(self->held_object));
    }
    self->method_table = methods_08CC3E60;
    return methods_08CC3E60;
}

GT_FUNCTION(0x08BABF80u, Class_08CC20E8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC20E8;
    return methods_08CC20E8;
}

GT_FUNCTION(0x08BABF90u, Class_08CC20E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC20E8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08BABFA0u, func_08BABFA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFA8u, func_08BABFA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFB0u, func_08BABFB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFB8u, func_08BABFB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFC0u, func_08BABFC0, Void, (Game &)) {
}

GT_FUNCTION(0x08BABFC8u, func_08BABFC8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFD0u, func_08BABFD0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFD8u, func_08BABFD8, Void, (Game &)) {
}

GT_FUNCTION(0x08BABFE0u, func_08BABFE0, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08BABFE8u, func_08BABFE8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BABFF0u, func_08BABFF0, Void, (Game &)) {
}

GT_FUNCTION(0x08BABFF8u, Class_08CC2158_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CC2158;
    return methods_08CC2158;
}

} // namespace gt::game
