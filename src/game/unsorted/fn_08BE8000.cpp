// Functions from 08BE8000 on, in address order.
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA2.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CC7.hpp"
#include "gt/globals/08CC9.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BE8294u, mEnterEvent_destroy, Word, (Game &game, Ptr<mEnterEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08BE82A4u, mEnterEvent_destroy_and_free, Void, (Game &game, Ptr<mEnterEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE82E0u, mLeaveEvent_destroy, Word, (Game &game, Ptr<mLeaveEvent> self)) {
    self->method_table = methods_of_mCrossingEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08BE82F0u, mButtonPressEvent_destroy, Word, (Game &game, Ptr<mButtonPressEvent> self)) {
    self->method_table = methods_of_mButtonEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x08BE8300u, mButtonPressEvent_destroy_and_free, Void, (Game &game, Ptr<mButtonPressEvent> self)) {
    self->method_table = methods_of_mButtonEvent;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE833Cu, mButtonReleaseEvent_destroy, Word, (Game &game, Ptr<mButtonReleaseEvent> self)) {
    self->method_table = methods_of_mButtonEvent;
    return mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
}

// 0x08BE834C (a0 = destination of `a1` 0x40-byte records, a2 = source): a count of zero returns at once (v0 untouched); else each
// record: unless the destination is null, words +4 .. +0x1C copied, vtable 0x08CCFC90 at +0, then 0x089FA280 copies +0x20 and +0x30.
// The source stays the same record. s0 = destination, s1 = source, s2 = index, s3 = count, s4 = the vtable.
GT_FUNCTION(0x08BE834Cu, construct_record_copies_2, Void, (Game &game, u32 destination, u32 count, Ptr<Object_08BE834C_2> source)) {
    GT_FRAME(0x20u);
    if (count == 0u) return;
    for (u32 index = 0u; index != count; ++index, destination += 0x40u) {
        if (destination == 0u) continue;
        u32 words[7];
        for (u32 i = 0u; i < 7u; ++i) words[i] = source->f4[i];
        for (u32 i = 0u; i < 7u; ++i) put(game, destination + 4u + 4u * i, words[i]);
        put(game, destination, methods_08CCFC90);
        copy_color_array_storage(game, destination + 0x20u, address_of(source->color_array_storage));
        copy_color_array_storage(game, destination + 0x30u, source + 0x30u);
    }
}

// 0x08BE864C (a0 = first, a1 = end, a2 = destination): copies 0x40-byte records from a0 to the destination (words
// at +4 and +8, the float words +0xC..+0x1C and the vtable 0x08CCFC90 at +0) while both advance, calling
// copy_color_array_storage on the sub-objects at +0x20 and +0x30; a null destination is skipped. v0 = the destination.
GT_FUNCTION(0x08BE864Cu, copy_40byte_record_range, Void, (Game &game, Ptr<Object_08BE864C> begin, Ptr<Object_08BE7828_1> end, u32 out)) {
    GT_FRAME(0x20u);
    for (u32 in = begin; in != end; in += 0x40u, out += 0x40u) {
        if (out == 0u) continue;
        put(game, out + 4u, word(game, in + 4u));
        put(game, out + 8u, word(game, in + 8u));
        for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put(game, out + offset, word(game, in + offset));
        put(game, out, methods_08CCFC90);
        copy_color_array_storage(game, out + 0x20u, in + 0x20u);
        copy_color_array_storage(game, out + 0x30u, in + 0x30u);
    }
}

