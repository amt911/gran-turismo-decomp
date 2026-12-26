// Functions that share the helpers of this file.
#include "gt/functions/089F.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void resolve_member(Runtime &rt, u32 base, u32 adjust, u32 pointer, u32 &object, u32 &target) {
    object = base + static_cast<u32>(static_cast<s32>(adjust) >> 1);
    target = (adjust & 1u) != 0u ? word(rt, word(rt, object) + pointer) : pointer;
}

} // namespace

// 0x08C1370C (a0 = this, a1 = holder, a2 = argument). Its own body: the helper above is shared with 0x08BF8858 and its
// calls differ here (arguments a1/a2 order, the last callee 0x089F9B74, the second call through s1 with v0 untouched).
GT_FUNCTION(0x08C1370Cu, func_08C1370C, Void, (Game &game, u32 self, u32 holder, u32 argument_value)) {
    Frame frame(game, 0x20u);
    const u32 adjust = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 pointer = word(game, self + 0x14u);
    u32 object = 0u;
    u32 target = 0u;
    resolve_member(game, base, adjust, pointer, object, target);
    const u32 first = call_pointer(game, target, {object, base, pointer, adjust}).v0;
    const u32 displacement = word(game, self + 0x28u);
    const u32 second_pointer = word(game, self + 0x24u);
    resolve_member(game, first, displacement, second_pointer, object, target);
    func_08C0C3C4(game, frame.at(0), argument_value);
    call_address(game, target, {object, frame.at(0)});
    func_089F9B74(game, frame.at(0));
}

} // namespace gt::game
