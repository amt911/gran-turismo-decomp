// Structured rewrites of functions from 08BCCA54 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/089D.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BCCA54_r2185 {

using namespace gt::game::structured;

// Sorts 8-byte records [begin, middle) and [middle, end) (a0, a1, a2, a3 = byte flag): sifts the left part down with 0x08BDA87C,
// insertion-inserts each right record comparing keys with 0x08B35FD8, then calls 0x08BDA9C8(begin, middle, cursor).
// With nothing to insert the cursor is what the heap loop left (begin - 8) or else the caller's s0, read from its save slot.
void func_08BDAA80(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0), middle = argument(ctx, 1), end = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 span = middle - begin;
    const s32 count = signed_of(span) >> 3;
    Saved(rt, ctx, frame, {{16u, 0x20u}});
    put8(rt, frame.at(0x10u), argument(ctx, 3));
    u32 cursor = signed_of(span) >= 16 ? begin - 8u : word(rt, frame.at(0x20u));
    if (signed_of(span) >= 16) {
        const s32 half = (count - 2) / 2;
        u32 record = begin + static_cast<u32>(half) * 8u;
        for (u32 index = 0u;; ++index) {
            const u32 low = word(rt, record);
            const u32 high = word(rt, record + 4u);
            put(rt, frame.at(8u), low);
            put(rt, frame.at(0xCu), high);
            record -= 8u;
            (void)call(rt, ctx, 0x08BDA87Cu,
                       {begin, static_cast<u32>(half) - index, static_cast<u32>(count), frame.at(8u), record + 8u});
            if (static_cast<u32>(half) == index) break;
        }
    }
    if (middle < end) {
        cursor = middle;
        u32 probe = word(rt, cursor);
        for (;;) {
            const u32 head = word(rt, begin);
            const s32 order = signed_of(call(rt, ctx, 0x08B35FD8u, {probe, head}));
            if (order < 0) {
                const u32 head_high = word(rt, begin + 4u);
                const u32 probe_high = word(rt, cursor + 4u);
                put(rt, cursor, head);
                put(rt, cursor + 4u, head_high);
                put(rt, frame.at(4u), probe_high);
                put(rt, frame.at(0u), probe);
                (void)call(rt, ctx, 0x08BDA87Cu, {begin, 0u, static_cast<u32>(count), frame.at(0u), cursor});
            }
            cursor += 8u;
            if (cursor >= end) break;
            probe = word(rt, cursor);
        }
    }
    (void)call(rt, ctx, 0x08BDA9C8u, {begin, middle, cursor});
}

} // namespace st_08BCCA54_r2185
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BCCA54_r2185;

