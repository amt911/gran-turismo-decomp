// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void build_static_once(Game &game, u32 guard, u32 storage, u32 vtable) {
    if (u8_at(game, guard) != 0u) return;
    if (static_cast<u32>(cxa_guard_acquire(game, guard)) == 0u) return;
    put(game, storage, vtable);
    cxa_guard_release(game, guard);
}

enum class Field { UnsignedHalf, SignedHalf, SignedByte, Word };

// The four `object->slot()` then divide shapes. The object is `*a3` (a null one calls the assert), the virtual `slot` is
// called on it twice around the read of the field at self+0x14; the field is divided by the second answer, and the quotient
// (or remainder) goes to `callee` as an out-parameter at the frame's sp, which is then copied to `out` (a1) unless `out` is
// the frame itself, and `release` runs on the frame. A zero divisor leaves HI/LO unspecified on the PSP; drafted as 0.
u32 divide_field_by_virtual(Game &game, u32 self, u32 out, u32 pointer, u32 guard, u32 slot, Field field, bool is_signed, bool remainder, u32 callee) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, sp, 0u);

    u32 object = word(game, pointer);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_virtual(game, object, slot, {object});

    object = word(game, pointer);
    u32 numerator = 0u;
    switch (field) {
    case Field::UnsignedHalf: numerator = u16_at(game, self + 0x14u); break;
    case Field::SignedHalf: numerator = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (self + 0x14u))))); break;
    case Field::SignedByte: numerator = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (self + 0x14u))))); break;
    case Field::Word: numerator = word(game, self + 0x14u); break;
    }
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 answer = call_virtual(game, object, slot, {object}).v0;

    const u32 divisor = answer;
    // Allegrex by zero: the remainder is the dividend; the quotient is -1, or 1 for a negative signed dividend.
    u32 result = remainder ? numerator : (is_signed && static_cast<s32>(numerator) < 0 ? 1u : 0xFFFFFFFFu);
    if (divisor != 0u) {
        if (is_signed) {
            const s32 n = static_cast<s32>(numerator);
            const s32 d = static_cast<s32>(divisor);
            if (d == -1) {
                result = remainder ? 0u : 0u - numerator;
            } else {
                result = static_cast<u32>(remainder ? n % d : n / d);
            }
        } else {
            result = remainder ? numerator % divisor : numerator / divisor;
        }
    }
    call_address(game, callee, {address_of(sp), result});
    if (out != address_of(sp)) (void)gt_core_holder_reset(game, out, sp);
    return gt_core_holder_destroy(game, &sp);
}

} // namespace

// 0x0887EA84: builds the sub-object at +0x70 of a0 from a fresh object, then the function-local static at 0x08D75DF0.
GT_FUNCTION(0x0887EA84u, func_0887EA84, Void, (Game &game, Ptr<Object_0887E8F0> self, Ptr<u8> name, u32 index)) {
    {
        GT_FRAME(0x20u);
        Class_08CBF710_construct_2(game, pointer_cast<Object_08854CAC>(self), name, index);
        self->method_table = methods_08CC10C8;
        const Ptr<Object_0886AAA4_1> obj = static_cast<u32>(operator_new(game, 0x14u));
        construct_member_and_static_handle(game, pointer_cast<Object_08880468>(obj));
        self->member = obj;
        build_static_once(game, &g_replacement_object_is_ready, &g_replacement_object_methods, methods_08CC1100);
        self->table = pointer_cast<Object_08BA458C>(&g_replacement_object_methods);
    }
    attach_child_by_kind(game, pointer_cast<Object_0886A9C0>(self), self->member);
}

// 0x088844E0: builds the sub-object at +0xC of a0, then the function-local static at 0x08D75E40; tail call with 0.
GT_FUNCTION(0x088844E0u, construct_with_four_override_values, Word, (Game &game, Ptr<Object_08881A4C> self)) {
    {
        GT_FRAME(0x20u);
        func_0887E1E0(game, pointer_cast<Object_0887E1B0>(self));
        self->method_table = methods_08CC1460;
        const Ptr<Object_088737EC> obj = static_cast<u32>(operator_new(game, 0x1980u));
        reset_records_for_constructed_object(game, obj);
        self->first_table = obj;
        build_static_once(game, &g_override_node_is_ready, &g_override_node, methods_08CC14C0);
        self->helper = pointer_cast<Object_08882928_helper>(&g_override_node);
    }
    return set_four_override_values(game, pointer_cast<Object_088824F8>(self), 0u);
}

// 0x08A5FE6C: unsigned word field over the virtual slot +0x4C; quotient to 0x08A5FA8C.
GT_FUNCTION(0x08A5FE6Cu, divide_value, Word, (Game &game, Ptr<Object_08A5FE6C> self, u32 out, u32, Ptr<Object_08A5FE6C_3> pointer)) {
    return divide_field_by_virtual(game, self, out, pointer, text_08CB00F8, 0x4Cu, Field::Word, false, false, 0x08A5FA8Cu);
}

} // namespace gt::game
