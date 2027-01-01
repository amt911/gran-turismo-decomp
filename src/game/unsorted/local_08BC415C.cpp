// Functions that share the helpers of this file.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08C93.hpp"
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 member_function(Game &game, u32 target, u32 function_field, u32 tagged) {
    return (tagged & 1u) != 0u ? word(game, word(game, target) + function_field) : function_field;
}

// map_find(this, key): the map is {+4 the end node, +8 the root}, a node {+8 left, +12 right, +16 key}; a key is a pointer to the characters of
// a reference-counted string whose length is at key[-12]. Descends from the root to the lower bound (the last node not less than the key, going
// left from it), then returns it unless the key is less than it (then the end node this + 4). Strings compare by their common prefix first
// (memcmp), the lengths decide a tie. v0 = the node.
u32 map_find(Game &game, u32 self, u32 key) {
    const u32 end_node = self + 4u;
    u32 node = word(game, self + 8u);
    u32 bound = end_node;
    GT_FRAME(0x30u);
    if (node != 0u) {
        const u32 key_string = word(game, key);
        do {
            const u32 node_string = word(game, node + 16u);
            const u32 node_length = word(game, node_string - 12u);
            const u32 key_length = word(game, key_string - 12u);
            const u32 common = key_length < node_length ? key_length : node_length;
            u32 order = node_length - key_length;
            const u32 compared = gt_libc_memcmp(game, node_string, key_string, common);
            if (compared != 0u) order = compared;
            if (static_cast<s32>(order) < 0) {
                node = word(game, node + 12u);
            } else {
                bound = node;
                node = word(game, node + 8u);
            }
        } while (node != 0u);
    }
    if (bound != end_node) {
        const u32 key_string = word(game, key);
        const u32 key_length = word(game, key_string - 12u);
        const u32 bound_string = word(game, bound + 16u);
        const u32 bound_length = word(game, bound_string - 12u);
        const u32 common = bound_length < key_length ? bound_length : key_length;
        u32 order = key_length - bound_length;
        const u32 compared = gt_libc_memcmp(game, key_string, bound_string, common);
        if (compared != 0u) order = compared;
        if (static_cast<s32>(order) < 0) bound = end_node;
    }
    return bound;
}

// getter_then_setter_args(this, a1, target_holder, a3, t0): getter = this[20] / this[24] called on *target_holder (a0 = the adjusted object, a1 = this[20], target_holder = *target_holder,
// a3 and t0 as they came, t1 = this[24]); then setter = this[28] / this[32] on the getter's result, tail called with (object, a1, a3, t0).
u32 getter_then_setter_args(Game &game, u32 self, u32 first, u32 target_holder, u32 third, u32 fourth) {
    const u32 getter_tagged = word(game, self + 24u);
    const u32 base = word(game, target_holder);
    const u32 getter_field = word(game, self + 20u);
    const u32 getter_object = base + static_cast<u32>(static_cast<s32>(getter_tagged) >> 1);
    const u32 getter = ((getter_tagged & 1u) != 0u ? word(game, word(game, getter_object) + getter_field) : getter_field);
    u32 result;
    {
        GT_FRAME(0x20u);
        result = call_address(game, getter, {getter_object, getter_field, base, third, fourth, getter_tagged}).v0;
    }
    const u32 setter_tagged = word(game, self + 32u);
    const u32 setter_object = result + static_cast<u32>(static_cast<s32>(setter_tagged) >> 1);
    const u32 setter_field = word(game, self + 28u);
    const u32 setter = ((setter_tagged & 1u) != 0u ? word(game, word(game, setter_object) + setter_field) : setter_field);
    low_word_before(game, result);   // v0 as the original leaves it for the setter (a plain setter keeps it)
    return call_address(game, setter, {setter_object, first, third, fourth}).v0;
}

