// Structured rewrites of functions from 0899A540 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0899.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0899A540 {

using namespace gt::game::structured;

namespace {

// Drops one use of the string whose characters start at `data` (count at data-4); the shared empty string is left alone.
static void release_string_063(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    const u32 header = data - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}

} // namespace

} // namespace st_0899A540
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0899A540;

// Constructor of the class with vtable 0x08CBCAB0: (self, -, object kept at +0x20, params, source of the member at +0x28).
static void construct_063(Game &game, u32 self, u32 a1, u32 object, u32 params, u32 source) {
    {
        GT_FRAME(0x20u);
        mNodeEvent_construct(game, self, a1);
        put(game, self, methods_of_mScriptEvent);
        put(game, self + 0x20u, object);
        if (object != 0u) gt_core_object_retain_weak(game, object);
        Holder_make_empty(game, self + 0x24u);
        func_08A983E8(game, self + 0x28u, source);
    }
    fetch_named_value_from_target(game, self, params);
}

// Reads a number from the temporary that 0x0899DD60 builds (or from the virtual +0x54 of *objects when count > 0) and
// hands it to `setter`.
static u32 apply_number_063(Game &game, u32 source, s32 count, u32 objects, u32 setter) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    mScaleBar_holder_from(game, address_of(local_0), source);
    u32 holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    float value = func_0899D164(game, holder);
    if (count > 0) {
        const u32 object = word(game, objects);
        if (object == 0u) gt_core_null_object_check(game);
        const u32 method = word(game, word(game, object) + 0x54u);
        low_word_before(game, method);
        value = call_address(game, method, {object}).f0;
    }
    holder = local_0;
    if (holder == 0u) gt_core_null_object_check(game);
    call_address(game, setter, {holder}, {value});
    return gt_core_holder_destroy(game, &local_0);
}

// Property accessor (out, -, mode, objects): mode 0 boxes the float `getter` returns into *out, mode 1 passes the float
// of the virtual +0x54 of *objects to `setter`.
static u32 float_property_063(Game &game, u32 out, u32 source, u32 mode, u32 objects, u32 getter, u32 setter) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        mScaleBar_holder_from(game, address_of(local_4), source);
        const u32 holder = local_4;
        if (holder == 0u) gt_core_null_object_check(game);
        const float value = call_address(game, getter, {holder}).f0;
        adhoc_new_float_object(game, address_of(local_0), value);
        const u32 boxed = local_0;
        if (out != address_of(local_0)) gt_core_holder_reset(game, out, boxed);
        gt_core_holder_destroy(game, &local_0);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode != 1u) return 1u;
    mScaleBar_holder_from(game, address_of(local_4), source);
    const u32 holder = local_4;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, objects);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 method = word(game, word(game, object) + 0x54u);
    low_word_before(game, method);
    const float value = call_address(game, method, {object}).f0;
    call_address(game, setter, {holder}, {value});
    return gt_core_holder_destroy(game, &local_4);
}

// Registration step of the object `self`: runs its virtual +0x108 on a temporary string, stores a new weakly held object
// at +0x38 and registers three tables.
GT_FUNCTION(0x0899A540u, mScrollBox_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA4598, frame.at(1u));
    call_address(game, method, {self, frame.at(4u)});
    const u32 name = word(game, frame.at(4u));
    release_string_063(game.rt, game.ctx, name, frame.at(0u));
    const Ptr<Object_08808D54> made = mFBox_the_class(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, made);
    register_method_by_symbol(game, self, &g_method_symbol, 0x0899A3B0u);
    register_native_method(game, self, text_08CA45D0, 0x08999FC0u);
    return register_attribute(game, self, text_08CA45E0, 0x08999B74u, 0x08999B74u);
}

// Has the virtual +8 of `item` fill a descriptor on the stack and stores the halfword it receives at self+0x126.
GT_FUNCTION(0x0899B7F8u, mScrollArea_load_inner_pad_bottom, Word, (Game &game, Ptr<mScrollArea> self, Ptr<Object_0899B7F8_1> item)) {
    GT_FRAME(0x30u);
    const Ptr<Object_0899B7F8_table> table = item->method_table;
    put(game, frame.at(0xCu), &g_empty_string_table);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), frame.at(4u));
    put(game, frame.at(8u), methods_08CCD978);
    call_pointer(game, table->method, {item, frame.at(8u), table});
    const u32 name = word(game, frame.at(0xCu));
    put(game, frame.at(8u), methods_08CCD990);
    release_string_063(game.rt, game.ctx, name, frame.at(0u));
    const u32 result = static_cast<u32>(s16_at(game, frame.at(4u)));
    self->inner_pad_bottom = result;
    return result;
}

// (self, source): if the virtual +0x114 returns an object, builds a temporary from `source`, applies it to that object
// with the member at self+0x24, and destroys the temporary.
GT_FUNCTION(0x0899C2CCu, fetch_named_value_from_target, Void, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A69654, local_0, 0u);
    const u32 target = call_virtual(game, self, 0x114u, {self, source}).v0;
    if (target != 0u) {
        set_interned_name(game, &local_0, source);
        lookup_named_value_by_key(game, target, self + 0x24u, address_of(local_0));
        Symbol_release(game, &local_0.name);
    }
}

// Registration step of the object `self`, like 0x0899A540: new weakly held object at +0x38 and two tables.
GT_FUNCTION(0x0899C558u, mScriptEvent_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x20u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, frame.at(4u), text_08CA482C, frame.at(1u));
    call_address(game, method, {self, frame.at(4u)});
    const u32 name = word(game, frame.at(4u));
    release_string_063(game.rt, game.ctx, name, frame.at(0u));
    const Ptr<Object_08808D54> made = mNodeEvent_the_class(game);
    if (made != 0u) gt_core_object_retain_weak(game, made);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, made);
    register_method_by_symbol(game, self, &g_method_symbol, 0x0899CD50u);
    return register_value_member_with_pair(game, self, table_member_registrations, 0x0899CE20u);
}

