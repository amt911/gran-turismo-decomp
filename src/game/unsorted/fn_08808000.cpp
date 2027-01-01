// Functions from 08808000 on, in address order.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CDE.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CEA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/drawing.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/pixels.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08808518u, hMapArray_the_class, Word, (Game &game)) {
    return g_hmap_array_class;
}

GT_FUNCTION(0x08808524u, hMapArray_holder_class, Word, (Game &game)) {
    return hMapArray_the_class(game);
}

// mRenderControl_make_class with other constants:
GT_FUNCTION(0x0880852Cu, hMapArray_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hmap_array_class = result;
    return result;
}

// func_0894CCAC with other constants:
GT_FUNCTION(0x08808550u, hMapArray_forget_class, Word, (Game &game)) {
    g_hmap_array_class = 0u;
    return ((data_hmaparray_class) & 0xFFFF0000u);
}

// Static constructor entry: for (1, 0xFFFF) registers the class through 0x08A92114.
GT_FUNCTION(0x0880855Cu, hMapArray_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_hmap_array_class_record, text_08C97FC0, 0x1Cu, 0x0880852Cu, 0x08808E54u, 0x08808550u);
    }
    return 0xFFFFu;
}

// func_08B785A4 with other constants:
GT_FUNCTION(0x08808608u, func_08808608, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08808614u, func_08808614, Word, (Game &game, Ptr<u32> target)) {
    return Holder_copy(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08808620u, func_08808620, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08808628u, func_08808628, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08808630u, func_08808630, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08808638u, func_08808638, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x0880881Cu, hMapArray_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_0880881C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = hMapArray_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x088088C8u, hMapArray_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    hMapArray_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08808908u, hMapArray_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return hMapArray_take_or_empty(game, self, argument_value);
}

// hMapArray_map(holder *out): out = func_08A80FA4 of the +0x14 member of the object hMapArray_holder_from gives.
GT_FUNCTION(0x08808BC8u, hMapArray_map, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    (void)hMapArray_holder_from(game, &local_0, source);
    const u32 object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A80FA4(game, &local_4, object + 0x14u);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_0);
}

