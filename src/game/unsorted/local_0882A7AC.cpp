// Functions that share the helpers of this file.
#include "gt/types/0899.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// Two bound member calls in a row (a1 holds both: function +0x14 / adjustment +0x18, function +0x1C / adjustment +0x20; an odd
// adjustment marks a virtual one): the first is called on a2 (+ the adjustment), the second on its result (+ its adjustment)
// with a0 as the argument. Answers a0.
u32 call_bound_pair(Game &game, u32 self, u32 bound, u32 base) {
    GT_FRAME(0x10u);
    const u32 first_adjust = word(game, bound + 0x18u);
    const u32 first_this = base + static_cast<u32>(static_cast<s32>(first_adjust) >> 1);
    const u32 first_function = word(game, bound + 0x14u);
    u32 first_target = first_function;
    if ((first_adjust & 1u) != 0u) first_target = word(game, word(game, first_this) + first_function);
    const u32 result = call_pointer(game, first_target, {first_this, first_function}).v0;
    const u32 second_adjust = word(game, bound + 0x20u);
    const u32 second_this = result + static_cast<u32>(static_cast<s32>(second_adjust) >> 1);
    u32 second_target = word(game, bound + 0x1Cu);
    if ((second_adjust & 1u) != 0u) second_target = word(game, word(game, second_this) + second_target);
    call_pointer(game, second_target, {self, second_this});
    return self;
}

// Descent of a binary tree (header at a0 + 4, root at +8, children at +0xC (smaller) and +8, key string at +0x10 whose length is the
// word before its data) for the lowest node whose key is not below the string a1 points at (compared by 0x08B36170 over the
// shorter length, then by length); the header when none.
u32 lower_bound_string(Game &game, u32 tree, u32 key_ref) {
    GT_FRAME(0x30u);
    u32 node = word(game, tree + 8u);
    u32 result = tree + 4u;
    if (node != 0u) {
        const u32 key = word(game, key_ref);
        do {
            const u32 text = word(game, node + 0x10u);
            const u32 length = word(game, text - 0xCu);
            const u32 key_length = word(game, key - 0xCu);
            const u32 shorter = key_length < length ? key_length : length;
            s32 order = static_cast<s32>(length - key_length);
            const u32 compared = gt_libc_memcmp(game, text, key, shorter);
            if (compared != 0u) order = static_cast<s32>(compared);
            if (order < 0) {
                node = word(game, node + 0xCu);
            } else {
                result = node;
                node = word(game, node + 8u);
            }
        } while (node != 0u);
    }
    return result;
}

// With a count (a2) > 0: 0x088297A8 fills a scratch handle in the frame and 0x088294D0 turns the object it names into a value (a null
// handle is reported by 0x08A5BB7C with 0x08C9A2F8); the scratch is released (0x08A5B9EC); the virtual `slot` of the object at *a3
// (null reported with 0x08C9A2B4) answers an argument, and `target` is called with (value, argument).
void lookup_then_call(Game &game, u32 source, s32 count, u32 list, u32 slot, u32 target) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, scratch_handle, 0u);
    if (count <= 0) return;
    {
        mOrganizer_holder_from(game, &scratch_handle, source);
    }
    const u32 handle = scratch_handle;
    if (handle == 0u) {
                          gt_core_null_object_check(game);
                      }
    const u32 value = func_088294D0(game, handle);
    gt_core_holder_destroy(game, &scratch_handle);
    const u32 object = word(game, list);
    if (object == 0u) {
                          gt_core_null_object_check(game);
                      }
    const u32 argument_value = call_pointer(game, word(game, word(game, object) + slot), {object}).v0;
    call_address(game, target, {value, argument_value});
}

u32 store_clamped_field(Game &game, u32 self, float base, float value) {
    put_float(game, self + 0x120u, value);
    float clamped = value;
    const float lower = float_at(game, self + 0x124u);
    if (value < lower) {
        clamped = lower;
        put_float(game, self + 0x120u, lower);
    }
    const float upper = float_at(game, self + 0x128u);
    if (upper < clamped) {
        clamped = upper;
        put_float(game, self + 0x120u, upper);
    }
    u32 flags = word(game, self + 0x13Cu);
    if (!(base == clamped)) {
        flags |= 0x60u;
        put(game, self + 0x13Cu, flags);
    }
    return (flags >> 5) & 1u;
}

} // namespace

GT_FUNCTION(0x0882A7ACu, MOrganizer_toPitStop, Void, (Game &game, u32, u32 source, s32 count, u32 list)) {
    lookup_then_call(game, source, count, list, 0x3Cu, 0x0885F66Cu);
}

GT_FUNCTION(0x0882AE18u, MOrganizer_noDispVehicleFlag, Void, (Game &game, u32, u32 source, s32 count, u32 list)) {
    lookup_then_call(game, source, count, list, 0x30u, 0x0885F004u);
}

GT_FUNCTION(0x0882B924u, MOrganizer_writebackCarParameterOutOfSession, Void, (Game &game, u32, u32 source, s32 count, u32 list)) {
    lookup_then_call(game, source, count, list, 0x3Cu, 0x0885EC98u);
}

