// Functions that share the helpers of this file.
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 slot, u32 empty, u32 release, u32 frame_base) {
    const u32 text = word(game, slot);
    const u32 rep = text - 0xCu;
    if (rep == empty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    call_address(game, release, {rep, frame_base});
}

u32 checked(Game &game, u32 object, u32 message) {
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

u32 pool_release(Game &game, u32 bp) {
    constexpr u32 state = &g_pool_state;
    u32 at = word(game, state + 0x14u);
    for (;;) {
        const bool below = at < bp;
        const u32 next = word(game, at);
        if (below && bp < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || bp < next) break;
        at = next;
    }
    put(game, state + 0x20u, word(game, state + 0x20u) - word(game, bp + 4u));
    const u32 size = word(game, bp + 4u);
    const u32 after = word(game, at);
    u32 result = bp + (size << 3);
    if (result != after) {
        put(game, bp, after);
    } else {
        result = size + word(game, after + 4u);
        put(game, bp + 4u, result);
        put(game, bp, word(game, after));
    }
    const u32 at_size = word(game, at + 4u);
    result = (at_size << 3) + at;
    if (bp != result) {
        put(game, at, bp);
    } else {
        result = at_size + word(game, bp + 4u);
        put(game, at + 4u, result);
        put(game, at, word(game, bp));
    }
    put(game, state + 0x14u, at);
    return result;
}

void pool_setup(Game &game) {
    constexpr u32 state = &g_pool_state;
    constexpr u32 guard = &g_pool_state_is_ready;
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, state + 0x18u, 0x1001u);
    put(game, state, 0u);
    put(game, state + 4u, 0u);
    put(game, state + 8u, 0u);
    put(game, state + 0x14u, &g_pool_list_sentinel);
    put(game, state + 0x1Cu, 0u);
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    put(game, state + 0xCu, &g_pool_list_sentinel);
    put(game, state + 0x10u, 0u);
    cxa_guard_release(game, guard);
    libc_atexit(game, 0x088B8234u);
}

u32 return_to_class(Game &game, u32 key, u32 item, u32 key_slot) {
    u32 result = 0u;
    const u32 context = get_size_class_pools(game); result = context;
    put(game, key_slot, key);
    u32 record = word(game, context + 0x34u);
    if (record == 0u || word(game, record + 0x10u) != key) {
        const u32 found = find_upper_bound(game, word(game, context + 0x24u), word(game, context + 0x28u), key_slot, 0x08BB1B40u); result = found;
        record = word(game, found);
        put(game, context + 0x34u, record);
    }
    if (item != 0u) {
        const u32 head = word(game, record + 0xCu);
        put(game, record + 0x1Cu, word(game, record + 0x1Cu) - 1u);
        put(game, item, head);
        put(game, record + 0xCu, item);
    }
    return result;
}

} // namespace

