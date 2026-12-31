// Structured rewrites of functions from 08BA5748 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Reinitialises the object at a0: installs the 0x08CC1488 vtable, rebuilds the part at +0x50 through 08B9A574 (a2 = a stack
// slot), frees a non-null +0x50 with guest::free, then sets the 0x08CC1238 vtable and finishes with 08B64654.
GT_FUNCTION(0x08BA5748u, Class_08CC1488_destroy_and_free, Void, (Game &game, Ptr<Object_08BA5388> object)) {
    GT_FRAME(0x20u);
    object->method_table = pointer_cast<Object_08BA53E8_table>(methods_08CC1488);
    func_08B9A574(game, object->point_list.begin, object->point_list.end);
    const Ptr<u8> inner = pointer_cast<u8>(object->point_list.begin);
    if (inner != 0u) gt_libc_free(game, inner);
    object->method_table = pointer_cast<Object_08BA53E8_table>(methods_08CC1238);
    operator_delete(game, object);
}

// When bit 0 of the halfword at object+0xE is clear, calls 0x08AF802C(object) and tail-calls a2(first, result); otherwise returns.
GT_FUNCTION(0x08BA5FA0u, pass_size_to_callback_if_unflagged, Void, (Game &game, Ptr<Object_088853F0_1> object, Ptr<Object_08AF7FF8_1> first, u32 target)) {
    const u32 flag = object->fE & 1u;
    if (flag != 0u) {
        return;
    }
    u32 result;
    {
        GT_FRAME(0x10u);
        result = get_descriptor_size(game, object);
    }
    call_address(game, target, {first, result});
}

// When bit 0 of the halfword at object+0xE is set, returns the word at object+0x68; otherwise calls 0x08AF802C(object), then
// callback(result), and tail-calls 0x08AF7FF8(object, callback result).
GT_FUNCTION(0x08BA6000u, get_or_init_descriptor, Word, (Game &game, Ptr<Object_088853F0_1> object, u32 callback)) {
    if ((object->fE & 1u) != 0u) {
        return object->track;
    }
    u32 result;
    {
        GT_FRAME(0x10u);
        const u32 inner = get_descriptor_size(game, object);
        result = call_address(game, callback, {inner}).v0;
    }
    return init_descriptor_from_header(game, object, result);
}

// Destroys the object at a0: 0x08CC18E0 vtable, releases the node at +0x1C, calls 08B8E5D8(+8, +0xC, sp), frees +8 if set,
// sets the 0x08CBF518 vtable and calls 08B64654(object).
GT_FUNCTION(0x08BA8B74u, Class_08CC18E0_destroy_and_free, Void, (Game &game, Ptr<Object_088870B8> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088877DC_block> child = self->child_block.f0;
    self->method_table = methods_08CC18E0;
    if (child != 0u) release_block(game, child);
    release_object_block_range_2(game, pointer_cast<Object_088875CC>(self->element_list.begin), self->element_list.end, frame.at(0u));
    const Ptr<Object_08BA7AC8> owned = pointer_cast<Object_08BA7AC8>(self->element_list.begin);
    if (owned != 0u) gt_libc_free(game, owned);
    self->method_table = methods_08CBF518;
    operator_delete(game, self);
}

// Stores three values and the two words of `pair` into the first five fields of `self`, the two words in swapped order.
GT_FUNCTION(0x08BAA464u, construct_spatial_probe_record, Void, (Game &game, Ptr<Object_08BAA464> self, u32 first, Ptr<Object_08867D0C_1> second, u32 third, Ptr<Object_08BAA464_4> pair)) {
    const u32 pair_first = pair->pair_first;
    const u32 pair_second = pair->pair_second;
    self->f0 = first;
    self->f4 = second;
    self->f8 = third;
    self->f10 = pair_second;
    self->fC = pair_first;
}

// Stores three values and the two words of `pair` into the first five fields of `self`, the two words in swapped order.
GT_FUNCTION(0x08BAA488u, construct_node_request, Void, (Game &game, Ptr<Object_08BAA488> self, u32 first, u32 second, u32 third, Ptr<Object_08BAA488_4> pair)) {
    const u32 pair_first = pair->pair_first;
    const u32 pair_second = pair->pair_second;
    self->f0 = first;
    self->f4 = second;
    self->f8 = third;
    self->pair_second = pair_second;
    self->pair_first = pair_first;
}

// Copies four floats, each through its own pointer, into the four fields of `destination`.
GT_FUNCTION(0x08BAC0D0u, set_four_floats_2, Void, (Game &game, Ptr<Object_08BAC0D0> destination, Ptr<Object_08BAC0D0_1> first, Ptr<Object_08BAC0D0_2> second, Ptr<Object_08BAC0D0_3> third, Ptr<Object_08BAC0D0_4> fourth)) {
    destination->red = first->f0;
    destination->green = second->second_float;
    destination->blue = third->third_float;
    destination->alpha = fourth->fourth_float;
}

} // namespace gt::game
