// Functions that share the helpers of this file.
#include "gt/globals/08C8E.hpp"
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CAB.hpp"
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC8.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF5.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/0882.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

namespace {

void release_cell(Game &game, u32 data, u32 flag) {
      // the delay slot of the beq
    if (data - 0xCu == &g_empty_string_sentinel) return;
    const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
      // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)String_free_block(game, data - 0xCu);
}

u32 release_counted(Game &game, u32 counted) {
    u32 old = word(game, counted + 4u);
    put(game, counted + 4u, old - 1u);
    if (old != 1u) return 1u;
    call_address(game, word(game, word(game, counted) + 8u), {counted});
    old = word(game, counted + 8u);
    put(game, counted + 8u, old - 1u);
    if (old != 1u) return 1u;
    return call_address(game, word(game, word(game, counted) + 0xCu), {counted}).v0;
}

void number_text_tail(Game &game, const Frame &frame, u32 out, u32 count, u32 list, u32 unit_callee) {
    const u32 buffer = frame.at(0x14u);
    bool with_unit = false;
    if (count != 1u) {
        const u32 target = word(game, list + 4u);
        if (target != 0u) with_unit = call_pointer(game, word(game, word(game, target) + 0x3Cu), {target}).v0 != 0u;
    }
    if (with_unit) {
        const u32 unit = call_address(game, unit_callee, {&g_unit_system}).v0;
        gt_libc_sprintf(game, frame.at(0x54u), text_08CAB28C, buffer, unit);
        const u32 made = frame.at(0xCu);
        const u32 copy = frame.at(0x10u);
        String_from_text(game, made, frame.at(0x54u), frame.at(3u));
        StringObject_make(game, copy, made);
        if (out != copy) (void)gt_core_holder_reset(game, out, word(game, copy));
        gt_core_holder_destroy(game, copy);
        release_cell(game, word(game, made), frame.at(1u));
    } else {
        const u32 made = frame.at(4u);
        const u32 copy = frame.at(8u);
        String_from_text(game, made, buffer, frame.at(2u));
        StringObject_make(game, copy, made);
        if (out != copy) (void)gt_core_holder_reset(game, out, word(game, copy));
        gt_core_holder_destroy(game, copy);
        release_cell(game, word(game, made), frame.at(0u));
    }
}

s32 compare_keys(Game &game, u32 first, u32 second) {
    const u32 first_length = word(game, first - 0xCu);
    const u32 second_length = word(game, second - 0xCu);
    const u32 shorter = first_length < second_length ? first_length : second_length;
    const u32 answer = gt_libc_memcmp(game, first, second, shorter);
    return signed_of(answer != 0u ? answer : first_length - second_length);
}

// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `result = compare_keys(rt, ctx, word(rt, rightmost + 0x10u), key) < 0 ? insert(0u, rightmost) : search();`; `if (compare_keys(rt, ctx, key, word(rt, hint + 0x10u)) < 0) {`; `if (compare_keys(rt, ctx, word(rt, previous + 0x10u), key) >= 0) result = search();`; `} else if (compare_keys(rt, ctx, word(rt, hint + 0x10u), key) >= 0) {`; `} else if (word(rt, tree + 0x10u) == hint) {`; `} else {`; `if (compare_keys(rt, ctx, key, word(rt, next + 0x10u)) >= 0) result = search();`; `else if (word(rt, hint + 0xCu) != 0u) result = insert(next, next);`; `else result = insert(0u, hint);`
u32 hinted_insert(Game &game, u32 tree, u32 hint, u32 value, u32 find_position, u32 insert_node) {
    GT_FRAME(0x60u);
    const auto search = [&]() { return call_address(game, find_position, {tree, value}).v0; };
    const auto insert = [&](u32 left, u32 parent) { return call_address(game, insert_node, {tree, left, parent, value}).v0; };
    u32 result;
    if (hint == tree + 4u) {
        if (word(game, tree + 0x14u) == 0u) {
            result = search();
        } else {
            const u32 rightmost = word(game, tree + 0x10u);
            const u32 key = word(game, value);
            result = compare_keys(game, word(game, rightmost + 0x10u), key) < 0 ? insert(0u, rightmost) : search();
        }
    } else {
        const u32 key = word(game, value);
        if (compare_keys(game, key, word(game, hint + 0x10u)) < 0) {
            if (hint == word(game, tree + 0xCu)) {
                result = insert(hint, hint);
            } else {
                const u32 previous = get_previous_tree_node(game, hint);
                if (compare_keys(game, word(game, previous + 0x10u), key) >= 0) result = search();
                else if (word(game, previous + 0xCu) != 0u) result = insert(hint, hint);
                else result = insert(0u, previous);
            }
        } else if (compare_keys(game, word(game, hint + 0x10u), key) >= 0) {
            result = hint;
        } else if (word(game, tree + 0x10u) == hint) {
            result = insert(0u, hint);
        } else {
            const u32 next = tree_increment(game, hint);
            if (compare_keys(game, key, word(game, next + 0x10u)) >= 0) result = search();
            else if (word(game, hint + 0xCu) != 0u) result = insert(next, next);
            else result = insert(0u, hint);
        }
    }
    return result;
}

} // namespace

// MCalendar_putGarageEvent(a0, a1, count, list): nothing happens (v0 = 1, the slti's answer) when count < 3 (signed). Otherwise the holder sp[0x1C] = mCalendar_holder_from(sp + 0x1C, a1) (null: gt_core_null_object_check(D_08C98D6C (0x08C98D6C)) first) gives fp = func_08817A54(it) and is destroyed (gt_core_holder_destroy); the objects list[0..4] (null: gt_core_null_object_check(D_08C98D34 (0x08C98D34)) first) are asked:
// slot 0xC of list[0] fills the string sp + 0x18, v = get_value_or_default(D_08CE2AA4 (0x08CE2AA4), sp[0x18], 0) is kept at sp[0x30] and the string is released (flag sp + 0x12); the 64-bit answer of slot 0x50 of list[1] is (s4, s5) = (v0, v1), slot 0x4C of list[2] is s7 and, unless count is 3, slot 0x4C of list[3] (when non-null) is s6 (else 0). With count >= 5 the slot 0xC of list[4]
// fills sp + 0x14, String_assign(sp + 0x20, sp + 0x14) appends it to the cell sp[0x20] (initially the shared empty cell + 0xC) and sp + 0x14 is released (flag sp + 0x11). append_garage_event(fp, fp[0], sp[0x30], _, s4, s5, s7 & 0xFF, s6) runs with sp[0] = sp + 0x20 as the ninth argument; the cell sp + 0x20 is released (flag sp + 0x10). v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) < 3) return;`; `if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98D6Cu});`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C98D34u});`; `if (count != 3u) {`; `if (object != 0u) extra = call_set(rt, ctx, slot_of(rt, object, 0x4Cu), {object});`; `if (signed_of(count) >= 5) {`
GT_FUNCTION(0x08819170u, MCalendar_putGarageEvent, Void, (Game &game, u32, u32 second, u32 count, Ptr<Object_088183D4_3> list)) {
    Frame frame(game, 0x70u);
      // the slti at 0x08819174 writes v0
    if (signed_of(count) < 3) return;
    const u32 holder = frame.at(0x1Cu);
    mCalendar_holder_from(game, holder, second);
    const u32 source = word(game, frame.at(0x1Cu));
    if (source == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_088183D4> target = func_08817A54(game, source);
    gt_core_holder_destroy(game, holder);  // fp = target is the delay slot's
    const auto checked = [&](u32 index) {
        const u32 object = list->object_ids[index];
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    u32 object = checked(0u);
    call_address(game, Ptr<Object_08819170_object>(object)->f0->fC, {frame.at(0x18u), object});
    const u32 named = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_mcalendar_garage_event_map), word(game, frame.at(0x18u)), 0u);
    put(game, frame.at(0x30u), named);
    release_cell(game, word(game, frame.at(0x18u)), frame.at(0x12u));
    object = checked(1u);
    const GuestResult pair = call_pointer(game, Ptr<Object_08819170_object_v2>(object)->f0->f50, {object});
    const u32 low = pair.v0;
    const Ptr<Object_088183D4_3> high = pair.v1;
    object = checked(2u);
    const u32 flags = call_pointer(game, Ptr<Object_08819170_object_v3>(object)->f0->f4C, {object}).v0;
    u32 extra = 0u;  // s6
    if (count != 3u) {
        object = list->fC;
        if (object != 0u) extra = call_pointer(game, Ptr<Object_08819170_object_v3>(object)->f0->f4C, {object}).v0;
    }
    const u32 cell = frame.at(0x20u);
    put(game, cell, &g_empty_string_table);
    if (signed_of(count) >= 5) {
        object = list->f10;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 text = frame.at(0x14u);
        call_address(game, Ptr<Object_08819170_object_v3>(object)->f0->fC, {text, object});
        String_assign(game, cell, text);
        release_cell(game, word(game, text), frame.at(0x11u));
    }
    put(game, frame.at(0u), cell);  // the delay slot of the jal
    append_garage_event(game, target, target->f0, word(game, frame.at(0x30u)), list, low, high, flags & 0xFFu, extra);
    release_cell(game, word(game, cell), frame.at(0x10u));
}

