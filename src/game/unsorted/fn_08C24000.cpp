// Functions from 08C24000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C24234u, func_08C24234, Word, (Game &)) {
    return data_08C8ED5C;
}

GT_FUNCTION(0x08C24240u, func_08C24240, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2430Cu, func_08C2430C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2431Cu, Class_08CD36E0_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2441Cu, register_member_object, Void, (Game &game, Ptr<Object_08808D54> holder, u32 table, Ptr<Object_08C2441C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C24358_2, local_0, 0u);
    GT_LOCAL(Object_08C24358_3, local_8, 8u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8ED90;
    const u32 static_lo = method_08C8ED8C[0u];
    local_8.high = arg_hi;
    local_8.low = arg_lo;
    local_0.f0 = static_lo;
    local_0.high = static_hi;
    func_08C24358(game, holder, table, &local_0, &local_8);
}

GT_FUNCTION(0x08C24464u, hUByte_empty_text, Word, (Game &)) {
    return table_08C8EDDC;
}

GT_FUNCTION(0x08C24470u, hUByte_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24478u, hUByte_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C24480u, hUByte_number_rank, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C24488u, func_08C24488, Word, (Game &game)) {
    return g_08CDF7EC;
}

GT_FUNCTION(0x08C24494u, hUByte_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C2449Cu, hUByte_byte_count, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C244A4u, hUByte_get_class, Word, (Game &game, Ptr<hUByte> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hUByte_the_class(game);
    return value;
}

GT_FUNCTION(0x08C244C0u, hUShort_empty_text, Word, (Game &)) {
    return table_08C8EDDC;
}

GT_FUNCTION(0x08C244CCu, hUShort_object_size, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C244D4u, hUShort_is_simple_value, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C244DCu, hUShort_number_rank, Word, (Game &)) {
    return 3u;
}

GT_FUNCTION(0x08C244E4u, func_08C244E4, Word, (Game &game)) {
    return g_08CDF7E8;
}

GT_FUNCTION(0x08C244F0u, hUShort_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C244F8u, hUShort_byte_count, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C24500u, hUShort_get_class, Word, (Game &game, Ptr<hUShort> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hUShort_the_class(game);
    return value;
}

GT_FUNCTION(0x08C2451Cu, func_08C2451C, Word, (Game &)) {
    return table_08C8EDDC;
}

GT_FUNCTION(0x08C24528u, func_08C24528, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C245C0u, hUByte_assign_from_value, Word, (Game &game, Ptr<hUByte> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

GT_FUNCTION(0x08C245F0u, hUShort_assign_from_value, Word, (Game &game, Ptr<hUShort> self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

// 0x08C246E4 (a0 = a string object, a1 = a haystack, a2 = a start index, a3 = a needle): walk back from
// min(a2, length - 1) at most that many steps plus one, calling find_byte_in_memory(haystack, the string's signed byte,
// needle); the index of the first zero answer is the return, else -1. An empty string answers -1 at once.
GT_FUNCTION(0x08C246E4u, find_last_not_of_2, Word, (Game &game, Ptr<Object_08C246E4> holder, Ptr<u8> haystack, Ptr<u8> start, u32 needle)) {
    GT_FRAME(0x20u);
    const u32 length = word(game, holder->f0 - 0xCu);
    if (length == 0u) {
        return 0xFFFFFFFFu;
    }
    const Ptr<u8> highest = length - 1u;
    const Ptr<u8> steps = start < highest ? start : highest;
    u32 index = steps;
    for (u32 step = 0u;; ++step) {
        const u32 text = holder->f0;
        const u32 found = find_byte_in_memory(game, haystack, static_cast<u32>(static_cast<s32>(static_cast<s8>(Ptr<u8>{index}[text]))), needle);
        if (found == 0u) {
            return index;
        }
        if (step == steps) {
            return 0xFFFFFFFFu;
        }
        index -= 1u;
    }
}

// `self->f0` = what create_chars_from_range returns for `begin` and `end`; create_chars_from_bytes does the same with `end + begin` as the end.
GT_FUNCTION(0x08C2486Cu, construct_substring_from_character_range, Void, (Game &game, Ptr<Object_08C2486C> self, Ptr<u8> begin, u32 end, u32)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> found = create_chars_from_range(game, begin, end);
    self->f0 = found;
}

GT_FUNCTION(0x08C248A0u, func_08C248A0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C248B0u, Class_08CD3948_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C249B0u, register_member_object_2, Word, (Game &game, Ptr<Object_08808D54> holder, u32 symbol, Ptr<Object_08C249B0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C248EC_2, local_0, 0u);
    GT_LOCAL(Object_08C248EC_3, local_8, 8u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8EE04;
    const u32 static_lo = method_08C8EE00[0u];
    local_8.high = arg_hi;
    local_8.low = arg_lo;
    local_0.low = static_lo;
    local_0.high = static_hi;
    return func_08C248EC(game, holder, symbol, &local_0, &local_8);
}

// 0x08C24A38: copies (a1 - a0) bytes from a0 to a2, skipping a null destination; v0 = a2 + (a1 - a0).
GT_FUNCTION(0x08C24A38u, copy_bytes_skipping_null, Word, (Game &game, Ptr<u8> src, u32 end, Ptr<u8> dst)) {
    if (src != end) {
        const u32 out_end = dst + (end - src);
        while (dst != out_end) {
            if (dst != 0u) {
                const u32 value = *src;
                *dst = value;
            }
            ++src;
            ++dst;
        }
    }
    return dst;
}

// 0x08C24A70 (a0 = owner, a1 = begin, a2 = end): moves [end, word(owner+4)) down to begin with 0x08B79BAC(begin, end,
// word(owner+4) - end), then 0x08C24A18(begin + that length, word(owner+4), sp); the count at +4 drops by (end - begin);
// v0 = begin.
GT_FUNCTION(0x08C24A70u, erase_byte_range_2, Word, (Game &game, Ptr<Object_08C24A70> owner, Ptr<u8> begin, Ptr<u8> end)) {
    GT_FRAME(0x30u);
    const u32 moved = end - begin;
    const u32 remaining = owner->f4 - end;
    gt_libc_memmove(game, begin, end, remaining);
    destroy_byte_range_2(game, address_of(begin[remaining]), owner->f4);
    owner->f4 = owner->f4 - moved;
    return begin;
}

GT_FUNCTION(0x08C24C48u, func_08C24C48, Void, (Game &game, Ptr<Object_08A71B00> self, u32 a1)) {
    func_08AA19C8(game, self, a1);
}

// func_08C24C48(self, &local) and the local's first byte.
GT_FUNCTION(0x08C24C50u, get_queried_first_byte, Word, (Game &game, Ptr<Object_08A71B00> self)) {
    GT_FRAME(0x20u);
    func_08C24C48(game, self, frame.at(0u));
    return u8_at(game, frame.at(0u));
}

GT_FUNCTION(0x08C24C70u, func_08C24C70, Word, (Game &)) {
    return data_08C8EEA0;
}

GT_FUNCTION(0x08C24C7Cu, func_08C24C7C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C24C84u, func_08C24C84, Word, (Game &)) {
    return data_08C8EEA8;
}

GT_FUNCTION(0x08C24C90u, func_08C24C90, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C24D5Cu, func_08C24D5C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C24D6Cu, Class_08CD39D0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C24E6Cu, construct_node_with_static_pair, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C24E6C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8EEC0;
    const u32 static_lo = method_08C8EEBC[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    construct_node(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C24EB4u, func_08C24EB4, Word, (Game &)) {
    return data_08C8EFFC;
}

GT_FUNCTION(0x08C24EC0u, func_08C24EC0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24EC8u, func_08C24EC8, Word, (Game &)) {
    return data_08C8F000;
}

GT_FUNCTION(0x08C24ED4u, func_08C24ED4, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24EDCu, func_08C24EDC, Word, (Game &)) {
    return data_08C8F004;
}

GT_FUNCTION(0x08C24EE8u, func_08C24EE8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C24EF0u, func_08C24EF0, Word, (Game &)) {
    return data_08C8F008;
}

GT_FUNCTION(0x08C24EFCu, func_08C24EFC, Word, (Game &)) {
    return 28u;
}

// release_symbol_range(first, last): Symbol_release(p) for each word-sized element p in [first, last).
// Branches the routes do not take (checked against the asm by hand): an empty range (returns).
GT_FUNCTION(0x08C24F04u, release_symbol_range, Void, (Game &game, Ptr<u32> first, u32 last)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        Symbol_release(game, p);
        p += 4u;
    } while (last != p);
}

// Symbol_copy for each word from `first` up to `end`, with the word at the same position from `out`; a null place is skipped
GT_FUNCTION(0x08C2516Cu, copy_construct_symbols, Void, (Game &game, Ptr<u32> first, u32 end, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    u32 source = first;
    u32 dest = out;
    if (source != end) {
        do {
            const Ptr<u32> element = source;
            source += 4u;
            if (dest != 0u) Symbol_copy(game, dest, element);
            dest += 4u;
        } while (source != end);
    }
}

// fill_construct_symbols_2(dest, count, value): `count` times Symbol_copy(p, value), p from dest advancing by 4, a null p skipped.
GT_FUNCTION(0x08C251D0u, fill_construct_symbols_2, Void, (Game &game, u32 p, u32 count, Ptr<u32> value)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    u32 done = 0u;
    do {
        ++done;
        if (p != 0u) Symbol_copy(game, p, value);
        p += 4u;
    } while (count != done);
}

// Symbol_copy for each word from `first` up to `end`, with the word at the same position from `out`; a null place is skipped
GT_FUNCTION(0x08C25238u, copy_construct_symbols_2, Void, (Game &game, Ptr<u32> first, u32 end, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    u32 source = first;
    u32 dest = out;
    if (source != end) {
        do {
            const Ptr<u32> element = source;
            source += 4u;
            if (dest != 0u) Symbol_copy(game, dest, element);
            dest += 4u;
        } while (source != end);
    }
}

// 0x08C252FC (a0 = this vector of words, a1 = other): the vector copy assignment. Words are copied with 0x08A6A23C(dest, source);
// when the other has more elements than this one has room for, a new block is allocated (0x08A5BC20(bytes, 4)), filled by
// 0x08C250A0, the old range destroyed (0x08C24F04) and freed (0x08A5BC54); otherwise the elements are copied over this one's and
// the rest is constructed (0x08C250A0) or the surplus destroyed (0x08C24F98). End pointer = begin + count * 4. v0 = this.
GT_FUNCTION(0x08C252FCu, copy_assign_symbol_vector, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A75D88_1> other)) {
    GT_FRAME(0x30u);
    if (other == self) return;
    u32 source = other->begin;
    const u32 source_end = other->end;
    const u32 count = static_cast<u32>(static_cast<s32>(source_end - source) >> 2);
    const u32 room = static_cast<u32>(static_cast<s32>(self[2u] - *self) >> 2);
    u32 bytes;
    if (room < count) {
        bytes = count << 2;
        const Ptr<Object_08838DA8_1> block = allocate_memory(game, bytes, 4u);
        copy_construct_symbol_range(game, source, source_end, block);
        release_symbol_range(game, *self, self[1u]);
        const Ptr<Object_08838DA8_1> old = *self;
        if (old != 0u) free_memory(game, old);
        self[2u] = block + bytes;
        *self = block;
    } else {
        const u32 size = static_cast<u32>(static_cast<s32>(self[1u] - *self) >> 2);
        if (size >= count) {
            u32 destination = *self;
            for (u32 index = 0u; static_cast<s32>(count) > 0 && index != count; ++index) {
                assign_reference_2(game, destination, source);
                source += 4u;
                destination += 4u;
            }
            release_symbol_range_2(game, destination, self[1u]);
        } else {
            u32 destination = *self;
            if (static_cast<s32>(size) > 0) {
                for (u32 index = 0u; index != size; ++index) {
                    assign_reference_2(game, destination, source);
                    source += 4u;
                    destination += 4u;
                }
                source = other->begin;
            }
            const u32 rest = (self[1u] - *self) & ~3u;
            copy_construct_symbol_range(game, source + rest, other->end, self[1u]);
        }
        bytes = count << 2;
    }
    self[1u] = *self + bytes;
}

GT_FUNCTION(0x08C258E4u, hObject_empty_text, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C258F0u, hObject_object_size, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C258F8u, hObject_get_class, Word, (Game &game, Ptr<Object_0881C378> self)) {
    const Ptr<Object_089BA6E8_2> value = self->class_object;
    if (value == 0u) return hObject_the_class(game);
    return value;
}

GT_FUNCTION(0x08C25914u, hByteStream_empty_text, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25920u, hByteStream_object_size, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C25928u, hByteStream_has_bytes, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C25930u, hByteStream_get_class, Word, (Game &game, Ptr<hByteStream> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hByteStream_the_class(game);
    return value;
}

GT_FUNCTION(0x08C2594Cu, func_08C2594C, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25958u, func_08C25958, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25960u, func_08C25960, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C2596Cu, func_08C2596C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25974u, func_08C25974, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25980u, func_08C25980, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25988u, func_08C25988, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25994u, func_08C25994, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2599Cu, func_08C2599C, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C259A8u, func_08C259A8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259B0u, func_08C259B0, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C259BCu, func_08C259BC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259C4u, func_08C259C4, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C259D0u, func_08C259D0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259D8u, func_08C259D8, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C259E4u, func_08C259E4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C259ECu, func_08C259EC, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C259F8u, func_08C259F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25A00u, func_08C25A00, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25A0Cu, func_08C25A0C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25A14u, func_08C25A14, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25A20u, func_08C25A20, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C25A28u, func_08C25A28, Word, (Game &)) {
    return data_empty_text_18;
}

GT_FUNCTION(0x08C25A34u, func_08C25A34, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C25BFCu, destroy_symbol_keyed_subtree, Void, (Game &game, u32 owner, Ptr<Object_08B5F174> node)) {
    if (node == 0u) return;
    GT_FRAME(0x20u);
    do {
        (void)destroy_symbol_keyed_subtree(game, owner, node->rightmost.f0);
        const Ptr<Object_08B5F174> left = node->leftmost.leftmost;
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)Symbol_release(game, node + 0x10u);
        free_memory(game, node);
        node = left;
    } while (node != 0u);
}

// Class_08CD4080_call_with_key_holders(target, a1, a2, key): two holders on the frame are built from key (Holder_copy_3(&a, key), Holder_copy_3(&b, key + 4)); the target's virtual slot 5 runs with
// (a1, &a, &b) and the holders are destroyed (gt_core_holder_destroy(&b), gt_core_holder_destroy(&a)).
GT_FUNCTION(0x08C25CCCu, Class_08CD4080_call_with_key_holders, Word, (Game &game, Ptr<Object_08C25A28> target, u32 second, u32, Ptr<Object_08C25CCC_3> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, other, 0u);
    Holder_copy_3(game, address_of(first), pointer_cast<u32>(key));
    Holder_copy_3(game, address_of(other), address_of(key->holder));
    call_pointer(game, target->callback, {second, address_of(first), address_of(other)});
    gt_core_holder_destroy(game, &other);
    return gt_core_holder_destroy(game, &first);
}

GT_FUNCTION(0x08C25D4Cu, convert_and_copy_holder, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A84F28(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C26014u, func_08C26014, DoubleWord, (Game &game, Ptr<Object_08C26014> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C2618Cu, func_08C2618C, Word, (Game &game, Ptr<Object_08C25A28> self)) {
    self->method_table = methods_08CD4610;
    return func_08A86D24(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C2619Cu, Class_08CD4080_destroy_and_free, Void, (Game &game, Ptr<Object_08C25A28> self)) {
    self->method_table = methods_08CD4610;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C261D8u, register_member_with_extra_callback, Word, (Game &game, Ptr<Object_08808D54> target, u32 source, u32 extra)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const Ptr<Object_08C25A28> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD42B8_construct(game, address_of(object->method_table), source);
    object->method_table = methods_08CD4080;
    object->callback = extra;
    local_0 = object;
    (void)func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    (void)call_method_with_resolved_value(game, target, &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

GT_FUNCTION(0x08C265FCu, func_08C265FC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C265FC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8F058;
    const u32 static_lo = method_08C8F054[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C264F4(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C26C88u, func_08C26C88, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C26C98u, Class_08CD4038_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C26DDCu, func_08C26DDC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C26DDC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F068;
    const u32 static_lo = method_08C8F064[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C26CD4(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C26E24u, func_08C26E24, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C26E34u, Class_08CD3FF0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C26F78u, func_08C26F78, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C26F78_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F070;
    const u32 static_lo = method_08C8F06C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C26E70(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C26FC0u, func_08C26FC0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C26FD0u, Class_08CD3FA8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C27114u, func_08C27114, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C27114_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F078;
    const u32 static_lo = method_08C8F074[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2700C(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2715Cu, func_08C2715C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2716Cu, Class_08CD3F60_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C272B0u, func_08C272B0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C272B0_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F080;
    const u32 static_lo = method_08C8F07C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C271A8(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C272F8u, func_08C272F8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27308u, Class_08CD3F18_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2744Cu, make_paired_object_with_static_pair, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, Ptr<Object_08C2744C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8F088;
    const u32 static_lo = method_08C8F084[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_paired_object_2(game, self, text, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C27494u, func_08C27494, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C274A4u, Class_08CD3ED0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C275E8u, func_08C275E8, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C275E8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F090;
    const u32 static_lo = method_08C8F08C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C274E0(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C27630u, func_08C27630, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27640u, Class_08CD3E88_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C27784u, func_08C27784, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, Ptr<Object_08C27784_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F098;
    const u32 static_lo = method_08C8F094[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2767C(game, owner, a1, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C277CCu, func_08C277CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C277DCu, Class_08CD3E40_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C27920u, func_08C27920, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, Ptr<Object_08C27920_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8F0A0;
    const u32 static_lo = method_08C8F09C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C27818(game, owner, a1, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C27968u, func_08C27968, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27978u, Class_08CD3DF8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C27ABCu, func_08C27ABC, Void, (Game &game, Ptr<Object_08808D54> owner, u32 a1, Ptr<Object_08C27ABC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F0A8;
    const u32 static_lo = method_08C8F0A4[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C279B4(game, owner, a1, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C27B04u, func_08C27B04, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27B14u, Class_08CD3DB0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// func_XXXXXXXX (pair call A: the pair at STATIC and the pair a2 points to are copied to the stack and CALLEE gets pointers to both.)
GT_FUNCTION(0x08C27C58u, make_object_with_method_pair, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, Ptr<Object_08C27C58_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F0B0;
    const u32 static_lo = method_08C8F0AC[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    make_paired_object_3(game, self, text, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C27CA0u, func_08C27CA0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C27CB0u, Class_08CD3D68_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C27CECu, func_08C27CEC, Word, (Game &)) {
    return data_08C8F168;
}

GT_FUNCTION(0x08C27CF8u, func_08C27CF8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C27D00u, func_08C27D00, Word, (Game &)) {
    return 0u;
}

// func_08C1D198 with other constants:
GT_FUNCTION(0x08C27D08u, func_08C27D08, Word, (Game &game, Ptr<Object_08C27D08> self)) {
    const Ptr<Object_08B5F174> first = word(game, self + 0x28u);
    const Ptr<Object_08B5F174> second = word(game, self + 0x24u);
    return first != second ? 1u : 0u;
}

// Replaces the child at self+0x24 with its successor, after registering a new entry and notifying the child.
GT_FUNCTION(0x08C27E30u, Class_08CD4108_advance_to_next_child, Word, (Game &game, Ptr<Object_08C27D08> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 0xCu);
    GT_LOCAL(u32, argument_value, 4u);
    GT_LOCAL(u32, created, 8u);

    ArrayObject_make(game, &holder, 2u);
    u32 value = holder;
    const Ptr<Object_08B5F174> child = word(game, self + 0x24u);
    const u32 map = Ptr<Object_08C27E30_value>(value)->f14;
    const Ptr<hSymbol> entry = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(entry));
    entry->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(entry->symbol_value), child + 0x10u);
    local_0 = entry;
    Holder_copy(game, &created, address_of(local_0));
    if (map != address_of(created)) gt_core_holder_reset(game, map, created);
    gt_core_holder_destroy(game, &created);

    value = word(game, self + 0x24u);
    const Ptr<Object_08A5D460> target = Ptr<Object_08B5F174>(value)->entry.key;
    if (target == 0u) gt_core_null_object_check(game);
    value = holder;
    const Ptr<Object_08C27E30_table> table = target->method_table;
    const u32 source = Ptr<Object_08C27E30_value_v2>(value)->f14;
    const u32 method = table->method;
    Holder_make_empty(game, address_of(argument_value));
    call_address(game, method, {target, source + 4u, address_of(argument_value)});
    gt_core_holder_destroy(game, &argument_value);

    const Ptr<u32> slot = address_of(self->child_holder);
    if (slot != address_of(holder)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), holder);
    const Ptr<Object_08B5F174> next = func_08B5F16C(game, word(game, self + 0x24u));
    put(game, self + 0x24u, next);
    return gt_core_holder_destroy(game, &holder);
}

} // namespace gt::game
