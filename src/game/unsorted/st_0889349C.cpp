// Structured rewrites of functions from 0889349C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls the function pointer stored at self + 0x30 with the word at self + 0x34 as its only argument; v0 is 0 when there is none.
GT_FUNCTION(0x0889349Cu, invoke_stored_callback, Word, (Game &game, Ptr<Object_088932A0> self, Ptr<Object_0889349C_1> message)) {
    GT_FRAME(0x10u);
    const u32 method = self->callback;
    if (method == 0u) {
        return 0u;
    }
    low_word_before(game, 0u);
    return call_address(game, method, {self->f34, message}).v0;
}

// Returns word(rt, self) + (signed byte at word(rt, self)) * 0x26D0 + 0xFD8.
GT_FUNCTION(0x08893768u, get_current_block_address, Word, (Game &game, Ptr<Object_088936D4> self)) {
    const Ptr<Object_088934C4> base = self->buffers;
    const s32 index = base->first_index;
    return static_cast<u32>(static_cast<s32>(base) + index * 0x26D0 + 0xFD8);
}

// Copies the 64-bit value at self + 0x54 into a stack temporary and calls 0x088B160C with its address.
GT_FUNCTION(0x0889496Cu, Class_08CC1EA0_send_member_value_message, Word, (Game &game, Ptr<Object_088947F8> self, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088947F8_1> low = self->target_object;
    const u32 high = self->f58;
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return send_kind_five_message(game, frame.at(0u), value);
}

// Byte-swaps the word value and stores it at +0x18 of the object at *holder after 0x08894B60 ran on it; nothing when *holder is null.
GT_FUNCTION(0x08894E8Cu, set_seventh_word, Word, (Game &game, Ptr<Object_08894B70> holder, u32 value)) {
    GT_FRAME(0x10u);
    const u32 swapped = __builtin_bswap32(value);
    const Ptr<Object_08894B60> object = holder->header;
    Ptr<Object_08894B60> returned = object;
    if (object != 0u) {
        const Ptr<Object_08894B60> result = func_08894B60(game, object); returned = result;
        result->seventh_word = swapped;
    }
    return returned;
}

// Checks the byte-swapped magic 0x4D4E504C and the word 0x64 after it at the pointer from 0x08894B68; returns 1 when both match.
GT_FUNCTION(0x08895580u, has_valid_header, Word, (Game &game, u32 handle)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08895580_p> p = func_08894B68(game, handle);
    u32 result = 0u;
    if (__builtin_bswap32(p->magic) == 0x4D4E504Cu) {
        if (__builtin_bswap32(p->f4) == 0x64u) result = 1u;
    }
    return result;
}

// Sets byte +0xF0 to 1 and clears word +0xF4, then tail-calls 0x08895BFC (state +0xEC is zero) or 0x08894E24 (nonzero) with self + 0xB4.
GT_FUNCTION(0x088963C4u, flag_and_dispatch_by_state, Void, (Game &game, Ptr<Object_0889605C> self)) {
    const u32 state = self->state;
    self->fF0 = 1u;
    self->fF4 = 0u;
    call_address(game, state != 0u ? 0x08894E24u : 0x08895BFCu, {self + 0xB4u});
}

// Copies the 64-bit value at self + 0x58 into a stack temporary and calls 0x088B160C with its address.
GT_FUNCTION(0x0889658Cu, Class_08CC1F60_send_pair_as_kind_five, Word, (Game &game, Ptr<Object_08895E74> self, u32 value)) {
    GT_FRAME(0x20u);
    const u32 low = self->f58;
    const u32 high = self->f5C;
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return send_kind_five_message(game, frame.at(0u), value);
}

// Clamps value to 0..0x64 (negative values become 0, values >= 0x65 become 0x64) and stores clamped + 1 as a byte at word(self) + 0xAD.
GT_FUNCTION(0x088970ECu, set_grove_ai_parameter, Void, (Game &game, Ptr<Object_088970EC> self, s32 value)) {
    u32 clamped = 0x64u;
    if (value < 0x65) {
        clamped = value < 0 ? 0u : static_cast<u32>(static_cast<s32>(static_cast<s8>(value)));
    }
    const Ptr<Object_088970EC_target> target = self->target;
    target->cell.f5 = clamped + 1u;
}

// Sets this->vtable = 0x08CC20A8, calls virtual +4 on the objects at +0x38 and +0x30 and clears both fields, then tail-calls 0x088F897C(this).
GT_FUNCTION(0x0889836Cu, destroy_screen_subobject_pair, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088C4D5C> first = word(game, self + 0x38u);
        self->replay = pointer_cast<Object_088910E4>(methods_08CC20A8);
        if (first != 0u) call_virtual(game, first, 4u, {first});
        const Ptr<Object_08898FF8> second = word(game, self + 0x30u);
        put(game, self + 0x38u, 0u);
        if (second != 0u) call_virtual(game, second, 4u, {second});
        put(game, self + 0x30u, 0u);
    }
    return func_088F897C(game, pointer_cast<u32>(self));
}

// Calls 0x088F9190(this, _, x), then tail-calls virtual +0x24 of the object at this + 0x40 with (object, x); returns nothing when that is null.
GT_FUNCTION(0x08898804u, Class_08CC20A8_forward_event_and_notify_child, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 x, u32 second, u32 third, u32 fourth)) {
    {
        GT_FRAME(0x10u);
        Class_08CC3EC8_forward_event_to_all_objects(game, pointer_cast<u32>(self), first, x, second, third, fourth);
    }
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    if (object == 0u) return;
    call_slot(game, object, 0x24u, {object, x});
}

} // namespace gt::game
