// Structured rewrites of functions from 08A870C8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBB.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08A76AA0 on a stack slot, then calls the object at a0+0x14's vtable slot +0x38 with the slot (and a null
// object hits the 0x08A5BB7C check), and destroys the slot with 0x08A5B9EC.
GT_FUNCTION(0x08A870C8u, hFunctionObject_invoke_target_without_arguments, Word, (Game &game, Ptr<hFunctionObject> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    Holder_make_empty(game, address_of(local_0));
    const Ptr<Object_08A870C8_object> object = holder->target;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x38u, {object, address_of(local_0), 0u, 0u});
    return gt_core_holder_destroy(game, &local_0);
}

// Constructor: runs 0x08A76ACC(this, value), stores the float value at +0x14 and the vtable 0x08CBBF20 at +0; v0 = vtable.
GT_FUNCTION(0x08A876C8u, hFloat_construct, Word, (Game &game, Ptr<hFloat> self, float value)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->f14 = value;
    self->method_table = pointer_cast<Object_08A876C8_0>(methods_of_hFloat);
    return methods_of_hFloat;
}

// If dst != src, calls 0x08A781D4(dst, src) and copies the float at src+0x14 to dst+0x14 (f0 = it); returns dst.
GT_FUNCTION(0x08A877D0u, copy_tree_with_float_field, Word, (Game &game, Ptr<Object_08A877D0> dst, Ptr<Object_08A877D0_1> src)) {
    GT_FRAME(0x10u);
    if (dst != src) {
        assign_tree(game, pointer_cast<Object_08A5B8B0>(dst), pointer_cast<Object_08A5D888_1>(src));
        const float value = src->f14;
        dst->f14 = value;
    }
    return dst;
}

// Adds 1.0 to the float at self+0x14 (stored back), fills the slot with 0x08A87EEC(slot, f12), releases arg1 if it is
// not the slot (0x08A5BAD8(arg1, slot)), then destroys the slot (0x08A5B9EC).
GT_FUNCTION(0x08A88838u, increment_float_member_prefix, Word, (Game &game, Ptr<Object_08A88838> self, u32 arg1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const float value = self->f14 + 1.0f;
    self->f14 = value;
    adhoc_new_float_object(game, address_of(local_0), value);
    if (arg1 != address_of(local_0)) gt_core_holder_reset(game, arg1, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Subtracts 1.0 from the float at self+0x14 (stored back), fills the slot with 0x08A87EEC(slot, f12), releases arg1 if it
// is not the slot (0x08A5BAD8(arg1, slot)), then destroys the slot (0x08A5B9EC).
GT_FUNCTION(0x08A88894u, decrement_float_member_prefix, Word, (Game &game, Ptr<Object_08A88894> self, u32 arg1)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const float value = self->f14 - 1.0f;
    self->f14 = value;
    adhoc_new_float_object(game, address_of(local_0), value);
    if (arg1 != address_of(local_0)) gt_core_holder_reset(game, arg1, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Copies out = 0x08A76AB4(out, 0x08CF6ED8) then tail-calls 0x08A899F4(out, source).
GT_FUNCTION(0x08A89AA0u, hException_holder_from, Void, (Game &game, Ptr<u32> out, u32 source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    hException_take_or_empty(game, out, source);
}

// Constructor: calls 0x08A5CFB8(object, 0x08CF6FDC), sets vtable 0x08CD3438 at +0, 0x08A76ABC(object+0x18, value), then
// tail-calls 0x08A76ABC(object+0x1C, last).
GT_FUNCTION(0x08A8A214u, hElementVariable_construct_2, Word, (Game &game, Ptr<hElementVariable> object, Ptr<u32> value, Ptr<u32> last)) {
    {
        GT_FRAME(0x10u);
        hVariable_construct(game, pointer_cast<hVariable>(object), &g_empty_symbol);
        object->method_table = methods_of_hElementVariable;
        Holder_copy_3(game, object + 0x18u, value);
    }
    return Holder_copy_3(game, object + 0x1Cu, last);
}

// Constructor: calls 0x08A5CFB8(object, 0x08CF6FDC), sets vtable 0x08CD3438 at +0, 0x08A76ABC(object+0x18, value), then
// tail-calls 0x08A76ABC(object+0x1C, last).
GT_FUNCTION(0x08A8A278u, hElementVariable_construct, Void, (Game &game, Ptr<hElementVariable> object, Ptr<u32> value, Ptr<u32> last)) {
    {
        GT_FRAME(0x10u);
        hVariable_construct(game, pointer_cast<hVariable>(object), &g_empty_symbol);
        object->method_table = methods_of_hElementVariable;
        Holder_copy_3(game, object + 0x18u, value);
    }
    Holder_copy_3(game, object + 0x1Cu, last);
}

// Sets the vtable 0x08CD3438 at this+0, destroys the holders at this+0x1C and this+0x18 (0x08A5B9EC), then tail-calls
// 0x08A5D354(this).
GT_FUNCTION(0x08A8A690u, hElementVariable_destroy, Word, (Game &game, Ptr<hElementVariable> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_of_hElementVariable;
        gt_core_holder_destroy(game, self + 0x1Cu);
        gt_core_holder_destroy(game, address_of(self->element_value));
    }
    return hVariable_destroy_2(game, pointer_cast<hVariable>(self));
}

// Copies out = 0x08A76AB4(out, 0x08CF6ED8) then tail-calls 0x08A8ADC0(out, source).
GT_FUNCTION(0x08A8AE70u, func_08A8AE70, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A8ADC0_1> source)) {
    {
        GT_FRAME(0x10u);
        Holder_copy(game, out, &g_empty_holder);
    }
    assign_as_double(game, out, source);
}

} // namespace gt::game
