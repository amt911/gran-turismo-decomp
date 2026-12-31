// Functions from 08868000 on, in address order.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08869220(object = self, b = kept): the tail jump queue_or_run_command(object + 0x1B0, b, 1, 0).
GT_FUNCTION(0x08869220u, func_08869220, Void, (Game &game, Ptr<Object_08869220> self, u32 kept)) {
    queue_or_run_command(game, address_of(self->command), kept, 1u, 0u);
}

// 0x08869230: tail call 0x0886A074(self + 0x1B0, text, 1).
GT_FUNCTION(0x08869230u, func_08869230, Void, (Game &game, Ptr<Object_08869230> self, u32 text)) {
    queue_or_set_source_text(game, address_of(self->source_text), text, 1u);
}

GT_FUNCTION(0x0886923Cu, func_0886923C, Void, (Game &)) {
}

GT_FUNCTION(0x08869244u, func_08869244, Void, (Game &game, Ptr<Object_08869244> self, Ptr<u8> src)) {
    func_08869E60(game, address_of(self->f1B0), src);
}

// forward_add rows
GT_FUNCTION(0x0886924Cu, func_0886924C, Void, (Game &game, Ptr<Object_08869148> self, Ptr<Object_0886924C_1> a1)) {
    func_08869EF0(game, address_of(self->f1B0), a1);
}

// 0x220 (0x088692E8, a0 = object): sets a 0x1000-byte allocation up around the object's +0x74 / +0x1B0 halves through
// the 0x0886xxxx helpers and goes on in 0x08869D58 with +0x1B0.
GT_FUNCTION(0x088692E8u, set_up_child_objects, Word, (Game &game, Ptr<Object_08869254> self)) {
    const Ptr<Object_08869D04> target = address_of(self->f1B0);
    {
        GT_FRAME(0x10u);
        func_0887BD88(game, 0x1000u);
        create_and_start_child_objects(game, self);
        func_08869D40(game, target);
        func_08869F64(game, target, 2u, 1u);
        func_0887ACB0(game, address_of(self->f74), 1u, 0u, 0u);
        func_0887ACD0(game, address_of(self->f74), address_of(self->f80));
        func_08869D04(game, target, address_of(self->f90));
        func_08869D10(game, target, address_of(self->f28));
        func_08869D1C(game, target, address_of(self->name));
        set_first_child_and_notify(game, pointer_cast<Object_08869CCC>(target), self->first_child);
        set_second_child_and_notify(game, pointer_cast<Object_08869CCC>(target), self->second_child);
        func_08869D28(game, target, address_of(self->f74));
        func_08869E60(game, target, text_08C9F630);
    }
    return func_08869D58(game, target);
}

// func_088693C4(object = self, value = flag): the low byte of flag goes to object[0x1C4]. v0 untouched.
GT_FUNCTION(0x088693C4u, func_088693C4, Void, (Game &game, Ptr<Object_088693C4> self, u32 flag)) {
    self->f1C4 = flag;
}

GT_FUNCTION(0x08869C48u, func_08869C48, Void, (Game &)) {
}

GT_FUNCTION(0x08869C50u, func_08869C50, Void, (Game &)) {
}

GT_FUNCTION(0x08869C58u, func_08869C58, Void, (Game &)) {
}

GT_FUNCTION(0x08869C60u, func_08869C60, Word, (Game &game, Ptr<Object_08869C60> self)) {
    return func_0886B42C(game, address_of(self->f4->f4238));
}

// 0x08C76328 (self = base, new_value = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - new_value and new_value = new_value - *self (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (self = holder, new_value = value): store new_value at +0 of the object the word at self+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
GT_FUNCTION(0x08869CCCu, set_first_child_and_notify, Void, (Game &game, Ptr<Object_08869CCC> self, Ptr<Object_08869CCC_1> new_value)) {
    const Ptr<Object_08869CCC_object> object = self->f4;  // lw v0, 4(self)
    object->first_child = new_value;                    // sw new_value, 0(v0)
    // lw self, 4(self) runs after the store, so the holder's +4 is read again: the store may alias it.
    const Ptr<Object_08869CCC_object> target = self->f4;
    const Ptr<Object_08869CCC_1> value = target->first_child;  // lw a2, 0(self): reads back what was just stored
    set_child_and_notify_listeners(game, address_of(target->child_listeners), 0u, value);
}

// 0x08C76328 (self = base, new_value = from, a2 = to, a3 = object): a3 = *a3, t0 = word(a3 - 0xC),
// a2 = a2 - new_value and new_value = new_value - *self (the subtraction sits in the `j`'s delay slot), then 0x08C75FF8.
// 0x08869CCC (self = holder, new_value = value): store new_value at +0 of the object the word at self+4 points to, then
// 0x0886C12C(object + 0x4238, 0, the stored word); v0 = that object.
// 0x08869CE8: the same with the store and the value at +4 of that object and new_value = 1. The asm reloads
// self from the holder (`lw self, 4(self)` after the store, in the same order), so when the store lands on
// the holder's own +4 word the callee gets the stored value's object, not the first one.
GT_FUNCTION(0x08869CE8u, set_second_child_and_notify, Void, (Game &game, Ptr<Object_08869CCC> self, Ptr<Object_08869CCC_1> new_value)) {
    const Ptr<Object_08869CCC_object> first = self->f4;
    first->second_child = new_value;
    const Ptr<Object_08869CCC_object> object = self->f4;  // reloaded after the store, as the asm does
    const Ptr<Object_08869CCC_1> value = object->second_child;
    set_child_and_notify_listeners(game, address_of(object->child_listeners), 1u, value);
}

GT_FUNCTION(0x08869D04u, func_08869D04, Void, (Game &game, Ptr<Object_08869D04> self, Ptr<Object_08869D04_1> value)) {
    func_0886AF24(game, address_of(self->f4->entry_table), value);
}

GT_FUNCTION(0x08869D10u, func_08869D10, Void, (Game &game, Ptr<Object_08869D04> self, Ptr<Object_08869D10_1> value)) {
    func_0886B098(game, address_of(self->f4->entry_table), value);
}

GT_FUNCTION(0x08869D1Cu, func_08869D1C, Void, (Game &game, Ptr<Object_08869D04> self, Ptr<Object_08869D1C_1> value)) {
    func_0886AF3C(game, address_of(self->f4->entry_table), value);
}

