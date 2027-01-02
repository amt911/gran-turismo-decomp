// Functions that share the helpers of this file.
#include "gt/types/089F.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void resolve_member(Game &game, u32 base, u32 adjust, u32 pointer, u32 &object, u32 &target) {
    object = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    target = (adjust & 1u) != 0u ? word(game, word(game, object) + pointer) : pointer;
}

} // namespace

// 0x08C1370C (a0 = this, a1 = holder, a2 = argument). Its own body: the helper above is shared with 0x08BF8858 and its
// calls differ here (arguments a1/a2 order, the last callee 0x089F9B74, the second call through s1 with v0 untouched).
GT_FUNCTION(0x08C1370Cu, Class_08CD0080_apply_color_to_member_target, Void, (Game &game, Ptr<Object_08C1370C> self, Ptr<Object_08C1370C_1> holder, u32 argument_value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_089F9D80, local_0, 0u);
    const u32 adjust = self->adjust;
    const u32 base = holder->base;
    const u32 pointer = self->f14;
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(game, base, adjust, pointer, object, target);
    const u32 first = call_pointer(game, target, {object, base, pointer, adjust}).v0;
    const u32 displacement = self->displacement;
    const u32 second_pointer = self->f24;
    resolve_member(game, first, displacement, second_pointer, object, target);
    construct_from_color(game, &local_0, argument_value);
    call_address(game, target, {object, address_of(local_0)});
    destroy_range_and_free(game, pointer_cast<Object_089F9B34>(&local_0));
}

} // namespace gt::game