// Constructor: allocates a 0x4B0-byte object, initialises all its members with their defaults and stores it in the holder
// at a0 (object at +0, zero at +4, flag byte at +8). Returns the holder,
// which lives in the frame (sp+4) and is read again from there at every use, as is the address object+0x458 (sp+0).
GT_FUNCTION(0x08BCCA54u, func_08BCCA54, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x50u);
    put(game, frame.at(4u), holder);
    Saved(game.rt, game.ctx, frame, {{31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u},
                           {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = static_cast<u32>(func_08B62344(game, 0x4B0u));
    func_08BA0210(game);
    func_08BA0140(game);
    func_08BA1C34(game);
    func_08BA2360(game);
    put_float(game, object + 4u, 1.0f);
    func_08BA22D4(game);
    put_float(game, object + 8u, 0.9f);
    func_08BA21E4(game);
    put_float(game, object + 0xCu, 1000.0f);
    func_08BA20F4(game);
    put_float(game, object + 0x10u, 1.0f);
    func_08BA2004(game);
    put(game, object + 0x14u, 0u);
    func_08BA1F14(game);
    put_float(game, object + 0x18u, 200.0f);
    func_08BA1E24(game);
    put(game, object + 0x1Cu, 0u);
    func_08BA1BA8(game);
    func_08BA1704(game);
    func_08BA1678(game);
    put_float(game, object + 0x30u, 100.0f);
    func_08BA1588(game);
    put_float(game, object + 0x34u, 1000.0f);
    func_08BA1498(game);
    put(game, object + 0x38u, 0u);
    func_08BA1AB8(game);
    func_08BA3718(game, object + 0x3Cu);
    func_08B9FE44(game);
    func_08BA1964(game);
    func_08BC624C(game);
    put_float(game, object + 0x3ECu, 1.0f);
    put_float(game, object + 0x3F0u, 1.0f);
    put_float(game, object + 0x3F4u, 1.0f);
    put_float(game, object + 0x3F8u, 0.5f);
    put(game, frame.at(0u), object + 0x458u);
    func_08BCC9C8(game);
    func_08BCBD68(game);
    func_08BCBCDC(game);
    func_08BCBBEC(game);
    func_08BCBAFC(game);
    func_08BCBA0C(game);
    func_08BCB91C(game);
    func_08BCB82C(game);
    func_08BCB73C(game);
    func_08BCB64C(game);
    func_08BCB55C(game);
    put_float(game, object + 0x420u, 0.1f);
    put_float(game, object + 0x408u, 0.1f);
    put_float(game, object + 0x410u, 0.1f);
    put_float(game, object + 0x418u, 0.1f);
    put_float(game, object + 0x41Cu, 0.5f);
    put_float(game, object + 0x3FCu, 1.0f);
    put_float(game, object + 0x400u, 0.5f);
    put_float(game, object + 0x404u, 0.5f);
    put_float(game, object + 0x40Cu, 0.5f);
    put_float(game, object + 0x414u, 0.5f);
    func_08BCC93C(game);
    func_08BC5B70(game);
    func_08BC5C54(game);
    put(game, object + 0x424u, 0u);
    put_float(game, object + 0x430u, 1.0f);
    put(game, object + 0x428u, 0u);
    put(game, object + 0x42Cu, 0u);
    put_float(game, object + 0x434u, 1.0f);
    func_08BCC84C(game);
    func_08BBA094(game);
    func_08BCC75C(game);
    func_08BBA094(game);
    func_08BCC66C(game);
    func_08BBA094(game);
    func_08BCC57C(game);
    func_08BBA094(game);
    func_08BCC48C(game);
    func_08BBA094(game);
    func_08BCC39C(game);
    func_08BBA094(game);
    func_08BCC2AC(game);
    func_08BBA1DC(game);
    func_08BCC1BC(game);
    func_08BC52E0(game);
    put_float(game, object + 0x49Cu, 100.0f);
    func_08BC53B0(game);
    put_float(game, object + 0x4A0u, 1000.0f);
    func_08BC5480(game);
    put(game, object + 0x4A4u, 0u);
    func_08BC5550(game);
    put8(game, object + 0x4A8u, 0u);
    func_08BCC0CC(game);
    put(game, object + 0x4ACu, 0u);
    const u32 target = word(game, frame.at(4u));
    put(game, target, 0u);
    const u32 fields = word(game, frame.at(4u));
    put(game, fields + 4u, 0u);
    put8(game, fields + 8u, 0u);
    func_08BBD0E4(game, target, object, 0u);
    put8(game, word(game, frame.at(4u)) + 8u, 1u);
    return word(game, frame.at(4u));
}

// Calls 0x089D76A8 on a scratch object in the frame, then takes the record at index of the vector at self+0xA8 (40-byte records).
// Below the record count (the exact division by 40) it goes to 0x08BE5DC0, otherwise index minus the count goes to 0x08BE6DB8. The scratch object
// gets the vtable 0x08CCE6E0 and 0x089D6684 destroys it; that call's result is returned.
GT_FUNCTION(0x08BE7134u, func_08BE7134, Word, (Game &game, u32 self, u32 index)) {
    const u32 container = self + 0xA8u;
    const u32 vtable = 0x08CCE6E0u;
    Frame frame(game, 0x40u);
    const u32 temporary = frame.at(0u);
    func_089D76A8(game, temporary);
    const u32 begin = word(game, self + 0xA8u);
    const u32 end = word(game, container + 4u);
    const u32 count = static_cast<u32>(signed_of(end - begin) >> 3);
    const u32 limit = count * 0xCCCCCCCDu;  // the low word: exact division by 5
    const u32 element = begin + index * 40u;
    put(game, temporary, vtable);
    put(game, frame.at(0x20u), 0u);
    put(game, frame.at(0x24u), 0u);
    if (index < limit) {
        func_08BE5DC0(game, container, element, end);
    } else {
        func_08BE6DB8(game, container, end, index - limit, temporary);
    }
      // v0 holds the vtable when the destroy call starts
    put(game, temporary, vtable);
    return func_089D6684(game, temporary);
}

} // namespace gt::game

GT_DECOMP(0x08BDAA80u, gt::game::st_08BCCA54_r2185::func_08BDAA80, gt::ReturnKind::Word);