// hMapArray_array(out) / mXml_result(out): a holder made by hMapArray_holder_from / mXml_holder_from; a second local from func_08A983E8(&local2,
// object + 0x18) / func_08A40C24(&local2, object + 0x14); out takes local2 unless it is it; both released.
GT_FUNCTION(0x08808C48u, hMapArray_array, Void, (Game &game, u32 out, u32 a1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)hMapArray_holder_from(game, &local_0, a1);
    const u32 object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A983E8(game, frame.at(4u), object + 24u);
    {
        u32 source = frame.at(4u);
        if (out != source) (void)gt_core_holder_reset(game, out, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
    (void)gt_core_holder_destroy(game, &local_0);
}

// Script setter: converts the first argument to a string and assigns it to the destination.
GT_FUNCTION(0x08808E60u, adhoc_init_0049D4_load, Void, (Game &game, u32 destination, u32 count, Ptr<Object_08808E60_2> arguments)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08808690_1, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_08808E60_object> object = arguments->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08808E60_table> table = object->method_table;
    call_pointer(game, table->callback, {address_of(local_4), object});
    get_xml_file_text(game, address_of(local_8), &local_4);
    if (destination != address_of(local_8)) gt_core_holder_reset(game, destination, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4.text;
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 references = exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) String_free_block(game, header);
    }
}

GT_FUNCTION(0x08809574u, adhoc_init_0049D4_loadCarMap, Word, (Game &game, u32 self, u32 count, Ptr<Object_08808F2C_2> array)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    load_map_and_array_from_xml(game, address_of(slot), count, array, 0u, 0x08808640u);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

GT_FUNCTION(0x088095C0u, adhoc_init_0049D4_load_array, Word, (Game &game, u32 self, u32 count, Ptr<Object_08808F2C_2> array)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    load_map_and_array_from_xml(game, address_of(slot), count, array, 1u, 0u);
    if (self != address_of(slot)) gt_core_holder_reset(game, self, slot);
    return gt_core_holder_destroy(game, &slot);
}

// ---- 0x08809608: 0x08808F2C(&local, count, array, 0, 0); when this != &local, 0x08A5BAD8(this, local[0]);
// 0x08A5B9EC(&local). ----
GT_FUNCTION(0x08809608u, adhoc_init_0049D4_load_map_and_array, Word, (Game &game, u32 self, u32 count, Ptr<Object_08808F2C_2> array)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    load_map_and_array_from_xml(game, address_of(local_0), count, array, 0u, 0u);
    if (self != address_of(local_0)) gt_core_holder_reset(game, self, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08809730u, func_08809730, Void, (Game &)) {
}

GT_FUNCTION(0x08809738u, func_08809738, Void, (Game &)) {
}

// 0x08809740 (a0 = the object): stores the object in a cell, runs helper calls on the records of two cells
// (0x08A3A90C, 0x08A3A7E4, 0x08A3A810, 0x08A76AAC, 0x08A3B330), then 0x089C9C34, 0x089C4FD4, 0x089F13E8 and
// 0x0897783C on the record words, and releases the six cells with 0x08A5B9EC.
GT_FUNCTION(0x08809740u, push_function_event, Word, (Game &game, u32 object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, cell0, 0u);
    GT_LOCAL(u32, cell4, 4u);
    GT_LOCAL(u32, cell8, 8u);
    GT_LOCAL(u32, cell10, 0x10u);
    GT_LOCAL(u32, cell12, 0xCu);
    GT_LOCAL(u32, cell14, 0x14u);
    GT_LOCAL(Object_08A3B330_3, cell18, 0x18u);
    cell8 = object;
    func_08A3A90C(game, &cell12, address_of(cell8));
    u32 record = cell12;
    if (record == 0u) gt_core_null_object_check(game);
    copy_member_holder(game, address_of(cell10), record);
    record = cell12;
    if (record == 0u) gt_core_null_object_check(game);
    copy_second_member_holder(game, address_of(cell14), record);
    Holder_copy_2(game, address_of(cell18), &g_empty_holder);
    record = cell12;
    if (record == 0u) gt_core_null_object_check(game);
    set_data_and_holders(game, record, 0u, 0u, &cell18, pointer_cast<Object_08A3B330_4>(&cell18));
    get_shared_manager_singleton(game, address_of(cell4));
    const Ptr<Object_089C4FD4> rec4 = cell4;
    if (rec4 == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089771F4> v = func_089C4FD4(game, rec4);
    create_and_register_function_event(game, address_of(cell0), address_of(cell10), 1u, &cell14);
    push_event(game, v, &cell0);
    gt_core_holder_destroy(game, &cell0);
    gt_core_holder_destroy(game, &cell4);
    gt_core_holder_destroy(game, &cell18.holder);
    gt_core_holder_destroy(game, &cell14);
    gt_core_holder_destroy(game, &cell10);
    return gt_core_holder_destroy(game, &cell12);
}

// 0x08809980 (a0 = the object): calls 0x08A9DD14 on a cell and fills four more cells from its results and the
// object's helpers (0x08A9BD30, 0x08A7C0F0, 0x08A7C0D8, 0x08B85EB8, 0x08A76724, 0x08A7DCD8, 0x08A75A88), then a
// count check on the cell +4 record through 0x08B60804 / 0x08B8542C, a last 0x08B87108 call, and the releases.
GT_FUNCTION(0x08809980u, register_named_native_member, Word, (Game &game)) {
    GT_FRAME(0x40u);
    const u32 cell1 = frame.at(0x1u);
    const u32 cell4 = frame.at(0x4u);
    GT_LOCAL(u32, cell8, 8u);
    GT_LOCAL(u32, cell12, 0xCu);
    GT_LOCAL(u32, cell16, 0x10u);
    GT_LOCAL(Object_089E8408_current, cell20, 0x14u);
    acquire_initialized_instance(game, address_of(cell8));
    const u32 first = cell8;
    if (first == 0u) gt_core_null_object_check(game);
    const u32 pointer = get_third_member_after_lock_2(game, first);
    func_08A7C0F0(game, &cell12, pointer);
    gt_core_holder_destroy(game, &cell8);
    Holder_copy_5(game, &cell16, &g_empty_holder);
    const Ptr<Object_08808D54> second = cell12;
    if (second == 0u) gt_core_null_object_check(game);
    String_from_text(game, cell4, text_08C9819C, cell1);
    func_08A76724(game, &cell20, cell4);
    evaluate_path_into_output(game, second, address_of(cell16), address_of(cell20));
    destroy_symbol_vector(game, &cell20.f0[0]);
    const u32 text = word(game, cell4);
    const u32 header = text - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    const Ptr<Object_08808D54> third = cell16;
    if (third == 0u) gt_core_null_object_check(game);
    register_native_method(game, third, text_08C981B4, 0x088098ACu);
    gt_core_holder_destroy(game, &cell16);
    return gt_core_holder_destroy(game, &cell12);
}

GT_FUNCTION(0x08809AECu, mRenderControl_the_class, Word, (Game &game)) {
    return g_render_control_class;
}

GT_FUNCTION(0x08809AF8u, mRenderControl_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_render_control_class = result;
    return result;
}

GT_FUNCTION(0x08809B1Cu, mRenderControl_forget_class, Word, (Game &game)) {
    g_render_control_class = 0u;
    return ((data_render_control_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08809B28u, mRenderControl_holder_class, Word, (Game &game)) {
    return mRenderControl_the_class(game);
}

// hMapArray_enlist_class with other constants:
GT_FUNCTION(0x08809B30u, mRenderControl_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_render_control_class_record, text_08C981EC, 0x120u, 0x08809AF8u, 0x0880A240u, 0x08809B1Cu);
    }
    return 0xFFFFu;
}

// Store the four floats, as bits, into the block reached by self+0x118 (offsets 8..0x14); the block is re-read per
// store, as the original does.
GT_FUNCTION(0x08809B8Cu, set_four_float_values, Void, (Game &game, Ptr<Object_08809B8C> self, float first, float second, float third, float fourth)) {
    const Ptr<Object_08809B8C_first> block_for_first = self->float_block;
    block_for_first->first_float = bits_of(first);
    const Ptr<Object_08809B8C_first> block_for_second = self->float_block;
    block_for_second->second_float = bits_of(second);
    const Ptr<Object_08809B8C_first> block_for_third = self->float_block;
    block_for_third->third_float = bits_of(third);
    const Ptr<Object_08809B8C_first> block_for_fourth = self->float_block;
    block_for_fourth->fourth_float = bits_of(fourth);
}

// mRenderControl_append_with_screen_box(this, x): get_screen_box(this, the record +0x118's fields +0x8..+0x14) when its +0x0 is
// set, then append_pending_word(x, this).
GT_FUNCTION(0x08809BB0u, mRenderControl_append_with_screen_box, Word, (Game &game, Ptr<mRenderControl> self, Ptr<Object_08809BB0_1> x)) {
    const Ptr<Object_08809BB0_record> record = self->record;
    if (record->f0 != 0u) {
        GT_FRAME(0x10u);
        get_screen_box(game, pointer_cast<Object_08965BE0>(self), address_of(record->box_x), address_of(record->box_y), address_of(record->box_width), address_of(record->box_height));
    }
    return append_pending_word(game, x, self);
}

// mRenderControl_remove_control_from_slot_vector(this, x): func_0885E314(the +0x118 record's object, its rectangle scaled by the factors at
// 0x08CDE764 / 0x08CDE760, its +0x18) when set, then remove_from_slot_vector(x, this).
GT_FUNCTION(0x08809C08u, mRenderControl_remove_control_from_slot_vector, Void, (Game &game, Ptr<mRenderControl> self, Ptr<Object_08809C08_1> x)) {
    const Ptr<Object_08809BB0_record> record = self->record;
    if (const u32 object = record->f0; object != 0u) {
        const float kx = g_default_width, ky = g_default_height;
        GT_FRAME(0x10u);
        func_0885E314(game, object, record->box_x / kx, record->box_y / ky, record->box_width / kx, record->box_height / ky, record->f18);
    }
    remove_from_slot_vector(game, x, self);
}

GT_FUNCTION(0x08809C84u, func_08809C84, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08809C8Cu, func_08809C8C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08809C94u, func_08809C94, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08809C9Cu, func_08809C9C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08809CA4u, mRenderControl_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08809CA4_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mRenderControl_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08809D10u, mRenderControl_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08809D10_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mRenderControl_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return 1u;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    u32 holds = 0u;
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, &made);
    return holds;
}

GT_FUNCTION(0x08809DBCu, mRenderControl_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, &g_empty_holder);  // a holder that holds nothing
    mRenderControl_take_or_empty(game, out, source);
}

// MRenderControl_end(): a holder made by mRenderControl_holder_from, released; the object's +0x118 pair: func_0885F3AC(first, 0) when set,
// then both words cleared.
GT_FUNCTION(0x08809DFCu, MRenderControl_end, Void, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)mRenderControl_holder_from(game, address_of(local_0), source);
    const Ptr<Object_08809DFC_holder_object> holder_object = local_0;
    (void)gt_core_holder_destroy(game, &local_0);
    const Ptr<Object_08809DFC_pair> pair = holder_object->pair;
    const Ptr<Object_0885F3AC> first = pair->f0;
    if (first != 0u) (void)func_0885F3AC(game, first, 0u);
    pair->f4 = 0u;
    pair->f0 = 0u;
}

// ---- the 0x08809E50 wrapper family: X(this, &D_08CF6ED8) then tail call Y(this, a1) ----
GT_FUNCTION(0x08809E50u, mRenderControl_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A013D0(game, self, &g_empty_holder);
    }
    return mRenderControl_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x0880A414u, mRenderControl_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mRenderControl> object = allocate_memory(game, 0x120u, 0x4u);
    mRenderControl_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x0880A464u, mRenderControl_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRenderControl_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0880A4A4u, mRenderControl_new_object_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mRenderControl> block = allocate_memory(game, 0x120u, 4u);
    mRenderControl_construct(game, block);
    put(game, frame.at(0u), block);
    return func_08A013D0(game, self, frame.at(0u));
}