// MGadgetCondition_setUnit(a0, a1, count, record): nothing when count < 3. Otherwise mGadgetCondition_holder_from(temp1) gives an object (checked
// against 0x08C9C948) whose func_08844634 result is kept; record->+4's virtual slot 0x3C goes to a byte at frame +0x18 while
// hArray_holder_from(temp1, record + 8) builds a value object; its +0x14 table gives three floats (virtual slot 0x54 of entries
// 0..2, each checked) to frame +0xC / +0x10 / +0x14; hArray_holder_from(temp2, record + 0xC) and the same four slot-0x54 floats
// of temp2's table go to frame +0x1C..+0x28; set_element_at(kept, record->+0's slot 0x3C, frame + 0xC) takes them. Both
// value objects are destroyed.
GT_FUNCTION(0x08844924u, MGadgetCondition_setUnit, Void, (Game &game, u32, u32 a1, u32 count, Ptr<Object_08844924_3> record)) {
    GT_FRAME(0x60u);
    if (signed_of(count) < 3) return;
    const u32 first = frame.at(0u);
    GT_LOCAL(u32, second, 4u);
    GT_LOCAL(u32, third, 8u);
    const u32 floats = frame.at(0xCu);
    mGadgetCondition_holder_from(game, first, a1);
    const Ptr<Object_08893D4C> kept = func_08844634(game, checked(game, word(game, first), text_08C9C948));
    gt_core_holder_destroy(game, first);
    const u32 source = record->source;
    for (u32 offset = 0xCu; offset < 0x2Cu; offset += 4u) put(game, frame.at(offset), 0u);
    const u32 source_object = checked(game, source, text_08C9C908);
    const u32 answer_2 = call_virtual(game, source_object, 0x3Cu, {source_object}).v0;
    put8(game, frame.at(0x18u), answer_2);
    hArray_holder_from(game, &second, address_of(record->f8));
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = checked(game, word(game, word(game, second + 0x14u) + index * 4u), text_08C9C908);
        const float answer_3 = call_virtual(game, entry, 0x54u, {entry}).f0;
        put_float(game, floats + index * 4u, answer_3);
    }
    hArray_holder_from(game, &third, address_of(record->fC));
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        const u32 entry = checked(game, word(game, word(game, third + 0x14u) + offset), text_08C9C908);
        const float answer_4 = call_virtual(game, entry, 0x54u, {entry}).f0;
        put_float(game, floats + offset + 0x10u, answer_4);
    }
    const u32 selector = checked(game, record->selector, text_08C9C908);
    const u32 slot = call_virtual(game, selector, 0x3Cu, {selector}).v0;
    set_element_at(game, kept, slot, floats);
    gt_core_holder_destroy(game, &third);
    gt_core_holder_destroy(game, &second);
}

// mGameCondition_achieve_condition(target, a, flag, b): the flag selects the shape. Zero: the object mGameCondition_holder_from yields (checked against
// 0x08C9CA90) goes through func_08845798 and func_08894140; ArrayObject_make(temp, 2) gives a record r whose first word is
// kept; adhoc_new_integer_object builds a value object from r->+0 into the table entry (temp->+0x14)->+0x14 (assigned unless it is
// the frame temporary); when r->+0 is 9 the same is done for a second record (ArrayObject_make(temp2, 1) with r->+4) and
// the entry (temp->+0x14)->+0x14 + 4; the result of the first record's temporary is assigned to target and all are
// destroyed. Non-zero: hArray_holder_from(temp2, b), mGameCondition_holder_from / func_08845798 / func_0889414C give a destination d; the
// table of temp2 (+0x14, entry 0, checked against 0x08C9CA54) virtual slot 0x3C gives d->+0 and, when the
// +0x14 table's word +4 is set and that value is 9, entry 0 of a second hArray_holder_from(temp, table + 4) gives d->+4.
GT_FUNCTION(0x08845CB0u, mGameCondition_achieve_condition, Word, (Game &game, u32 target, u32 a, u32 flag, Ptr<Object_0881E0AC_3> b)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, temp14, 0x14u);
    GT_LOCAL(u32, temp10, 0x10u);
    if (flag == 0u) {
        GT_LOCAL(u32, temp0C, 0xCu);
        mGameCondition_holder_from(game, &temp0C, a);
        const Ptr<Object_08845798> checked_object = checked(game, temp0C, text_08C9CA90);
        Ptr<Object_08894140> current = func_08845798(game, checked_object);
        gt_core_holder_destroy(game, &temp0C);
        const Ptr<Object_08894140_result> record = func_08894140(game, current);
        ArrayObject_make(game, &temp14, 2u);
        const u32 entry = word(game, temp14 + 0x14u);
        GT_LOCAL(u32, temp08, 8u);
        adhoc_new_integer_object(game, address_of(temp08), record->f0);
        if (entry != address_of(temp08)) gt_core_holder_reset(game, entry, temp08);
        gt_core_holder_destroy(game, &temp08);
        if (record->f0 == 9u) {
            ArrayObject_make(game, &temp10, 1u);
            const u32 second = word(game, temp10 + 0x14u);
            GT_LOCAL(u32, temp04, 4u);
            adhoc_new_integer_object(game, address_of(temp04), record->f4);
            if (second != address_of(temp04)) gt_core_holder_reset(game, second, temp04);
            gt_core_holder_destroy(game, &temp04);
            const u32 slot = word(game, temp14 + 0x14u) + 4u;
            if (slot != address_of(temp10)) gt_core_holder_reset(game, slot, temp10);
            gt_core_holder_destroy(game, &temp10);
        }
        {
            if (target != address_of(temp14)) gt_core_holder_reset(game, target, temp14);
            return gt_core_holder_destroy(game, &temp14);
        }
    }
    hArray_holder_from(game, &temp10, b);
    GT_LOCAL(u32, temp00, 0u);
    mGameCondition_holder_from(game, &temp00, a);
    const Ptr<Object_08845798> checked_object = checked(game, temp00, text_08C9CA90);
    const u32 found = func_08845798(game, checked_object);
    gt_core_holder_destroy(game, &temp00);
    const Ptr<Object_08845CB0_destination> destination = func_0889414C(game, found);
    const u32 head = checked(game, word(game, word(game, temp10 + 0x14u)), text_08C9CA54);
    const u32 kind = call_virtual(game, head, 0x3Cu, {head}).v0;
    destination->kind = kind;
    const Ptr<Object_08845CB0_table> table = word(game, temp10 + 0x14u);
    if (table->f4.f0 != 0u && kind == 9u) {
        hArray_holder_from(game, &temp14, address_of(table->f4));
        const u32 second = checked(game, word(game, word(game, temp14 + 0x14u)), text_08C9CA54);
        const u32 value = call_virtual(game, second, 0x3Cu, {second}).v0;
        destination->f4 = value;
        gt_core_holder_destroy(game, &temp14);
    }
    return gt_core_holder_destroy(game, &temp10);
}

