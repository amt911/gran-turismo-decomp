// Structured rewrites of functions from 0885E6F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0882.hpp"
#include "gt/types/0885.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Forwards three byte arguments to 0x08918298 on the member at +0x5CC of the object the holder points to.
GT_FUNCTION(0x0885E6F8u, func_0885E6F8, Void, (Game &game, Ptr<Object_0885E6F8> holder, u32 first, u32 second, u32 third)) {
    const u32 member = holder->f0 + 0x5CCu;
    set_flags_and_record_list(game, member, first & 0xFFu, second & 0xFFu, third & 0xFFu);
}

// Passes the flag 1 to the child at +0x3F98 of the held object (argument 0 is the holder), if there is one.
GT_FUNCTION(0x0885E794u, Organizer_enable_sounding_race, Void, (Game &game, Ptr<Object_0885E794> self)) {
    const Ptr<Object_08AB8858> child = self->f0->f3F98;
    if (child != 0u) func_08AB8858(game, child, 1u);
}

// Passes the flag 0 to the child at +0x3F98 of the held object (argument 0 is the holder), if there is one.
GT_FUNCTION(0x0885E7B8u, Organizer_disable_sounding_race, Void, (Game &game, Ptr<Object_0885E7B8> self)) {
    const Ptr<Object_08AB8858> child = self->f0->f3F98;
    if (child != 0u) func_08AB8858(game, child, 0u);
}

// Returns the 64-bit value at +0x6C0 of the member at +0x5AC of the held object (argument 0 is the holder).
GT_FUNCTION(0x0885E9D8u, func_0885E9D8, DoubleWord, (Game &game, Ptr<Object_0885E9D8> self)) {
    const Ptr<Object_0885E9D8_member> member = self->f0->f5AC;
    const u32 low = member->low_value;
    return pair(low, member->high_value);
}

// Sets the halfword entry `index` of the table at +0x3E84 to `value`, only if the entry is still -1.
GT_FUNCTION(0x0885EA04u, set_entry_if_unset, Void, (Game &game, Ptr<Object_0885EA04> holder, u32 index, u32 value)) {
    const Ptr<s16> entry = address_of(holder->f0->f3E84[index]);
    if (*entry == -1) *entry = value;
}

// Calls 0x088DA2F4 on the member at +0x5AC of the held object, with argument 1 and two -1 values.
GT_FUNCTION(0x0885EA48u, func_0885EA48, Word, (Game &game, Ptr<Object_0885EA48> self)) {
    const Ptr<Object_0885EA48_object> object = self->f0;
    return set_timeout_deadline(game, object->timeout_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// Sets the flag byte at +0x5BD of the member at +0x5AC of the held object (argument 0 is the holder).
GT_FUNCTION(0x0885EBB0u, func_0885EBB0, Word, (Game &game, Ptr<Object_0885EBB0> self)) {
    const Ptr<Object_08829EB0_result> object = self->f0;
    object->f5AC->f5BD = 1u;
    return object;
}

// Calls 0x0885DFF4 on the held object with `index`, `argument` and a last argument of 1.
GT_FUNCTION(0x0885EC8Cu, func_0885EC8C, Void, (Game &game, Ptr<Object_0885E4D0> holder, u32 index, Ptr<Object_0881AFA0_1> argument)) {
    const Ptr<Object_0885DFF4> object = holder->entry_table;
    rebuild_entry_car_parameter(game, object, index, argument, 1u);
}

// Passes the byte argument 1 to 0x088D6918 on the member at +0x5AC of the held object, if there is one.
GT_FUNCTION(0x0885F004u, pass_one_to_member, Void, (Game &game, Ptr<Object_0885F004> self, u32)) {
    const Ptr<Object_0885F004_object> object = self->f0;
    const u32 member = object->member;
    if (member != 0u) func_088D6918(game);
}

// Calls 0x088D6984 on the member at +0x5AC of the held object, if there is one.
GT_FUNCTION(0x0885F028u, forward_to_optional_member, Void, (Game &game, Ptr<Object_0885F028> self)) {
    const Ptr<Object_0885F028_object> object = self->f0;
    const u32 member = object->member;
    if (member != 0u) func_088D6984(game);
}

// Calls 0x088D6994 on the member at +0x5AC of the held object, if there is one.
GT_FUNCTION(0x0885F048u, forward_to_optional_member_alternate, Void, (Game &game, Ptr<Object_0885F048> self)) {
    const Ptr<Object_0885F048_object> object = self->f0;
    const u32 member = object->member;
    if (member != 0u) func_088D6994(game);
}

// Calls 0x08B7C830 on the block at +0x45FB of the held object, with argument 1 and a size-like value of 0x10.
GT_FUNCTION(0x0885F0E4u, func_0885F0E4, Word, (Game &game, Ptr<Object_0885F0E4> self, Ptr<u8> src)) {
    const Ptr<u8> block = address_of(self->f0->f45FB);
    return static_cast<u32>(libc_strncpy(game, block, src, 0x10u));
}

} // namespace gt::game