//REG HOT116(0x08BE6DB8u, fill_insert_elements, Word);
// insert_40byte_element_copies(vector, position, count, value): the libstdc++ vector<64-byte element>::insert(position, count, value) for an
// element {vtable word +0 (0x08CCFC90), words +4 / +8, five floats +0xC..+0x1C, value objects +0x20 and +0x30}. Nothing when
// count == 0. With room: the value is copied to a frame element (frame +0xC; objects by copy_color_array_storage at +0x2C / +0x3C); the
// elements after the position move up by count (copy_40byte_record_range for the tail, then words, floats and assign_element_vector_and_word object
// assignments backwards) or, when fewer follow, construct_record_copies_2 / copy_entry_range_2; fill_64byte_record_slots fills; the frame element is
// destroyed (destroy_range_and_free twice, func_089D6684). Full: size + max(size, count) elements (maximum 0x03FFFFFF,
// throw_length_error(0x08CA2338) beyond; allocate_memory allocates), copy_entry_range_3 / fill_construct_records_3 / copy_entry_range_3 build the new range,
// destroy_face_color_interpolator_elements destroys the old one, free_memory frees it and begin / end / capacity are updated.
GT_FUNCTION(0x08BE8700u, insert_40byte_element_copies, Void, (Game &game, Ptr<Object_08BE5A78> vector, Ptr<Object_08BE7828> position, u32 count, Ptr<Object_08BE84CC_2> value)) {
    GT_FRAME(0x90u);
    GT_LOCAL(u32, local_50, 0x50u);
    constexpr u32 kVtable = methods_08CCFC90;
    local_50 = count;
    if (count == 0u) return;
    const Ptr<Object_08BE7828_1> end = pointer_cast<Object_08BE7828_1>(vector->end);
    const u32 room = static_cast<u32>(signed_of(vector->capacity - end) >> 6);
    if (!(room < count)) {
        const u32 temp = frame.at(0xCu);
        const u32 first_object = frame.at(0x2Cu);
        GT_LOCAL(Object_089F9B34, second_object, 0x3Cu);
        put(game, temp + 4u, value->f4);
        put(game, temp, kVtable);
        put(game, temp + 8u, value->f8);
        for (u32 offset = 0xCu; offset <= 0x1Cu; offset += 4u) put(game, temp + offset, word(game, value + offset));
        copy_color_array_storage(game, first_object, address_of(value->color_array));
        copy_color_array_storage(game, &second_object, value + 0x30u);
        const u32 after = static_cast<u32>(signed_of(end - position) >> 6);
        if (count < after) {
            const u32 bytes = count << 6;
            copy_40byte_record_range(game, end - bytes, end, end);
            const Ptr<Object_08BE8700_source> source_end = end - bytes;
            const u32 middle = static_cast<u32>(signed_of(source_end - position) >> 6);
            vector->end = vector->end + bytes;
            if (signed_of(middle) > 0) {
                u32 source = source_end;
                u32 destination = end;
                for (u32 index = 0u; index != middle; ++index) {
                    source -= 0x40u;
                    destination -= 0x40u;
                    const u32 a = Ptr<Object_08BE8700_source>(source)->f4;
                    const u32 b = Ptr<Object_08BE8700_source>(source)->f8;
                    u32 floats[5];
                    for (u32 k = 0u; k < 5u; ++k) floats[k] = Ptr<Object_08BE8700_source>(source)->fC[k];
                    put(game, destination + 4u, a);
                    put(game, destination + 8u, b);
                    for (u32 k = 0u; k < 5u; ++k) put(game, destination + 0xCu + k * 4u, floats[k]);
                    assign_element_vector_and_word(game, destination + 0x20u, address_of(Ptr<Object_08BE8700_source>(source)->f20));
                    assign_element_vector_and_word(game, destination + 0x30u, address_of(Ptr<Object_08BE8700_source>(source)->f30));
                }
            }
            fill_64byte_record_slots(game, position, position + bytes, temp);
        } else {
            construct_record_copies_2(game, end, count - after, temp);
            const Ptr<Object_08BE7828_1> new_end = vector->end + ((count - after) << 6);
            vector->end = pointer_cast<Object_08BECEAC_2>(new_end);
            copy_entry_range_2(game, position, end, new_end);
            vector->end = vector->end + (after << 6);
            fill_64byte_record_slots(game, position, end, temp);
        }
        put(game, temp, kVtable);
        destroy_range_and_free(game, &second_object);
        destroy_range_and_free(game, first_object);
        func_089D6684(game, temp);
        return;
    }
    const Ptr<Object_08BE5988> begin = pointer_cast<Object_08BE5988>(vector->begin);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 6);
    put(game, frame.at(8u), size);
    if (0x03FFFFFFu - size < count) throw_length_error(game, text_08CA2338);
    const u32 grow = size < count ? count : size;
    const u32 total = size + grow;
    u32 bytes = 0xFFFFFFC0u;
    if (!(total < size)) bytes = total << 6;
    const Ptr<Object_08BE5988> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08BE5988> front = copy_entry_range_3(game, pointer_cast<Object_08BE7828>(vector->begin), position, block);
    fill_construct_records_3(game, front, count, value);
    const Ptr<Object_08BE7828_1> back = copy_entry_range_3(game, position, vector->end, front + (count << 6));
    destroy_face_color_interpolator_elements(game, pointer_cast<Object_08BE5B74>(vector->begin), vector->end, frame.at(0u));
    const Ptr<Object_08BE5988> old_block = pointer_cast<Object_08BE5988>(vector->begin);
    if (old_block != 0u) free_memory(game, old_block);
    vector->capacity = block + bytes;
    vector->end = pointer_cast<Object_08BECEAC_2>(back);
    vector->begin = pointer_cast<Object_089A0774>(block);
}

