// Functions from 08A6C000 on, in address order.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// hString_to_int32(this) -> parse_unsigned_with_radix(the word at +0x14, &local) with the local cleared first.
GT_FUNCTION(0x08A6C078u, hString_to_int32, Word, (Game &game, Ptr<hString> self)) {
    const Ptr<Object_08838DA8_1> object = self->string_data;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return parse_unsigned_with_radix(game, object, &local_0);
}

// hString_to_int64(this) -> parse_prefixed_uint64(the object +0x14, &out) with *out = 0 first.
GT_FUNCTION(0x08A6C09Cu, hString_to_int64, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    return static_cast<u32>(parse_prefixed_uint64(game, self->string_data, &local_0));
}

// hString_to_uint64(this) -> parse_prefixed_uint64(the object at +0x14, &local), with the local word cleared. parse_prefixed_uint64 parses a 64-bit integer (v0 low,
// v1 high), so this is DoubleWord: with only v0 taken, callers reading v1 got garbage and `--decomp on` died in the race load (FINDINGS 2026-10-19).
GT_FUNCTION(0x08A6C134u, hString_to_uint64, DoubleWord, (Game &game, Ptr<hString> self)) {
    const Ptr<Object_08838DA8_1> object = self->string_data;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    local_0 = 0u;
    const u64 parsed = parse_prefixed_uint64(game, object, &local_0);
    return pair(static_cast<u32>(parsed), static_cast<u32>(parsed >> 32));
}

// hString_to_float(this) -> double_to_float(the 64-bit func_08B77BF4(the word at +0x14)). The float comes back in $f0 (double_to_float narrows a double), so this
// is Float: registered DoubleWord and without f0, `--decomp on` drew every parsed float as 0 (black screens, FINDINGS 2026-10-19).
GT_FUNCTION(0x08A6C158u, hString_to_float, Float, (Game &game, Ptr<hString> self)) {
    const Ptr<Object_08838DA8_1> object = self->string_data;
    GT_FRAME(0x10u);
    const u64 wide = func_08B77BF4(game, pointer_cast<u8>(object));
    const float result = double_to_float(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32));
    return result;
}

GT_FUNCTION(0x08A6C180u, hString_to_double, DoubleWord, (Game &game, Ptr<hString> self)) {
    return func_08B77BF4(game, self->string_data);
}

GT_FUNCTION(0x08A6C228u, func_08A6C228, Word, (Game &game, Ptr<Object_08A6C228> self, u32 value)) {
    return parse_unsigned_current_thread(game, self->text, 0u, value);
}

GT_FUNCTION(0x08A6C238u, func_08A6C238, Word, (Game &game, Ptr<Object_08A6C238> self, u32 value)) {
    return parse_unsigned_current_thread(game, self->f14, 0u, value);
}

GT_FUNCTION(0x08A6C248u, func_08A6C248, DoubleWord, (Game &game, Ptr<Object_08A6C248> self, u32 base)) {
    return parse_uint64(game, self->text, 0u, base);
}

// Static constructor/destructor: builds a table and a string (a0 = 1), releases the string (a0 = 0).
GT_FUNCTION(0x08A6C258u, hString_enlist_class, Void, (Game &game, u32 construct, u32 priority)) {
    GT_FRAME(0x20u);
    if (construct == 1u && priority == 0xFFFFu) {
        ClassRecord_enlist(game, &g_h_string_class_record, text_08CB06EC, 0x18u, 0x08A6BF48u, 0x08A6F4CCu, 0x08A6BF6Cu);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&g_global_string_object), table_08C8EDDC, frame.at(0x1u));
        return;
    }
    if (construct != 0u || priority != 0xFFFFu) return;
    const u32 text = g_global_string_object;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
}

GT_FUNCTION(0x08A6C340u, func_08A6C340, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A6C348u, func_08A6C348, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A6C350u, func_08A6C350, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A6C358u, func_08A6C358, Void, (Game &game, u32 target, u32 source)) {
    Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A6C360u, convert_to_string_holder, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A6C360_1> source)) {
    const u32 object = source->string;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hString_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->string);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    assign_string_from_holder(game, address_of(made), source);
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08A6C410u, convert_to_string, Void, (Game &game, Ptr<u32> out, Ptr<u32> source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    convert_to_string_holder(game, out, pointer_cast<Object_08A6C360_1>(source));
}

GT_FUNCTION(0x08A6C450u, make_string_from_value, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return convert_to_string_holder(game, self, argument_value);
}

