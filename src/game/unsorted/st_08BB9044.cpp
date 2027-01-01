// Structured rewrites of functions from 08BB9044 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08C0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BB9044 {

using namespace gt::game::structured;

namespace {

// The function word of the member pointer {function, adjust} on `receiver`: an odd `adjust` means virtual, and `function`
// is then the offset into the table at receiver+0.
static u32 member_target_r268(Game &game, u32 receiver, u32 adjust, u32 function) {
    if ((adjust & 1u) != 0u) return word(game, word(game, receiver) + function);
    return function;
}

} // namespace

} // namespace st_08BB9044
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BB9044;

// The body of 08BFC1A0 and 08C157C4: two chained member calls from self, a string built from the second one's temporary,
// assigned to the output; both temporaries are released.
static void assign_member_string_r268(Game &game, u32 self, u32 output, u32 holder) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 object = word(game, holder);
    const u32 function = word(game, self + 0x14u);
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(game, member_target_r268(game, receiver, adjust, function), {receiver, function, object}).v0;

    const u32 second_adjust = word(game, self + 0x20u);
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    // v0 when the callee starts: the virtual flag (0), or for a virtual member the receiver's address.
    u32 callee_entry_value = 0u;
    u32 second_target;
    if ((second_adjust & 1u) != 0u) {
        callee_entry_value = second_receiver;
        const u32 table = word(game, second_receiver);
        second_target = word(game, table + word(game, self + 0x1Cu));
    } else {
        second_target = word(game, self + 0x1Cu);
    }
    low_word_before(game, callee_entry_value);
    call_address(game, second_target, {address_of(local_4), second_receiver, answer});

    assign_string_value(game, address_of(local_8), &local_4);
    const u32 built = local_8;
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, built);
    gt_core_holder_destroy(game, &local_8);

    // Release of the temporary string; the shared empty one (header 0x08D74FD0) is left alone.
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// Tail-calls the virtual method at slot 8 of the object in a1, if not null; otherwise returns with v0 untouched.
GT_FUNCTION(0x08BB9044u, Class_08CC3B78_call_third_virtual, Void, (Game &game, u32, Ptr<Object_08BB9044_1> object)) {
    if (object == 0u) return;
    const Ptr<Object_08BB9044_table> table = object->table;
    call_address(game, table->third_virtual_method, {object});
}

// Calls the member at self+0x14/+0x18 on holder[0], then the member at self+0x1C/+0x20 on its answer to fill a temporary,
// builds a string from it (0x08BE9EEC) and assigns that to `out`. a0 = self, a1 = out, a2 = holder.
GT_FUNCTION(0x08BFC1A0u, Class_08CCEC00_assign_string_from_members, Void, (Game &game, Ptr<Object_08BFC1A0> self, u32 output, u32 holder)) {
    assign_member_string_r268(game, self, output, holder);
}

// Calls 0x08AA2A30(arg) and 0x08AA2898(arg+4) (float), then the member at binding+0x14/+0x18 on holder[0], and ends with
// the member at binding+0x1C/+0x20 on its answer with (receiver, first_result, float). a0 = binding, a2 = holder, t0 = arg.
GT_FUNCTION(0x08C053E8u, Class_08CCF610_call_member_chain_with_int_float, Word, (Game &game, Ptr<Object_08C053E8> binding, u32, Ptr<Object_08C053E8_2> holder, u32, u32 arg)) {
    float value;
    u32 first_result;
    u32 second_receiver;
    u32 second_target;
    {
        GT_FRAME(0x30u);
        first_result = get_held_integer(game, arg);
        value = get_held_float(game, arg + 4u);
        const u32 adjust = binding->adjust;
        const u32 object = holder->f0;
        const u32 function = binding->function;
        const Ptr<Object_08C053E8_receiver> receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
        u32 target = function;
        if ((adjust & 1u) != 0u) {
            const Ptr<Object_08C053E8_slot> slot = receiver->method_table + function;
            target = slot->target;
            low_word_before(game, slot.address);
        }
        const u32 answer = call_address(game, target, {receiver, adjust, function, target}).v0;

        const u32 second_adjust = binding->second_adjust;
        second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
        second_target = member_target_r268(game, second_receiver, second_adjust, binding->second_function);
        // v0 at the jump: 0, or the address of the table slot of a virtual member.
        low_word_before(game, (second_adjust & 1u) != 0u ? word(game, second_receiver) + binding->second_function : 0u);
    }
    // A tail jump in the original; a call here, so that the float argument reaches f12.
    return call_address(game, second_target, {second_receiver, first_result}, {value}).v0;
}

// Same as 08BFC1A0: two chained member calls from self on holder[0], the resulting string assigned to `out`.
// a0 = self, a1 = out, a2 = holder.
GT_FUNCTION(0x08C157C4u, Class_08CD02C0_assign_chained_member_string, Void, (Game &game, Ptr<Object_08BFC1A0> self, u32 output, u32 holder)) {
    assign_member_string_r268(game, self, output, holder);
}

} // namespace gt::game