GT_FUNCTION(0x0880A4F4u, mRenderControlFace_the_class, Word, (Game &game)) {
    return g_render_control_face_class;
}

GT_FUNCTION(0x0880A500u, mRenderControlFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_render_control_face_class = result;
    return result;
}

GT_FUNCTION(0x0880A524u, mRenderControlFace_forget_class, Word, (Game &game)) {
    g_render_control_face_class = 0u;
    return ((data_render_control_face_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0880A530u, mRenderControlFace_holder_class, Word, (Game &game)) {
    return mRenderControlFace_the_class(game);
}

// mRenderControlFace_construct with other constants:
GT_FUNCTION(0x0880A538u, mRenderControlFace_construct_2, Word, (Game &game, Ptr<mRenderControlFace> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mRenderControlFace> self = value;
        mWidget_construct_2(game, pointer_cast<mWidget>(self));
        self->second_method_table = methods_08CBA128;
        self->method_table = methods_of_mRenderControlFace;
        return methods_08CBA128;
    }
}

GT_FUNCTION(0x0880A574u, mRenderControlFace_construct, Void, (Game &game, Ptr<mRenderControlFace> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mRenderControlFace> self = value;
        mWidget_construct_2(game, pointer_cast<mWidget>(self));
        self->second_method_table = methods_08CBA128;
        self->method_table = methods_of_mRenderControlFace;
    }
}

GT_FUNCTION(0x0880A5B0u, mRenderControlFace_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_render_control_face_record, text_08C98278, 0xF0u, 0x0880A500u, 0x0880AA04u, 0x0880A524u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0880A60Cu, func_0880A60C, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880A614u, func_0880A614, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880A61Cu, func_0880A61C, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880A624u, func_0880A624, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880A62Cu, mRenderControlFace_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0880A62C_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mRenderControlFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0880A744u, mRenderControlFace_holder_from, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mRenderControlFace_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x0880A784u, mRenderControlFace_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mRenderControlFace_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x0880A814u, mRenderControlFace_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mRenderControlFace> object = allocate_memory(game, 0xF0u, 0x4u);
    mRenderControlFace_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x0880A864u, mRenderControlFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mRenderControlFace_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x0880A8A4u, mRenderControlFace_destroy_2, Word, (Game &game, Ptr<mRenderControlFace> self)) {
    self->second_method_table = methods_08CBA128;
    self->method_table = methods_of_mRenderControlFace;
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// mRenderControlFace_destroy_2 with other constants:
GT_FUNCTION(0x0880A8C0u, mRenderControlFace_destroy, Word, (Game &game, Ptr<mRenderControlFace> self)) {
    self->second_method_table = methods_08CBA128;
    self->method_table = methods_of_mRenderControlFace;
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

// Destructor: sets both vtables, destroys the base and goes on to 0x08A5BC54.
GT_FUNCTION(0x0880A8DCu, mRenderControlFace_destroy_and_free, Void, (Game &game, Ptr<mRenderControlFace> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mRenderControlFace;
        self->second_method_table = methods_08CBA128;
        mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x0880AA10u, mSpectatorDisplayFace_the_class, Word, (Game &game)) {
    return g_spectator_display_face_class;
}

GT_FUNCTION(0x0880AA1Cu, mSpectatorDisplayFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_spectator_display_face_class = result;
    return result;
}

GT_FUNCTION(0x0880AA40u, mSpectatorDisplayFace_forget_class, Word, (Game &game)) {
    g_spectator_display_face_class = 0u;
    return ((data_spectator_display_face_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x0880AA4Cu, mSpectatorDisplayFace_holder_class, Word, (Game &game)) {
    return mSpectatorDisplayFace_the_class(game);
}

GT_FUNCTION(0x0880AA54u, set_source_object, Void, (Game &game, Ptr<Object_0880AA54> member, u32 converted)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_0880AA54> self = member;
        const u32 source = converted;
        u32 value = 0u;
        self->source_object = source;
        if (source != 0u) value = func_0885EE58(game, source);
        self->f4 = value;
        self->f8 = 0u;
    }
}

GT_FUNCTION(0x0880AAB8u, mSpectatorDisplayFace_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_spectator_display_face_record, text_08C982F0, 0xF0u, 0x0880AA1Cu, 0x0880B0ECu, 0x0880AA40u);
    }
    return 0xFFFFu;
}

// Updates the attached object and, when its flag 0x4000 is set, copies its position to +0x14.
GT_FUNCTION(0x0880AB14u, update_marker_sprites, Word, (Game &game, Ptr<Object_0880AB14> self)) {
    Ptr<Object_088173AC_1> position = 0u;
    u32 rotation = 0u;
    {
        GT_FRAME(0x10u);
        if (self->is_enabled == 0u) return 0u;
        const Ptr<Object_088936D4> object = self->f4;
        if (object == 0u) return 0u;
        func_088936D4(game, object);
        const Ptr<Object_0880AB14_target> target = self->target;
        if (target == 0u) return 0u;
        if ((target->flags & 0x4000u) == 0u) return 0u;
        position = get_current_block_address(game, self->f4);
        rotation = func_08893684(game, pointer_cast<Object_08893684>(self->f4), 0u);
    }
    return rebuild_marker_sprites(game, address_of(self->marker_sprites), position, rotation);
}

GT_FUNCTION(0x0880AC18u, mSpectatorDisplayFace_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_0880AC18_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mSpectatorDisplayFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0880ACC4u, func_0880ACC4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880ACCCu, func_0880ACCC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880ACD4u, func_0880ACD4, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880ACDCu, func_0880ACDC, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880ACE4u, mSpectatorDisplayFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mSpectatorDisplayFace_take_or_empty(game, out, source);
}

// Stores two temporaries: 0x0880AD24 fills sp+4 when count > 0, its text goes to the object's +0xE8 member through
// 0x088297A8 and 0x0880AA54 (with 0x088294D0 on the sp temporary); both temporaries are released with 0x08A5B9EC.
GT_FUNCTION(0x0880AD64u, MSpectatorDisplayFace_setup, Void, (Game &game, u32, u32 source, u32 count, u32 extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, temp, 0u);
    if (static_cast<s32>(count) > 0) {
        mSpectatorDisplayFace_holder_from_2(game, address_of(text), source);
        const Ptr<Object_0880AD64_object> object = text;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0880AA54> member = object->fE8;
        mOrganizer_holder_from(game, &temp, extra);
        const Ptr<Object_0881B068> value = temp;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 converted = func_088294D0(game, value);
        set_source_object(game, member, converted);
        gt_core_holder_destroy(game, &temp);
        gt_core_holder_destroy(game, &text);
    }
}

// 0x0880AE0C: the singleton accessor — 0x0880AD24 fills the frame guard, its word is the object (assert 0x08C98334),
// 0x0880AA94 acts on the word at +0xE8, 0x08A5B9EC releases the guard. v0 = the last call's.
GT_FUNCTION(0x0880AE0Cu, MSpectatorDisplayFace_end, Word, (Game &game, u32, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mSpectatorDisplayFace_holder_from_2(game, address_of(local_0), source);
    const Ptr<Object_0880AE0C_object> object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    clear_flag_and_slots(game, object->flag_slots);
    return gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x0880B0F8u, MSpectatorDisplayFace_setMiniMap, Void, (Game &game, u32, u32, u32 count, Ptr<Object_0880B0F8_3> holder)) {
    // Builds a string from the object in *a3 and, if it is not the shared empty one, drops its reference.
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const Ptr<Object_0880B0F8_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->method_table->fC, {frame.at(4u), object});
    set_minimap_transform(game, word(game, frame.at(4u)));
    const u32 text = word(game, frame.at(4u));
    const u32 rep = text - 0xCu;
    if (rep != &g_empty_string_sentinel) {
        const u32 left = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(left) <= 0) String_free_block(game, rep);
    }
}

// 0x0880B2D8 (a2 = count, a3 = argument of the second call): with a positive count, 0x0880AD24 fills the stack slot, the
// pointer it leaves there (0x08A5BB7C when null) hands its +0xE8 word with a2 and a3 to 0x0880B184, and 0x08A5B9EC clears
// the slot.
GT_FUNCTION(0x0880B2D8u, MSpectatorDisplayFace_begin, Void, (Game &game, u32, u32 source, u32 count, Ptr<Object_0880B184_2> second)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (static_cast<s32>(count) <= 0) return;
    mSpectatorDisplayFace_holder_from_2(game, address_of(local_0), source);
    const Ptr<Object_0880B2D8_holder> holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    initialize_from_option(game, holder->option_state, count, second);
    gt_core_holder_destroy(game, &local_0);
}

// 0x0880B34C (a0 = this): base 0x0896BDF8, vtable 0x08CBA3A0, +0x38 = 0x08CBA5D8, an 0x1C-byte object at this+0xE8 with
// +0/+4/+8 and four zero words from +0xC, then the 0x08D74FF8 one-time init (table 0x08D75000, 0x08CBCBD0, hook
// 0x08B64494) at this+0xEC. v0 = 0x08D70000 when the flag is set, else the hook answers.
GT_FUNCTION(0x0880B34Cu, mSpectatorDisplayFace_construct_2, Word, (Game &game, Ptr<mSpectatorDisplayFace> self)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mSpectatorDisplayFace;
    self->second_method_table = methods_08CBA5D8;
    const Ptr<Object_0880B34C_allocated> allocated = static_cast<u32>(operator_new(game, 0x1Cu));
    allocated->f0 = 0u;
    allocated->f4 = 0u;
    allocated->f8 = 0u;
    for (u32 i = 0u; i < 4u; ++i) allocated->fC[i] = 0u;
    const Ptr<Object_0880B34C_inner> inner = address_of(self->inner_object);
    inner->f0 = allocated;
    u32 result = 0x08D70000u;
    if (g_spectator_display_face_is_ready->is_initialized == 0u && static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_spectator_display_face_is_ready))) != 0u) {
        g_spectator_display_face_methods = methods_08CBCBD0;
        result = static_cast<u32>(cxa_guard_release(game, &g_spectator_display_face_is_ready));
    }
    inner->method_table = &g_spectator_display_face_methods;
    return result;
}