GT_FUNCTION(0x08A6C490u, hString_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A6C490_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = hString_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

// hString_to_string(out, object) -> out, after String_copy(out, &object->name14).
GT_FUNCTION(0x08A6C4FCu, hString_to_string, Word, (Game &game, Ptr<hString> out, Ptr<Object_08A6C4FC_1> object)) {
    GT_FRAME(0x10u);
    (void)String_copy(game, pointer_cast<Object_08B88F44>(out), address_of(object->f14));
    return out;
}

// 0x08A6C528 (a0 = vector, a1 = offset, a2 = source, a3 = length): grow the a0+0x14 vector when needed
// and tail-call 0x08B79A88(data + a1, source, length).
GT_FUNCTION(0x08A6C528u, hString_copy_bytes, Word, (Game &game, Ptr<hString> self, u32 offset, Ptr<u8> source, u32 length)) {
    GT_FRAME(0x20u);
    const u32 end = offset + length;
    Ptr<Object_08838DA8_1> table = self->string_data;
    if (end > word(game, table - 0xCu)) {
        resize_byte_string_fill(game, address_of(self->string_data), end, 0u);   // a1 = offset + length, a2 = 0 (the asm sets both)
        table = self->string_data;
    }
    if (static_cast<s32>(word(game, table - 4u)) >= 0) {
        String_leak_hard(game, address_of(self->string_data));
        table = self->string_data;
    }
    frame.close();
    return gt_libc_memcpy(game, table + offset, source, length);
}

GT_FUNCTION(0x08A6C5C8u, func_08A6C5C8, Void, (Game &game, Ptr<Object_08A6C5C8> handle, Ptr<u32> destination)) {
    String_assign(game, address_of(handle->text), destination);
}

// mExternalNode_copy_from with other constants:
GT_FUNCTION(0x08A6C5D0u, hString_copy_from, Void, (Game &game, Ptr<hString> self, Ptr<Object_0896E9F4_1> other)) {
    {
        GT_FRAME(0x10u);
        hObject_copy_from(game, pointer_cast<Object_08A7A3D4>(self), other);
    }
    if (other != 0u) String_assign(game, address_of(self->string_data), address_of(other->f14));
}

// Vtable 0x08CB7328 at +0, v0 = it, then the tail call on this+0x14 with a1.
GT_FUNCTION(0x08A6D24Cu, hString_construct_2, Word, (Game &game, Ptr<hString> self, Ptr<u32> arg)) {
    {
        GT_FRAME(0x10u);
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    }
    self->method_table = pointer_cast<u8>(methods_of_hString);
    return String_copy(game, self + 0x14u, arg);
}

GT_FUNCTION(0x08A6D290u, hString_construct, Void, (Game &game, Ptr<hString> self, Ptr<u32> argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
            self->method_table = pointer_cast<u8>(methods_of_hString);
        }
    }
    String_copy(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A6D2D4u, StringObject_make, Void, (Game &game, Ptr<u32> self, Ptr<u32> source_string)) {
    const Ptr<u32> x = false ? Ptr<u32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(source_string)))) : source_string;
    GT_FRAME(0x20u);
    const Ptr<hString> object = allocate_memory(game, 24u, 4u);
    (void)hString_construct(game, object, x);
    put(game, frame.at(0u), object);
    Holder_copy(game, self, frame.at(0u));
}