// mKeyPressEvent_destroy_and_free(this): this[0] = vtable 0x08CC9628; when this[0x24] is not null gt_core_object_release_weak(this[0x24]); mWidgetEvent_destroy_2(this); then the tail call
// free_memory(this, 0x40, 4) frees the block.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null this[0x24] (the `beqz` lands on `jal mWidgetEvent_destroy_2`; its delay slot only
// sets a0 = v1).
GT_FUNCTION(0x08BE8B78u, mKeyPressEvent_destroy_and_free, Void, (Game &game, Ptr<mKeyPressEvent> self)) {
    {
        GT_FRAME(0x10u);
        const u32 held = self->f24;
        self->method_table = methods_of_mKeyEvent;
        if (held != 0u) (void)gt_core_object_release_weak(game, held);
        (void)mWidgetEvent_destroy_2(game, pointer_cast<Object_08965984>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE8C10u, func_08BE8C10, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08BE8C34u, func_08BE8C34, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8C40u, func_08BE8C40, Word, (Game &)) {
    return 12u;
}

// Bit field of the word at self+0xE0.
GT_FUNCTION(0x08BE8C48u, mWidget_get_is_face, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 flags = self->fE0;
    return (flags >> 12u) & 0x1u;
}

// Sets flag bit 12 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8C54u, mWidget_set_is_face, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 12u)) | ((enabled & 1u) << 12u);
    self->fE0 = flags;
    return flags;
}

// Bit field of the word at self+0xE0.
GT_FUNCTION(0x08BE8C68u, mWidget_get_is_mask, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 flags = self->fE0;
    return (flags >> 13u) & 0x1u;
}

// Sets flag bit 13 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8C74u, mWidget_set_is_mask, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 13u)) | ((enabled & 1u) << 13u);
    self->fE0 = flags;
    return flags;
}

// Bit field of the word at self+0xE0.
GT_FUNCTION(0x08BE8C88u, mWidget_get_need_update, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 flags = self->fE0;
    return (flags >> 19u) & 0x1u;
}

// Sets flag bit 19 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8C94u, mWidget_set_need_update, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 19u)) | ((enabled & 1u) << 19u);
    self->fE0 = flags;
    return flags;
}

// Sets flag bit 14 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8CA8u, mWidget_set_visible, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 14u)) | ((enabled & 1u) << 14u);
    self->fE0 = flags;
    return flags;
}

// Sets flag bit 17 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8CBCu, mWidget_set_can_focus, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 17u)) | ((enabled & 1u) << 17u);
    self->fE0 = flags;
    return flags;
}

// Bit field of the word at self+0xE0.
GT_FUNCTION(0x08BE8CD0u, mWidget_get_can_default, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 flags = self->fE0;
    return (flags >> 18u) & 0x1u;
}

// Sets flag bit 18 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8CDCu, mWidget_set_can_default, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 18u)) | ((enabled & 1u) << 18u);
    self->fE0 = flags;
    return flags;
}

