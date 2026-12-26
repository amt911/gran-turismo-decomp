// Structured rewrites of functions from 08B43014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// With virtual +0xA4 nonzero: if virtual +0xA0 is zero calls 0x08B4485C(object, 0) and 0x08B42710(object, 0); else walks the list
// from 0x08B3F3C8(object + 0x8DC) (+0 entry, +8 next) for the first entry with byte +4 zero and stamp +0x30 away from the 64-bit
// time a2:a3. That one is started (0x08B40A40) if its time +0x40 is zero, or sends a 0x58-byte block once 0xBB9 have passed.
GT_FUNCTION(0x08B44948u, func_08B44948, Void, (Game &game, u32 object, u32 a1, u32 low, u32 high)) {
    Frame frame(game, 0x80u);
    if (call_virtual(game, object, 0xA4u, {object, a1}).v0 == 0u) return;
    if (call_virtual(game, object, 0xA0u, {object}).v0 == 0u) {
        func_08B4485C(game, object, 0u);
        func_08B42710(game, object, 0u);
        return;
    }
    for (u32 link = func_08B3F3C8(game, object + 0x8DCu); link != 0u; link = word(game, link + 8u)) {
        const u32 entry = word(game, link);
        const u32 skipped = u8_at(game, entry + 4u);
        if (skipped != 0u) continue;
        const u32 since_low = low - word(game, entry + 0x30u);
        const u32 since_borrow = low < since_low ? 1u : 0u;
        const u32 since_high = high - word(game, entry + 0x34u) - since_borrow;
        const u32 shifted = since_low + 0x32C7u;
        const u32 shifted_high = (shifted < since_low ? 1u : 0u) + since_high;
        if (shifted_high == 0u && shifted < 0x658Fu) {
            continue;
        }

        const u32 last_low = word(game, entry + 0x40u);
        const u32 last_high = word(game, entry + 0x44u);
        if ((last_low | last_high) == 0u) {
            func_08B40A40(game, object, entry, 0u);
            put(game, entry + 0x40u, low);
            put(game, entry + 0x44u, high);
            return;
        }
        const u32 delta = low - last_low;
        const u32 borrow = low < delta ? 1u : 0u;
        const u32 delta_high = high - last_high - borrow;
        const u32 sign = static_cast<u32>(signed_of(delta_high) >> 31);
        const u32 folded_low = sign ^ delta;
        const u32 folded_high = sign ^ delta_high;
        const u32 distance_low = folded_low - sign;
        const u32 distance_borrow = folded_low < distance_low ? 1u : 0u;
        const u32 distance_high = folded_high - sign - distance_borrow;
        if (signed_of(distance_high) <= 0) {
            if (distance_high != 0u) {
                return;
            }
            if (distance_low < 0xBB9u) {
                return;
            }
        }
        const u32 holder = word(game, object + 0xB0u);
        call_virtual(game, holder, 0x50u, {holder, entry + 0x12u});
        func_08B3F478(game, frame.at(8u));
        gt_libc_memset(game, frame.at(0u), 0u, 0x58u);
        func_08B3E7FC(game, frame.at(8u), entry);
        func_08B41F70(game, object, u16_at(game, entry));
        func_08B42A90(game, object, 0x4E25u, frame.at(0u), 0x58u, 0u, 1u, 0u, 0u);
        return;
    }
}

} // namespace gt::game