// submit_accepted_items_2(this, fp, a, b): nothing happens (v0 as it was) when a or b is null. n = the virtual slot 0x24 of this answers a count (nothing when <= 0); for each index i below n: the slot 0x28 of this (sp + 8, this, i) fills the counted pair {sp[8] object, sp[0xC] counted block}; with a non-null object o, c = the slot 0x18 of a (a, i) must answer true for its slots 0xC and 0x10 and the slot 0x1C of a (a, i)
// give r (zero: the pair is just released); then q = the slot 0x64 of b (b) and the slot 0x10 of o runs with (o, fp, r, b, i == q); the global object D_08CFFAAC's word (0x08CFFAACu) g gets its slot 0x1C with (g, sp) where {sp[0], sp[4]} is a copy of the pair (the counted block's strong count is incremented first and the copy is released afterwards). The pair's counted block sp[0xC] is released at the end of every round (release_counted).
// v0 = the last value the asm leaves (the release_counted note).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (first == 0u || second == 0u) return;`; `if (signed_of(count) <= 0) return;`; `if (word(rt, pair) != 0u) {`; `if (ready) ready = call_set(rt, ctx, slot_of(rt, item, 0x10u), {item}) != 0u;`; `if (ready) {`; `if (answer != 0u) {`; `if (pair_block != 0u) {`; `if (kept != 0u) release_counted(rt, ctx, kept);`; `if (block != 0u) release_counted(rt, ctx, block);`
GT_FUNCTION(0x08888988u, submit_accepted_items_2, Void, (Game &game, Ptr<Object_08888988> self, u32 fp, Ptr<Object_08888988_2> first, Ptr<Object_08888988_3> second)) {
    GT_FRAME(0x40u);
    if (first == 0u || second == 0u) return;
    const u32 count = call_pointer(game, self->method_table->f24, {self}).v0;
    if (signed_of(count) <= 0) return;
    const u32 pair = frame.at(8u);
    GT_LOCAL(u32[2], copy, 0u);
    for (u32 index = 0u; index != count; ++index) {
        call_slot(game, self, 0x28u, {pair, self, index});
        Ptr<Object_08888988_block> block = word(game, pair + 4u);
        if (word(game, pair) != 0u) {
            const Ptr<Object_08888988_item> item = call_pointer(game, first->method_table->f18, {first, index}).v0;
            bool ready = call_pointer(game, item->method_table->fC, {item}).v0 != 0u;
            if (ready) ready = call_pointer(game, item->method_table->f10, {item}).v0 != 0u;
            if (ready) {
                const u32 answer = call_pointer(game, first->method_table->f1C, {first, index}).v0;
                if (answer != 0u) {
                    const u32 chosen = call_pointer(game, second->method_table->f64, {second}).v0;
                    const Ptr<Object_08888988_object> object = word(game, pair);
                    const u32 same = (index == chosen) ? 1u : 0u;
                    call_address(game, object->method_table->f10, {object, fp, answer, second, same});
                    const Ptr<Object_08888988_global> global = g_global_manager;
                    const u32 entry = global->method_table->f1C;
                    const u32 pair_object = word(game, pair);
                    const Ptr<Object_08888988_pair_block> pair_block = word(game, pair + 4u);
                    copy[0] = pair_object;
                    copy[1] = pair_block;
                    if (pair_block != 0u) {
                        pair_block->reference_count += 1u;
                    }
                    call_address(game, entry, {global, address_of(copy[0])});
                    const Ptr<Object_08888988_block> kept = copy[1];
                    if (kept != 0u) release_counted(game, kept);
                }
            }
            block = word(game, pair + 4u);
        } else {
              // 08888A0C/10: v0 is the pair's object word just tested (the drift route takes this path)
        }
        if (block != 0u) release_counted(game, block);
    }
}

// Class_08CC5890_construct(this, count): a vector of counted pointers, this = {begin, end, capacity, +0x18 byte 0, +0x19 byte 1}: filled by insert_shared_values_2(this, 0, count, sp + 8) with the null pointer {sp[8], sp[0xC]} = {0, 0} (the counted block of the value, sp[0xC], is released once afterwards), then every element i (offset i * 8) gets a new object: block = operator_new(0x18), reset_to_default_settings(block),
// c = operator_new(0x10) = {D_08CC5890 (0x08CC5890), 1, 1, block}, ignore_variadic_arguments(sp + 4, block, block) (sp[0] = block, sp[4] = c), the pair {sp[0], sp[4]} is swapped with the element's {[0], [4]} and the old counted block (now sp[4]) is released. After each element the NEW object's first word (element[0][0]) is set to s7, the previous element's object (0 for the first);
// afterwards this[0x14], this[0xC] and this[0x10] = s7 = the last element's object (0 when count <= 0). v0 = the last element's address in the loop case, otherwise the register the asm leaves (see release_counted).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (value != 0u) release_counted(rt, ctx, value);`; `if (signed_of(count) > 0) {`; `if (old_control != 0u) release_counted(rt, ctx, old_control);`; `if (index == count) break;`; `offset += 8u;`
GT_FUNCTION(0x089170E0u, Class_08CC5890_construct, Void, (Game &game, Ptr<Object_08916A3C> self, u32 count)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    self->status_flags = 1u;
      // the stored byte's register: insert_shared_values_2 with a count of 0 hands it back as its v0
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->f18 = 0u;
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);  // the delay slot of the jal
    insert_shared_values_2(game, self, 0u, count, frame.at(8u));
    const Ptr<Object_08888988_block> value = word(game, frame.at(0xCu));
    if (value != 0u) release_counted(game, value);
    Ptr<Object_08916AC0> last = 0u;  // s7
    if (signed_of(count) > 0) {
        u32 offset = 0u;
        for (u32 index = 0u;;) {
            const Ptr<Object_089170E0_element> element = self->f0 + offset;
            const Ptr<Object_08916A50> block = static_cast<u32>(operator_new(game, 0x18u));
            reset_to_default_settings(game, block);
            local_0 = block;  // the delay slot of the next jal
            const Ptr<Object_08BDBF9C> control = static_cast<u32>(operator_new(game, 0x10u));
            control->method_table = methods_08CC5890;
            control->f4 = 1u;
            control->held_object = block;
            control->f8 = 1u;
            local_4 = control;  // the delay slot of the jal
            ignore_variadic_arguments(game, address_of(local_4), block, block);
            const u32 old_first = element->f0;
            const u32 new_first = local_0;
            local_0 = old_first;
            element->f0 = new_first;
            const u32 new_second = local_4;
            local_4 = element->f4;
            element->f4 = new_second;
            const Ptr<Object_08888988_block> old_control = local_4;
            if (old_control != 0u) release_counted(game, old_control);
            ++index;
            put(game, word(game, self->f0 + offset), last);
            const Ptr<Object_089170E0_after> after = self->f0 + offset;
            last = after->last;  // the delay slot of the bne
            if (index == count) break;
            offset += 8u;
        }
    }
    self->f14 = last;
    self->fC = last;
    self->f10 = last;
}

