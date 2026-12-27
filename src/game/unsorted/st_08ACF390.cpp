// Structured rewrites of functions from 08ACF390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08AC.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Refresh handler for the object at a0: notifies the +0xFC tracker, swaps the global token at 0x08D00414, samples the timer at
// +0xB8 into +0xF0/+0xF4, flips the flag at +0xF8, asks the vtable slot +8 whether to tear down, and reports the timer in seconds.
GT_FUNCTION(0x08ACF390u, func_08ACF390, Word, (Game &game, Ptr<Object_08ACEFD4> object)) {
    const Ptr<Object_08AF4E9C> tracker = object + 0xFCu;
    const Ptr<Object_08ACD7F4_1> timer = address_of(object->fB8);
    const Ptr<Object_08ACF390_slot> slot = 0x08D00414u;
    u32 token;
    {
        Frame frame(game, 0x20u);
        const Saved callers(game.rt, game.ctx, frame, {{31u, 0x14u}});
        func_08AF4F24(game, tracker, pointer_cast<Object_08AF4F24_1>(object->fB8.f28.f18));
        token = call_address(game, 0x08C7AA88u, {}).v0;
        call_address(game, 0x08C7AA50u, {0u, 0x10u});
        const u32 old = slot->f0;
        const u32 swapped = func_08B59A24(game, object->f18, old, 1u);
        slot->f0 = swapped;
        func_08B1B1E4(game, timer);
        const u64 pair = func_08B1B198(game, timer);
        object->fB8.f28.f10 = static_cast<u32>(pair);
        object->fB8.f28.f14 = static_cast<u32>(pair >> 32);
        const Ptr<Object_08AF4F24_1> flag = object->fB8.f28.f18 ^ 1u;
        object->fB8.f28.f18 = pointer_cast<Object_08B34748_answer>(flag);
        func_08AF4F90(game, tracker, flag);
        if (call_virtual(game, object, 8u, {object}).v0 != 0u) func_08B58E84(game, 0u);
        const u32 answer = func_08B2E314(game, 6u, 0u);
        func_08B2E0A4(game, answer);
        const float micro = float_of(0x358637BDu);
        const float scale = static_cast<float>(s32_at(game, object + 0xF0u));
        func_08AB978C(game, psp_mul(scale, micro));
    }
    return call_address(game, 0x08C7AA50u, {0u, token}).v0;
}

} // namespace gt::game
