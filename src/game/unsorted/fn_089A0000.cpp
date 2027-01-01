// Functions from 089A0000 on, in address order.
#include "gt/globals/08C8C.hpp"
#include "gt/globals/08CA4.hpp"
#include "gt/globals/08CBA.hpp"
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF3.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089A06CCu, mScalarInterpolator_the_class, Word, (Game &game)) {
    return g_scalar_interpolator_class;
}

GT_FUNCTION(0x089A06D8u, mScalarInterpolator_holder_class, Word, (Game &game)) {
    return mScalarInterpolator_the_class(game);
}

GT_FUNCTION(0x089A06E0u, mScalarInterpolator_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_scalar_interpolator_class = result;
    return result;
}

GT_FUNCTION(0x089A0704u, mScalarInterpolator_forget_class, Word, (Game &game)) {
    g_scalar_interpolator_class = 0u;
    return ((data_scalar_interpolator_class_id) & 0xFFFF0000u);
}

// mScalarInterpolator_release_references_and_clear(this) -> mActor_release_references(this), after which the word at +0xB4 is cleared.
GT_FUNCTION(0x089A0710u, mScalarInterpolator_release_references_and_clear, Word, (Game &game, Ptr<mScalarInterpolator> self)) {
    u32 result;
    {
        GT_FRAME(0x10u);
        result = mActor_release_references(game, pointer_cast<Object_08A105B8>(self));
    }
    self->fB4 = 0u;
    return result;
}

