// Structured rewrites of functions from 08A5FFE8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Shared by 0x08A6B160 and 0x08A6B2BC. In mode 1, when the holder's object answers virtual +0xD4, builds a string from
// its virtual +0xDC and +0xD8, hands it to the object made from `source`, and releases both temporaries.
static void attach_described_string_096(Game &game, u32 source, u32 mode, u32 holder) {
    GT_FRAME(0x30u);
    if (mode != 1u) {
        return;
    }
    u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, object, 0xD4u, {object}).v0 == 0u) return;
    object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first_part = call_virtual(game, object, 0xDCu, {object, 0u}).v0;
    object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    GT_LOCAL(u32, text_slot, 8u);
    GT_LOCAL(u32, made_slot, 4u);
    const u32 second_part = call_virtual(game, object, 0xD8u, {object}).v0;
    create_chars_from_bytes(game, pointer_cast<mBlob>(&text_slot), first_part, second_part, frame.at(1u));
    hStringStream_holder_from_2(game, address_of(made_slot), source);
    const u32 made = made_slot;
    if (made == 0u) gt_core_null_object_check(game);
    assign_string_and_set_flags(game, made, &text_slot);
    gt_core_holder_destroy(game, &made_slot);
    const u32 text = text_slot;
    const u32 block = text - 0xCu;
    if (block != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, block);
        }
    }
}

// Shared by the property readers 0x08A6C6B0..0x08A6CC50: stores into the holder `out` a wrapped property. Mode 0 reads it
// from virtual `slot` of the object at `object_word`; mode 1 reads virtual +0x3C of the holder's object and converts it.
static u32 read_property_096(Game &game, u32 out, u32 object_word, u32 mode, u32 holder, u32 slot, u32 wrap, u32 convert) {
    GT_FRAME(0x20u);
    if (mode == 0u) {
        const u32 object = word(game, object_word);
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, result_slot, 8u);
        const u32 value = call_virtual(game, object, slot, {object}).v0;
        call_address(game, wrap, {address_of(result_slot), value});
        const u32 made = result_slot;
        if (out != address_of(result_slot)) gt_core_holder_reset(game, out, made);
        return gt_core_holder_destroy(game, &result_slot);
    } else if (mode == 1u) {
        GT_LOCAL(u32, context_slot, 0u);
        convert_to_string(game, &context_slot, object_word);
        const u32 context = context_slot;
        if (context == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, result_slot, 4u);
        const u32 value = call_virtual(game, object, 0x3Cu, {object}).v0;
        const u32 converted = call_address(game, convert, {context, value}).v0;
        call_address(game, wrap, {address_of(result_slot), converted});
        const u32 made = result_slot;
        if (out != address_of(result_slot)) gt_core_holder_reset(game, out, made);
        gt_core_holder_destroy(game, &result_slot);
        return gt_core_holder_destroy(game, &context_slot);
    } else {
        return 1u;
    }
}

// Stores into the holder `out` (a1) the wrapped 0x08B67720 of the count at self+0x14 and the virtual +0x4C answer of the
// object held by a3, both as floats. a0 is self.
GT_FUNCTION(0x08A5FFE8u, raise_uint_to_power, Word, (Game &game, Ptr<Object_08A5FFE8> self, u32 out, u32, Ptr<Object_08A5FFE8_3> holder)) {
    GT_FRAME(0x30u);
    const float total = static_cast<float>(self->f14);
    const u32 object = holder->object_ref;
    if (object == 0u) gt_core_null_object_check(game);
    const float part = static_cast<float>(call_virtual(game, object, 0x4Cu, {object}).v0);
    const float ratio = raise_to_power_checked(game, total, part);
    const float limit = float_of(0x4F000000u);
    u32 number = static_cast<u32>(gt::trunc_word(ratio));
    if (limit <= ratio) number = static_cast<u32>(gt::trunc_word(ratio - limit)) | 0x80000000u;
    GT_LOCAL(u32, result_slot, 0u);
    hUInt_new_object_for_2(game, &result_slot, number);
    const u32 made = result_slot;
    if (out != address_of(result_slot)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &result_slot);
}

// Builds a temporary string from `value` (a1), passes its 0x08AAB540 result to 0x08B88F44 on `self` (a0), releases the
// temporary's block and returns self.
GT_FUNCTION(0x08A6222Cu, copy_converted_string, Word, (Game &game, u32 self, Ptr<Object_08A6222C_1> value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 4u);
    func_08AAB5DC(game, &temporary);
    const Ptr<Object_08A6222C_field_8> field_8 = value->converted_string;
    append_c_string_3(game, address_of(temporary), field_8->text);
    const Ptr<u32> converted = func_08AAB540(game, &temporary);
    String_copy(game, self, converted);
    const u32 text = temporary;
    const u32 block = text - 0xCu;
    if (block != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, block);
        }
    }
    return self;
}