GT_FUNCTION(0x0880B4ECu, mSpectatorDisplayFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mSpectatorDisplayFace> object = allocate_memory(game, 0xF0u, 0x4u);
    mSpectatorDisplayFace_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x0880B53Cu, mSpectatorDisplayFace_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mSpectatorDisplayFace_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0880B57Cu, mSpectatorDisplayFace_new_object_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mSpectatorDisplayFace> block = allocate_memory(game, 0xF0u, 4u);
    mSpectatorDisplayFace_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy_7(game, self, frame.at(0u));
}

GT_FUNCTION(0x0880B5CCu, mSceneFace_the_class, Word, (Game &game)) {
    return g_scene_face_class;
}

GT_FUNCTION(0x0880B5D8u, func_0880B5D8, Void, (Game &game, Ptr<Object_0880B5D8> self)) {
    self->method_table = methods_08CBCDC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x0880B638u, func_0880B638, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0880B640u, mSceneFace_holder_class, Word, (Game &game)) {
    return mSceneFace_the_class(game);
}

GT_FUNCTION(0x0880B648u, mSceneFace_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scene_face_class = result;
    return result;
}

GT_FUNCTION(0x0880B66Cu, mSceneFace_forget_class, Word, (Game &game)) {
    g_scene_face_class = 0u;
    return ((data_scene_face_class) & 0xFFFF0000u);
}