// Class_08CCD9A8_parse_child_items(this, object): func_089B8BA0(this[0xC]); with this[8] negative a string holder at sp + 4 is made (func_089BAC14), the record at sp + 8 ({0x08CCED90, sp[0xC] = D_08D74FD0 + 0xC (the shared empty cell), sp[0x10] = -1, sp[0x14] = sp + 4}) goes to Class_08CCED90_parse_named_item_from_stream(sp + 8, object) and insert_child_before(this[0xC], sp[4], s2) with s2 = this[0xC][0xC]
// (read before the first call), the cell sp[0xC] is released (release_cell, flag sp + 1) and the holder at sp + 4 destroyed. With this[8] non-negative the same record is built per round (sp[0xC] = D_08D74FD0 + 0xC) and the virtual slot 8 of `object` runs with (object, sp + 8); the cell is released (flag sp), then, until object[0x34] is 0x103, a non-empty sp[4]
// gives insert_child_before(this[0xC], sp[4], s2) and the holder is destroyed, the next round starting at func_089BAC14; when it is 0x103 the holder is destroyed and push_back_character(object, 0x7D) ends it. v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(word(rt, self + 8u)) < 0) {`; `if (pending != 0u) (void)call_set(rt, ctx, 0x089B8C6Cu, {word(rt, self + 0xCu), pending, s2});`
GT_FUNCTION(0x089B90B4u, Class_08CCD9A8_parse_child_items, Void, (Game &game, Ptr<Object_089B90B4> self, Ptr<Object_08970758_1> object)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, holder, 4u);
    const u32 record = frame.at(8u);
    func_089B8BA0(game, pointer_cast<Object_089B8804>(self->fC));  // the delay slot loads a0 = this[0xC]
    if (signed_of(self->f8) < 0) {
        const Ptr<Object_08808D54> s2 = self->fC->fC;  // the delay slot of the jal
        func_089BAC14(game, address_of(holder));
        put(game, frame.at(0xCu), &g_empty_string_table);
        put(game, frame.at(0x10u), 0xFFFFFFFFu);
        put(game, record, methods_08CCED90);
        put(game, frame.at(0x14u), address_of(holder));  // the delay slot of the jal
        Class_08CCED90_parse_named_item_from_stream(game, record, object);
        insert_child_before(game, pointer_cast<Object_089B8804>(self->fC), holder, s2);
        put(game, record, methods_08CCD990);
        release_cell(game, word(game, frame.at(0xCu)), frame.at(1u));
        gt_core_holder_destroy(game, &holder);
        return;
    }
    const Ptr<Object_08808D54> s2 = self->fC->fC;  // the delay slot of the bgezl (taken)
    for (;;) {
        func_089BAC14(game, address_of(holder));
        put(game, frame.at(0xCu), &g_empty_string_table);
        put(game, frame.at(0x10u), 0xFFFFFFFFu);
        put(game, record, methods_08CCED90);
        put(game, frame.at(0x14u), address_of(holder));
        call_slot(game, object, 8u, {object, record});
        const u32 data = word(game, frame.at(0xCu));
        put(game, record, methods_08CCD990);  // the delay slot of the beq: runs on both paths
        release_cell(game, data, frame.at(0u));
        if (object->token == 0x103u) break;
        const Ptr<Object_08808D54> pending = holder;
        if (pending != 0u) (void)insert_child_before(game, pointer_cast<Object_089B8804>(self->fC), pending, s2);
        gt_core_holder_destroy(game, &holder);
    }
    gt_core_holder_destroy(game, &holder);
    push_back_character(game, object, 0x7Du);
}