// Bit field of the word at self+0xE0.
GT_FUNCTION(0x08BE8CF0u, mWidget_get_tooltip, Word, (Game &game, Ptr<mWidget> self)) {
    const u32 flags = self->fE0;
    return (flags >> 23u) & 0x1u;
}

// Sets flag bit 23 of the word at +0xE0 from enabled.
GT_FUNCTION(0x08BE8CFCu, mWidget_set_tooltip, Word, (Game &game, Ptr<mWidget> self, u32 enabled)) {
    const u32 flags = (self->fE0 & ~(1u << 23u)) | ((enabled & 1u) << 23u);
    self->fE0 = flags;
    return flags;
}

GT_FUNCTION(0x08BE8D10u, mWidget_get_cursor_align_x, Float, (Game &game, Ptr<mWidget> self)) {
    return self->cursor_align_x;
}

GT_FUNCTION(0x08BE8D18u, mWidget_set_cursor_align_x, Void, (Game &game, Ptr<Object_08BE8D18> self, float value)) {
    self->cursor_align_x = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BE8D20u, mWidget_get_cursor_align_y, Float, (Game &game, Ptr<mWidget> self)) {
    return self->cursor_align_y;
}

GT_FUNCTION(0x08BE8D28u, mWidget_set_cursor_align_y, Void, (Game &game, Ptr<Object_08BE8D28> self, float value)) {
    self->cursor_align_y = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BE8D30u, mWidget_get_cursor_angle, Float, (Game &game, Ptr<mWidget> self)) {
    return self->cursor_angle;
}

GT_FUNCTION(0x08BE8D38u, mWidget_set_cursor_angle, Void, (Game &game, Ptr<Object_08BE8D38> self, float value)) {
    self->cursor_angle = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08BE8D40u, mWidget_get_tooltip_key, Word, (Game &, u32 self)) {
    return self + 204u;
}

GT_FUNCTION(0x08BE8D48u, hStream_empty_text, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8D54u, hStream_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08BE8D5Cu, func_08BE8D5C, Void, (Game &)) {
}

GT_FUNCTION(0x08BE8D64u, func_08BE8D64, Void, (Game &)) {
}