// --- 36 bytes
GT_FUNCTION(0x0880B72Cu, forward_word_to_member, Word, (Game &game, Ptr<Object_0880B72C> object, Ptr<Object_0880B72C_1> source)) {
    const u32 value = source->f0;
    GT_FRAME(0x10u);
    func_08869230(game, address_of(object->member), value);
    return 1u;
}

// pass_word_to_member(o, p) -> 1: func_08869220(o + 48, *p).
GT_FUNCTION(0x0880B750u, pass_word_to_member, Word, (Game &game, Ptr<Object_0880B750> self, Ptr<Object_0880B750_1> object)) {
    GT_FRAME(0x10u);
    (void)func_08869220(game, address_of(self->member), object->f0);
    return 1u;
}

// 0x0880B774: object = *(object); tail call 0x08869244(self + 0x30, object).
GT_FUNCTION(0x0880B774u, func_0880B774, Void, (Game &game, Ptr<Object_0880B774> self, Ptr<Object_0880B774_1> object)) {
    const Ptr<u8> second = object->f0;
    func_08869244(game, address_of(self->f30), second);
}

GT_FUNCTION(0x0880B780u, mSceneFace_take_if_class, Word, (Game &game, u32 out, Ptr<Object_0880B780_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mSceneFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0880B7ECu, mSceneFace_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_0880B7EC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mSceneFace_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
        return;
    }
    GT_FRAME(0x30u);
    GT_LOCAL(u32, made, 0u);
    Holder_make_empty(game, address_of(made));
    const u32 value = made;
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x0880B898u, func_0880B898, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880B8A0u, func_0880B8A0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x0880B8A8u, func_0880B8A8, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880B8B0u, func_0880B8B0, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x0880B8B8u, mSceneFace_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mSceneFace_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0880B8F8u, mSceneFace_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mSceneFace_take_or_empty(game, out, source);
}

