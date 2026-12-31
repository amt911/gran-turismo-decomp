// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBE.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 singleton_once(Game &game, u32 guard, u32 storage, u32 vtable) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = ((storage + 0x8000u) & 0xFFFF0000u);
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, guard)))) != 0u) return answer;
    if ((answer_2 = static_cast<u32>(cxa_guard_acquire(game, guard))) != 0u) {
        put(game, storage, vtable);
        answer_2 = static_cast<u32>(cxa_guard_release(game, guard));
    }
    return answer_2;
}

} // namespace

// 0x088452D4 (a0 = object, a1 = argument): base init (SlotObject_construct), vtable 0x08CBD788, an 8-byte node from
// operator_new initialised by Class_08CC1DA8_construct_2 and copy_array_contents(node, argument) stored at +0x14, then the +0x18 slot gets
// the function-local static (guard 0x08D751A0, storage 0x08D751A8, vtable 0x08CBEC38).
GT_FUNCTION(0x088452D4u, mGadgetCondition_construct_3, Word, (Game &game, Ptr<mGadgetCondition> self, u32 argument_value)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_mGadgetCondition;
    const u32 node = static_cast<u32>(operator_new(game, 8u));
    Class_08CC1DA8_construct_2(game, node);
    copy_array_contents(game, node, argument_value);
    self->f14.f0 = node;
    (void)(result = singleton_once(game, &g_gadget_condition_is_ready, &g_gadget_condition_methods, methods_08CBEC38));
    self->f14.f4 = &g_gadget_condition_methods;
    return result;
}

} // namespace gt::game
