// Structured rewrites of functions from 08A61444 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds a 12-byte entry for the object at owner+0x18 (0x08A5BC20(0xC, 4)): 0x08A61BD0 initialises the smart pointer at
// entry+8 from owner, then tail-calls 0x08B5C078(entry, target). owner = a1, target = a0 + 0x18.
GT_FUNCTION(0x08A61444u, func_08A61444, Void, (Game &game, u32 a0, u32 owner)) {
    const u32 target = a0 + 0x18u;
    Frame frame(game, 0x10u);
    const u32 entry = func_08A5BC20(game, 0xCu, 4u);
    const u32 slot = entry + 8u;
    if (slot != 0u) func_08A61BD0(game, slot, owner);
    frame.close();
    func_08B5C078(game, entry, target);
}

// Registration by (selector a0, mode a1): only (1, 0xFFFF) acts, calling 0x08A92114 with the class record and
// tail-calling 0x08B1A8E4(0x08CFF1FC, 0x08A61614, 0). Otherwise returns v0 = 1 and v1 = a1.
GT_FUNCTION(0x08A619FCu, func_08A619FC, Word, (Game &game, u32 selector, u32 mode)) {
    {
        Frame frame(game, 0x10u);
        if (selector != 1u) return 1u;
        if (mode != 0xFFFFu) return 0xFFFFu;
        func_08A92114(game, 0x08CFF1E0u, 0x08CB0214u, 0x5Cu, 0x08A615E4u, 0x08A62170u, 0x08A61608u);
    }
    return func_08B1A8E4(game, 0x08CFF1FCu, 0x08A61614u, 0u);
}

// Appends a 12-byte node {vtable 0x08CD3660, value a1, this[0x3C][0x1C]} to the vector at this+0x24 (0x08C22ED8
// grows it when full), calls 0x08A615D4(this, 3) and returns the number of entries before the append. a0 = this.
GT_FUNCTION(0x08A62D08u, func_08A62D08, Word, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x20u);
    const u32 owner = word(game, self + 0x3Cu);
    const u32 shared = word(game, owner + 0x1Cu);
    const u32 node = func_08A5BC20(game, 0xCu, 4u);
    put(game, node + 4u, value);
    put(game, node, 0x08CD3660u);
    put(game, node + 8u, shared);
    const u32 vector = self + 0x24u;
    const u32 begin = word(game, self + 0x24u);
    u32 end = word(game, vector + 4u);
    const u32 capacity = word(game, vector + 8u);
    const s32 count = signed_of(end - begin) >> 2;
    put(game, frame.at(0u), node);
    if (end == capacity) {
        func_08C22ED8(game, vector, end, frame.at(0u));
    } else {
        if (end != 0u) {
            put(game, end, node);
            end = word(game, vector + 4u);
        }
        put(game, vector + 4u, end + 4u);
    }
    func_08A615D4(game, self, 3u);
    return static_cast<u32>(count);
}

// Destructor: stores vtable 0x08CCB980, releases the objects of the pointer vector at +0x24 from the back (virtual
// +0xC and +4), frees the vector, releases member +0x1C weakly and calls 0x08A780B0(this).
GT_FUNCTION(0x08A6397Cu, func_08A6397C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 vector = self + 0x24u;
    put(game, self, 0x08CCB980u);
    while ((signed_of(word(game, vector + 4u) - word(game, self + 0x24u)) >> 2) != 0) {
        const u32 object = word(game, word(game, vector + 4u) - 4u);
        call_virtual(game, object, 0xCu, {object, self});
        call_virtual(game, object, 4u, {object});
        const u32 end = word(game, vector + 4u) - 4u;
        put(game, vector + 4u, end);
    }
    func_08A72B94(game, word(game, self + 0x3Cu));
    gt_core_holder_destroy(game, self + 0x54u);
    gt_core_holder_destroy(game, self + 0x4Cu);
    func_08C1FBC4(game, word(game, self + 0x24u), word(game, vector + 4u));
    const u32 begin = word(game, self + 0x24u);
    if (begin != 0u) func_08A5BC54(game, begin);
    const u32 member = word(game, self + 0x1Cu);
    if (member != 0u) gt_core_object_release_weak(game, member);
    return func_08A780B0(game, self);
}

// Runs the script machine set up by 0x08A62DC8 and stepped by 0x08A63F1C (state 2 pushes a new value 0x08A61E3C;
// 1 returns 0x08A6158C's result, 0 returns 0x08A615C4's) and stores the result in the holder `out` (a0), which it
// returns. a1 = machine, a2..t1 = arguments passed to 0x08A62DC8.
GT_FUNCTION(0x08A64008u, func_08A64008, Void, (Game &game, u32 out, u32 machine, u32 a2, u32 a3, u32 a4, u32 a5)) {
    Frame frame(game, 0x30u);
    func_08A62DC8(game, machine, a2, a3, a4, a5);
    func_08A76AA0(game, out);
    u32 state;
    while (true) {
        state = func_08A63F1C(game, machine, 0u);
        if (state == 2u) {
            func_08A76AA0(game, frame.at(0u));
            func_08A61E3C(game, machine, frame.at(0u));
            gt_core_holder_destroy(game, frame.at(0u));
            continue;
        }
        if (state == 1u || state == 0u) break;
    }
    const u32 result = call_address(game, state == 1u ? 0x08A6158Cu : 0x08A615C4u, {machine}).v0;
    if (out != result) gt_core_holder_reset(game, out, word(game, result));
}

// Constructor: runs 0x08A644FC(self, 0x1C, second) and stores vtable 0x08CD2CF0 at self+0 (a0 = self, a1 = second).
GT_FUNCTION(0x08A64668u, func_08A64668, Word, (Game &game, u32 self, u32 second)) {
    Frame frame(game, 0x10u);
    func_08A644FC(game, self, 0x1Cu, second);
    put(game, self, 0x08CD2CF0u);
    return 0x08CD2CF0u;
}

// One-time setup of the static object at 0x08CFF288 guarded by the byte at 0x08CFF270 (0x08B6441C checks the guard,
// 0x08A64D64 builds, 0x08B64494 takes the guard, 0x08B77B1C registers destructor 0x08A64E14); returns 0x08CFF288.
GT_FUNCTION(0x08A64D88u, func_08A64D88, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 once_flag = 0x08CFF270u;
    const u32 object = 0x08CFF288u;
    if (s8_at(game, once_flag) == 0) {
        if (static_cast<u32>(func_08B6441C(game, once_flag)) == 0u) {
            return object;
        }
        func_08A64D64(game, object);
        func_08B64494(game, once_flag);
        func_08B77B1C(game, 0x08A64E14u);
    }
    return object;
}

} // namespace gt::game