GT_FUNCTION(0x0880B9D0u, func_0880B9D0, Word, (Game &game, Ptr<mSceneFace> self)) {
    return update_menu_locked(game, pointer_cast<Object_0880B5E8>(self->fE8.locked_member));
}

GT_FUNCTION(0x0880B9D8u, render_menu_locked, Word, (Game &game, Ptr<Object_0880B5E8> self)) {
    // Under the lock, clears both frame buffers and resets a few render states.
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self);
        render::select_matrices(game, 1u);
        render::push_matrix(game);
        render::select_matrices(game, 0u);
        render::push_matrix(game);
        render_menu_view(game, self + 0x30u);
        render::select_matrices(game, 0u);
        render::pop_matrix(game);
        render::select_matrices(game, 1u);
        render::pop_matrix(game);
        render::select_matrices(game, 0u);
        render::disable(game, 0x6Fu);
        render::disable(game, 0x70u);
        render::disable(game, 0x6Au);
        render::disable(game, 0x6Cu);
        render::set_colour_written(game, 1u, 1u, 1u, 1u);
        render::set_depth_written(game, 0u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

GT_FUNCTION(0x0880BA90u, func_0880BA90, Word, (Game &game, Ptr<mSceneFace> self)) {
    return render_menu_locked(game, pointer_cast<Object_0880B5E8>(self->fE8.locked_member));
}

// find_object_value_locked(o, p, q) -> r: under the lock o (libc::page_heap::heap_lock / heap_unlock), r = find_object_and_get_value(o + 48, *p, *q).
GT_FUNCTION(0x0880BB38u, find_object_value_locked, Word, (Game &game, Ptr<Object_0880BB38> o, Ptr<Object_0880BB38_1> p, Ptr<Object_0880BB38_2> q)) {
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, o);
    const u32 result = find_object_and_get_value(game, address_of(o->f30), p->first_key, q->second_key);
    (void)gt_libc_page_heap_heap_unlock(game, o);
    return result;
}

