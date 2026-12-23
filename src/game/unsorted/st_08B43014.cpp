// Structured rewrites of functions from 08B43014 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B43014 {

using namespace gt::game::structured;

// With virtual +0xA4 nonzero: if virtual +0xA0 is zero calls 0x08B4485C(object, 0) and 0x08B42710(object, 0); else walks the list
// from 0x08B3F3C8(object + 0x8DC) (+0 entry, +8 next) for the first entry with byte +4 zero and stamp +0x30 away from the 64-bit
// time a2:a3. That one is started (0x08B40A40) if its time +0x40 is zero, or sends a 0x58-byte block once 0xBB9 have passed.
void func_08B44948(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    GuestFrame frame(ctx, 0x80u);
    if (call_virtual(rt, ctx, object, 0xA4u, {object}) == 0u) return;
    if (call_virtual(rt, ctx, object, 0xA0u, {object}) == 0u) {
        call(rt, ctx, 0x08B4485Cu, {object, 0u});
        call(rt, ctx, 0x08B42710u, {object, 0u});
        return;
    }
    for (u32 link = call(rt, ctx, 0x08B3F3C8u, {object + 0x8DCu}); link != 0u; link = word(rt, link + 8u)) {
        const u32 entry = word(rt, link);
        const u32 skipped = u8_at(rt, entry + 4u);
        give(ctx, skipped);
        if (skipped != 0u) continue;
        const u32 since_low = low - word(rt, entry + 0x30u);
        const u32 since_borrow = low < since_low ? 1u : 0u;
        const u32 since_high = high - word(rt, entry + 0x34u) - since_borrow;
        const u32 shifted = since_low + 0x32C7u;
        const u32 shifted_high = (shifted < since_low ? 1u : 0u) + since_high;
        if (shifted_high == 0u && shifted < 0x658Fu) {
            give(ctx, 1u);
            continue;
        }

        const u32 last_low = word(rt, entry + 0x40u);
        const u32 last_high = word(rt, entry + 0x44u);
        if ((last_low | last_high) == 0u) {
            give(ctx, low - last_low);
            call(rt, ctx, 0x08B40A40u, {object, entry, 0u});
            put(rt, entry + 0x40u, low);
            put(rt, entry + 0x44u, high);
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
                give(ctx, folded_low);
                return;
            }
            if (distance_low < 0xBB9u) {
                give(ctx, 1u);
                return;
            }
        }
        const u32 holder = word(rt, object + 0xB0u);
        call_virtual(rt, ctx, holder, 0x50u, {holder, entry + 0x12u});
        call(rt, ctx, 0x08B3F478u, {frame.at(8u)});
        call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x58u});
        call(rt, ctx, 0x08B3E7FCu, {frame.at(8u), entry});
        call(rt, ctx, 0x08B41F70u, {object, u16_at(rt, entry)});
        call(rt, ctx, 0x08B42A90u, {object, 0x4E25u, frame.at(0u), 0x58u, 0u, 1u, 0u, 0u});
        return;
    }
}

} // namespace st_08B43014
} // namespace gt::game

GT_DECOMP(0x08B44948u, gt::game::st_08B43014::func_08B44948, gt::ReturnKind::Word);