GT_FUNCTION(0x089A0738u, mScalarInterpolator_call_member, Word, (Game &game, Ptr<mScalarInterpolator> self, Ptr<Object_089A0738_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089A0738_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_089A0738_slot> slot = object->method_table + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089A0774u, Class_08CCE6E0_invoke_member_function_pointer, Word, (Game &game, Ptr<Object_089A0774> self, Ptr<Object_089A0774_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089A0774_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089A0774_slot> slot = object->method_table + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// mVectorInterpolator_enlist_class with other constants:
GT_FUNCTION(0x089A07B0u, mScalarInterpolator_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08BF46E4_2, local_0, 0u);
    GT_LOCAL(Object_08BF46E4_2, local_8, 8u);
    GT_LOCAL(Object_08BF46AC_2, local_10, 0x10u);
    GT_LOCAL(Object_08BF46AC_2, local_18, 0x18u);
    GT_LOCAL(Object_08BF46AC_2, local_20, 0x20u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    ClassRecord_enlist(game, &g_scalar_interpolator_class_record, text_08CA4A48, 0xB8u, 0x089A06E0u, 0x089A1CC4u, 0x089A0704u);
    func_0897D534(game, &g_scalar_interpolator_alt_info, text_08CA4A48, 0x089A16ACu, 0x089A1668u);
    u32 first = method_08C8C510[0u];
    u32 second = g_08C8C514;
    local_20.f0 = first;
    local_20.f4 = second;
    init_scalar_interpolator_member_node(game, &g_scalar_interpolator_member_node3, text_08CA4A5C, &local_20);
    first = method_08C8C508[0u];
    second = g_08C8C50C;
    local_18.f0 = first;
    local_18.f4 = second;
    init_scalar_interpolator_member_node(game, &g_scalar_interpolator_member_node2, text_08CA4A68, &local_18);
    first = method_08C8C500[0u];
    second = g_08C8C504;
    local_10.f0 = first;
    local_10.f4 = second;
    init_scalar_interpolator_member_node(game, &g_scalar_interpolator_member_node1, text_08CA4A74, &local_10);
    func_0897D534(game, &g_08CF4794, text_08CA4A7C, 0x089A1608u, 0x089A15C4u);
    first = method_08C8C4F8[0u];
    second = g_08C8C4FC;
    local_8.f0 = first;
    local_8.f4 = second;
    initialize_global_node_3(game, &g_scalar_interpolator_global_node2, text_08CA4A5C, &local_8);
    first = method_08C8C4F0[0u];
    second = g_08C8C4F4;
    local_0.f0 = first;
    local_0.f4 = second;
    return initialize_global_node_3(game, &g_scalar_interpolator_global_node1, text_08CA4A68, &local_0);
}

// mVectorInterpolator_set_style_and_load_value with other constants:
GT_FUNCTION(0x089A0980u, mScalarInterpolator_set_style_and_load_value, Void, (Game &game, Ptr<mScalarInterpolator> self, u32 style)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_089E8408_current, local_8, 8u);
    mActor_set_style(game, pointer_cast<Object_08A0FEC8>(self), style);
    func_08A5D438(game, &local_4);
    const Ptr<Object_089A0980_object> object = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    const Ptr<Object_089A0980_table> table = object->method_table;
    const Ptr<Object_08808D54> made = call_pointer(game, table->method, {object}).v0;
    func_08A76724(game, &local_8, self + 0x78u);
    evaluate_path_in_scope_chain(game, &local_0, made, &local_4, address_of(local_8));
    gt_core_holder_destroy(game, &local_0);
    destroy_symbol_vector(game, &local_8.f0[0]);
    const Ptr<Object_089A0980_result> result = local_4;
    if (result != 0u) {
        const Ptr<Object_089A0980_resultTable> resultTable = result->f0;
        self->fB4 = call_pointer(game, resultTable->method, {result}).v0;
    }
    gt_core_holder_destroy(game, &local_4);
}

// 0x089A0A40 (a0 = container, f12 = value): while a counter is below the virtual count at vtable+0x1C8, writes the value at
// container+0xA8 + counter*0x28 + 0x20 and moves one entry further.
GT_FUNCTION(0x089A0A40u, set_all_first_values, Word, (Game &game, Ptr<Object_089A0A40> self, float value)) {
    GT_FRAME(0x20u);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 count = call_pointer(game, self->count_source->f1C8, {self}).v0;
        const u32 more = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
        ++index;
        if (more == 0u) break;
        put_float(game, self->fA8 + offset + 0x20u, value);
        offset += 0x28u;
    }
    return 0u;  // the comparison that ends the loop leaves v0 = 0, which is what the original returns
}

// 0x089A0AB4: the same walk as 0x089A0A40, writing the value at +0x24 of each entry instead of +0x20.
GT_FUNCTION(0x089A0AB4u, set_all_second_values, Word, (Game &game, Ptr<Object_089A0AB4> self, float value)) {
    GT_FRAME(0x20u);
    u32 index = 0u;
    u32 offset = 0u;
    for (;;) {
        const u32 count = call_pointer(game, self->count_source->f1C8, {self}).v0;
        const u32 more = static_cast<s32>(index) < static_cast<s32>(count) ? 1u : 0u;
        ++index;
        if (more == 0u) break;
        put_float(game, self->fA8 + offset + 0x24u, value);
        offset += 0x28u;
    }
    return 0u;  // the comparison that ends the loop leaves v0 = 0, which is what the original returns
}

GT_FUNCTION(0x089A0C3Cu, mScalarInterpolator_take_or_empty, Void, (Game &game, u32 out, Ptr<Object_089A0C3C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = mScalarInterpolator_holder_class(game);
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

GT_FUNCTION(0x089A0CE8u, func_089A0CE8, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

GT_FUNCTION(0x089A0CF0u, func_089A0CF0, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A60(game, target, source);
}

GT_FUNCTION(0x089A0CF8u, func_089A0CF8, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x089A0D00u, func_089A0D00, Word, (Game &game, u32 target, u32 source)) {
    return func_089D8A70(game, target, source);
}

GT_FUNCTION(0x089A0D08u, mScalarInterpolator_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_089D8A60(game, out, &g_empty_holder);  // a holder that holds nothing
    mScalarInterpolator_take_or_empty(game, out, source);
}

GT_FUNCTION(0x089A0D48u, mScalarInterpolator_holder_from_2, Void, (Game &game, u32 out, u32 source)) {
    func_089D8A60(game, out, &g_empty_holder);  // a holder that holds nothing
    mScalarInterpolator_take_or_empty(game, out, source);
}

// Passes element a1 (40 bytes) of the array at +0xA8 to 08BF4814; nothing for a negative index.
GT_FUNCTION(0x089A0D88u, mScalarInterpolator_erase_record_at, Word, (Game &game, Ptr<mScalarInterpolator> self, u32 index)) {
    const u32 offset = index * 40u;
    if (static_cast<s32>(index) < 0) return offset;
    return erase_record(game, address_of(self->records), self->records.begin + offset);
}

// mScalarInterpolator_apply_interpolated_value(this): blends the target's (+0xB4) value: when get_eased_part_fraction gives a weight, w x
// get_current_second_value + (1 - w) x get_current_first_value, applied by mode +0x7C — set (0), added to (1) or multiplied into
// (2) the current value — through the target's virtuals +0x38 (get) / +0x3C (set) keyed by query_first_unflagged_object.
GT_FUNCTION(0x089A0E24u, mScalarInterpolator_apply_interpolated_value, Void, (Game &game, Ptr<mScalarInterpolator> self)) {
    if (self->fB4 == 0u) return;
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_0, 0u);
    if (get_eased_part_fraction(game, pointer_cast<Object_089D83F4>(self), &local_0) == 0u) return;
    const float near = get_current_first_value(game, self);
    float blended = hot::psp_mul(near, 1.0f - local_0);
    const float far = get_current_second_value(game, self);
    blended = blended + hot::psp_mul(far, local_0);
    const u32 mode = self->mode;
    if (mode == 0u) {
        const Ptr<Object_089A0E24_target> target = self->fB4;
        const u32 set = target->f0->f3C;
        (void)call_address(game, set, {target, query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self))}, {blended});
    } else if (mode == 1u || mode == 2u) {
        const u32 set = self->fB4->f0->f3C;
        const u32 set_key = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
        const Ptr<Object_089A0E24_target> target = self->fB4;
        const u32 get = target->f0->f38;
        const float current = call_address(game, get, {target, query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self))}).f0;
        (void)call_address(game, set, {target, set_key}, {mode == 1u ? blended + current : hot::psp_mul(blended, current)});
    }
}

