// Functions from 08C08000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA7.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// mImageFace_call_member for a caller that holds the address 0x38 bytes past the start of the object
GT_FUNCTION(0x08C08004u, func_08C08004, Word, (Game &game, u32 inner, Ptr<Object_089DFA40_1> pointer, u32 argument_value)) {
    return mImageFace_call_member(game, inner + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C08028u, func_08C08028, Word, (Game &)) {
    return data_08C8D43C;
}

GT_FUNCTION(0x08C08034u, func_08C08034, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0803Cu, func_08C0803C, Word, (Game &)) {
    return data_08C8D43C;
}

GT_FUNCTION(0x08C08048u, func_08C08048, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C08050u, func_08C08050, Word, (Game &)) {
    return data_08C8D43C;
}

GT_FUNCTION(0x08C0805Cu, func_08C0805C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C08064u, func_08C08064, Word, (Game &)) {
    return data_08C8D43C;
}

GT_FUNCTION(0x08C08070u, func_08C08070, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C08150u, func_08C08150, DoubleWord, (Game &game, Ptr<Object_08C08150> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C08714u, func_08C08714, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C08714_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8D544;
    const u32 static_lo = method_08C8D540[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C0860C(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0875Cu, func_08C0875C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0876Cu, Class_08CCF868_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C087A8u, func_08C087A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C087B8u, Class_08CCF7D8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE210;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C087F4u, func_08C087F4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C08804u, Class_08CCF820_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDBB8;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C08840u, func_08C08840, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C08850u, Class_08CCF790_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C08F6Cu, mImageFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mImageFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C08F74u, mImageFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mImageFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0921Cu, func_08C0921C, Word, (Game &game, u32 self)) {
    return mImageFace_property_map(game, self + 0xFFFFFFC8u);
}

// Resizes a list of 8-byte entries to match the object's count, telling the listener about each one.
GT_FUNCTION(0x08C09224u, Class_08CCF778_read_float_pair_list, Void, (Game &game, Ptr<Object_08C09224> self, Ptr<Object_08970758_1> listener)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08BF1768_3, local_4, 4u);
    GT_LOCAL(Object_08BF1768_3, local_C, 0xCu);
    const s32 count = static_cast<s32>(self->count);
    if (count > 0) {
        const Ptr<Object_089E8408_current> list = self->list;
        const Ptr<Object_08BF0C9C_1> end = list->f0[1u];
        const Ptr<Object_089DCCD0_begin> begin = list->f0[0u];
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
        if (static_cast<u32>(count) < size) {
            erase_float_pairs(game, list, address_of(begin->float_pairs[count]), pointer_cast<Object_08BF1080_2>(end));
        } else {
            fill_insert_float_pairs(game, list, pointer_cast<Object_08BF0DA0>(end), static_cast<u32>(count) - size, &local_C);
        }
        s32 index = 0;
        do {
            const Ptr<Object_089E8408_current> entries = self->list;
            const Ptr<Object_089FB5B4_vtable> table = listener->method_table;
            const u32 offset = static_cast<u32>(index) << 3;
            const Ptr<Object_089DCCD0_begin> data = entries->f0[0u];
            put(game, frame.at(0x18), &g_empty_string_table);
            put(game, frame.at(0x20), data + offset);
            put(game, frame.at(0x1C), 0xFFFFFFFFu);
            put(game, frame.at(0x14), methods_08CCDA08);
            const u32 method = table->read_method;
            ++index;
            call_pointer(game, method, {listener, frame.at(0x14), table});
            const u32 text = word(game, frame.at(0x18));
            put(game, frame.at(0x14), methods_08CCD990);
            const u32 rep = text - 0xCu;
            if (rep != &g_empty_string_sentinel) {
                const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
                if (left <= 0) String_free_block(game, rep);
            }
        } while (count != index);
        return;
    }
    Ptr<Object_089E8408_current> list = self->list;
    const Ptr<Object_08BF0C9C_1> end = list->f0[1u];
    const Ptr<Object_089DCCD0_begin> begin = list->f0[0u];
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (size >= 2u) {
        erase_float_pairs(game, list, address_of(begin->float_pairs[1u]), pointer_cast<Object_08BF1080_2>(end));
    } else {
        fill_insert_float_pairs(game, list, pointer_cast<Object_08BF0DA0>(end), 1u - size, &local_4);
    }
    list = self->list;
    const Ptr<Object_089DCCD0_begin> data = list->f0[0u];
    put(game, frame.at(0x18), &g_empty_string_table);
    put(game, frame.at(0x14), methods_08CCDA08);
    put(game, frame.at(0x1C), 0xFFFFFFFFu);
    put(game, frame.at(0x20), data);
    Class_08CCDA08_parse_two_floats(game, frame.at(0x14), listener);
    const u32 text = word(game, frame.at(0x18));
    const u32 rep = text - 0xCu;
    put(game, frame.at(0x14), methods_08CCD990);
    if (rep != &g_empty_string_sentinel) {
        const s32 left = static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu));
        if (left <= 0) String_free_block(game, rep);
    }
}

GT_FUNCTION(0x08C09434u, Class_08CCF778_destroy, Void, (Game &game, Ptr<Object_08C09224> self)) {
    const u32 text = self->text;
    const u32 rep = text - 0xCu;
    GT_FRAME(0x20u);
    self->method_table = methods_08CCD990;
    if (rep == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// 0x08C09498: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08C09498u, Class_08CCF778_destroy_and_delete, Void, (Game &game, Ptr<Object_08C09224> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<Object_08C09224> self = value;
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

GT_FUNCTION(0x08C0950Cu, func_08C0950C, Word, (Game &)) {
    return data_08C8D608;
}

GT_FUNCTION(0x08C09518u, func_08C09518, Word, (Game &)) {
    return 32u;
}

// is_virtual_result_nonzero(this) -> whether the virtual +0x20 returns nonzero.
GT_FUNCTION(0x08C09520u, is_virtual_result_nonzero, Word, (Game &game, Ptr<Object_08C09520> self)) {
    GT_FRAME(0x10u);
    return call_pointer(game, self->f0->f20, {self}).v0 != 0u ? 1u : 0u;
}

GT_FUNCTION(0x08C09548u, mIconBox_get_step_min, Word, (Game &game, Ptr<Object_08C09548> self)) {
    return self->step_min;
}

GT_FUNCTION(0x08C09550u, mIconBox_set_step_min, Void, (Game &game, Ptr<Object_08C09550> self, u32 value)) {
    self->step_min = value;
}

GT_FUNCTION(0x08C09558u, mIconBox_get_step_max, Word, (Game &game, Ptr<Object_08C09558> self)) {
    return self->step_max;
}

GT_FUNCTION(0x08C09560u, mIconBox_set_step_max, Void, (Game &game, Ptr<Object_08C09560> self, u32 value)) {
    self->step_max = value;
}

GT_FUNCTION(0x08C09568u, mIconBox_get_interpolate_ratio, Float, (Game &game, Ptr<mIconBox> self)) {
    return self->interpolate_ratio;
}

GT_FUNCTION(0x08C09570u, mIconBox_set_interpolate_ratio, Void, (Game &game, Ptr<Object_08C09570> self, float value)) {
    self->interpolate_ratio = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C09578u, mIconBox_get_h_magnify, Float, (Game &game, Ptr<mIconBox> self)) {
    return self->h_magnify;
}

GT_FUNCTION(0x08C09580u, mIconBox_set_h_magnify, Void, (Game &game, Ptr<Object_08C09580> self, float value)) {
    self->h_magnify = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C09588u, mIconBox_get_v_magnify, Float, (Game &game, Ptr<mIconBox> self)) {
    return self->v_magnify;
}

GT_FUNCTION(0x08C09590u, mIconBox_set_v_magnify, Void, (Game &game, Ptr<Object_08C09590> self, float value)) {
    self->v_magnify = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C09598u, mIconBox_get_x_scroll_point, Float, (Game &game, Ptr<mIconBox> self)) {
    return self->x_scroll_point;
}

GT_FUNCTION(0x08C095A0u, mIconBox_set_x_scroll_point, Void, (Game &game, Ptr<Object_08C095A0> self, float value)) {
    self->x_scroll_point = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C095A8u, mIconBox_get_y_scroll_point, Float, (Game &game, Ptr<mIconBox> self)) {
    return self->y_scroll_point;
}

GT_FUNCTION(0x08C095B0u, mIconBox_set_y_scroll_point, Void, (Game &game, Ptr<Object_08C095B0> self, float value)) {
    self->y_scroll_point = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C095B8u, mIconBox_get_x_alignment, Float, (Game &game, Ptr<Object_08C095B8> self)) {
    return self->x_alignment;
}

GT_FUNCTION(0x08C095C0u, mIconBox_set_x_alignment, Void, (Game &game, Ptr<mIconBox> self, float value)) {
    self->x_alignment = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C095C8u, mIconBox_get_y_alignment, Float, (Game &game, Ptr<Object_08C095C8> self)) {
    return self->y_alignment;
}

GT_FUNCTION(0x08C095D0u, mIconBox_set_y_alignment, Void, (Game &game, Ptr<mIconBox> self, float value)) {
    self->y_alignment = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C095D8u, mIconBox_get_focus_active, Word, (Game &game, Ptr<mIconBox> self)) {
    return self->flags & 1u;
}

GT_FUNCTION(0x08C095E4u, mIconBox_set_focus_active, Word, (Game &game, Ptr<mIconBox> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 0)) | (bit << 0);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x08C095F8u, mIconBox_get_repeat, Word, (Game &game, Ptr<mIconBox> self)) {
    return (self->flags >> 1) & 1u;
}

GT_FUNCTION(0x08C09604u, mIconBox_set_repeat, Word, (Game &game, Ptr<mIconBox> self, u32 flag)) {
    const u32 bit = flag & 1u;
    const u32 value = (self->flags & ~(1u << 1)) | (bit << 1);
    self->flags = value;
    return value;
}

GT_FUNCTION(0x08C09618u, mIconBox_get_keep_scroll_point, Word, (Game &game, Ptr<mIconBox> self)) {
    const u32 flags = self->flags;
    return (flags >> 2u) & 0x1u;
}

GT_FUNCTION(0x08C09624u, mIconBox_set_keep_scroll_point, Word, (Game &game, Ptr<mIconBox> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 2u)) | ((enabled & 1u) << 2u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08C09638u, mIconBox_get_adjust_scale, Word, (Game &game, Ptr<mIconBox> self)) {
    return (self->flags >> 3) & 1u;
}

GT_FUNCTION(0x08C09644u, mIconBox_set_adjust_scale, Word, (Game &game, Ptr<mIconBox> self, u32 enabled)) {
    const u32 flags = (self->flags & ~(1u << 3u)) | ((enabled & 1u) << 3u);
    self->flags = flags;
    return flags;
}

GT_FUNCTION(0x08C09658u, mIconBox_get_focus_index, Word, (Game &game, Ptr<Object_08C09658> self)) {
    return self->focus_index;
}

GT_FUNCTION(0x08C09660u, mIconBox_get_drag_index, Word, (Game &game, Ptr<Object_08C09660> self)) {
    return self->drag_index;
}

GT_FUNCTION(0x08C09668u, mIconBox_set_drag_index, Void, (Game &game, Ptr<Object_08C09668> self, u32 value)) {
    self->drag_index = value;
}

GT_FUNCTION(0x08C09670u, push_m_2, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_m_2_node_list;
        g_m_2_node_list = node;
    }
    return g_m_2_node_list;
}

// mIconBox_call_member for a caller that holds the address 0x38 bytes past the start of the object
GT_FUNCTION(0x08C0968Cu, func_08C0968C, Word, (Game &game, u32 inner, Ptr<Object_089E5084_1> pointer, u32 argument_value)) {
    return mIconBox_call_member(game, inner + 0xFFFFFFC8u, pointer, argument_value);
}

// has_matching_id with other constants:
GT_FUNCTION(0x08C096B0u, has_matching_id_2, Word, (Game &game, Ptr<Object_08C096B0> self, Ptr<Object_08C096B0_1> other)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C096B0_table> table = other->table;
    const u32 id = call_pointer(game, table->f114, {other}).v0;
    const u32 kept = self->f1C;
    return id == kept ? 1u : 0u;
}

GT_FUNCTION(0x08C096ECu, Class_08CCF8E8_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF8E8;
    destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
}

GT_FUNCTION(0x08C096FCu, Class_08CCF8E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCF8E8;
    {
        GT_FRAME(0x10u);
        destroy_tree_object_registry(game, pointer_cast<Object_089FD794>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C09730u, Class_08CCF8F8_call_member_pointer, Word, (Game &game, Ptr<Object_08C09730> ptmf, u32 self, u32 argument)) {
    const u32 tagged = ptmf->tagged;
    const Ptr<Object_08C09730_target_this> target_this = self + static_cast<u32>(static_cast<s32>(tagged) >> 1);
    u32 function;
    if ((tagged & 1u) != 0u) {
        const u32 offset = ptmf->offset;
        function = word(game, target_this->method_table + offset);
    } else {
        function = ptmf->offset;
    }
    GT_FRAME(0x10u);
    return call_pointer(game, function, {target_this, argument}).v0;
}

GT_FUNCTION(0x08C0977Cu, func_08C0977C, Word, (Game &)) {
    return data_08C8D60C;
}

GT_FUNCTION(0x08C09788u, func_08C09788, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C09790u, func_08C09790, Word, (Game &)) {
    return data_08C8D60C;
}

GT_FUNCTION(0x08C0979Cu, func_08C0979C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C097A4u, func_08C097A4, Word, (Game &)) {
    return data_08C8D60C;
}

GT_FUNCTION(0x08C097B0u, func_08C097B0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C097B8u, func_08C097B8, Word, (Game &)) {
    return data_08C8D60C;
}

GT_FUNCTION(0x08C097C4u, func_08C097C4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C09864u, func_08C09864, DoubleWord, (Game &game, Ptr<Object_08C09864> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C098ACu, func_08C098AC, Word, (Game &game, Ptr<Object_08C09730> self)) {
    self->method_table = methods_08CCEAA0;
    return methods_08CCEAA0;
}

GT_FUNCTION(0x08C098BCu, func_08C098BC, Void, (Game &game, Ptr<Object_08C09730> self)) {
    self->method_table = methods_08CCEAA0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08C098CCu, get_m_2, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_m_2_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_m_2_property_map_is_ready)) != 0u) {
            g_08D76EB4 = &g_08D76EA8;
            g_08D76EB8 = 0u;
            g_08D76EA8 = 0u;
            g_m_2_map_root = 0u;
            g_08D76EB0 = &g_08D76EA8;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_m_2_property_map_is_ready));
            (void)libc_atexit(game, 0x089E6748u);
        }
    }
    return &g_m_2_property_map;
}