// mListBox_key_pressed(this, item, packet): the result of mWidget_key_pressed(this, item, packet) is returned when it is non-zero. Otherwise with k = packet[0x28] and "known" = is_previous_item_key(this, k) || is_next_item_key(this, k): when known and packet[0x3C] is 0, this[0x1A8] = this[0x198]; the step s2 = this[0x12C] when |this[0x198] - this[0x1A8]| < 10 (signed) and this[0x130] otherwise;
// gt_libc_page_heap_heap_lock(D_08CF5134) (0x08CF5134) takes the lock, then s0 = step_back_entries_2(this, s2) when is_previous_item_key(this, k) is non-zero, otherwise advance_current_index_2(this, s2) when is_next_item_key(this, k) is non-zero (0 when neither), and gt_libc_page_heap_heap_unlock(D_08CF5134) releases it. With s0 == 0: s0 = 0 and this[0x1A8] = this[0x198].
// With s0 != 0: fire_item_activation_events(this, item), this[0x1C0] = 1, a string sp[8] = String_copy(sp + 8, this + 0x150), and when it is empty (the length word at data - 0xC) resolve_cached_live_target(this) = o (non-zero: String_assign(sp + 8, o + 0x128) appends); a non-empty one is handed to get_shared_instance(sp + 4) = h (null: gt_core_null_object_check(D_08CA6A5C) first) and func_08A34DA8(h, sp[8]), then gt_core_holder_destroy(sp + 4);
// the string is released (release_cell, flag sp) and s0 = 1. Last, known (the two calls again, k) with packet[0x3C] non-zero gives s0 = 1; v0 = s0 on every path.
// The delay slots: v1 = this[0x198] before the max in every path; s2 and the lock calls follow the compare.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (result != 0u) {`; `if (!known) known = call_set(rt, ctx, 0x089CC960u, {self, key}) != 0u;`; `if (known && byte_u(rt, packet + 0x3Cu) == 0u) put(rt, self + 0x1A8u, word(rt, self + 0x198u));`; `const u32 step = std::max(distance, signed_of(0u - static_cast<u32>(distance))) < 10 ? ...`; `if (call_set(rt, ctx, 0x089CD228u, {self, key}) != 0u) {`; `if (word(rt, word(rt, text) - 0xCu) == 0u) {`; `if (source != 0u) (void)call_set(rt, ctx, 0x08B855E0u, {text, source + 0x128u});`; `if (word(rt, word(rt, text) - 0xCu) != 0u) {`; `if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6A5Cu});`; `if (!again) again = call_set(rt, ctx, 0x089CC960u, {self, key}) != 0u;`; `if (again && byte_u(rt, packet + 0x3Cu) != 0u) result = 1u;`
GT_FUNCTION(0x089D2C68u, mListBox_key_pressed, Word, (Game &game, Ptr<Object_0896E9F4_1> self, u32 item, Ptr<Object_089D2C68_2> packet)) {
    GT_FRAME(0x30u);
    u32 result = mWidget_key_pressed(game, pointer_cast<mWidget>(self), item, packet);
    if (result != 0u) {
        return result;
    }
    const u32 key = packet->key;
    const u32 lock = &g_m_list_box_selection_mutex;
    bool known = is_previous_item_key(game, self, key) != 0u;
    if (!known) known = is_next_item_key(game, self, key) != 0u;
    if (known && packet->f3C == 0u) self->style.fB8 = self->style.fA8;
    const s32 distance = signed_of(self->style.fA8 - self->style.fB8);
    const u32 step = std::max(distance, signed_of(0u - static_cast<u32>(distance))) < 10 ? word(game, self + 0x12Cu) : u32(self->style.f40);
    gt_libc_page_heap_heap_lock(game, lock);
    if (is_previous_item_key(game, self, key) != 0u) {
        result = step_back_entries_2(game, self, step);
    } else if (is_next_item_key(game, self, key) != 0u) {
        result = advance_current_index_2(game, self, step);
    } else {
        result = 0u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    if (result == 0u) {
        self->style.fB8 = self->style.fA8;
    } else {
        fire_item_activation_events(game, self, item);
        self->style.fCC.end = 1u;
        GT_LOCAL(u32, text, 8u);
        String_copy(game, pointer_cast<Object_08B88F44>(&text), self + 0x150u);
        if (word(game, text - 0xCu) == 0u) {
            const Ptr<Object_089D2C68_source> source = resolve_cached_live_target(game, pointer_cast<Object_089BD4DC>(self));
            if (source != 0u) (void)String_assign(game, &text, address_of(source->text));
        }
        if (word(game, text - 0xCu) != 0u) {
            GT_LOCAL(u32, holder, 4u);
            get_shared_instance(game, address_of(holder));
            const Ptr<Object_08A34DA8> target = holder;
            if (target == 0u) (void)gt_core_null_object_check(game);
            func_08A34DA8(game, target, text);
            gt_core_holder_destroy(game, &holder);
        }
        release_cell(game, text, frame.at(0u));
        result = 1u;
    }
    bool again = is_previous_item_key(game, self, key) != 0u;
    if (!again) again = is_next_item_key(game, self, key) != 0u;
    if (again && packet->f3C != 0u) result = 1u;
    return result;
}

// mFrameImageFace_destroy_and_free(this): a destructor. this[0] = D_08CC8288 (0x08CC8288), this[0x38] = D_08CC84C4 (0x08CC84C4); gt_core_holder_destroy on the members this + 0x268, 0x264, 0x260, 0x25C, 0x258, 0x254, 0x250, 0x24C (in that order); the string cells this[0x248], [0x244], [0x240], [0x23C], [0x238], [0x234], [0x230], [0x22C] are released (release_cell, the flag
// operand sp + 7, 6, 5, 4, 3, 2, 1, 0 in that order); mImageFace_destroy_2(this) and free_memory(this, 0x280, 4) free the object (its v0 is the result).
GT_FUNCTION(0x089F4140u, mFrameImageFace_destroy_and_free, Void, (Game &game, Ptr<Object_089E1C90> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_089F177C_table>(methods_of_mFrameImageFace);
    self->secondary_method_table = methods_08CC84C4;
    for (u32 offset = 0x268u; offset >= 0x24Cu; offset -= 4u) (void)gt_core_holder_destroy(game, self + offset);
    for (u32 index = 0u; index < 8u; ++index) release_cell(game, word(game, self + 0x248u - 4u * index), frame.at(7u - index));
    mImageFace_destroy_2(game, pointer_cast<mImageFace>(self));
    free_memory(game, self);
}

// mSoundContext_setOutputModeParameter(a0, a1, count, list): nothing happens (v0 is left as it was) when count < 3. Otherwise the two 0x44-byte records at sp + 8 are zeroed, s2 = find_first_handler_answer(D_08CAAC44 (0x08CAAC44)) (0: v0 = 0, done) and forward_query_to_object_2(s2, sp + 8) (0: done); then the list's objects (list[0], [4], [8], [0xC], [0x10], [0x14], each null: gt_core_null_object_check(D_08CAAA48) first) are asked:
// the virtual slot 0x3C of [0], [4], [8] gives the index i, a value p and a value q; the slot 0xC of [0xC] fills the string sp[4] (a0 = sp + 4, a1 = the object), r = get_value_or_default(D_08CF64C4 (0x08CF64C4), sp[4], -1); the slot 0x3C of [0x10] gives s and the slot 0x54 of [0x14] a float f. The record i (sp + 8 + i * 0x44) gets [0] = p + (q << 10), [4] = r, [8] = s, [0x10] = f;
// forward_block_to_held_object(s2, sp + 8) follows and the string sp[4] is released (flag sp); on the early-out paths v0 = 0 (find_first_handler_answer / forward_query_to_object_2 answered 0), after release_cell's skip path v0 = D_08D74FD0 (0x08D74FD0) as the asm leaves it, otherwise the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) < 3) return;`; `if (handle == 0u) return;`; `if (call_set(rt, ctx, 0x08ABC608u, {handle, records}) == 0u) return;`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAAA48u});`
GT_FUNCTION(0x08A233B0u, mSoundContext_setOutputModeParameter, Void, (Game &game, u32, u32, u32 count, Ptr<Object_08A233B0_3> list)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(u32, local_4, 4u);
    if (signed_of(count) < 3) return;
    const u32 records = frame.at(8u);
    for (u32 record = 0u; record != 2u; ++record) {
        put(game, records + record * 0x44u, 0u);
        for (u32 offset = 4u; offset != 0x44u; offset += 4u) put(game, records + record * 0x44u + offset, 0u);
    }
    const u32 handle = find_first_handler_answer(game, text_08CAAC44);
    if (handle == 0u) return;
    if (forward_query_to_object_2(game, handle, records) == 0u) return;
    u32 values[3];
    for (u32 index = 0u; index < 3u; ++index) {
        const Ptr<Object_08A233B0_object> object = list->f0[index];
        if (object == 0u) (void)gt_core_null_object_check(game);
        values[index] = call_pointer(game, object->method_table->f3C, {object}).v0;
    }
    u32 object = list->fC;
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_slot(game, object, 0xCu, {address_of(local_4), object});
    const u32 named = get_value_or_default(game, pointer_cast<Object_08B209C4>(&g_m_sound_context_output_mode_map), local_4, 0xFFFFFFFFu);
    object = list->object_v3;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 third = call_pointer(game, Ptr<Object_08A233B0_object_v3>(object)->f0->f3C, {object}).v0;
    object = list->object_v4;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float scale = call_pointer(game, Ptr<Object_08A233B0_object_v4>(object)->f0->f54, {object}).f0;
    const u32 record = frame.at(8u) + values[0] * 0x44u;
    put_float(game, record + 0x10u, scale);
    put(game, record, values[1] + (values[2] << 10));
    put(game, record + 4u, named);
    put(game, record + 8u, third);
    forward_block_to_held_object(game, handle, records);
    release_cell(game, local_4, frame.at(0u));
}

// MUnit_GetCourseHeightString(out, count, list): nothing happens when count <= 0 (v0 as it was). Otherwise x = the virtual slot 0x54 of list[0] (null: gt_core_null_object_check(D_08CAAFBC (0x08CAAFBC)) first) answers a float and f = UnitSystem_get_course_height_for_display(D_08D6950C (0x08D6950C), f12 = x) (a unit conversion, f0); the number text
// format_decimal_number_32(trunc(f * 10 + 0.5), 0, 1, sp + 0x14, 0x40) (one decimal) goes to number_text_tail with the unit text func_08B48E44. trunc is Allegrex trunc.w.s (the recompiler's fpu_float_to_word_ct<1>), the multiply the PSP's (inf * 0 gives 0x7FC00000).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) <= 0) return;`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAAFBCu});`
GT_FUNCTION(0x08A26744u, MUnit_GetCourseHeightString, Void, (Game &game, u32 out, u32 count, Ptr<Object_08A26744_2> list)) {
    Frame frame(game, 0x100u);
    if (signed_of(count) <= 0) return;
    const Ptr<Object_08A26744_object> object = list->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float x = call_pointer(game, object->method_table->f54, {object}).f0;
    const float converted = UnitSystem_get_course_height_for_display(game, &g_unit_system, x);
    const float scaled = hot::psp_mul(converted, 10.0f) + 0.5f;
    format_decimal_number_32(game, truncated_word(scaled), 0u, 1u, frame.at(0x14u), 0x40u);
    number_text_tail(game, frame, out, count, list, 0x08B48E44u);
}

// MUnit_GetCourseLengthString(out, count, list): the same with a second scale: x as above, and when the word at D_08D6950C is 1 the number text is format_decimal_number_32(trunc((float)UnitSystem_get_course_length_for_display(D_08D6950C, trunc(x), 0) * 0.1f + 0.5f), 0, 2, sp + 0x14, 0x40) (two decimals), otherwise format_decimal_number_32(trunc(x * 10 + 0.5), 0, 1, sp + 0x14, 0x40);
// the tail is number_text_tail with the unit text func_08B48E78. (The recompiled 0.1f constant is 0x3DCCCCCD.)
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) <= 0) return;`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAAFBCu});`; `if (word(rt, 0x08D6950Cu) == 1u) {`; `} else {`
GT_FUNCTION(0x08A26940u, MUnit_GetCourseLengthString, Void, (Game &game, u32 out, u32 count, Ptr<Object_08A26940_2> list)) {
    Frame frame(game, 0x100u);
    if (signed_of(count) <= 0) return;
    const Ptr<Object_08A26940_object> object = list->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const float x = call_pointer(game, object->method_table->f54, {object}).f0;
    if (g_unit_system->state == 1u) {
        const u32 whole = truncated_word(x);
        const u32 converted = UnitSystem_get_course_length_for_display(game, pointer_cast<u32>(&g_unit_system), whole, 0u);
        const float scaled = hot::psp_mul(static_cast<float>(signed_of(converted)), std::bit_cast<float>(0x3DCCCCCDu)) + 0.5f;
        format_decimal_number_32(game, truncated_word(scaled), 0u, 2u, frame.at(0x14u), 0x40u);
    } else {
        const float scaled = hot::psp_mul(x, 10.0f) + 0.5f;
        format_decimal_number_32(game, truncated_word(scaled), 0u, 1u, frame.at(0x14u), 0x40u);
    }
    number_text_tail(game, frame, out, count, list, 0x08B48E78u);
}