// getter_then_setter_value(this, target_holder, a2): the getter = this[20] / this[24] is called on *target_holder (a0 = the adjusted object, target_holder = *target_holder, a2 = this[20],
// a3 = this[24]); the setter (this[SETTER] / this[SETTER + 4], its object and, for a virtual one, its vtable slot looked up now) is chosen
// from the getter's result; the value is convert(a2) (get_bool_value and the thunks func_08BE9068 / func_08BF3BF8, each a smart-pointer virtual of a2); then the setter is
// tail called with (object, value). `setter_tagged_offset` is the offset of the setter's tagged word in this member (40; 32 for Class_08CD0398_copy_word_property),
// its function field is 4 before it.
u32 getter_then_setter_value_u32(Game &game, u32 self, u32 target_holder, u32 third, u32 setter_tagged_offset, u32 convert) {
    const u32 getter_tagged = word(game, self + 24u);
    const u32 base = word(game, target_holder);
    const u32 getter_field = word(game, self + 20u);
    const u32 getter_object = base + static_cast<u32>(static_cast<s32>(getter_tagged) >> 1);
    const u32 getter = ((getter_tagged & 1u) != 0u ? word(game, word(game, getter_object) + getter_field) : getter_field);
    u32 result;
    u32 converted;
    u32 setter_object;
    u32 setter;
    {
        GT_FRAME(0x10u);
        result = call_address(game, getter, {getter_object, base, getter_field, getter_tagged}).v0;
        const u32 setter_tagged = word(game, self + setter_tagged_offset);
        setter_object = result + static_cast<u32>(static_cast<s32>(setter_tagged) >> 1);
        setter = member_function(game, setter_object, word(game, self + setter_tagged_offset - 4u), setter_tagged);
        converted = call_address(game, convert, {third}).v0;
    }
    low_word_before(game, converted);   // v0 as the original leaves it for the setter (a plain setter keeps it)
    return call_address(game, setter, {setter_object, converted}).v0;
}

// static_object_record(): the accessor of a function-local static of 52 bytes. While its guard byte is 0 and cxa_guard_acquire(guard) lets this caller
// build it, the object is made (+0 = its class pointer, +8 = a static pointer, every other field of +4 .. +48 that the builder touches cleared),
// cxa_guard_release(guard) releases the guard. v0 = the object.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): cxa_guard_acquire answering 0 (another caller is building
// it: the beqz after the call lands on the epilogue, whose delay slot a0 = guard is dead there, and v0 = the object is set at the epilogue itself).
u32 static_object_record_u32(Game &game, u32 guard, u32 object, u32 pointer, u32 class_pointer) {
    {
        GT_FRAME(0x10u);
        if (s8_at(game, guard) == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            put(game, object + 8u, pointer);
            put(game, object + 4u, 0u);
            put(game, object + 12u, 0u);
            put(game, object + 20u, 0u);
            put(game, object + 36u, 0u);
            put(game, object + 16u, 0u);
            put(game, object + 32u, 0u);
            put(game, object + 28u, 0u);
            put(game, object + 44u, 0u);
            put(game, object, class_pointer);
            put(game, object + 48u, 0u);
            (void)cxa_guard_release(game, guard);
        }
    }
    return object;
}

} // namespace

GT_FUNCTION(0x08BC415Cu, func_08BC415C, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D76168, data_08D764D0, data_static_type_descriptor, methods_08CC5118);
}

GT_FUNCTION(0x08BC42D4u, get_signed_int_type, Word, (Game &game)) {
    return static_object_record_u32(game, data_signed_int_type_is_ready, data_signed_int_type_storage, data_static_type_descriptor, methods_08CC50D0);
}

GT_FUNCTION(0x08BC444Cu, func_08BC444C, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D76178, data_08D76538, data_static_type_descriptor, methods_08CC5088);
}

GT_FUNCTION(0x08BC45C4u, get_signed_short_type, Word, (Game &game)) {
    return static_object_record_u32(game, data_signed_short_type_is_ready, data_signed_short_type_storage, data_static_type_descriptor, methods_08CC5040);
}

GT_FUNCTION(0x08BC473Cu, get_signed_char_type, Word, (Game &game)) {
    return static_object_record_u32(game, data_signed_char_type_is_ready, data_signed_char_type_storage, data_static_type_descriptor, methods_08CC4FF8);
}

