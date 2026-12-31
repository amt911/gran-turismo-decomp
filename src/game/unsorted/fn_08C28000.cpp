// Functions from 08C28000 on, in address order.
#include "gt/globals/08C8F.hpp"
#include "gt/globals/08CB1.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C28204u, func_08C28204, Word, (Game &)) {
    return data_08C8F188;
}

GT_FUNCTION(0x08C28210u, func_08C28210, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C28218u, func_08C28218, Word, (Game &)) {
    return data_08C8F18C;
}

GT_FUNCTION(0x08C28224u, func_08C28224, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C28268u, func_08C28268, DoubleWord, (Game &game, Ptr<Object_08C28268> self)) {
    GT_FRAME(0x10u);
    u32 first = self->f0;
    u32 second = self->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C28510u, register_method_object_member_pair, Word, (Game &game, Ptr<Object_08808D54> self, u32 owner, Ptr<Object_08C28510_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C28418_2, local_0, 0u);
    GT_LOCAL(Object_08C28418_3, local_8, 8u);
    const u32 arg_hi = source->high;
    const u32 arg_lo = source->low;
    const u32 static_hi = g_08C8F1AC;
    const u32 static_lo = method_08C8F1A8[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.range_second = static_hi;
    return register_method_object_property(game, self, owner, &local_0, &local_8);
}

GT_FUNCTION(0x08C2859Cu, Class_08CD4168_destroy_and_free, Void, (Game &game, Ptr<Object_08C2822C> self)) {
    self->method_table = methods_08CD4168;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
        gt_core_holder_destroy(game, address_of(self->holder));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C285E8u, func_08C285E8, Word, (Game &game, Ptr<Object_08C28218> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C285F8u, Class_08CD4180_destroy_and_free, Void, (Game &game, Ptr<Object_08C28218> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C28634u, func_08C28634, Word, (Game &game, Ptr<Object_08C28634> self)) {
    const u32 first = word(game, self + 0x10u);
    const Ptr<Object_08A80FAC_shared> second = word(game, self + 0x14u);
    return first != second ? 1u : 0u;
}

GT_FUNCTION(0x08C28648u, destroy_map_tree_nodes, Void, (Game &game, Ptr<Object_08C28648> owner, Ptr<Object_08C28648_1> node)) {
    if (node == 0u) return;
    GT_FRAME(0x20u);
    do {
        (void)destroy_map_tree_nodes(game, owner, node->next);
        const Ptr<Object_08C28648_1> left = node->left;
        (void)gt_core_holder_destroy(game, node + 0x14u);
        (void)gt_core_holder_destroy(game, address_of(node->holder));
        free_memory(game, node);
        node = left;
    } while (node != 0u);
}

// insert_script_value_tree_with_hint(tree, hint, value) -> node: libstdc++'s insert_unique with a position hint for a red-black tree
// (header at tree+4: leftmost +0xC, rightmost +0x10, count +0x14; node key at +0x10) whose keys are script values,
// compared through (tree->0)->0x2C with its slot 0xCC and the result's slot 0x30.
GT_FUNCTION(0x08C28D70u, insert_script_value_tree_with_hint, Word, (Game &game, Ptr<Object_08C28918> tree, Ptr<Object_08B5F174> hint, Ptr<Object_08C28918_3> value)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, result, 0u);
    const u32 arguments = frame.at(0x1Cu);
    const auto checked = [&](u32 object) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    const auto less = [&](Ptr<Object_08C28918_3> left, Ptr<Object_08C28918_3> right) {
        const Ptr<Object_08C28918_comparator> comparator_owner = tree->comparator;
        Holder_make_empty(game, address_of(result));
        Holder_make_empty(game, arguments);
        Holder_make_empty(game, arguments + 4u);
        if (arguments != left) gt_core_holder_reset(game, arguments, left->f0);
        if (arguments + 4u != right) gt_core_holder_reset(game, arguments + 4u, right->f0);
        const Ptr<Object_08C28D70_comparator> comparator = comparator_owner->comparator;
        checked(comparator);
        call_virtual(game, comparator, 0xCCu, {comparator, address_of(result), 2u, arguments});
        const u32 answer_object = result;
        checked(answer_object);
        const u32 answer = call_virtual(game, answer_object, 0x30u, {answer_object}).v0;
        gt_core_holder_destroy(game, arguments + 4u);
        gt_core_holder_destroy(game, arguments);
        gt_core_holder_destroy(game, &result);
        return answer != 0u;
    };
    const auto link = [&](u32 at, Ptr<Object_08B5F2B8_1> parent) -> u32 {
        return insert_string_pair_node(game, tree, at, parent, value);
    };
    const auto insert_plain = [&]() -> u32 {
        return static_cast<u32>(insert_unique_by_comparator(game, tree, value));
    };
    if (hint == tree + 4u) {
        if (tree->tree_header.entry.f0 != 0u && less(tree->tree_header.rightmost.f0 + 0x10u, value)) {
            return link(0u, pointer_cast<Object_08B5F2B8_1>(tree->tree_header.rightmost.f0));
        }
        return insert_plain();
    }
    if (less(value, hint + 0x10u)) {
        if (tree->tree_header.leftmost.leftmost == hint) return link(hint, pointer_cast<Object_08B5F2B8_1>(hint));
        const Ptr<Object_08C28D70_before> before = get_previous_tree_node(game, hint);
        if (!less(address_of(before->script_value), value)) return insert_plain();
        if (before->fC != 0u) return link(hint, pointer_cast<Object_08B5F2B8_1>(hint));
        return link(0u, pointer_cast<Object_08B5F2B8_1>(before));
    }
    if (!less(hint + 0x10u, value)) return hint;
    if (tree->tree_header.rightmost.f0 == hint) return link(0u, pointer_cast<Object_08B5F2B8_1>(hint));
    const Ptr<Object_08C28D70_after> after = tree_increment(game, pointer_cast<Object_08B5F100>(hint));
    if (!less(value, address_of(after->script_value))) return insert_plain();
    if (hint->rightmost.f0 != 0u) return link(after, pointer_cast<Object_08B5F2B8_1>(after));
    return link(0u, pointer_cast<Object_08B5F2B8_1>(hint));
}

// 0x08C295D0 (a0 = the object, a1 = out; v0 = the frame's kept node word, or the object + 4): walks the object's node list from
// word(object + 8): per node, 0x08A76AA0 on the frame's words +0, +4, +8; 0x08A5BAD8 on +4 unless it is out (with out's word),
// and on +8 unless it is the node's +0x10 link; the class member at word(object) + 0x2C (0x08A5BB7C(0x08CB15A0) when null)
// gets its vtable slot +0xCC called on (member, +0, 2, +4); the word at +0 gets its vtable slot +0x30 called (its result
// tells the walk), then 0x08A5B9EC on +8, +4 and +0. The node is kept at frame +0x10 when that result is not zero; the next
// node is at +0xC when it is zero, at +8 otherwise. v0 is the kept word at the end.
GT_FUNCTION(0x08C295D0u, find_lower_bound_by_method, Word, (Game &game, Ptr<Object_08C28648> object, Ptr<Object_08C287AC_1> out)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, slot0, 0u);
    const u32 slot4 = frame.at(0x4u);
    const u32 slot8 = frame.at(0x8u);
    const u32 slot12 = frame.at(0xCu);
    const u32 kept = frame.at(0x10u);
    put(game, kept, object + 0x4u);
    Ptr<Object_08C28648_1> node = object->header.f4;
    while (node != 0u) {
        const Ptr<u32> link = address_of(node->holder);
        const Ptr<Object_08A80F84> object_word = object->comparator;
        Holder_make_empty(game, address_of(slot0));
        for (u32 p = slot4; p != slot12; p += 0x4u) Holder_make_empty(game, p);
        if (slot4 != out) gt_core_holder_reset(game, slot4, out->holder);
        if (slot8 != link) gt_core_holder_reset(game, slot8, *link);
        const Ptr<Object_08A82864_object> member = object_word->root.header.f14;
        if (member == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C295D0_member_class> member_class = member->member_class;
        call_address(game, member_class->method_address, {member, address_of(slot0), 2u, slot4});
        const Ptr<Object_08C295D0_produced> produced = slot0;
        if (produced == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08C295D0_produced_class> produced_class = produced->object_type;
        const u32 result = call_pointer(game, produced_class->method, {produced}).v0;
        u32 p = slot8;
        gt_core_holder_destroy(game, p);
        while (p != slot4) {
            p -= 0x4u;
            gt_core_holder_destroy(game, p);
        }
        gt_core_holder_destroy(game, &slot0);
        Ptr<Object_08C28648_1> next = 0u;
        if (result == 0u) {
            next = node->next;
        } else {
            next = node->left;
            put(game, kept, node);
        }
        node = next;
    }
    return word(game, kept);
}

// Class_08CD41C8_take_next_pair(this): ArrayObject_make(&holder, 2) fills a holder on the frame; for three string-like members the target takes the holder's value unless it already is it:
// gt_core_holder_reset(holder[0x14], this[0x14][0x10]) when holder[0x14] differs from this[0x14] + 0x10; then gt_core_holder_reset(holder[0x14] + 4, this[0x14][0x14]) (unless equal to this[0x14] + 0x14)
// and gt_core_holder_reset(this + 4, holder[0]) (unless this + 4 is the holder itself). this[0x14] = func_08B5F16C(this[0x14]) and gt_core_holder_destroy(&holder) ends.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the equal cases: the holder's target already being this[0x14] + 0x10, its +4 word already being this[0x14] + 0x14, and this + 4 being the holder itself (each skips its gt_core_holder_reset call).
GT_FUNCTION(0x08C297C8u, Class_08CD41C8_take_next_pair, Word, (Game &game, Ptr<Object_08C28634> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, holder, 0u);
    ArrayObject_make(game, &holder, 2u);
    Ptr<Object_08C297C8_outer> outer = holder;
    const Ptr<Object_08A80FAC_shared> member = word(game, self + 0x14u);
    u32 target = outer->f14;
    if (target != member + 0x10u) {
        gt_core_holder_reset(game, target, member->f10);
        outer = holder;
        target = outer->f14;
    }
    const Ptr<Object_08A80FAC_shared> second = word(game, self + 0x14u);
    target += 4u;
    if (target != second + 0x14u) (void)gt_core_holder_reset(game, target, second->f14);
    if (self + 4u != address_of(holder)) (void)gt_core_holder_reset(game, self + 4u, holder);
    const Ptr<Object_08A80FAC_shared> renewed = func_08B5F16C(game, word(game, self + 0x14u));
    put(game, self + 0x14u, renewed);
    return gt_core_holder_destroy(game, &holder);
}

GT_FUNCTION(0x08C298A4u, Class_08CD41C8_destroy_and_free, Void, (Game &game, Ptr<Object_08C28634> self)) {
    self->method_table = methods_08CD41C8;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, self + 8u);
        self->method_table = methods_08CD1F30;
        gt_core_holder_destroy(game, address_of(self->core_holder));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08C298F0u, func_08C298F0, Word, (Game &)) {
    return data_08C8F1DC;
}

GT_FUNCTION(0x08C298FCu, func_08C298FC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C299C8u, func_08C299C8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C299D8u, Class_08CD41E0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C29AD8u, create_node_with_method_pair, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C29AD8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F1F4;
    const u32 static_lo = method_08C8F1F0[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C29A14(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C29B20u, hLocalVariable_get_value, Word, (Game &game, u32 self, Ptr<Object_08C29B20_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->holder));
    return self;
}

GT_FUNCTION(0x08C29B4Cu, hLocalVariable_get_finally, Word, (Game &game, u32 self, Ptr<Object_08C29B4C_1> object)) {
    GT_FRAME(0x10u);
    Holder_copy_3(game, self, address_of(object->holder));
    return self;
}

GT_FUNCTION(0x08C29B78u, func_08C29B78, Word, (Game &)) {
    return data_08C8F330;
}

GT_FUNCTION(0x08C29B84u, func_08C29B84, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08C29C24u, get_function_pair, DoubleWord, (Game &game, Ptr<Object_08C29C24> self)) {
    GT_FRAME(0x10u);
    u32 first = self->first_function;
    u32 second = self->second_function;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08C29C6Cu, hLocalVariable_set_value, Word, (Game &game, u32 owner, Ptr<Object_08C29C6C_1> object)) {
    const u32 member = owner + 0x18u;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->holder);
}

GT_FUNCTION(0x08C29C88u, hLocalVariable_set_finally, Word, (Game &game, u32 owner, Ptr<Object_08C29C88_1> object)) {
    const u32 member = owner + 0x1Cu;
    if (member == object) return member;
    return gt_core_holder_reset(game, member, object->holder);
}

GT_FUNCTION(0x08C2A060u, func_08C2A060, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08C2A070u, Class_08CD4228_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CCE9A0;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2A0ACu, func_08C2A0AC, Word, (Game &)) {
    return data_08C8F378;
}

GT_FUNCTION(0x08C2A0B8u, func_08C2A0B8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2A184u, func_08C2A184, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2A194u, Class_08CD4270_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2A294u, create_node_with_method_pair_2, Void, (Game &game, Ptr<Object_08808D54> owner, u32 name, Ptr<Object_08C2A294_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8F390;
    const u32 static_lo = method_08C8F38C[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2A1D0(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2A2DCu, func_08C2A2DC, Word, (Game &)) {
    return data_08C8F4CC;
}

GT_FUNCTION(0x08C2A2E8u, func_08C2A2E8, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C2A2F0u, func_08C2A2F0, Word, (Game &)) {
    return data_08C8F4D0;
}

GT_FUNCTION(0x08C2A2FCu, func_08C2A2FC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2A3FCu, get_function_pair_2, DoubleWord, (Game &game, Ptr<Object_08C2A3FC> self)) {
    GT_FRAME(0x10u);
    u32 first = self->first_function;
    u32 second = self->second_function;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

// 0x08C2A444 (a0 = target, a1 = argument, a2 = pair, a3 = pair): allocates a 0x24-byte node (0x08A5BC20), constructs it (0x08A80214) with the
// vtable 0x08CD4300 and the fields +0x14 = a2[0], +0x18 = a2[1], +0x1C = a3[0], +0x20 = a3[1], wraps it in a holder at sp (0x08A5D414 with
// sp+4) and hands it on (0x08A7C5C8(a0, sp+4)).
GT_FUNCTION(0x08C2A444u, construct_function_object_property, Word, (Game &game, Ptr<Object_08808D54> target, u32 argument_value, Ptr<Object_08C2A444_2> pair_a, Ptr<Object_08C2A444_3> pair_b)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    const u32 a_second = pair_a->f4;
    const u32 a_first = pair_a->f0;
    const u32 b_first = pair_b->f0;
    const u32 b_second = pair_b->f4;
    const Ptr<Object_08C2A2F0> node = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, address_of(node->method_table), argument_value);
    node->method_table = methods_08CD4300;
    node->first_member = a_second;
    node->first_offset = a_first;
    node->second_member = b_second;
    node->second_offset = b_first;
    local_0 = node;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, target, &holder);
    return gt_core_holder_destroy(game, &holder.value_holder);
}

GT_FUNCTION(0x08C2A53Cu, register_function_object_member_pair, Word, (Game &game, Ptr<Object_08808D54> target, u32 table, Ptr<Object_08C2A53C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08C2A444_2, local_0, 0u);
    GT_LOCAL(Object_08C2A444_3, local_8, 8u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = g_08C8F4E8;
    const u32 static_lo = method_08C8F4E4[0u];
    local_8.f4 = arg_hi;
    local_8.f0 = arg_lo;
    local_0.f0 = static_lo;
    local_0.f4 = static_hi;
    return construct_function_object_property(game, target, table, &local_0, &local_8);
}

GT_FUNCTION(0x08C2A584u, func_08C2A584, Word, (Game &game, Ptr<Object_08C2A2F0> self)) {
    self->method_table = methods_08CD4580;
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08C2A594u, Class_08CD4300_destroy_and_free, Void, (Game &game, Ptr<Object_08C2A2F0> self)) {
    self->method_table = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2A5D0u, func_08C2A5D0, Word, (Game &)) {
    return data_08C8F4FC;
}

GT_FUNCTION(0x08C2A5DCu, func_08C2A5DC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2A6A8u, func_08C2A6A8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2A6B8u, Class_08CD4348_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

// func_XXXXXXXX (pair call A): the pair at STATIC and the pair a2 points to are copied to the stack and CALLEE gets pointers to both.
GT_FUNCTION(0x08C2A7B8u, register_object_with_method_pair, Void, (Game &game, Ptr<Object_08808D54> holder, Ptr<Object_08C2A6F4_1> name, Ptr<Object_08C2A7B8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F514;
    const u32 static_lo = method_08C8F510[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2A6F4(game, holder, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2A800u, func_08C2A800, Word, (Game &)) {
    return data_08C8F62C;
}

GT_FUNCTION(0x08C2A80Cu, func_08C2A80C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C2A8D8u, func_08C2A8D8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C2A8E8u, Class_08CD4390_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD4580;
    GuestResult result;
    {
        GT_FRAME(0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08C2A9E8u, create_node_with_method_pair_3, Void, (Game &game, Ptr<Object_08808D54> owner, Ptr<u32> name, Ptr<Object_08C2A9E8_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32[2], local_0, 0u);
    const u32 arg_hi = source->arg_hi;
    const u32 arg_lo = source->arg_lo;
    const u32 static_hi = g_08C8F644;
    const u32 static_lo = method_08C8F640[0u];
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    local_0[0] = static_lo;
    local_0[1] = static_hi;
    func_08C2A924(game, owner, name, address_of(local_0[0]), frame.at(8u));
}

GT_FUNCTION(0x08C2AA30u, func_08C2AA30, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C2AA40u, func_08C2AA40, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C2AA80u, func_08C2AA80, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

GT_FUNCTION(0x08C2AAC0u, func_08C2AAC0, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// destroy_elements_2(first, last): for each 12-byte element [first, last): gt_core_holder_destroy(p + 8), then Symbol_release(p).
GT_FUNCTION(0x08C2AE8Cu, destroy_elements_2, Void, (Game &game, Ptr<u32> first, u32 last, u32)) {
    if (first == last) return;
    GT_FRAME(0x10u);
    u32 p = first;
    do {
        (void)gt_core_holder_destroy(game, p + 8u);
        Symbol_release(game, p);
        p += 12u;
    } while (last != p);
}

// copy_construct_elements(first, last, dest) -> dest after the copy: for each 12-byte element, Symbol_copy(dest, element), dest[+4] = element[+4],
// Holder_copy_3(dest + 8, element + 8) (a null dest skipped).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null dest (skipped; both pointers still advance).
GT_FUNCTION(0x08C2AED8u, copy_construct_elements, Word, (Game &game, u32 source, u32 last, u32 destination)) {
    GT_FRAME(0x20u);
    if (source != last) {
        do {
            if (destination != 0u) {
                (void)Symbol_copy(game, destination, source);
                const u32 answer = word(game, source + 4u);
                put(game, destination + 4u, answer);
                Holder_copy_3(game, destination + 8u, source + 8u);
            }
            source += 12u;
            destination += 12u;
        } while (source != last);
    }
    return destination;
}

// 0x08C2AFBC: the lower bound of the key at *wanted_key in the tree at a0 (see tree_lower_bound); v0 = the node, or a0+4.
// Looks up the key at *wanted_key in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
GT_FUNCTION(0x08C2AFBCu, func_08C2AFBC, Word, (Game &game, Ptr<Object_08C2AFBC> header, Ptr<u32> wanted_key)) {
    const Ptr<Object_08C2AFBC_best> end = address_of(header->end_node);
    Ptr<Object_08C2AFBC_best> best = end;
    Ptr<Object_08C2AFBC_best> node = header->end_node.f4;
    Ptr<Object_0897783C_object> key = 0u;
    if (node != 0u) {
        key = *wanted_key;
        while (node != 0u) {
            if (node->key < key) {
                node = node->fC;
            } else {
                best = node;
                node = node->f8;
            }
        }
    }
    const bool found = best != end && !(key < best->key);
    return found ? best : end;
}

// 0x08C2B010: the same tree search as 0x08C2AFBC (a copy of it); v0 = the node, or a0+4.
// Looks up the key at *object in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
GT_FUNCTION(0x08C2B010u, func_08C2B010, Word, (Game &game, Ptr<Object_08C2B010> header, Ptr<Object_08C2B010_1> object)) {
    const Ptr<Object_08C2B010_best> end = address_of(header->end_node);
    Ptr<Object_08C2B010_best> best = end;
    Ptr<Object_08C2B010_best> node = header->end_node.f4;
    u32 key = 0u;
    if (node != 0u) {
        key = object->key;
        while (node != 0u) {
            if (node->key < key) {
                node = node->fC;
            } else {
                best = node;
                node = node->f8;
            }
        }
    }
    const bool found = best != end && !(key < best->key);
    return found ? best : end;
}

// 0x08C2B064: unsigned binary-tree lookup: walks the tree at self+8 comparing the node key at +0x10 with [wanted_key];
// v0 = the last node it moved left from, or 0 when the tree is empty.
GT_FUNCTION(0x08C2B064u, find_lower_bound_for_range_count, Word, (Game &game, Ptr<Object_08C2B064> self, Ptr<u32> wanted_key)) {
    Ptr<Object_08B5F174> node = pointer_cast<Object_08B5F174>(self->tree_header.parent.root);
    Ptr<Object_08B5F174> result = address_of(self->tree_header);
    if (node != 0u) {
        const Ptr<Object_08838DA8_1> key = *wanted_key;
        for (;;) {
            if (node->entry.f0 < key) {
                node = node->rightmost.f0;
            } else {
                result = node;
                node = node->leftmost.leftmost;
            }
            if (node == 0u) break;
        }
    }
    return result;
}

// --- copy_assign_element_vector ---
// 0x08C2B54C (a0 = a vector, a1 = another vector): the libstdc++ vector<12-byte element>::operator=(const vector&) —
// returns a0. An element is {refcounted word +0, word +4, refcounted word +8}; the copy assignment of an element is
// assign_reference_2 for the first member and gt_core_holder_reset for the second (skipped when it is the same member). With room
// the first min(n, size) elements are assigned and the surplus destroyed (destroy_elements_3), or the size elements are
// assigned and the rest copy-constructed from the source's tail (copy_construct_elements); without room a block of the source's
// size is made (allocate_memory(bytes, 4)), the source copy-constructed into it, the old range destroyed
// (destroy_elements_2) and freed (free_memory), and begin / capacity become the block and its end. self->+4 = self->+0 +
// n * 12.
GT_FUNCTION(0x08C2B54Cu, copy_assign_element_vector, Void, (Game &game, Ptr<Object_08C2B54C> self, Ptr<Object_08C2B54C_1> other)) {
    GT_FRAME(0x30u);
    if (other == self) {
        return;
    }
    const auto assign_element = [&](u32 target, Ptr<Object_08A6A23C_1> source) {
        assign_reference_2(game, target, source);
        put(game, target + 4u, source->f4);
        if (target + 8u != source + 8u) gt_core_holder_reset(game, target + 8u, source->f8);
    };
    const Ptr<u32> begin = self->begin;
    const Ptr<u32> end = self->end;
    const u32 capacity_end = self->capacity_end;
    const Ptr<u32> source_begin = other->source_begin;
    const u32 source_end = other->source_end;
    const u32 count = (static_cast<u32>(signed_of((source_end - source_begin)) >> 2) * 0xAAAAAAABu);
    const u32 capacity = (static_cast<u32>(signed_of((capacity_end - begin)) >> 2) * 0xAAAAAAABu);
    if (capacity < count) {
        const u32 bytes = (source_end - source_begin) & ~3u;
        const Ptr<u32> block = allocate_memory(game, bytes, 4u);
        copy_construct_elements(game, source_begin, source_end, block);
        destroy_elements_2(game, begin, end, frame.at(3u));
        if (begin != 0u) free_memory(game, begin);
        self->capacity_end = block + bytes;
        self->begin = block;
        self->end = block + bytes;
        return;
    } else {
        const u32 size = (static_cast<u32>(signed_of((end - begin)) >> 2) * 0xAAAAAAABu);
        u32 target = begin;
        u32 source = source_begin;
        if (size < count) {
            for (u32 done = 0u; signed_of(size) > 0 && done != size; ++done) {
                assign_element(target, source);
                target += 12u;
                source += 12u;
            }
            copy_construct_elements(game, source_begin + ((end - begin) & ~3u), source_end, end);
        } else {
            for (u32 done = 0u; signed_of(count) > 0 && done != count; ++done) {
                assign_element(target, source);
                target += 12u;
                source += 12u;
            }
            destroy_elements_3(game, target, end, frame.at(2u));
        }
    }
    self->end = self->begin + count * 12u;
}

// insert_element_at(vector, position, value): insert a copy of `value` before `position`. With room left the last
// element is copy-constructed one slot further, the elements [position, finish - 2) slide back, the copy of
// `value` goes into `position` and the temporary is destroyed. Without room, the new capacity is 1 element (an
// empty vector), twice the size, or 0xFFFFFFFC bytes when that overflows; the head and tail are copied around
// the gap (0x08C2B76C), the old range is destroyed (0x08C2B500) and freed, and the control block is updated.
GT_FUNCTION(0x08C2B7F0u, insert_element_at, Void, (Game &game, Ptr<Object_08C2B7F0> vector, Ptr<u32> position, Ptr<Object_08C2B7F0_2> value)) {
    constexpr u32 kNodeSize = 0xCu;
    constexpr u32 kNodeHolder = 8u;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_C, 0xCu);
    Ptr<Object_08C2B7F0_finish> finish = vector->finish;
    if (finish != vector->capacity_end) {
        // Room: the last element is copy-constructed into the free slot, so that [position, finish) can move back.
        if (finish != 0u) {
            Symbol_copy(game, address_of(finish->symbol), finish - kNodeSize);
            finish->f4 = word(game, finish - kNodeSize + 4u);
            Holder_copy_3(game, finish + kNodeHolder, finish - 4u);
        }
        finish = vector->finish + kNodeSize;
        // The temporary copy of `value` at frame + 4 / + 8 / + 0xC.
        vector->finish = finish;
        Symbol_copy(game, frame.at(4u), address_of(value->f0));
        put(game, frame.at(8u), value->f4);
        Holder_copy_3(game, address_of(local_C), value + kNodeHolder);
        finish = vector->finish;
        // count = ((finish - 0x18) - position) / 0x0C (the exact-multiple divide), the elements to slide back.
        const u32 count = static_cast<u32>(signed_of((finish - kNodeSize - kNodeSize) - position) >> 2) * 0xAAAAAAABu;
        if (signed_of(count) > 0) {
            u32 destination = finish - kNodeSize;
            u32 source = finish - kNodeSize - kNodeSize;
            u32 word_from = finish - 0x20u;
            u32 word_to = finish - 0x14u;
            for (s32 done = 0; done < signed_of(count); ++done) {
                destination -= kNodeSize;
                source -= kNodeSize;
                assign_reference_2(game, destination, source);
                put(game, word_to, word(game, word_from));
                if (destination + kNodeHolder != source + kNodeHolder)
                    gt_core_holder_reset(game, destination + kNodeHolder, word(game, source + kNodeHolder));
                word_from -= kNodeSize;
                word_to -= kNodeSize;
            }
        }
        assign_reference_2(game, position, frame.at(4u));
        position[1u] = word(game, frame.at(8u));
        if (position + kNodeHolder != address_of(local_C))
            gt_core_holder_reset(game, position + kNodeHolder, local_C);
        gt_core_holder_destroy(game, &local_C);
        Symbol_release(game, frame.at(4u));
        return;
    }
    // No room: grow.
    const Ptr<u32> begin = vector->begin;
    const u32 count = static_cast<u32>(signed_of(finish - begin) >> 2) * 0xAAAAAAABu;
    if (count == 0x15555555u) {
        throw_length_error(game, text_08CB1CA0);  // the length-error throw: it does not return
        return;
    }
    const u32 capacity = count == 0u ? 1u : count << 1;
    // capacity * 0x0C bytes; the overflow arm keeps libstdc++'s npos-sized request (dead: max_size is checked).
    u32 bytes = (capacity << 4) - (capacity << 2);
    if (count != 0u && (count << 1) < count) bytes = 0xFFFFFFFCu;
    const Ptr<u32> block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C2B7F0_head_end> head_end = copy_construct_elements_2(game, vector->begin, position, pointer_cast<Object_08C2B76C_2>(block));
    if (head_end != 0u) {
        Symbol_copy(game, address_of(head_end->symbol), address_of(value->f0));
        head_end->f4 = value->f4;
        Holder_copy_3(game, head_end + kNodeHolder, value + kNodeHolder);
    }
    const Ptr<Object_08C2B7F0_finish> tail_end = copy_construct_elements_2(game, position, vector->finish, head_end + kNodeSize);
    destroy_elements_3(game, vector->begin, vector->finish, frame.at(0u));
    const Ptr<u32> old_begin = vector->begin;
    if (old_begin != 0u) {
        free_memory(game, old_begin);
    }
    vector->capacity_end = block + bytes;
    vector->finish = tail_end;
    vector->begin = block;
}

// Makes a 0x24-byte node from `record`, links it under `parent` with tree_insert_and_rebalance, counts it in the object's word +0x14 and returns it.
// The flag for tree_insert_and_rebalance is 1, unless `forced` is 0 and `parent` is not the object's +4 link: then it is whether the first word of
// `record` is below the word of `parent` + 0x10. The record is only copied when the block + 0x10 is not null.
GT_FUNCTION(0x08C2BB8Cu, insert_record_node, Word, (Game &game, Ptr<Object_08C2B064> object, u32 forced, Ptr<Object_08B5F174> parent, Ptr<Object_08C2BB8C_3> record)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08B5F174> header = address_of(object->tree_header);
    u32 flag = 1u;
    if (forced == 0u && parent != header) {
        flag = record->key < parent->entry.f0 ? 1u : 0u;
    }
    const Ptr<Object_08C2BB8C_result> node = allocate_memory(game, 0x24u, 0x4u);
    const Ptr<u32> contents = address_of(node->contents);
    if (contents != 0u) {
        Symbol_copy(game, contents, address_of(record->key));
        const u32 second_word = record->f4;
        const u32 third_word = record->f8;
        node->f14 = second_word;
        node->f18 = third_word;
        String_copy(game, node + 0x1Cu, record + 0xCu);
        put(game, node + 0x20u, word(game, record + 0x10u));
    }
    tree_insert_and_rebalance(game, flag, pointer_cast<Object_08B5F2B8_1>(node), pointer_cast<Object_08B5F2B8_1>(parent), header);
    const u32 count = object->tree_header.entry.f0 + 1u;
    object->tree_header.entry.f0 = count;
    return node;
}

GT_FUNCTION(0x08C2BF24u, func_08C2BF24, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

// copy_words_skipping_null_destination_2(first, last, dest) -> dest after the copy: *dest++ = *first++ for each word of [first, last), a null dest only advancing.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a non-empty range (the whole copy loop, a null dest
// included).
GT_FUNCTION(0x08C2BF34u, copy_words_skipping_null_destination_2, Void, (Game &game, Ptr<u32> source, u32 last, Ptr<u32> destination)) {
    if (source != last) {
        do {
            if (destination != 0u) *destination = *source;
            ++source;
            ++destination;
        } while (last != source);
    }
}

GT_FUNCTION(0x08C2BF60u, func_08C2BF60, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x4u;
}

} // namespace gt::game