// MDomNode_addNode(a0, name, count, list): nothing happens when count < 2 (signed; v0 is left as it was). Otherwise o = list[1] (null: gt_core_null_object_check(D_08CADB98 (0x08CADB98)) first) and k = gt_game_isInstanceOf(o, mDomNode_the_class()). Non-zero: an object sp[0x18] = mDomNode_holder_from(sp + 0x18, name) (its first word s2 null: gt_core_null_object_check(D_08CADBFC (0x08CADBFC))), the
// virtual slot 0xC of list[0] (null: D_08CADB98) fills the string sp + 0x14, mDomNode_holder_from(sp + 0x10, list + 4), push_or_erase_by_key(s2, sp + 0x14, sp + 0x10); sp + 0x10 is destroyed, sp + 0x14 released (flag sp + 2) and sp + 0x18 destroyed. Zero: mDomNode_holder_from(sp + 0xC, name), s2 = sp[0xC] (null: D_08CADBFC), the slot 0xC of list[0] fills sp + 8 and of list[1] sp + 4,
// set_string_item_by_key(s2, sp + 8, sp + 4); sp + 4 is released (flag sp + 1), sp + 8 (flag sp) and sp + 0xC destroyed. v0 = the last callee's (gt_core_holder_destroy).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) < 2) return;`; `if (second == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});`; `if (known != 0u) {`; `if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADBFCu});`; `if (first == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});`; `} else {`; `if (next == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CADB98u});`
GT_FUNCTION(0x08A43724u, MDomNode_addNode, Void, (Game &game, u32, u32 name, u32 count, Ptr<Object_08A43724_3> list)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (signed_of(count) < 2) return;
    const Ptr<Object_08A43724_next> second = list->f4;
    if (second == 0u) (void)gt_core_null_object_check(game);
    const u32 scene = mDomNode_the_class(game);
    const u32 known = gt_game_isInstanceOf(game, second, scene);
    u32 destroyed;
    if (known != 0u) {
        destroyed = frame.at(0x18u);
        mDomNode_holder_from(game, destroyed, name);
        const Ptr<mDomNode> target = word(game, frame.at(0x18u));
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08A43724_first> first = list->f0;
        if (first == 0u) (void)gt_core_null_object_check(game);
        GT_LOCAL(u32, text, 0x14u);
        GT_LOCAL(u32, extra, 0x10u);
        call_address(game, first->method_table->fC, {address_of(text), first});
        mDomNode_holder_from(game, &extra, list + 4u);
        push_or_erase_by_key(game, target, &text, &extra);
        gt_core_holder_destroy(game, &extra);
        release_cell(game, text, frame.at(2u));
    } else {
        destroyed = frame.at(0xCu);
        mDomNode_holder_from(game, destroyed, name);
        const Ptr<mDomNode> target = word(game, frame.at(0xCu));
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08A43724_first> first = list->f0;
        if (first == 0u) (void)gt_core_null_object_check(game);
        call_address(game, first->method_table->fC, {address_of(local_8), first});
        const Ptr<Object_08A43724_next> next = list->f4;
        if (next == 0u) (void)gt_core_null_object_check(game);
        call_address(game, next->method_table->fC, {address_of(local_4), next});
        set_string_item_by_key(game, target, &local_8, &local_4);
        release_cell(game, local_4, frame.at(1u));
        release_cell(game, local_8, frame.at(0u));
    }
    gt_core_holder_destroy(game, destroyed);
}