GT_FUNCTION(0x0882BE60u, MOrganizer_setDriverDebugFlag, Void, (Game &game, u32, u32 source, s32 count, u32 list)) {
    lookup_then_call(game, source, count, list, 0x3Cu, 0x0885F028u);
}

GT_FUNCTION(0x0882BF00u, MOrganizer_setCrowdDebugFlag, Void, (Game &game, u32, u32 source, s32 count, u32 list)) {
    lookup_then_call(game, source, count, list, 0x3Cu, 0x0885F048u);
}

// Ratio of a0's +0x120 and the scale at +0x134 for the float argument f12 (added to the stored value), through 0x08B664A0; the
// result goes through store_clamped_field.
GT_FUNCTION(0x0899D174u, increase_value_snapped, Word, (Game &game, Ptr<Object_0899D174> self, float offset)) {
    GT_FRAME(0x20u);
    const float base = self->base;
    const float divisor = self->divisor;
    const float ratio = (base + offset) / divisor;
    const float answer = round_float(game, ratio);
    const float value = hot::psp_mul(divisor, answer);
    return store_clamped_field(game, self, base, value);
}

// As 0899D174 with the argument subtracted: f12 = (+0x120 - f12) / (+0x134), through 0x08B664A0 and store_clamped_field.
GT_FUNCTION(0x0899D214u, decrease_value_snapped, Word, (Game &game, Ptr<Object_0899D214> self, float offset)) {
    GT_FRAME(0x20u);
    const float base = self->base;
    const float divisor = self->f134;
    const float ratio = (base - offset) / divisor;
    const float answer = round_float(game, ratio);
    const float value = hot::psp_mul(divisor, answer);
    return store_clamped_field(game, self, base, value);
}

GT_FUNCTION(0x08B785BCu, parse_open_mode, Word, (Game &game, Ptr<u32> error_out, Ptr<Object_08B77F84_2> text, Ptr<u32> flags_out)) {
    u32 result = 0u;
    u32 access = 0u;
    u32 base = 0u;
    const u32 mode = sext(text->mode, 8);
    if (mode == 'r') {
        result = 4u;
        access = 0u;
        base = 0u;
    } else if (mode == 'w') {
        result = 8u;
        access = 1u;
        base = 0x600u;
    } else if (mode == 'a') {
        result = 0x108u;
        access = 1u;
        base = 0x208u;
    } else {
        *error_out = 0x16u;
        return 0u;
    }
    const u32 second = sext(text->second_char, 8);
    if (second != 0u && (second == '+' || sext(text->third_char, 8) == '+')) {
        access = 2u;
        result = 0x10u;
    }
    *flags_out = base | access;
    return result;
}

// Lowest tree node whose key is not below the key string (see lower_bound_string); answers the header when none.
GT_FUNCTION(0x08B93E98u, find_lower_bound_string_key, Word, (Game &game, Ptr<Object_0896BF44> tree, u32 key_ref)) {
    return lower_bound_string(game, tree, key_ref);
}

GT_FUNCTION(0x08BAEE1Cu, find_string_lower_bound, Word, (Game &game, Ptr<Object_0896BF44> tree, u32 key_ref)) {
    return lower_bound_string(game, tree, key_ref);
}

GT_FUNCTION(0x08C039F0u, Class_08CCF3F8_call_bound_member_pair, Word, (Game &game, u32 self, Ptr<Object_08C039F0_1> bound, u32 base)) {
    return call_bound_pair(game, self, bound, base);
}

// Class_08CCF3F8_call_bound_member_pair with other constants:
GT_FUNCTION(0x08C08B34u, Class_08CCF820_call_bound_member_pair, Word, (Game &game, u32 self, Ptr<Object_08C039F0_1> bound, u32 base)) {
    return call_bound_pair(game, self, bound, base);
}

GT_FUNCTION(0x08C1568Cu, Class_08CD0308_call_bound_method_pair, Word, (Game &game, u32 self, Ptr<Object_08C039F0_1> bound, u32 base)) {
    return call_bound_pair(game, self, bound, base);
}

// Same lower-bound descent as 0x08B93E98 (see lower_bound_string).
GT_FUNCTION(0x08C1B7ACu, func_08C1B7AC, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_ref)) {
    return lower_bound_string(game, tree, key_ref);
}

// Same lower-bound descent as 0x08B93E98 (see lower_bound_string).
GT_FUNCTION(0x08C1BAF8u, lower_bound_string_for_erase_range_2, Word, (Game &game, Ptr<Object_0896BF44> tree, Ptr<u32> key_ref)) {
    return lower_bound_string(game, tree, key_ref);
}

GT_FUNCTION(0x08C29E44u, Class_08CD4228_call_bound_pair, Word, (Game &game, u32 self, Ptr<Object_08C039F0_1> bound, u32 base)) {
    return call_bound_pair(game, self, bound, base);
}

} // namespace gt::game