GT_FUNCTION(0x08BE8D6Cu, hStream_get_class, Word, (Game &game, Ptr<hStream> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hStream_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE8D88u, hStreamReader_empty_text, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8D94u, hStreamReader_object_size, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE8D9Cu, hStreamReader_get_class, Word, (Game &game, Ptr<hStreamReader> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hStreamReader_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE8DB8u, hStreamWriter_empty_text, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8DC4u, hStreamWriter_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08BE8DCCu, hStreamWriter_get_class, Word, (Game &game, Ptr<hStreamWriter> self)) {
    const u32 value = self->class_id;
    if (value == 0u) return hStreamWriter_the_class(game);
    return value;
}

GT_FUNCTION(0x08BE8DE8u, push_free_node, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_free_node_list_head;
        g_free_node_list_head = node;
    }
    return g_free_node_list_head;
}

GT_FUNCTION(0x08BE8E04u, func_08BE8E04, Word, (Game &game, u32 self, Ptr<Object_08965DA0_1> pointer, u32 argument_value)) {
    return mWidget_call_member(game, self + 0xFFFFFFC8u, pointer, argument_value);
}

// Passes the float argument by address to set_size_2.
GT_FUNCTION(0x08BE8E28u, mWidget_set_minimum_width, Word, (Game &game, Ptr<Object_08808D54> self, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    return set_size_2(game, self, &local_0, 0u);
}

GT_FUNCTION(0x08BE8E70u, func_08BE8E70, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8E7Cu, func_08BE8E7C, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08BE8E84u, func_08BE8E84, Word, (Game &, Ptr<Object_08BE8E70> self)) {
    return self + 16u;
}

GT_FUNCTION(0x08BE8E8Cu, func_08BE8E8C, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8E98u, func_08BE8E98, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE8EA0u, func_08BE8EA0, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8EACu, func_08BE8EAC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE8EB4u, func_08BE8EB4, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8EC0u, func_08BE8EC0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE8EC8u, func_08BE8EC8, Word, (Game &, Ptr<u32> first)) {
    return first;
}

GT_FUNCTION(0x08BE8ED0u, func_08BE8ED0, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8EDCu, func_08BE8EDC, Word, (Game &)) {
    return 20u;
}

// Reads the word at address 0, as the original does.
GT_FUNCTION(0x08BE8EE4u, func_08BE8EE4, Word, (Game &game)) {
    return word(game, 0x0u);
}

GT_FUNCTION(0x08BE8EECu, func_08BE8EEC, Void, (Game &)) {
}

GT_FUNCTION(0x08BE8EF4u, func_08BE8EF4, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F00u, func_08BE8F00, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE8F08u, func_08BE8F08, Word, (Game &, u32 first)) {
    return first;
}

GT_FUNCTION(0x08BE8F10u, func_08BE8F10, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F1Cu, func_08BE8F1C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BE8F24u, func_08BE8F24, Void, (Game &)) {
}

GT_FUNCTION(0x08BE8F2Cu, func_08BE8F2C, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F38u, func_08BE8F38, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE8F40u, func_08BE8F40, Word, (Game &, Ptr<Object_08BE8F40> first)) {
    return first;
}

GT_FUNCTION(0x08BE8F48u, func_08BE8F48, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F54u, func_08BE8F54, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE8F5Cu, func_08BE8F5C, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F68u, func_08BE8F68, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08BE8F70u, func_08BE8F70, Void, (Game &)) {
}

GT_FUNCTION(0x08BE8F78u, func_08BE8F78, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F84u, func_08BE8F84, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE8F8Cu, func_08BE8F8C, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE8F98u, func_08BE8F98, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BE902Cu, func_08BE902C, Word, (Game &)) {
    return data_empty_text_13;
}

GT_FUNCTION(0x08BE9038u, func_08BE9038, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BE9040u, assign_integer_value, Void, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x10u);
    assign_integer_object(game, self, value);
}

GT_FUNCTION(0x08BE9068u, func_08BE9068, Word, (Game &game, u32 self)) {
    return get_held_integer(game, self);
}

// get_string_value(this) -> this, after get_held_string(this).
GT_FUNCTION(0x08BE9070u, get_string_value, Void, (Game &game, u32 self, u32 a1)) {
    GT_FRAME(0x10u);
    get_held_string(game, self, a1);
}

GT_FUNCTION(0x08BE9098u, read_float_pair, Void, (Game &game, Ptr<Object_089761DC> self, Ptr<Object_08974C20_3> holder)) {
    GT_FRAME(0x10u);
    get_float_pair(game, self, holder);
}

// Copies the two floats at address 0 into a0[0] and a0[4]; returns a0.
GT_FUNCTION(0x08BE90C0u, func_08BE90C0, Word, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_at(game, 0x0u);
    self->f4 = float_at(game, 0x4u);
    return self;
}

// read_word_pair_with_sentinel with other constants:
GT_FUNCTION(0x08BE92ACu, func_08BE92AC, DoubleWord, (Game &game, Ptr<Object_08BE92AC> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

// 0x08BE9464: 0x0896A35C(node, 0, &x, 0, &y) fills two floats on the frame and the function returns y * 0.5 + x in f0.
GT_FUNCTION(0x08BE9464u, mWidget_get_cy, Float, (Game &game, u32 node)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    get_rectangle_by_mode(game, node, 0u, &local_0, 0u, &local_4);
    const float x = local_0;
    const float y = local_4;
    return hot::psp_mul(y, 0.5f) + x;
}

// 0x08BE94A4: 0x0896A35C(node, &x, 0, &y, 0) fills two floats on the frame and the function returns y * 0.5 + x in f0.
GT_FUNCTION(0x08BE94A4u, mWidget_get_cx, Float, (Game &game, u32 node)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    get_rectangle_by_mode(game, node, &local_0, 0u, &local_4, 0u);
    const float x = local_0;
    const float y = local_4;
    return hot::psp_mul(y, 0.5f) + x;
}

GT_FUNCTION(0x08BE9828u, Class_08CCDDD8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDDD8;
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x08BE9838u, Class_08CCDDD8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDDD8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A5BB5Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE9874u, func_08BE9874, Word, (Game &game, Ptr<Object_08BE8E70> self)) {
    self->method_table = methods_08CCDDD8;
    return func_08A5BB5C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08BE9884u, Class_08CCDDB0_destroy_and_free, Void, (Game &game, Ptr<Object_08BE8E70> self)) {
    self->method_table = methods_08CCDDD8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A5BB5Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE98C0u, func_08BE98C0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BE98D0u, Class_08CCDCD8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE990Cu, Class_08CCDC48_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BE991Cu, Class_08CCDC48_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE9958u, func_08BE9958, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BE9968u, Class_08CCDC00_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE99A4u, Class_08CCDBB8_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BE99B4u, Class_08CCDBB8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE99F0u, func_08BE99F0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BE9A00u, Class_08CCDB70_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BE9A3Cu, Class_08CCDAE0_destroy, Word, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_of(methods_08CCDAE0);
    return func_08A982D4(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08BE9A4Cu, Class_08CCDAE0_destroy_and_free, Void, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_of(methods_08CCDAE0);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// 0x08BE9A88: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BE9A88u, Class_08CCD990_destroy_and_free, Void, (Game &game, Ptr<Object_08BE9A88> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08BE9A88> self = value;
        const u32 characters = self->text;
        const u32 header = characters - 0xCu;
        self->method_table = methods_08CCD990;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        operator_delete(game, self);
    }
}

GT_FUNCTION(0x08BE9AFCu, Class_08CCD990_destroy, Void, (Game &game, Ptr<Object_08BE9A88> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

GT_FUNCTION(0x08BE9B60u, StringTree_erase_subtree, Void, (Game &game, Ptr<Object_0896BF44> owner, Ptr<Object_08B5F174> node)) {
    GT_FRAME(0x30u);
    if (node != 0u) {
        do {
            StringTree_erase_subtree(game, owner, node->rightmost.f0);
            const Ptr<Object_08838DA8_1> data = node->entry.f0;
            const Ptr<Object_08B5F174> next = node->leftmost.leftmost;
            const u32 representation = data - 0xCu;
            if (representation != &g_empty_string_sentinel) {
                const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) String_free_block(game, representation);
            }
            free_memory(game, node);
            node = next;
        } while (node != 0u);
    }
}

// func_XXXXXXXX (empty container accessor): see get_empty_container (guard, object, destructor).
GT_FUNCTION(0x08BE9C08u, get_mwidget_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_mwidget_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_mwidget_property_map_is_ready)) != 0u) {
            g_mwidget_property_map_end = &g_mwidget_property_map_root;
            g_08D76A48 = 0u;
            g_mwidget_property_map_root = 0u;
            g_08D76A3C = 0u;
            g_mwidget_property_map_begin = &g_mwidget_property_map_root;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_mwidget_property_map_is_ready));
            (void)libc_atexit(game, 0x0896BA28u);
        }
    }
    return &g_mwidget_property_map;
}