GT_FUNCTION(0x08BC4A2Cu, func_08BC4A2C, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D76198, data_08D76608, data_static_type_descriptor, methods_08CC4F68);
}

GT_FUNCTION(0x08BC4BA4u, func_08BC4BA4, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D761A0, data_08D7663C, data_static_type_descriptor, methods_08CC4F20);
}

GT_FUNCTION(0x08BC4D2Cu, func_08BC4D2C, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D761A8, data_08D76670, data_static_type_descriptor, methods_08CC4ED8);
}

GT_FUNCTION(0x08BC4EB4u, func_08BC4EB4, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D761C8, data_08D766A4, data_static_type_descriptor, methods_08CC4EA8);
}

// func_XXXXXXXX (getter, then setter with the value): see getter_then_setter_value; the argument is the offset of the setter's tagged word.
GT_FUNCTION(0x08BEB334u, Class_08CCDC90_get_then_set_value, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08B8C590u);
}

// func_XXXXXXXX (map find): see map_find.
GT_FUNCTION(0x08BEE8B8u, find_in_map, Word, (Game &game, u32 self, u32 key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08BF367Cu, Class_08CCE4B0_copy_value_via_accessors, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BE9068u);
}

GT_FUNCTION(0x08BF3D60u, Class_08CCE4F8_copy_value_via_accessors, Word, (Game &game, Ptr<Object_08BF3AF8> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BF3BF8u);
}

GT_FUNCTION(0x08BF6204u, find_weak_ref_entry, Word, (Game &game, Ptr<Object_0896BF44> self, Ptr<u32> key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08BF63A8u, find_holder_map_entry, Word, (Game &game, Ptr<Object_0896BF44> self, Ptr<u32> key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08BF6910u, Class_08CCE838_pass_getter_to_setter, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BE9068u);
}

GT_FUNCTION(0x08BFBEE4u, Class_08CCEC90_get_then_set_value, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08B8C590u);
}

GT_FUNCTION(0x08BFC86Cu, Class_08CCEB70_get_then_set_value, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BF3BF8u);
}

GT_FUNCTION(0x08C00364u, Class_08CCF0C8_get_then_set_value, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08B8C590u);
}

GT_FUNCTION(0x08C00C10u, func_08C00C10, Word, (Game &game, Ptr<Object_0896BF44> self, u32 key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08C041DCu, Class_08CCF2D8_call_getter_then_setter_2, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BE9068u);
}

GT_FUNCTION(0x08C0DA48u, find_by_key_2, Word, (Game &game, Ptr<Object_0896BF44> self, u32 key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08C0F1D8u, Class_08CCFDD8_transfer_value_via_accessors, Word, (Game &game, u32 self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BF3BF8u);
}

GT_FUNCTION(0x08C150ECu, Class_08CD0398_copy_word_property, Word, (Game &game, Ptr<Object_08C1486C> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 32u, 0x08B8C590u);
}

GT_FUNCTION(0x08C1BB98u, find_mdom_node_map_entry, Word, (Game &game, Ptr<Object_0896BF44> self, u32 key)) {
    return map_find(game, self, key);
}

// func_XXXXXXXX (getter, then setter with arguments): see getter_then_setter_args.
GT_FUNCTION(0x08C1F0C4u, Class_08CD25B8_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C1F2F4u, Class_08CD2600_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C24248u, Class_08CD36E0_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C24620u, Class_08CD3948_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C2A0C0u, Class_08CD4270_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C2A5E4u, Class_08CD4348_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C2D57Cu, Class_08CD4538_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C2D98Cu, Class_08CD46E8_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C1F0C4> self, u32 first, u32 target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C315C4u, find_key_stamp_map_entry, Word, (Game &game, Ptr<Object_0896BF44> self, Ptr<u32> key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08C37144u, Class_08CD5690_transfer_value_via_accessors, Word, (Game &game, Ptr<Object_08C36BAC> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value_u32(game, self, target_holder, third, 40u, 0x08BF3BF8u);
}

GT_FUNCTION(0x08C4D18Cu, get_64_bit_value_type_tag, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D77370, data_08D773A4, data_list_node_type, methods_08CD9298);
}

} // namespace gt::game
