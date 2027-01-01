// Functions that share the helpers of this file.
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void resolve_member(Game &game, u32 base, u32 adjust, u32 pointer, u32 &object, u32 &target) {
    object = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    target = (adjust & 1u) != 0u ? word(game, word(game, object) + pointer) : pointer;
}

// --- a freshly allocated 0x24-byte object (allocator 0x08A5BC20, constructor 0x08A80214(object, a1)), with the vtable `vtable`
// and the two word pairs at a2 / a3 stored at +0x14/+0x18 and +0x1C/+0x20, is put in a frame slot, handed to 0x08A5D414 and
// 0x08A7C5C8(a0, slot copy) and the copy released with 0x08A5B9EC.
u32 new_registered_object(Game &game, u32 holder, u32 argument_value, u32 first_pair, u32 second_pair, u32 vtable) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const u32 second_low = word(game, second_pair);
    const u32 first_low = word(game, first_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, object, argument_value);
    put(game, object, vtable);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, holder, &local_4);
    return gt_core_holder_destroy(game, &local_4.value_holder);
}

// --- a freshly allocated 0x24-byte object (allocator 0x08A5BC20, constructor 0x08A80214(object, a1)), with the vtable `vtable`
// and the two word pairs at a2 / a3 stored at +0x14/+0x18 and +0x1C/+0x20, is put in a frame slot, handed to 0x08A5D414 and
// 0x08A7C5C8(a0, slot copy) and the copy released with 0x08A5B9EC.
void new_registered_object_void(Game &game, u32 holder, u32 argument_value, u32 first_pair, u32 second_pair, u32 vtable) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(Object_08A7C5C8_1, local_4, 4u);
    const u32 second_low = word(game, second_pair);
    const u32 first_low = word(game, first_pair);
    const u32 second_high = word(game, second_pair + 4u);
    const u32 first_high = word(game, first_pair + 4u);
    const u32 object = allocate_memory(game, 0x24u, 4u);
    Class_08CD4120_construct(game, object, argument_value);
    put(game, object, vtable);
    put(game, object + 0x18u, first_high);
    put(game, object + 0x14u, first_low);
    put(game, object + 0x20u, second_high);
    put(game, object + 0x1Cu, second_low);
    local_0 = object;
    func_08A5D414(game, &local_4.value_holder, address_of(local_0));
    call_method_with_resolved_value(game, holder, &local_4);
    gt_core_holder_destroy(game, &local_4.value_holder);
}

// --- the member-call pair: a0 = this, a1 = a result slot, a2 = pointer to a base pointer. The member pointer at this+0x14/+0x18
// is called on the base, the member pointer at this+0x1C/+0x20 on its result, `parse(sp, result)` turns that into a frame
// object, the slot is assigned from it when it is not the frame itself, and the frame object is released.
u32 member_pair_call(Game &game, u32 self, u32 slot, u32 base_pointer, u32 parse) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 base = word(game, base_pointer);
    const u32 pointer = word(game, self + 0x14u);
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(game, base, adjust, pointer, object, target);
    const u32 first = call_pointer(game, target, {object, pointer, base, adjust}).v0;
    resolve_member(game, first, word(game, self + 0x20u), word(game, self + 0x1Cu), object, target);
    const u32 second = call_pointer(game, target, {object, first}).v0;
    call_address(game, parse, {address_of(local_0), second});
    if (slot != address_of(local_0)) gt_core_holder_reset(game, slot, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

GT_FUNCTION(0x08C1E78Cu, func_08C1E78C, Word, (Game &game, Ptr<Object_08C1E78C> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08B8C564u);
}

GT_FUNCTION(0x08C248ECu, func_08C248EC, Word, (Game &game, Ptr<Object_08808D54> holder, u32 argument_value, Ptr<Object_08C248EC_2> first_pair, Ptr<Object_08C248EC_3> second_pair)) {
    return new_registered_object(game, holder, argument_value, first_pair, second_pair, methods_08CD3948);
}

GT_FUNCTION(0x08C2D68Cu, func_08C2D68C, Void, (Game &game, Ptr<Object_08808D54> holder, u32 argument_value, Ptr<Object_08C2D68C_2> first_pair, Ptr<Object_08C2D68C_3> second_pair)) {
    new_registered_object_void(game, holder, argument_value, first_pair, second_pair, methods_08CD4538);
}

GT_FUNCTION(0x08C39F94u, Class_08CD5B18_call_member_pair, Word, (Game &game, Ptr<Object_08C1E78C> self, u32 slot, u32 base_pointer)) {
    return member_pair_call(game, self, slot, base_pointer, 0x08C31598u);
}

} // namespace gt::game
