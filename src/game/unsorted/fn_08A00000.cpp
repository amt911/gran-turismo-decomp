// Functions from 08A00000 on, in address order.
#include "gt/globals/08C8D.hpp"
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08CB9.hpp"
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFD.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Script registration of a composite actor class: calls the method at table +0x108 with the class name, keeps a weak handle
// at self +0x38, then registers the callbacks of the script functions. `self` is the script object being set up.
GT_FUNCTION(0x08A00010u, mCompositeActor_register_members, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], local_8, 8u);
    const u32 name = frame.at(4u);
    const u32 method = self->method_table->registration_method;
    String_from_text(game, name, text_08CA8A30, frame.at(1u));
    call_address(game, method, {self, name});
    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }
    const Ptr<Object_08808D54> handle = mActor_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, handle);
    register_method_by_symbol(game, self, &g_method_symbol, 0x089FFC9Cu);
    put(game, frame.at(0x10u), method_08C8DB9C[0u]);
    put(game, frame.at(0x14u), g_08C8DBA0);
    local_8[0] = method_08C8DB94[0u];
    local_8[1] = g_08C8DB98;
    register_composite_actor_bound_member(game, self, text_08CA89CC, frame.at(0x10u), address_of(local_8[0]));
    register_native_method(game, self, text_08CA8A40, 0x089FFB74u);
    register_native_method(game, self, text_08CA8A4C, 0x089FFA1Cu);
    register_native_method(game, self, text_08CA8A58, 0x089FF904u);
    register_native_method(game, self, text_08CA8A64, 0x089FF7F4u);
    register_native_method(game, self, text_08CA8A70, 0x089FF69Cu);
    return register_native_method(game, self, text_08CA8A80, 0x089FFCDCu);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x08A001D4u, visit_member_property, Void, (Game &game, u32 self, Ptr<Object_08A001D4_1> visitor)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A001D4_table> table = visitor->method_table;
    put(game, frame.at(0x8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), methods_08CCD9C0);
    put(game, frame.at(0x10u), self + 0x98u);
    call_pointer(game, table->method, {visitor, frame.at(0x4u), self + 0x98u, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

GT_FUNCTION(0x08A003B4u, mComposite_the_class, Word, (Game &game)) {
    return g_m_composite_class;
}

GT_FUNCTION(0x08A003C0u, mComposite_holder_class, Word, (Game &game)) {
    return mComposite_the_class(game);
}

GT_FUNCTION(0x08A003C8u, mComposite_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_composite_class = result;
    return result;
}

GT_FUNCTION(0x08A003ECu, mComposite_forget_class, Word, (Game &game)) {
    g_m_composite_class = 0u;
    return ((data_composite_class_id) & 0xFFFF0000u);
}

// 0x08A003F8 (a0 = object, a1 = an argument): 0x08A5BA28(a1), then 0x089B8BAC(this + 0xE8, a1) and
// 0x089B8F30(this + 0xE8, a1), then the tail call 0x08A5B970(a1).
GT_FUNCTION(0x08A003F8u, move_child_to_last, Void, (Game &game, Ptr<Object_08A003F8> self, Ptr<Object_08808D54> argument_value)) {
    GT_FRAME(0x10u);
    gt_core_object_retain(game, argument_value);
    func_089B8BAC(game, address_of(self->child), argument_value);
    func_089B8F30(game, address_of(self->child), argument_value);
    frame.close();
    gt_core_object_release(game, pointer_cast<Object_08A5B970>(argument_value));
}

// are_both_checks_passed(a, b) -> 1 when mWidget_get_pack_children(a, b) and is_checked_and_flagged(b) both hold.
GT_FUNCTION(0x08A00448u, are_both_checks_passed, Word, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_08965BE0> b)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (mWidget_get_pack_children(game, self) != 0u && is_checked_and_flagged(game, b) != 0u) result = 1u;
    return result;
}

GT_FUNCTION(0x08A0048Cu, mComposite_call_member, Word, (Game &game, u32 self, Ptr<Object_08A0048C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->packed;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08A0048C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->offset;
        const Ptr<Object_08A0048C_slot> slot = object->method_table + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->offset;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x08A004C8u, mComposite_get_mask_path, Word, (Game &, u32 self)) {
    return self + 260u;
}

GT_FUNCTION(0x08A004D0u, func_08A004D0, Word, (Game &game, Ptr<Object_089B3448> self)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_clear_node_and_member(game, pointer_cast<Object_089675A0>(self));
    }
    return func_089B8BA0(game, address_of(self->fE8));
}

// mComposite_walk_descendants_and_set_flag(this, x): walk_descendants(r) for r = the virtual +0x16C of x, then bit 3 of +0xE4.
GT_FUNCTION(0x08A00574u, mComposite_walk_descendants_and_set_flag, Word, (Game &game, Ptr<Object_08A00574> self, Ptr<Object_089929EC_1> x)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08808D54> r = call_pointer(game, x->f0->f16C, {x, x}).v0;
        if (r != 0u) (void)walk_descendants(game, r);
    }
    const u32 result = self->flags | 8u;
    self->flags = result;
    return result;
}

