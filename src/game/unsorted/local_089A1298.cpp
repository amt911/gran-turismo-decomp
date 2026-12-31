// Functions that share the helpers of this file.
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// 0x089A1298 (object): stores vtable 0x08CCB3F0 and +0x38 0x08CCB5DC; resets the shared range (constructor 0x08BE5C0C),
// releases it through 0x08A5BC54 when present and answers 0x089D8D30(object).
GT_FUNCTION(0x089A1298u, mScalarInterpolator_destroy_2, Word, (Game &game, Ptr<mScalarInterpolator> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_of_mScalarInterpolator;
    object->second_method_table = methods_08CCB5DC;
    destroy_scalar_interpolator_elements(game, pointer_cast<Object_08BE5C0C>(object->records.begin), object->records.end, frame.at(0u));
    const Ptr<Object_08BE58C0_result> begin = pointer_cast<Object_08BE58C0_result>(object->records.begin);
    if (begin != 0u) free_memory(game, begin);
    return mInterpolator_destroy_2(game, pointer_cast<mInterpolator>(object));
}

// (a, b, round, limit, scale): 64-bit integer of the entry's word +0xC times `scale` (soft double), passed through 0x08ADCF48
// when `round` is set; -1 when there is no entry.
GT_FUNCTION(0x08ADD114u, get_scaled_slot_value, DoubleWord, (Game &game, u32 a, u32 b, u32 round, u32 limit, u32, u32, u32, u32, float scale)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08ADCF48> entry = get_slot_descriptor(game, a, b, 0u);
    if (entry == 0u) return pair(0xFFFFFFFFu, 0xFFFFFFFFu);
    const u64 value = convert_int_to_double(game, entry->slot_value);
    const u64 factor = float_to_double(game, scale);
    const u64 product = multiply_doubles(game, static_cast<u32>(value), static_cast<u32>(value >> 32), static_cast<u32>(factor), static_cast<u32>(factor >> 32));
    const GuestResult integer = call_address(game, 0x08B6F300u, {static_cast<u32>(product), static_cast<u32>(product >> 32)});
    u32 low = integer.v0;
    u32 high = integer.v1;
    if (round != 0u) {
        low = clamp_or_wrap_value(game, entry, integer.a1, integer.v0, integer.v1, limit);
        high = static_cast<u32>(signed_of(low) >> 31);
    }
    return pair(low, high);
}

// 0x08B22204 (self = the object, first/second = two members): a constructor. The vtable 0x08CD9538 at +0, the member at +4
// built by 0x08B28DCC, the two arguments at +0x2C / +0x30, the members at +0x34 (0x08C4FB18 with the object) and +0x40
// (0x08C4FB30), the vtable words 0x08D68B7C at +0x5C / +0x60 and zeros at +0x64..+0x6C. With a non-zero member at
// +0x30 the work ends in the tail call 0x08B221B4(member, self); otherwise v0 = 0x08D68B7C.
GT_FUNCTION(0x08B22204u, Class_08CD9538_construct_3, Word, (Game &game, Ptr<Object_0892B9DC> self, Ptr<Object_08B22204_1> first, Ptr<Object_0892B9DC_1> second)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD9538;
    LightMutex_create(game, address_of(self->mutex));
    self->mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(first);
    self->mutex.channel.f4 = pointer_cast<Object_08B34748_answer>(second);
    func_08C4FB18(game, self + 0x34u, self);
    Class_08CD95B0_construct(game, self + 0x40u);
    const Ptr<Object_0892B9DC_1> member = pointer_cast<Object_0892B9DC_1>(self->mutex.channel.f4);
    self->mutex.channel.node.f8.count = &g_default_packet;
    self->mutex.channel.node.f4 = &g_default_packet;
    self->mutex.channel.node.f8.interrupt_state = 0u;
    put(game, self + 0x68u, 0u);
    put(game, self + 0x6Cu, 0u);
    if (member != 0u) {
        frame.close();
        return append_object_node_locked(game, pointer_cast<Object_08B21AAC>(member), pointer_cast<Object_08A18764>(self));
    }
    return &g_default_packet;
}

} // namespace gt::game
