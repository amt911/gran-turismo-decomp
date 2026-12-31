// Structured rewrites of functions from 089A1F58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA5.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object (argument 0), pointer to a name word (argument 1): answers 1 when the object at +0x150 accepts the name. Otherwise a holder is
// looked up through 0x089C9C34 and 0x089C677C answers for it.
GT_FUNCTION(0x089A32C4u, has_key_locally_or_shared, Word, (Game &game, Ptr<Object_0880BEB0_1> self, Ptr<Object_089A32C4_1> name)) {
    GT_FRAME(0x20u);
    const u32 object = self->table;
    if (object != 0u && contains_key(game, object, name->string_rep) != 0u) {
        return 1u;
    }
    GT_LOCAL(u32, holder, 0u);
    get_shared_manager_singleton(game, address_of(holder));
    const Ptr<Object_089C677C> found = holder;
    if (found == 0u) gt_core_null_object_check(game);
    const u32 answer = has_key_in_entries(game, found, name);
    gt_core_holder_destroy(game, &holder);
    return answer;
}

// Argument 1 goes to 0x089A354C, argument 2 is a count, argument 3 a pair of objects: with a count of 2 or more, the float each object
// returns from virtual +0x54 is passed (by address) to 0x0896A9C4 together with two zeroed words.
GT_FUNCTION(0x089A361Cu, set_size_from_arguments, Void, (Game &game, u32, Ptr<Object_0880B184_2> source, s32 count, Ptr<Object_089A361C_3> pair)) {
    GT_FRAME(0x40u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(float, local_10, 0x10u);
    if (count < 2) return;
    GT_LOCAL(u32, holder, 0u);
    mRootWindow_holder_from(game, address_of(holder), source);
    const u32 object = holder;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = pair->f0;
    if (first == 0u) gt_core_null_object_check(game);
    const float first_value = call_slot(game, first, 0x54u, {first}).f0;
    const Ptr<Object_089A361C_second> second = pair->f4;
    if (second == 0u) gt_core_null_object_check(game);
    const float second_value = call_pointer(game, second->method_table->f54, {second}).f0;
    local_8 = first_value;
    local_4 = second_value;
    bits(local_10) = 0u;
    bits(local_C) = 0u;
    set_bounds_2(game, object, &local_10, &local_C, &local_8, &local_4);
    gt_core_holder_destroy(game, &holder);
}

// Object (argument 0), result holder (argument 1), key (argument 2): looks the key up in the map at +0x154. When the entry holds a live
// value, stores what 0x089FE2E0 makes of it in the holder and answers 1, else 0.
GT_FUNCTION(0x089A41A8u, get_converted_value_by_key, Word, (Game &game, Ptr<Object_089A41A8> self, Ptr<u32> result, Ptr<u32> key)) {
    GT_FRAME(0x20u);
    const Ptr<Object_089A41A8_entry> entry = find_weak_ref_entry(game, address_of(self->map), key);
    if (entry == self + 0x158u) {
        return 0u;
    }
    const Ptr<Object_089A41A8_value> value = entry->f14;
    if (value == 0u || value->f4 == 0u) {
        return 0u;
    }
    GT_LOCAL(u32, input, 0u);
    GT_LOCAL(u32, made, 4u);
    input = value;
    func_089FE2E0(game, address_of(made), address_of(input));
    if (result != address_of(made)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(result), made);
    gt_core_holder_destroy(game, &made);
    return 1u;
}

// Object (argument 0): answers whether 0x08BF63A8 on the container at +0x16C returns something other than the address at +0x170.
GT_FUNCTION(0x089A4250u, has_key_2, Word, (Game &game, Ptr<Object_089A4250> self, Ptr<u32> key)) {
    GT_FRAME(0x10u);
    const u32 found = find_holder_map_entry(game, address_of(self->map), key);
    return found != self + 0x170u ? 1u : 0u;
}

// Object (argument 0): empties the tree at +0x154: 0x08BF738C takes its root, then the header links point back at itself.
GT_FUNCTION(0x089A5314u, clear_tree_2, Void, (Game &game, Ptr<Object_08968668> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BF738C> tree = self + 0x154u;
    const u32 header = self + 0x158u;
    destroy_weak_ref_tree(game, tree, tree->root);
    tree->f10 = header;
    tree->f14 = 0u;
    tree->header = header;
    tree->root = 0u;
}

// Object (argument 0), a value (argument 1): when 0x089A717C accepts them, calls 0x089A7C80 and then waits while 0x089A6EA4 answers 2.
GT_FUNCTION(0x089A7E14u, run_and_wait_while_busy, Void, (Game &game, Ptr<mRootTransition> object, Ptr<Object_08809BB0_1> value)) {
    GT_FRAME(0x10u);
    if (mRootTransition_root_window(game, object) == 0u) return;
    run_object_with_strings_2(game, object, value);
    while (get_first_state(game, object) == 2u) {
        query_exit_game_flag(game);
        func_089C4558(game, 1u);
    }
}

// Object (argument 0): once 0x089A8EA8 agrees, with no current element (+0x5C < 0) runs virtual +0x140; with an element whose floats +8
// and +0xC are both positive, runs virtual +0x13C and then virtual +0x144 with the element.
GT_FUNCTION(0x089A8F34u, refresh_top_item, Word, (Game &game, Ptr<Object_08809BB0_1> self)) {
    u32 result = 0u;
    bool has_element = false;
    {
        GT_FRAME(0x10u);
        if ((result = func_089A8EA8(game, self)) == 0u) return result;
        const s32 index = signed_of(bits(self->navigation_state.rest_limit));
        if (index >= 0) {
            const Ptr<Vector4> element = self->navigation_state.f40 + static_cast<u32>(index) * 16u;
            if (!(0.0f < element->z) || !(0.0f < element->w)) return element;
            call_virtual(game, self, 0x13Cu, {self});
            has_element = true;
        }
    }
    const Ptr<Object_08988F44_answer> table = self->method_table;
    if (has_element) {
        const Ptr<Vector4> current = self->navigation_state.f40 + bits(self->navigation_state.rest_limit) * 16u;
        return call_table(game, table, 0x144u, {self, current}).v0;
    } else {
        return call_table(game, table, 0x140u, {self}).v0;
    }
}

// Mode (argument 0), id (argument 1): with id 0xFFFF, mode 1 runs 0x08B28DCC on seven names (last to first) and tail-calls 0x08A92114;
// mode 0 runs 0x08B28DC4 on the same names, first to last. Anything else does nothing.
GT_FUNCTION(0x089A91D4u, mRenderContext_enlist_class, Word, (Game &game, u32 mode, u32 id)) {
    {
        GT_FRAME(0x10u);
        if (mode != 1u && mode != 0u) {
            return 1u;
        }
        if (id != 0xFFFFu) return 0xFFFFu;
        if (mode == 1u) {
            for (u32 text = data_state_lock; text >= data_holder_list_lock; text -= 0x28u) LightMutex_create(game, text);
        } else {
            for (u32 text = data_holder_list_lock; text != data_state_lock; text += 0x28u) LightMutex_delete_mutex(game, text);
        }
    }
    if (mode == 1u) {
        return ClassRecord_enlist(game, &g_render_context_class_record, text_08CA5070, 0x180u, 0x089A88C4u, 0x089B2E88u, 0x089A88E8u);
    } else {
        return LightMutex_delete_mutex(game, data_state_lock);
    }
}

// Argument 1 goes to 0x089AB370, argument 2 is a count, argument 3 goes to 0x089A6B34: with a count of exactly 1, passes the two objects
// they make to 0x089ABDCC and releases both holders.
GT_FUNCTION(0x089AC020u, MRenderContext_appendRootTransition, Word, (Game &game, u32, u32 source, u32 count, u32 extra)) {
    GT_FRAME(0x20u);
    if (count != 1u) return 1u;
    GT_LOCAL(u32, target, 0u);
    GT_LOCAL(Object_089ABDCC_1, input, 4u);
    mRenderContext_holder_from(game, &target, source);
    mRootTransition_holder_from(game, &input.held_object, extra);
    const Ptr<Object_08809BB0_1> object = target;
    if (object == 0u) gt_core_null_object_check(game);
    set_transition_held_object(game, object, &input);
    gt_core_holder_destroy(game, &input.held_object);
    return gt_core_holder_destroy(game, &target);
}

} // namespace gt::game
