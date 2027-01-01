// Structured rewrites of functions from 08BF2F18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BF.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BF2F18 {

using namespace gt::game::structured;

namespace {

// Runs the pointer-to-member at +0x14/+0x18 of `binding` (function or vtable offset; this adjustment * 2 | virtual flag)
// on `object`; returns what the member returns.
static u32 run_first_member_r516(Runtime &rt, AllegrexContext &ctx, u32 binding, u32 object) {
    const u32 adjust = word(rt, binding + 0x18u);
    const u32 function = word(rt, binding + 0x14u);
    const u32 self = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = function;
    if ((adjust & 1u) != 0u) target = word(rt, word(rt, self) + function);
    return call_pointer(rt, ctx, target, {self, object, function});
}

} // namespace

} // namespace st_08BF2F18
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BF2F18;

// Calls the first member on `object` (a1), then tail-calls the second one (+0x24/+0x28) on its result with `extra` (a2).
static u32 chain_members_r516(Game &game, u32 binding, u32 object, u32 extra) {
    u32 self = 0u;
    u32 target = 0u;
    {
        GT_FRAME(0x10u);
        const u32 result = run_first_member_r516(game.rt, game.ctx, binding, object);
        const u32 adjust = word(game, binding + 0x28u);
        self = result + static_cast<u32>(signed_of(adjust) >> 1);
        if ((adjust & 1u) != 0u) {
            const u32 offset = word(game, binding + 0x24u);
            const u32 entry = word(game, self) + offset;
            target = word(game, entry);
            low_word_before(game, entry);
        } else {
            target = word(game, binding + 0x24u);
            low_word_before(game, 0u);
        }
    }
    return call_address(game, target, {self, extra}).v0;
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
GT_FUNCTION(0x08BF2F18u, Class_08CCE2E8_call_member_chain, Word, (Game &game, Ptr<Object_08BF2F18> binding, u32 object, u32 extra)) {
    return chain_members_r516(game, binding, object, extra);
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
GT_FUNCTION(0x08BF34C0u, Class_08CCE4B0_call_chained_members, Word, (Game &game, Ptr<Object_08BF2F18> binding, u32 object, u32 extra)) {
    return chain_members_r516(game, binding, object, extra);
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
GT_FUNCTION(0x08BF6A54u, Class_08CCE838_call_chain_with_argument, Word, (Game &game, Ptr<Object_08BF2F18> binding, u32 object, u32 extra)) {
    return chain_members_r516(game, binding, object, extra);
}

// Chains three bound members of a0 (+0x14, +0x1C) starting on the object *a2; 0x08BF7C30 builds a holder from the
// last result on the stack, which is then stored into a1 and destroyed.
GT_FUNCTION(0x08BF833Cu, Class_08CCE9E8_get_chained_member_value, Word, (Game &game, Ptr<Object_08BF833C> binding, u32 destination, Ptr<Object_08BF833C_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = binding->adjust;
    const u32 object = source->f0;
    const u32 function = binding->function;
    const Ptr<Object_08BF833C_self> self = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = function;
    if ((adjust & 1u) != 0u) target = word(game, self->f0 + function);
    const u32 result = call_pointer(game, target, {self, function, object, adjust}).v0;
    const u32 next_adjust = binding->next_adjust;
    const Ptr<Object_08BF833C_next_self> next_self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target = 0u;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = binding->f1C;
        next_target = word(game, next_self->method_table + offset);
    } else {
        next_target = binding->f1C;
    }
    const u32 value = call_pointer(game, next_target, {next_self, result}).v0;
    construct_holder_from_value(game, address_of(local_0), value);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// Chains two bound member functions: a0 = binding (two member pointers), a1 = object, a2 = argument of the second.
GT_FUNCTION(0x08BF86E8u, Class_08CCE958_call_chain_with_argument, Word, (Game &game, Ptr<Object_08BF2F18> binding, u32 object, u32 extra)) {
    return chain_members_r516(game, binding, object, extra);
}

// Calls the member at +0x14 of a0 on the object *a2, then the one at +0x1C, which returns a holder on the stack; a
// second holder made from it by 0x08BF7CA0 is stored into a1 and both are destroyed.
GT_FUNCTION(0x08BF8780u, Class_08CCE8C8_get_converted_member_value, Word, (Game &game, Ptr<Object_08BF8780> binding, u32 destination, Ptr<Object_08BF8780_2> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 adjust = binding->adjust;
    const u32 object = source->f0;
    const u32 function = binding->function;
    const Ptr<Object_08BF8780_self> self = object + static_cast<u32>(signed_of(adjust) >> 1);
    u32 target = function;
    if ((adjust & 1u) != 0u) target = word(game, self->method_table + function);
    const u32 result = call_pointer(game, target, {self, function, object, adjust}).v0;
    const u32 next_adjust = binding->next_adjust;
    const Ptr<Object_08BF8780_next_self> next_self = result + static_cast<u32>(signed_of(next_adjust) >> 1);
    u32 next_target = 0u;
    if ((next_adjust & 1u) != 0u) {
        const u32 offset = binding->f1C;
        next_target = word(game, next_self->method_table + offset);
    } else {
        next_target = binding->f1C;
    }
    call_pointer(game, next_target, {address_of(local_0), next_self});
    convert_and_assign_holder(game, address_of(local_4), address_of(local_0));
    if (destination != address_of(local_4)) gt_core_holder_reset(game, destination, local_4);
    gt_core_holder_destroy(game, &local_4);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