// Allocates a 0x18-byte object, copies the part at +0x14 of `source` (a1) into it, and stores it in the holder `out` (a0).
GT_FUNCTION(0x08A6AC10u, hSymbol_copy_of_value, Word, (Game &game, Ptr<hSymbol> out, Ptr<Object_08A6AC10_1> source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    const Ptr<hSymbol> object = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(object));
    object->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(object->symbol_value), address_of(source->f14));
    local_0 = object;
    Holder_copy(game, &temporary, address_of(local_0));
    Holder_copy_3(game, out, &temporary);
    gt_core_holder_destroy(game, &temporary);
    return out;
}

// In mode (a2) 1, describes the object held by a3 as a string and attaches it to the object made from a1.
GT_FUNCTION(0x08A6B160u, hStringStream_open, Void, (Game &game, u32, u32 source, u32 mode, u32 holder)) {
    attach_described_string_096(game, source, mode, holder);
}

// Same code as 0x08A6B160: in mode (a2) 1, attaches a description of the object held by a3 to the object made from a1.
GT_FUNCTION(0x08A6B2BCu, attach_described_string, Void, (Game &game, u32, u32 source, u32 mode, u32 holder)) {
    attach_described_string_096(game, source, mode, holder);
}

// Reads up to `count` (a2) bytes from the string stream `self` (a0) into `destination` (a1) and returns how many were read.
// Starting at or past the end sets the flag at +0x14.
GT_FUNCTION(0x08A6B798u, hStringStream_read_bytes, Word, (Game &game, Ptr<hStringStream> self, u32 destination, u32 count)) {
    GT_FRAME(0x20u);
    const Ptr<u32> buffer = address_of(self->buffer);
    Ptr<Object_0897783C_object> text = *buffer;
    u32 position = self->position;
    u32 copied = 0u;
    if (position >= word(game, text - 0xCu)) {
        self->is_reading = 1u;
    } else if (count != 0u) {
        while (true) {
            self->position = position + 1u;
            text = *buffer;
            if (s32_at(game, text - 4u) >= 0) {
                String_leak_hard(game, buffer);
                text = *buffer;
            }
            put8(game, destination + copied, u8_at(game, text + position));
            ++copied;
            if (count == copied) break;
            text = *buffer;
            position = self->position;
            if (position >= word(game, text - 0xCu)) break;
        }
    }
    return copied;
}

// Copies `size` (a3) bytes from `source` (a2) to `offset` (a1) of the string at self+0x1C (a0), growing and unsharing it
// first; ends in memcpy.
GT_FUNCTION(0x08A6B880u, hStringStream_copy_bytes, Word, (Game &game, Ptr<hStringStream> self, u32 offset, Ptr<u8> source, u32 size)) {
    u32 text;
    {
        GT_FRAME(0x20u);
        const u32 end = offset + size;
        const Ptr<u32> buffer = address_of(self->buffer);
        text = *buffer;
        if (word(game, text - 0xCu) < end) {
            resize_byte_string_fill(game, address_of(*buffer), end, 0u);
            text = *buffer;
        }
        const s32 references = s32_at(game, text - 4u);
        if (references >= 0) {
            String_leak_hard(game, buffer);
            text = *buffer;
        }
    }
    return gt_libc_memcpy(game, text + offset, source, size);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x34 of the object at [a1], mode 1 the holder a3.
GT_FUNCTION(0x08A6C6B0u, adhoc_init_26B010_toByte, Word, (Game &game, u32 out, u32 object_word, u32 mode, u32 holder)) {
    return read_property_096(game, out, object_word, mode, holder, 0x34u, 0x08A960C0u, 0x08A6C188u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x44 of the object at [a1], mode 1 the holder a3.
GT_FUNCTION(0x08A6C7D0u, adhoc_init_26B010_toUByte, Word, (Game &game, u32 out, u32 object_word, u32 mode, u32 holder)) {
    return read_property_096(game, out, object_word, mode, holder, 0x44u, 0x08AB19B0u, 0x08A6C1B0u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x38 of the object at [a1], mode 1 the holder a3.
GT_FUNCTION(0x08A6C8F0u, adhoc_init_26B010_toShort, Word, (Game &game, u32 out, u32 object_word, u32 mode, u32 holder)) {
    return read_property_096(game, out, object_word, mode, holder, 0x38u, 0x08A7334Cu, 0x08A6C1D8u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x48 of the object at [a1], mode 1 the holder a3.
GT_FUNCTION(0x08A6CA10u, adhoc_init_26B010_toUShort, Word, (Game &game, u32 out, u32 object_word, u32 mode, u32 holder)) {
    return read_property_096(game, out, object_word, mode, holder, 0x48u, 0x08AB022Cu, 0x08A6C200u);
}

// Property reader into holder a0: mode (a2) 0 uses virtual +0x4C of the object at [a1], mode 1 the holder a3.
GT_FUNCTION(0x08A6CC50u, adhoc_init_26B010_toUInt, Word, (Game &game, u32 out, u32 object_word, u32 mode, u32 holder)) {
    return read_property_096(game, out, object_word, mode, holder, 0x4Cu, 0x08A5FA8Cu, 0x08A6C238u);
}

} // namespace gt::game
