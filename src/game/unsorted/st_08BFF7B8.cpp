// Structured rewrites of functions from 08BFF7B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CD1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/08BF.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the member bound at self+0x14/+0x18 (through the object's vtable when the offset's low bit is set) on holder[0],
// then the member at self+0x1C/+0x20 on the answer; stores the second answer in frame+4, builds a string at frame+8 from
// it, assigns it to output (a1) when different, destroys the string and releases the block at frame+4.
GT_FUNCTION(0x08BFF7B8u, Class_08CCEF20_get_bound_string, Void, (Game &game, Ptr<Object_08BFF7B8> self, u32 output, Ptr<Object_08BFF7B8_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 object = holder->f0;
    const u32 adjust = self->f18;
    const u32 function = self->function;
    const Ptr<Object_08BFF7B8_target> target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 callee = (adjust & 1u) != 0u ? word(game, target->method_table + function) : function;
    const u32 answer = call_pointer(game, callee, {target, function, object}).v0;
    const u32 second_adjust = self->second_adjustment;
    const u32 second_function = self->second_function;
    const Ptr<Object_08BFF7B8_second_target> second_target = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_callee = (second_adjust & 1u) != 0u ? word(game, second_target->method_table + second_function) : second_function;
    low_word_before(game, (second_adjust & 1u) != 0u ? second_target.address : 0u);
    const Ptr<u32> result = call_address(game, second_callee, {second_target, second_adjust, answer}).v0;
    String_copy(game, pointer_cast<Object_08B88F44>(&local_4), result);
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 block = local_4;
    if (block - 0xCu != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, block - 0xCu);
    }
}

// Calls the member bound at self+0x14/+0x18 on holder[0], then the member at self+0x1C/+0x20 on the answer, which builds
// its result in frame+4; builds a string at frame+8 from it, assigns it to output (a1) when different, destroys the
// string and releases the block at frame+4.
GT_FUNCTION(0x08C08F7Cu, Class_08CCF820_get_bound_string, Void, (Game &game, Ptr<Object_08C08F7C> self, u32 output, Ptr<Object_08C08F7C_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 object = holder->f0;
    const u32 adjust = self->f18;
    const u32 function = self->f14;
    const Ptr<Object_08C08F7C_target> target = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 callee = (adjust & 1u) != 0u ? word(game, target->method_table + function) : function;
    const u32 answer = call_pointer(game, callee, {target, function, object}).v0;
    const u32 second_adjust = self->second_adjust;
    const u32 second_function = self->second_function;
    const Ptr<Object_08C08F7C_second_target> second_target = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const u32 second_callee = (second_adjust & 1u) != 0u ? word(game, second_target->method_table + second_function) : second_function;
    low_word_before(game, (second_adjust & 1u) != 0u ? second_target.address : 0u);
    call_address(game, second_callee, {address_of(local_4), second_target, answer});
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 block = local_4;
    if (block - 0xCu != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, block - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, block - 0xCu);
    }
}

// Calls the member bound at binding+0x14/+0x18 on object (through its vtable when the offset's low bit is set, the
// pointer itself otherwise), then the member bound at binding+0x1C/+0x20 on the answer.
GT_FUNCTION(0x08C0BCDCu, Class_08CCFC00_call_bound_member_chain, Word, (Game &game, Ptr<Object_08C0BCDC> binding, u32 object)) {
    GT_FRAME(0x10u);
    const u32 offset = binding->offset;
    const u32 pointer = binding->f14;
    const Ptr<Object_08C0BCDC_self> self = object + static_cast<u32>(signed_of(offset) >> 1);
    u32 target = pointer;
    Ptr<Object_08C0BCDC_entry> entry = 0u;
    if ((offset & 1u) != 0u) {
        entry = self->f0 + pointer;
        target = entry->target;
    }
    low_word_before(game, entry);
    const u32 first = call_address(game, target, {self, object, pointer, target}).v0;

    const u32 second_offset = binding->second_offset;
    const u32 second_pointer = binding->f1C;
    const Ptr<Object_08C0BCDC_second_self> second_self = first + static_cast<u32>(signed_of(second_offset) >> 1);
    u32 second_target = second_pointer;
    if ((second_offset & 1u) != 0u) second_target = word(game, second_self->base + second_pointer);
    return call_pointer(game, second_target, {second_self, first}).v0;
}

// Builds a 0x24-byte node (0x08A5BC20) with vtable 0x08CCFC48, the word pair at *first_pair at +0x14/+0x18 and the pair at *second_pair
// at +0x1C/+0x20, around a temporary at frame+8 (0x08A69B3C / 0x08A69D68), and stores it through *destination.
GT_FUNCTION(0x08C0C0E4u, build_fade_actor_property_node, Word, (Game &game, Ptr<Object_08808D54> destination, u32 text, Ptr<Object_08C0C0E4_2> first_pair, u32, Ptr<Object_08C0C0E4_4> second_pair)) {
    const u32 first = first_pair->f0;
    const u32 second = first_pair->f4;
    const u32 third = second_pair->f0;
    const u32 fourth = second_pair->f4;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    GT_LOCAL(Object_08A69B3C, local_8, 8u);
    Symbol_from_text(game, &local_8, text);
    const Ptr<Object_08BEB08C> node = allocate_memory(game, 0x24u, 4u);
    Class_08CD4730_construct(game, address_of(node->method_table), address_of(local_8));
    node->method_table = methods_08CCFC48;
    node->flags = second;
    node->f14 = first;
    node->second_flags = fourth;
    node->slot_offset = third;
    Symbol_release(game, &local_8.symbol);
    local_0 = node;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, destination, &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

// Constructor: calls 0x08C1A47C(self, text, 1), stores the float argument (f12) at self+0x18 and puts the vtable 0x08CD1DD0 at self+0.
GT_FUNCTION(0x08C1A4B8u, Class_08CD1DD0_construct, Void, (Game &game, Ptr<Object_08C1A39C> self, u32 text, float value)) {
    GT_FRAME(0x20u);
    Class_08CD1D40_construct_2(game, pointer_cast<Object_08C1A1E4>(self), text, 1u);
    self->f18 = value;
    self->method_table = methods_08CD1DD0;
}

// Constructor: calls 0x08C1A4FC(self, text, 1), stores the low byte of enabled at self+0x18 and puts the vtable 0x08CD1DE8 at self+0.
GT_FUNCTION(0x08C1A538u, Class_08CD1DE8_construct, Void, (Game &game, Ptr<Object_08C1A348> self, u32 text, u32 enabled)) {
    const u32 flag = enabled & 0xFFu;
    GT_FRAME(0x10u);
    Class_08CD0E18_construct_2(game, pointer_cast<Object_08C19C20>(self), text, 1u);
    self->f18 = flag;
    self->method_table = methods_08CD1DE8;
}

} // namespace gt::game
