// Functions from 08A44000 on, in address order.
#include "gt/globals/08CAD.hpp"
#include "gt/globals/08CAE.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A44280u, func_08A44280, Word, (Game &game, Ptr<mCipher> self)) {
    self->method_table = methods_of_mCipher;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A44290u, mCipher_destroy, Word, (Game &game, Ptr<mCipher> self)) {
    self->method_table = methods_of_mCipher;
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A442A0u, mCipher_destroy_and_free, Void, (Game &game, Ptr<mCipher> self)) {
    self->method_table = methods_of_mCipher;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A443E0u, mBlob_the_class, Word, (Game &game)) {
    return g_mblob_class;
}

GT_FUNCTION(0x08A443ECu, mBlob_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_mblob_class = result;
    return result;
}

GT_FUNCTION(0x08A44410u, mBlob_forget_class, Word, (Game &game)) {
    g_mblob_class = 0u;
    return ((data_blob_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A4441Cu, mBlob_holder_class, Word, (Game &game)) {
    return mBlob_the_class(game);
}

// mBlob_construct with other constants:
GT_FUNCTION(0x08A44424u, mBlob_construct_3, Word, (Game &game, Ptr<mBlob> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    }
    self->ownership_flag = 0u;
    self->buffer = 0u;
    self->size = 0u;
    return methods_of_mBlob;
}

GT_FUNCTION(0x08A44460u, mBlob_construct, Void, (Game &game, Ptr<mBlob> self)) {
    GT_FRAME(0x10u);
    {
        SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
        self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    }
    self->ownership_flag = 0u;
    self->buffer = 0u;
    self->size = 0u;
}

// Builds the base object, then sets the vtable, the buffer, its size and the low byte of the flag; returns the vtable.
GT_FUNCTION(0x08A4449Cu, mBlob_construct_with_buffer, Word, (Game &game, Ptr<mBlob> self, Ptr<Object_0880D054_2> buffer, u32 size, u32 flag)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->ownership_flag = flag & 0xFFu;
    self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    self->buffer = buffer;
    self->size = size;
    return methods_of_mBlob;
}

// 0x08A444FC: 0x08A76ACC(self), then the 0x08CBE340 vtable is installed (left in v0), self+0x14 = second, self+0x18 = third and the
// byte at self+0x1C = masked.
GT_FUNCTION(0x08A444FCu, mBlob_construct_2, Void, (Game &game, Ptr<mBlob> self, Ptr<Object_0880D054_2> second, u32 third, u32 masked_word)) {
    GT_FRAME(0x20u);
    const u32 masked = masked_word & 0xFFu;  // the asm's masked_word
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    self->ownership_flag = masked;
    self->buffer = second;
    self->size = third;
}

GT_FUNCTION(0x08A44598u, replace_buffer, Void, (Game &game, Ptr<mBlob> self, Ptr<Object_0880D054_2> buffer, u32 size, u32 flag)) {
    GT_FRAME(0x20u);
    free_owned_buffer(game, self);
    self->ownership_flag = flag & 0xFFu;
    self->buffer = buffer;
    self->size = size;
}

GT_FUNCTION(0x08A445ECu, mBlob_byte_count, Word, (Game &game, Ptr<mBlob> self)) {
    return self->size;
}

// Address of byte `a1` of the buffer at +0x14, or 0 past its size at +0x18.
GT_FUNCTION(0x08A445F4u, mBlob_byte_address, Word, (Game &game, Ptr<mBlob> self, u32 index)) {
    u32 address = 0u;
    if (index < self->size) address = self->buffer + index;
    return address;
}

GT_FUNCTION(0x08A446B4u, mBlob_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_blob_class_record, text_08CADDFC, 0x20u, 0x08A443ECu, 0x08A45324u, 0x08A44410u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A44734u, mBlob_take_if_class, Word, (Game &game, u32 self, Ptr<Object_08A44734_1> arg)) {
    GT_FRAME(0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = mBlob_holder_class(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A447A0u, mBlob_take_or_empty, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A447A0_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = mBlob_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A44958u, func_08A44958, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A44960u, func_08A44960, Void, (Game &game, Ptr<u32> target, u32 source)) {
    Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A44968u, func_08A44968, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A44970u, func_08A44970, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A44978u, mBlob_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mBlob_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A449B8u, mBlob_holder_from_2, Void, (Game &game, Ptr<u32> self, u32 second)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    mBlob_take_or_empty(game, self, second);
}

GT_FUNCTION(0x08A44C28u, mBlob_to_string, Word, (Game &game, Ptr<mBlob> out, Ptr<Object_08A44C28_1> source)) {
    GT_FRAME(0x20u);
    const u32 handle = source->handle;
    if (handle == 0u) out->method_table = pointer_cast<Object_0880D054_2>(&g_empty_string_table);
    else create_chars_from_bytes(game, out, handle, source->length, frame.at(0x0u));
    return out;
}

// 0x08A44C7C (size 0x20): mBlob_construct, then Holder_copy(this, &block).
GT_FUNCTION(0x08A44C7Cu, mBlob_new_object, Word, (Game &game, Ptr<u32> container)) {
    GT_FRAME(0x20u);
    const Ptr<mBlob> object = allocate_memory(game, 0x20u, 4u);
    mBlob_construct(game, object);
    put(game, frame.at(0u), object);
    return Holder_copy(game, container, frame.at(0u));
}

// A new 0x20-byte object (allocate_memory(0x20, 4), constructed by mBlob_construct) handed to Holder_copy(self, &it).
GT_FUNCTION(0x08A44CCCu, mBlob_new_object_2, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const Ptr<mBlob> object = allocate_memory(game, 0x20u, 4u);
    mBlob_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy(game, self, frame.at(0u));
}

// A new 0x20-byte record from allocate_memory, filled by mBlob_construct_2, then handed to Holder_copy in a stack word.
GT_FUNCTION(0x08A44D1Cu, create_blob_holder, Word, (Game &game, Ptr<u32> object, Ptr<Object_0880D054_2> buffer, u32 size, u32 flag_given)) {
    const u32 flag = flag_given & 0xFFu;
    GT_FRAME(0x30u);
    const Ptr<mBlob> record = allocate_memory(game, 0x20u, 4u);
    mBlob_construct_2(game, record, buffer, size, flag);
    put(game, frame.at(0), record);
    return Holder_copy(game, object, frame.at(0));
}

// A new 32-byte object (allocate_memory) constructed by mBlob_construct_2, handed in a local holder to Holder_copy.
GT_FUNCTION(0x08A44D9Cu, create_blob_holder_2, Void, (Game &game, Ptr<u32> self, Ptr<Object_0880D054_2> buffer, u32 size, u32 flag)) {
    GT_FRAME(0x30u);
    const Ptr<mBlob> object = allocate_memory(game, 32u, 4u);
    (void)mBlob_construct_2(game, object, buffer, size, flag & 255u);
    put(game, frame.at(0u), object);
    (void)Holder_copy(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A4509Cu, mBlob_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mBlob_new_object_2(game, &made);
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08A45110u, mBlob_destroy, Word, (Game &game, Ptr<mBlob> self)) {
    self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    {
        GT_FRAME(0x10u);
        free_owned_buffer(game, self);
    }
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// mBlob_destroy_and_free(this): deleting destructor — vtable 0x08CBE340, free_owned_buffer, base SlotObject_destroy, 32 bytes.
GT_FUNCTION(0x08A45144u, mBlob_destroy_and_free, Void, (Game &game, Ptr<mBlob> self)) {
    self->method_table = pointer_cast<Object_0880D054_2>(methods_of_mBlob);
    {
        GT_FRAME(0x10u);
        (void)free_owned_buffer(game, self);
        (void)SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
    free_memory(game, self);
}

// define_four_constant_table(holder = a0): the list build with message 0x08CAE464 and the 4 entries at 0x08CDF018. Written out
// here, not through build_list: the asm reports a null list or a null holder with 0x08CAE370 (not the message), and
// build_list (shared with define_constant_table / build_entry_list) reports the message.
GT_FUNCTION(0x08A467F0u, define_four_constant_table, Word, (Game &game, Ptr<Object_08A467F0> holder)) {
    constexpr u32 kMessage = text_08CAE464;
    constexpr u32 kTable = data_four_constant_table;
    constexpr u32 kTableEnd = data_four_constant_table_end;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    Symbol_from_text(game, &local_0, kMessage);
    const Ptr<hModule> object = allocate_memory(game, 0x38u, 4u);
    hModule_construct(game, object, &local_0.symbol);
    local_4 = object;
    Holder_copy(game, &local_C, address_of(local_4));
    Symbol_release(game, &local_0.symbol);
    Ptr<Object_08A467F0_entry> entry = kTable;
    do {
        const Ptr<Object_08808D54> list = local_C;
        if (list == 0u) (void)gt_core_null_object_check(game);
        const u32 name = entry->name;
        const u32 argument_value = entry->f4;
        adhoc_new_integer_object(game, address_of(local_8), argument_value);
        call_named_method_with_argument(game, list, name, &local_8);
        gt_core_holder_destroy(game, &local_8);
        ++entry;
    } while (entry != kTableEnd);
    const Ptr<Object_08808D54> member = holder->member;
    if (member == 0u) (void)gt_core_null_object_check(game);
    define_holder_by_name(game, member, pointer_cast<Object_08A7CE50_1>(&local_C));
    return gt_core_holder_destroy(game, &local_C);
}

// register_single_method(this): register_named_method(the object *this, 0x08CAEB9C, 0x08A47638) (tail call; gt_core_null_object_check(message)
// when the object is null).
GT_FUNCTION(0x08A47388u, register_single_method, Void, (Game &game, Ptr<Object_08858E20> self)) {
    const Ptr<Object_08808D54> object = self->f0;
    if (object == 0u) {
        GT_FRAME(0x10u);
        (void)gt_core_null_object_check(game);
    }
    register_named_method(game, object, text_08CAEB9C, 0x08A47638u);
}

} // namespace gt::game