// Constructor (self, a1, object, params, source), identical to 0x0899C6E0; ends in 0x0899C2CC(self, params).
GT_FUNCTION(0x0899C65Cu, construct_script_event, Void, (Game &game, Ptr<mScriptEvent> self, u32 a1, u32 object, u32 params, u32 source)) {
    construct_063(game, self, a1, object, params, source);
}

// Constructor (self, a1, object, params, source); ends in 0x0899C2CC(self, params).
GT_FUNCTION(0x0899C6E0u, mScriptEvent_construct, Void, (Game &game, Ptr<mScriptEvent> self, Ptr<Object_08809BB0_1> a1, u32 object, u32 params, u32 source)) {
    construct_063(game, self, a1, object, params, source);
}

// Script method (-, -, argc, argv), needs 3 arguments: sets a unit's value (+0x1C), its weakly held object (+0x20) and the
// setting built from argv[2]; a fourth argument is applied through 0x0899C2B0.
GT_FUNCTION(0x0899CE20u, set_unit_from_script_args, Word, (Game &game, u32, u32 receiver, s32 count, Ptr<Object_0899CE20_3> values)) {
    if (count < 3) {
        return 1u;
    }
    GT_FRAME(0x50u);
    GT_LOCAL(Object_0899C2B0_1, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    mScriptEvent_holder_from_2(game, address_of(local_C), receiver);
    mRenderContext_holder_from(game, &local_10, pointer_cast<Object_089AB2C4_1>(values));
    u32 unit = local_C;
    u32 number = local_10;
    if (unit == 0u) {
        gt_core_null_object_check(game);
        number = local_10;
    }
    Ptr<Object_0899CE20_unit>(unit)->f1C = number;
    mNode_holder_from(game, address_of(local_14), values + 4u);
    unit = local_C;
    u32 held = local_14;
    if (unit == 0u) {
        gt_core_null_object_check(game);
        held = local_14;
    }
    if (held != 0u) gt_core_object_retain_weak(game, held);
    const u32 old = Ptr<Object_0899CE20_unit_v2>(unit)->f20;
    if (old != 0u) gt_core_object_release_weak(game, old);
    Ptr<Object_0899CE20_unit_v2>(unit)->f20 = held;

    const u32 target = local_C;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 source = values->f8;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {address_of(local_8), source});
    fetch_named_value_from_target(game, target, address_of(local_8));
    const u32 name = local_8;
    release_string_063(game.rt, game.ctx, name, frame.at(0u));

    const u32 last = local_C;
    if (count >= 4) {
        if (last == 0u) gt_core_null_object_check(game);
        hArray_holder_from(game, &local_4.held_reference, address_of(values->fC));
        assign_held_reference_3(game, last, &local_4);
        gt_core_holder_destroy(game, &local_4.held_reference);
    }
    gt_core_holder_destroy(game, &local_14);
    gt_core_holder_destroy(game, &local_10);
    return gt_core_holder_destroy(game, &local_C);
}

// (-, -, count, objects): gets a number (argument when count > 0, current one otherwise) and sets it with 0x0899D214.
GT_FUNCTION(0x0899DDA0u, MScaleBar_decValue, Word, (Game &game, u32, u32 source, s32 count, Ptr<Object_0899DDA0_3> objects)) {
    return apply_number_063(game, source, count, objects, 0x0899D214u);
}

// (-, -, count, objects): as 0x0899DDA0, with the setter 0x0899D174.
GT_FUNCTION(0x0899DE64u, MScaleBar_incValue, Word, (Game &game, u32, u32 source, s32 count, Ptr<Object_0899DDA0_3> objects)) {
    return apply_number_063(game, source, count, objects, 0x0899D174u);
}

// Property accessor (out, -, mode, objects): mode 0 boxes the integer of 0x0899D044 into *out, mode 1 passes the truth of
// the virtual +0x3C of *objects to 0x0899D050.
GT_FUNCTION(0x0899E6A8u, mScaleBar_adjust_popup_size, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899E6A8_3> objects)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (mode == 0u) {
        mScaleBar_holder_from(game, address_of(local_4), source);
        const Ptr<mScaleBar> holder = local_4;
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 number = func_0899D044(game, holder);
        adhoc_new_integer_object(game, address_of(local_0), number);
        const u32 boxed = local_0;
        if (out != address_of(local_0)) gt_core_holder_reset(game, out, boxed);
        gt_core_holder_destroy(game, &local_0);
        return gt_core_holder_destroy(game, &local_4);
    }
    if (mode != 1u) return 1u;
    mScaleBar_holder_from(game, address_of(local_4), source);
    const Ptr<mScaleBar> holder = local_4;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 object = objects->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, 0x3Cu, {object}).v0;
    func_0899D050(game, holder, answer != 0u ? 1u : 0u);
    return gt_core_holder_destroy(game, &local_4);
}

// Float property accessor (out, -, mode, objects) with getter 0x0899D064 and setter 0x0899D06C.
GT_FUNCTION(0x0899E7A8u, mScaleBar_value, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899E7A8_3> objects)) {
    return float_property_063(game, out, source, mode, objects, 0x0899D064u, 0x0899D06Cu);
}

// Float property accessor (out, -, mode, objects) with getter 0x0899D0C8 and setter 0x0899D0D0.
GT_FUNCTION(0x0899E8A8u, mScaleBar_current_value, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_0899E7A8_3> objects)) {
    return float_property_063(game, out, source, mode, objects, 0x0899D0C8u, 0x0899D0D0u);
}

} // namespace gt::game