GT_FUNCTION(0x08869D28u, func_08869D28, Void, (Game &game, Ptr<Object_08869D04> self, Ptr<Object_08869D28_1> value)) {
    func_0886B074(game, address_of(self->f4->entry_table), value);
}

GT_FUNCTION(0x08869D34u, func_08869D34, Word, (Game &game, Ptr<Object_08869D34> self, u32 value)) {
    return func_0886AF48(game, address_of(self->f4->f4238), value);
}

GT_FUNCTION(0x08869D40u, func_08869D40, Void, (Game &game, Ptr<Object_08869D04> self)) {
    create_children_on_demand(game, address_of(self->f4->entry_table));
}

GT_FUNCTION(0x08869D4Cu, func_08869D4C, Word, (Game &game, Ptr<Object_08869D4C> self)) {
    return func_0886AF54(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869DD8u, func_08869DD8, Void, (Game &game, u32)) {
    func_0886AFC0(game);
}

// fill_record_from_text with other constants:
GT_FUNCTION(0x08869DE4u, run_next_script_line_3, Word, (Game &game, Ptr<Object_08869DE4> self)) {
    GT_FRAME(0x10u);
    return run_next_script_line_2(game, address_of(self->f4->f8));
}

GT_FUNCTION(0x08869E04u, func_08869E04, Word, (Game &game, Ptr<Object_08869E04> self)) {
    return func_08875100(game, self->f4 + 0x8u);
}

// True when either of the two checks on the member at +0x4238 succeeds.
GT_FUNCTION(0x08869E10u, is_either_member_check_true, Word, (Game &game, Ptr<Object_08869E10> self)) {
    GT_FRAME(0x10u);
    u32 result = 1u;
    if (func_0886BAEC(game, address_of(self->f4->f4238)) == 0u)
        result = func_0886B120(game, address_of(self->f4->f4238)) != 0u ? 1u : 0u;
    return result;
}

// 0x08869E60: tail call 0x0886B30C(*(self + 4) + 0x4238).
GT_FUNCTION(0x08869E60u, func_08869E60, Void, (Game &game, Ptr<Object_08869D04> self, Ptr<u8> src)) {
    func_0886B30C(game, address_of(self->f4->entry_table), src);
}

GT_FUNCTION(0x08869E6Cu, func_08869E6C, Word, (Game &game, Ptr<Object_08869E6C> self)) {
    return func_0886B31C(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869E78u, func_08869E78, Word, (Game &game, Ptr<Object_08869E78> self)) {
    return func_0886B338(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869EA8u, func_08869EA8, Word, (Game &game, Ptr<Object_08869EA8> self, u32 index)) {
    return func_0886B010(game, address_of(self->f4->f4238), index);
}

GT_FUNCTION(0x08869EB4u, func_08869EB4, Word, (Game &game, Ptr<Object_08869EB4> self, u32 index)) {
    return func_0886B010(game, address_of(self->f4->f4238), index);
}

GT_FUNCTION(0x08869EC0u, func_08869EC0, Word, (Game &game, Ptr<Object_08869D04> self, u32 index)) {
    return func_0886B038(game, address_of(self->f4->entry_table), index);
}

GT_FUNCTION(0x08869ECCu, func_08869ECC, Word, (Game &game, Ptr<Object_08869D04> self, u32 index)) {
    return func_0886B060(game, address_of(self->f4->entry_table), index);
}

GT_FUNCTION(0x08869ED8u, func_08869ED8, Word, (Game &game, Ptr<Object_08869ED8> self, u32 index)) {
    return func_0886B060(game, address_of(self->f4->f4238), index);
}

GT_FUNCTION(0x08869EE4u, func_08869EE4, Void, (Game &game, Ptr<Object_08869EE4> owner, u32 first, u32 second)) {
    func_0886B0B0(game, address_of(owner->f4->f4238), first, second);
}

GT_FUNCTION(0x08869EF0u, func_08869EF0, Void, (Game &game, Ptr<Object_08869CCC> self, Ptr<Object_0886924C_1> a1)) {
    func_0886B344(game, address_of(self->f4->child_listeners), a1);
}

GT_FUNCTION(0x08869EFCu, func_08869EFC, Word, (Game &game, Ptr<Object_08869EFC> self, u32 value)) {
    return func_0886B35C(game, address_of(self->f4->f4238), value);
}

GT_FUNCTION(0x08869F08u, func_08869F08, Word, (Game &game, Ptr<Object_08869F08> self, u32 value)) {
    return func_08875114(game, address_of(self->f4->f8), value);
}

GT_FUNCTION(0x08869F14u, is_flag_bit_set_3, Word, (Game &game, Ptr<Object_08869F14> self, u32 value)) {
    GT_FRAME(0x10u);
    return is_flag_bit_set(game, address_of(self->f4->f4238), value);
}

GT_FUNCTION(0x08869F44u, forward_indexed_member_call, Word, (Game &game, Ptr<Object_08869F44> self, u32 index)) {
    GT_FRAME(0x10u);
    return func_0886B4E8(game, address_of(self->f4->f4238), index);
}

// Forwards to 0886B510 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x08869F74u, func_08869F74, Word, (Game &game, Ptr<Object_08869F74> self, u32 index, u32 limit, u32 wrap)) {
    const Ptr<Object_0886B510> member = address_of(self->f4->f4238);
    return increment_bounded_counter(game, member, index, limit & 0xFFFFu, wrap & 0xFFu);
}

// Forwards to 0886B548 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x08869F88u, func_08869F88, Word, (Game &game, Ptr<Object_08869F88> self, u32 index, u32 limit, u32 wrap)) {
    const Ptr<Object_0886B548> member = address_of(self->f4->f4238);
    return decrement_bounded_counter(game, member, index, limit & 0xFFFFu, wrap & 0xFFu);
}

// Forwards to 0886B0D4 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x08869F9Cu, func_08869F9C, Word, (Game &game, Ptr<Object_08869F9C> self, u32 a1)) {
    const Ptr<Object_0886B0D4> member = address_of(self->f4->f4238);
    return func_0886B0D4(game, member, a1 & 0xFFu);
}

