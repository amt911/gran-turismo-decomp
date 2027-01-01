// Structured rewrites of functions from 088CCE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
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
GT_FUNCTION(0x088E4C28u, submit_best_record, Void, (Game &game, Ptr<Object_088DE24C_2> owner_holder, u32 half, u32 low, u32 high, u32 mode, Ptr<u32> payload)) {
    Frame frame(game, 0x20u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});

    if (mode == 0xFFFFFFFFu) return;
    const Ptr<Object_088EB410> owner = owner_holder->f0;
    const Ptr<Object_088E4C28_first> first = address_of(owner->first_record);
    const Ptr<Object_088E4C28_second> second = address_of(owner->second_record);
    const s32 first_half = s16_at(game, first);
    if (first_half != -1) {
        const u32 stored_low = word(game, first + 8u);
        const u32 stored_high = word(game, first + 0xCu);
        if (stored_low == low && stored_high == high) {
            return;
        }
        const u32 ordering = owner->ordering;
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
    for (u32 i = 0; i < 16u; ++i) put(game, first + 0x10u + 4u * i, payload[i]);
    gt_libc_page_heap_heap_lock(game, owner_holder->f0 + 0x1C8u);
    bool copy = true;
    Ptr<Object_088EB410> result = 0xFFFFFFFFu;
    if (s16_at(game, second) != -1) {
        const u32 stored_low = word(game, second + 8u);
        const u32 stored_high = word(game, second + 0xCu);
        if (stored_low == low && stored_high == high) {
            copy = false;
        } else {
            const u32 ordering = owner_holder->f0->ordering;
            const bool new_smaller = high < stored_high || (high == stored_high && low < stored_low);
            result = high < stored_high ? 1u : (low < stored_low ? 1u : 0u);
            if (ordering == (new_smaller ? 1u : 0u)) copy = false;
        }
    }
    if (copy) {
        for (u32 i = 0; i < 20u; ++i) second->best_record[i] = first->f0[i];
        result = owner_holder->f0;
        result->f528 = 1u;
        owner_holder->f0->f529 = 1u;
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, owner_holder->f0 + 0x1C8u);
}

// Sends the state of the object at word(a0) (records at +0x548, +0x54C, +0x550) to the command channel at +0xAC through
// 0x088EF438 / 0x088EF430, with a1 as a final signed value, and flushes it with 0x088EF440.
GT_FUNCTION(0x088E6E14u, send_state_to_channel, Void, (Game &game, Ptr<Object_088DE24C_2> self, u32 value)) {
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    get_record_double_word(game, self, 0xFFFFFFFFu);
    func_088EF438(game);
    const u32 manager = func_08B0979C(game);
    func_08B09974(game, manager);
    func_088EF430(game);
    const Ptr<Object_088EB410> first_owner = self->f0;
    func_08B08A88(game, first_owner->children[3u].f8);
    func_088EF438(game);
    const Ptr<Object_088EB410> second_owner = self->f0;
    func_08B08A70(game, second_owner->children[3u].f8);
    func_088EF438(game);
    func_088EF438(game);
    func_088EF438(game);
    func_088EF438(game);
    const Ptr<Object_088EB410> fifth_owner = self->f0;
    func_08B08AA0(game, fifth_owner->children[3u].f8);
    func_088EF430(game);
    func_088EF438(game);
    func_088EF438(game);
    frame.close();
    func_088EF440(game);
}

} // namespace gt::game
