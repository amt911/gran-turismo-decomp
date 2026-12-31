// Structured rewrites of functions from 089D4968 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA6.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089D.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Registration step for the object at a0: builds the temporary at sp+4 (08B85EB8), calls the vtable method at +0x108 on it, takes
// the value back (releasing the temporary), registers it at +0x38 (08A5BA08/08A5B930) and sets the object's three callbacks.
GT_FUNCTION(0x089D5970u, mKeyPressEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA6DB0, frame.at(1u));
    call_address(game, method, {self, frame.at(4u)});
    const u32 cell = word(game, frame.at(4u));
    const u32 text = cell - 0xCu;
    if (text != &g_empty_string_sentinel) {
        if (static_cast<s32>(exchange_and_add(game, cell - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, text);
        }
    }
    const Ptr<Object_08808D54> found = mKeyEvent_the_class(game);
    if (found != 0u) gt_core_object_retain_weak(game, found);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, found);
    register_method_by_symbol(game, self, &g_method_symbol, 0x089D5A90u);
    register_value_member_with_pair(game, self, table_member_registrations, 0x089D58D0u);
    return register_attribute_with_one_handler(game, self, text_08CA6DC0, 0x089D57ECu, 0u);
}

// Builds the formatter 0x08C8D174 on the frame slot and parses word(a1) into self+0x7C (08B20920 / 08B20A54).
GT_FUNCTION(0x089D86E8u, mInterpolator_set_operation_type_name, Word, (Game &game, Ptr<mInterpolator> self, Ptr<Object_089D86E8_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B20920, local_0, 0u);
    set_entries_and_count_2(game, &local_0, data_operation_type_names);
    const u32 parsed = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_0), holder->f0, 0u);
    self->operation_type_name = parsed;
    return parsed;
}

// Stores float f12 into the entry self->vtable[0x1D4](self, index) + 0x18; with the byte at self+0x8C set the index counts
// from the end: count(self) - index - 1. Leaves the entry in v0.
GT_FUNCTION(0x089DA210u, mInterpolator_setTension, Word, (Game &game, Ptr<Object_089DA210> self, u32 index, float value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089DA210_vtable> vtable = self->f0;
    const u32 reversed = self->reverse_flag;
    const u32 entry_at = vtable->entry_at_method;
    if (reversed != 0u) {
        const u32 count = call_pointer(game, vtable->count_method, {self, index}).v0;
        index = count - index - 1u;
    }
    const Ptr<Object_089DA210_result> entry = call_address(game, entry_at, {self, index}).v0;
    entry->tension = value;
    return entry;
}

// Formats or parses the value at +0xE8 of the object 0x089DB3B4 builds in the frame: a0 result string, a2 mode (0: format the
// number into a0; 1: parse object a3's slot-0xC string into +0xE8). Returns 0x08A5B9EC's result.
GT_FUNCTION(0x089DC10Cu, mImageShape_prim_mode, Word, (Game &game, u32 result, u32 target_handle, u32 mode, Ptr<Object_089DC10C_3> holder)) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08B20920, local_14, 0x14u);
    GT_LOCAL(Object_08B20920, local_1C, 0x1Cu);
    mImageShape_holder_from(game, address_of(local_C), target_handle);
    if (mode == 0u) {
        set_entries_and_count_2(game, &local_1C, data_image_shape_prim_table);
        const Ptr<Object_089DC10C_object> object = local_C;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 value = find_value_by_numeric_key(game, pointer_cast<Object_08B20968>(&local_1C), object->fE8);
        if (value != 0u) {
            String_from_text(game, pointer_cast<Object_08B85EB8>(&local_4), value, frame.at(2u));
            StringObject_make(game, &local_8, &local_4);
            if (result != address_of(local_8)) gt_core_holder_reset(game, result, local_8);
            gt_core_holder_destroy(game, &local_8);
            const u32 text = local_4;
            if (text - 0xCu != kEmptyString) {
                if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                    String_free_block(game, text - 0xCu);
                }
            }
        }
    } else if (mode == 1u) {
        const u32 source = holder->prim_mode;
        if (source == 0u) gt_core_null_object_check(game);
        call_virtual(game, source, 0xCu, {address_of(local_10), source});
        const Ptr<Object_089DC10C_object_v2> object = local_C;
        if (object == 0u) gt_core_null_object_check(game);
        set_entries_and_count_2(game, &local_14, data_image_shape_prim_table);
        const u32 parsed = get_value_or_default(game, pointer_cast<Object_08B209C4>(&local_14), local_10, g_default_digit_count);
        object->fE8 = parsed;
        const u32 text = local_10;
        if (text - 0xCu != kEmptyString) {
            if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, text - 0xCu);
            }
        }
    }
    return gt_core_holder_destroy(game, &local_C);
}

// Mode a2 0 passes the object 0x089DB3B4 builds in the frame to 0x089DDCC4 with the output slot sp, copies the slot into a0
// (08A5BAD8) when a0 is not the slot and releases it; mode 1 passes the object and a3 to 0x089DEBD4. Releases the object.
GT_FUNCTION(0x089DF050u, mImageShape_vertex, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_089DCE68_1> arg)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, object_slot, 4u);
    mImageShape_holder_from(game, address_of(object_slot), source);
    if (mode == 0u) {
        const Ptr<Object_089DDCC4_1> object = object_slot;
        if (object == 0u) gt_core_null_object_check(game);
        get_vertices_as_array(game, address_of(local_0), object);
        if (out != address_of(local_0)) gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    } else if (mode == 1u) {
        const Ptr<Object_089DCE68> object = object_slot;
        if (object == 0u) gt_core_null_object_check(game);
        set_vertices_from_list(game, object, arg);
    }
    return gt_core_holder_destroy(game, &object_slot);
}

} // namespace gt::game