GT_FUNCTION(0x08C0994Cu, func_08C0994C, Word, (Game &game, u32 self)) {
    return mIconBox_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C09954u, mIconBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mIconBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0995Cu, mIconBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mIconBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C09DD8u, func_08C09DD8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C09DE8u, Class_08CCF9A0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBE980;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C09E24u, func_08C09E24, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C09E34u, Class_08CCF910_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCDC48;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C09E70u, func_08C09E70, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C09E80u, Class_08CCF958_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C09EBCu, func_08C09EBC, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C09ECCu, Class_08CCF9E8_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C0A010u, func_08C0A010, Void, (Game &game, Ptr<Object_08808D54> owner, u32 holder_source, Ptr<Object_08C0A010_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8D6C4;
    const u32 static_lo = method_08C8D6C0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C09F08(game, owner, holder_source, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C0A850u, func_08C0A850, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C0A860u, func_08C0A860, Void, (Game &, u32 cursor, Ptr<Object_08C0A860_1> last)) {
    while (cursor != last) cursor += 0x4u;
}

// insert_word_before_position(vector = a0, position = a1, value = a2): a vector of words: insert *value before `position`. Room left (finish != end of storage): a non-null finish first receives the last element (finish[0] = finish[-1]), vector[4] = finish + 4, gt_libc_memmove(finish - bytes, position, bytes) with bytes = ((finish - 4) - position) rounded down to words moves the tail up, position[0] = the value (read before the move). No room: the new capacity is 1 element (empty), twice the size, or the maximum when that overflows (a size of 0x3FFFFFFF reports through throw_length_error(0x08CA7CD8) first); allocate_memory(capacity * 4, 4) allocates, func_08C0A870 copies the head [start, position) (the answer is where the new element goes: it gets *value when not null) and the tail [position, finish) behind it, func_08C0A860(start, finish, sp) ends the old range, free_memory(start, capacity bytes, 4) frees it when not null, and vector = (new start, new finish, new start + capacity bytes). v0 = the last callee's, or the new end of storage.
// Branches the routes do not take (checked against the asm by hand): room left in the vector (the in-place insert and the memmove), a non-empty vector growing (doubling) and the free of the old storage; every compared case grew an empty vector.
GT_FUNCTION(0x08C0A8A0u, insert_word_before_position, Void, (Game &game, Ptr<Object_08C0A8A0> vector, Ptr<Object_08C0A860_1> position, Ptr<Object_08C0A8A0_2> value)) {
    GT_FRAME(0x30);
    Ptr<Object_08C0A860_1> finish = vector->end;
    const u32 storage_end = vector->capacity;
    if (finish != storage_end) {
        Ptr<Object_08C0A860_1> top = finish;
        if (finish != 0u) {
            finish->f0 = word(game, finish - 4u);
            finish = vector->end;
            top = finish;
        }
        const u32 bytes = ((top - 4u) - position) & ~3u;
        vector->end = finish + 4u;
        const u32 moved = value->character;
        gt_libc_memmove(game, top - bytes, pointer_cast<u8>(position), bytes);
        position->f0 = moved;
        return;
    }
    const s32 size = signed_of(finish - vector->start) >> 2;
    if (size == 0x3FFFFFFF) (void)throw_length_error(game, text_08CA7CD8);
    u32 capacity_bytes;
    if (size == 0) {
        capacity_bytes = 4u;
    } else {
        const u32 doubled = static_cast<u32>(size) << 1;
        capacity_bytes = doubled < static_cast<u32>(size) ? 0xFFFFFFFCu : doubled << 2;
    }
    const u32 fresh = allocate_memory(game, capacity_bytes, 4u);
    const Ptr<Object_08C0A8A0_end_of_head> end_of_head = func_08C0A870(game, vector->start, position, fresh);
    if (end_of_head != 0u) end_of_head->f0 = value->character;
    const Ptr<Object_08C0A860_1> new_finish = func_08C0A870(game, position, vector->end, end_of_head + 4u);
    func_08C0A860(game, vector->start, vector->end);
    const u32 old_start = vector->start;
    if (old_start != 0u) (void)free_memory(game, old_start);
    const u32 new_end = fresh + capacity_bytes;
    vector->capacity = new_end;
    vector->end = new_finish;
    vector->start = fresh;
}

GT_FUNCTION(0x08C0AA00u, mHScrollbar_destroy_from_part, Word, (Game &game, u32 self)) {
    return mHScrollbar_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA08u, mHScrollbar_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mHScrollbar_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA10u, mHBox_destroy_from_part, Word, (Game &game, u32 self)) {
    return mHBox_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA18u, mHBox_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mHBox_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0AA20u, func_08C0AA20, Float, (Game &game, Ptr<Object_08C0AA20> self)) {
    return self->f248;
}

GT_FUNCTION(0x08C0AA28u, func_08C0AA28, Void, (Game &game, Ptr<Object_08C0AA28> self, float value)) {
    self->f248 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0AA30u, func_08C0AA30, Float, (Game &game, Ptr<Object_08C0AA30> self)) {
    return self->f24C;
}

GT_FUNCTION(0x08C0AA38u, func_08C0AA38, Void, (Game &game, Ptr<Object_08C0AA38> self, float value)) {
    self->f24C = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0AA40u, func_08C0AA40, Float, (Game &game, Ptr<Object_08C0AA40> self)) {
    return self->f250;
}

GT_FUNCTION(0x08C0AA48u, func_08C0AA48, Void, (Game &game, Ptr<Object_08C0AA48> self, float value)) {
    self->f250 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0AA50u, func_08C0AA50, Float, (Game &game, Ptr<Object_08C0AA50> self)) {
    return self->f254;
}

GT_FUNCTION(0x08C0AA58u, func_08C0AA58, Void, (Game &game, Ptr<Object_08C0AA58> self, float value)) {
    self->f254 = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0AA60u, func_08C0AA60, Word, (Game &game, Ptr<Object_08C0AA60> self)) {
    return self->f260;
}

GT_FUNCTION(0x08C0AA68u, func_08C0AA68, Void, (Game &game, Ptr<Object_08C0AA68> self, u32 value)) {
    self->f260 = value;
}

GT_FUNCTION(0x08C0AA70u, func_08C0AA70, Word, (Game &game, Ptr<Object_08C0AA70> self)) {
    return self->f261;
}

GT_FUNCTION(0x08C0AA78u, func_08C0AA78, Void, (Game &game, Ptr<Object_08C0AA78> self, u32 value)) {
    self->f261 = value;
}

GT_FUNCTION(0x08C0AA80u, func_08C0AA80, Word, (Game &game, Ptr<Object_08C0AA80> self)) {
    return self->f262;
}

GT_FUNCTION(0x08C0AA88u, func_08C0AA88, Void, (Game &game, Ptr<Object_08C0AA88> self, u32 value)) {
    self->f262 = value;
}

GT_FUNCTION(0x08C0AA90u, func_08C0AA90, Word, (Game &game, Ptr<Object_08C0AA90> self)) {
    return self->fE6C;
}

GT_FUNCTION(0x08C0AA98u, func_08C0AA98, Void, (Game &game, Ptr<Object_08C0AA98> self, u32 value)) {
    self->fE6C = value;
}

GT_FUNCTION(0x08C0AAA0u, push_node_to_list, Word, (Game &game, Ptr<Object_08C0AAA0> node)) {
    if (node != 0u) {
        node->next = g_08D76EC8;
        g_08D76EC8 = node;
    }
    return g_08D76EC8;
}

// mGraphFace_call_member for a caller that holds the address 0x38 bytes past the start of the object
GT_FUNCTION(0x08C0AABCu, func_08C0AABC, Word, (Game &game, u32 inner, Ptr<Object_089EDBFC_1> pointer, u32 argument_value)) {
    return mGraphFace_call_member(game, inner + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0AAC4u, init_m, Void, (Game &game, Ptr<Object_08C0AAA0> self, u32 text, Ptr<Object_08C0AAC4_2> pair)) {
    const u32 first = pair->low;
    const u32 second = pair->high;
    self->text = text;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    push_node_to_list(game, self);
}

// call_member_with_truth_value with the method stored at 08C8D840, handed over as a copy on the stack
GT_FUNCTION(0x08C0ABB0u, call_stored_truth_value_method, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D844;
    const u32 method_first = method_08C8D840[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_truth_value(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_truth_value with the method stored at 08C8D848, handed over as a copy on the stack
GT_FUNCTION(0x08C0ABE4u, call_stored_truth_value_method_2, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D84C;
    const u32 method_first = method_08C8D848[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_truth_value(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_truth_value with the method stored at 08C8D850, handed over as a copy on the stack
GT_FUNCTION(0x08C0AC18u, call_stored_truth_value_method_3, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D854;
    const u32 method_first = method_08C8D850[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_truth_value(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_float_query with the method stored at 08C8D858, handed over as a copy on the stack
GT_FUNCTION(0x08C0AD1Cu, func_08C0AD1C, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D85C;
    const u32 method_first = method_08C8D858[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_float_query(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_float_query with the method stored at 08C8D860, handed over as a copy on the stack
GT_FUNCTION(0x08C0AD50u, func_08C0AD50, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D864;
    const u32 method_first = method_08C8D860[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_float_query(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_float_query with the method stored at 08C8D868, handed over as a copy on the stack
GT_FUNCTION(0x08C0AD84u, func_08C0AD84, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D86C;
    const u32 method_first = method_08C8D868[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_float_query(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_float_query with the method stored at 08C8D870, handed over as a copy on the stack
GT_FUNCTION(0x08C0ADB8u, func_08C0ADB8, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D874;
    const u32 method_first = method_08C8D870[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_float_query(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_float_query with the method stored at 08C8D878, handed over as a copy on the stack
GT_FUNCTION(0x08C0ADECu, func_08C0ADEC, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D87C;
    const u32 method_first = method_08C8D878[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_float_query(game, first_argument, source, count, argument, frame.at(0x0u));
}

// call_member_with_raw_query with the method stored at 08C8D880, handed over as a copy on the stack
GT_FUNCTION(0x08C0AEF0u, call_stored_raw_query_method, Void, (Game &game, u32 first_argument, u32 source, u32 count, u32 argument)) {
    const u32 method_second = g_08C8D884;
    const u32 method_first = method_08C8D880[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), method_second);
    put(game, frame.at(0x0u), method_first);
    call_member_with_raw_query(game, first_argument, source, count, argument, frame.at(0x0u));
}

GT_FUNCTION(0x08C0AFC4u, mGraphFace_action_enabled, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8D8A4;
    const u32 first = method_08C8D8A0[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0AF24_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_int_result(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C0AFF8u, mGraphFace_turn_back, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8D8AC;
    const u32 first = method_08C8D8A8[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0AF24_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_int_result(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C0B02Cu, mGraphFace_repeat, Word, (Game &game, u32 destination, u32 a1)) {
    const u32 second = g_08C8D8B4;
    const u32 first = method_08C8D8B0[0u];
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C0AF24_4, local_0, 0u);
    local_0.f4 = second;
    local_0.f0 = first;
    return build_int_result(game, destination, a1, 0u, 0u, &local_0);
}

GT_FUNCTION(0x08C0B100u, mGraphFace_velocity, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8D8BC;
    const u32 first = method_08C8D8B8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_float_result(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B134u, mGraphFace_tail_ratio, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8D8C4;
    const u32 first = method_08C8D8C0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_float_result(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B168u, mGraphFace_tail_length, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8D8CC;
    const u32 first = method_08C8D8C8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_float_result(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B19Cu, mGraphFace_head_ratio, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8D8D4;
    const u32 first = method_08C8D8D0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_float_result(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B1D0u, mGraphFace_head_length, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8D8DC;
    const u32 first = method_08C8D8D8[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_float_result(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B2A4u, mGraphFace_repeat_wait, Word, (Game &game, u32 destination, u32 source)) {
    const u32 second = g_08C8D8E4;
    const u32 first = method_08C8D8E0[0u];
    GT_FRAME(0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return build_int_result_2(game, destination, source, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08C0B2D8u, get_graph_face_property_map, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        if (g_graph_face_property_map_is_ready == 0 && static_cast<u32>(cxa_guard_acquire(game, &g_graph_face_property_map_is_ready)) != 0u) {
            g_08D76EDC = &g_08D76ED0;
            g_08D76EE0 = 0u;
            g_08D76ED0 = 0u;
            g_graph_face_map_root = 0u;
            g_08D76ED8 = &g_08D76ED0;
            (void)cxa_guard_release(game, pointer_cast<Object_08B64494>(&g_graph_face_property_map_is_ready));
            (void)libc_atexit(game, 0x089EF1E4u);
        }
    }
    return &g_graph_face_property_map;
}

GT_FUNCTION(0x08C0B358u, func_08C0B358, Word, (Game &game, u32 self)) {
    return mGraphFace_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B360u, mGraphFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mGraphFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B368u, mGraphFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mGraphFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B370u, mGraphFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mGraphFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x08C0B3B0u, func_08C0B3B0, Word, (Game &)) {
    return data_08C8D8E8;
}

GT_FUNCTION(0x08C0B3BCu, func_08C0B3BC, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C0B3C4u, hMethodObject_empty_text, Word, (Game &)) {
    return data_empty_text_24;
}

GT_FUNCTION(0x08C0B3D0u, hMethodObject_object_size, Word, (Game &)) {
    return 28u;
}

GT_FUNCTION(0x08C0B3D8u, func_08C0B3D8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C0B3E0u, func_08C0B3E0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C0B3E8u, hMethodObject_set_held_object, Word, (Game &game, Ptr<hMethodObject> self, Ptr<Object_08C0B3E8_1> object)) {
    const Ptr<u32> member = address_of(self->held_object);
    if (member == object) return member;
    return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), object->held_object);
}

GT_FUNCTION(0x08C0B404u, func_08C0B404, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C0B40Cu, hMethodObject_get_class, Word, (Game &game, Ptr<hMethodObject> self)) {
    const u32 value = self->type_id;
    if (value == 0u) return hMethodObject_the_class(game);
    return value;
}

GT_FUNCTION(0x08C0B428u, push_node_to_list_2, Word, (Game &game, Ptr<Object_08BE8DE8> node)) {
    if (node != 0u) {
        node->fC = g_node_list_2;
        g_node_list_2 = node;
    }
    return g_node_list_2;
}

// mFrameImageFace_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0B444u, func_08C0B444, Word, (Game &game, u32 subobject, Ptr<Object_089F17B0_1> pointer, u32 argument_value)) {
    return mFrameImageFace_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0B468u, mFrameImageFace_destroy_from_part, Word, (Game &game, u32 self)) {
    return mFrameImageFace_destroy(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B470u, mFrameImageFace_destroy_and_free_from_part, Void, (Game &game, u32 self)) {
    mFrameImageFace_destroy_and_free(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B4F8u, func_08C0B4F8, Word, (Game &game, u32 self)) {
    return mFrameImageFace_property_map(game, self + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08C0B500u, func_08C0B500, Word, (Game &)) {
    return data_08C8D974;
}

GT_FUNCTION(0x08C0B50Cu, func_08C0B50C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0B514u, mFadeActor_get_slope, Float, (Game &game, Ptr<mFadeActor> self)) {
    return self->slope;
}

GT_FUNCTION(0x08C0B51Cu, mFadeActor_set_slope, Void, (Game &game, Ptr<Object_08C0B51C> self, float value)) {
    self->slope = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0B524u, mFadeActor_get_src_over, Float, (Game &game, Ptr<mFadeActor> self)) {
    return self->src_over;
}

GT_FUNCTION(0x08C0B52Cu, mFadeActor_set_src_over, Void, (Game &game, Ptr<Object_08C0B52C> self, float value)) {
    self->src_over = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0B534u, mFadeActor_get_dest_over, Float, (Game &game, Ptr<mFadeActor> self)) {
    return self->dest_over;
}

GT_FUNCTION(0x08C0B53Cu, mFadeActor_set_dest_over, Void, (Game &game, Ptr<Object_08C0B53C> self, float value)) {
    self->dest_over = std::bit_cast<u32>(value);
}

GT_FUNCTION(0x08C0B544u, mFadeActor_get_repeat, Word, (Game &game, Ptr<mFadeActor> self)) {
    return self->repeat;
}

GT_FUNCTION(0x08C0B54Cu, mFadeActor_set_repeat, Void, (Game &game, Ptr<mFadeActor> self, u32 value)) {
    self->repeat = value;
}

// Sets both floats at a0+0x90 and a0+0x94.
GT_FUNCTION(0x08C0B554u, func_08C0B554, Void, (Game &game, Ptr<Object_08C0B554> object, float value)) {
    object->f90 = value;
    object->f94 = value;
}

GT_FUNCTION(0x08C0B560u, push_node_to_list_3, Word, (Game &game, Ptr<Object_08C0B560> node)) {
    if (node != 0u) {
        node->next = g_node_list_3;
        g_node_list_3 = node;
    }
    return g_node_list_3;
}

// mFadeActor_call_member for the object that starts 0x38 bytes before `subobject`
GT_FUNCTION(0x08C0B57Cu, func_08C0B57C, Word, (Game &game, u32 subobject, Ptr<Object_089F6300_1> pointer, u32 argument_value)) {
    return mFadeActor_call_member(game, subobject + 0xFFFFFFC8u, pointer, argument_value);
}

GT_FUNCTION(0x08C0B584u, func_08C0B584, Word, (Game &game, Ptr<Object_08C0B560> self, u32 value, Ptr<Object_08C0B584_2> pair)) {
    const u32 first = pair->f0;
    const u32 second = pair->f4;
    self->f0 = value;
    self->f8 = second;
    self->f4 = first;
    self->next = 0u;
    return push_node_to_list_3(game, self);
}

GT_FUNCTION(0x08C0B5A0u, func_08C0B5A0, Word, (Game &)) {
    return data_08C8D990;
}

GT_FUNCTION(0x08C0B5ACu, func_08C0B5AC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C0B5B4u, func_08C0B5B4, Word, (Game &)) {
    return data_08C8D990;
}

GT_FUNCTION(0x08C0B5C0u, func_08C0B5C0, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0B5C8u, func_08C0B5C8, Word, (Game &)) {
    return data_08C8D990;
}

GT_FUNCTION(0x08C0B5D4u, func_08C0B5D4, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C0B674u, func_08C0B674, DoubleWord, (Game &game, Ptr<Object_08C0B674> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C0B9B4u, func_08C0B9B4, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C0B9C4u, Class_08CCFC00_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBEA10;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

// Calls a member-function pointer to get an object, then a second one on it with the float.
GT_FUNCTION(0x08C0BABCu, Class_08CCFC48_call_getter_then_float_method, Word, (Game &game, Ptr<Object_08BEB08C> self, u32 object, float amount)) {
    u32 method = 0u;
    Ptr<Object_08C0BABC_receiver> receiver = 0u;
    u32 value = 0u;
    {
        GT_FRAME(0x20u);
        const u32 flags = self->flags;
        const Ptr<Object_08C0BABC_adjusted> adjusted = object + static_cast<u32>(static_cast<s32>(flags) >> 1);
        const u32 pointer = self->f14;
        u32 getter = pointer;
        if ((flags & 1u) != 0u) getter = word(game, adjusted->base + pointer);
        value = call_pointer(game, getter, {adjusted, object, pointer}).v0;
        const u32 second_flags = self->second_flags;
        receiver = value + static_cast<u32>(static_cast<s32>(second_flags) >> 1);
        if ((second_flags & 1u) != 0u) {
            const Ptr<Object_08C0BABC_slot> slot = receiver->base + self->slot_offset;
            method = slot->method;
            low_word_before(game, slot);
        } else {
            method = self->slot_offset;
            low_word_before(game, 0u);
        }
    }
    return call_address(game, method, {receiver, value}, {amount}).v0;
}

} // namespace gt::game
