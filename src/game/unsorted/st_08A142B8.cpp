// Structured rewrites of functions from 08A142B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A142B8 {

using namespace gt::game::structured;

// Compares two entries a1 and a2 and returns 1 when the first sorts before the second: same owner compares the signed words
// at +0x28 then the unsigned words at +0; different owners compare the owners' bounds (0x08969B98 into top/left pairs) top
// then left, repeat with the entries' own bounds on a tie, and end on the unsigned words at +0. NaN falls through.
void func_08A15BA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    Saved saved(rt, ctx, frame, {{31u, 0x28u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}, {21u, 0x24u}, {20u, 0x20u}});
    const u32 owner_first = call(rt, ctx, 0x08965CE0u, {word(rt, first)});
    const u32 owner_second = call(rt, ctx, 0x08965CE0u, {word(rt, second)});
    if (owner_first == owner_second) {
        const s32 a = s32_at(rt, first + 0x28u);
        const s32 b = s32_at(rt, second + 0x28u);
        if (a < b) { give(ctx, 1u); return; }
        if (b < a) { give(ctx, 0u); return; }
        give(ctx, word(rt, first) < word(rt, second) ? 1u : 0u);
        return;
    }
    const u32 near_pair = frame.at(0u);  // left at +0, top at +4
    const u32 far_pair = frame.at(8u);   // left at +8, top at +0xC
    const auto bounds = [&](u32 target, u32 at) {
        call(rt, ctx, 0x08969B98u, {target, at, at + 4u, 0u, 0u});
    };
    const auto compare = [&](bool final) -> bool {
        const float top_a = float_at(rt, frame.at(0x4u));
        const float top_b = float_at(rt, frame.at(0xCu));
        if (top_a < top_b) { give(ctx, 1u); return true; }
        if (top_b < top_a) { give(ctx, 0u); return true; }
        const float left_a = float_at(rt, frame.at(0u));
        const float left_b = float_at(rt, frame.at(0x8u));
        if (left_a < left_b) { give(ctx, 1u); return true; }
        if (left_b < left_a) { give(ctx, 0u); return true; }
        give(ctx, final ? (word(rt, first) < word(rt, second) ? 1u : 0u) : 0u);
        return final;
    };
    bounds(owner_first, near_pair);
    bounds(owner_second, far_pair);
    if (compare(false)) return;
    bounds(word(rt, first), near_pair);
    bounds(word(rt, second), far_pair);
    compare(true);
}

} // namespace st_08A142B8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A142B8;

// Tail call to 0x08B7C830 with a0 = a0 + 0x10D, a1 = *a1 and a2 = 0x80.
GT_FUNCTION(0x08A142B8u, func_08A142B8, Void, (Game &game, u32 base, u32 a1)) {
    const u32 entry = word(game, a1);
    func_08B7C830(game, base + 0x10Du, entry, 0x80u);
}

// When count > 0, asks the holder's object (null reported through 0x08A5BB7C with class 0x08CA9A08) for virtual slot 0x3C and
// keeps the flag 1 if it is non-zero; builds a value with 0x08A14610, passes it and the flag to 0x08A14374, then destroys it.
GT_FUNCTION(0x08A14650u, MMenuGameObjectManager_pauseRender, Word, (Game &game, u32, u32 value_arg, u32 count, u32 holder)) {
    Frame frame(game, 0x20u);
    u32 flag = 1u;
    if (signed_of(count) > 0) {
        const u32 object = word(game, holder);
        if (object == 0u) gt_core_null_object_check(game);
        flag = call_virtual(game, object, 0x3Cu, {object}).v0 != 0u ? 1u : 0u;
    }
    func_08A14610(game, frame.at(0u), value_arg);
    const u32 value = word(game, frame.at(0u));
    if (value == 0u) gt_core_null_object_check(game);
    func_08A14374(game, value, flag);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Tail call to 0x08A14980 with a0 = *0x08CF6230; v0 = 0x08CF0000 on entry (the tail callee's return).
GT_FUNCTION(0x08A14B08u, func_08A14B08, Word, (Game &game)) {
    return func_08A14980(game, word(game, 0x08CF6230u));
}

// Dispatches on the mode at +0 of self: 0 calls 0x08A15800(self, a1, a2, 0), 1 or 2 calls 0x08A15BA8(self, a1, a2, 1); any
// other mode returns 0 (a3 = the mode < 3 test, 0 or 1).
GT_FUNCTION(0x08A15D54u, func_08A15D54, Word, (Game &game, u32 self, u32 arg1, u32 arg2)) {
    const s32 mode = s32_at(game, self);
    if (mode != 0 && (mode < 0 || mode >= 3)) {
        return 0u;
    }
    Frame frame(game, 0x10u);
    if (mode == 0) return func_08A15800(game, self, arg1, arg2, 0u);
    else return func_08A15BA8(game, self, arg1, arg2);
}

// Tail call to 0x08A174CC with a0 = 0 and a1 = 0xFFFF.
GT_FUNCTION(0x08A1759Cu, func_08A1759C, Void, (Game &game)) {
    func_08A174CC(game, 0u, 0xFFFFu);
}

// Tail call to 0x08A174CC with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08A175A8u, func_08A175A8, Void, (Game &game)) {
    func_08A174CC(game, 1u, 0xFFFFu);
}

// Under the lock 0x08CF6250: when the registered key 0x08CF6248 equals key, the object 0x08CF6240 (if non-null) gets virtual
// slot 0xC with 1; otherwise the list from 0x08A17698 is walked for the first node whose +0xC equals key and 0x08C18DDC(list,
// node) is called for it. The lock is released by a tail call to 0x08B3457C.
GT_FUNCTION(0x08A17A28u, func_08A17A28, Void, (Game &game, u32 key)) {
    constexpr u32 lock = 0x08CF6250u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (word(game, 0x08CF6248u) == key) {
            const u32 object = word(game, 0x08CF6240u);
            if (object != 0u) call_virtual(game, object, 0xCu, {object, 1u});
        } else {
            const u32 list = func_08A17698(game);
            if (word(game, list) != list) {
                const u32 second = func_08A17698(game);
                u32 node = word(game, second);
                const u32 head = func_08A17698(game);
                while (node != head) {
                    if (word(game, node + 0xCu) == key) {
                        const u32 holder = func_08A17698(game);
                        func_08C18DDC(game, holder, node);
                        break;
                    }
                    node = word(game, node);
                }
            }
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game

GT_DECOMP(0x08A15BA8u, gt::game::st_08A142B8::func_08A15BA8, gt::ReturnKind::Word);