// concatenate_or_append(self, list, a2, holder): holder->+0's virtual slot 0x78 decides (objects checked against 0x08CB2328).
// Non-zero: n = self's slot 0x7C and m = holder->+0's slot 0x7C; ArrayObject_make(temp, n + m) sizes the list value (assigned to
// `list`, temp destroyed); for each i < n the list->+0 object's slot 0x88(obj, i, temp') runs with temp' built by
// self's slot 0x84(temp', self, i), temp' destroyed; then for each i < m (when m was non-zero) the same with the holder
// object building (slot 0x84(temp', holder obj, i)) and the list object's slot 0x88(obj, n + i, temp'). Zero: n =
// self's slot 0x7C, ArrayObject_make(temp, n + 1) sizes the list, the first loop runs over n, and the list object's slot
// 0x88(obj, n, holder) ends it.
GT_FUNCTION(0x08A993B4u, concatenate_or_append, Word, (Game &game, u32 self, Ptr<Object_08A993B4_1> list, u32, Ptr<Object_08A993B4_3> holder)) {
    constexpr u32 message = text_08CB2328;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_20, 0x20u);
    local_20 = holder;
    u32 object = checked(game, holder->f0, message);
    if (call_virtual(game, object, 0x78u, {object}).v0 != 0u) {
        const u32 own_count = call_virtual(game, self, 0x7Cu, {self}).v0;
        object = checked(game, word(game, local_20), message);
        const u32 other_count = call_virtual(game, object, 0x7Cu, {object}).v0;
        const u32 temp = frame.at(0x10u);
        ArrayObject_make(game, temp, own_count + other_count);
        if (list != temp) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(list), word(game, temp));
        u32 result = gt_core_holder_destroy(game, temp);
        GT_LOCAL(u32, scratch, 0xCu);
        if (own_count != 0u) {
            u32 index = 0u;
            do {
                const Ptr<Object_08A993B4_target> target = checked(game, list->target, message);
                const u32 store = target->f0->f88;
                call_virtual(game, self, 0x84u, {address_of(scratch), self, index});
                call_address(game, store, {target, index, address_of(scratch)});
                ++index;
                result = gt_core_holder_destroy(game, &scratch);
            } while (own_count != index);
        }
        if (other_count != 0u) {
            GT_LOCAL(u32, built, 8u);
            u32 index = 0u;
            do {
                const Ptr<Object_08A993B4_target_v2> target = checked(game, list->target, message);
                const u32 base = index + own_count;
                const u32 source = word(game, word(game, frame.at(0x20u)));
                const u32 store = target->f0->f88;
                const u32 source_object = checked(game, source, message);
                call_virtual(game, source_object, 0x84u, {address_of(built), source_object, index});
                ++index;
                call_address(game, store, {target, base, address_of(built)});
                result = gt_core_holder_destroy(game, &built);
            } while (other_count != index);
        }
        return result;
    }
    const u32 own_count = call_virtual(game, self, 0x7Cu, {self}).v0;
    const u32 temp = frame.at(4u);
    ArrayObject_make(game, temp, own_count + 1u);
    if (list != temp) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(list), word(game, temp));
    gt_core_holder_destroy(game, temp);
    if (own_count != 0u) {
        GT_LOCAL(u32, scratch, 0u);
        u32 index = 0u;
        do {
            const Ptr<Object_08A993B4_target_v3> target = checked(game, list->target, message);
            const u32 store = target->f0->f88;
            call_virtual(game, self, 0x84u, {address_of(scratch), self, index});
            call_address(game, store, {target, index, address_of(scratch)});
            ++index;
            gt_core_holder_destroy(game, &scratch);
        } while (own_count != index);
    }
    object = checked(game, list->target, message);
    return call_virtual(game, object, 0x88u, {object, own_count, local_20}).v0;
}