// mComposite_request_child_layout(this, x): the node x's virtual +0x16C gives is linked (mWidget_set_packing(node, 1)) when this is
// ready (mWidget_get_pack_children) and the node lacks bit 12 of +0xE0.
GT_FUNCTION(0x08A005C0u, mComposite_request_child_layout, Void, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_0899261C_1> x)) {
    u32 node;
    {
        GT_FRAME(0x10u);
        node = call_pointer(game, x->method_table->f16C, {x}).v0;
        if (node == 0u) return;
        const u32 answer = mWidget_get_pack_children(game, self);
        if (answer == 0u) return;
    }
    const u32 answer_2 = Ptr<Object_08A005C0_node>(node)->fE0 & 0x1000u;
    if (answer_2 == 0u) mWidget_set_packing(game, pointer_cast<Object_08808D54>(Ptr<Object_08A005C0_node>(node)), 1u);
}

GT_FUNCTION(0x08A00638u, func_08A00638, Void, (Game &game, Ptr<Object_08A00638> self, Ptr<Object_08808D54> a1)) {
    set_reference_and_cached_word(game, a1, address_of(self->reference));
}

// Module start/stop: registers the class and its methods by name, or unregisters it.
GT_FUNCTION(0x08A00648u, mComposite_enlist_class, Word, (Game &game, u32 initialise, u32 priority)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C0F5E0_2, local_0, 0u);
    GT_LOCAL(Object_08C0F5E0_2, local_8, 8u);
    GT_LOCAL(Object_08C0F5E0_2, local_10, 0x10u);
    GT_LOCAL(Object_08C0F5E0_2, local_18, 0x18u);
    GT_LOCAL(Object_08C0F5E0_2, local_20, 0x20u);
    GT_LOCAL(Object_08C0F5E0_2, local_28, 0x28u);
    if (initialise == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        LightMutex_create(game, &g_m_composite_mutex);
        ClassRecord_enlist(game, &g_composite_class_record, text_08CA8A8C, 0x120u, 0x08A003C8u, 0x08A03070u, 0x08A003ECu);
        func_0897D534(game, &g_08CF5CA8, text_08CA8A8C, 0x08A02D50u, 0x08A02808u);
        u32 first = method_08C8DBD8[0u];
        u32 second = g_08C8DBDC;
        local_28.f0 = first;
        local_28.f4 = second;
        register_composite_class_property(game, &g_08CF5D24, text_08CA8A98, &local_28);
        first = method_08C8DBD0[0u];
        second = g_08C8DBD4;
        local_20.f0 = first;
        local_20.f4 = second;
        register_composite_class_property(game, &g_08CF5D14, text_08CA8AA0, &local_20);
        first = method_08C8DBC8[0u];
        second = g_08C8DBCC;
        local_18.f0 = first;
        local_18.f4 = second;
        register_composite_class_property(game, &g_08CF5D04, text_08CA8AAC, &local_18);
        first = method_08C8DBC0[0u];
        second = g_08C8DBC4;
        local_10.f0 = first;
        local_10.f4 = second;
        register_composite_class_property(game, &g_08CF5CF4, text_08CA8AB8, &local_10);
        first = method_08C8DBB8[0u];
        second = g_08C8DBBC;
        local_8.f0 = first;
        local_8.f4 = second;
        register_composite_class_property(game, &g_08CF5CE4, text_08CA8AC4, &local_8);
        first = method_08C8DBB0[0u];
        second = g_08C8DBB4;
        local_0.f0 = first;
        local_0.f4 = second;
        return register_composite_class_property(game, &g_08CF5CD4, text_08CA8AD4, &local_0);
    }
    if (initialise != 0u) return 0xFFFFu;
    if (priority != 0xFFFFu) return 0xFFFFu;
    return LightMutex_delete_mutex(game, &g_m_composite_mutex);
}

// 0x089797C0 (self = the array base, a1 = the end): walks 4-byte entries of the table at +0x190 (12-byte records): a record whose
// word at +0xC is set counts 1 and advances 4; an empty one advances 0xC. Returns the count of set records before the first empty
// one, or -1 after four set records. An empty record at the end gives the count; before the end it calls 0x08A5BAD8 on it.
// 0x0897D8D0 (self = the object): calls 0x08A76ACC on it, then sets its class word to 0x08CB8E48 and a block at +0x14: 1.0 at +0x14,
// +0x24 and +0x34; zero at +0x18, +0x1C, +0x20, +0x28, +0x2C and +0x30. Returns the block's address in v1 and the class word in v0.
// 0x08993F6C (self = the object): sets its class word to 0x08CC89D0 and the table 0x08CC8C28 at +0x38; calls 0x08A5B930 on the member
// at +0x144 when it is set; calls 0x08A0DD40 on the object; then a tail call to 0x08A5BC54 on the object with size 0x150 and 4.
// 0x0899A300 (self = the object): calls 0x089FB918 on it; sets its class word to 0x08CCBBA8 and the table 0x08CCBE00 at +0x38;
// clears the words at +0x120 to +0x138; then a tail call to 0x089689C8 on the object with a1 = 0.
// 0x0899BC2C (self = the object): calls 0x08973B94 on it; sets its class word to 0x08CCBA90 and zeroes +0x28, +0x2C, +0x30 and +0x34;
// calls 0x08A76AA0 on the block at +0x38 and 0x08A61BC0 on the block at +0x3C with 0x08CF6ED8; zeroes +0x40. Returns the last v0.
// 0x089CE03C (self = the owner, a1 = an index): 1 when 0x089CDFC4 gives a count above 0 and either the owner's word at +0x14C has
// bit 2 set or the index is in 0..count-1 (signed); else 0. v1 is the count.
// 0x089CE564 (self = the object, a1 = the source, a2 = a flag byte): 0x08B344E0 on the constant 0x08CF5134, then 0x089CE508 on the
// object with the source and the flag; then a tail call to 0x08B3457C with 0x08CF5134 in self.
// 0x089CE6F0 (self = the object, a1 = the source, a2 = a flag byte): as 0x089CE564, with 0x089CE694 in place of 0x089CE508.
// 0x089CEB44 (self = the object, a1 = the source, a2 = a flag byte): as 0x089CE564, with 0x089CEAE8 in place of 0x089CE508.
GT_FUNCTION(0x08A0085Cu, find_first_unflagged_child, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_08808D54> object = self->child_list.fC;
        if (object != 0u) {
            while ((object->state_flags & 0x1000u) != 0u) {
                object = func_08968E68(game, object);
                if (object == 0u) break;
            }
        }
        return object;
    }
}

