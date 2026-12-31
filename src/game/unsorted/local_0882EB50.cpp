// Functions that share the helpers of this file.
#include "gt/globals/08C8A.hpp"
#include "gt/globals/08C9A.hpp"
#include "gt/globals/08C9C.hpp"
#include "gt/globals/08C9D.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 member_function(Runtime &rt, u32 target, u32 function_field, u32 tagged) {
    return (tagged & 1u) != 0u ? word(rt, word(rt, target) + function_field) : function_field;
}

struct TargetSetting {
    u32 make;
    u32 target_message;
    u32 convert;
    u32 held_message;
    u32 set;
    u32 get;
    bool as_bool;
    u32 slot;
};

void target_setting_void(Game &game, u32 out, u32 source, u32 n, u32 holder, const TargetSetting &s) {
    const bool assign = static_cast<s32>(n) > 0;
    GT_FRAME(0x30u);
    const u32 made = frame.at(assign ? s.slot : 4u);
    (void)call_address(game, s.make, {made, source, n, holder});
    const u32 object = word(game, made);
    {
        u32 message = s.target_message;
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    const u32 target = call_address(game, s.convert, {object}).v0;
    (void)gt_core_holder_destroy(game, made);
    if (assign) {
        const u32 held = word(game, holder);
        {
            u32 message = s.held_message;
            if (held == 0u) (void)gt_core_null_object_check(game);
        }
        const u32 value = call_address(game, word(game, word(game, held) + 60u), {held}).v0;
        call_address(game, s.set, {target, s.as_bool ? (value != 0u ? 1u : 0u) : value});
        return;
    }
    (void)adhoc_new_integer_object(game, frame.at(0u), call_address(game, s.get, {target}).v0);
    if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// getter_then_setter_value(this, target_holder, a2): the getter = this[20] / this[24] is called on *target_holder (a0 = the adjusted object, target_holder = *target_holder, a2 = this[20],
// a3 = this[24]); the setter (this[SETTER] / this[SETTER + 4], its object and, for a virtual one, its vtable slot looked up now) is chosen
// from the getter's result; the value is convert(a2) (get_bool_value and the thunks func_08BE9068 / func_08BF3BF8, each a smart-pointer virtual of a2); then the setter is
// tail called with (object, value). Branches the routes do not take (checked against the asm by hand): the virtual flag of the getter or of the setter
// (member_function). `setter_tagged_offset` is the offset of the setter's tagged word in this member (40 in all of these), its function
// field is 4 before it.
u32 getter_then_setter_value(Game &game, u32 self, u32 target_holder, u32 third, u32 setter_tagged_offset, u32 convert) {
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

// map_find(this, key): the map is {+4 the end node, +8 the root}, a node {+8 left, +12 right, +16 key}; a key is a pointer to the characters of
// a reference-counted string whose length is at key[-12]. Descends from the root to the lower bound (the last node not less than the key, going
// left from it), then returns it unless the key is less than it (then the end node this + 4). Strings compare by their common prefix first
// (memcmp), the lengths decide a tie. v0 = the node.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets, in find_by_key): in the descent a key shorter than the node's
// string (the slt picks the key's length at sp + 0 as the count), in the final check a bound shorter than the key (the count is the bound's length), a nonzero
// memcmp there (it replaces the length difference) and a key less than the bound (the end node stays the result; otherwise the bound replaces it).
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

// getter_then_setter_args(this, a1, target_holder, a3, t0) (branches the routes do not take, checked against the asm by hand: the virtual flag of the getter or of the setter,
// see member_function): getter = this[20] / this[24] called on *target_holder (a0 = the adjusted object, a1 = this[20], target_holder = *target_holder,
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

} // namespace

// func_XXXXXXXX (target setting): see target_setting_row.
GT_FUNCTION(0x0882EB50u, MOrganizer_window_max, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x088297A8u, text_08C9A2F8, 0x088294D0u, text_08C9A2B4, 0x0885E734u, 0x0885E728u, false, 8u});
}

