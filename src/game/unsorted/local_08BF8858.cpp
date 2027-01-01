// Functions that share the helpers of this file.
#include "gt/types/08BF.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void resolve_member(Game &game, u32 base, u32 adjust, u32 pointer, u32 &object, u32 &target) {
    object = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    target = (adjust & 1u) != 0u ? word(game, word(game, object) + pointer) : pointer;
}

} // namespace

// 0x08BF8858 (a0 = this, a1 = a base pointer holder, a2 = the argument): the member pointer at this+0x14/+0x18 is called on
// the holder's base as (object, base, pointer, adjust) (a1 = the base, a2 = the pointer, a3 = the adjust, as the asm loads
// them). The second member pointer at +0x24/+0x28 is called on its result; v0 is not set before that jalr, so it keeps the
// value `construct` (0x08BF7C08(sp, a2)) returned. 0x08A5B9EC releases the object on the frame.
GT_FUNCTION(0x08BF8858u, Class_08CCE8C8_call_member_chain_with_value, Word, (Game &game, Ptr<Object_08BF8858> self, Ptr<Object_08BF8858_1> holder, Ptr<Object_08969500_3> argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 base = holder->f0;
    const u32 pointer = self->f14;
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(game, base, adjust, pointer, object, target);
    const u32 first = call_pointer(game, target, {object, base, pointer, adjust}).v0;
    resolve_member(game, first, self->f28, self->f24, object, target);
    construct_holder_from_source_2(game, address_of(local_0), argument_value);
    call_address(game, target, {object, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace gt::game