// 0x08A6D2D4(slot, 0x08CFF348) fills the frame slot; then out is rebuilt from the slot (unless it is the slot) and
// the slot released.
GT_FUNCTION(0x08A6D378u, assign_global_string_object, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    StringObject_make(game, &slot, &g_global_string_object);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

// 0x08A6D3C0: the same shape with a 0x18 block, construct 0x08A6D290 and init 0x08A76AB4.
GT_FUNCTION(0x08A6D3C0u, hString_new_object_for, Word, (Game &game, Ptr<u32> out, Ptr<u32> holder)) {
    GT_FRAME(0x20u);
    const Ptr<hString> object = allocate_memory(game, 0x18u, 4u);
    hString_construct(game, object, holder);
    put(game, frame.at(0u), object);
    return Holder_copy(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A6D420u, hString_destroy_2, Word, (Game &game, Ptr<hString> self)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08838DA8_1> link = self->string_data;
        const u32 node = link - 0xCu;
        self->method_table = pointer_cast<u8>(methods_of_hString);
        if (node != &g_empty_string_sentinel) {
            const s32 status = static_cast<s32>(exchange_and_add(game, link - 4u, 0xFFFFFFFFu));
            if (status <= 0) String_free_block(game, node);
        }
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// 0x08A6D494: stores the vtable 0x08CB7328, releases the shared string at +0x14, then calls 0x08A780B0(self).
GT_FUNCTION(0x08A6D494u, hString_destroy, Word, (Game &game, Ptr<hString> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<hString> self = value;
        const Ptr<Object_08838DA8_1> characters = self->string_data;
        const u32 header = characters - 0xCu;
        self->method_table = pointer_cast<u8>(methods_of_hString);
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
}

// 0x08A6E5B0 (a0 = out, a1 = a, a2 = count, a3 = b): compares two sequences obtained by virtual +0x0C into the frame;
// stores whether the shorter prefix matches into out as a string (0x08A97A6C), releasing temporaries.
GT_FUNCTION(0x08A6E5B0u, adhoc_init_26B010_endWith, Void, (Game &game, u32 out, Ptr<Object_08A6E5B0_1> a, s32 count, Ptr<Object_08A6E5B0_3> b)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    u32 flag = 0u;
    if (count > 0) {
        Ptr<Object_08A6E5B0_x> x = a->f0;
        if (x == 0u) gt_core_null_object_check(game);
        call_pointer(game, x->method_table->fC, {address_of(local_8), x});
        Ptr<Object_08A6E5B0_y> y = b->f0;
        if (y == 0u) gt_core_null_object_check(game);
        call_pointer(game, y->method_table->fC, {address_of(local_C), y});
        Ptr<s8> p1 = local_C;
        u32 n1 = word(game, p1 - 0x0Cu);
        if (n1 == 0u) {
            flag = 1u;
        } else {
            Ptr<s8> p2 = local_8;
            u32 n2 = word(game, p2 - 0x0Cu);
            if (n2 == 0u) {
                flag = 0u;
            } else if (static_cast<s32>(n2) < static_cast<s32>(n1)) {
                flag = 0u;
            } else if (static_cast<s32>(n1) <= 0) {
                flag = 1u;
            } else {
                u32 i = 0u;
                s32 off2 = static_cast<s32>(n2) - 1;
                s32 off1 = static_cast<s32>(n1) - 1;
                for (;;) {
                    u32 w = word(game, p2 - 4);
                    i += 1u;
                    if (static_cast<s32>(w) >= 0) {
                        String_leak_hard(game, &local_8);
                        p1 = local_C;
                        p2 = local_8;
                    }
                    u32 w2 = word(game, p1 - 4);
                    const s32 ch1 = p2[off2];
                    off2 -= 1;
                    if (static_cast<s32>(w2) >= 0) {
                        String_leak_hard(game, &local_C);
                        p1 = local_C;
                    }
                    const s32 ch2 = p1[off1];
                    off1 -= 1;
                    if (ch1 != ch2) { flag = 0u; break; }
                    if (n1 == i) { flag = 1u; break; }
                    p2 = local_8;
                }
            }
        }
        const u32 p1b = local_C;
        if (p1b - 0x0Cu != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, p1b - 4, 0xFFFFFFFFu)) <= 0) String_free_block(game, p1b - 0x0Cu);
        }
        const u32 p2b = local_8;
        if (p2b - 0x0Cu != &g_empty_string_sentinel) {
            if (signed_of(exchange_and_add(game, p2b - 4, 0xFFFFFFFFu)) <= 0) String_free_block(game, p2b - 0x0Cu);
        }
    }
    adhoc_new_bool_object(game, address_of(local_4), flag);
    if (out != address_of(local_4)) gt_core_holder_reset(game, out, local_4);
    gt_core_holder_destroy(game, &local_4);
}

// Copies a shared string (unless it is the destination) and, for kind 1, rebuilds it from the objects' text.
GT_FUNCTION(0x08A6E7B8u, adhoc_init_26B010_removeLastOf, Void, (Game &game, u32 destination, Ptr<Object_08A6E7B8_1> source, u32 kind, Ptr<Object_08A6E7B8_3> other)) {
    GT_FRAME(0x40u);
    if (destination != source) gt_core_holder_reset(game, destination, source->f0);
    if (kind != 1u) return;
    u32 object = source->f0;
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_08A6E7B8_object>(object)->f0;
    GT_LOCAL(Object_08B8D8B4_1, first, 0xCu);
    call_address(game, Ptr<Object_08A6E7B8_table>(table)->fC, {address_of(first), object});
    object = other->f0;
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_08A6E7B8_object_v2>(object)->f0;
    call_address(game, Ptr<Object_08A6E7B8_table_v2>(table)->fC, {frame.at(0x10u), object});
    const Ptr<u8> needle = word(game, frame.at(0x10u));
    const u32 position = find_last_not_of_2(game, pointer_cast<Object_08C246E4>(&first), needle, 0xFFFFFFFFu, word(game, needle - 0xCu));
    if (position != 0xFFFFFFFFu) {
        GT_LOCAL(Object_08B8D96C, cut, 4u);
        GT_LOCAL(u32, joined, 8u);
        construct_substring(game, &cut, &first, 0u, position + 1u);
        StringObject_make(game, &joined, &cut.string_data);
        const u32 text = joined;
        if (destination != address_of(joined)) gt_core_holder_reset(game, destination, text);
        gt_core_holder_destroy(game, &joined);
        const u32 cut_data = cut.string_data;
        const u32 cut_header = cut_data - 0xCu;
        if (cut_header != &g_empty_string_sentinel) {
            const u32 count = exchange_and_add(game, cut_data - 0x4u, 0xFFFFFFFFu);
            if (static_cast<s32>(count) <= 0) String_free_block(game, cut_header);
        }
    }
    const u32 second_data = word(game, frame.at(0x10u));
    const u32 second_header = second_data - 0xCu;
    if (second_header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, second_data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, second_header);
    }
    const u32 first_data = first.f0;
    const u32 first_header = first_data - 0xCu;
    if (first_header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, first_data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, first_header);
    }
}