GT_FUNCTION(0x089A1214u, mScalarInterpolator_destroy, Word, (Game &game, Ptr<mScalarInterpolator> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_mScalarInterpolator;
    self->second_method_table = methods_08CCB5DC;
    destroy_scalar_interpolator_elements(game, pointer_cast<Object_08BE5C0C>(self->records.begin), self->records.end, frame.at(0));
    const Ptr<Object_08BE58C0_result> begin = pointer_cast<Object_08BE58C0_result>(self->records.begin);
    if (begin != 0u) free_memory(game, begin);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(self));
}

GT_FUNCTION(0x089A1564u, func_089A1564, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76C80;
    StringTree_erase_subtree(game, &g_08D76C78, argument_value);
}

GT_FUNCTION(0x089A1574u, func_089A1574, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D76C68;
    StringTree_erase_subtree(game, &g_08D76C60, argument_value);
}

GT_FUNCTION(0x089A15C4u, clear_map_names_2_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08BF4B68(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089A1608u, register_map_names_2, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08BF4B68(game);
    }
    register_map_names_2_table(game, object);
}

GT_FUNCTION(0x089A1668u, clear_map_names_3_tree, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08BF4BE8(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089A16ACu, register_map_names_3, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08BF4BE8(game);
    }
    register_map_names_3_table(game, object);
}

GT_FUNCTION(0x089A1934u, mScalarInterpolator_copy_from, Word, (Game &game, Ptr<mScalarInterpolator> self, Ptr<Object_08835168_1> other)) {
    {
        GT_FRAME(0x10u);
        (void)mInterpolator_copy_from(game, pointer_cast<mInterpolator>(self), other);
    }
    if (other == 0u || self + 0xA8u == other + 0xA8u) return other + 0xA8u;
    return assign_scalar_interpolator_records(game, address_of(self->records), address_of(other->fA8));
}

GT_FUNCTION(0x089A1990u, mScalarInterpolator_setStartValue, Void, (Game &game, Ptr<Object_089A1990> self, u32 index, float value)) {
    // Sets the float at +0x20 of element a1 and carries it to the neighbours that are linked to it.
    const u32 offset = (index << 5) + (index << 3);
    put_float(game, self->fA8.base + offset + 0x20u, value);
    const u32 next = index + 1u;
    const u32 previous = index - 1u;
    const u32 elements = self->fA8.base;
    if (word(game, elements + offset + 8u) == 0u && static_cast<s32>(previous) >= 0) {
        const Ptr<Object_089A1990_before> before = elements + (previous << 5) + (previous << 3);
        if (before->kind == 1u) before->start_value = value;
    }
    const Ptr<Object_089A1990_list> list = address_of(self->fA8);
    const u32 base = list->base;
    if (word(game, base + offset + 8u) == 1u) {
        const s32 bytes = static_cast<s32>(list->end - base);
        const s32 count = static_cast<s32>(static_cast<u32>(bytes >> 3) * 0xCCCCCCCDu);
        const Ptr<Object_089A1990_after> after = base + (next << 5) + (next << 3);
        if (static_cast<s32>(next) < count && after->kind == 0u) after->start_value = value;
    }
}

