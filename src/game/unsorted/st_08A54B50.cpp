// Structured rewrites of functions from 08A54B50 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the Ref answered in a0 = result from object (a1) and description (a2): when the flag byte +0x58 of the
// object is set, a buffer (0x08A950D0) is made from the description's data and length and its virtual +0xDC/+0xD8
// pieces fill a new record (0x08A56018) that goes with the object into a wrapper (0x08A57B54, run by 0x08A56974);
// otherwise a Dictionary (0x08A813F4) receives one entry per node of the tree at object+0x3C, each keyed by the
// node's member object and stored through the wrapper's +0xF0 and the dictionary's +0xA0. Returns result (a0).
GT_FUNCTION(0x08A54B50u, stStructure_read_value, Word, (Game &game, Ptr<stStructure> result, Ptr<Object_08A54B50_1> object, Ptr<Object_08A54B50_2> description)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A5BAB8_1, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(Object_08A5BAB8, local_1C, 0x1Cu);
    GT_LOCAL(u32, local_30, 0x30u);
    GT_LOCAL(u32, local_34, 0x34u);
    if (object->f58 != 0u) {
        Ptr<u8> data = description->f1C;
        if (data == 0u) {
            const Ptr<Object_08A54B50_source> source = description->source;
            if (source == 0u) gt_core_null_object_check(game);
            data = source->fC;
        }
        u32 owner = description->f14;
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 length = call_virtual(game, owner, 0x120u, {owner, object, description}).v0;
        GT_LOCAL(u32, buffer, 0x20u);
        make_holder_from_source(game, address_of(buffer), data, length, 0x10u);

        u32 held = buffer;
        if (held == 0u) gt_core_null_object_check(game);
        const Ptr<u8> head = call_virtual(game, held, 0xDCu, {held, 0u}).v0;

        held = buffer;
        if (held == 0u) gt_core_null_object_check(game);
        const u32 size = call_virtual(game, held, 0xD8u, {held}).v0;

        const Ptr<Object_08A56018> record = allocate_memory(game, 0x18u, 4u);
        Class_08CD2100_construct(game, record, head, size, 0u, 0u);
        local_4.f0 = record;
        gt_core_holder_copy_2(game, &local_1C, &local_4);
        local_14 = object;
        func_08A52AA8(game, frame.at(0x18u), address_of(local_14));
        construct_st_record(game, address_of(local_10), frame.at(0x18u), &local_1C.core_holder, head);
        const Ptr<Object_08A56974> wrapper = local_10;
        if (wrapper == 0u) gt_core_null_object_check(game);
        call_held_object_virtual_with_self(game, wrapper);
        gt_core_holder_destroy(game, &local_10);
        Holder_copy_3(game, result, &buffer);
        gt_core_holder_destroy(game, frame.at(0x18u));
        gt_core_holder_destroy(game, &local_1C.core_holder);
        gt_core_holder_destroy(game, &buffer);
        return result;
    }

    const u32 dictionary = frame.at(0x18u);
    hMap_new_object(game, dictionary);
    const u32 header = object + 0x3Cu;
    Ptr<Object_08A54B50_node> node = object->node;
    local_30 = header;
    if (header != node) {
        const u32 description_tail = description + 0x18u;
        local_34 = description_tail;
        GT_LOCAL(u32, key_ref, 0x1Cu);
        const u32 value_ref = frame.at(0x20u);
        do {
            const Ptr<hSymbol> entry = allocate_memory(game, 0x18u, 4u);
            SlotObject_construct(game, pointer_cast<Object_08A76ACC>(entry));
            entry->method_table = pointer_cast<u8>(methods_of_hSymbol);
            Symbol_copy(game, address_of(entry->symbol_value), address_of(node->symbol));
            local_0 = entry;
            Holder_copy(game, &local_C, address_of(local_0));
            Holder_copy_3(game, address_of(key_ref), &local_C);
            gt_core_holder_destroy(game, &local_C);

            Ptr<Object_08A54B50_member> member = node->member;
            if (member == 0u) gt_core_null_object_check(game);
            const u32 offset = member->f10;
            Ptr<u8> base = description->f1C;
            if (base == 0u) {
                const Ptr<Object_08A54B50_source> source = description->source;
                if (source == 0u) gt_core_null_object_check(game);
                base = source->fC;
            }
            const u32 address = base + offset;
            member = node->member;
            if (member == 0u) gt_core_null_object_check(game);
            construct_st_record(game, address_of(local_8), address_of(member->key), word(game, frame.at(0x34u)), address);

            const u32 wrapper = local_8;
            if (wrapper == 0u) gt_core_null_object_check(game);
            call_virtual(game, wrapper, 0xF0u, {value_ref, wrapper});
            gt_core_holder_destroy(game, &local_8);

            const u32 target = word(game, dictionary);
            if (target == 0u) gt_core_null_object_check(game);
            call_virtual(game, target, 0xA0u, {target, address_of(key_ref), value_ref});

            node = func_08B5F16C(game, node);
            gt_core_holder_destroy(game, value_ref);
            gt_core_holder_destroy(game, &key_ref);
        } while (word(game, frame.at(0x30u)) != node);
    }
    Holder_copy_3(game, result, dictionary);
    gt_core_holder_destroy(game, dictionary);
    return result;
}

