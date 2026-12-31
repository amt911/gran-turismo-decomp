// Functions from 08C20000 on, in address order.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CF7.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/08C2.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Class_08CD2F70_call_method_with_argument(-, key): the object o = *func_08A6158C(key) and the argument b = func_08A61594(key); an o of 0 first runs gt_core_null_object_check(D_08CB0284); the tail call is o's vtable slot 0xC4 with (o, b).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object is never null (that path calls gt_core_null_object_check and then reads through address 0).
GT_FUNCTION(0x08C20060u, Class_08CD2F70_call_method_with_argument, Word, (Game &game, u32, Ptr<Object_08A61584> key)) {
    u32 object;
    u32 argument;
    u32 function;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C20060_holder> holder = func_08A6158C(game, key);
        argument = func_08A61594(game, key);
        object = holder->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08C20060_vtable> vtable = Ptr<Object_08C20060_object>(object)->f0;
        function = vtable->fC4;
        low_word_before(game, vtable);
    }
    return call_address(game, function, {object, argument}).v0;
}

GT_FUNCTION(0x08C200C8u, Class_08CD2E58_dispatch_named_object_to_manager, Void, (Game &game, Ptr<Object_08A617BC> self, Ptr<Object_08A61584> name)) {
    // Looks up the object named by a1 and passes it to the manager held in a temporary reference.
    GT_FRAME(0x20u);
    const Ptr<Object_08C200C8_entry> entry = func_08A61594(game, name);
    GT_LOCAL(u32, holder, 0u);
    func_08A5D438(game, &holder);
    const u32 source = entry->source;
    if (source == 0u) gt_core_null_object_check(game);
    resolve_member_chain(game, source, pointer_cast<Object_08A77148_1>(&holder), address_of(self->symbol));
    const Ptr<Object_08C200C8_manager> manager = holder;
    if (manager == 0u) gt_core_null_object_check(game);
    call_pointer(game, manager->f0->f1C, {manager, entry, entry});
    gt_core_holder_destroy(game, &holder);
}