// destroy_binary_tree_subtree(tree, node): the recursive teardown of a binary tree's nodes: the right subtree (node->+0xC) first by
// recursion, then the payload node->+0x10 (use count at +0x10 lowered; on zero its chain word +0xC goes back to the size
// class 4 pool, release_node_chain(payload) runs with +0xC cleared, and the payload itself goes to the size class 0x14 pool);
// the node's own block (node - 8) is freed into the pool ring (set up on first use); the left subtree (node->+8) loops.
GT_FUNCTION(0x08BB2CFCu, destroy_binary_tree_subtree, Void, (Game &game, Ptr<Object_08BB2CFC> tree, Ptr<Object_08BB2CFC_1> node)) {
    GT_FRAME(0x40u);
    if (node == 0u) return;
    for (;;) {
        destroy_binary_tree_subtree(game, tree, node->right);
        const Ptr<Object_08BB2CFC_payload> payload = node->payload;
        const Ptr<Object_08BB2CFC_1> left = node->left;
        if (payload != 0u) {
            const u32 count = payload->reference_count - 1u;
            payload->reference_count = count;
            if (count == 0u) {
                const u32 chain = payload->fC;
                return_to_class(game, 4u, chain, frame.at(0u));
                payload->fC = 0u;
                release_node_chain(game, pointer_cast<Object_08BB1FF0>(payload));
                return_to_class(game, 0x14u, payload, frame.at(0u));
            }
        }
        pool_setup(game);
        pool_release(game, node - 8u);
        if (left == 0u) return;
        node = left;
    }
}