// func_XXXXXXXX (target setting, bool): see target_setting_bool_row.
GT_FUNCTION(0x088343FCu, MOrganizer_pauseRace, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x088297A8u, text_08C9A2F8, 0x088294D0u, text_08C9A2B4, 0x0885EF78u, 0x0885EF5Cu, true, 4u});
}

GT_FUNCTION(0x08848EB8u, MRaceParameter_race_type, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D5A24u, 0x088D62FCu, false, 8u});
}

GT_FUNCTION(0x08848FC8u, MRaceParameter_start_type, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D5A14u, 0x088D6358u, false, 8u});
}

GT_FUNCTION(0x088490D8u, MRaceParameter_complete_type, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D5A04u, 0x088D63D4u, false, 8u});
}

GT_FUNCTION(0x088491E8u, MRaceParameter_finish_type, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D59F4u, 0x088D6204u, false, 8u});
}

GT_FUNCTION(0x08849518u, MRaceParameter_time_to_start, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D5958u, 0x088D5E70u, false, 8u});
}

GT_FUNCTION(0x0884996Cu, MRaceParameter_racers_max, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D5A70u, 0x088D5DA8u, false, 8u});
}

GT_FUNCTION(0x0884A8FCu, MRaceParameter_penalty_level, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x08847008u, text_08C9CBBC, 0x08846E50u, text_08C9CB80, 0x088D4CC4u, 0x088D4CB8u, false, 8u});
}

GT_FUNCTION(0x0884E180u, MCarDriverParameter_assist_tcs, Void, (Game &game, u32 out, u32 source, u32 n, u32 holder)) {
    target_setting_void(game, out, source, n, holder, {0x0884D660u, text_08C9D198, 0x0884D3D8u, text_08C9D158, 0x08896FECu, 0x08896FDCu, true, 4u});
}

GT_FUNCTION(0x08BC3FE4u, func_08BC3FE4, Word, (Game &game)) {
    return static_object_record_u32(game, data_08D76160, data_08D7649C, data_static_type_descriptor, methods_08CC5160);
}

// func_XXXXXXXX (getter, then setter with the value): see getter_then_setter_value.
GT_FUNCTION(0x08BF23A8u, Class_08CCE450_copy_value_via_accessors, Word, (Game &game, Ptr<Object_08BF23A8> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value(game, self, target_holder, third, 40u, 0x08BE9068u);
}

// func_XXXXXXXX (map find): see map_find.
GT_FUNCTION(0x08C00DB4u, find_by_key, Word, (Game &game, Ptr<Object_0896BF44> self, u32 key)) {
    return map_find(game, self, key);
}

GT_FUNCTION(0x08C03E9Cu, Class_08CCF368_call_getter_then_setter_2, Word, (Game &game, Ptr<Object_08BF23A8> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value(game, self, target_holder, third, 40u, 0x08B8C590u);
}

GT_FUNCTION(0x08C0A70Cu, Class_08CCF910_call_getter_then_setter, Word, (Game &game, Ptr<Object_08BF23A8> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value(game, self, target_holder, third, 40u, 0x08BE9068u);
}

GT_FUNCTION(0x08C1B954u, find_attribute_map_entry, Word, (Game &game, u32 self, u32 key)) {
    return map_find(game, self, key);
}

// func_XXXXXXXX (getter, then setter with arguments): see getter_then_setter_args.
GT_FUNCTION(0x08C29904u, Class_08CD41E0_call_getter_then_setter, Word, (Game &game, Ptr<Object_08C29904> self, u32 first, Ptr<Object_08C29904_2> target_holder, u32 third, u32 fourth)) {
    return getter_then_setter_args(game, self, first, target_holder, third, fourth);
}

GT_FUNCTION(0x08C2CF48u, Class_08CD4418_call_getter_then_setter, Word, (Game &game, Ptr<Object_08BF23A8> self, u32 target_holder, u32 third)) {
    return getter_then_setter_value(game, self, target_holder, third, 40u, 0x08BF3BF8u);
}

} // namespace gt::game
