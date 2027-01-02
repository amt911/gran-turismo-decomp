// Structured rewrites of functions from 08BE79E4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0896.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CCF.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BE.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BE79E4 {

using namespace gt::game::structured;

namespace {

// Copies one 0x60-byte record: the words +4..+0x1C, the vtable at +0 and the two sub-records at +0x20 and +0x40 (each
// through 0x0896418C, followed by its word at +0x10). Leaves the last word copied in v0.
static void copy_record_149(Game &game, u32 destination, u32 source) {
    u32 fields[7];
    for (u32 i = 0u; i < 7u; ++i) fields[i] = word(game, source + 4u + i * 4u);
    for (u32 i = 0u; i < 7u; ++i) put(game, destination + 4u + i * 4u, fields[i]);
    put(game, destination, methods_08CCFF88);
    copy_vec4_over_default_2(game, destination + 0x20u, source + 0x20u);
    put(game, destination + 0x30u, word(game, source + 0x30u));
    copy_vec4_over_default_2(game, destination + 0x40u, source + 0x40u);
    const u32 last = word(game, source + 0x50u);
    put(game, destination + 0x50u, last);
    low_word_before(game, last);
}

} // namespace

} // namespace st_08BE79E4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BE79E4;

// Calls the two pointers to member functions held by `self` ({adjust, member} at +0x14 and at +0x1C), the second on what
// the first returned, starting from the object `base`.
static u32 call_member_chain_149(Game &game, u32 self, u32 base) {
    GT_FRAME(0x10u);
    const u32 member = word(game, self + 0x18u);
    const u32 adjust = word(game, self + 0x14u);
    const u32 object = base + static_cast<u32>(signed_of(member) >> 1);
    u32 target = adjust;
    u32 slot_address = 0u;
    if ((member & 1u) != 0u) {
        slot_address = word(game, object) + adjust;
        target = word(game, slot_address);
    }
    low_word_before(game, slot_address);
    const u32 result = call_address(game, target, {object, base, adjust, target}).v0;
    const u32 next_member = word(game, self + 0x20u);
    const u32 next_object = result + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_adjust = word(game, self + 0x1Cu);
        next_target = word(game, word(game, next_object) + next_adjust);
    } else {
        next_target = word(game, self + 0x1Cu);
    }
    return call_pointer(game, next_target, {next_object, result}).v0;
}

// Builds a 0x2C-byte object with the given vtable from a text, a {function, value} pair and two more pairs of words, and
// hands a shared pointer to it to `self`.
static void add_bound_item_149(Game &game, u32 self, u32 text, u32 pair, u32 third, u32 fourth, u32 vtable) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 name = frame.at(8u);
    GT_LOCAL(Object_08A7C5C8_1, holder, 4u);
    put(game, frame.at(0x10u), self);
    const u32 function = word(game, pair);
    const u32 adjust = word(game, pair + 4u);
    const u32 third_first = word(game, third);
    const u32 fourth_first = word(game, fourth);
    const u32 third_second = word(game, third + 4u);
    const u32 fourth_second = word(game, fourth + 4u);
    Symbol_from_text(game, name, text);
    const u32 item = allocate_memory(game, 0x2Cu, 4u);
    Class_08CD4730_construct(game, item, name);
    put(game, item, vtable);
    put(game, item + 0x18u, adjust);
    put(game, item + 0x14u, function);
    put(game, item + 0x20u, third_second);
    put(game, item + 0x1Cu, third_first);
    put(game, item + 0x28u, fourth_second);
    put(game, item + 0x24u, fourth_first);
    Symbol_release(game, name);
    local_0 = item;
    func_08A5D414(game, &holder.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, word(game, frame.at(0x10u)), &holder);
    gt_core_holder_destroy(game, &holder.value_holder);
}