GT_FUNCTION(0x089A1A48u, mScalarInterpolator_setEndValue, Void, (Game &game, Ptr<Object_089A1A48> self, u32 index, float value)) {
    // Sets the float at +0x24 of element a1 and carries it to the neighbours that are linked to it.
    const u32 offset = (index << 5) + (index << 3);
    put_float(game, self->list.base + offset + 0x24u, value);
    const u32 next = index + 1u;
    const u32 previous = index - 1u;
    const u32 elements = self->list.base;
    if (word(game, elements + offset + 8u) == 1u && static_cast<s32>(previous) >= 0) {
        const Ptr<Object_089A1A48_before> before = elements + (previous << 5) + (previous << 3);
        if (before->kind == 0u) before->end_value = value;
    }
    const Ptr<Object_089A1A48_list> list = address_of(self->list);
    const u32 base = list->base;
    if (word(game, base + offset + 8u) == 0u) {
        const s32 bytes = static_cast<s32>(list->end - base);
        const s32 count = static_cast<s32>(static_cast<u32>(bytes >> 3) * 0xCCCCCCCDu);
        const Ptr<Object_089A1A48_after> after = base + (next << 5) + (next << 3);
        if (static_cast<s32>(next) < count && after->kind == 1u) after->end_value = value;
    }
}

GT_FUNCTION(0x089A1E78u, mScalarInterpolator_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mScalarInterpolator> object = allocate_memory(game, 0xB8u, 0x4u);
    mScalarInterpolator_construct(game, object);
    put(game, frame.at(0u), object);
    func_089D8A60(game, out, frame.at(0u));
}

GT_FUNCTION(0x089A1EC8u, mScalarInterpolator_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mScalarInterpolator_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089A1F08u, mScalarInterpolator_new_object_2, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mScalarInterpolator> object = allocate_memory(game, 0xB8u, 4u);
    mScalarInterpolator_construct(game, object);
    put(game, block, object);
    return func_089D8A60(game, out, block);
}

// 0x089A22EC (a0 = a destination, a1 = an object): a value object is built on the frame — vtable 0x08CCD9F0 at
// sp + 8, the empty holder 0x08D74FDC at sp + 0xC, -1 at sp + 0x10 and a pointer to the float storage at sp + 0x14
// — and the object's virtual +8 is called with (object, it). The cell it leaves at sp + 0xC then goes through the
// reference release — unless it is still the empty holder: exchange_and_add(cell - 4, -1) answers whether the block is
// shared, and String_free_block(cell - 0xC, sp) releases it. set_all_first_values(a0, $f12 = the float the value object left
// at sp + 4) ends the function.
GT_FUNCTION(0x089A22ECu, read_all_first_values, Word, (Game &game, Ptr<Object_089A0A40> self, Ptr<Object_089A22EC_1> argument_value)) {
    constexpr u32 kEmptyHolder = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    GT_LOCAL(float, local_4, 4u);
    put(game, frame.at(0xCu), kEmptyHolder + 0xCu);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x14u), address_of(local_4));
    put(game, frame.at(8u), methods_08CCD9F0);
    call_pointer(game, argument_value->method_table->f8, {argument_value, frame.at(8u)});
    const u32 cell = word(game, frame.at(0xCu));
    put(game, frame.at(8u), methods_08CCD990);
    const u32 inner = cell - 0xCu;
    // $a1 at the final call: -1 when the beq skips the test (cell is the empty holder), otherwise sp (the bgtz
    // delay slot sets it before either branch).
    if (inner != kEmptyHolder) {
        const bool shared = static_cast<s32>(exchange_and_add(game, cell - 4u, 0xFFFFFFFFu)) > 0;
        if (!shared) {
            String_free_block(game, inner);
        }
    }
    return set_all_first_values(game, self, local_4);
}

GT_FUNCTION(0x089A24E4u, mSBox_the_class, Word, (Game &game)) {
    return g_sbox_class;
}

GT_FUNCTION(0x089A24F0u, mSBox_holder_class, Word, (Game &game)) {
    return mSBox_the_class(game);
}

GT_FUNCTION(0x089A24F8u, mSBox_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_sbox_class = result;
    return result;
}

GT_FUNCTION(0x089A251Cu, mSBox_forget_class, Word, (Game &game)) {
    g_sbox_class = 0u;
    return ((data_sbox_class_id) & 0xFFFF0000u);
}

// construct_box_base(this): the base constructor mBox_construct_2(this), then the vtables at +0x38 and +0x0;
// mVectorInterpolator_release_references_and_clear_field(this) -> mActor_release_references(this), clearing +0xB4 after (as mScalarInterpolator_release_references_and_clear).
GT_FUNCTION(0x089A2528u, construct_box_base, Void, (Game &game, Ptr<mBox> self)) {
    constexpr u32 kVtableAD00 = methods_08CBAD00;
    constexpr u32 kVtableAAA8 = methods_of_mSBox;
    {
        GT_FRAME(0x10u);
        (void)mBox_construct_2(game, self);
    }
    self->secondary_method_table = kVtableAD00;
    self->method_table = kVtableAAA8;
}

