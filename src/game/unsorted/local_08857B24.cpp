// Functions that share the helpers of this file.
#include "gt/globals/08CBD.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0881.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088A.hpp"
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
// 0x08857B24 (a0 = object, a1 = argument, flag_word = a byte): the same constructor shape as 0x088452D4: base init, vtable
// 0x08CBD238, an 8-byte node initialised by copy_mcar_parameter_object(node, argument, byte) at +0x14, and the function-local static
// (guard 0x08D751E0, storage 0x08D751E8, vtable 0x08CBF2D8) at +0x18.
GT_FUNCTION(0x08857B24u, construct_argument_node_with_flag, Word, (Game &game, Ptr<Object_0881B068> self, Ptr<Object_08857B24_1> argument_value, u32 flag_word)) {
    u32 result = 0u;
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x20u);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->interface_objects[0u].begin = methods_of_mCarParameter;
    const Ptr<Object_0881AFA0_1> node = static_cast<u32>(operator_new(game, 8u));
    copy_mcar_parameter_object(game, node, argument_value, flag);
    self->interface_objects[1u].begin = pointer_cast<u32>(node);
    (void)(result = singleton_once(game, &g_08D751E0, &g_car_parameter_methods, methods_08CBF2D8));
    self->interface_objects[1u].end = pointer_cast<Object_08B859C4_1>(&g_car_parameter_methods);
    return result;
}

} // namespace gt::game