// Class_08CD29A8_open_or_define_class(self, holder): value objects a = frame +0x10, b = +0x14 and c = +0x18 are built (Holder_make_empty, func_08A5D438,
// Holder_copy_5(c, 0x08CF6ED8)); the object o = func_08A61624(holder)'s virtual slot 0x10C runs with (o, b, self + 8). When
// is_held_object_alive(b) is zero, a record is made: d = Holder_copy_5(0x08CF6ED8); evaluate_scoped_path_into_output(o, a, self + 0xC); and when
// hClass_take_if_class(d, a) is non-zero, two value objects (+0x20 / +0x24) are built, a string from String_from_text(self->+8->+4)
// is assigned to the first, the string released, hClass_the_class() and call_attribute_method(that, c, 0x08CF6FE0, 2, first) run,
// define_holder_by_name(o, c) and the two objects destroyed. Else (b set) o's virtual slot 0x1C(o, a, temp) runs (o checked
// against 0x08CB028C) and hClass_take_if_class(c, a). Last push_scope_and_run(holder, c->+0) and a, b, c destroyed.
GT_FUNCTION(0x08C23158u, Class_08CD29A8_open_or_define_class, Word, (Game &game, Ptr<Object_08A62518> self, Ptr<Object_08A61584> holder)) {
    GT_FRAME(0x60u);
    GT_LOCAL(Object_08A922DC_1, a, 0x10u);
    GT_LOCAL(u32, b, 0x14u);
    GT_LOCAL(u32, c, 0x18u);
    Holder_make_empty(game, address_of(a));
    func_08A5D438(game, &b);
    Holder_copy_5(game, &c, &g_empty_holder);
    const Ptr<Object_08808D54> object = func_08A61624(game, holder);
    const Ptr<Object_0880FA20_table> inner = object->method_table;
    const u32 answer = word(game, inner + 0x10Cu);
    call_pointer(game, answer, {object, address_of(b), self + 8u});
    if (is_held_object_alive(game, &b) != 0u) {
        const Ptr<Object_08C23158_target> target = checked(game, b, text_08CB028C);
        GT_LOCAL(u32, temporary, 4u);
        const Ptr<Object_08C23158_vtable> vtable = target->method_table;
        const u32 method = vtable->f1C;  // read before the call (its delay slot)
        Holder_make_empty(game, address_of(temporary));
        call_address(game, method, {target, address_of(a), address_of(temporary)});
        gt_core_holder_destroy(game, &temporary);
        hClass_take_if_class(game, address_of(c), &a);
    } else {
        GT_LOCAL(u32, record, 0x1Cu);
        const u32 pair = frame.at(0x20u);
        Holder_copy_5(game, &record, &g_empty_holder);
        evaluate_scoped_path_into_output(game, object, address_of(a), self + 0xCu);
        if (hClass_take_if_class(game, address_of(record), &a) != 0u) {
            Holder_make_empty(game, pair);
            Holder_make_empty(game, pair + 4u);
            GT_LOCAL(Object_08B85EB8, text, 8u);
            GT_LOCAL(u32, copy, 0xCu);
            String_from_text(game, &text, word(game, self->symbol + 4u), frame.at(1u));
            StringObject_make(game, &copy, pointer_cast<u32>(&text));
            const u32 assigned = copy;
            if (pair != address_of(copy)) gt_core_holder_reset(game, pair, assigned);
            gt_core_holder_destroy(game, &copy);
            release_string(game, address_of(text), &g_empty_string_sentinel, 0x08B8542Cu, frame.at(0u));
            if (pair + 4u != address_of(record)) gt_core_holder_reset(game, pair + 4u, record);
            const u32 found = hClass_the_class(game);
            call_attribute_method(game, found, address_of(c), table_08CF6FE0, 2u, pair);
            define_holder_by_name(game, object, pointer_cast<Object_08A7CE50_1>(&c));
            gt_core_holder_destroy(game, pair + 4u);
            gt_core_holder_destroy(game, pair);
        }
        gt_core_holder_destroy(game, &record);
    }
    push_scope_and_run(game, holder, c);
    gt_core_holder_destroy(game, &c);
    gt_core_holder_destroy(game, &b);
    return gt_core_holder_destroy(game, &a.f0);
}

} // namespace gt::game
