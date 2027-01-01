// Functions from 08A74000 on, in address order.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A742F8u, hShort_to_string, Word, (Game &game, Ptr<hShort> result, Ptr<Object_08A742F8_1> source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    GT_FRAME(0x20u);
    GT_LOCAL(u32, stream, 4u);
    func_08AAB5DC(game, &stream);
    append_signed_short(game, address_of(stream), static_cast<u32>(source->f14));
    const Ptr<u32> text = func_08AAB540(game, &stream);
    String_copy(game, pointer_cast<Object_08B88F44>(result), text);
    const u32 data = stream;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) String_free_block(game, header);
    }
    return result;
}

GT_FUNCTION(0x08A74418u, Class_08CD3A18_clear_object_and_member, Void, (Game &game, Ptr<Object_08A74418> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)clear_weak_object(game, pointer_cast<Object_08A5D6D0>(self));
    (void)Holder_copy_2(game, address_of(local_0), kLookupTable);
    if (self + 0x14u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A744ACu, Class_08CD3A18_construct_2, Void, (Game &game, Ptr<Object_08A74418> self, u32 base_argument, Ptr<u32> argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD3990_construct(game, address_of(self->method_table), base_argument);
            self->method_table = methods_08CD3A18;
        }
    }
    Holder_copy_3(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A744F0u, build_defined_value_pair, Void, (Game &game, u32 self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A74418> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD3A18_construct_2(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A7263C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A74560u, func_08A74560, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7263C(game, target, source);
}

GT_FUNCTION(0x08A74568u, func_08A74568, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7263C(game, target, source);
}

GT_FUNCTION(0x08A74570u, func_08A74570, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7264C(game, target, source);
}

GT_FUNCTION(0x08A74578u, func_08A74578, Word, (Game &game, u32 target, u32 source)) {
    return func_08A7264C(game, target, source);
}

// send_focus_leave_event with other constants:
GT_FUNCTION(0x08A74580u, send_focus_leave_event_3, Void, (Game &game, u32 self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A74418> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD3A18_construct_2(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A7263C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A745F0u, func_08A745F0, Word, (Game &game, Ptr<Object_08A74418> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD3A18;
        gt_core_holder_destroy(game, address_of(self->held_value));
    }
    return func_08A72654(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A74628u, Class_08CD3A18_destroy, Word, (Game &game, Ptr<Object_08A74418> self)) {
    self->method_table = methods_08CD3A18;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->held_value));
    }
    return func_08A72654(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A74660u, Class_08CD3A18_destroy_and_free, Void, (Game &game, Ptr<Object_08A74418> self)) {
    self->method_table = methods_08CD3A18;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->held_value));
        func_08A72654(game, address_of(self->method_table));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

// Class_08CD3A18_get_held_value(this, out): out = the value the +0x14 object's virtual +0x60 gives when its virtual +0x28
// holds, else the object itself.
GT_FUNCTION(0x08A746A8u, Class_08CD3A18_get_held_value, Void, (Game &game, Ptr<Object_08A74418> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A746A8_object> object = self->held_value;
    if (object != 0u && call_pointer(game, object->method_table->f28, {object}).v0 != 0u) {
        const Ptr<Object_08A746A8_object> source = self->held_value;
        if (source == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, source->method_table->f60, {address_of(local_0), source});
        if (out != address_of(local_0)) (void)gt_core_holder_reset(game, out, local_0);
        gt_core_holder_destroy(game, &local_0);
    } else if (self + 0x14u != out) {
        gt_core_holder_reset(game, out, self->held_value);
    }
}

GT_FUNCTION(0x08A74974u, Class_08CD3A58_clear_object_and_member, Void, (Game &game, Ptr<Object_08A74974> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)clear_weak_object(game, pointer_cast<Object_08A5D6D0>(self));
    (void)func_08A90470(game, &local_0, kLookupTable);
    if (self + 0x14u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A74A08u, Class_08CD3A58_construct_2, Void, (Game &game, Ptr<Object_08A74974> self, u32 base_argument, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD4120_construct(game, address_of(self->method_table), base_argument);
            self->method_table = methods_08CD3A58;
        }
    }
    func_08A90480(game, address_of(self->script_function), argument_value);
}

GT_FUNCTION(0x08A74A4Cu, build_symbol_value_pair, Void, (Game &game, Ptr<u32> self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A74974> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD3A58_construct_2(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A802B4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A74C64u, func_08A74C64, Word, (Game &game, u32 target, u32 source)) {
    return func_08A802B4(game, target, source);
}

GT_FUNCTION(0x08A74C6Cu, func_08A74C6C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A802B4(game, target, source);
}

GT_FUNCTION(0x08A74C74u, func_08A74C74, Word, (Game &game, u32 target, u32 source)) {
    return func_08A802C4(game, target, source);
}

GT_FUNCTION(0x08A74C7Cu, func_08A74C7C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A802C4(game, target, source);
}

GT_FUNCTION(0x08A74C84u, func_08A74C84, Void, (Game &game, u32 self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A74974> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD3A58_construct_2(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A802B4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A74DB4u, func_08A74DB4, Word, (Game &game, Ptr<Object_08A74974> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD3A58;
        gt_core_holder_destroy(game, address_of(self->script_function));
    }
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A74DECu, Class_08CD3A58_destroy, Word, (Game &game, Ptr<Object_08A74974> self)) {
    self->method_table = methods_08CD3A58;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->script_function));
    }
    return func_08A8036C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A74E24u, Class_08CD3A58_destroy_and_free, Void, (Game &game, Ptr<Object_08A74974> self)) {
    self->method_table = methods_08CD3A58;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->script_function));
        func_08A8036C(game, address_of(self->method_table));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

GT_FUNCTION(0x08A74E6Cu, Class_08CD3AA0_clear_and_reset_member, Void, (Game &game, Ptr<Object_08A74E6C> self)) {
    constexpr u32 kLookupTable = &g_empty_holder;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    (void)clear_weak_object(game, pointer_cast<Object_08A5D6D0>(self));
    (void)func_08A90470(game, &local_0, kLookupTable);
    if (self + 0x14u != address_of(local_0)) (void)gt_core_holder_reset(game, self + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
}

GT_FUNCTION(0x08A74EBCu, Class_08CD3AA0_construct, Void, (Game &game, Ptr<Object_08A74E6C> self, u32 base_argument, u32 argument_value)) {
    {
        GT_FRAME(0x10u);
        {
            Class_08CD42B8_construct(game, address_of(self->method_table), base_argument);
            self->method_table = methods_08CD3AA0;
        }
    }
    func_08A90480(game, address_of(self->script_function), argument_value);
}

GT_FUNCTION(0x08A74F00u, build_named_method_value, Void, (Game &game, Ptr<u32> self, u32 x, u32 y)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A74E6C> object = allocate_memory(game, 24u, 4u);
    (void)Class_08CD3AA0_construct(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A86CF8(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A75084u, func_08A75084, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86CF8(game, target, source);
}

GT_FUNCTION(0x08A7508Cu, func_08A7508C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86CF8(game, target, source);
}

GT_FUNCTION(0x08A75094u, func_08A75094, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86D08(game, target, source);
}

GT_FUNCTION(0x08A7509Cu, func_08A7509C, Word, (Game &game, u32 target, u32 source)) {
    return func_08A86D08(game, target, source);
}

GT_FUNCTION(0x08A750A4u, Class_08CD3AA0_call_stored_function_with_empty, Void, (Game &game, Ptr<Object_08A74E6C> self, Ptr<Object_08A750A4_1> holder, u32 third, u32 fourth)) {
    // Calls the object's handler with an empty string built on the stack.
    GT_FRAME(0x30);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A61584> object = holder->f0;
    if (object == 0) gt_core_null_object_check(game);
    Holder_make_empty(game, address_of(local_0));
    call_script_function(game, object, address_of(self->script_function), address_of(local_0), third, fourth);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08A75124 (a0 = self, a1, a2): allocate 0x18, constructor 0x08A74EBC, consumer 0x08A86CF8.
GT_FUNCTION(0x08A75124u, func_08A75124, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<Object_08A74E6C> block = allocate_memory(game, 0x18u, 4u);
    Class_08CD3AA0_construct(game, block, a1, a2);
    put(game, sp, block);
    return func_08A86CF8(game, self, sp);
}

// Class_08CD3AA0_run_function_with_empty_argument(this, out, a, b): out = run_function_to_completion(object, this + 0x14, &fresh, a, b) for the object
// hThread_new_object gives.
GT_FUNCTION(0x08A75194u, Class_08CD3AA0_run_function_with_empty_argument, Void, (Game &game, Ptr<Object_08A74E6C> self, u32 out, u32 a, u32 b)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)hThread_new_object(game, &local_8);
    const Ptr<Object_08A61584> object = local_8;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)run_function_to_completion(game, address_of(local_4), object, address_of(self->script_function), address_of(local_0), a, b);
    if (out != address_of(local_4)) (void)gt_core_holder_reset(game, out, local_4);
    (void)gt_core_holder_destroy(game, &local_4);
    (void)gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_8);
}

GT_FUNCTION(0x08A75264u, func_08A75264, Word, (Game &game, Ptr<Object_08A74E6C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD3AA0;
        gt_core_holder_destroy(game, address_of(self->script_function));
    }
    return func_08A86D24(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A7529Cu, Class_08CD3AA0_destroy, Word, (Game &game, Ptr<Object_08A74E6C> self)) {
    self->method_table = methods_08CD3AA0;
    {
        GT_FRAME(0x10u);
        gt_core_holder_destroy(game, address_of(self->script_function));
    }
    return func_08A86D24(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A752D4u, Class_08CD3AA0_destroy_and_free, Void, (Game &game, Ptr<Object_08A74E6C> self)) {
    self->method_table = methods_08CD3AA0;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, address_of(self->script_function));
        func_08A86D24(game, address_of(self->method_table));
    }
    if (true) free_memory(game, self);
    else free_memory_2(game, self);
}

// Class_08CD3AE8_get_or_create_cached_value(this, b, p) -> get_or_create_cached_value(*p, b, this + 0x14, this + 0x18) (gt_core_null_object_check(message)
// when *p is null).
GT_FUNCTION(0x08A75410u, Class_08CD3AE8_get_or_create_cached_value, Word, (Game &game, Ptr<Object_08A7531C> self, Ptr<Object_08A75410_1> b, Ptr<Object_08A75410_2> holder)) {
    const Ptr<Object_08A79DD4> object = holder->f0;
    if (object == 0u) {
        GT_FRAME(0x10u);
        gt_core_null_object_check(game);
    }
    return get_or_create_cached_value(game, object, b, address_of(self->symbol), self + 0x18u);
}

// Class_08CD3AE8_set_or_erase_own_entry(this, holder, x): set_or_erase_entry_2(the held object, this + 0x14, x).
GT_FUNCTION(0x08A7546Cu, Class_08CD3AE8_set_or_erase_own_entry, Void, (Game &game, Ptr<Object_08A7531C> self, Ptr<Object_08A7546C_1> holder, Ptr<Object_08A7546C_2> x)) {
    const Ptr<Object_08A7A0D8> object = holder->f0;
    {
        GT_FRAME(0x10u);
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    set_or_erase_entry_2(game, object, address_of(self->symbol), x);
}

GT_FUNCTION(0x08A754C4u, func_08A754C4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A982BC(game, target, source);
}

GT_FUNCTION(0x08A754CCu, func_08A754CC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A982BC(game, target, source);
}

GT_FUNCTION(0x08A754D4u, func_08A754D4, Word, (Game &game, u32 target, u32 source)) {
    return func_08A982CC(game, target, source);
}

GT_FUNCTION(0x08A754DCu, func_08A754DC, Word, (Game &game, u32 target, u32 source)) {
    return func_08A982CC(game, target, source);
}

// Destructor: two members, then the base.
GT_FUNCTION(0x08A754E4u, destroy_symbol_and_holder, Word, (Game &game, Ptr<Object_08A7531C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD3AE8;
        gt_core_holder_destroy(game, self + 0x18u);
        Symbol_release(game, address_of(self->symbol));
    }
    return func_08A982D4(game, address_of(self->method_table));
}

GT_FUNCTION(0x08A75524u, Class_08CD3AE8_destroy, Word, (Game &game, Ptr<Object_08A7531C> self)) {
    {
        GT_FRAME(0x10u);
        {
            self->method_table = methods_08CD3AE8;
            gt_core_holder_destroy(game, self + 0x18u);
            Symbol_release(game, self + 0x18u - 4u);
        }
    }
    return func_08A982D4(game, address_of(self->method_table));
}

// Class_08CD3AE8_destroy_and_free(this): deleting destructor (member +0x18 released, +0x14 via Symbol_release,
// func_08A982D4, 28 bytes).
GT_FUNCTION(0x08A75564u, Class_08CD3AE8_destroy_and_free, Void, (Game &game, Ptr<Object_08A7531C> self)) {
    self->method_table = methods_08CD3AE8;
    {
        GT_FRAME(0x10u);
        (void)gt_core_holder_destroy(game, self + 0x18u);
        (void)Symbol_release(game, address_of(self->symbol));
        func_08A982D4(game, address_of(self->method_table));
    }
    free_memory(game, self);
}

GT_FUNCTION(0x08A758BCu, create_and_add_object, Void, (Game &game, u32 self, u32 x, Ptr<Object_08808D54> y, u32 z)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A7531C> object = allocate_memory(game, 28u, 4u);
    (void)Class_08CD3AE8_construct_2(game, object, x, y, z);
    put(game, frame.at(0u), object);
    func_08A982BC(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A7593Cu, create_and_add_object_2, Word, (Game &game, u32 self, u32 holder, Ptr<Object_08808D54> name, u32 argument)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A7531C> object = allocate_memory(game, 0x1Cu, 4u);
    Class_08CD3AE8_construct_2(game, object, holder, name, argument);
    put(game, frame.at(0u), object);
    return func_08A982BC(game, self, frame.at(0u));
}

// get_item_count_minus_one(vector) -> the item count (4-byte items) minus one, at least 1.
GT_FUNCTION(0x08A759BCu, get_item_count_minus_one, Word, (Game &game, Ptr<Object_08A759BC> self)) {
    const auto count = static_cast<s32>(self->end - self->f0) >> 2;
    return count < 2 ? 1u : static_cast<u32>(count - 1);
}

// copy_symbol_at_index(holder *out, holder **array, i) -> out, after Symbol_copy(out, &(*array)[i]).
GT_FUNCTION(0x08A759E0u, copy_symbol_at_index, Void, (Game &game, Ptr<u32> out, Ptr<Object_08A759E0_1> object, u32 index)) {
    GT_FRAME(0x10u);
    (void)Symbol_copy(game, out, object->symbols + (index << 2));
}

// copy_last_symbol(this, other) -> this, after copying the counted pointer at other's +0x4 minus 4
// (Symbol_copy).
GT_FUNCTION(0x08A75A14u, copy_last_symbol, Void, (Game &game, Ptr<u32> self, Ptr<Object_08A75A14_1> object)) {
    const Ptr<u32> from = object->f4 - 4u;
    {
        GT_FRAME(0x10u);
        (void)Symbol_copy(game, self, from);
    }
}

// func_088CE8A4 with other constants:
GT_FUNCTION(0x08A75A44u, func_08A75A44, Word, (Game &game, Ptr<Object_08A75A44> self)) {
    const u32 first = self->f4;
    const Ptr<Object_08A75A44_second> second = word(game, first + 0xFFFFFFFCu);
    return second->f4;
}

// 0x08A75A54: String_copy(a0, *(*(object + 4) - 4) + 4); v0 = a0.
GT_FUNCTION(0x08A75A54u, copy_last_item_string, Word, (Game &game, u32 self, Ptr<Object_08A75A54_1> object)) {
    GT_FRAME(0x10u);
    const Ptr<u32> argument_value = word(game, object->f4 - 4u) + 4u;
    String_copy(game, self, argument_value);
    return self;
}

// destroy_symbol_vector(vector): destroys the elements (release_symbol_range) and frees the storage.
GT_FUNCTION(0x08A75A88u, destroy_symbol_vector, Void, (Game &game, Ptr<u32> vec)) {
    GT_FRAME(0x20u);
    (void)release_symbol_range(game, *vec, vec[1u]);
    const Ptr<Object_08838DA8_1> data = *vec;
    if (data == 0u) return;
    const auto bytes = static_cast<u32>((static_cast<s32>(vec[2u] - data) >> 2) << 2);
    free_memory(game, data);
}

// make_single_element_vector(vector *out, value): out = a one-element vector of values (fill_construct_symbols_2 fills it from
// a fresh get_global_reference), its element then assigned value (kKeyCopy).
GT_FUNCTION(0x08A75BDCu, make_single_element_vector, Void, (Game &game, Ptr<Object_08A75BDC> out, Ptr<Object_08A6A23C_1> value)) {
    out->f0 = 0u;
    out->f4 = 0u;
    out->f8 = 0u;
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<u32> data = allocate_memory(game, 4u, 4u);
    out->f8 = data + 4u;
    out->f0 = data;
    out->f4 = data;
    (void)get_global_reference(game, &local_4);
    (void)fill_construct_symbols_2(game, data, 1u, &local_4);
    (void)Symbol_release(game, &local_4);
    const Ptr<u32> first = out->f0;
    out->f4 = first + 4u;
    assign_reference_2(game, first, value);
}

// 0x08A75C80 (a0 = object, a1 = range pointer): resets the object, allocates the range size (rounded down to 4) through 0x08A5BC20,
// and fills it through 0x08C250A0 with a3 = the frame's scratch word; v0 = that result.
GT_FUNCTION(0x08A75C80u, construct_from_range, Word, (Game &game, Ptr<Object_08A75C80> object, Ptr<Object_08A75C80_1> range)) {
    GT_FRAME(0x20u);
    // The asm loads both range words before the first store (object+4 may alias range).
    u32 size = range->f4 - range->begin;
    size &= ~3u;
    object->f4 = 0u;
    object->f0 = 0u;
    object->f8 = 0u;
    const u32 begin = allocate_memory(game, size, 4u);
    const u32 end = begin + size;
    object->f0 = begin;
    object->f4 = begin;
    // Both range words are reloaded before the store of object+8 (the call's delay slot), which may alias them.
    const u32 last = range->f4;
    const u32 first = range->begin;
    object->f8 = end;
    const u32 result = copy_construct_symbol_range(game, first, last, begin);
    object->f4 = result;
    return result;
}

// Vector copy constructors: copy_construct_symbol_vector(dst, src) (words, copy_construct_symbol_range), copy_color_array_storage(dst, src)
// (32-byte elements via gt_libc_memalign(16, n) and copy_20_byte_record_range, plus +0xC).
GT_FUNCTION(0x08A75D04u, copy_construct_symbol_vector, Word, (Game &game, Ptr<u32> dst, Ptr<Object_08A75D04_1> src)) {
    dst[1u] = 0u;
    *dst = 0u;
    dst[2u] = 0u;
    const u32 bytes = (src->end - src->begin) & ~3u;
    GT_FRAME(0x20u);
    const Ptr<Object_08838DA8_1> data = allocate_memory(game, bytes, 4u);
    *dst = data;
    dst[1u] = data;
    dst[2u] = data + bytes;
    const Ptr<Object_08838DA8_1> result = copy_construct_symbol_range(game, src->begin, src->end, data);
    dst[1u] = result;
    return result;
}

// 0x08A760B4 (a0 = a vector-owning object, a1 = the two-word source range): by element count (word +4 - word +0 over
// four) either reserve through 0x08C24FDC / 0x08C254A8 around a 0x08A696E4 / 0x08A69D68 temporary, or, for the count
// of two and up whose first word is not the global 0x08CF6FDC, the same with 0x08A696E4 / 0x08A69D68 once and then
// 0x08A6A23C per element; every path but the two small ones ends in 0x08A75DB8 on a0. A negative count returns 1.
GT_FUNCTION(0x08A760B4u, assign_name_path, Void, (Game &game, Ptr<Object_089E8408_current> self, Ptr<Object_08A760B4_1> source)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08A6A23C_1> first = source->begin;
    s32 count = static_cast<s32>(static_cast<s32>(source->end - first) >> 2);

    if (count == 0) {
        GT_LOCAL(u32, temporary, 0xCu);
        get_global_reference(game, &temporary);
        const Ptr<Object_08BF0C9C_1> end = self->f0[1u];
        const Ptr<u32> begin = self->f0[0u];
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        if (size < 2u) {
            insert_symbol_copies(game, self, end, 1u - size, &temporary);
        } else {
            erase_symbol_range(game, pointer_cast<Object_08C24FDC>(self), begin + 4u, end);
        }
        Symbol_release(game, &temporary);
        assign_reference_2(game, self->f0[0u], pointer_cast<Object_08A6A23C_1>(&g_empty_symbol));
        return;
    }
    if (count == 1) {
        GT_LOCAL(u32, temporary, 8u);
        get_global_reference(game, &temporary);
        const Ptr<Object_08BF0C9C_1> end = self->f0[1u];
        const Ptr<u32> begin = self->f0[0u];
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        if (size < 2u) {
            insert_symbol_copies(game, self, end, 1u - size, &temporary);
        } else {
            erase_symbol_range(game, pointer_cast<Object_08C24FDC>(self), begin + 4u, end);
        }
        Symbol_release(game, &temporary);
        assign_reference_2(game, self->f0[0u], source->begin);
        return;
    }
    if (count < 2) {
        return;
    }

    if (first->reference == g_empty_symbol) {
        GT_LOCAL(u32, temporary, 4u);
        get_global_reference(game, &temporary);
        const Ptr<Object_08BF0C9C_1> end = self->f0[1u];
        const Ptr<u32> begin = self->f0[0u];
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        if (static_cast<u32>(count) < size) {
            erase_symbol_range(game, pointer_cast<Object_08C24FDC>(self), begin + static_cast<u32>(count) * 4u, end);
        } else {
            insert_symbol_copies(game, self, end, static_cast<u32>(count) - size, &temporary);
        }
        count -= 1;
        Symbol_release(game, &temporary);
        for (u32 element = 0; element != static_cast<u32>(count); ++element) {
            assign_reference_2(game, self->f0[0u] + element * 4u, source->begin + (element + 1u) * 4u);
        }
    } else {
        GT_LOCAL(u32, temporary, 0u);
        get_global_reference(game, &temporary);
        const Ptr<Object_08BF0C9C_1> end = self->f0[1u];
        const Ptr<u32> begin = self->f0[0u];
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        const u32 next = static_cast<u32>(count) + 1u;
        if (next < size) {
            erase_symbol_range(game, pointer_cast<Object_08C24FDC>(self), begin + next * 4u, end);
        } else {
            insert_symbol_copies(game, self, end, next - size, &temporary);
        }
        Symbol_release(game, &temporary);
        for (u32 element = 0; element < static_cast<u32>(count); ++element) {
            assign_reference_2(game, self->f0[0u] + element * 4u, source->begin + element * 4u);
        }
    }
    join_leading_names_into_last(game, self);
}

// func_08A76724(this): clears +0x8, +0x0, +0x4, then parse_name_path(this).
GT_FUNCTION(0x08A76724u, func_08A76724, Void, (Game &game, Ptr<Object_089E8408_current> self, u32 source)) {
    for (const u32 offset : {0x8u, 0x0u, 0x4u}) put(game, self + offset, 0u);
    parse_name_path(game, self, source);
}

GT_FUNCTION(0x08A76734u, func_08A76734, Void, (Game &game, Ptr<Object_089E8408_current> self, u32 source)) {
    self->capacity[0u] = 0u;
    self->f0[0u] = 0u;
    self->f0[1u] = 0u;
    parse_name_path(game, self, source);
}

GT_FUNCTION(0x08A76744u, func_08A76744, Void, (Game &game, Ptr<Object_089E8408_current> self, u32 source)) {
    self->capacity[0u] = 0u;
    self->f0[0u] = 0u;
    self->f0[1u] = 0u;
    assign_name_path(game, self, source);
}

GT_FUNCTION(0x08A76754u, func_08A76754, Void, (Game &game, Ptr<Object_089E8408_current> self, u32 source)) {
    self->capacity[0u] = 0u;
    self->f0[0u] = 0u;
    self->f0[1u] = 0u;
    assign_name_path(game, self, source);
}

GT_FUNCTION(0x08A76764u, func_08A76764, Void, (Game &game, Ptr<Object_08A76764> self, u32 source)) {
    const Ptr<Object_08A76764> answer = self;
    self->f4 = 1u;
    const u32 destination = self + 8u;
    answer->f0 = 0u;
    func_08A68FD4(game, destination, source);
}

GT_FUNCTION(0x08A768CCu, func_08A768CC, Void, (Game &game, Ptr<Object_08A62908_1> self)) {
    const u32 value = self->indent_level + 1u;
    self->indent_level = value;
}

GT_FUNCTION(0x08A768E0u, func_08A768E0, Void, (Game &game, Ptr<Object_08A62908_1> self)) {
    const u32 value = self->indent_level + 0xFFFFFFFFu;
    self->indent_level = value;
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08A768F4 (a0 = object, a1 = string): walks the string and, per character, calls a handler with a class string
// (control characters 7..13 pick one of seven names, printable ones another, the rest a third).
GT_FUNCTION(0x08A768F4u, print_escaped_string, Void, (Game &game, Ptr<Object_08A62908_1> self, Ptr<s8> str, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    // The strings for '\a' .. '\r', in the order the jump table at 0x08C8F014 picks them (not by address).
    static const u32 kControlNames[7] = {text_08CB0E10, text_08CB0E14, text_08CB0E24, text_08CB0E1C,
                                         text_08CB0E28, text_08CB0E18, text_08CB0E20};
    for (;;) {
        const s32 c = *str;
        if (c == 0) break;
        const u32 control = static_cast<u32>(c - 7);
        if (control < 7u) {
             // v0 = the jump table slot when the handler runs
            forward_string_with_length(game, self, kControlNames[control]);
        } else if (static_cast<u32>(c - 0x20) < 0x5Fu) {
            print_indented_format(game, self, text_08CB0E2C);
        } else {
            print_indented_format(game, self, text_08CB0E30);
        }
        ++str;
    }
}

// func_08A76764 with other constants:
GT_FUNCTION(0x08A76A3Cu, func_08A76A3C, Word, (Game &game, Ptr<Object_08A76A3C> self, u32 source)) {
    const Ptr<Object_08A76A3C> answer = self;
    self->f4 = 1u;
    const u32 destination = self + 8u;
    answer->f0 = 0u;
    return func_08A68FD4(game, destination, source);
}

// Marks the object and jumps to initialise the part at +8.
GT_FUNCTION(0x08A76A54u, reset_value_and_set_flag, Word, (Game &game, Ptr<Object_08A76A54> self)) {
    self->f4 = 1u;
    self->f0 = 0u;
    return func_08A68FE4(game, self + 8u, &g_empty_holder);
}

// Marks +4 as 1, clears +0 and tail-calls func_08A68FE4 on the sub-object at +8.
GT_FUNCTION(0x08A76A74u, reset_value_and_set_flag_2, Word, (Game &game, Ptr<Object_08A76A74> self)) {
    self->f4 = 1u;
    self->f0 = 0u;
    return func_08A68FE4(game, self + 0x8u, &g_empty_holder);
}

GT_FUNCTION(0x08A76A94u, hObject_the_class, Word, (Game &game)) {
    return g_hobject_class;
}

// Holder_make_empty(key): gt_core_holder_copy_2(key, the table at 0x08CF6ED8).
GT_FUNCTION(0x08A76AA0u, Holder_make_empty, Word, (Game &game, u32 target)) {
    constexpr u32 kLookupTable = &g_empty_holder; return gt_core_holder_copy_2(game, target, kLookupTable); }

GT_FUNCTION(0x08A76AACu, Holder_copy_2, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy_2(game, target, source);
}

GT_FUNCTION(0x08A76AB4u, Holder_copy, Word, (Game &game, Ptr<u32> target, u32 source)) {
    return gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(target), source);
}

GT_FUNCTION(0x08A76ABCu, Holder_copy_3, Word, (Game &game, u32 target, Ptr<u32> source)) {
    return gt_core_holder_copy(game, target, pointer_cast<Object_08A5BA78_1>(source));
}

GT_FUNCTION(0x08A76AC4u, Holder_copy_4, Word, (Game &game, u32 target, u32 source)) {
    return gt_core_holder_copy(game, target, source);
}

// SlotObject_construct(list): an empty list, then the derived vtable and +0xC/+0x10 cleared.
GT_FUNCTION(0x08A76ACCu, SlotObject_construct, Void, (Game &game, Ptr<Object_08A76ACC> self)) {
    constexpr u32 kListVtable2 = methods_of_hObject;
    {
        GT_FRAME(0x10u);
        (void)Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    }
    self->method_table = kListVtable2;
    self->f10 = 0u;
    self->fC = 0u;
}

// Calls 08A5B828 on self, then sets self's vtable to 08CD3C58 and clears the words at +0x0C and +0x10.
GT_FUNCTION(0x08A76B04u, hObject_construct, Void, (Game &game, Ptr<Object_08A76B04> self)) {
    GT_FRAME(0x10u);
    {
        Class_08CD2318_construct(game, pointer_cast<Object_08A5B828>(self));
    }
    const u32 vtable = methods_of_hObject;
    self->method_table = vtable;
    self->f10 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08A76B3Cu, func_08A76B3C, Word, (Game &game, u32 target)) {
    return gt_core_holder_copy_2(game, target, &g_empty_holder);
}

GT_FUNCTION(0x08A76B48u, Object_dump, Void, (Game &)) {
}

GT_FUNCTION(0x08A76B50u, hObject_make_class, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 result = create_flagged_module(game);
    g_hobject_class = result;
    return result;
}

GT_FUNCTION(0x08A76B74u, hObject_forget_class, Word, (Game &game)) {
    g_hobject_class = 0u;
    return ((data_h_object_class) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A76B80u, func_08A76B80, Void, (Game &)) {
}

GT_FUNCTION(0x08A76B88u, hObject_get_item, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A76BB0u, hObject_set_item, Void, (Game &)) {
}

GT_FUNCTION(0x08A76BB8u, hObject_length, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76BC0u, hObject_resize, Void, (Game &)) {
}

GT_FUNCTION(0x08A76BC8u, hObject_get_element, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A76BF0u, hObject_set_element, Void, (Game &)) {
}

GT_FUNCTION(0x08A76BF8u, hObject_make_empty_value, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A76C20u, hObject_key_count, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76C28u, hObject_has_key, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76C30u, hObject_make_empty_value_2, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A76C58u, func_08A76C58, Void, (Game &)) {
}

GT_FUNCTION(0x08A76C60u, hObject_make_empty_holder, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A76C88u, hObject_make_null_value, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        func_08A84EE8(game, self, &g_empty_holder);
        return self;
    }
}

GT_FUNCTION(0x08A76CB8u, hObject_make_null_value_2, Word, (Game &game, u32 value)) {
    GT_FRAME(0x10u);
    {
        const u32 self = value;
        func_08A84EE8(game, self, &g_empty_holder);
        return self;
    }
}

GT_FUNCTION(0x08A76CE8u, hObject_byte_address, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76CF0u, hObject_copy_bytes, Void, (Game &)) {
}

GT_FUNCTION(0x08A76CF8u, func_08A76CF8, Void, (Game &)) {
}

GT_FUNCTION(0x08A76D68u, hObject_assign_value, Void, (Game &)) {
}

GT_FUNCTION(0x08A76D70u, hObject_converted, Word, (Game &game, u32 self)) {
    GT_FRAME(0x10u);
    Holder_make_empty(game, self);
    return self;
}

GT_FUNCTION(0x08A76D98u, func_08A76D98, Void, (Game &)) {
}

GT_FUNCTION(0x08A76DA0u, func_08A76DA0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A76DA8u, hObject_to_bool, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DB0u, hObject_to_int8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DB8u, hObject_to_int16, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DC0u, hObject_to_int32, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DC8u, hObject_to_int64, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08A76DD4u, hObject_to_uint8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DDCu, hObject_to_uint16, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DE4u, hObject_to_uint32, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DECu, hObject_to_uint64, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08A76DF8u, hObject_to_float, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08A76E00u, hObject_to_double, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08A76E0Cu, hObject_to_symbol, Word, (Game &game, Ptr<u32> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<u32> self = value;
        Symbol_copy(game, self, &g_empty_symbol);
        return self;
    }
}

// hObject_forward_to_class_method(object, a, b): the object's class (its virtual +0x24), then that class's virtual
// +0x10C (class, a, b).
GT_FUNCTION(0x08A76E3Cu, hObject_forward_to_class_method, Word, (Game &game, Ptr<hObject> object, u32 a, u32 b)) {
    u32 cls;
    {
        GT_FRAME(0x10u);
        cls = call_pointer(game, object->class_object->f24, {object}).v0;
    }
    return call_address(game, Ptr<Object_08A76E3C_cls>(cls)->f0->f10C, {cls, a, b}).v0;
}

// func_08A76E88(this) -> whether the word at +0x10 is set.
GT_FUNCTION(0x08A76E88u, func_08A76E88, Word, (Game &game, Ptr<Object_08A76E88> self)) {
    return self->f10 != 0u ? 1u : 0u;
}

// func_08C5A5B4 with other constants:
GT_FUNCTION(0x08A76EF0u, hObject_call_virtual_and_return_self, Word, (Game &game, u32 self, Ptr<Object_08A76EF0_1> object)) {
    const Ptr<Object_08A76EF0_table> table = object->method_table;
    const u32 target = table->target;
    GT_FRAME(0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08A76F94u, hObject_enlist_class, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return ClassRecord_enlist(game, &g_h_object_class_record, text_08CB0E40, 0x14u, 0x08A76B50u, 0x08A7AD80u, 0x08A76B74u);
    }
    return 0xFFFFu;
}

// hString_assign_object with other constants:
GT_FUNCTION(0x08A76FF0u, hObject_copy_of_value, Word, (Game &game, u32 self, u32 value)) {
    GT_FRAME(0x20u);
    put(game, frame.at(0u), value);
    Holder_copy_2(game, self, frame.at(0u));
    return self;
}

// hObject_create_iterator(out, object) -> out: when the object's virtual +0x78 holds, a new 20-byte holder of it
// (vtable 0x08CD22B8) handed to hIterator_new_object_for_2; else the virtual +0xA8(out, object) when +0x90 holds, the
// virtual +0xB0(out, object, 0, 0) when +0xAC holds, the null value otherwise.
GT_FUNCTION(0x08A77020u, hObject_create_iterator, Word, (Game &game, u32 out, Ptr<Object_08A77020_1> object)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x20u);
    const Ptr<Object_08A77020_vtable> vtable = object->method_table;
    if (call_pointer(game, vtable->method, {object, object}).v0 != 0u) {
        const Ptr<Object_08C1E594> holder = static_cast<u32>(operator_new(game, 20u));
        holder->method_table = methods_08CD1F30;
        (void)Holder_make_empty(game, holder + 4u);
        holder->method_table = methods_08CD22B8;
        put(game, frame.at(0u), object);
        (void)Holder_copy_2(game, holder + 8u, frame.at(0u));
        put8(game, holder + 12u, 0u);
        put(game, holder + 16u, 0u);
        (void)hIterator_new_object_for_2(game, out, holder);
    } else if (call_pointer(game, object->method_table->f90, {object}).v0 != 0u) {
        call_pointer(game, object->method_table->fA8, {out, object});
    } else if (call_pointer(game, object->method_table->fAC, {object, object}).v0 != 0u) {
        call_pointer(game, object->method_table->fB0, {out, object, 0u, 0u});
    } else {
        (void)func_08A84EE8(game, out, kNullValue);
    }
    return out;
}

// resolve_member_chain(this, holder *out, const args *list): for a non-empty list, out = this's virtual +0x18 of
// the first argument (copy_symbol_at_index); then each further argument, while out holds something, goes through
// out's member lookup (virtual +0x1C into a key, hModule_take_if_class) and the found member's virtual +0x10C.
GT_FUNCTION(0x08A77148u, resolve_member_chain, Void, (Game &game, Ptr<Object_08A77148> self, Ptr<Object_08A77148_1> out, Ptr<u32> list)) {
    constexpr u32 kNullValue = &g_empty_holder;
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_8, 8u);
    const auto n = static_cast<s32>(get_item_count_minus_one(game, pointer_cast<Object_08A759BC>(list)));
    if (n <= 0) return;
    const u32 first = self->method_table->f18;
    (void)copy_symbol_at_index(game, &local_8, pointer_cast<Object_08A759E0_1>(list), 0u);
    (void)call_address(game, first, {self, out, address_of(local_8)});
    (void)Symbol_release(game, &local_8);
    if (out->f0 == 0u) return;
    GT_LOCAL(u32, member, 0xCu);
    GT_LOCAL(Object_08A7C28C_1, key, 0x10u);
    GT_LOCAL(u32, scratch, 4u);
    (void)Holder_copy(game, &member, kNullValue);
    (void)Holder_make_empty(game, address_of(key));
    for (s32 i = 1; i < n; ++i) {
        const Ptr<Object_08A77148_object> object = out->f0;
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 lookup = object->method_table->f1C;
        (void)Holder_make_empty(game, address_of(scratch));
        (void)call_address(game, lookup, {object, address_of(key), address_of(scratch)});
        (void)gt_core_holder_destroy(game, &scratch);
        (void)hModule_take_if_class(game, address_of(member), &key);
        const Ptr<Object_08A77148_found> found = member;
        if (found == 0u) (void)gt_core_null_object_check(game);
        const u32 apply = found->method_table->f10C;
        (void)copy_symbol_at_index(game, &local_0, pointer_cast<Object_08A759E0_1>(list), static_cast<u32>(i));
        (void)call_address(game, apply, {found, out, address_of(local_0)});
        (void)Symbol_release(game, &local_0);
        if (out->f0 == 0u) break;
    }
    (void)gt_core_holder_destroy(game, &key.core_holder);
    gt_core_holder_destroy(game, &member);
}

// Locals at +4 (built by hByteStream_new_object_for_2(it, source)), +0xC (Class_08CD5358_construct_2(it, &+4)) and +8 (a string from Holder_copy_2 with
// self at +0); deserialize_from_stream(&+0xC, &+8), then the locals are torn down in reverse.
GT_FUNCTION(0x08A773B8u, deserialize_from_source, Word, (Game &game, u32 self, u32 source)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, text, 8u);
    GT_LOCAL(Object_08AA961C, list, 0xCu);
    hByteStream_new_object_for_2(game, address_of(holder), source);
    Class_08CD5358_construct_2(game, &list, address_of(holder));
    local_0 = self;
    Holder_copy_2(game, address_of(text), address_of(local_0));
    deserialize_from_stream(game, pointer_cast<Object_08AA8F38>(&list), address_of(text));
    gt_core_holder_destroy(game, &text);
    Class_08CD5358_destroy(game, &list);
    return gt_core_holder_destroy(game, &holder);
}

// clone_object(out, x) -> out = build_first_unset_node_value(out, x's virtual +0x24), then *out's virtual +0x1C (x).
GT_FUNCTION(0x08A77444u, clone_object, Void, (Game &game, Ptr<Object_08A77444> out, Ptr<Object_08A77444_1> x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08808D54> value = call_pointer(game, x->f0->f24, {x}).v0;
    (void)build_first_unset_node_value(game, out, value);
    if (const Ptr<Object_08A77444_object> object = out->f0; object != 0u) (void)call_slot(game, object, 0x1Cu, {object, x});
}

// get_attribute_value(this, out, key) -> whether this's virtual +0x18 finds an object for key: then its virtual
// +0x1C(out, &value-of-this).
GT_FUNCTION(0x08A774B0u, get_attribute_value, Word, (Game &game, u32 self, u32 out, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    (void)func_08A5D438(game, &local_4);
    (void)call_slot(game, self, 0x18u, {self, address_of(local_4), key});
    u32 found = 0u;
    if (local_4 != 0u) {
        local_0 = self;
        (void)Holder_copy_2(game, address_of(local_8), address_of(local_0));
        const Ptr<Object_08A774B0_object> object = local_4;
        found = 1u;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, object->f0->f1C, {object, out, address_of(local_8)});
        (void)gt_core_holder_destroy(game, &local_8);
    }
    (void)gt_core_holder_destroy(game, &local_4);
    return found;
}

// Calls 0x08A5D438 on a word at sp + 4 (the object's a1 as a1), then the virtual method at +0x18 of the object with (object,
// sp + 4, a1). When the word at sp + 4 is then non-zero it calls 0x08A76AAC on (sp + 8, sp), and 0x08A5BB7C when the handle it
// reads back is null; the handle's virtual method at +0x20 runs with (handle, sp + 8, a2), then 0x08A5B9EC on sp + 8. v0 is 1
// when that block ran, 0 otherwise. 0x08A5B9EC then runs on sp + 4.
GT_FUNCTION(0x08A7761Cu, set_attribute_value, Void, (Game &game, u32 object, u32 owner, u32 limit)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, out, 4u);
    GT_LOCAL(u32, cell, 8u);
    func_08A5D438(game, &out);
    call_slot(game, object, 0x18u, {object, address_of(out), owner});
    if (out != 0u) {
        local_0 = object;
        Holder_copy_2(game, address_of(cell), address_of(local_0));
        const Ptr<Object_08A7761C_handle> handle = out;
        if (handle == 0u) gt_core_null_object_check(game);
        call_pointer(game, handle->f0->f20, {handle, address_of(cell), limit});
        gt_core_holder_destroy(game, &cell);
    }
    gt_core_holder_destroy(game, &out);
}

// hObject_call_attribute_and_forward_result(this, p, c, d): a value built by call_attribute_method(this, &v, the table at 0x08CF6F34, c, d)
// handed to func_08A61584(*p, &v).
GT_FUNCTION(0x08A77CECu, hObject_call_attribute_and_forward_result, Void, (Game &game, u32 self, Ptr<Object_08A77CEC_1> p, u32 c, u32 d)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A61584_1, local_0, 0u);
    (void)Holder_make_empty(game, address_of(local_0));
    (void)call_attribute_method(game, self, address_of(local_0), table_attribute_methods, c, d);
    const Ptr<Object_08A61584> object = p->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, object, &local_0);
    gt_core_holder_destroy(game, &local_0.holder);
}

} // namespace gt::game