// adhoc_init_26B010_trim(out, source): a string *out from the text sp[0x10] that the virtual slot 0xC of *source (null: gt_core_null_object_check(D_08CB06B8 (0x08CB06B8)) first) fills. With p = find_first_not_of_2(sp + 0x10, D_08CB07C0 (0x08CB07C0), 0, 1) == -1 (no match): the literal D_08C8EDDC (0x08C8EDDC) becomes a string (String_from_text(sp + 8, _, sp + 3)) and a copy
// (StringObject_make(sp + 0xC, sp + 8)) is assigned to *out (gt_core_holder_reset unless it is out) and destroyed, sp + 8 released (flag sp + 2). Otherwise q = find_last_not_of_2(sp + 0x10, D_08CB07C0, -1, 1), n = q - p + 1; when the string's length (the word at data - 0xC) is below p func_08B5AEDC(D_08CB07A8 (0x08CB07A8)) is called first (an out-of-range report); the
// substring construct_substring(sp + 0x14, sp + 0x10, p, n) is copied (StringObject_make(sp + 4, sp + 0x14)), assigned to *out and destroyed and sp + 0x14 is released (flag sp + 1). The string sp + 0x10 is released (flag sp) on both paths. v0 = D_08D74FD0's high half (0x08D70000, the `lui v0` the asm leaves) when the releases find the shared empty cell, otherwise the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});`; `if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0xCu))});`; `if (word(rt, word(rt, frame.at(0x10u)) - 0xCu) < first) (void)call_set(rt, ctx, 0x08B5AEDCu, {0x08CB07A8u});`; `if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});`
GT_FUNCTION(0x08A6E974u, adhoc_init_26B010_trim, Void, (Game &game, u32 out, Ptr<Object_08A6E974_1> source)) {
    GT_FRAME(0x40u);
    const u32 object = source->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    GT_LOCAL(Object_08B8D8B4_1, text, 0x10u);
    call_slot(game, object, 0xCu, {address_of(text), object});
    const Ptr<u8> needle = table_trim_needle;
    const u32 first = find_first_not_of_2(game, pointer_cast<Object_08C24530>(&text), needle, 0u, 1u);
    if (first == 0xFFFFFFFFu) {
        GT_LOCAL(u32, made, 8u);
        GT_LOCAL(u32, copy, 0xCu);
        String_from_text(game, pointer_cast<Object_08B85EB8>(&made), table_08C8EDDC, frame.at(3u));
        StringObject_make(game, &copy, &made);
        if (out != address_of(copy)) (void)gt_core_holder_reset(game, out, copy);
        gt_core_holder_destroy(game, &copy);
        release_cell(game, made, frame.at(2u));
    } else {
        const u32 last = find_last_not_of_2(game, pointer_cast<Object_08C246E4>(&text), needle, 0xFFFFFFFFu, 1u);
        const u32 length = last - first + 1u;
        if (word(game, text.f0 - 0xCu) < first) (void)func_08B5AEDC(game, text_08CB07A8);
        GT_LOCAL(Object_08B8D96C, part, 0x14u);
        GT_LOCAL(u32, copy, 4u);
        construct_substring(game, &part, &text, first, length);
        StringObject_make(game, &copy, &part.string_data);
        if (out != address_of(copy)) (void)gt_core_holder_reset(game, out, copy);
        gt_core_holder_destroy(game, &copy);
        release_cell(game, part.string_data, frame.at(1u));
    }
    release_cell(game, text.f0, frame.at(0u));
}

// Class_08CCE178_serialize_float_vector(this, stream): writes the vector of words this[0xC] ({begin, end}, 4-byte elements) through the stream's virtual slot 8, after fitting it to the count n = this[8]. With n > 0 the vector is cut to n elements (erase_word_vector_range(V, begin + n * 4, end) when it holds more than n) or grown with zeros (fill_insert_floats(V, end, n - size, sp + 8) with sp[8] = 0);
// then for each of the n elements the record at sp + 0xC ({vtable D_08CCD9F0 (0x08CCD9F0), sp[0x10] = D_08D74FD0 + 0xC (the shared empty cell), sp[0x14] = -1, sp[0x18] = the element's address}) goes to slot 8 (stream, sp + 0xC), the record's vtable word is set to D_08CCD990 (0x08CCD990) and its cell released (release_cell, flag sp + 1).
// With n <= 0 the vector is fitted to one element (erase_word_vector_range(V, begin + 4, end) when it holds at least two, else fill_insert_floats(V, end, 1 - size, sp + 4) with sp[4] = 0) and Class_08CCD9F0_parse_float_if_named(sp + 0xC, stream) writes its first element in the same record shape; the cell is released (flag sp). v0 = the last callee's; when a release finds the shared empty cell it is D_08D74FD0 (loop case, 0x08D74FD0) or D_08CCD990 (single case, 0x08CCD990), the constants the asm holds in v0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) > 0) {`; `if (count < size) {`; `put(rt, frame.at(4u), 0u);`; `if (size >= 2u) (void)call_set(rt, ctx, 0x08BEF1A8u, {vector, begin + 4u, end});`; `else (void)call_set(rt, ctx, 0x08BEF324u, {vector, end, 1u - size, frame.at(4u)});`
GT_FUNCTION(0x08BEFA18u, Class_08CCE178_serialize_float_vector, Void, (Game &game, Ptr<Object_08BEFA18> self, Ptr<Object_08970758_1> stream)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 count = self->count;
    const u32 record = frame.at(0xCu);
    const Ptr<Object_088219F8> vector = self->vector;
    if (signed_of(count) > 0) {
        local_8 = 0u;
        const Ptr<Object_088219F8_begin> begin = vector->begin;
        const Ptr<u8> end = vector->end;
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
        if (count < size) {
            erase_word_vector_range(game, pointer_cast<Object_08BEF1A8>(vector), begin + (count << 2), end);
        } else {
            fill_insert_floats(game, vector, end, count - size, &local_8);
        }
        u32 index = 0u;
        do {
            const Ptr<Object_088219F8_begin> elements = self->vector->begin;
            put(game, frame.at(0x10u), &g_empty_string_table);
            put(game, frame.at(0x18u), elements + (index << 2));
            put(game, frame.at(0x14u), 0xFFFFFFFFu);
            put(game, record, methods_08CCD9F0);
            const u32 slot = stream->method_table->read_method;
            ++index;  // the delay slot of the jalr
            call_pointer(game, slot, {stream, record});
            const u32 data = word(game, frame.at(0x10u));
            put(game, record, methods_08CCD990);
            release_cell(game, data, frame.at(1u));
        } while (index != count);
        return;
    }
    local_4 = 0u;
    const Ptr<Object_088219F8_begin> begin = vector->begin;
    const Ptr<u8> end = vector->end;
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 2);
    if (size >= 2u) (void)erase_word_vector_range(game, pointer_cast<Object_08BEF1A8>(vector), address_of(begin->f4), end);
    else (void)fill_insert_floats(game, vector, end, 1u - size, &local_4);
    const Ptr<Object_088219F8_begin> first = self->vector->begin;
    put(game, frame.at(0x10u), &g_empty_string_table);
    put(game, record, methods_08CCD9F0);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0x18u), first);  // the delay slot of the jal
    Class_08CCD9F0_parse_float_if_named(game, record, stream);
    const u32 data = word(game, frame.at(0x10u));
    put(game, record, methods_08CCD990);  // the delay slot of the beq
    release_cell(game, data, frame.at(0u));
}

