// Structured rewrites of functions from 088CCE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Updates the owner's two 0x50-byte records at +0x128 / +0x178 (halfword and mode at +0/+2, 64-bit key at +8/+0xC, 16-word
// payload t1 at +0x10) from (a1, a2, a3, t0, t1); t0 = -1 does nothing. The tail call unlocks the mutex at owner+0x1C8.
GT_FUNCTION(0x088E4C28u, func_088E4C28, Void, (Game &game, u32 owner_holder, u32 half, u32 low, u32 high, u32 mode, u32 payload)) {
    Frame frame(game, 0x20u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});

    if (mode == 0xFFFFFFFFu) return;
    const u32 owner = word(game, owner_holder);
    const u32 first = owner + 0x128u;
    const u32 second = owner + 0x178u;
    const s32 first_half = s16_at(game, first);
    if (first_half != -1) {
        const u32 stored_low = word(game, first + 8u);
        const u32 stored_high = word(game, first + 0xCu);
        if (stored_low == low && stored_high == high) {
            return;
        }
        const u32 ordering = u8_at(game, owner + 0x52Au);
        const bool stored_smaller = stored_high < high || (stored_high == high && stored_low < low);
        if (ordering != (stored_smaller ? 1u : 0u)) {
            return;
        }
    }
    put16(game, first, half);
    put16(game, first + 2u, mode);
    put(game, first + 4u, 0u);
    put(game, first + 8u, low);
    put(game, first + 0xCu, high);
    for (u32 i = 0; i < 16u; ++i) put(game, first + 0x10u + 4u * i, word(game, payload + 4u * i));
    gt_libc_page_heap_heap_lock(game, word(game, owner_holder) + 0x1C8u);
    bool copy = true;
    u32 result = 0xFFFFFFFFu;
    if (s16_at(game, second) != -1) {
        const u32 stored_low = word(game, second + 8u);
        const u32 stored_high = word(game, second + 0xCu);
        if (stored_low == low && stored_high == high) {
            copy = false;
        } else {
            const u32 ordering = u8_at(game, word(game, owner_holder) + 0x52Au);
            const bool new_smaller = high < stored_high || (high == stored_high && low < stored_low);
            result = high < stored_high ? 1u : (low < stored_low ? 1u : 0u);
            if (ordering == (new_smaller ? 1u : 0u)) copy = false;
        }
    }
    if (copy) {
        for (u32 i = 0; i < 20u; ++i) put(game, second + 4u * i, word(game, first + 4u * i));
        result = word(game, owner_holder);
        put8(game, result + 0x528u, 1u);
        put8(game, word(game, owner_holder) + 0x529u, 1u);
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, word(game, owner_holder) + 0x1C8u);
}

// Sends the state of the object at word(a0) (records at +0x548, +0x54C, +0x550) to the command channel at +0xAC through
// 0x088EF438 / 0x088EF430, with a1 as a final signed value, and flushes it with 0x088EF440.
GT_FUNCTION(0x088E6E14u, func_088E6E14, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    func_088E6D90(game, self, 0xFFFFFFFFu);
    func_088EF438(game);
    const u32 manager = func_08B0979C(game);
    func_08B09974(game, manager);
    func_088EF430(game);
    const u32 first_owner = word(game, self);
    func_08B08A88(game, word(game, first_owner + 0xA8u));
    func_088EF438(game);
    const u32 second_owner = word(game, self);
    func_08B08A70(game, word(game, second_owner + 0xA8u));
    func_088EF438(game);
    func_088EF438(game);
    func_088EF438(game);
    func_088EF438(game);
    const u32 fifth_owner = word(game, self);
    func_08B08AA0(game, word(game, fifth_owner + 0xA8u));
    func_088EF430(game);
    func_088EF438(game);
    func_088EF438(game);
    frame.close();
    func_088EF440(game);
}

} // namespace gt::game
