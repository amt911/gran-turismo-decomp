// Structured rewrites of functions from 08A55420 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, source, other): builds a 16-byte handle on the stack from the value in `other` (+0x1C, or through the handle at
// +0x18) and the count at source+0x38, hands it to self through 0x08A76ABC, releases it and returns self.
GT_FUNCTION(0x08A55420u, stString_load_string_value, Word, (Game &game, Ptr<stString> self, Ptr<Object_08A55420_1> source, Ptr<Object_08A55420_2> other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    u32 count = source->f38;
    Ptr<u8> value = 0u;
    if (count != 0u) {
        value = other->f1C;
        if (value == 0u) {
            const Ptr<Object_08A55420_handle> handle = other->handle;
            if (handle == 0u) {
                gt_core_null_object_check(game);
                count = source->f38;
            }
            value = handle->fC;
        }
    }
    make_holder_from_source(game, address_of(local_0), value, count, 0x10u);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

// (self, arg1, arg2): tail-calls the handler in self+0x14's method at vtable+0x144 with (handler, self, arg1, arg2).
GT_FUNCTION(0x08A565C0u, set_member, Void, (Game &game, Ptr<Object_08A54104_1> self, u32 arg1, u32 arg2)) {
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5623C_table> vtable = object->method_table;
    call_address(game, vtable->set_member_method, {object, self, arg1, arg2});
}

// (self, arg1, arg2): tail-calls the handler in self+0x14's method at vtable+0x134 with (handler, self, arg1, arg2).
GT_FUNCTION(0x08A5670Cu, set_element_2, Word, (Game &game, Ptr<Object_08A54104_1> self, u32 arg1, u32 arg2)) {
    const Ptr<Object_08A56358_result> object = self->object_ref;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A5623C_table> vtable = object->method_table;
    return call_table(game, vtable, 0x134u, {object, self, arg1, arg2}).v0;
}

// (object, slot): when the handler at object+0x14 answers non-zero at vtable+0x164, fills a stack record from the object in
// `slot` (vtable+0x5C), passes it to 0x08A566A8 and releases it; returns 1 if 0x08A566A8 answered non-zero, else 0.
GT_FUNCTION(0x08A56DDCu, stRecord_has_key, Word, (Game &game, Ptr<Object_08A54104_1> object, Ptr<Object_08A56DDC_1> slot)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A56358_result> handler = object->object_ref;
    if (handler == 0u) gt_core_null_object_check(game);
    const u32 probe = call_virtual(game, handler, 0x164u, {handler}).v0;
    if (probe == 0u) {
        return 0u;
    }
    const u32 second = slot->f0;
    if (second == 0u) gt_core_null_object_check(game);
    call_virtual(game, second, 0x5Cu, {address_of(local_0), second});
    const u32 answered = has_key(game, object, address_of(local_0));
    Symbol_release(game, &local_0);
    return answered != 0u ? 1u : 0u;
}

// (self): if self's virtual at +0x28 answers non-zero, wraps self into a stack record and returns the result of the
// wrapped object's virtual at +0x40; otherwise returns 0x08A76DC8(self)'s 64-bit result.
GT_FUNCTION(0x08A57264u, stRecord_to_int64, DoubleWord, (Game &game, Ptr<Object_08A54104_1> self)) {
    u32 result = 0u;
    u32 result_high = 0u;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        const u32 found = call_virtual(game, self, 0x28u, {self}).v0;
        if (found != 0u) {
            build_held_value_from_object(game, pointer_cast<stArray>(&local_0), self);
            const u32 wrapped = local_0;
            if (wrapped == 0u) gt_core_null_object_check(game);
            const GuestResult both = call_virtual(game, wrapped, 0x40u, {wrapped});
            result = both.v0;
            result_high = both.v1;
            gt_core_holder_destroy(game, &local_0);
        } else {
            const u64 both_2 = hObject_to_int64(game);
            result = static_cast<u32>(both_2);
            result_high = static_cast<u32>(both_2 >> 32);
        }
    }
    return pair(result, result_high);
}

// (self): like 08A57264 with the wrapped object's virtual at +0x50 and 0x08A76DEC(self) on the zero path.
GT_FUNCTION(0x08A574A8u, stRecord_to_uint64, DoubleWord, (Game &game, Ptr<Object_08A54104_1> self)) {
    u32 result = 0u;
    u32 result_high = 0u;
    {
        GT_FRAME(0x20u);
        GT_LOCAL(u32, local_0, 0u);
        const u32 found = call_virtual(game, self, 0x28u, {self}).v0;
        if (found != 0u) {
            build_held_value_from_object(game, pointer_cast<stArray>(&local_0), self);
            const u32 wrapped = local_0;
            if (wrapped == 0u) gt_core_null_object_check(game);
            const GuestResult both = call_virtual(game, wrapped, 0x50u, {wrapped});
            result = both.v0;
            result_high = both.v1;
            gt_core_holder_destroy(game, &local_0);
        } else {
            const u64 both_2 = hObject_to_uint64(game);
            result = static_cast<u32>(both_2);
            result_high = static_cast<u32>(both_2 >> 32);
        }
    }
    return pair(result, result_high);
}

// (self): if self's virtual at +0x28 answers non-zero, wraps self and returns the wrapped object's virtual at +0x54 as a
// float; otherwise returns 0x08A76DF8(self)'s float.
GT_FUNCTION(0x08A57548u, stRecord_to_float, Float, (Game &game, Ptr<Object_08A54104_1> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    float result = 0.0f;
    const u32 found = call_virtual(game, self, 0x28u, {self}).v0;
    if (found == 0u) {
        result = hObject_to_float(game);
    } else {
        build_held_value_from_object(game, pointer_cast<stArray>(&local_0), self);
        const Ptr<Object_08A57548_record> record = local_0;
        if (record == 0u) gt_core_null_object_check(game);
        result = call_pointer(game, record->method_table->f54, {record}).f0;
        gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

// (self, first, second, third): runs 0x08A76ACC(self), sets self's vtable to 0x08CB7730, stores first and second through
// 0x08A52A98 at self+0x14 and 0x08A56010 at self+0x18, and third at self+0x1C.
GT_FUNCTION(0x08A57714u, stRecord_construct, Void, (Game &game, Ptr<Object_08A54104_1> self, Ptr<u32> first, u32 second, u32 third)) {
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = pointer_cast<Object_08A56CD8_table>(methods_of_stRecord);
    func_08A52A98(game, address_of(self->object_ref), first);
    func_08A56010(game, self + 0x18u, second);
    self->f1C = third;
}

// (self, -, mode, extra): returns 2; when mode is 2, fetches a handle with 0x08A57854, calls the object at word(extra)'s
// virtual +0x3C, passes handle, that result and extra+4 to 0x08A5670C and releases the handle.
GT_FUNCTION(0x08A57894u, adhoc_init_254118_setElement, Word, (Game &game, u32, u32 source, u32 mode, Ptr<Object_08A57894_3> extra)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    if (mode == 2u) {
        stRecord_holder_from_2(game, &local_0, source);
        const Ptr<Object_08A54104_1> handle = local_0;
        if (handle == 0u) gt_core_null_object_check(game);
        const u32 object = extra->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 answer_2 = call_virtual(game, object, 0x3Cu, {object}).v0;
        const u32 answer = answer_2;
        set_element_2(game, handle, answer, extra + 4u);
        return gt_core_holder_destroy(game, &local_0);
    }
    return 2u;
}

// (self, -, mode, argument_slot): returns 1; when mode is 1, fetches a holder with 0x08A57854, calls the object at
// word(argument_slot)'s virtual +0x5C into a stack record, copies it to self through 0x08A56630 and drops the temporaries.
GT_FUNCTION(0x08A57BD4u, adhoc_init_254118_getMember, Word, (Game &game, u32 self, u32 source, u32 mode, Ptr<Object_08A57BD4_3> argument_slot)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    if (mode != 1u) return 1u;
    stRecord_holder_from_2(game, &local_4, source);
    const Ptr<Object_08A56630_1> holder = local_4;
    if (holder == 0u) gt_core_null_object_check(game);
    const u32 node = argument_slot->f0;
    if (node == 0u) gt_core_null_object_check(game);
    call_virtual(game, node, 0x5Cu, {address_of(local_0), node});
    get_member(game, pointer_cast<Object_08A54104_1>(&local_8), holder, address_of(local_0));
    if (self != address_of(local_8)) gt_core_holder_reset(game, self, local_8);
    gt_core_holder_destroy(game, &local_8);
    Symbol_release(game, &local_0);
    return gt_core_holder_destroy(game, &local_4);
}

} // namespace gt::game