// Class_08CCE700_read_element_vector(this, stream): the writer Class_08CCE178_serialize_float_vector / Class_08CD0068_serialize_record_vector for 40-byte elements (this[0xC] = {begin, end} of the vector V; the size is ((end - begin) >> 3) * 0xCCCCCCCD, the inverse of 5): the default element is built at sp + 0x3C (n > 0) or sp + 0x14 by Class_08CCF440_construct_2 with the vtable word D_08CCE6E0 (0x08CCE6E0) and two zero words at +0x20 / +0x24, and
// destroyed by func_089D6684 (the vtable word stored again in its delay slot) once the vector is fitted: erase_40byte_record_range(V, first, last) cuts, fill_insert_elements(V, end, count, default) grows. n = this[8] > 0: per element the record at sp + 4 ({vtable D_08CCE718 (0x08CCE718), sp[8] = the empty cell + 0xC, sp[0xC] = -1, sp[0x10] = begin + i * 0x28}) goes to the stream's slot 8, then its vtable becomes D_08CCD990
// (0x08CCD990) and its cell is released (flag sp + 1). n <= 0: the vector is fitted to one element and Class_08CCE718_read_named_block(sp + 4, stream) writes the first (release flag sp). v0 = the last callee's, D_08D74FD0 (0x08D74FD0) after a skipped release in the loop and D_08CCD990 after one in the single case.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `const u32 holder = signed_of(count) > 0 ? frame.at(0x3Cu) : frame.at(0x14u);`; `if (signed_of(count) > 0) {`; `if (count < size) (void)call_set(rt, ctx, 0x08BE5DC0u, {vector, begin + (count << 3) + (count << 5), end});`; `if (size >= 2u) (void)call_set(rt, ctx, 0x08BE5DC0u, {vector, begin + 0x28u, end});`; `else (void)call_set(rt, ctx, 0x08BE6DB8u, {vector, end, 1u - size, holder});`
GT_FUNCTION(0x08BF56E4u, Class_08CCE700_read_element_vector, Void, (Game &game, Ptr<Object_08BF56E4> self, Ptr<Object_08970758_1> stream)) {
    GT_FRAME(0xA0u);
    const u32 count = self->count;
    const u32 record = frame.at(4u);
    const Ptr<Object_08BE5A78> vector = self->vector;
    const u32 kDefaultVtable = methods_08CCE6E0;
    const Ptr<Object_089D76A8> holder = signed_of(count) > 0 ? frame.at(0x3Cu) : frame.at(0x14u);
    Class_08CCF440_construct_2(game, holder);
    holder->element[0u].f0 = kDefaultVtable;
    holder->element[0u].f20 = 0.0f;
    holder->element[0u].f24 = 0.0f;
    const Ptr<Object_08BF56E4_begin> begin = pointer_cast<Object_08BF56E4_begin>(vector->begin);
    const Ptr<Object_08BE5DC0_2> end = pointer_cast<Object_08BE5DC0_2>(vector->end);
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 3) * 0xCCCCCCCDu;
    if (signed_of(count) > 0) {
        if (count < size) (void)erase_40byte_record_range(game, vector, begin + (count << 3) + (count << 5), end);
        else (void)fill_insert_elements(game, vector, end, count - size, holder);
        holder->element[0u].f0 = kDefaultVtable;  // the delay slot of the jal
        func_089D6684(game, address_of(holder->element[0u].f0));
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const Ptr<Object_08BF56E4_begin> elements = pointer_cast<Object_08BF56E4_begin>(self->vector->begin);
            put(game, frame.at(8u), &g_empty_string_table);
            put(game, frame.at(0x10u), elements + offset);
            put(game, frame.at(0xCu), 0xFFFFFFFFu);
            put(game, record, methods_08CCE718);
            const u32 slot = stream->method_table->read_method;
            ++index;
            offset += 0x28u;  // the delay slot of the jalr
            call_pointer(game, slot, {stream, record});
            const u32 data = word(game, frame.at(8u));
            put(game, record, methods_08CCD990);
            release_cell(game, data, frame.at(1u));
        } while (index != count);
        return;
    }
    if (size >= 2u) (void)erase_40byte_record_range(game, vector, address_of(begin->record_begin), end);
    else (void)fill_insert_elements(game, vector, end, 1u - size, holder);
    holder->element[0u].f0 = kDefaultVtable;  // the delay slot of the jal
    func_089D6684(game, address_of(holder->element[0u].f0));
    const Ptr<Object_08BF56E4_begin> first = pointer_cast<Object_08BF56E4_begin>(self->vector->begin);
    put(game, frame.at(8u), &g_empty_string_table);
    put(game, record, methods_08CCE718);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), first);  // the delay slot of the jal
    Class_08CCE718_read_named_block(game, record, stream);
    const u32 data = word(game, frame.at(8u));
    put(game, record, methods_08CCD990);  // the delay slot of the beq
    release_cell(game, data, frame.at(0u));
}

GT_FUNCTION(0x08BF70B4u, insert_weak_ref_hinted, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return hinted_insert(game, tree, hint, value, 0x08BF6F58u, 0x08BF6E48u);
}

GT_FUNCTION(0x08BF76A8u, insert_holder_map_hinted, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return hinted_insert(game, tree, hint, value, 0x08BF754Cu, 0x08BF7448u);
}

GT_FUNCTION(0x08C0195Cu, insert_with_hint_2, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return hinted_insert(game, tree, hint, value, 0x08C01800u, 0x08C016FCu);
}

// Class_08CD0068_serialize_record_vector(this, stream): the same writer for 16-byte elements (this[0xC] = {begin, end} of the vector V, a default element built by construct_with_default_record_2 at sp + 0x14 (n > 0) or sp + 4 and destroyed by destroy_range_and_free once the vector is fitted): fitting uses erase_16_byte_range(V, first, last) to cut and fill_insert_16_byte_elements(V, end, count, default) to grow; the record at sp + 0x24
// has the vtable D_08CCFCB0 (0x08CCFCB0), sp[0x28] = the empty cell + 0xC, sp[0x2C] = -1, sp[0x30] = the element's address (index * 16 + begin), is written through the stream's slot 8 per element (n > 0) or, for one element, by Class_08CCFCB0_read_record_list_property(sp + 0x24, stream), its vtable then set to D_08CCD990 (0x08CCD990) and the cell released (flag sp + 1 in the loop, sp for the single case).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (signed_of(count) > 0) {`; `if (count < size) (void)call_set(rt, ctx, 0x08C122C8u, {vector, begin + (count << 4), end});`; `const u32 holder = frame.at(4u);`; `if (size >= 2u) (void)call_set(rt, ctx, 0x08C122C8u, {vector, begin + 0x10u, end});`; `else (void)call_set(rt, ctx, 0x08C12BDCu, {vector, end, 1u - size, holder});`
GT_FUNCTION(0x08C13A68u, Class_08CD0068_serialize_record_vector, Void, (Game &game, Ptr<Object_08C13A68> self, Ptr<Object_08970758_1> stream)) {
    GT_FRAME(0x70u);
    const u32 count = self->count;
    GT_LOCAL(Object_089FB5B4, record, 0x24u);
    Ptr<Object_089E8408_current> vector = self->vector;
    if (signed_of(count) > 0) {
        const u32 holder = frame.at(0x14u);
        construct_with_default_record_2(game, holder);
        const Ptr<Object_08BF0C9C_1> begin = vector->f0[0u];
        const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
        const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
        if (count < size) (void)erase_16_byte_range(game, vector, begin + (count << 4), pointer_cast<Object_089F7BD4_1>(end));
        else (void)fill_insert_16_byte_elements(game, vector, end, count - size, holder);
        destroy_range_and_free(game, holder);
        u32 index = 0u;
        do {
            const Ptr<Object_08BF0C9C_1> elements = self->vector->f0[0u];
            record.text = &g_empty_string_table;
            record.elements = elements + (index << 4);
            record.count = 0xFFFFFFFFu;
            record.method_table = methods_08CCFCB0;
            const u32 slot = stream->method_table->read_method;
            ++index;  // the delay slot of the jalr
            call_pointer(game, slot, {stream, address_of(record)});
            const u32 data = record.text;
            record.method_table = methods_08CCD990;
            release_cell(game, data, frame.at(1u));
        } while (index != count);
        return;
    }
    const u32 holder = frame.at(4u);
    construct_with_default_record_2(game, holder);
    const Ptr<Object_08BF0C9C_1> begin = vector->f0[0u];
    const Ptr<Object_08BF0C9C_1> end = vector->f0[1u];
    const u32 size = static_cast<u32>(signed_of(end - begin) >> 4);
    if (size >= 2u) (void)erase_16_byte_range(game, vector, begin + 0x10u, pointer_cast<Object_089F7BD4_1>(end));
    else (void)fill_insert_16_byte_elements(game, vector, end, 1u - size, holder);
    destroy_range_and_free(game, holder);
    vector = self->vector;
    const Ptr<Object_08BF0C9C_1> first = vector->f0[0u];
    record.text = &g_empty_string_table;
    record.method_table = methods_08CCFCB0;
    record.count = 0xFFFFFFFFu;
    record.elements = first;  // the delay slot of the jal
    Class_08CCFCB0_read_record_list_property(game, &record, stream);
    const u32 data = record.text;
    record.method_table = methods_08CCD990;  // the delay slot of the beq
    release_cell(game, data, frame.at(0u));
}

