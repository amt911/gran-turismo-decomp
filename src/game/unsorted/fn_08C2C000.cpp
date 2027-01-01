// Functions from 08C2C000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08C2C1FC (a0 = container, a1 = destination, a2 = source): moves the (end - source)/12 elements from source to destination
// (0x08A6A23C plus the word at +4 and, when the addresses differ, the smart pointer at +8 through 0x08A5BAD8), lets 0x08C2B500
// fix what is left, and shrinks the container's end (+4) by (source - destination) with its low two bits cleared.
// v0 = the entry destination.
GT_FUNCTION(0x08C2C1FCu, erase_record_range_by_moving, Void, (Game &game, Ptr<Object_08C2C1FC> self, Ptr<u32> entry_destination, Ptr<u32> entry_source)) {
    u32 destination = entry_destination;
    u32 source = entry_source;
    GT_FRAME(0x40u);
    const u32 scaled = static_cast<u32>(static_cast<u32>(static_cast<s32>((self->end - entry_source)) >> 2)) * 0xAAAAAAABu;
    const s32 count = static_cast<s32>(scaled);
    for (s32 i = 0; i < count; ++i) {
        assign_reference_2(game, destination, source);
        put(game, destination + 4u, word(game, source + 4u));
        if (destination + 8u != source + 8u) gt_core_holder_reset(game, destination + 8u, word(game, source + 8u));
        destination += 0xCu;
        source += 0xCu;
    }
    destroy_elements_3(game, destination, self->end, frame.at(0u));
    self->end = self->end - ((entry_source - entry_destination) & ~3u);
}

// 0x08C2C4E0 (a0 = first, a1 = last, a2 = source): every 0xC-byte element from first on (stopping at last) gets
// 0x08A6A23C(element, source), the source's word at +4 at +4 and — unless the element's +8 already is the source's —
// the source's word at +8 through 0x08A5BAD8(element + 8, that word). v0 is the last call's answer, or element + 8 when
// the assign was skipped (the `addiu v0` before the branch).
GT_FUNCTION(0x08C2C4E0u, fill_element_range_2, Void, (Game &game, Ptr<u32> first, Ptr<u32> last, Ptr<Object_08C2C4E0_2> source)) {
    GT_FRAME(0x20u);
    if (first == last) return;
    u32 cursor = first;
    do {
        assign_reference_2(game, cursor, address_of(source->reference));
        put(game, cursor + 0x4u, source->reference.f4);
        const Ptr<u32> slot = cursor + 0x8u;
        if (slot != source + 0x8u) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), source->reference.f8);
        cursor += 0xCu;
    } while (cursor != last);
}