// Copies the 0x60-byte records [a0, a1) to a2, skipping a null destination. Returns the destination end.
GT_FUNCTION(0x08BE79E4u, move_60byte_tail, Void, (Game &game, Ptr<Object_08BE7730> source, Ptr<Object_08BE7730_1> end, u32 destination)) {
    GT_FRAME(0x30u);
    for (; source != end; ++source, destination += 0x60u) {
        if (destination != 0u) copy_record_149(game, destination, source);
    }
}

// Fills a1 records of 0x60 bytes from a0 with copies of the record at a2, skipping a null destination.
GT_FUNCTION(0x08BE7AE0u, construct_60byte_new_elements, Void, (Game &game, Ptr<Object_089D76A8> destination, u32 count, Ptr<Object_08BE7AE0_2> source)) {
    GT_FRAME(0x30u);
    if (count == 0u) return;
      // stays if no record is copied: the high half of the vtable address
    for (u32 index = 0u; index != count; ++index, ++destination) {
        if (destination != 0u) copy_record_149(game, destination, source);
    }
}

// Copies the 0x60-byte records [a0, a1) to a2, skipping a null destination. Returns the destination end.
GT_FUNCTION(0x08BE7CD8u, move_last_60byte_records_up, Void, (Game &game, u32 source, Ptr<Object_08BE7730_1> end, u32 destination)) {
    GT_FRAME(0x30u);
    for (; source != end; source += 0x60u, destination += 0x60u) {
        if (destination != 0u) copy_record_149(game, destination, source);
    }
}

// Runs the two member function pointers of a0 in a chain, starting on the object a1; returns the second one's result.
GT_FUNCTION(0x08BE8FA0u, Class_08CCDA50_call_member_function_chain, Word, (Game &game, Ptr<Object_08BE8FA0> self, u32 base)) {
    return call_member_chain_149(game, self, base);
}

// Copies to a0 the four-word vector returned by virtual 0xFC of the object pointed to by a1. Returns a0.
GT_FUNCTION(0x08BE9114u, get_object_vector, Void, (Game &game, Ptr<Object_08BE9114> out, Ptr<Object_08BE9114_1> holder)) {
    GT_FRAME(0x10u);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08BE9114_vector> vector = call_virtual(game, object, 0xFCu, {object}).v0;
    const u32 w = vector->w;
    const u32 x = vector->x;
    const u32 y = vector->y;
    const u32 z = vector->f8;
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

// Wraps the four-word vector a1 in a new object, puts that in a second new object and hands it to a0. Returns a0.
GT_FUNCTION(0x08BE9708u, make_vector4_object, Void, (Game &game, u32 out, Ptr<Object_08BE9708_1> vector)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08A5BAB8_1, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A5BAB8, value_holder, 4u);
    GT_LOCAL(u32, node_holder, 0xCu);
    const u32 w = vector->w;
    const u32 x = vector->x;
    const u32 y = vector->f4;
    const u32 z = vector->z;

    const Ptr<Object_08BE8E70> value = allocate_memory(game, 0x20u, 4u);
    Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(value));
    value->method_table = methods_08CCDDB0;
    value->w = w;
    value->y = y;
    value->z = z;
    value->x = x;
    local_0.f0 = value;
    gt_core_holder_copy_2(game, &value_holder, &local_0);

    const Ptr<hAny> node = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(node));
    node->method_table = methods_of_hAny;
    func_08A9B764(game, address_of(node->held_object), address_of(value_holder));
    node->class_id = 0u;
    local_8 = node;
    Holder_copy(game, &node_holder, address_of(local_8));
    gt_core_holder_destroy(game, &value_holder.core_holder);
    Holder_copy_3(game, out, &node_holder);
    gt_core_holder_destroy(game, &node_holder);
}

// Adds to a0 an item (vtable 0x08CCDC00) named by the text a1, holding the pairs at a2, a3 and t0.
GT_FUNCTION(0x08BEA244u, func_08BEA244, Void, (Game &game, u32 self, u32 text, u32 pair, u32 third, u32 fourth)) {
    add_bound_item_149(game, self, text, pair, third, fourth, methods_08CCDC00);
}