GT_FUNCTION(0x0880BC34u, mSceneFace_construct, Void, (Game &game, Ptr<mSceneFace> self)) {
    GT_FRAME(0x10u);
    mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mSceneFace;
    self->secondary_method_table = methods_08CBA380;
    self->fE8.held_value = 0u;
    self->fE8.locked_member = 0u;
}

GT_FUNCTION(0x0880BC78u, mSceneFace_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mSceneFace> object = allocate_memory(game, 0xF0u, 0x4u);
    mSceneFace_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x0880BCC8u, mSceneFace_new_object_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    const Ptr<mSceneFace> block = allocate_memory(game, 0xF0u, 4u);
    mSceneFace_construct(game, block);
    put(game, frame.at(0u), block);
    return Holder_copy_7(game, self, frame.at(0u));
}

// mSceneFace_destroy_and_free(this): deleting destructor — vtables 0x08CBA148 / 0x08CBA380 (+0x38), the attached object
// +0xEC released (its owner's first virtual with +0xE8), base mWidget_destroy_2, 240 bytes.
GT_FUNCTION(0x0880BE34u, mSceneFace_destroy_and_free, Void, (Game &game, Ptr<mSceneFace> self)) {
    self->method_table = methods_of_mSceneFace;
    self->secondary_method_table = methods_08CBA380;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0880BE34_owner> owner = pointer_cast<Object_0880BE34_owner>(self->fE8.held_value);
        if (owner != 0u) {
            call_pointer(game, *owner->method_table, {owner, self->fE8.locked_member});
            self->fE8.held_value = 0u;
            self->fE8.locked_member = 0u;
        }
        (void)mWidget_destroy_2(game, pointer_cast<mWidget>(self));
    }
    free_memory(game, self);
}