// count_unflagged_children() -> the length of the chain find_first_unflagged_child() starts, following find_unflagged_ancestor.
GT_FUNCTION(0x08A008BCu, count_unflagged_children, Word, (Game &game, Ptr<Object_08808D54> self)) {
    GT_FRAME(0x10u);
    u32 count = 0u;
    for (Ptr<Object_08808D54> node = find_first_unflagged_child(game, self); node != 0u; ++count)
        node = find_unflagged_ancestor(game, node);
    return count;
}

// Follows a chain at self+0xF8 through func_08965D98 while the node's word +0xE0 has bit 0x1000 set; answers the node.
GT_FUNCTION(0x08A008FCu, find_chain_node_without_flag, Word, (Game &game, Ptr<Object_08A008FC> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08965D98> node = self->chain_head;
    if (node == 0u) {
        return 0u;
    }
    if ((node->flags & 0x1000u) == 0u) {
        return node;
    }
    for (;;) {
        node = func_08965D98(game, node);
        if (node == 0u) {
            return 0u;
        }
        if ((node->flags & 0x1000u) == 0u) {
            return node;
        }
    }
}

GT_FUNCTION(0x08A0095Cu, find_last_unflagged_child, Word, (Game &game, Ptr<Object_08A0095C> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_08808D54> object = self->first_child;
        if (object != 0u) {
            while ((object->state_flags & 0x1000u) != 0u) {
                object = func_08965BCC(game, object);
                if (object == 0u) break;
            }
        }
        return object;
    }
}

// func_08A009BC(this): sets flag 8 in the word at +0xE4.
GT_FUNCTION(0x08A009BCu, func_08A009BC, Void, (Game &game, Ptr<Object_08A009BC> self)) {
    const u32 flags = self->fE4 | 0x8u;
    self->fE4 = flags;
}

// update_child_and_inherit_flags(this, _, x): after update_node_tree(x): bit 3 of +0xE4 when func_089673DC(x) holds, bit 6 when
// x has bit 15 of +0xE0 or bit 6 of +0xE4, bit 7 when x has bit 13 of +0xE0.
GT_FUNCTION(0x08A009CCu, update_child_and_inherit_flags, Void, (Game &game, Ptr<Object_08A009CC> self, Ptr<Object_08809BB0_1> value, Ptr<Object_08808D54> x)) {
    GT_FRAME(0x10u);
    (void)update_node_tree(game, x, value);
    if (func_089673DC(game, x) != 0u) self->flags |= 8u;
    if ((x->state_flags & 0x8000u) != 0u || (x->layout_flags & 64u) != 0u) self->flags |= 64u;
    const u32 answer = x->state_flags & 0x2000u;
    if (answer != 0u) {
        const u32 answer_2 = self->flags | 128u;
        self->flags = answer_2;
    }
}

// Sibling walks: mComposite_update_layout_with_children (after mWidget_update_layout_and_children, virtual +0x12C from +0xF4), mParallelActor_clear_children_state
// (virtual +0x19C from +0x84, then clears +0x9C), mParallelActor_clear_bit_19_with_children (after mActor_clear_flag_bit_19, virtual +0x1B0
// from +0x84).
GT_FUNCTION(0x08A00A64u, mComposite_update_layout_with_children, Void, (Game &game, Ptr<Object_08808D54> self)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_update_layout_and_children(game, self);
    }
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_08808D54> child = self->child_list.fC; child != 0u; child = child->next_sibling)
            call_pointer(game, child->method_table->f12C, {child});
    }
}

// mComposite_update_children_inherit_flags / mComposite_apply_to_each_child(this, arg): update_child_and_inherit_flags / apply_layout_to_child(this, arg, child) for every
// child.
GT_FUNCTION(0x08A00AB0u, mComposite_update_children_inherit_flags, Void, (Game &game, Ptr<Object_08A00AB0> self, Ptr<Object_08809BB0_1> arg)) {
    Ptr<Object_08808D54> node = self->first_child;
    if (node == 0u) return;  // v0 untouched, as in the original
    GT_FRAME(0x10u);
    while (node != 0u) {
        (void)update_child_and_inherit_flags(game, pointer_cast<Object_08A009CC>(self), arg, node);
        node = func_08968A38(game, node);
    }
}