// Registers the script class of `self`: its name, the handle of its type (held weakly at +0x38), its methods and its named constants.
GT_FUNCTION(0x08A6F010u, hString_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x60u);
    const u32 name = frame.at(4u);
    const u32 set_name = self->method_table->registration_method;
    String_from_text(game, name, text_08CB07CC, frame.at(1u));
    call_address(game, set_name, {self, name});
    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu)) <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A6D378u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08A6DE64u);
    register_attribute(game, self, text_08CB07D4, 0x08A6BF78u, 0x08A6BF78u);
    register_attribute_with_one_handler(game, self, text_08CB07DC, 0x08A6C620u, 0u);
    register_native_method(game, self, text_08CB07E4, 0x08A6DF48u);
    register_native_method(game, self, text_08CB07E8, 0x08A6F704u);
    register_native_method(game, self, text_08CB07F0, 0x08A6E0DCu);
    register_native_method(game, self, text_08CB07F8, 0x08A6CFC0u);
    register_native_method(game, self, text_08CB0800, 0x08A6F9ECu);
    register_native_method(game, self, text_08CB0808, 0x08A6FBD0u);
    register_native_method(game, self, text_08CB0814, 0x08A6D10Cu);
    register_native_method(game, self, text_08CB081C, 0x08A6E3D0u);
    register_native_method(game, self, text_08CB0828, 0x08A6E3D0u);
    register_native_method(game, self, text_08CB0834, 0x08A6E5B0u);
    register_native_method(game, self, text_08CB083C, 0x08A6E5B0u);
    register_native_method(game, self, text_08CB0848, 0x08A6C6B0u);
    register_native_method(game, self, text_08CB0850, 0x08A6C7D0u);
    register_native_method(game, self, text_08CB0858, 0x08A6C8F0u);
    register_native_method(game, self, text_08CB0860, 0x08A6CA10u);
    register_native_method(game, self, text_08CB086C, 0x08A6CB30u);
    register_native_method(game, self, text_08CB0874, 0x08A6CC50u);
    register_native_method(game, self, text_08CB087C, 0x08A6CD70u);
    register_native_method(game, self, text_08CB0884, 0x08A6CE98u);
    register_native_method(game, self, text_08CB088C, 0x08A6E7B8u);
    register_native_method(game, self, text_08CB089C, 0x08A6E974u);
    register_native_method(game, self, text_08CB08A4, 0x08A6EB58u);
    register_native_method(game, self, text_08CB08AC, 0x08A6ED00u);
    register_native_method(game, self, text_08CB08B4, 0x08A6EE88u);
    // Each named constant is an 8-byte value copied from the data to the frame and passed by address.
    const auto constant = [&](u32 offset, u32 symbol) {
        const Ptr<Object_08A6F010_value> value = method_08C8EE00 + offset;
        const u32 copy = frame.at(offset);
        const u32 low = value->low;
        const u32 high = value->high;
        put(game, copy, low);
        put(game, copy + 4u, high);
        return register_member_object_2(game, self, symbol, copy);
    };
    constant(0x40u, table_08CF6FD0);
    constant(0x38u, data_08CF6F78);
    constant(0x30u, table_08CF6FC0);
    constant(0x28u, table_08CF6F9C);
    constant(0x20u, table_08CF6FB8);
    constant(0x18u, table_08CF6FBC);
    constant(0x10u, table_08CF6FA8);
    return constant(0x08u, table_08CF6FB0);
}

} // namespace gt::game