GT_FUNCTION(0x08BE9C88u, func_08BE9C88, Word, (Game &game, u32 self)) {
    return mWidget_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BE9F68u, mWidget_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mWidget_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BE9F70u, mWidget_destroy_from_part, Word, (Game &game, u32 self)) {
    return mWidget_destroy(game, self + 0xFFFFFFC8u);
}

// func_XXXXXXXX (pair call A: the pair at STATIC and the pair a2 points to are copied to the stack and CALLEE gets pointers to both.)
GT_FUNCTION(0x08BEA080u, func_08BEA080, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BEA080_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8B888;
    const u32 static_lo = method_08C8B884[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BE9F78(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

// func_XXXXXXXX (pair call D): see pair_call_d (pairs, callee).
GT_FUNCTION(0x08BEA7C0u, func_08BEA7C0, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BEA7C0_2> second, u32)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 second_hi = second->second_hi;
    const u32 second_lo = second->second_lo;
    const u32 static_hi = g_08C8B8B0;
    const u32 static_lo = method_08C8B8AC[0u];
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08BEA6B8(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BEA80Cu, func_08BEA80C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEA81Cu, Class_08CCDC90_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BEA9D4u, func_08BEA9D4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BEA9E4u, Class_08CCDA50_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BEAA20u, func_08BEAA20, Word, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_of(methods_08CCDAE0);
    return func_08A982D4(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08BEAA30u, Class_08CCDB28_destroy, Void, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_of(methods_08CCDAE0);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BEABE8u, func_08BEABE8, Word, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_of(methods_08CCDAE0);
    return func_08A982D4(game, pointer_cast<u32>(self));
}

GT_FUNCTION(0x08BEABF8u, Class_08CCDA98_destroy, Void, (Game &game, Ptr<Object_08BE8F40> self)) {
    self->method_table = float_of(methods_08CCDAE0);
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08BEAC34u, func_08BEAC34, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BEAC44u, Class_08CCDD68_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// func_XXXXXXXX (pair call A: the pair at STATIC and the pair a2 points to are copied to the stack and CALLEE gets pointers to both.)
GT_FUNCTION(0x08BEAD88u, func_08BEAD88, Word, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08BEAD88_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8B8C8;
    const u32 static_lo = method_08C8B8C4[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    return make_native_u32_method(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08BEADD0u, func_08BEADD0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BEADE0u, Class_08CCDD20_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// Gets an object through one member-function pointer, asks it for a string through another and assigns it to a1.
GT_FUNCTION(0x08BEBB28u, Class_08CCDB28_assign_float_pair_from_getters, Void, (Game &game, Ptr<Object_08BEBB28> self, u32 out, Ptr<Object_08BEBB28_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08BE90D8_1, local_4, 4u);
    const u32 adjustment = self->adjustment;
    const u32 base = holder->base;
    const u32 pointer = self->f14;
    const Ptr<Object_08BEBB28_object> object = base + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
    u32 method = pointer;
    if ((adjustment & 1u) != 0) method = word(game, object->method_table + pointer);
    const u32 target = call_pointer(game, method, {object, pointer, base, adjustment}).v0;
    const u32 second_adjustment = self->f20;
    const Ptr<Object_08BEBB28_receiver> receiver = target + static_cast<u32>(static_cast<s32>(second_adjustment) >> 1);
    u32 getter = 0;
    if ((second_adjustment & 1u) != 0) {
        const u32 slot = self->f1C;
        getter = word(game, receiver->method_table + slot);
    } else {
        getter = self->f1C;
    }
    call_pointer(game, getter, {address_of(local_4), receiver});
    make_float_pair_object(game, address_of(local_0), &local_4);
    if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// Reads a float pair through two member-function pointers and formats it into a string for a1.
GT_FUNCTION(0x08BEBDF0u, Class_08CCDA98_get_bound_float_pair, Word, (Game &game, Ptr<Object_08BEBDF0> self, u32 out, Ptr<Object_08BEBDF0_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[3], sp, 0u);
    const u32 delta = self->delta;
    const u32 base = holder->base;
    const u32 pointer = self->f14;
    const Ptr<Object_08BEBDF0_object> object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, object->method_table + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = self->second_delta;
    const Ptr<Object_08BEBDF0_second> second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, second->f0 + self->second_offset);
    else
        target = self->second_offset;
    const Ptr<Object_08BEBDF0_pair_value> pair_value = call_pointer(game, target, {second, first}).v0;
    sp[1] = pair_value->f0;
    sp[2] = pair_value->f4;
    make_float_pair_object(game, address_of(sp[0]), pointer_cast<Object_08BE90D8_1>(&sp[1]));
    if (out != address_of(sp[0])) gt_core_holder_reset(game, out, sp[0]);
    return gt_core_holder_destroy(game, &sp[0]);
}

} // namespace gt::game
