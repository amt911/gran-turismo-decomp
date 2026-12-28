// Functions that share the helpers of this file.
#include "gt/types/08BB.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Constructs a static object once: guarded by a byte, allocated with func_08B6441C, built by construct(slot, text, size),
// given its vtable at +0 and 4 at +0x10, registered with func_08B9D88C, then the guard is released with func_08B64494.
void init_static_object(Game &game, u32 guard, u32 slot, u32 text, u32 size, u32 construct, u32 vtable) {
    bool release = false;
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, guard) == 0) {
            const u64 result = func_08B6441C(game, guard);
            if (static_cast<u32>(result) != 0u) {
                call_address(game, construct, {slot, text, size});
                put(game, slot + 0x10u, 4u);
                put(game, slot, vtable);
                func_08B9D88C(game);
                release = true;
            }
        }
        frame.close();
    }
    if (release) func_08B64494(game, guard);
}

} // namespace

// Constructs the static object at 0x08D75D48 (vtable 0x08CC09A0) once, guarded by 0x08D75460.
GT_FUNCTION(0x08BA31C8u, func_08BA31C8, Void, (Game &game)) {
    init_static_object(game, 0x08D75460u, 0x08D75D48u, 0x08CA02ACu, 0x50u, 0x08BA3184u, 0x08CC09A0u);
}

// Constructs the static object at 0x08D75D5C (vtable 0x08CC0950) once, guarded by 0x08D75468.
GT_FUNCTION(0x08BA32CCu, func_08BA32CC, Void, (Game &game)) {
    init_static_object(game, 0x08D75468u, 0x08D75D5Cu, 0x08CA02B4u, 0x40u, 0x08BA3288u, 0x08CC0950u);
}

// Constructs the static object at 0x08D75D70 (vtable 0x08CC0900) once, guarded by 0x08D75470.
GT_FUNCTION(0x08BA33D0u, func_08BA33D0, Void, (Game &game)) {
    init_static_object(game, 0x08D75470u, 0x08D75D70u, 0x08CA02BCu, 0x30u, 0x08BA338Cu, 0x08CC0900u);
}

// Constructs the static object at 0x08D75D84 (vtable 0x08CC08B0) once, guarded by 0x08D75478.
GT_FUNCTION(0x08BA34D4u, func_08BA34D4, Void, (Game &game)) {
    init_static_object(game, 0x08D75478u, 0x08D75D84u, 0x08CA02C8u, 0x20u, 0x08BA3490u, 0x08CC08B0u);
}

// Constructs the static object at 0x08D75D98 (vtable 0x08CC0860) once, guarded by 0x08D75480.
GT_FUNCTION(0x08BA35D8u, func_08BA35D8, Void, (Game &game)) {
    init_static_object(game, 0x08D75480u, 0x08D75D98u, 0x08CA02D0u, 0x10u, 0x08BA3594u, 0x08CC0860u);
}

// Looks up a handle for the mode a2 (0x08B613D8); when there is one and 0x08B61534 accepts (a0, a1), 0x08B78040(a1, handle) opens
// the file stored at *a0 and a flag byte 1 is set at +4 (with a null a1 0x08B7B3C0 also rewinds it); answers a0, or 0.
// The static object at 0x08D75DAC (vtable 0x08CC07A0, 4 at +0x10), constructed once from the text 0x08CA02D8, guarded by the byte at 0x08D75488.
GT_FUNCTION(0x08BA3678u, func_08BA3678, Void, (Game &game)) {
    init_static_object(game, 0x08D75488u, 0x08D75DACu, 0x08CA02D8u, 0u, 0x08B9FF6Cu, 0x08CC07A0u);
}

// func_08BB1D9C(first = a0, last = a1, key = a2): a find over the pointer array [first, last): returns the address of
// the first element p for which func_088B5D6C(*(*p + 0xC), key) answers non-zero, or `last`. Unrolled by four (blocks of
// 16 bytes), then the 1-3 elements left over (a remainder count of 0 or above 3 after the blocks returns `last`).
// Branches the routes do not take (checked against the asm by hand): every range with one or more elements (the compared
// ranges were empty): the four-element blocks and the 1-3 leftover tests.
GT_FUNCTION(0x08BB1D9Cu, func_08BB1D9C, Word, (Game &game, u32 first, u32 last, Ptr<u16> key)) {
    Frame frame(game, 0x40u);
    const auto found_at = [&](Ptr<Object_08BB1D9C_slot_found_at_> slot) {
        return func_088B5D6C(game, slot->f0->fC, key) != 0u;
    };
    u32 current = first;
    const s32 blocks = signed_of(last - first) >> 4;
    put(game, frame.at(0x0u), static_cast<u32>(blocks));
    put(game, frame.at(0x4u), last);
    s32 remaining = signed_of(last - first) >> 2;
    if (blocks > 0) {
        for (s32 done = 1;; ++done) {
            for (u32 step = 0u; step < 16u; step += 4u) {
                if (found_at(current + step)) return current + step;
            }
            current += 16u;
            if (signed_of(word(game, frame.at(0x0u))) == done) break;
        }
        remaining = signed_of(word(game, frame.at(0x4u)) - current) >> 2;
    }
    if (remaining == 3) {
        if (found_at(current)) return current;
        current += 4u;
    }
    if (remaining == 3 || remaining == 2) {
        if (found_at(current)) return current;
        current += 4u;
    }
    if (remaining == 3 || remaining == 2 || remaining == 1) {
        if (found_at(current)) return current;
    }
    return word(game, frame.at(0x4u));
}

} // namespace gt::game