GT_FUNCTION(0x08A00B0Cu, find_first_unflagged_child_2, Word, (Game &game, Ptr<Object_08A00B0C> self)) {
    GT_FRAME(0x10u);
    {
        Ptr<Object_08808D54> object = self->first_child;
        if (object != 0u) {
            while ((object->state_flags & 0x1000u) != 0u) {
                object = func_08968A38(game, object);
                if (object == 0u) break;
            }
        }
        return object;
    }
}

// mComposite_visit_each_unflagged_child(this, x): for each node from find_first_unflagged_child_2(this, x) (next: find_next_window), the virtual
// +0x234(this, x, node) with the node retained around it (gt_core_object_retain / gt_core_object_release).
GT_FUNCTION(0x08A00B6Cu, mComposite_visit_each_unflagged_child, Void, (Game &game, Ptr<Object_08A00B0C> self, u32 x)) {
    GT_FRAME(0x20u);
    Ptr<Object_08808D54> node = find_first_unflagged_child_2(game, self);
    while (node != 0u) {
        const Ptr<Object_08808D54> next = find_next_window(game, node);
        (void)gt_core_object_retain(game, node);
        call_pointer(game, self->f0->f234, {self, x, node});
        gt_core_object_release(game, pointer_cast<Object_08A5B970>(node));
        node = next;
    }
}

// mComposite_draw_item(this, x): mWidget_draw_item(this, x), then this's virtual +0x248(x) inside the nested lock
// of this + 0xE8 (enter_nested_lock / leave_nested_lock); bit 0 of +0x110 brackets it with push_screen_bounds_clip(x) /
// pop_stacked_item(x).
GT_FUNCTION(0x08A00C58u, mComposite_draw_item, Word, (Game &game, Ptr<Object_089699D8> self, Ptr<Object_08809BB0_1> x)) {
    {
        GT_FRAME(0x10u);
        if ((self->clip_flags & 1u) != 0u) (void)push_screen_bounds_clip(game, x);
        (void)mWidget_draw_item(game, self, x);
        (void)enter_nested_lock(game);
        call_pointer(game, self->method_table->f248, {self, x});
        (void)leave_nested_lock(game);
    }
    if ((self->clip_flags & 1u) != 0u) return pop_stacked_item(game, x);
    else return 0u;
}

// mComposite_update_flag_and_invoke_locked_virtual(this, x): func_089660A0, bit 7 of +0xE4 = whether +0x108 is set, enter_nested_lock(this +
// 0xE8), the virtual +0x244 (this, x), then leave_nested_lock(this + 0xE8).
GT_FUNCTION(0x08A00FA4u, mComposite_update_flag_and_invoke_locked_virtual, Word, (Game &game, Ptr<Object_089660A0> self, u32 x)) {
    {
        GT_FRAME(0x10u);
        (void)func_089660A0(game, self, x);
        const u32 set = self->flag_state != 0u ? 1u : 0u;
        self->flags = (self->flags & ~0x80u) | (set << 7);
        (void)enter_nested_lock(game);
        call_pointer(game, self->method_table->f244, {self, x});
    }
    return leave_nested_lock(game);
}

// 0x08A010D0 (a0 = the object, a1 = the target object; v0 = the last callee's): nothing without the member word(object + 0x10C). With it: the frame block {0, 0, f, 0, f, 0, g, g, 0} at
// frame + 0x10 (f = the float member +0x18, g = the float +0x1C) is built, a = 0x089A8B68(target) and b = 0x089A8B80(target) are read, the virtual +0x110 of the target runs (target, 2), the byte
// +0x118 of the target becomes 1 and its word +0x11C the member, the virtual +0x108 runs (target, frame block of ones, 0x...), then 0x089A9654(target, frame + 0x10, 0, f12 = a, f13 = b, f14 = 0),
// 0x089A8C24(target) and the virtual +0x114 (target).
GT_FUNCTION(0x08A010D0u, mComposite_draw_attached_texture, Void, (Game &game, Ptr<Object_08A010D0> object, Ptr<Object_08809BB0_1> target)) {
    GT_FRAME(0x60u);
    const Ptr<Object_089E02C4_2> member = object->attached_texture;
    if (member == 0u) return;
    const float first = member->width;
    const float second = member->height;
    put_float(game, frame.at(0x20u), first);
    put_float(game, frame.at(0x18u), first);
    put_float(game, frame.at(0x2Cu), second);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    put_float(game, frame.at(0x24u), second);
    put(game, frame.at(0x28u), 0u);
    const float width = func_089A8B68(game, target);
    const float height = func_089A8B80(game, target);
    call_pointer(game, target->method_table->f110, {target, 2u});
    target->drawn = 1u;
    const Ptr<Object_089E02C4_2> held = object->attached_texture;
    const Ptr<Object_08988F44_answer> slot = target->method_table;
    target->delegate = held;
    const u32 callback = slot->callback;
    for (u32 i = 0; i < 4u; ++i) put_float(game, frame.at(4u * i), 1.0f);
    call_pointer(game, callback, {target, frame.at(0u), callback});
    draw_rounded_rectangle(game, target, frame.at(0x10u), 0u, width, height, 0.0f);
    clear_state_fields(game, target);
    call_pointer(game, target->method_table->draw_callback, {target});
}