GT_FUNCTION(0x08869FACu, func_08869FAC, Word, (Game &game, Ptr<Object_08869FAC> self)) {
    GT_FRAME(0x10u);
    return func_0886B0E0(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869FCCu, func_08869FCC, Word, (Game &game, Ptr<Object_08869FCC> self, float value)) {
    return func_0886B0EC(game, address_of(self->f4->f4238), value);
}

GT_FUNCTION(0x08869FD8u, func_08869FD8, Float, (Game &game, Ptr<Object_08869FD8> self)) {
    return get_value_unless_flagged(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869FE4u, func_08869FE4, Float, (Game &game, Ptr<Object_08869FE4> self)) {
    return func_0886B114(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869FF0u, func_08869FF0, Word, (Game &game, Ptr<Object_08869FF0> self)) {
    return func_0886BC7C(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x08869FFCu, func_08869FFC, Float, (Game &game, Ptr<Object_08869FFC> self)) {
    return func_0886B580(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x0886A008u, func_0886A008, Float, (Game &game, Ptr<Object_0886A008> self)) {
    return func_0886B598(game, address_of(self->f4->f4238));
}

// Forwards to 0886B9A4 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x0886A014u, func_0886A014, Word, (Game &game, Ptr<Object_0886A014> self, Ptr<u8> first_filter, Ptr<u8> second_filter)) {
    return func_0886B9A4(game, address_of(self->f4->f4238), first_filter, second_filter);
}

// Forwards to 0886B9A4 on the member at +0x4238 of the object's field 4.
GT_FUNCTION(0x0886A020u, func_0886A020, Word, (Game &game, Ptr<Object_0886A020> self, Ptr<u8> first_filter, Ptr<u8> second_filter)) {
    return func_0886B9A4(game, address_of(self->f4->f4238), first_filter, second_filter);
}

GT_FUNCTION(0x0886A02Cu, func_0886A02C, Word, (Game &game, Ptr<Object_0886A02C> self)) {
    return func_0886B2F4(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x0886A038u, func_0886A038, Word, (Game &game, Ptr<Object_0886A038> self)) {
    return func_0886B2F4(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x0886A044u, func_0886A044, Word, (Game &game, Ptr<Object_0886A044> self)) {
    return func_08875120(game, address_of(self->f4->f8));
}

GT_FUNCTION(0x0886A050u, func_0886A050, Word, (Game &game, Ptr<Object_0886A050> self)) {
    return func_08875128(game, address_of(self->f4->f8));
}

GT_FUNCTION(0x0886A05Cu, func_0886A05C, Word, (Game &game, Ptr<Object_0886A05C> self)) {
    return func_08875130(game, address_of(self->f4->f8));
}

GT_FUNCTION(0x0886A068u, func_0886A068, Word, (Game &game, Ptr<Object_0886A068> self)) {
    return func_0886B420(game, address_of(self->f4->f4238));
}

GT_FUNCTION(0x0886A280u, func_0886A280, Void, (Game &game, Ptr<Object_08869D04> self, float step)) {
    process_queued_messages(game, self->f4, step);
}

// Under the lock, whether the 128-entry ring is not full.
GT_FUNCTION(0x0886A288u, has_ring_space, Word, (Game &game, Ptr<Object_0886A288> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886A288_owner> owner = self->owner;
    const u32 lock = owner + 0x4210u;
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_0886A288_ring> ring = address_of(owner->ring);
    const u32 next = (ring->f4200 + 1u) & 0x7Fu;
    const u32 pending = ring->tail ^ next;
    gt_libc_page_heap_heap_unlock(game, lock);
    return pending != 0u ? 1u : 0u;
}

// 0x0886A464 (a0 = self, a1 = an argument kept for 0x08B7C830, flag_word = a flag byte, a3 = a value): with a zero flag the function
// is a tail call to 0x088750AC(self[4] + 8). Otherwise it locks self[4]+0x4210 through 0x08B344E0, takes the 16-bit index at
// self[4]+0x420C and the tag at +0x420E, picks element self[4]+0xC+index*0x84: when the tag differs from (index+1)&0x7F its
// byte +4 is cleared, 0x08B7C830(byte +5, a1, 0x7E) runs, a3 goes to its first word and the index advances; then it tail calls
// 0x08B3457C(lock).
GT_FUNCTION(0x0886A464u, queue_or_run_command, Void, (Game &game, Ptr<Object_0886A464> self, Ptr<u8> kept, u32 flag_word, u32 value)) {
    GT_FRAME(0x20u);
    const u32 flag = flag_word & 0xFFu;
    if (flag == 0u) {
        frame.close();
        run_commands_and_notify_2(game, address_of(self->base->f8), kept);
        return;
    }
    const Ptr<Object_0886A464_base> base = self->base;
    const u32 lock = base + 0x4210u;
    const Ptr<Object_0886A464_record> record = address_of(base->record);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 index = record->index;
    const u32 tag = record->f4202;
    const Ptr<Object_0886A464_element> element = record + (index << 7) + (index << 2);
    const u32 next = (index + 1u) & 0x7Fu;
    if (tag != next) {
        element->f4 = 0u;
        libc_strncpy(game, address_of(element->kept), kept, 0x7Eu);
        element->f0 = value;
        record->index = next;
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

// 0886A538: clears the object's header, zeroes 0x80 records of 0x84 bytes (byte +0x83), runs the two setup calls and tail-calls 0886AF48.
GT_FUNCTION(0x0886A538u, Class_08CBF6C0_construct, Word, (Game &game, Ptr<Object_0886A538> self)) {
    const Ptr<Object_0886AF24> inner = self + 0x4238u;
    {
        GT_FRAME(0x10u);
        self->f0 = 0u;
        self->f4 = 0u;
        construct_new_into_slot(game, address_of(self->f8), inner);
        put16(game, self + 0x420Cu, 0u);
        put16(game, self + 0x420Eu, 0u);
        LightMutex_create(game, self + 0x4210u);
        for (u32 k = 0; k < 0x80u; ++k) put8(game, self + 0xCu + k * 0x84u + 0x83u, 0u);
        func_0886CE44(game, inner);
        put(game, self + 0x4240u, methods_08CBF6C0);
    }
    return func_0886AF48(game, inner, self + 0x4240u);
}

// Constructor of the object at a0: clears its head words and the 0x80 flags at +0x83 (stride 0x84), calls 0x08875038 and 0x08B28DCC on its
// parts, sets the vtable 0x08CBF6C0 at +0x4240, then tail calls 0x0886AF48(+0x4238, +0x4240).
GT_FUNCTION(0x0886A5C8u, Class_08CBF6C0_construct_2, Void, (Game &game, Ptr<Object_0886A5C8> self)) {
    {
        GT_FRAME(0x10u);
        self->f0 = 0u;
        self->f4 = 0u;
        construct_new_into_slot(game, address_of(self->f8), self + 0x4238u);
        self->f420C = 0u;
        self->f420E = 0u;
        LightMutex_create(game, address_of(self->mutex));
        Ptr<Object_0886A5C8_flag> flag = address_of(self->fC);
        for (u32 i = 0u; i < 0x80u; ++i) {
            flag->f83 = 0u;
            ++flag;
        }
        func_0886CE44(game, self + 0x4238u);
        self->mutex.channel.head = pointer_cast<Object_08B34748_answer>(methods_08CBF6C0);
    }
    func_0886AF48(game, self + 0x4238u, self + 0x4240u);
}

// 0x0886A7B0 (a0 = object): sub = object + 0x4238; 0x0886BFC0(sub); word +0x4240 = 0x08CBF6E8; 0x0886D88C(sub); 0x08B28DC4(object + 0x4210);
// tail call 0x08875138(object + 8).
GT_FUNCTION(0x0886A7B0u, func_0886A7B0, Void, (Game &game, Ptr<Object_0886A7B0> self)) {
    const Ptr<Object_0886AF24> sub = address_of(self->sub);
    {
        GT_FRAME(0x10u);
        remove_named_objects_and_set_state(game, sub);
        self->method_table = methods_08CBF6E8;
        Class_08CBF748_destroy(game, sub);
        LightMutex_delete_mutex(game, self + 0x4210u);
    }
    destroy_owner_subobject(game, address_of(self->owner_subobject));
}

// vtable_tail rows
GT_FUNCTION(0x0886A858u, func_0886A858, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    self->method_table = pointer_cast<Object_0887C5AC_vtable>(methods_08CBF710);
    return Class_08CBFE88_destroy(game, address_of(self->f64));
}

// func_0887D080 with other constants:
GT_FUNCTION(0x0886A86Cu, Class_08CBF710_destroy, Word, (Game &game, Ptr<Object_08854CAC> self)) {
    self->method_table = pointer_cast<Object_0887C5AC_vtable>(methods_08CBF710);
    return Class_08CBFE88_destroy(game, address_of(self->f64));
}

GT_FUNCTION(0x0886A880u, Class_08CBF710_destroy_and_free, Void, (Game &game, Ptr<Object_08854CAC> self)) {
    self->method_table = pointer_cast<Object_0887C5AC_vtable>(methods_08CBF710);
    {
        GT_FRAME(0x10u);
        Class_08CBFE88_destroy(game, address_of(self->f64));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x0886A948u, func_0886A948, Word, (Game &, Ptr<Object_08854CAC> self)) {
    return self + 68u;
}

// get_child(this, i) -> this->slot[i] (words from +0x24) for i < 8, else 0.
GT_FUNCTION(0x0886A9A0u, get_child, Word, (Game &game, Ptr<Object_0886A9A0> self, u32 index)) {
    return index < 8u ? u32(self->children[index]) : 0u;
}

// attach_child_by_kind(self = a0, item = a1): item null: nothing. Otherwise item->vtable[0x10](item) < 8 (unsigned) is required (else nothing more); then remove_child(self, item->vtable[0x10](item)) (a second call of the same slot), self[0x24 + 4 * item->vtable[0x10](item)] = item (a third call),
// func_0887E1C8(item, self) and three calls item->vtable[0x14](item, i, self[0x10 + 4 i]) for i = 0, 1, 2. v0 is the last call's.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (item == 0u) return;`; `if (!(kind < 8u)) {`.
GT_FUNCTION(0x0886AAA4u, attach_child_by_kind, Void, (Game &game, Ptr<Object_0886A9C0> self, Ptr<Object_0886AAA4_1> item)) {
    GT_FRAME(0x20u);
    if (item == 0u) return;
    const u32 kind = call_virtual(game, item, 0x10u, {item}).v0;
    if (!(kind < 8u)) {
        return;
    }
    const u32 again = call_virtual(game, item, 0x10u, {item}).v0;
    remove_child(game, pointer_cast<Object_0886AA0C>(self), again);
    const u32 third = call_virtual(game, item, 0x10u, {item}).v0;
    self->children[third] = item;
    func_0887E1C8(game, item, self);
    u32 at = self;
    for (u32 i = 0u; i != 3u; ++i) {
        const Ptr<Object_0886AAA4_table> table = item->method_table;
        const u32 slot = table->slot;
        const u32 argument = word(game, at + 0x10u);
          // v0 = the vtable, v1 = the slot's function (jalr v1)
        call_address(game, slot, {item, i, argument});
        at += 4u;
    }
}

GT_FUNCTION(0x0886AC14u, func_0886AC14, Word, (Game &)) {
    return 0u;
}

// 0x0886AC1C (a0 = self, a1 = text, a2 = value): vtable 0x08CBF710 at +0, 0x08B93A24(self+4, self), the value at +0x1C,
// 0x0887C7A0(self+0x64, self), byte +0x20 = 0, three zero words from +0x10 and eight from +0x24; a non-empty text goes to
// 0x08B7C830(self+0x44, text, 0x1F) with byte +0x63 = 0, else 0x08B37640(self+0x44, 0x08C9F65C, the global at 0x08CE2E28)
// runs and that global counts up.
GT_FUNCTION(0x0886AC1Cu, Class_08CBF710_construct, Word, (Game &game, Ptr<Object_08854CAC> self, Ptr<u8> text, u32 value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    self->method_table = pointer_cast<Object_0887C5AC_vtable>(methods_08CBF710);
    func_08B93A24(game, address_of(self->f4), self);
    self->f1C = value;
    self->f20 = 0u;
    func_0887C7A0(game, address_of(self->f64), self);
    for (u32 i = 0u; i < 3u; ++i) self->f4.key[i] = 0u;
    for (u32 i = 0u; i < 8u; ++i) self->f24[i] = 0u;
    if (text != 0u && s8(*text) != 0) {
        result = static_cast<u32>(libc_strncpy(game, address_of(self->name), text, 0x1Fu));
        self->f63 = 0u;
    } else {
        result = gt_libc_sprintf(game, self + 0x44u, text_08C9F65C, static_cast<u32>(g_cbf710_construct_counter->number));
        g_cbf710_construct_counter->number = g_cbf710_construct_counter->number + 1u;
    }
    return result;
}

GT_FUNCTION(0x0886AEDCu, is_name_equal_ignoring_case, Word, (Game &game, Ptr<Object_08854CAC> self, Ptr<u8> argument_value)) {
    GT_FRAME(0x10u);
    u32 matched = 0u;
    if (argument_value != 0u) {
        const Ptr<u8> found = func_0886A948(game, self);
        matched = static_cast<u32>(libc_strcasecmp(game, found, argument_value)) == 0u ? 1u : 0u;
    }
    return matched;
}

GT_FUNCTION(0x0886AF24u, func_0886AF24, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<Object_08869D04_1> value)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    inner->f34 = value;
}

// Field 0x34u of the object at +0x4.
GT_FUNCTION(0x0886AF30u, func_0886AF30, Word, (Game &game, Ptr<Object_0886AF30> self)) {
    const Ptr<Object_0886AF30_object> object = self->f4;
    return object->f34;
}

GT_FUNCTION(0x0886AF3Cu, func_0886AF3C, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<Object_08869D1C_1> value)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    inner->emitter = value;
}

GT_FUNCTION(0x0886AF48u, func_0886AF48, Word, (Game &game, Ptr<Object_0886AF24> self, u32 value)) {
    const Ptr<Object_08B93A2C> inner = pointer_cast<Object_08B93A2C>(self->inner);
    inner->f80 = value;
    return self->inner;
}

GT_FUNCTION(0x0886AF64u, func_0886AF64, Word, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    return u8_at(game, inner + 48u);
}

GT_FUNCTION(0x0886AF70u, func_0886AF70, Word, (Game &game, Ptr<Object_0886AF70> member, u32 index)) {
    const Ptr<Object_0886AF70_answer> answer = member->answer;
    return answer->f10[index];
}

// Field 0x44u of the object at +0x4.
GT_FUNCTION(0x0886AF84u, func_0886AF84, Word, (Game &game, Ptr<Object_0886AF84> self)) {
    const Ptr<Object_0886AF84_object> object = self->f4;
    return object->f44;
}

// Field 0x44u of the object at +0x4.
GT_FUNCTION(0x0886AF90u, func_0886AF90, Word, (Game &game, Ptr<Object_0886AF90> self)) {
    const Ptr<Object_0886AF90_object> object = self->f4;
    return object->f44;
}

GT_FUNCTION(0x0886AF9Cu, func_0886AF9C, Word, (Game &game, Ptr<Object_0886AF9C> self)) {
    return self->f4 + static_cast<std::uint32_t>(56);
}

GT_FUNCTION(0x0886AFA8u, func_0886AFA8, Word, (Game &game, Ptr<Object_0886AFA8> self)) {
    return self->f4 + 56u;
}

// Field 0x180u of the object at +0x4.
GT_FUNCTION(0x0886AFB4u, func_0886AFB4, Word, (Game &game, Ptr<Object_0886AFB4> self)) {
    const Ptr<Object_0886AFB4_object> object = self->f4;
    return object->f180;
}

GT_FUNCTION(0x0886AFC0u, func_0886AFC0, Void, (Game &)) {
}

// func_0886AF70 with other constants:
GT_FUNCTION(0x0886AFFCu, func_0886AFFC, Word, (Game &game, Ptr<Object_0886AFFC> self, u32 index)) {
    const Ptr<Object_0886AFFC_answer> answer = self->answer;
    return answer->f48[index];
}

GT_FUNCTION(0x0886B010u, func_0886B010, Word, (Game &game, Ptr<Object_0886AF24> self, u32 index)) {
    const Ptr<Object_0886AF24_inner> answer = self->inner;
    return answer->f48[index];
}

GT_FUNCTION(0x0886B024u, func_0886B024, Word, (Game &game, Ptr<Object_0886B024> self, u32 index)) {
    const Ptr<Object_0886B024_answer> answer = self->answer;
    return answer->f50[index];
}

GT_FUNCTION(0x0886B038u, func_0886B038, Word, (Game &game, Ptr<Object_0886AF24> self, u32 index)) {
    const Ptr<Object_0886AF24_inner> answer = self->inner;
    return answer->f50[index];
}

GT_FUNCTION(0x0886B04Cu, func_0886B04C, Word, (Game &game, Ptr<Object_0886B04C> self, u32 index)) {
    const Ptr<Object_0886B04C_answer> answer = self->answer;
    return answer->f58[index];
}

// func_0886B060(this, i) -> the word 0x58 + 4 * i of the object at +4.
GT_FUNCTION(0x0886B060u, func_0886B060, Word, (Game &game, Ptr<Object_0886AF24> self, u32 index)) {
    return self->inner->f58[index];
}

GT_FUNCTION(0x0886B074u, func_0886B074, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<Object_08869D28_1> value)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    inner->f7C = value;
}

GT_FUNCTION(0x0886B080u, func_0886B080, Word, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    return inner->f7C;
}

// Batch 153 rows (tools.family_rows).
GT_FUNCTION(0x0886B08Cu, func_0886B08C, Word, (Game &game, Ptr<Object_0886B08C> self)) {
    const u32 value = self->f4;
    return word(game, value + 124u);
}

GT_FUNCTION(0x0886B098u, func_0886B098, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<Object_08869D10_1> value)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    inner->f6C = value;
}

GT_FUNCTION(0x0886B0A4u, func_0886B0A4, Word, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    return word(game, inner + 108u);
}

// Stores the value in the child object unless `skip` is set.
GT_FUNCTION(0x0886B0B0u, func_0886B0B0, Void, (Game &game, Ptr<Object_0886B0B0> self, u32 skip, u32 value)) {
    if (skip == 0u) {
        const Ptr<Object_0886B0B0_child> child = self->child;
        child->f70 = value;
    }
}

GT_FUNCTION(0x0886B0C8u, func_0886B0C8, Word, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886AF24_inner> inner = self->inner;
    return word(game, inner + 112u);
}

// Sets the byte at +0x14C of the object at +4.
GT_FUNCTION(0x0886B0D4u, func_0886B0D4, Word, (Game &game, Ptr<Object_0886B0D4> member, u32 value)) {
    const Ptr<Object_08869F9C_result> object = member->f4;
    object->f14C = static_cast<u8>(value);
    return object;
}

GT_FUNCTION(0x0886B0E0u, func_0886B0E0, Word, (Game &game, Ptr<Object_0886B0E0> self)) {
    const Ptr<Object_0886B0E0_inner> inner = self->inner;
    return inner->f14C;
}

GT_FUNCTION(0x0886B0ECu, func_0886B0EC, Word, (Game &game, Ptr<Object_0886B0EC> self, float value)) {
    const Ptr<Object_08869FCC_result> inner = self->inner;
    inner->f148 = value;
    return self->inner;
}

// get_value_unless_flagged(this) -> the float at +0x148 of the object at +4 when its byte +0x14C is clear, else 0.0.
GT_FUNCTION(0x0886B0F8u, get_value_unless_flagged, Float, (Game &game, Ptr<Object_0886B0F8> self)) {
    const Ptr<Object_0886B0F8_object> object = self->f4;
    const u32 answer = object->f14C;
    return answer == 0u ? float(object->f148) : 0.0f;
}

GT_FUNCTION(0x0886B114u, func_0886B114, Float, (Game &game, Ptr<Object_0886B114> self)) {
    return self->f4->f148;
}

// func_0886B120(this) -> whether the word +0x154 of the object at +4 is nonzero.
GT_FUNCTION(0x0886B120u, func_0886B120, Word, (Game &game, Ptr<Object_0886B120> self)) {
    return self->inner->f154 != 0u ? 1u : 0u;
}

// Fills the record at +0x15C of the object's field 4: the old value of +0x18 is kept at +8, +0x18 takes the new value
// at once when `duration` <= `elapsed`, and bits 0 and 1 of the flags at +0x20 are set.
GT_FUNCTION(0x0886B130u, start_value_transition, Void, (Game &game, Ptr<Object_0886B130> self, float next, float duration, float elapsed)) {
    const Ptr<Object_0886B130_base> record = address_of(self->f4->f15C);
    const float previous = record->current_value;
    record->fC = 0u;
    record->from_value = previous;
    record->elapsed_time = elapsed;
    record->target_value = next;
    record->duration = duration;
    if (duration <= elapsed) record->current_value = next;
    const u32 flags = record->flags | 3u;
    record->flags = flags;
}

// Sum of two floats of the inner object.
GT_FUNCTION(0x0886B16Cu, func_0886B16C, Float, (Game &game, Ptr<Object_0886B16C> self)) {
    const Ptr<Object_0886B16C_inner> inner = self->inner;
    const float first = inner->f174;
    const float second = inner->f15C;
    return second + first;
}

GT_FUNCTION(0x0886B180u, fill_record_from_text, Void, (Game &game, Ptr<Object_0886AF24> self, u32 text)) {
    GT_FRAME(0x10u);
    fill_record_from_name_text(game, address_of(self->inner->f88), text);
}

GT_FUNCTION(0x0886B1A0u, func_0886B1A0, Word, (Game &game, Ptr<Object_0886B1A0> self)) {
    return query_child(game, address_of(self->f4->f88));
}

GT_FUNCTION(0x0886B2BCu, func_0886B2BC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886B2C4u, func_0886B2C4, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// func_08929A8C with other constants:
GT_FUNCTION(0x0886B2CCu, func_0886B2CC, Word, (Game &)) {
    return text_08C9F668;
}

GT_FUNCTION(0x0886B2D8u, func_0886B2D8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0886B2E0u, func_0886B2E0, Word, (Game &game, Ptr<Object_0886B2E0> self)) {
    return count_linked_list_nodes_unlocked(game, self->list);
}

GT_FUNCTION(0x0886B2E8u, func_0886B2E8, Void, (Game &game, Ptr<Object_0886B2E8> self, u32 value)) {
    const Ptr<Object_0886B2E8_inner> inner = self->inner;
    inner->fC = value;
}

GT_FUNCTION(0x0886B2F4u, func_0886B2F4, Word, (Game &game, Ptr<Object_0886B2F4> self)) {
    const u32 value = self->f4;
    return word(game, value + 12u);
}

// Field 0xCu of the object at +0x4.
GT_FUNCTION(0x0886B300u, func_0886B300, Word, (Game &game, Ptr<Object_0886B300> self)) {
    const Ptr<Object_0886B300_object> object = self->f4;
    return object->fC;
}

GT_FUNCTION(0x0886B31Cu, func_0886B31C, Word, (Game &game, Ptr<Object_0886AF24> self)) {
    return self->inner + static_cast<std::uint32_t>(524);
}

GT_FUNCTION(0x0886B338u, func_0886B338, Word, (Game &game, Ptr<Object_0886B338> self)) {
    return self->f4 + static_cast<std::uint32_t>(780);
}

GT_FUNCTION(0x0886B35Cu, func_0886B35C, Word, (Game &game, Ptr<Object_0886B35C> self, u32 value)) {
    const Ptr<Object_08869EFC_result> inner = self->inner;
    inner->fEC = value;
    return self->inner;
}

// func_08AC0B50 with other constants:
GT_FUNCTION(0x0886B368u, func_0886B368, Void, (Game &game)) {
    func_0887C030(game);
}

// The 68-byte record at an index, or the static default one (built on first use).
GT_FUNCTION(0x0886B374u, get_record_or_default, Word, (Game &game, Ptr<Object_0886B374> self, u32 index)) {
    GT_FRAME(0x10u);
    if (g_record_or_default_is_ready->f0 == 0u) {
        if (static_cast<u32>(cxa_guard_acquire(game, pointer_cast<s8>(&g_record_or_default_is_ready))) != 0u) {
            func_0887C020(game, &g_08CE2E98);
            cxa_guard_release(game, &g_record_or_default_is_ready);
            libc_atexit(game, 0x0886B368u);
        }
    }
    const u32 records = self->f4->fEC;
    return records != 0u ? records + index * 68u : (&g_08CE2E98).address;
}

// Field 0x80u of the object at +0x4.
GT_FUNCTION(0x0886B414u, func_0886B414, Word, (Game &game, Ptr<Object_0886B414> self)) {
    const Ptr<Object_0886B414_object> object = self->f4;
    return object->f80;
}

// Field 0xF0u of the object at +0x4.
GT_FUNCTION(0x0886B420u, func_0886B420, Word, (Game &game, Ptr<Object_0886B420> self)) {
    const Ptr<Object_0886B420_object> object = self->f4;
    return object->fF0;
}

GT_FUNCTION(0x0886B42Cu, func_0886B42C, Word, (Game &game, Ptr<Object_0886B42C> self)) {
    return self->f4 + static_cast<std::uint32_t>(248);
}

GT_FUNCTION(0x0886B438u, func_0886B438, Word, (Game &game, Ptr<Object_0886AF70> self)) {
    return self->answer + 136u;
}

// is_flag_bit_set(this, i) -> bit i of the mask at the word +0x32C of the object at +4, for 0 <= i < 14; else 0.
// Branches the routes do not take (checked against the asm by hand): a negative index (0), an index >= 14 (0).
GT_FUNCTION(0x0886B444u, is_flag_bit_set, Word, (Game &game, Ptr<Object_0886B444> self, u32 value)) {
    const Ptr<Object_0886B444_object> object = self->f4;
    const auto i = static_cast<s32>(value);
    if (i < 0) {
        return 0u;
    }
    if (i >= 14) {
        return 0u;
    }
    const u32 mask = object->flag_bits[i >> 5];
    return (static_cast<s32>(mask) >> (i & 31)) & 1;
}

GT_FUNCTION(0x0886B4E8u, func_0886B4E8, Word, (Game &game, Ptr<Object_0886AF24> self, u32 index)) {
    return self->inner->f330[index];
}

// Sets one entry of the table at +0x330 of the object's field 4.
GT_FUNCTION(0x0886B4FCu, func_0886B4FC, Void, (Game &game, Ptr<Object_0886AF24> self, u32 index, u32 value)) {
    const Ptr<Object_0886AF24_inner> table = self->inner;
    table->f330[index] = value;
}

// Counts a half-word counter up to the limit, wrapping to 0 if asked.
GT_FUNCTION(0x0886B510u, increment_bounded_counter, Word, (Game &game, Ptr<Object_0886B510> self, u32 index, u32 last, u32 wraps)) {
    const u32 slot = self->counter_base + (index << 1);
    const u32 limit = last & 0xFFFFu;
    const u32 wrap = wraps & 0xFFu;
    const u32 count = u16_at(game, slot + 0x330u);
    if (count != limit) put16(game, slot + 0x330u, static_cast<u16>(count + 1u));
    else if (wrap != 0u) put16(game, slot + 0x330u, 0u);
    return count;
}

// Counts a half-word counter down to 0, wrapping to the limit if asked.
GT_FUNCTION(0x0886B548u, decrement_bounded_counter, Word, (Game &game, Ptr<Object_0886B548> self, u32 index, u32 last, u32 wraps)) {
    const u32 slot = self->counter_base + (index << 1);
    const u32 limit = last & 0xFFFFu;
    const u32 wrap = wraps & 0xFFu;
    const u32 count = u16_at(game, slot + 0x330u);
    if (count != 0u) put16(game, slot + 0x330u, static_cast<u16>(count - 1u));
    else if (wrap != 0u) put16(game, slot + 0x330u, static_cast<u16>(limit));
    return count - 1u;
}

GT_FUNCTION(0x0886B580u, func_0886B580, Float, (Game &game, Ptr<Object_0886B580> self)) {
    return get_child_float(game, address_of(self->f4->f88));
}

// Clears the word at +0x144 of the object at +4.
GT_FUNCTION(0x0886B58Cu, func_0886B58C, Void, (Game &game, Ptr<Object_0886B58C> self)) {
    const Ptr<Object_0886B58C_object> object = self->f4;
    object->f144 = 0u;
}

GT_FUNCTION(0x0886B598u, func_0886B598, Float, (Game &game, Ptr<Object_0886B598> self)) {
    return self->f4->f144;
}

// 0x089C6760: the frame base goes in a3 (addu in the jal delay slot); v0 = query_items_for_key(self, key, a2, sp).
// 0x0886B6D0 (self = object): v0 = the word at +0 of get_node_at_index_2(the word at +4).
GT_FUNCTION(0x0886B6D0u, get_node_value_at_index, Word, (Game &game, Ptr<Object_0886B6D0> self, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886B6D0_found> found = get_node_at_index_2(game, self->f4, key);
    return found->f0;
}

// Forwards to 0886B920.
GT_FUNCTION(0x0886B9A4u, func_0886B9A4, Word, (Game &game, Ptr<Object_0886B920> self, Ptr<u8> first_filter, Ptr<u8> second_filter)) {
    return find_first_matching_item(game, self, first_filter, second_filter);
}

// apply_vector_to_target(this, other): this[1]->[0x68] = 1 (a byte); s = other's slot 0x24 (called on other); p = this[1]; when p[0xB] (0x2C) and s are both set:
// o = func_0887C900(p + 0x3C) is the address of three floats, set_three_floats_2(s[1], o[0], o[1], o[2]) (floats in f12-f14), then the tail call
// set_three_bytes(s[1], 1, 1, 1). Otherwise v0 = p[0xB] (the loaded word) and nothing else runs.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a zero flag word (the `beqz` lands on the epilogue with v0 = 0) or a zero s (the
// `beqz` lands there with v0 = the flag word); the compared cases take neither.
GT_FUNCTION(0x0886BA50u, apply_vector_to_target, Word, (Game &game, Ptr<Object_0886BA50> self, Ptr<Object_0886BA50_1> other)) {
    u32 target;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_0886BA50_owner> owner = self->owner;
        owner->f68 = 1u;
        const u32 slot = other->f0->f24;
        const Ptr<Object_0886BA50_s> s = call_pointer(game, slot, {other}).v0;
        const Ptr<Object_0886BA50_owner> p = self->owner;
        const u32 flag = p->f2C;
        if (flag == 0u || s == 0u) {
            return flag;
        }
        const Ptr<Vector3> vector = func_0887C900(game, address_of(p->f3C));
        const float z = vector->z;
        const Ptr<Object_08AF11A0> handle = s->handle;
        const float x = vector->x;
        const float y = vector->y;
        set_three_floats_2(game, handle, x, y, z);
        target = s->handle;
    }
    return set_three_bytes(game, target, 1u, 1u, 1u);
}

GT_FUNCTION(0x0886BAECu, func_0886BAEC, Word, (Game &game, Ptr<Object_0886B120> self)) {
    const Ptr<Object_0886BAEC_inner> inner = self->inner;
    return inner->f150;
}

// decrement_count_atomically / increment_held_first_counter(this): the word at this[1] + 0x150 decremented / incremented (an ll/sc loop that succeeds: v0 = 1).
GT_FUNCTION(0x0886BAF8u, decrement_count_atomically, Word, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886BAF8_at_> at = address_of(self->inner->f150);
    at->count -= 1u;
    return 1u;
}

GT_FUNCTION(0x0886BB1Cu, decrement_second_count, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886AF24_inner> answer = self->inner;
    const u32 value = answer + 0x154u;
    const u32 answer_2 = word(game, value) - 1u;
    put(game, value, answer_2);
}

GT_FUNCTION(0x0886BC14u, increment_held_first_counter, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886BAF8_at_> at = address_of(self->inner->f150);
    at->count += 1u;
}

GT_FUNCTION(0x0886BC38u, increment_held_second_counter, Void, (Game &game, Ptr<Object_0886AF24> self)) {
    const Ptr<Object_0886AF24_inner> answer = self->inner;
    const u32 value = answer + 0x154u;
    const u32 answer_2 = word(game, value) + 1u;
    put(game, value, answer_2);
}

// 0x0886BD00 (a0 = object, a1 = record): 0x0887D364(word(a0+4) + 0x88, word(a1) + 0x64), then a tail call of
// 0x08B1FC48 with the reloaded word(a0+4) and a1. v0 is the tail call's.
GT_FUNCTION(0x0886BD00u, remove_record_node, Void, (Game &game, Ptr<Object_0886BD00> self, Ptr<Object_0886B5A4> record)) {
    const Ptr<Object_0886BD00_member> member = self->member;
    {
        GT_FRAME(0x10u);
        forward_to_child_alternate(game, address_of(member->f88), record->f0 + 0x64u);
    }
    remove_node(game, pointer_cast<Object_08B1FC48>(self->member), pointer_cast<Object_08B1FC48_1>(record));
}

GT_FUNCTION(0x0886BD48u, func_0886BD48, Void, (Game &game, Ptr<Object_0886AF70> self, Ptr<Object_0886B5A4> node)) {
    append_node_to_doubly_linked_list(game, pointer_cast<Object_08B1F928>(self->answer), node);
}

// Per-frame update of a controller: counts down a delay, accumulates time, eases a value and updates the children.
GT_FUNCTION(0x0886BD50u, update_frame, Void, (Game &game, Ptr<Object_0886AF24> self, Ptr<Object_0886BD50_1> clock)) {
    GT_FRAME(0x20u);
    Ptr<Object_0886AF24_inner> state = self->inner;
    const s32 delay = static_cast<s32>(state->delay);
    if (delay > 0) {
        state->delay = static_cast<u32>(delay - 1);
        state = self->inner;
        if (state->delay == 0u) {
            decrement_count_atomically(game, self);
            state = self->inner;
        }
    }
    state->is_locked = 0u;
    Ptr<Object_0886BD50_table> table = clock->table;
    const float elapsed = call_table(game, table, 0x1Cu, {clock}).f0;
    const float factor = get_value_unless_flagged(game, pointer_cast<Object_0886B0F8>(self));
    state = self->inner;
    const float speed = hot::psp_mul(elapsed, factor);
    if (state->f14C == 0u) {
        table = clock->table;
        float total = state->total;
        const float answer_2 = call_pointer(game, table->clock_callback, {clock}).f0;
        total = total + answer_2;
        state->total = total;
        state = self->inner;
    }
    update_controller_with_scale(game, address_of(state->f88), speed);
    const Ptr<Object_0886BD50_ease> ease = address_of(self->inner->f15C);
    const float step = hot::psp_mul(speed, 60.0f);
    const float time = ease->elapsed_time;
    const float duration = ease->duration;
    if (duration <= time) {
        const u32 flags = ease->flags;
        const float target = ease->target;
        const u32 updated = ((flags & ~2u) | ((flags & 1u) << 1u)) & ~1u;
        ease->current_value = target;
        ease->flags = updated;
    } else {
        const u32 flags = ease->flags;
        float progress = time / duration;
        if (((flags >> 2u) & 1u) != 0u) {
            const float shifted = progress - 0.5f;
            const float angle = hot::psp_mul(shifted, std::bit_cast<float>(0x40490FDBu));
            const float wave = compute_sine_2(game, angle);
            progress = hot::psp_mul(wave + 1.0f, 0.5f);
        }
        const float exponent = ease->exponent;
        const float from = ease->from_value;
        const float power = raise_to_power_checked(game, progress, exponent);
        const float target = ease->target;
        const u32 running = flags | 2u;
        const float range = target - from;
        ease->flags = running;
        ease->current_value = from + hot::psp_mul(power, range);
        if ((running & 1u) != 0u) {
            ease->flags = running & ~1u;
        } else {
            ease->elapsed_time = step + time;
        }
    }
    state = self->inner;
    const Ptr<Object_08869D1C_1> emitter = state->emitter;
    if (emitter != 0u) {
        push_back_word(game, emitter, state + 0x38u);
        state = self->inner;
        state = state->next;
    } else {
        state = state->next;
    }
    while (state != 0u) {
        const Ptr<Object_0886BD50_child> child = state->child;
        const Ptr<Object_0886BD50_child_table> child_table = child->child_table;
        call_address(game, child_table->update_function, {child}, {speed});
        state = state->f8;
    }
}

} // namespace gt::game