// func_0880BEC4 with other constants:
GT_FUNCTION(0x0880BEB0u, func_0880BEB0, Word, (Game &game, Ptr<Object_0880B5D8> self, Ptr<Object_0880BEB0_1> value)) {
    self->target = value;
    self->method_table = methods_08CBCD10;
    return methods_08CBCD10;
}

GT_FUNCTION(0x0880BEC4u, func_0880BEC4, Void, (Game &game, Ptr<Object_0880B5D8> self, Ptr<Object_0880BEB0_1> value)) {
    self->target = value;
    self->method_table = methods_08CBCD10;
}

// func_0880BEE8 with other constants:
GT_FUNCTION(0x0880BED8u, func_0880BED8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CBCDC0;
    return methods_08CBCDC0;
}

// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
GT_FUNCTION(0x0880BEE8u, func_0880BEE8, Word, (Game &game, Ptr<Object_0880B5D8> self)) {
    self->method_table = methods_08CBCDC0;
    return methods_08CBCDC0;
}

// ---- 0x0880BEF8 ----
// Releases the holders at this + 0x208, + 0x30 and + 0x28, then 0x08B28DC4(this) finishes.
GT_FUNCTION(0x0880BEF8u, func_0880BEF8, Void, (Game &game, Ptr<Object_0880BEF8> self)) {
    GT_FRAME(0x10u);
    gt_core_holder_destroy(game, address_of(self->core_holder));
    destroy_members_and_weak_reference(game, address_of(self->members));
    func_0880BEE8(game, address_of(self->f28));
    frame.close();
    LightMutex_delete_mutex(game, self);
}

// 0x0880BF34 (a0 = object): 0x08A5B9EC(object + 0x208); 0x088697E8(object + 0x30); 0x0880BEE8(object + 0x28); tail 0x08B28DC4(object).
GT_FUNCTION(0x0880BF34u, func_0880BF34, Word, (Game &game, Ptr<Object_0880BF34> object)) {
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(object->core_holder));
        destroy_members_and_weak_reference(game, address_of(object->members));
        func_0880BEE8(game, address_of(object->f28));
    }
    return LightMutex_delete_mutex(game, object);
}

} // namespace gt::game