GT_FUNCTION(0x089A2564u, mSBox_construct, Void, (Game &game, Ptr<mSBox> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mSBox> self = value;
        mBox_construct_2(game, pointer_cast<mBox>(self));
        self->second_method_table = methods_08CBAD00;
        self->method_table = methods_of_mSBox;
    }
}

// mSBox_layout_children(this, x): mComposite_apply_to_each_child(this, x) unless func_089673F4(this); otherwise a walker
// (func_08A16EA4 / get_content_rectangle) fed each child (from +0xF4, next func_08968A38) are_both_checks_passed accepts,
// with apply_layout_to_child(this, x, child) for every child.
GT_FUNCTION(0x089A25A0u, mSBox_layout_children, Void, (Game &game, Ptr<Object_08966DA4> self, Ptr<Object_08809BB0_1> x)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Vector4, local_0, 0u);
    if (func_089673F4(game, pointer_cast<Object_089673F4>(self)) == 0u) {
        mComposite_apply_to_each_child(game, pointer_cast<Object_08A01C30>(self), x);
        return;
    }
    (void)func_08A16EA4(game, address_of(local_0));
    get_content_rectangle(game, &local_0, self);
    for (Ptr<Object_08808D54> child = self->first_child; child != 0u;) {
        if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(child)) != 0u) (void)layout_in_rectangle(game, &local_0, child);
        (void)apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), x, pointer_cast<Object_08965BE0>(child));
        child = func_08968A38(game, child);
    }
}

GT_FUNCTION(0x089A2650u, mSBox_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_sbox_class_record, text_08CA4B7C, 0x120u, 0x089A24F8u, 0x089A2B44u, 0x089A251Cu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089A26ACu, mSBox_update_size_from_children, Void, (Game &game, Ptr<mSBox> self, Ptr<Object_08809BB0_1> a1)) {
    // Walks the chain that starts at +0xF4, collecting into a small record on the stack.
    GT_FRAME(0x20u);
    mComposite_update_children_inherit_flags(game, pointer_cast<Object_08A00AB0>(self), a1);
    if (move_flag_bit_up(game, pointer_cast<Object_08968DE4>(self)) == 0u) return;
    GT_LOCAL(Object_08A16CFC, record, 0u);
    func_08A16CFC(game, &record);
    Ptr<Object_08808D54> node = self->child_node;
    while (node != 0u) {
        if (are_both_checks_passed(game, pointer_cast<Object_08965BE0>(self), pointer_cast<Object_08965BE0>(node)) != 0u) grow_extent_to_fit(game, pointer_cast<Object_08A16D08>(&record), node);
        node = func_08968A38(game, node);
    }
    add_margins_to_size(game, pointer_cast<Object_08A16DC0>(&record), self);
    func_08A16E88(game, address_of(record), self, float_of(record.width), float_of(record.height));
}

GT_FUNCTION(0x089A274Cu, func_089A274C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089A2754u, func_089A2754, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D868(game, target, source);
}

GT_FUNCTION(0x089A275Cu, func_089A275C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

GT_FUNCTION(0x089A2764u, func_089A2764, Word, (Game &game, u32 target, u32 source)) {
    return func_08A0D858(game, target, source);
}

// 0x089A2818: its own selection helper, the assign tail of 0x089A2858.
GT_FUNCTION(0x089A2818u, mSBox_holder_from, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_08A0D868(game, self, &g_empty_holder);
    }
    return mSBox_take_or_empty(game, self, handle);
}

// 0x089A2858: byte-identical body to 0x089A2818.
GT_FUNCTION(0x089A2858u, mSBox_holder_from_2, Word, (Game &game, u32 self, u32 handle)) {
    {
        GT_FRAME(0x10u);
        func_08A0D868(game, self, &g_empty_holder);
    }
    return mSBox_take_or_empty(game, self, handle);
}

GT_FUNCTION(0x089A2904u, mSBox_new_object, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const u32 block = frame.at(0u);
    const Ptr<mSBox> object = allocate_memory(game, 0x120u, 4u);
    mSBox_construct(game, object);
    put(game, block, object);
    return func_08A0D868(game, out, block);
}

GT_FUNCTION(0x089A2954u, mSBox_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mSBox> object = allocate_memory(game, 0x120u, 0x4u);
    mSBox_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A0D868(game, out, frame.at(0u));
}