GT_FUNCTION(0x08C2FED8u, set_value_by_key_hinted_insert, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return hinted_insert(game, tree, hint, value, 0x08C2FD7Cu, 0x08C2FC7Cu);
}

GT_FUNCTION(0x08C33C44u, insert_at_hint, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<Object_08B5F174> hint, u32 value)) {
    return hinted_insert(game, tree, hint, value, 0x08C33AE8u, 0x08C339E8u);
}

// insert_hinted_word_text_node(tree, hint, value): the hinted insertion of hinted_insert for nodes ordered by a word first (node[0x14], compared unsigned with value[1]) and, on equal words, by the string (node[0x10] against value[0], gt_libc_memcmp as compare_keys). The search is insert_unique_by_key_and_text(tree, value), the insertion insert_node_by_key_and_text(tree, left, parent, value),
// the neighbours get_previous_tree_node (previous) and tree_increment (next). hint == end: an empty tree or a key not above the rightmost node searches, otherwise it is appended below the rightmost node. Otherwise key < hint: the leftmost hint inserts before itself (left = parent = hint); else with p = previous node: key not above p searches, p with a right child inserts before the hint, else below p; key >= hint (words equal: compare_keys(key, hint) >= 0 and then compare_keys(hint, key) >= 0
// returns the hint): the rightmost hint appends below itself; else with n = next node: key not below n searches, a hint with a right child inserts before n (left = parent = n), otherwise below the hint. The word compare and the string compare keep the asm's operand order at every site. v0 = the node.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (node_word < key_word) append = true;`; `else if (key_word < node_word) append = false;`; `else append = compare_keys(rt, ctx, word(rt, rightmost + 0x10u), word(rt, value)) < 0;`; `result = append ? insert(0u, word(rt, tree + 0x10u)) : search();`; `if (key_word < hint_word) {`; `} else if (hint_word < key_word) {`; `} else if (compare_keys(rt, ctx, key, word(rt, hint + 0x10u)) < 0) {`; `} else {`; `if (equal) {`; `} else if (below) {`; `if (previous_word < probe) search_it = false;`; `else if (probe < previous_word) search_it = true;`; `else search_it = compare_keys(rt, ctx, word(rt, previous + 0x10u), key) >= 0;`; `if (search_it) result = search();`; `} else if (word(rt, tree + 0x10u) == hint) {`; `if (probe < next_word) search_it = false;`; `else if (next_word < probe) search_it = true;`; `else search_it = compare_keys(rt, ctx, key, word(rt, next + 0x10u)) >= 0;`; `else if (word(rt, hint + 0xCu) != 0u) result = insert(next, next);`; `else result = insert(0u, hint);`
GT_FUNCTION(0x08C34C58u, insert_hinted_word_text_node, Word, (Game &game, Ptr<Object_08C345A8> tree, Ptr<Object_08B5F174> hint, Ptr<Object_08C34990_3> value)) {
    GT_FRAME(0x60u);
    const auto search = [&]() { return static_cast<u32>(insert_unique_by_key_and_text(game, tree, value)); };
    const auto insert = [&](Ptr<Object_08B5F174> left, Ptr<Object_08B5F174> parent) { return insert_node_by_key_and_text(game, tree, left, parent, value); };
    u32 result;
    if (hint == tree + 4u) {
        if (tree->header.entry.f0 == 0u) {
            result = search();
        } else {
            const Ptr<Object_08B5F174> rightmost = tree->header.rightmost.f0;
            const Ptr<Object_08A5D460> node_word = rightmost->entry.key;
            const u32 key_word = value->key;
            bool append;
            if (node_word < key_word) append = true;
            else if (key_word < node_word) append = false;
            else append = compare_keys(game, rightmost->entry.f0, value->text) < 0;
            result = append ? insert(0u, tree->header.rightmost.f0) : search();
        }
    } else {
        const u32 key_word = value->key;
        const Ptr<Object_08A5D460> hint_word = hint->entry.key;
        const Ptr<Object_08838DA8_1> key = value->text;
        bool below = false, equal = false;
        if (key_word < hint_word) {
            below = true;
        } else if (hint_word < key_word) {
            below = false;
        } else if (compare_keys(game, key, hint->entry.f0) < 0) {
            below = true;
        } else {
            equal = compare_keys(game, hint->entry.f0, key) >= 0;
        }
        if (equal) {
            result = hint;
        } else if (below) {
            if (hint == tree->header.leftmost.leftmost) {
                result = insert(hint, hint);
            } else {
                const Ptr<Object_08B5F174> previous = get_previous_tree_node(game, hint);
                const Ptr<Object_08A5D460> previous_word = previous->entry.key;
                const u32 probe = value->key;
                bool search_it = false;
                if (previous_word < probe) search_it = false;
                else if (probe < previous_word) search_it = true;
                else search_it = compare_keys(game, previous->entry.f0, key) >= 0;
                if (search_it) result = search();
                else if (previous->rightmost.f0 != 0u) result = insert(hint, hint);
                else result = insert(0u, previous);
            }
        } else if (tree->header.rightmost.f0 == hint) {
            result = insert(0u, hint);
        } else {
            const Ptr<Object_08B5F174> next = tree_increment(game, pointer_cast<Object_08B5F100>(hint));
            const Ptr<Object_08A5D460> next_word = next->entry.key;
            const u32 probe = value->key;
            bool search_it = false;
            if (probe < next_word) search_it = false;
            else if (next_word < probe) search_it = true;
            else search_it = compare_keys(game, key, next->entry.f0) >= 0;
            if (search_it) result = search();
            else if (hint->rightmost.f0 != 0u) result = insert(next, next);
            else result = insert(0u, hint);
        }
    }
    return result;
}

} // namespace gt::game