//REG HOT116(0x08BE8700u, insert_40byte_element_copies, Word);
// insert_record_copies_3(vector, position, count, value): the libstdc++ vector<12-byte element>::insert(position, count, value) for an
// element {value object +0, word +4, value object +8}. Nothing when count == 0. With room: the value is copied to a frame
// element (Symbol_copy at frame +0xC, word +0x10, Holder_copy_3 at frame +0x14); the elements after the position move up by
// count (copy_record_range_for_tail_shift for the tail, then assign_reference_2 + word + gt_core_holder_reset assignments backwards) or, when fewer follow,
// fill_construct_records / copy_construct_value_word_holder_records; fill_element_range_2 fills; both frame objects are destroyed (gt_core_holder_destroy, Symbol_release). Full:
// size + max(size, count) elements (maximum 0x15555555, throw_length_error(0x08CB1E84) beyond; allocate_memory allocates),
// copy_construct_elements_2 / fill_construct_records_2 / copy_construct_elements_2 build the new range, destroy_elements_2 destroys the old one, free_memory frees it
// and begin / end / capacity are updated.
GT_FUNCTION(0x08C2C56Cu, insert_record_copies_3, Void, (Game &game, Ptr<Object_08C2C1FC> vector, Ptr<u32> position, u32 count, Ptr<Object_08C2C3F0_2> value)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_20, 0x20u);
    local_20 = count;
    if (count == 0u) return;
    const Ptr<u32> end = pointer_cast<u32>(vector->end);
    const u32 room = static_cast<u32>(signed_of(vector->capacity - end) >> 2) * 0xAAAAAAABu;
    if (!(room < count)) {
        const u32 temp = frame.at(0xCu);
        GT_LOCAL(u32, temp_object, 0x14u);
        Symbol_copy(game, temp, address_of(value->symbol));
        put(game, frame.at(0x10u), value->f4);
        Holder_copy_3(game, address_of(temp_object), value + 8u);
        const u32 after = static_cast<u32>(signed_of(end - position) >> 2) * 0xAAAAAAABu;
        if (count < after) {
            const u32 bytes = count * 12u;
            copy_record_range_for_tail_shift(game, end - bytes, end, end);
            const Ptr<Object_08A6A23C_1> source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 2) * 0xAAAAAAABu;
            vector->end = vector->end + bytes;
            if (signed_of(middle) > 0) {
                u32 destination = end;
                u32 source = source_end;
                for (u32 index = 0u; index != middle; ++index) {
                    destination -= 0xCu;
                    source -= 0xCu;
                    assign_reference_2(game, destination, source);
                    put(game, destination + 4u, Ptr<Object_08A6A23C_1>(source)->f4);
                    if (destination + 8u != source + 8u) gt_core_holder_reset(game, destination + 8u, Ptr<Object_08A6A23C_1>(source)->f8);
                }
            }
            fill_element_range_2(game, position, position + bytes, temp);
        } else {
            const u32 before = static_cast<u32>(signed_of(end - position) >> 2);
            fill_construct_records(game, end, count - after, temp);
            const Ptr<u32> new_end = vector->end + (count - after) * 12u;
            vector->end = pointer_cast<Object_08C2B76C_2>(new_end);
            copy_construct_value_word_holder_records(game, position, end, new_end);
            vector->end = vector->end + (before << 2);
            fill_element_range_2(game, position, end, temp);
        }
        gt_core_holder_destroy(game, &temp_object);
        Symbol_release(game, temp);
        return;
    }
    const Ptr<Object_08C2B76C_2> begin = vector->begin;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;
    put(game, frame.at(8u), size);
    if (0x15555555u - size < count) throw_length_error(game, text_08CB1E84);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFFCu;
    if (!(total < size)) bytes = total * 12u;
    const Ptr<Object_08C2B76C_2> block = allocate_memory(game, bytes, 4u);
    const Ptr<u32> front = copy_construct_elements_2(game, vector->begin, position, block);
    fill_construct_records_2(game, front, count, value);
    const Ptr<u32> back = copy_construct_elements_2(game, position, vector->end, front + count * 12u);
    destroy_elements_2(game, pointer_cast<u32>(vector->begin), vector->end, frame.at(0u));
    const Ptr<Object_08C2B76C_2> old_block = vector->begin;
    if (old_block != 0u) free_memory(game, old_block);
    vector->capacity = block + bytes;
    vector->end = pointer_cast<Object_08C2B76C_2>(back);
    vector->begin = block;
}

GT_FUNCTION(0x08C2C8A4u, func_08C2C8A4, Word, (Game &)) {
    return data_08C8F764;
}

GT_FUNCTION(0x08C2C8B0u, func_08C2C8B0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C2C8B8u, func_08C2C8B8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C2C8C0u, hByteData_get_size, Word, (Game &game, Ptr<hByteData> self)) {
    return self->size;
}

GT_FUNCTION(0x08C2C8C8u, hByteData_get_align, Word, (Game &game, Ptr<hByteData> self)) {
    return self->align;
}

GT_FUNCTION(0x08C2C8D0u, hByteData_set_align, Void, (Game &game, Ptr<hByteData> self, u32 value)) {
    self->align = value;
}

GT_FUNCTION(0x08C2C8D8u, func_08C2C8D8, Word, (Game &)) {
    return data_08C8F790;
}

GT_FUNCTION(0x08C2C8E4u, func_08C2C8E4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2C8ECu, func_08C2C8EC, Word, (Game &)) {
    return data_08C8F790;
}

