// Structured rewrites of functions from 08C06104 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C06104 {

using namespace gt::game::structured;

namespace {

// The member function stored at function when adjust is even, otherwise the virtual slot at (object + (adjust >> 1))[0] + function.
static u32 member_function_r423(Game &game, u32 receiver, u32 adjust, u32 function) {
    if ((adjust & 1u) == 0u) return function;
    return word(game, word(game, receiver) + function);
}
// Releases the string whose text is at `text`: its header lies 0xC before it, and the shared empty string is never released.
static void release_string_r423(Game &game, u32 text) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, header);
}

} // namespace

} // namespace st_08C06104
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C06104;

// Calls the member at self+0x14/+0x18 on holder[0] + (adjust >> 1) with (receiver, function), then the member at
// self+0x1C/+0x20 on its answer + (adjust >> 1) with (receiver, adjust), builds a string from the result at sp+4,
// assigns it to `out` and releases the temporary at sp+4. a0 = self, a1 = out, a2 = holder.
GT_FUNCTION(0x08C06104u, Class_08CCF460_get_bound_string, Void, (Game &game, Ptr<Object_08C06104> self, u32 output, Ptr<Object_08C06104_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 object = holder->f0;
    const u32 adjust = self->adjust;
    const u32 function = self->function;
    const u32 receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
    const u32 answer = call_pointer(game, member_function_r423(game, receiver, adjust, function), {receiver, function, object}).v0;
    const u32 second_adjust = self->second_adjust;
    const u32 second_function = self->second_function;
    const u32 second_receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
    const Ptr<u32> result = call_pointer(game, member_function_r423(game, second_receiver, second_adjust, second_function), {second_receiver, second_adjust, answer}).v0;
    String_copy(game, pointer_cast<Object_08B88F44>(&local_4), result);
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    release_string_r423(game, local_4);
}

// Calls the member at self+0x14/+0x18 on object + (adjust >> 1) with (receiver, object, function), then tail-calls the
// member at self+0x24/+0x28 on its answer + (adjust >> 1) with (receiver, extra). a0 = self, a1 = object, a2 = extra.
GT_FUNCTION(0x08C064C8u, Class_08CCF658_call_member_chain_with_argument, Word, (Game &game, Ptr<Object_08C064C8> self, u32 object, u32 extra)) {
    u32 target;
    u32 receiver;
    u32 leftover = 0u;
    {
        GT_FRAME(0x10u);
        const u32 adjust = self->adjust;
        const u32 function = self->f14;
        const u32 first_receiver = object + static_cast<u32>(signed_of(adjust) >> 1);
        const u32 callee = member_function_r423(game, first_receiver, adjust, function);
        const u32 answer = call_pointer(game, callee, {first_receiver, object, function}).v0;
        const u32 second_adjust = self->second_adjust;
        const u32 second_function = self->second_function;
        receiver = answer + static_cast<u32>(signed_of(second_adjust) >> 1);
        if ((second_adjust & 1u) != 0u) {
            leftover = Ptr<Object_08C064C8_receiver>(receiver)->f0 + second_function;
            target = word(game, leftover);
        } else {
            target = second_function;
        }
    }
    low_word_before(game, leftover);
    return call_address(game, target, {receiver, extra}).v0;
}

// Allocates a 0x14-byte object (0x08B62344) and initialises it (0x08C1A5EC) from the word at a0+0xC and the float at
// a0+0x18; returns the new object.
GT_FUNCTION(0x08C1A760u, Class_08CD1DD0_clone, Word, (Game &game, Ptr<Object_08C1A39C> self)) {
    GT_FRAME(0x10u);
    const u32 owner = self->owner;
    const Ptr<Object_08C1A5EC> object = static_cast<u32>(operator_new(game, 0x14u));
    const float value = self->f18;
    Class_08CD1D58_construct(game, object, owner, value);
    return object;
}

} // namespace gt::game