GT_FUNCTION(0x08A0128Cu, mComposite_take_or_empty, Word, (Game &game, u32 out, Ptr<Object_08A0128C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = mComposite_holder_class(game);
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

GT_FUNCTION(0x08A01338u, mComposite_holder_from, Void, (Game &game, u32 out, u32 source)) {
    Holder_copy_7(game, out, &g_empty_holder);  // a holder that holds nothing
    mComposite_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A01378u, mComposite_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy_7(game, self, &g_empty_holder);
    }
    return mComposite_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A013B8u, func_08A013B8, Void, (Game &game, u32 target, u32 source)) {
    func_08969180(game, target, source);
}

GT_FUNCTION(0x08A013C0u, func_08A013C0, Word, (Game &game, u32 target, u32 source)) {
    return func_08969180(game, target, source);
}

GT_FUNCTION(0x08A013C8u, func_08A013C8, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

GT_FUNCTION(0x08A013D0u, func_08A013D0, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_7(game, target, source);
}

// 0x08A018D8
GT_FUNCTION(0x08A018D8u, MComposite_clearChild, Word, (Game &game, u32, u32 source, u32 mode, u32 argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, first, 0u);
    GT_LOCAL(u32, second, 4u);
    if (mode == 0u) {
        mComposite_holder_from(game, address_of(first), source);
        const Ptr<Object_08A018D8_target> target = first;
        if (target == 0u) gt_core_null_object_check(game);
        func_089B8BA0(game, address_of(target->fE8));
        return gt_core_holder_destroy(game, &first);
    } else if (mode == 1u) {
        mComposite_holder_from(game, address_of(first), source);
        mRenderContext_holder_from(game, &second, argument_value);
        const Ptr<Object_08A018D8_target_v2> target = first;
        if (target == 0u) gt_core_null_object_check(game);
        call_pointer(game, target->f0->f240, {target, second});
        gt_core_holder_destroy(game, &second);
        return gt_core_holder_destroy(game, &first);
    } else {
        return 1u;
    }
}

GT_FUNCTION(0x08A01C30u, mComposite_apply_to_each_child, Void, (Game &game, Ptr<Object_08A01C30> self, Ptr<Object_08809BB0_1> arg)) {
    Ptr<Object_08808D54> node = self->first_child;
    if (node == 0u) return;  // v0 untouched, as in the original
    GT_FRAME(0x10u);
    while (node != 0u) {
        (void)apply_layout_to_child(game, pointer_cast<Object_08965BE0>(self), arg, pointer_cast<Object_08965BE0>(node));
        node = func_08968A38(game, node);
    }
}

GT_FUNCTION(0x08A02218u, mComposite_set_owner_and_reload_object, Word, (Game &game, Ptr<Object_08A02110> self, u32 a1)) {
    {
        GT_FRAME(0x10u);
        (void)mWidget_set_owner_value_and_mark_dirty(game, pointer_cast<Object_08808D54>(self), a1);
    }
    return reload_object_from_name(game, self, 1u);
}

// mComposite_reset_tree_and_values(this): mWidget_reset_value_and_destroy_tree(this, ...), +0x114 cleared, the values +0x108 / +0x10C reset.
GT_FUNCTION(0x08A02244u, mComposite_reset_tree_and_values, Void, (Game &game, Ptr<Object_08A02244> self, u32 context)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x30u);
    (void)mWidget_reset_value_and_destroy_tree(game, pointer_cast<Object_08969B48>(self), context);
    self->f114 = 0u;
    {
        u32 local = frame.at(4u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + 0x108u != local) (void)gt_core_holder_reset(game, self + 0x108u, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    {
        u32 local = frame.at(0u);
        (void)func_089E4C14(game, local, kLookupTable);
        if (self + 0x10Cu != local) (void)gt_core_holder_reset(game, self + 0x10Cu, word(game, local));
        gt_core_holder_destroy(game, local);
    }
}

// mComposite_first(holder *out): out = the +0xF4 value of the object mComposite_holder_from gives (Holder_copy_2).
GT_FUNCTION(0x08A02434u, mComposite_first, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)mComposite_holder_from(game, address_of(local_8), source);
    const Ptr<Object_08A02434_object> object = local_8;
    if (object == 0u) (void)gt_core_null_object_check(game);
    local_0 = object->fF4;
    (void)Holder_copy_2(game, address_of(local_4), address_of(local_0));
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    gt_core_holder_destroy(game, &local_8);
}

// get_first_group_field with other constants:
GT_FUNCTION(0x08A024C8u, mComposite_last, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 8u);
    GT_LOCAL(u32, slot, 4u);
    mComposite_holder_from(game, address_of(temporary), source);
    const Ptr<Object_08A024C8_object> object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    local_0 = object->last;
    Holder_copy_2(game, address_of(slot), address_of(local_0));
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// 0x08A025F4(target): a value object at frame +8 (message 0x08CA8B14) unwrapped by find_last_unflagged_child, its word into the
// argument word at frame +0, Holder_copy_2 builds the value object at frame +4 for the target; both are destroyed.
GT_FUNCTION(0x08A025F4u, mComposite_last_window, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, outer, 8u);
    GT_LOCAL(u32, inner, 4u);
    mComposite_holder_from(game, address_of(outer), source);
    u32 value = outer;
    if (value == 0u) gt_core_null_object_check(game);
    value = find_last_unflagged_child(game, value);
    local_0 = value;
    Holder_copy_2(game, address_of(inner), address_of(local_0));
    {
        if (target != address_of(inner)) gt_core_holder_reset(game, target, inner);
        gt_core_holder_destroy(game, &inner);
    }
    return gt_core_holder_destroy(game, &outer);
}

GT_FUNCTION(0x08A027B8u, func_08A027B8, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = g_08D7700C;
    StringTree_erase_subtree(game, &g_08D77004, argument_value);
}

GT_FUNCTION(0x08A02808u, clear_name_tree_3, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0896BF44> list = func_08C0FAF0(game);
    StringTree_erase_subtree(game, list, pointer_cast<Object_08B5F174>(list->string_tree.parent.root));
    list->string_tree.rightmost.f0 = address_of(list->string_tree);
    list->string_tree.entry.f0 = 0u;
    list->string_tree.leftmost.leftmost = address_of(list->string_tree);
    list->string_tree.parent.root = 0u;
    return list + 4u;
}

// A constructor: 0x0896BDF8(self), the vtables 0x08CB9A00 at *self and 0x08CB9C58 at self + 0x38, 0x089B883C(self + 0xE8, self),
// 0x08D74FDC at self + 0x104, 0x089E4C14(self + 0x108 / +0x10C, 0x08CF6ED8), and self + 0x114 cleared while self + 0x110 keeps
// its bit 0 clear, bits 1-2 set and bit 3 clear.
GT_FUNCTION(0x08A02A24u, mComposite_construct, Void, (Game &game, Ptr<mComposite> self)) {
    {
        GT_FRAME(0x10u);
        {
            mWidget_construct_2(game, pointer_cast<mWidget>(self));
        }
        self->method_table = methods_of_mComposite;
        self->secondary_method_table = methods_08CB9C58;
        Class_08CCEF10_construct_2(game, address_of(self->fE8), pointer_cast<Object_08808D54>(self));
        self->mask_path = &g_empty_string_table;
        func_089E4C14(game, address_of(self->lookup_table), &g_empty_holder);
        func_089E4C14(game, self + 0x10Cu, &g_empty_holder);
        const u32 flags = self->flags;
        put(game, self + 0x114u, 0u);
        const u32 updated = ((flags & ~1u) | 6u) & ~8u;
        self->flags = updated;
    }
}

GT_FUNCTION(0x08A02AB8u, mComposite_new_object, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mComposite> object = allocate_memory(game, 0x120u, 0x4u);
    mComposite_construct(game, object);
    put(game, frame.at(0u), object);
    Holder_copy_7(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A02B08u, mComposite_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mComposite_new_object(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// mComposite_construct_2(this): base mWidget_construct_2, two vtables, Class_08CCEF10_construct_2(this + 0xE8, this), an empty string
// at +0x104, two fresh values (+0x108 / +0x10C), +0x114 cleared and flags +0x110 = (bits 1, 2 set; 0, 3
// clear).
GT_FUNCTION(0x08A02B98u, mComposite_construct_2, Void, (Game &game, Ptr<mComposite> self)) {
    constexpr u32 kEmptyString = &g_empty_string_table;
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x10u);
    (void)mWidget_construct_2(game, pointer_cast<mWidget>(self));
    self->method_table = methods_of_mComposite;
    self->secondary_method_table = methods_08CB9C58;
    (void)Class_08CCEF10_construct_2(game, address_of(self->fE8), pointer_cast<Object_08808D54>(self));
    self->mask_path = kEmptyString;
    (void)func_089E4C14(game, address_of(self->lookup_table), kLookupTable);
    (void)func_089E4C14(game, self + 0x10Cu, kLookupTable);
    put(game, self + 0x114u, 0u);
    const u32 answer = ((self->flags & ~1u) | 6u) & ~8u;
    self->flags = answer;
}

GT_FUNCTION(0x08A02D50u, func_08A02D50, Void, (Game &game)) {
    u32 object;
    {
        GT_FRAME(0x10u);
        object = func_08C0FAF0(game);
    }
    func_08A02C2C(game, object);
}

// Script registration for a composite object: runs the virtual method at +0x108 with a temporary string, replaces the weak
// handle at +0x38, then registers the methods, constants and properties of the class on `object`.
GT_FUNCTION(0x08A02D70u, mComposite_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08C0FF04_2, local_8, 8u);
    GT_LOCAL(Object_08C100A0_2, local_10, 0x10u);
    GT_LOCAL(u32[2], local_18, 0x18u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CA8B14, frame.at(1u));
    call_address(game, method, {object, text});

    const u32 data = word(game, text);
    const u32 representation = data - 0xCu;
    if (representation != &g_empty_string_sentinel) {
        const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) String_free_block(game, representation);
    }

    const Ptr<Object_08808D54> handle = mWidget_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    register_method_by_symbol(game, object, &g_method_symbol, 0x08A02B08u);
    local_18[1] = g_08C8DC3C;
    put(game, frame.at(0x20u), method_08C8DC40[0u]);
    put(game, frame.at(0x24u), g_08C8DC44);
    local_18[0] = method_08C8DC38[0u];
    register_composite_bound_member(game, object, text_08CA8AA0, frame.at(0x20u), address_of(local_18[0]));
    register_native_method(game, object, text_08CA8BA8, 0x08A019A0u);
    register_native_method(game, object, text_08CA8BB4, 0x08A018D8u);
    register_native_method(game, object, text_08CA8BC0, 0x08A01780u);
    register_native_method(game, object, text_08CA8BCC, 0x08A01668u);
    register_native_method(game, object, text_08CA8BD8, 0x08A01558u);
    register_native_method(game, object, text_08CA8BE4, 0x08A01A24u);
    register_native_method(game, object, text_08CA8BF4, 0x08A022DCu);
    register_native_method(game, object, text_08CA8C00, 0x08A014DCu);
    register_native_method(game, object, text_08CA8C0C, 0x08A01FFCu);
    register_native_method(game, object, text_08CA8C1C, 0x08A01EE8u);
    register_native_method(game, object, text_08CA8C2C, 0x08A0235Cu);
    register_native_method(game, object, text_08CA8C38, 0x08A018D8u);
    local_10.low = method_08C8DC30[0u];
    local_10.high = g_08C8DC34;
    func_08C100A0(game, object, text_08CA8C48, &local_10);
    local_8.high = g_08C8DC2C;
    local_8.low = method_08C8DC28[0u];
    func_08C0FF04(game, object, text_08CA8C54, &local_8);
    register_attribute_with_one_handler(game, object, text_08CA8C68, 0x08A02434u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA8C70, 0x08A024C8u, 0u);
    register_attribute_with_one_handler(game, object, text_08CA8C78, 0x08A0255Cu, 0u);
    return register_attribute_with_one_handler(game, object, text_08CA8C88, 0x08A025F4u, 0u);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x08A0307Cu, visit_member_property_2, Void, (Game &game, u32 self, Ptr<Object_08A0307C_1> visitor)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A0307C_table> table = visitor->table;
    put(game, frame.at(0x8u), &g_empty_string_table);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), methods_08CCD9A8);
    put(game, frame.at(0x10u), self + 0xE8u);
    call_pointer(game, table->f8, {visitor, frame.at(0x4u), self + 0xE8u, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), methods_08CCD990);
    if (header == &g_empty_string_sentinel) return;
    if (static_cast<s32>(exchange_and_add(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        String_free_block(game, header);
}

GT_FUNCTION(0x08A0355Cu, mComponent_the_class, Word, (Game &game)) {
    return g_m_component_class;
}

GT_FUNCTION(0x08A03568u, mComponent_holder_class, Word, (Game &game)) {
    return mComponent_the_class(game);
}

GT_FUNCTION(0x08A03570u, mComponent_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_component_class = result;
    return result;
}

GT_FUNCTION(0x08A03594u, mComponent_forget_class, Word, (Game &game)) {
    g_m_component_class = 0u;
    return ((data_component_class_id) & 0xFFFF0000u);
}

// 0x08A035A0 (a0 = object): 0x08A02B98(this) builds the object, then the two words go in: +0x38 = 0x08CBB300 and
// +0 = 0x08CBB0A8 (vtable); v0 = 0x08CBB300.
GT_FUNCTION(0x08A035A0u, mComponent_construct_2, Word, (Game &game, Ptr<mComponent> self)) {
    GT_FRAME(0x10u);
    mComposite_construct_2(game, pointer_cast<mComposite>(self));
    self->secondary_method_table = methods_08CBB300;
    self->method_table = methods_of_mComponent;
    return methods_08CBB300;
}

GT_FUNCTION(0x08A035DCu, mComponent_construct, Void, (Game &game, Ptr<mComponent> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<mComponent> self = value;
        mComposite_construct_2(game, pointer_cast<mComposite>(self));
        self->secondary_method_table = methods_08CBB300;
        self->method_table = methods_of_mComponent;
    }
}

GT_FUNCTION(0x08A03618u, mComponent_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_component_class_record, text_08CA8C9C, 0x120u, 0x08A03570u, 0x08A03A6Cu, 0x08A03594u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A03674u, mComponent_take_if_class, Word, (Game &game, u32 out, Ptr<Object_08A03674_1> source)) {
    GT_FRAME(0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = mComponent_holder_class(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A0378Cu, func_08A0378C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08A03794u, func_08A03794, Void, (Game &game, Ptr<u32> target, u32 source)) {
    func_08A013D0(game, target, source);
}

GT_FUNCTION(0x08A0379Cu, func_08A0379C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08A037A4u, func_08A037A4, Void, (Game &game, u32 target, Ptr<u32> source)) {
    func_08A013C0(game, target, source);
}

GT_FUNCTION(0x08A037ACu, mComponent_holder_from, Void, (Game &game, u32 out, u32 source)) {
    func_08A013D0(game, out, &g_empty_holder);  // a holder that holds nothing
    mComponent_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A037ECu, mComponent_holder_from_2, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        func_08A013D0(game, self, &g_empty_holder);
    }
    return mComponent_take_or_empty(game, self, argument_value);
}

GT_FUNCTION(0x08A0387Cu, mComponent_new_object_2, Void, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    const Ptr<mComponent> object = allocate_memory(game, 0x120u, 0x4u);
    mComponent_construct(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A038CCu, mComponent_new_into, Word, (Game &game, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, made, 0u);
    mComponent_new_object_2(game, address_of(made));
    if (out != address_of(made)) gt_core_holder_reset(game, out, made);
    return gt_core_holder_destroy(game, &made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08A0390Cu, mComponent_destroy_2, Word, (Game &game, Ptr<mComponent> self)) {
    self->secondary_method_table = methods_08CBB300;
    self->method_table = methods_of_mComponent;
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

GT_FUNCTION(0x08A03928u, mComponent_destroy, Word, (Game &game, Ptr<mComponent> self)) {
    self->secondary_method_table = methods_08CBB300;
    self->method_table = methods_of_mComponent;
    return mComposite_destroy_2(game, pointer_cast<mComposite>(self));
}

GT_FUNCTION(0x08A03944u, mComponent_destroy_and_free, Void, (Game &game, Ptr<mComponent> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_mComponent;
        self->secondary_method_table = methods_08CBB300;
        mComposite_destroy_2(game, pointer_cast<mComposite>(self));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A03A78u, mColorObject_the_class, Word, (Game &game)) {
    return g_m_color_object_class;
}

GT_FUNCTION(0x08A03A84u, mColorObject_holder_class, Word, (Game &game)) {
    return mColorObject_the_class(game);
}

GT_FUNCTION(0x08A03A8Cu, mColorObject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_m_color_object_class = result;
    return result;
}

GT_FUNCTION(0x08A03AB0u, mColorObject_forget_class, Word, (Game &game)) {
    g_m_color_object_class = 0u;
    return ((data_color_object_class_id) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A03B08u, mColorObject_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_color_object_class_record, text_08CA8D04, 0x40u, 0x08A03A8Cu, 0x08A04BC4u, 0x08A03AB0u);
    }
    return 0xFFFFu;
}

// mColorObject_construct(this): SlotObject_construct(this), this[0] = 0x08CBBE10, the floats this[0x20], this[0x24], this[0x28], this[0x2C] = 1.0f and this[0x30] = -1. v0 = -1.
// Branches the routes do not take: none (a straight line).
GT_FUNCTION(0x08A03B64u, mColorObject_construct, Void, (Game &game, Ptr<mColorObject> self)) {
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mColorObject;
    const Ptr<Object_08A0ADE8> grid = address_of(self->r);
    grid->fC = float_of(0x3F800000u);
    grid->f8 = float_of(0x3F800000u);
    grid->f4 = float_of(0x3F800000u);
    self->r.f0 = float_of(0x3F800000u);
    grid->f10 = 0xFFFFFFFFu;
}

GT_FUNCTION(0x08A03CDCu, func_08A03CDC, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A03CE4u, func_08A03CE4, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return Holder_copy(game, target, source);
}

GT_FUNCTION(0x08A03CECu, func_08A03CEC, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A03CF4u, func_08A03CF4, Word, (Game &game, u32 target, u32 source)) {
    return Holder_copy_4(game, target, source);
}

GT_FUNCTION(0x08A03DACu, mColorObject_take_or_empty, Word, (Game &game, Ptr<u32> out, Ptr<Object_08A03DAC_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = mColorObject_holder_class(game);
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

GT_FUNCTION(0x08A03E58u, mColorObject_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    Holder_copy(game, out, &g_empty_holder);  // a holder that holds nothing
    mColorObject_take_or_empty(game, out, source);
}

GT_FUNCTION(0x08A03E98u, mColorObject_holder_from_2, Word, (Game &game, Ptr<u32> self, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, self, &g_empty_holder);
    }
    return mColorObject_take_or_empty(game, self, argument_value);
}

// Takes up to four floats (default 1.0) from the objects in items[0..count) through virtual slot 0x54, then writes them and -1
// into the object that mColorObject_holder_from gets for `key`. Returns the answer of the holder's destruction.
GT_FUNCTION(0x08A03FFCu, set_color_components, Word, (Game &game, u32, u32 key, u32 count, Ptr<u32> items)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    float values[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    for (u32 index = 0u; index < 4u; ++index) {
        if (static_cast<s32>(count) < static_cast<s32>(index + 1u)) continue;
        const u32 object = items[index];
        if (object == 0u) gt_core_null_object_check(game);  // reports, then reads through the null pointer anyway
        values[index] = call_virtual(game, object, 0x54u, {object}).f0;
    }
    mColorObject_holder_from(game, &local_0, key);
    Ptr<Object_08A03FFC_target> target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    ++target;
    put_float(game, frame.at(0x10u), values[0]);
    put_float(game, frame.at(0x14u), values[1]);
    put_float(game, frame.at(0x18u), values[2]);
    put_float(game, frame.at(0x1Cu), values[3]);
    put(game, frame.at(0x20u), 0xFFFFFFFFu);
    if (target != frame.at(0x10u)) {
        Vector4_assign(game, target, frame.at(0x10u));
        target->color_component = word(game, frame.at(0x20u));
    }
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