GT_FUNCTION(0x089A29A4u, mSBox_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mSBox_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

GT_FUNCTION(0x089A2A1Cu, mSBox_destroy_and_free, Void, (Game &game, Ptr<mSBox> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mSBox;
        self->second_method_table = methods_08CBAD00;
        mBox_destroy_2(game, pointer_cast<mBox>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x089A2B50u, mRootWindow_the_class, Word, (Game &game)) {
    return g_root_window_class;
}

GT_FUNCTION(0x089A2B5Cu, mRootWindow_holder_class, Word, (Game &game)) {
    return mRootWindow_the_class(game);
}

GT_FUNCTION(0x089A2B64u, mRootWindow_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_root_window_class = result;
    return result;
}

GT_FUNCTION(0x089A2B88u, mRootWindow_forget_class, Word, (Game &game)) {
    g_root_window_class = 0u;
    return ((data_root_window_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x089A2B94u, MRootWindow_fadein, Void, (Game &)) {
}

GT_FUNCTION(0x089A2B9Cu, MRootWindow_fadeout, Void, (Game &)) {
}

GT_FUNCTION(0x089A2BA4u, MRootWindow_crossfade, Void, (Game &)) {
}

GT_FUNCTION(0x089A2BACu, mRootWindow_call_member, Word, (Game &game, Ptr<Object_08968668> self, Ptr<Object_089A2BAC_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089A2BAC_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089A2BAC_slot> slot = object->slot_base + offset;
        method = slot->method;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089A2BE8u, func_089A2BE8, Word, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    return mNode_finalize_with_event(game, self, a1);
}

GT_FUNCTION(0x089A2BF0u, func_089A2BF0, Word, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    return mComposite_update_flag_and_invoke_locked_virtual(game, pointer_cast<Object_089660A0>(self), a1);
}

GT_FUNCTION(0x089A2BF8u, func_089A2BF8, Void, (Game &game, Ptr<Object_089A2BF8> self, Ptr<mToolTipFace> value)) {
    self->tooltip_face = value;
}

GT_FUNCTION(0x089A2FCCu, append_value_node, Word, (Game &game, Ptr<Object_089A2FCC> self, Ptr<Object_089A2FCC_1> argument_value)) {
    Ptr<Object_089A2FCC_block> block = 0u;
    {
        GT_FRAME(0x10u);
        block = allocate_memory(game, 0xCu, 4u);
        if (block + 8u != 0u) block->f8 = argument_value;
    }
    return ListNode_hook(game, pointer_cast<Object_089613A8>(block), address_of(self->value_node));
}

// set_focused_widget(this, object): under kLinkLock, this's linked object (+0x144) is replaced — the old one
// unflagged (mWidget_set_focus(old, 0)) and released, the new one flagged (1) and retained.
GT_FUNCTION(0x089A301Cu, set_focused_widget, Void, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08808D54> object)) {
    constexpr u32 kLinkLock = &g_focused_widget_lock;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kLinkLock);
        if (const Ptr<Object_08808D54> old = self->focused_widget; old != 0u && old->f4 != 0u)
            (void)mWidget_set_focus(game, old, 0u);
        if (object != 0u) {
            (void)mWidget_set_focus(game, object, 1u);
            (void)gt_core_object_retain_weak(game, object);
        }
        if (const Ptr<Object_08808D54> old = self->focused_widget; old != 0u) (void)gt_core_object_release_weak(game, old);
        self->focused_widget = object;
    }
    gt_libc_page_heap_heap_unlock(game, kLinkLock);
}

// reset_held_handle(this): the handle +0x150 is released (func_089F0AFC) and reset to a fresh func_089F09DC value.
GT_FUNCTION(0x089A30D4u, reset_held_handle, Void, (Game &game, Ptr<Object_08968668> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    const Ptr<Object_089F0AF4> handle = self->held_handle;
    if (handle == 0u) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)func_089F0AFC(game, handle);
    (void)func_089F09DC(game, &local_0, kLookupTable);
    if (self + 336u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 336u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

// get_focused_widget(this) -> this->ptr144 when it and its +4 word are set, else NULL; under a lock.
GT_FUNCTION(0x089A3130u, get_focused_widget, Word, (Game &game, Ptr<Object_08968668> self)) {
    constexpr u32 kLinkLock = &g_focused_widget_lock;
    GT_FRAME(0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLinkLock);
    const Ptr<Object_08808D54> link = self->focused_widget;
    const Ptr<Object_08808D54> result = (link != 0u && link->f4 != 0u) ? link : nullptr;
    (void)gt_libc_page_heap_heap_unlock(game, kLinkLock);
    return result;
}

// find_outermost_focused_match(x) -> the last object in the chain from get_focused_widget(x) (next: func_08965CE0) for which
// mWidget_get_can_focus holds, else 0.
GT_FUNCTION(0x089A318Cu, find_outermost_focused_match, Word, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08808D54> result = 0u;
    for (Ptr<Object_08808D54> object = get_focused_widget(game, self); object != 0u;
         object = func_08965CE0(game, object))
        if (mWidget_get_can_focus(game, object) != 0u) result = object;
    return result;
}

GT_FUNCTION(0x089A324Cu, get_holder_object_flag, Word, (Game &game, u32, u32 selector, Ptr<Object_089A324C_2> holder)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (selector == 1u) {
        const Ptr<Object_089A324C_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_pointer(game, object->method_table->f3C, {object}).v0 != 0u ? 1u : 0u;
        result = flag;
        g_global_flag = flag;
    }
    return result;
}

GT_FUNCTION(0x089A32A4u, func_089A32A4, Word, (Game &game, u32 target, u32 source)) {
    return func_089A275C(game, target, source);
}

GT_FUNCTION(0x089A32ACu, func_089A32AC, Word, (Game &game, u32 target, u32 source)) {
    return func_089A275C(game, target, source);
}

GT_FUNCTION(0x089A32B4u, func_089A32B4, Void, (Game &game, u32 target, u32 source)) {
    func_089A274C(game, target, source);
}

GT_FUNCTION(0x089A32BCu, func_089A32BC, Word, (Game &game, u32 target, u32 source)) {
    return func_089A274C(game, target, source);
}

// lookup_unit_entry_by_key(this, key, bool *b, int *n) -> the entry for key: from the +0x150 table (func_089F0B04)
// when it has one, else from the shared object get_shared_manager_singleton gives (query_items_for_key(object, key, b, n));
// *n and *b cleared first.
GT_FUNCTION(0x089A3348u, lookup_unit_entry_by_key, Word, (Game &game, Ptr<Object_0880BEB0_1> self, Ptr<u32> key, Ptr<u8> flag, Ptr<u32> count)) {
    *count = 0u;
    *flag = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    if (const u32 table = self->table; table != 0u) {
        const u32 found = func_089F0B04(game, table, *key, flag, pointer_cast<Object_089F0B04_3>(count));
        if (found != 0u) {
            return found;
        }
    }
    (void)get_shared_manager_singleton(game, address_of(local_0));
    const Ptr<Object_089C6610> object = local_0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 found = query_items_for_key(game, object, pointer_cast<Object_089C6610_1>(key), flag, count);
    (void)gt_core_holder_destroy(game, &local_0);
    return found;
}

// 0x089A33F0 (a0 = the object, a1 = a holder whose word is the argument): when the object's word +0x150 is set and 0x089F0B0C
// takes it, the word +0x150 is read again and 0x089F0B28 answers for it (0x08A5BB7C first when that word is zero, with 0x08CA4D10
// in a0). Otherwise 0x089C9C34 fills a temporary, its word is passed to 0x089C5AD8 and the temporary to 0x08A5B9EC; v0 is the answer.
GT_FUNCTION(0x089A33F0u, find_value_locally_or_shared, Word, (Game &game, Ptr<Object_0880BEB0_1> object, Ptr<Object_089A33F0_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 answer = 0u;
    const u32 first = object->table;
    if (first != 0u && contains_key(game, first, holder->key) != 0u) {
        const u32 linked = object->table;
        if (linked == 0u) gt_core_null_object_check(game);
        answer = func_089F0B28(game, linked, holder->key);
    } else {
        get_shared_manager_singleton(game, address_of(local_0));
        const Ptr<Object_089C5AD8> second = local_0;
        if (second == 0u) gt_core_null_object_check(game);
        answer = find_value_in_entries(game, second, holder);
        gt_core_holder_destroy(game, &local_0);
    }
    return answer;
}

GT_FUNCTION(0x089A34A0u, mRootWindow_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_0880B184_2> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mRootWindow_holder_class(game);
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

GT_FUNCTION(0x089A354Cu, mRootWindow_holder_from, Void, (Game &game, u32 out, Ptr<Object_0880B184_2> source)) {
    func_089A274C(game, out, &g_empty_holder);  // a holder that holds nothing
    mRootWindow_take_or_empty(game, out, source);
}

// move_focus_in_direction(this, mode, dx, dy) -> move_focus(&cursor, &items, this) for a cursor construct_layout_cursor starts;
// the cursor's and the item vectors are destroyed afterwards.
GT_FUNCTION(0x089A3868u, move_focus_in_direction, Word, (Game &game, Ptr<Object_08968668> self, u32 mode, float dx, float dy)) {
    GT_FRAME(0x70u);
    (void)construct_layout_cursor(game, frame.at(16u), mode, dx, dy);
    for (const u32 at : {4u, 8u, 12u}) put(game, frame.at(at), 0u);
    const u32 result = move_focus(game, frame.at(16u), frame.at(4u), self);
    (void)func_08BF5B38(game, word(game, frame.at(4u)), word(game, frame.at(8u)));
    if (const u32 data = word(game, frame.at(4u)); data != 0u)
        (void)free_memory(game, data);
    (void)func_08BF5B28(game, word(game, frame.at(76u)), word(game, frame.at(80u)));
    if (const u32 data = word(game, frame.at(76u)); data != 0u)
        (void)free_memory(game, data);
    return result;
}

// Key handling of a focus view; mWidget_key_pressed(self, input, event) answers first (non-zero = handled). The key code event+0x28 uses
// X11 keysym values: Return (0xFF0D) and Escape (0xFF1B) activate the target view and answer 2 or 0; arrows, diagonals, pointer motion
// (0xFEFA) and Tab move the focus with move_focus_in_direction and answer 1 once it ran. Other keys answer 0.
GT_FUNCTION(0x089A3930u, mRootWindow_key_pressed, Word, (Game &game, Ptr<Object_08968668> self, Ptr<Object_08809BB0_1> input, Ptr<Object_089A3930_2> event)) {
    GT_FRAME(0x50u);
    const u32 handled = mWidget_key_pressed(game, pointer_cast<mWidget>(self), input, event);
    if (handled != 0u) return handled;
    const auto locked = [&] { return mRenderContext_get_cursor_visible(game, input) != 0u && (word(game, self + 0x138u) & 0x80u) != 0u; };
    const auto move = [&](u32 mode, float dx, float dy, u32 holder_offset) -> u32 {
        if (move_focus_in_direction(game, self, mode, dx, dy) == 0u) return 1u;
        const u32 holder = frame.at(holder_offset);
        get_shared_instance(game, holder);
        const Ptr<Object_08A34DA8> object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        func_08A34DA8(game, object, self->string_handle);
        gt_core_holder_destroy(game, holder);
        return 1u;
    };
    const auto step = [&](float dx, float dy, u32 holder_offset) -> u32 {
        if (locked()) return 0u;
        return move(0u, dx, dy, holder_offset);
    };
    const auto pointer = [&](float dx, float dy, u32 holder_offset) -> u32 {
        if ((word(game, self + 0x138u) & 0x20u) == 0u) return 0u;
        return move(0u, dx, dy, holder_offset);
    };
    const auto activate = [&](bool cancel) -> u32 {
        const Ptr<Object_08968668> target = get_focused_widget(game, self);
        GT_LOCAL(u32, holder, 0x2Cu);
        const Ptr<Object_08968668> view = target != 0u ? target : self;
        if (cancel) {
            send_new_event(game, address_of(holder), input, view);
        } else {
            make_activate_event(game, address_of(holder), input, view);
        }
        const u32 object = holder;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 result = call_virtual(game, object, 0x108u, {object}).v0 != 0u ? 2u : 0u;
        gt_core_holder_destroy(game, &holder);
        return result;
    };
    const float diagonal = std::bit_cast<float>(0x3F3504F3u);
    switch (event->key_code) {
    case 0xFF0Du: return activate(false);
    case 0xFF1Bu: return activate(true);
    case 0xFF52u:
    case 0xFF97u: return step(0.0f, -1.0f, 0x28u);
    case 0xFF54u:
    case 0xFF99u: return step(0.0f, 1.0f, 0x24u);
    case 0xFF51u:
    case 0xFF96u: return step(-1.0f, 0.0f, 0x20u);
    case 0xFF53u:
    case 0xFF98u: return step(1.0f, 0.0f, 0x1Cu);
    case 0xFEFAu: return pointer(event->f34, event->f38, 0x18u);
    case 0xFEE4u: return pointer(-diagonal, -diagonal, 0x14u);
    case 0xFEE5u: return pointer(diagonal, -diagonal, 0x10u);
    case 0xFEE6u: return pointer(-diagonal, diagonal, 0xCu);
    case 0xFEE7u: return pointer(diagonal, diagonal, 8u);
    case 0xFF09u:
        if (locked()) return 0u;
        return move((event->flags & 0x20u) != 0u ? 2u : 1u, 0.0f, 0.0f, 4u);
    case 0xFE20u:
        if (locked()) return 0u;
        return move(2u, 0.0f, 0.0f, 0u);
    default: return 0u;
    }
}

// Forwards to 089A3868 with 1 and two zero floats.
GT_FUNCTION(0x089A3F44u, func_089A3F44, Word, (Game &game, Ptr<Object_08968668> self)) {
    const float next_f0 = 0.0f;
    const float next_f1 = 0.0f;
    return move_focus_in_direction(game, self, 1u, next_f0, next_f1);
}

} // namespace gt::game