// Adds to a0 an item (vtable 0x08CCDA98) named by the text a1, holding the pairs at a2, a3 and t0.
GT_FUNCTION(0x08BEA53Cu, func_08BEA53C, Void, (Game &game, u32 self, u32 text, u32 pair, u32 third, u32 fourth)) {
    add_bound_item_149(game, self, text, pair, third, fourth, methods_08CCDA98);
}

// Formats a value into the string a1: two scales come from the source t0, the first member pointer of a0 is run on the
// object pointed to by a2, the second on its answer with the scales, and that result is turned into text.
GT_FUNCTION(0x08BEAE1Cu, Class_08CCDD68_assign_bool_from_getters, Word, (Game &game, Ptr<Object_08BEAE1C> self, u32 output, Ptr<Object_08BEAE1C_2> holder, u32, u32 source)) {
    GT_FRAME(0x40u);
    const float first_scale = get_held_float(game, source);
    const float second_scale = get_held_float(game, source + 4u);
    const u32 member = self->member;
    const u32 base = holder->f0;
    const u32 adjust = self->adjust;
    const Ptr<Object_08BEAE1C_object> object = base + static_cast<u32>(signed_of(member) >> 1);
    u32 target = adjust;
    if ((member & 1u) != 0u) {
        const Ptr<Object_08BEAE1C_slot_address> slot_address = object->f0 + adjust;
        target = slot_address->target;
    }
    const u32 answer = call_address(game, target, {object, member, adjust, target}).v0;
    const u32 next_member = self->next_member;
    const Ptr<Object_08BEAE1C_next_object> next_object = answer + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_adjust = self->next_adjust;
        next_target = word(game, next_object->method_table + next_adjust);
    } else {
        next_target = self->next_adjust;
    }
    const u32 result = call_pointer(game, next_target, {next_object, answer}, {first_scale, second_scale}).v0;
    GT_LOCAL(u32, text, 0u);
    assign_bool_value(game, address_of(text), result);
    if (output != address_of(text)) gt_core_holder_reset(game, output, text);
    return gt_core_holder_destroy(game, &text);
}

// Runs the two member function pointers of a0 in a chain, starting on the object a1; returns the second one's result.
GT_FUNCTION(0x08BEB3F0u, Class_08CCDC90_call_member_chain, Word, (Game &game, Ptr<Object_08BE8FA0> self, u32 base)) {
    return call_member_chain_149(game, self, base);
}

// Runs the two member function pointers of a1 ({adjust, member} at +0x14 and +0x1C) in a chain from the object a2; the
// second one writes into a0, which is returned.
GT_FUNCTION(0x08BEBCB8u, Class_08CCDB28_call_member_chain_into, Word, (Game &game, u32 out, Ptr<Object_08BEBCB8_1> pointers, u32 base)) {
    GT_FRAME(0x10u);
    const u32 member = pointers->member;
    const Ptr<Object_08BEBCB8_object> object = base + static_cast<u32>(signed_of(member) >> 1);
    const u32 adjust = pointers->adjust;
    u32 target = adjust;
    if ((member & 1u) != 0u) target = word(game, object->f0 + adjust);
    const u32 answer = call_pointer(game, target, {object, adjust, base}).v0;
    const u32 next_member = pointers->next_member;
    const Ptr<Object_08BEBCB8_next_object> next_object = answer + static_cast<u32>(signed_of(next_member) >> 1);
    u32 next_target;
    if ((next_member & 1u) != 0u) {
        const u32 next_adjust = pointers->next_adjust;
        next_target = word(game, next_object->f0 + next_adjust);
    } else {
        next_target = pointers->next_adjust;
    }
    call_pointer(game, next_target, {out, next_object});
    return out;
}

} // namespace gt::game