// Class_08CD2958_execute_binary_operator(this, dest): dest = apply_binary_operator(nil, this + 8, 2, func_08A6159C(dest, 2)) built in a local holder, then the local one destroyed.
GT_FUNCTION(0x08C20318u, Class_08CD2958_execute_binary_operator, Word, (Game &game, Ptr<Object_08A62468> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    const u32 key = func_08A6159C(game, destination, 2u);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)apply_binary_operator(game, address_of(local_0), address_of(self->symbol), 2u, key);
    (void)func_08A61584(game, destination, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Class_08CD2C00_push_nil(_, dest): the global nil.
GT_FUNCTION(0x08C2038Cu, Class_08CD2C00_push_nil, Word, (Game &game, u32, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)Holder_make_empty(game, frame.at(0u));
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// 0x08C2045C (a0 = the destination, a1 = the key, a2 = the value): 0x08A76ABC(sp, value), 0x08BF7C60(sp + 4, sp),
// 0x08A744F0(sp + 8, key, sp + 4) and 0x08A7C5C8(destination, sp + 8), with sp + 8, sp + 4 and sp destroyed after.
GT_FUNCTION(0x08C2045Cu, define_value_under_key_2, Void, (Game &game, Ptr<Object_08808D54> destination, u32 key, Ptr<u32> value)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, first, 0u);
    GT_LOCAL(u32, second, 4u);
    GT_LOCAL(Object_08A7C5C8_1, third, 8u);
    Holder_copy_3(game, address_of(first), value);
    copy_holder_via_temporary(game, address_of(second), &first);
    build_defined_value_pair(game, address_of(third), key, address_of(second));
    call_method_with_resolved_value(game, destination, &third);
    gt_core_holder_destroy(game, &third.value_holder);
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
}

// Class_08CD2CF0_define_nil_under_key(this, other): define_value_under_key_2(func_08A61624(other), this + 8, nil), the value destroyed (no assign).
GT_FUNCTION(0x08C204ECu, Class_08CD2CF0_define_nil_under_key, Word, (Game &game, Ptr<Object_08A64594> self, Ptr<Object_08A61584> other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08808D54> key = func_08A61624(game, other);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)define_value_under_key_2(game, key, self + 8u, &local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Class_08CD2DE0_execute_unary_operator(this, dest): apply_binary_operator(nil, this + 8, 1, func_08A6158C(dest)).
GT_FUNCTION(0x08C2066Cu, Class_08CD2DE0_execute_unary_operator, Word, (Game &game, Ptr<Object_08A627A8> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    const u32 key = func_08A6158C(game, destination);
    (void)Holder_make_empty(game, frame.at(0u));
    (void)apply_binary_operator(game, frame.at(0u), address_of(self->symbol), 1u, key);
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// 0x08C206DC (a0 = object, a1 = output): 0x08A98C1C fills sp from the object's +8, 0x08A6159C builds a list of that
// many entries, and the object at sp runs its virtual +0x88 once per entry; 0x08A61584 hands the list back and the
// temporary at sp is destroyed.
GT_FUNCTION(0x08C206DCu, Class_08CD2890_build_array_from_stack, Word, (Game &game, Ptr<Object_08C206DC> self, Ptr<Object_08A61584> out)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    ArrayObject_make(game, &local_0.holder, self->f8);
    const u32 list = func_08A6159C(game, out, self->f8);
    if (static_cast<s32>(self->f8) > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const Ptr<Object_08C206DC_object> object = local_0.holder;
            if (object == 0u) gt_core_null_object_check(game);
            call_pointer(game, object->method_table->f88, {object, index, list + offset});
            ++index;
            offset += 4u;
        } while (static_cast<s32>(index) < static_cast<s32>(self->f8));  // slt: signed
    }
    func_08A61584(game, out, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Class_08CD2A70_push_integer_value(this, dest): adhoc_new_integer_object of the word at this + 8.
GT_FUNCTION(0x08C207B0u, Class_08CD2A70_push_integer_value, Word, (Game &game, Ptr<Object_08A6166C> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)adhoc_new_integer_object(game, frame.at(0u), self->integer_value.count);
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// Class_08CD2D18_push_string_value(this, dest): the value StringObject_make makes from this + 8.
GT_FUNCTION(0x08C207F4u, Class_08CD2D18_push_string_value, Word, (Game &game, Ptr<Object_08A61740> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)StringObject_make(game, frame.at(0u), address_of(self->string));
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// 0x08C20910 (a0 = object, a1 = list): for every pair in the object's +8 count, stores two words of the list into
// whatever the temporary at sp holds through its virtual slot 0xA0.
GT_FUNCTION(0x08C20910u, Class_08CD2F20_build_map_from_stack, Void, (Game &game, Ptr<Object_08A61810> object, Ptr<Object_08A61584> list)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, sp, 0u);
    hMap_new_object(game, &sp.holder);
    Ptr<Object_08C20910_buffer> buffer = func_08A6159C(game, list, object->f8.count << 1);
    const s32 limit = static_cast<s32>(object->f8.count << 1);
    if (limit > 0) {
        s32 index = 0;
        do {
            const Ptr<Object_08C20910_element> element = sp.holder;
            if (element == 0u) gt_core_null_object_check(game);
            const u32 target = element->f0->fA0;
            const Ptr<Object_08C20910_buffer> first = buffer;
            const u32 second = buffer + 4u;
            ++buffer;
            call_pointer(game, target, {element, first, second});
            index += 2;
        } while (index < static_cast<s32>(object->f8.count << 1));
    }
    func_08A61584(game, list, &sp);
    gt_core_holder_destroy(game, &sp.holder);
}

// Class_08CD2980_call_function_with_arguments(this, handle): s = func_08A6159C(handle, this[2] + 1) is the address of a pointer to an object; the frame holds {handle} at +0 and a holder at
// +4 (func_08A61BC0(&holder, &frame[0])); the object's slot 0xD0 runs as (object, &holder, this[2], s + 4) and the holder is released. v0 / v1 / f0 are the
// release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null object (the assert gt_core_null_object_check, then the code goes
// on with a null object).
GT_FUNCTION(0x08C209F0u, Class_08CD2980_call_function_with_arguments, Word, (Game &game, Ptr<Object_08A61644> self, Ptr<Object_08A61584> handle)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_08C209F0_slot_address> slot_address = func_08A6159C(game, handle, self->f8.count + 1u);
    local_0 = handle;
    func_08A61BC0(game, &local_4, address_of(local_0));
    const Ptr<Object_08C209F0_object> object = slot_address->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 function = object->f0->fD0;
    call_address(game, function, {object, address_of(local_4), self->f8.count, slot_address + 4u});
    return gt_core_holder_destroy(game, &local_4);
}

// Class_08CD29F8_push_float_value(this, dest): adhoc_new_float_object of the float at this + 8.
GT_FUNCTION(0x08C20A90u, Class_08CD29F8_push_float_value, Word, (Game &game, Ptr<Object_08C20A90> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)adhoc_new_float_object(game, frame.at(0u), self->f8);
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// 0x08C20AD0 (a0 = object, a1 = holder): with the signed count at +8 positive, passes it to 0x08A6159C(holder, count),
// re-reads it (a positive one spins v0 up to it), and reports it through a temporary at sp: 0x08A85B1C(sp, count),
// 0x08A61584(holder, sp), 0x08A5B9EC(sp).
GT_FUNCTION(0x08C20AD0u, Class_08CD2C78_pop_values_and_push_count, Word, (Game &game, Ptr<Object_08A616FC> self, Ptr<Object_08A61584> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    u32 count = self->count.count;
    if (static_cast<s32>(count) > 0) {
        func_08A6159C(game, holder, count);
        count = self->count.count;
        if (static_cast<s32>(count) > 0) {
            u32 spun = 1u;
            for (;;) {
                const bool again = count != spun;
                spun = spun + 1u;
                if (!again) break;
            }
        }
    }
    adhoc_new_integer_object(game, address_of(local_0), count);
    func_08A61584(game, holder, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Fill a holder and hand it over (17 instructions): new_long_holder_from_words(&holder, a1, this[2], this[3]) fills a temporary holder, func_08A61584(a1, &holder) takes it,
// and gt_core_holder_destroy(&holder) releases it. v0 / v1 / f0 are the release's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C20F54u, Class_08CD2F48_push_long_constant, Word, (Game &game, Ptr<Object_08A61820> self, Ptr<Object_08A61584> target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    const u32 third = self->f8.low_word;
    const u32 fourth = self->f8.f4;
    new_long_holder_from_words(game, &local_0.holder, target, third, fourth);
    func_08A61584(game, target, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// 0x08C20F98 (a0 = an object, a1 = a key): 0x08A6158C(key) and 0x08A6159C(key, *(a0 + 8)) give two handles; 0x08A61BC0
// fills a block on the frame with the key; the first handle's pointer (asserted, message 0x08CB0284) runs its virtual slot
// 0xD0 with (pointer, block, *(a0 + 8), second handle); the block is released (0x08A5B9EC).
GT_FUNCTION(0x08C20F98u, Class_08CD2FC0_call_method_with_arguments, Word, (Game &game, Ptr<Object_08A61894> self, Ptr<Object_08A61584> key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, block, 4u);
    const Ptr<Object_08C20F98_first> first = func_08A6158C(game, key);
    const u32 second = func_08A6159C(game, key, self->f8.count);
    local_0 = key;
    func_08A61BC0(game, &block, address_of(local_0));
    const Ptr<Object_08C20F98_pointer> pointer = first->f0;
    if (pointer == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08C20F98_table> table = pointer->table;
    const u32 target = table->target;
    low_word_before(game, table);
    call_address(game, target, {pointer, address_of(block), self->f8.count, second});
    return gt_core_holder_destroy(game, &block);
}

// Class_08CD3010_push_new_symbol_slot(this, object): a 0x18-byte block from allocate_memory(0x18, 4) (initialised by SlotObject_construct) gets the vtable D_08CB6B88; Symbol_copy(block + 0x14, this + 8) fills its key;
// the frame holder {block} is passed to Holder_copy(&copy, &holder), func_08A61584(object, &copy) takes it and gt_core_holder_destroy(&copy) destroys the copy.
GT_FUNCTION(0x08C21048u, Class_08CD3010_push_new_symbol_slot, Word, (Game &game, Ptr<Object_08A62858> self, Ptr<Object_08A61584> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, copy, 4u);
    GT_LOCAL(u32, holder, 0u);
    const Ptr<hSymbol> block = allocate_memory(game, 0x18u, 4u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(block));
    block->method_table = pointer_cast<u8>(methods_of_hSymbol);
    Symbol_copy(game, address_of(block->symbol_value), address_of(self->symbol));
    holder = block;
    Holder_copy(game, &copy.holder, address_of(holder));
    func_08A61584(game, object, &copy);
    return gt_core_holder_destroy(game, &copy.holder);
}

// Class_08CD30B0_push_new_map(_, dest): the value hMap_new_object makes.
GT_FUNCTION(0x08C210DCu, Class_08CD30B0_push_new_map, Word, (Game &game, u32, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)hMap_new_object(game, frame.at(0u));
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// Class_08CD32D8_push_long_value(this, dest): adhoc_new_long_object of this's words +8 and +12.
GT_FUNCTION(0x08C21214u, Class_08CD32D8_push_long_value, Word, (Game &game, Ptr<Object_08A61968> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)adhoc_new_long_object(game, frame.at(0u), destination, self->long_value.f0, self->long_value.f4);
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// ---- 0x08C21258: 0x08A8B098(&local, a1, this->+8, this->+0xC); 0x08A61584(a1, &local); 0x08A5B9EC(&local). ----
GT_FUNCTION(0x08C21258u, Class_08CD3410_push_double_constant, Word, (Game &game, Ptr<Object_08A61978> self, Ptr<Object_08A61584> arg)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    construct_double_holder_in_place(game, &local_0.holder, arg, self->double_value.low_word, self->double_value.high_word);
    func_08A61584(game, arg, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Class_08CD3548_push_element_variable(_, dest): make_element_variable(value, func_08A6158C(dest), func_08A6158C(dest)) (the first answer is the third argument).
GT_FUNCTION(0x08C2129Cu, Class_08CD3548_push_element_variable, Word, (Game &game, u32, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    const u32 first = func_08A6158C(game, destination);
    const u32 second = func_08A6158C(game, destination);
    (void)make_element_variable(game, frame.at(0u), second, first);
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// Class_08CD35E8_push_bool_value(this, dest): adhoc_new_bool_object of the byte at this + 8.
GT_FUNCTION(0x08C212FCu, Class_08CD35E8_push_bool_value, Word, (Game &game, Ptr<Object_08C212FC> self, Ptr<Object_08A61584> destination)) {
    GT_FRAME(0x20u);
    (void)adhoc_new_bool_object(game, frame.at(0u), self->f8);
    {
        u32 holder = frame.at(0u);
        (void)func_08A61584(game, destination, holder);
        return gt_core_holder_destroy(game, holder);
    }
}

// Class_08CD36C0_copy_state_to_target(this, other): other[0x12] = this[5]; reset_and_free_entries(other[0xF]); other[0x10] -= 1; other[0xF] = this[4]; other[0xE] = this[3]; gt_core_object_release(other[0xD]); other[0xD] = this[2];
// other[0xC] = this[1]; other[5] = (this[2] == 0 ? 0 : this[2][0xC][10]) (a null this[2][0xC] is the assert gt_core_null_object_check(0x08CB02A4), the code goes on with it); a non-zero this[8] is stored in other[6]. v0 = this[2] (or the assert's).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null this[2][0xC] (the assert gt_core_null_object_check(0x08CB02A4); the code goes on with the null record).
GT_FUNCTION(0x08C21340u, Class_08CD36C0_copy_state_to_target, Void, (Game &game, Ptr<Object_08C1F654> self, Ptr<Object_08C21340_1> other)) {
    GT_FRAME(0x10u);
    other->f48 = self->f14;
    reset_and_free_entries(game, other->entries);
    const u32 remaining = other->remaining_count - 1u;
    const Ptr<Object_08A905B4> old_holder = other->holder;
    other->remaining_count = remaining;
    other->entries = self->output;
    const Ptr<Object_08A61DD4_result> moved = self->fC;
    other->f38 = moved;
    gt_core_object_release(game, pointer_cast<Object_08A5B970>(old_holder));
    other->holder = self->owner;
    const u32 first = self->f4;
    other->f30 = first;
    const Ptr<Object_08A905B4> source = self->owner;
    u32 value = 0u;
    if (source != 0u) {
        const Ptr<Object_08A61DD4_object> inner = source->code_object;
        value = pointer_cast<u32>(text_08CB02A4);
        if (inner == 0u) (void)gt_core_null_object_check(game);
        value = inner->f28;
    }
    other->f14 = value;
    const u32 last = self->last;
    if (last != 0u) other->f18 = last;
}

GT_FUNCTION(0x08C2148Cu, Class_08CD3680_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD3680;
    return methods_08CD3680;
}

// Class_08CD2318_destroy_and_free with other constants:
GT_FUNCTION(0x08C2149Cu, Class_08CD3680_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD3680;
    free_memory(game, self);
}

GT_FUNCTION(0x08C214B4u, Class_08CD35C0_jump_if_true_push_true, Word, (Game &game, Ptr<Object_08A619A8> self, Ptr<Object_08A61584> key)) {
    u32 result = 0u;
    // When the found object says so, replaces the value of the entry with a fresh string.
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    const Ptr<Object_08C214B4_holder> holder = func_08A6158C(game, key);
    const Ptr<Object_08C214B4_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    if ((result = call_pointer(game, object->method_table->f30, {object}).v0) == 0u) return result;
    set_cursor_to_index(game, key, self->target_index.f0);
    adhoc_new_bool_object(game, address_of(local_0), 1u);
    func_08A61584(game, key, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Class_08CD2AE8_jump_if_false(this, handle): the object behind func_08A6158C(handle) (the address of a pointer to an object; null: the original's assert gt_core_null_object_check(message), which
// does not return) answers its virtual slot 0x30; a non-zero answer is the result, a zero one runs the tail call set_cursor_to_index(handle, this[2]).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null object (the `bnez` falls into the assert call; the code goes on with a null
// object, the vtable is read through address 0).
GT_FUNCTION(0x08C2176Cu, Class_08CD2AE8_jump_if_false, Word, (Game &game, Ptr<Object_08A6169C> self, Ptr<Object_08A61584> handle)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08C2176C_slot_address> slot_address = func_08A6158C(game, handle);
        const Ptr<Object_08C2176C_object> object = slot_address->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 function = object->method_table->f30;
        if ((result = call_pointer(game, function, {object}).v0) != 0u) return result;
    }
    return set_cursor_to_index(game, handle, self->target_index.f0);
}

// func_08C1F7D8 with other constants:
GT_FUNCTION(0x08C2187Cu, func_08C2187C, Word, (Game &game, Ptr<Object_08A6167C> self, Ptr<Object_08A61584> a1)) {
    const u32 value = self->f8.f0;
    return set_cursor_to_index(game, a1, value);
}

// Attaches the a1 object with this one's +4, then stores this one's +8 into its record.
GT_FUNCTION(0x08C2188Cu, Class_08CD3660_jump_and_set_record_field, Void, (Game &game, Ptr<Object_08C1F670> self, Ptr<Object_08A61584> other)) {
    GT_FRAME(0x10u);
    set_cursor_to_index(game, other, self->index);
    const Ptr<Object_08A726B0> record = other->value_stack;
    const u32 value = self->f8;
    record->count = value;
}

// Class_08CD2A48_add_missing_entries_from_path(this, object): Holder_make_empty(&a); the owner func_08A61624(object) and evaluate_scoped_path_into_output(owner, &a, this + 8), Holder_copy(&b, D_08CF6ED8) prepare a second holder b; when
// hModule_take_if_class(&b, &a) answers non-zero add_missing_entries_from_value(owner, &b, this + 0x14, this + 0x18) runs; the destructors gt_core_holder_destroy(&b) / gt_core_holder_destroy(&a) end it.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): hModule_take_if_class answering 0 (add_missing_entries_from_value skipped).
GT_FUNCTION(0x08C218D0u, Class_08CD2A48_add_missing_entries_from_path, Word, (Game &game, Ptr<Object_08A625E8> self, Ptr<Object_08A61584> object)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A7C28C_1, first, 0u);
    GT_LOCAL(Object_08A7E99C_1, second, 4u);
    Holder_make_empty(game, address_of(first));
    const Ptr<Object_08808D54> owner = func_08A61624(game, object);
    evaluate_scoped_path_into_output(game, owner, address_of(first), address_of(self->symbols));
    Holder_copy(game, pointer_cast<u32>(&second), &g_empty_holder);
    const u32 answer = hModule_take_if_class(game, address_of(second), &first);
    if (answer != 0u) (void)add_missing_entries_from_value(game, owner, &second, self + 0x14u, self + 0x18u);
    gt_core_holder_destroy(game, pointer_cast<u32>(&second));
    return gt_core_holder_destroy(game, &first.core_holder);
}

GT_FUNCTION(0x08C21974u, func_08C21974, Word, (Game &game, Ptr<Object_08C1F65C> self)) {
    self->method_table = methods_08CD3680;
    return methods_08CD3680;
}

GT_FUNCTION(0x08C21984u, func_08C21984, Void, (Game &game, Ptr<Object_08C1F65C> self)) {
    self->method_table = methods_08CD3680;
    free_memory(game, self);
}

GT_FUNCTION(0x08C2199Cu, func_08C2199C, Word, (Game &game, Ptr<Object_08C1F670> self)) {
    self->method_table = methods_08CD3680;
    return methods_08CD3680;
}

GT_FUNCTION(0x08C219ACu, func_08C219AC, Void, (Game &game, Ptr<Object_08C1F670> self)) {
    self->method_table = methods_08CD3680;
    free_memory(game, self);
}

// Class_08CD3060_create_array_with_capacity(this, out): hArray_new_object(&holder, out) fills a holder on the frame; its object (null: the assert gt_core_null_object_check with another message) is
// handed to reserve_word_vector_capacity(object + 0x14, this[2]); then func_08A61584(out, &holder) and the release of the holder. v0 / v1 / f0 are the release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the null object (the assert, then the code goes on with a
// null object).
GT_FUNCTION(0x08C21AC0u, Class_08CD3060_create_array_with_capacity, Word, (Game &game, Ptr<Object_08A618EC> self, Ptr<Object_08A61584> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    hArray_new_object(game, &local_0.holder);
    const Ptr<Object_08C21AC0_object> object = local_0.holder;
    if (object == 0u) (void)gt_core_null_object_check(game);
    reserve_word_vector_capacity(game, address_of(object->f14), self->capacity.count);
    func_08A61584(game, out, &local_0);
    return gt_core_holder_destroy(game, &local_0.holder);
}

// Class_08CD3288_execute_assignment(this, key): holder = func_08A6159C(key, 2); object = holder[1] (gt_core_null_object_check(0x08CB0284) first when null); vtable[49](object, holder);
// then assign_member_holder_from_argument(key, holder) (tail call).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null holder[1] (the gt_core_null_object_check call, and the
// call goes on with the null object).
GT_FUNCTION(0x08C21B34u, Class_08CD3288_execute_assignment, Word, (Game &game, u32, Ptr<Object_08A61584> key)) {
    u32 holder;
    {
        GT_FRAME(0x10u);
        holder = func_08A6159C(game, key, 2u);
        const Ptr<Object_08C21B34_object> object = Ptr<Object_08C21B34_holder>(holder)->f4;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->method_table->fC4, {object, holder});
    }
    return assign_member_holder_from_argument(game, key, pointer_cast<Object_08A61E3C_1>(Ptr<Object_08C21B34_holder>(holder)));
}

// Class_08CD3128_set_kind_with_conditional_refresh(a, b): when the word +8 of a is 1 or 2, assign_member_holder_from_argument(b, func_08A6158C(b)) first; then func_08A615D4(b, the word +8 of a)
// (tail call). (The 'else' branch, a's word outside {1, 2}, is not exercised by the routes; checked against the asm by hand.)
GT_FUNCTION(0x08C21BA8u, Class_08CD3128_set_kind_with_conditional_refresh, Void, (Game &game, Ptr<Object_08A6191C> a, Ptr<Object_08A61584> b)) {
    u32 kind = a->kind;
    if (kind - 1u < 2u) {
        GT_FRAME(0x10u);
        const u32 value = func_08A6158C(game, b);
        assign_member_holder_from_argument(game, b, value); // v0 stays this call's result
        kind = a->kind;
    } else {
         // v0 stays the failed range test
    }
    func_08A615D4(game, b, kind);
}

// Class_08CD3100_hold_top_value(this, handle): p = func_08A6158C(handle); then the tail call assign_member_holder_from_argument(handle, p). v0 / v1 / f0 are func_08A6158C's.
// Branches: none, the function is straight-line.
GT_FUNCTION(0x08C21C08u, Class_08CD3100_hold_top_value, Word, (Game &game, u32, Ptr<Object_08A61584> handle)) {
    u32 result = 0u;
    {
        GT_FRAME(0x10u);
        result = func_08A6158C(game, handle);
    }
    return assign_member_holder_from_argument(game, handle, result);
}

GT_FUNCTION(0x08C21C68u, hModuleVariable_set_held_value, Word, (Game &game, Ptr<hModuleVariable> self, Ptr<Object_08C21C68_1> object)) {
    const Ptr<u32> member = address_of(self->value_holder);
    if (member == object) return member;
    return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), object->f0);
}

GT_FUNCTION(0x08C21D48u, Class_08CD2B10_assign_array_to_targets, Word, (Game &game, Ptr<Object_08A616AC> record, Ptr<Object_08A61584> vm)) {
    constexpr u32 kIsArraySlot = 0x78u;
    constexpr u32 kSizeSlot = 0x7Cu;
    constexpr u32 kSetSlot = 0xC4u;
    constexpr u32 kGetSlot = 0x84u;
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(Object_08A5BAD8, self_ref, 0x14u);
    GT_LOCAL(u32, wrap_ref, 0x18u);

    const Ptr<u32> self_slot = func_08A6158C(game, vm);
    const Ptr<u32> arguments = func_08A6159C(game, vm, record->f8.count);
    Holder_copy_3(game, address_of(self_ref), self_slot);
    Ptr<Object_08A8220C> self = *self_slot;
    if (self == 0u) gt_core_null_object_check(game);
    if (call_virtual(game, self, kIsArraySlot, {self}).v0 == 0u) {
        ArrayObject_make(game, &wrap_ref, 1u);
        const u32 entry = word(game, wrap_ref + 0x14u);
        if (self_slot != entry) gt_core_holder_reset(game, entry, *self_slot);
        gt_core_holder_reset(game, &self_ref, wrap_ref);
        gt_core_holder_destroy(game, &wrap_ref);
    }
    self = self_ref.core;
    const s32 count = static_cast<s32>(record->f8.count);
    if (self == 0u) gt_core_null_object_check(game);
    const s32 held = static_cast<s32>(call_virtual(game, self, kSizeSlot, {self}).v0);

    if (count > 0) {
        if (count == held) {
            for (s32 index = 0; index != count; ++index)
                {
                    Ptr<Object_08C21D48_element> element = arguments[index];
                    u32 temporary = frame.at(0x10u);
                    u32 index_given = static_cast<u32>(index);
                    if (element == 0u) gt_core_null_object_check(game);
                    const u32 setter = element->f0->fC4;
                    const u32 self = self_ref.core;
                    if (self == 0u) gt_core_null_object_check(game);
                    call_virtual(game, self, kGetSlot, {temporary, self, index_given});
                    call_address(game, setter, {element, temporary});
                    gt_core_holder_destroy(game, temporary);
                }
        } else if (held < count) {
            s32 index = 0;
            for (; index < held; ++index)
                {
                    Ptr<Object_08C21D48_element_v2> element = arguments[index];
                    u32 temporary = frame.at(0x0Cu);
                    u32 index_given = static_cast<u32>(index);
                    if (element == 0u) gt_core_null_object_check(game);
                    const u32 setter = element->f0->fC4;
                    const u32 self = self_ref.core;
                    if (self == 0u) gt_core_null_object_check(game);
                    call_virtual(game, self, kGetSlot, {temporary, self, index_given});
                    call_address(game, setter, {element, temporary});
                    gt_core_holder_destroy(game, temporary);
                }
            for (; index < count; ++index) {
                const Ptr<Object_08C21D48_element_v3> element = arguments[index];
                if (element == 0u) gt_core_null_object_check(game);
                const u32 setter = element->f0->fC4;
                Holder_make_empty(game, address_of(local_8));
                call_address(game, setter, {element, address_of(local_8)});
                gt_core_holder_destroy(game, &local_8);
            }
        } else {
            s32 index = 0;
            for (; index < count - 1; ++index)
                {
                    Ptr<Object_08C21D48_element_v4> element = arguments[index];
                    u32 temporary = frame.at(4u);
                    u32 index_given = static_cast<u32>(index);
                    if (element == 0u) gt_core_null_object_check(game);
                    const u32 setter = element->f0->fC4;
                    const u32 self = self_ref.core;
                    if (self == 0u) gt_core_null_object_check(game);
                    call_virtual(game, self, kGetSlot, {temporary, self, index_given});
                    call_address(game, setter, {element, temporary});
                    gt_core_holder_destroy(game, temporary);
                }
            ArrayObject_make(game, &wrap_ref, static_cast<u32>(held - count + 1));
            for (s32 source = index; source < held; ++source) {
                const Ptr<Object_08C21D48_rebuilt> rebuilt = wrap_ref;
                if (rebuilt == 0u) gt_core_null_object_check(game);
                const u32 object = self_ref.core;
                if (object == 0u) gt_core_null_object_check(game);
                call_virtual(game, object, kGetSlot, {address_of(local_0), object, static_cast<u32>(source)});
                const u32 slot = rebuilt->slot_base + 4u * static_cast<u32>(source - count + 1);
                if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
                gt_core_holder_destroy(game, &local_0);
            }
            const Ptr<Object_08C21D48_last> last = word(game, arguments + 4u * static_cast<u32>(count) - 4u);
            if (last == 0u) gt_core_null_object_check(game);
            call_pointer(game, last->method_table->fC4, {last, address_of(wrap_ref)});
            gt_core_holder_destroy(game, &wrap_ref);
        }
    }
    func_08A61584(game, vm, pointer_cast<Object_08A61584_1>(&self_ref));
    return gt_core_holder_destroy(game, &self_ref.core);
}

// Clears the entries of a pointer array (Class_08CD2F98_assign_list_to_targets): drops each non-null element through its
// virtual slot 0xC4 with a freshly built argument (Holder_make_empty / Holder_copy_3, released with
// gt_core_holder_destroy), or when the flag byte at +0xC is set rebuilds a sub-array around the last entry
// and drops it through slot 0xC4 before the trailing entries go. Null elements and a null object
// are reported through gt_core_null_object_check(0x08CB0284).
// Assigns the elements of a list value to the word(self+8) targets of a multiple assignment (`a, b, c = list`); targets may be null. With the
// byte +0xC set the last target takes the rest as a list of its own. A value that is no list is put in a list of one first; targets
// past the end get the value 0x08A76AA0 makes (0x08A98A70, an empty list, for a last target that takes the rest).
GT_FUNCTION(0x08C221B0u, Class_08CD2F98_assign_list_to_targets, Void, (Game &game, Ptr<Object_08A61838> self, Ptr<Object_08A61584> thread)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(Object_08A5BAD8, value, 0x1Cu);
    GT_LOCAL(u32, made, 0x20u);
    const auto report_null = [&](u32 pointer) {
        if (pointer == 0u) gt_core_null_object_check(game);
    };
    const auto method = [&](Ptr<Object_08C221B0_object_method> object, u32 offset) { return word(game, object->f0 + offset); };
    const auto destroy = [&](Ptr<u32> holder) { gt_core_holder_destroy(game, holder); };
    const auto element = [&](u32 out, u32 index) {  // out = the list's element `index`
        const u32 list = value.core;
        report_null(list);
        call_pointer(game, method(list, 0x84u), {out, list, index});
    };
    const auto assign = [&](u32 setter, u32 target, Ptr<u32> holder) {  // setter = the target's method 0xC4, read before the value is made
        call_pointer(game, setter, {target, holder});
        destroy(holder);
    };

    const Ptr<Object_08C221B0_last_slot> targets = func_08A6159C(game, thread, self->target_index.count);
    const Ptr<u32> source = func_08A6158C(game, thread);
    Holder_copy_3(game, address_of(value), source);
    const Ptr<Object_08A8220C> object = *source;
    report_null(object);
    if (call_pointer(game, method(pointer_cast<Object_08C221B0_object_method>(object), 0x78u), {object}).v0 == 0u) {
        ArrayObject_make(game, &made, 1u);
        const u32 first = word(game, made + 0x14u);
        if (first != source) gt_core_holder_reset(game, first, *source);
        gt_core_holder_reset(game, &value, made);
        destroy(&made);
    }

    const u32 list = value.core;
    const s32 count = static_cast<s32>(self->target_index.count);
    report_null(list);
    const s32 total = static_cast<s32>(call_pointer(game, method(list, 0x7Cu), {list}).v0);
    const s32 last = count - 1;
    const Ptr<Object_08C221B0_last_slot> last_slot = targets + static_cast<u32>(last) * 4u;
    const auto target_at = [&](s32 index) { return u32(targets[index].f0); };
    if (total >= count) {
        for (s32 i = 0; i < last; ++i) {
            const u32 target = target_at(i);
            if (target == 0u) continue;
            const u32 setter = method(target, 0xC4u);
            element(address_of(local_18), static_cast<u32>(i));
            assign(setter, target, &local_18);
        }
        u32 target = last_slot->f0;
        if (target != 0u && self->versioned_flag == 0u) {
            const u32 setter = method(target, 0xC4u);
            element(address_of(local_14), static_cast<u32>(last));
            assign(setter, target, &local_14);
        } else if (target != 0u) {
            const s32 rest = total - last;
            GT_LOCAL(u32, item, 0x10u);
            ArrayObject_make(game, &made, static_cast<u32>(rest));
            for (s32 i = 0; i < rest; ++i) {
                const u32 slot = word(game, made + 0x14u) + static_cast<u32>(i) * 4u;
                element(address_of(item), static_cast<u32>(i + last));
                if (slot != address_of(item)) gt_core_holder_reset(game, slot, item);
                destroy(&item);
            }
            target = last_slot->f0;
            report_null(target);
            assign(method(target, 0xC4u), target, &made);
        }
    } else {
        for (s32 i = 0; i < total; ++i) {
            const u32 target = target_at(i);
            if (target == 0u) continue;
            const u32 setter = method(target, 0xC4u);
            element(address_of(local_C), static_cast<u32>(i));
            assign(setter, target, &local_C);
        }
        for (s32 i = total; i < last; ++i) {
            const u32 target = target_at(i);
            if (target == 0u) continue;
            const u32 setter = method(target, 0xC4u);
            Holder_make_empty(game, address_of(local_8));
            assign(setter, target, &local_8);
        }
        const u32 target = last_slot->f0;
        if (target != 0u) {
            const bool takes_rest = self->versioned_flag != 0u;
            const u32 holder = frame.at(takes_rest ? 0u : 4u);
            const u32 setter = method(target, 0xC4u);
            call_address(game, takes_rest ? 0x08A98A70u : 0x08A76AA0u, {holder});
            assign(setter, target, holder);
        }
    }
    func_08A61584(game, thread, pointer_cast<Object_08A61584_1>(&value));
    destroy(&value.core);
}

GT_FUNCTION(0x08C225FCu, Class_08CD3088_append_to_held_vector, Word, (Game &game, u32, Ptr<Object_08A61584> source)) {
    // Appends a1's value to the vector held by the second object, growing it when it is full.
    Ptr<u32> value = 0u;
    Ptr<Object_08B8A03C> vector = 0u;
    Ptr<Object_08B859C4_1> end = 0u;
    {
        GT_FRAME(0x10u);
        value = func_08A6158C(game, source);
        const Ptr<Object_08C225FC_holder> holder = func_08A61594(game, source);
        vector = address_of(holder->f0->f14);
        end = vector->end;
        const u32 capacity = vector->capacity;
        u32 result = capacity;
        if (end != capacity) {
            if (end != 0u) {
                result = Holder_copy_3(game, end, value);
                end = vector->end;
            }
            ++end;
            vector->end = end;
            return result;
        }
    }
    return insert_into_holder_vector(game, vector, end, value);
}

// 0x08C2268C (a0 = an object): sets its vtable to 0x08CD36C0, releases the counted strings at +0x1C and then +0x18 (release_string_data,
// with the frame's two scratch slots), and sets the vtable to 0x08CD3680, which v0 returns.
GT_FUNCTION(0x08C2268Cu, Class_08CD36C0_destroy, Word, (Game &game, Ptr<Object_08C1F654> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_08CD36C0;
    {
        u32 data = object->f1C;
        u32 frame_slot = frame.at(1u);
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
    {
        u32 data = object->string_data;
        u32 frame_slot = frame.at(0u);
        const u32 representation = data - 0xCu;
        if (representation != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, representation);
        }
    }
    object->method_table = methods_08CD3680;
    return methods_08CD3680;
}

// 0x08C22CE4: stores the vtable 0x08CD3150, releases the shared string at +0x14, then calls 0x08A780B0(self).
GT_FUNCTION(0x08C22CE4u, hVoid_destroy, Word, (Game &game, Ptr<hVoid> value)) {
    GT_FRAME(0x20u);
    {
        const Ptr<hVoid> self = value;
        const u32 characters = self->file_name;
        const u32 header = characters - 0xCu;
        self->method_table = methods_of_hVoid;
        if (header != &g_empty_string_sentinel) {
            const s32 remaining = static_cast<s32>(exchange_and_add(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) String_free_block(game, header);
        }
        return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    }
}

// insert_word_vector_element(vector, position, value): the libstdc++ vector<word>::_M_insert_aux: with room, the last word is copied one
// past the end, the end moves and [position, end - 1) is moved up one word (gt_libc_memmove) before *position = *value.
// Full: a new block of twice the size (at least 1 word; throw_length_error(0x08CB026C) at the maximum) from
// allocate_memory(bytes, 4); the halves are copied around the new word (copy_word_range_for_vector_insert), the old range destroyed
// (func_08C1FC00) and freed (free_memory), and begin / end / capacity updated.
GT_FUNCTION(0x08C22ED8u, insert_word_vector_element, Void, (Game &game, Ptr<Object_08C22ED8> vector, Ptr<Object_08C22ED8_1> position, Ptr<Object_08C22ED8_2> value)) {
    GT_FRAME(0x30u);
    Ptr<Object_08C1FC00_1> end = vector->end;
    if (end != vector->capacity) {
        if (end != 0u) {
            end->f0 = word(game, end - 4u);
            end = vector->end;
        }
        vector->end = end + 4u;
        const u32 bytes = (end - 4u - position) & ~3u;
        const u32 copy = value->f0;
        gt_libc_memmove(game, end - bytes, pointer_cast<u8>(position), bytes);
        position->f0 = copy;
        return;
    }
    const u32 count = static_cast<u32>(signed_of(end - vector->begin) >> 2);
    if (count == 0x3FFFFFFFu) throw_length_error(game, text_08CB026C);
    u32 bytes;
    if (count == 0u) bytes = 4u;
    else bytes = count * 2u < count ? 0xFFFFFFFCu : (count * 2u) << 2;
    const u32 block = allocate_memory(game, bytes, 4u);
    const Ptr<Object_08C22ED8_middle> middle = copy_word_range_for_vector_insert(game, vector->begin, position, block);
    if (middle != 0u) middle->f0 = value->f0;
    const Ptr<Object_08C1FC00_1> finish = copy_word_range_for_vector_insert(game, position, vector->end, middle + 4u);
    func_08C1FC00(game, vector->begin, vector->end);
    const u32 begin = vector->begin;
    if (begin != 0u) free_memory(game, begin);
    vector->capacity = block + bytes;
    vector->end = finish;
    vector->begin = block;
}

GT_FUNCTION(0x08C233C0u, func_08C233C0, Word, (Game &game, Ptr<Object_08A61768> self, Ptr<Object_08A61584> a1)) {
    const u32 value = self->f8.f0;
    return append_shared_node(game, a1, value);
}

// Class_08CD2ED0_make_function_object(self = a0, out = a1): builds a 0x34-byte object from self[8] (allocate_memory(0x34, 4) allocates, hCode_construct(object, self[8]) fills it, func_08A90470(sp+0x18, sp+0xC) wraps it: the smart pointer's target is s4). A null self[8] or null target reports through gt_core_null_object_check(0x08CB02F0) and carries on.
// Two lists of 12-byte records are then read from the target (begin / end words at +0x24 and +0x18; count = ((end - begin) >> 2) * 0xAAAAAAAB, the multiplicative inverse of 3): for each list a buffer is made with func_08A6159C(out, count) and, for record i (pointer begin + 12 i + 8), when the buffer slot destination_cursor is not that very pointer gt_core_holder_reset(record + 8, *destination_cursor) is called; destination_cursor += 4 either way.
// Then func_08A61624(out) gives s1 and set_weak_smart_pointer(target, s1) is called, two names are built with Symbol_copy (sp+0x10 from the string at 0x08CF7008, sp from sp+0x10), build_named_method_value(sp+4, sp, sp+0x18) combines them, a 0x18-byte object (allocate_memory(0x18, 4), hFunctionObject_construct_2(object, sp+4)) is wrapped (Holder_copy(sp+0x14, &object)),
// func_08A61584(out, sp+0x14) stores it, and the temporaries are released with gt_core_holder_destroy / Symbol_release. v0 is the last release's.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {kNull});`; `if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {kNull});`; `if (destination_cursor != record) (void)call_set(rt, ctx, 0x08A5BAD8u, {record, word(rt, destination_cursor)});`.
GT_FUNCTION(0x08C238F0u, Class_08CD2ED0_make_function_object, Word, (Game &game, Ptr<Object_08A63848> self, Ptr<Object_08A61584> out)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    GT_LOCAL(u32, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(Object_08A61584_1, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    const Ptr<Object_08A5D7F0_1> source = self->source_holder;
    if (source == 0u) (void)gt_core_null_object_check(game);
    const Ptr<hCode> object = allocate_memory(game, 0x34u, 4u);
    hCode_construct(game, object, source);
    local_C = object;
    func_08A90470(game, &local_18, address_of(local_C));
    const auto copy_list = [&](u32 offset) {
        const u32 target = local_18;
        if (target == 0u) (void)gt_core_null_object_check(game);
        const Ptr<Object_08C238F0_list> list = target + offset;
        const u32 first_count = static_cast<u32>(signed_of(list->end - list->begin) >> 2) * 0xAAAAAAABu;
        Ptr<u32> destination_cursor = func_08A6159C(game, out, first_count);
        u32 row = 0u;
        u32 index = 0u;
        for (;;) {
            const u32 begin = list->begin;
            const u32 end = list->end;
            const u32 count = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;
            const u32 record = row + begin + 8u;
            const bool more = index < count;
            row += 0xCu;
            ++index;
            if (!more) break;
            if (destination_cursor != record) (void)gt_core_holder_reset(game, record, *destination_cursor);
            ++destination_cursor;
        }
    };
    copy_list(0x24u);
    copy_list(0x18u);
    const u32 s1 = func_08A61624(game, out);
    const Ptr<Object_08A90BF4> target = local_18;
    if (target == 0u) (void)gt_core_null_object_check(game);
    set_weak_smart_pointer(game, target, s1);
    Symbol_copy(game, &local_10, table_function_object_symbol);
    Symbol_copy(game, &local_0, &local_10);
    build_named_method_value(game, &local_4, address_of(local_0), address_of(local_18));
    const Ptr<hFunctionObject> second = allocate_memory(game, 0x18u, 4u);
    hFunctionObject_construct_2(game, second, address_of(local_4));
    local_8 = second;
    Holder_copy(game, &local_14.holder, address_of(local_8));
    gt_core_holder_destroy(game, &local_4);
    Symbol_release(game, &local_0);
    func_08A61584(game, out, &local_14);
    gt_core_holder_destroy(game, &local_14.holder);
    Symbol_release(game, &local_10);
    return gt_core_holder_destroy(game, &local_18);
}

} // namespace gt::game