GT_FUNCTION(0x08C2C8F8u, func_08C2C8F8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2C900u, func_08C2C900, Word, (Game &)) {
    return data_08C8F790;
}

GT_FUNCTION(0x08C2C90Cu, func_08C2C90C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2C914u, func_08C2C914, Word, (Game &)) {
    return data_08C8F790;
}

GT_FUNCTION(0x08C2C920u, func_08C2C920, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C2C9C0u, assign_converted_holder, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A983E8(game, &local_0, source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C2CA00u, func_08C2CA00, DoubleWord, (Game &game, Ptr<Object_08C2CA00> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C2D08Cu, func_08C2D08C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C2D09Cu, Class_08CD4418_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE540;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D0D8u, func_08C2D0D8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D0E8u, Class_08CD44F0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D1E8u, create_method_node_with_pair, Word, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C2D1E8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F7B8;
    const u32 static_lo = method_08C8F7B4[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return create_method_node(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2D230u, func_08C2D230, Word, (Game &game, Ptr<Object_08C2C8EC> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C2D240u, Class_08CD44A8_destroy_and_free, Void, (Game &game, Ptr<Object_08C2C8EC> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D384u, register_byte_data_member_pair, Void, (Game &game, Ptr<Object_08808D54> self, u32 text, Ptr<Object_08C2D384_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C2D27C_2, local_0, 0u);
    GT_LOCAL(Object_08C2D27C_3, local_8, 8u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F7C0;
    const u32 static_lo = method_08C8F7BC[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.f4 = static_hi;
    construct_byte_data_property_object(game, self, text, &local_0, &local_8);
}

GT_FUNCTION(0x08C2D3CCu, func_08C2D3CC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D3DCu, Class_08CD4460_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D520u, add_native_method_with_pair, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB21D8, Ptr<Object_08C2D520_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8F7C8;
    const u32 static_lo = method_08C8F7C4[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2D418(game, owner, text_08CB21D8, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2D568u, func_08C2D568, Word, (Game &)) {
    return data_08C8F814;
}

GT_FUNCTION(0x08C2D574u, func_08C2D574, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2D640u, func_08C2D640, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D650u, Class_08CD4538_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D750u, register_object_with_method_pair_2, Void, (Game &game, Ptr<Object_08808D54> holder, u32 table, Ptr<Object_08C2D750_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C2D68C_2, local_0, 0u);
    GT_LOCAL(Object_08C2D68C_3, local_8, 8u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F82C;
    const u32 static_lo = method_08C8F828[0u];
    local_8.f4 = arg_hi;
    local_8.arg_lo = arg_lo;
    local_0.static_lo = static_lo;
    local_0.static_hi = static_hi;
    func_08C2D68C(game, holder, table, &local_0, &local_8);
}

GT_FUNCTION(0x08C2D798u, func_08C2D798, Word, (Game &)) {
    return data_08C8F968;
}

GT_FUNCTION(0x08C2D7A4u, func_08C2D7A4, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2D7ACu, func_08C2D7AC, Word, (Game &)) {
    return data_08C8F968;
}

GT_FUNCTION(0x08C2D7B8u, func_08C2D7B8, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C2D7C0u, Class_08CD4580_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2D7D0u, Class_08CD4580_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// func_XXXXXXXX (vtable_dtor_free): see vtable_dtor_free (vtable, callee, size).
GT_FUNCTION(0x08C2D80Cu, Class_08CD45C8_destroy_and_free, Void, (Game &game, Ptr<Object_08A9718C> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D848u, func_08C2D848, Word, (Game &game, Ptr<Object_08A9718C> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C2D858u, func_08C2D858, Word, (Game &)) {
    return data_08C8F96C;
}

GT_FUNCTION(0x08C2D864u, func_08C2D864, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2D86Cu, func_08C2D86C, Word, (Game &)) {
    return data_08C8F96C;
}

GT_FUNCTION(0x08C2D878u, func_08C2D878, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2D880u, func_08C2D880, Word, (Game &)) {
    return data_08C8F96C;
}

GT_FUNCTION(0x08C2D88Cu, func_08C2D88C, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C2D894u, Class_08CD4610_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4610;
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08C2D8A4u, Class_08CD4610_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4610;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D91Cu, func_08C2D91C, Word, (Game &game, Ptr<Object_089382B0_1> self)) {
    self->method_table = methods_08CD4610;
    return func_08A86D24(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C2D92Cu, Class_08CD4658_destroy_and_free_2, Void, (Game &game, Ptr<Object_089382B0_1> self)) {
    self->method_table = methods_08CD4610;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2D968u, func_08C2D968, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4610;
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08C2D978u, func_08C2D978, Word, (Game &)) {
    return data_08C8F970;
}

GT_FUNCTION(0x08C2D984u, func_08C2D984, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DA50u, func_08C2DA50, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2DA60u, Class_08CD46E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2DB60u, construct_record_with_method_pair, Void, (Game &game, Ptr<Object_08808D54> out, u32 a1, Ptr<Object_08C2DB60_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F988;
    const u32 static_lo = method_08C8F984[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    construct_method_record(game, out, a1, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2DBA8u, func_08C2DBA8, Word, (Game &)) {
    return data_08C8F9EC;
}

GT_FUNCTION(0x08C2DBB4u, func_08C2DBB4, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2DBBCu, func_08C2DBBC, Word, (Game &)) {
    return data_08C8F9F0;
}

GT_FUNCTION(0x08C2DBC8u, func_08C2DBC8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DBD0u, func_08C2DBD0, Word, (Game &)) {
    return data_08C8F9F0;
}

GT_FUNCTION(0x08C2DBDCu, func_08C2DBDC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DBE4u, func_08C2DBE4, Word, (Game &)) {
    return data_08C8F9F0;
}

GT_FUNCTION(0x08C2DBF0u, func_08C2DBF0, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DBF8u, func_08C2DBF8, Word, (Game &)) {
    return data_08C8F9F0;
}

GT_FUNCTION(0x08C2DC04u, func_08C2DC04, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2DC0Cu, assign_converted_holder_2, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_08A94CD4(game, address_of(local_0), source);
    (void)Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08C2DCB0u, func_08C2DCB0, DoubleWord, (Game &game, Ptr<Object_08C2DCB0> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

// destroy_class_08cd2908 with other constants:
GT_FUNCTION(0x08C2DE50u, Class_08CD48A8_destroy, Word, (Game &game, Ptr<Object_08C2DE50> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD48A8;
    gt_core_holder_destroy(game, address_of(self->core_holder));
    self->method_table = methods_08CBE7C8;
    return methods_08CBE7C8;
}

GT_FUNCTION(0x08C2DED4u, func_08C2DED4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE7C8;
    return methods_08CBE7C8;
}

GT_FUNCTION(0x08C2DEE4u, func_08C2DEE4, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE7C8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C2DEF4u, hArray_clear, Void, (Game &game, Ptr<Object_08C2DEF4> self)) {
    // Empties the vector at +0x14 and releases its old storage.
    GT_FRAME(0x20);
    const u32 end = self->end;
    const u32 first = self->f14;
    const u32 capacity = self->capacity;
    self->capacity = 0;
    self->f14 = 0;
    self->end = 0;
    put(game, frame.at(0xC), capacity);
    put(game, frame.at(0x4), first);
    put(game, frame.at(0x8), end);
    destroy_holder_range(game, first, end, frame.at(0));
    const u32 storage = word(game, frame.at(0x4));
    if (storage != 0) free_memory(game, storage);
}

// 0x08C2E1DC (a0 = this, a1/a2 = two holders): three word slots on the stack are cleared (0x08A76AA0), a1's value is
// copied into the first and a2's into the second (0x08A5BAD8, skipped when the holder is the slot), the third is cleared,
// and word(this + 4)'s +0xCC virtual (third slot, 2, first slot) fills the third; its +0x30 virtual answers v0, after
// which the third, second and first slots are released.
GT_FUNCTION(0x08C2E1DCu, Class_08CD48A8_call_virtual_with_two_holders, Word, (Game &game, Ptr<Object_08C2DE50> self, Ptr<Object_08C2E1DC_1> first_holder, Ptr<Object_08C2E1DC_2> second_holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A5BAD8, first, 4u);
    GT_LOCAL(Object_08A5BAD8, second, 8u);
    Holder_make_empty(game, address_of(first));
    Holder_make_empty(game, address_of(second));
    if (first_holder != address_of(first)) gt_core_holder_reset(game, &first, first_holder->f0);
    if (address_of(second) != second_holder) gt_core_holder_reset(game, &second, second_holder->f0);
    Holder_make_empty(game, address_of(local_0));
    const u32 object = self->core_holder;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xCCu, {object, address_of(local_0), 2u, address_of(first)});
    const u32 produced = local_0;
    if (produced == 0u) gt_core_null_object_check(game);
    const u32 result = call_virtual(game, produced, 0x30u, {produced}).v0;
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &second.core);
    gt_core_holder_destroy(game, &first.core);
    return result;
}

// 0x08C2E3D8 (a0 = a member-pointer holder, a1 = an output string, a2 = an argument block, a3 and t0 = more): the
// pointer-to-member at holder + 0x18 is resolved (a virtual when bit 0 is set, else a plain offset into word(a2)) and
// called with 0x08AA27A4(sp + 0xC, t0) as its argument; the one at holder + 0x20 is resolved the same way and called with
// the answer. Then 0x08C2DC0C(sp + 8, sp + 4) converts, the output string is replaced (0x08A5BAD8), sp + 8 and sp + 4 are
// released and the string at sp + 0xC is released (0x08B60804 + maybe 0x08B8542C).
GT_FUNCTION(0x08C2E3D8u, Class_08CD4770_invoke_member_with_string, Void, (Game &game, Ptr<Object_08C2E3D8> holder, u32 output, Ptr<Object_08C2E3D8_2> argument_value, u32, u32 string_source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    get_held_string(game, frame.at(0xCu), string_source);
    const u32 block = argument_value->block;
    // `sra` in the asm is arithmetic: the offsets are the signed halves of the stored words.
    const u32 first_step = holder->first_step;
    const u32 first_offset = static_cast<u32>(static_cast<s32>(first_step) >> 1);
    const u32 first_adjust = holder->first_adjust;
    u32 first_target;
    if ((first_step & 1u) != 0u) {
        first_target = word(game, word(game, block + first_offset) + first_adjust);
    } else {
        // asm: `j` delay slot `addu $v0, $a1, $zero`, so the call goes through the adjustment word itself.
        first_target = first_adjust;
    }
    const u32 answer = call_pointer(game, first_target, {block + first_offset, first_adjust}).v0;
    const u32 second_step = holder->f20;
    const u32 second_offset = static_cast<u32>(static_cast<s32>(second_step) >> 1);
    u32 second_target;
    if ((second_step & 1u) != 0u) {
        second_target = word(game, word(game, answer + second_offset) + holder->second_adjust);
    } else {
        second_target = holder->second_adjust;
    }
    call_pointer(game, second_target, {address_of(local_4), answer + second_offset, frame.at(0xCu)});
    assign_converted_holder_2(game, address_of(local_8), address_of(local_4));
    // The `beq` delay slot loads a1 on both paths: the next call sees it when the replace is skipped.
    const u32 converted_string = local_8;
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, converted_string);
    gt_core_holder_destroy(game, &local_8);
    gt_core_holder_destroy(game, &local_4);
    const u32 text = word(game, frame.at(0xCu));
    if (text - 0xCu != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, text - 0xCu);
    }
}

// 0x08C2E724 (a0 = first, a1 = end, a2 = object): walk the slots from first-4 downward while the object's +8 virtual
// (object, end, slot) answers non-zero, copying each accepted slot into the previous one (0x08A5BAD8). On a zero answer
// return when the hole is at the end, else tail-call 0x08A5BAD8 to copy the end slot into it.
GT_FUNCTION(0x08C2E724u, insert_holder_backward, Void, (Game &game, Ptr<u32> first, Ptr<Object_08C2E724_1> end, Ptr<Object_08A997D0_1> object)) {
    GT_FRAME(0x20u);
    Ptr<u32> hole = first;       // s1
    u32 slot = first - 4u;  // s0
    for (;;) {
        const Ptr<Object_08C2E724_table> table = object->table;
        const u32 method = table->method;
        if (call_pointer(game, method, {object, end, slot}).v0 == 0u) break;
        if (hole != slot) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole), word(game, slot));
        hole = slot;
        slot -= 4u;
    }
    if (hole != end) { frame.close(); gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(hole), end->f0); }
}

// 0x08C2E994 (a0 = first, a1 = last, a2 = the second predicate argument, a3 = the predicate object): step first forward
// while the predicate (its virtual at +8) holds (first, a2), then last back while it holds (a2, last); overlapping, v0 =
// first; else the pair is swapped around the temporary at sp. Loops until first >= last.
GT_FUNCTION(0x08C2E994u, partition_holders, Word, (Game &game, u32 position, u32 end, u32 owner, Ptr<Object_08A997D0_1> predicate)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    for (;;) {
        for (;;) {
            if (call_pointer(game, predicate->table->method, {predicate, position, owner}).v0 == 0u) break;
            position += 4u;
        }
        for (;;) {
            end -= 4u;
            if (call_pointer(game, predicate->table->method, {predicate, owner, end}).v0 == 0u) break;
        }
        if (position >= end) {
            return position;
        }
        Holder_copy_3(game, address_of(local_0), position);
        if (end != position) gt_core_holder_reset(game, position, *Ptr<u32>{end});
        if (end != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(Ptr<u32>(end)), local_0);
        gt_core_holder_destroy(game, &local_0);
        position += 4u;
    }
}

// Introsort of the words in [begin, end): partitions around a median of three while more than 16 remain, recursing on the upper part.
// After `depth` partitions it hands the range to partial_sort_holders. The comparator object is asked through slot +8 of its table.
GT_FUNCTION(0x08C2EF40u, introsort_holders, Void, (Game &game, Ptr<u32> begin, Ptr<u32> end, u32 depth, Ptr<Object_08A997D0_1> comparator)) {
    GT_FRAME(0x50u);
    const auto less = [&](Ptr<u32> left, Ptr<u32> right) {
        return call_virtual(game, comparator, 8u, {comparator, left, right}).v0 != 0u;
    };
    s32 count = static_cast<s32>(end - begin) >> 2;
    put(game, frame.at(0x10u), begin);
    if (count < 17) return;
    u32 remaining = depth;
    for (u32 passed = 0u; passed != depth; ++passed) {
        const Ptr<u32> middle = begin + 4u * static_cast<u32>(count / 2);
        const Ptr<u32> last = end - 4u;
        Ptr<u32> position = begin;
        remaining -= 1u;
        if (less(begin, middle)) {
            if (less(middle, last)) {
                position = middle;
            } else if (less(begin, last)) {
                position = last;
            }
        } else if (!less(begin, last)) {
            position = less(middle, last) ? last : middle;
        }
        Holder_copy_3(game, frame.at(0x00u), position);
        const Ptr<u32> pivot = partition_holders(game, begin, end, frame.at(0x00u), comparator);
        gt_core_holder_destroy(game, frame.at(0x00u));
        introsort_holders(game, pivot, end, remaining, comparator);
        count = static_cast<s32>(pivot - word(game, frame.at(0x10u))) >> 2;
        end = pivot;
        if (count < 17) return;
    }
    partial_sort_holders(game, begin, end, end, comparator);
}

// 0x08C2F130 (a0 = this vector of strings, a1 = other): the vector copy assignment of 0x08C252FC for string elements: elements are
// assigned with 0x08A5BAD8(dest, source word) (skipped when both are the same address); the new block is filled by 0x08C2DC4C, the old
// range destroyed by 0x08B856B0 and the surplus by 0x08B85754. v0 = this.
GT_FUNCTION(0x08C2F130u, assign_string_vector, Void, (Game &game, Ptr<Object_08C2F130> self, Ptr<Object_08C2F130_1> other)) {
    GT_FRAME(0x30u);
    if (other == self) return;
    Ptr<u32> source = other->source;
    const u32 source_end = other->source_end;
    const u32 count = static_cast<u32>(static_cast<s32>(source_end - source) >> 2);
    const u32 room = static_cast<u32>(static_cast<s32>(self->capacity - self->begin) >> 2);
    u32 bytes;
    if (room < count) {
        bytes = count << 2;
        const Ptr<u32> block = allocate_memory(game, bytes, 4u);
        copy_holder_range_into_h(game, pointer_cast<u8>(source), source_end, block);
        destroy_holder_range(game, self->begin, self->end, frame.at(3u));
        const Ptr<u32> old = self->begin;
        if (old != 0u) free_memory(game, old);
        self->capacity = block + bytes;
        self->begin = block;
    } else {
        const u32 size = static_cast<u32>(static_cast<s32>(self->end - self->begin) >> 2);
        if (size >= count) {
            u32 destination = self->begin;
            if (static_cast<s32>(count) > 0) {
                u32 index = 0u;
                do {
                    ++index;
                    if (source != destination) gt_core_holder_reset(game, destination, *source);
                    ++source;
                    destination += 4u;
                } while (count != index);
            }
            destroy_vector_holder_range(game, destination, self->end, frame.at(2u));
        } else {
            u32 destination = self->begin;
            if (static_cast<s32>(size) > 0) {
                u32 index = 0u;
                do {
                    ++index;
                    if (source != destination) gt_core_holder_reset(game, destination, *source);
                    ++source;
                    destination += 4u;
                } while (size != index);
                source = other->source;
            }
            const u32 rest = (self->end - self->begin) & ~3u;
            copy_holder_range_into_h(game, source + rest, other->source_end, self->end);
        }
        bytes = count << 2;
    }
    self->end = self->begin + bytes;
}

GT_FUNCTION(0x08C2F364u, func_08C2F364, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F374u, Class_08CD4848_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2F4B8u, add_native_method_with_pair_2, Word, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB24D8, Ptr<Object_08C2F4B8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8FA28;
    const u32 static_lo = method_08C8FA24[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return func_08C2F3B0(game, owner, text_08CB24D8, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2F500u, func_08C2F500, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F510u, Class_08CD4800_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2F610u, create_method_node_with_pair_2, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C2F610_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8FA30;
    const u32 static_lo = method_08C8FA2C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    create_method_node_2(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2F658u, func_08C2F658, Word, (Game &game, Ptr<Object_08C154EC> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C2F668u, Class_08CD47B8_destroy_and_free, Void, (Game &game, Ptr<Object_08C154EC> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2F7ACu, register_array_member_pair_2, Void, (Game &game, Ptr<Object_08808D54> self, u32 tag, Ptr<Object_08C2F7AC_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C2F6A4_2, local_0, 0u);
    GT_LOCAL(Object_08C2F6A4_3, local_8, 8u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8FA38;
    const u32 static_lo = method_08C8FA34[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.f4 = static_hi;
    construct_array_property_object(game, self, tag, &local_0, &local_8);
}

GT_FUNCTION(0x08C2F7F4u, func_08C2F7F4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2F804u, Class_08CD4770_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2F948u, add_native_method_with_pair_3, Void, (Game &game, Ptr<Object_08808D54> owner, u32 text_08CB2450, Ptr<Object_08C2F948_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8FA40;
    const u32 static_lo = method_08C8FA3C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2F840(game, owner, text_08CB2450, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2F990u, func_08C2F990, Word, (Game &)) {
    return table_relative_path_default_text;
}

GT_FUNCTION(0x08C2F99Cu, func_08C2F99C, Word, (Game &)) {
    return 128u;
}

} // namespace gt::game