// Initialiser (object): formats its title text through 0x08B85EB8 and the virtual +0x108, releases the text, takes a new handle
// from 0x08A5261C, swaps it into +0x38, then registers two callbacks with 0x08BFD550 and 0x08B8A004.
GT_FUNCTION(0x08A58CE8u, stObject_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(0x4u);
    const u32 set_title = object->method_table->registration_method;  // read before the text is formatted
    String_from_text(game, text, text_08CAF8D8, frame.at(0x1u));
    call_address(game, set_title, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = stType_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_callback_function_member(game, object, &g_method_symbol, 0x08A59014u);
    return register_value_member_with_pair(game, object, table_member_registrations, 0x08A58C2Cu);
}

// Initialiser (object): formats the title text and passes it to virtual +0x108, releases the text, takes a new handle from
// 0x08A5261C and swaps it into +0x38, registers two callbacks and registers the two 8-byte pairs copied from 0x08C8EA64 and 0x08C8EA5C.
GT_FUNCTION(0x08A5AA18u, stArray_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 text = frame.at(0x4u);
    const u32 set_title = object->method_table->registration_method;  // read before the text is formatted
    String_from_text(game, text, text_08CAFB60, frame.at(0x1u));
    call_address(game, set_title, {object, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = stType_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08A5B788u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08A5A828u);
    put(game, frame.at(0x10u), method_08C8EA64[0u]);
    put(game, frame.at(0x14u), g_08C8EA68);
    local_8[0] = method_08C8EA5C[0u];
    local_8[1] = g_08C8EA60;
    return register_array_member_pair(game, object, text_08CAFB88, frame.at(0x10u), address_of(local_8[0]));
}

// Variant dispatch (self, -, kind, cell): when kind == 1, fetches a handle into frame+0, calls the object [cell]'s virtual +0x50,
// passes the handle, the call's two result words to 0x08A5D8D4 and releases the scratch slot. Otherwise v0 = 1.
GT_FUNCTION(0x08A5DD38u, dispatch_variant, Word, (Game &game, u32, u32 source, u32 kind, Ptr<Object_08A5DD38_3> cell)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, scratch, 0u);
        if (kind == 1u) {
            convert_value_to_ulong(game, &scratch, source);
            const Ptr<Object_08A5D8D4> handle = scratch;
            if (handle == 0u) gt_core_null_object_check(game);
            const u32 inner = cell->inner;
            if (inner == 0u) gt_core_null_object_check(game);
            const GuestResult both = call_virtual(game, inner, 0x50u, {inner});
            const u32 result = both.v0;
            func_08A5D8D4(game, handle, source, result, both.v1);
            return gt_core_holder_destroy(game, &scratch);
        }
    }
    return 1u;
}

// Object initialiser for self: formats 0x08CB01F0 into a text on the frame, passes it to self's virtual +0x108,
// releases the text's header, replaces the handle at self+0x38 with 0x08A76A94's result and registers the callbacks.
GT_FUNCTION(0x08A61310u, hThreadGroup_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 text = frame.at(4u);
    const u32 set_title = self->method_table->registration_method;  // read before the text is formatted
    String_from_text(game, text, text_08CB01F0, frame.at(1u));
    call_address(game, set_title, {self, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A60F70u);
    register_native_method(game, self, text_08CB01FC, 0x08A60FB0u);
    register_native_method(game, self, text_08CB0208, 0x08A614A8u);
    return register_native_method(game, self, text_08CB0210, 0x08A611C0u);
}

// Object initialiser for self: formats 0x08CB033C into a text on the frame, passes it to self's virtual +0x108,
// releases the text's header, replaces the handle at self+0x38 and registers the callbacks on self.
GT_FUNCTION(0x08A62010u, hThread_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(4u);
    const u32 set_title = self->method_table->registration_method;  // read before the text is formatted
    String_from_text(game, text, text_08CB033C, frame.at(1u));
    call_address(game, set_title, {self, text});
    const u32 data = word(game, text);
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x08A62B08u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x08A64340u);
    register_value_member_with_pair(game, self, table_attribute_methods, 0x08A64198u);
    register_attribute_with_one_handler(game, self, text_08CB0344, 0x08A61E58u, 0u);
    register_native_method(game, self, text_08CB0350, 0x08A64198u);
    return register_native_method(game, self, text_08CB0358, 0x08A642C8u);
}

} // namespace gt::game
