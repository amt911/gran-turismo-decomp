// Structured rewrites of functions from 08B3F980 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (object, value): when 0x08B3F910(object, value) is non-zero returns 0x08B3F964(object, value, 4); else returns 1 when
// 0x08B36170(object+4, value+4, 4) is zero, else 0.
GT_FUNCTION(0x08B3F980u, func_08B3F980, Word, (Game &game, u32 object, u32 value)) {
    Frame frame(game, 0x10u);
    if (func_08B3F910(game, object) != 0u) {
        return func_08B3F964(game, object, value);
    }
    const u32 compared = gt_libc_memcmp(game, object + 4u, value + 4u, 4u);
    return compared == 0u ? 1u : 0u;
}

// Tail calls the handler at self+0x98C with (a3, word at self+0x988) when it is set and t0 is 0x348. v0 is untouched
// without a handler, else 0x348.
GT_FUNCTION(0x08B40B7Cu, func_08B40B7C, Void, (Game &game, u32 self, u32, u32 a2, u32 record, u32 mode, u32 a5, u32 a6, u32 a7)) {
    const u32 handler = word(game, self + 0x98Cu);
    if (handler == 0u) return;
    if (mode != 0x348u) return;
    call_address(game, handler, {record, word(game, self + 0x988u), a2, record, mode, a5, a6, a7});
}

// With t0 (mode) == 0x28, halves the signed 64-bit delta of the record's +0x10 pair against the virtual +0x1C of the
// object at self+0xB0 (plus the record's +0x18 pair) into self+0x920; a zero flag byte at record+0x20 stores -1 at
// self+0xBC instead. The flag byte is copied to self+0xB9 and returned (0x28 when the mode differs).
GT_FUNCTION(0x08B40C48u, func_08B40C48, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 record, u32 mode, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    if (mode != 0x28u) return;
    if (u8_at(game, record + 0x20u) == 0u) {
        put(game, self + 0xBCu, 0xFFFFFFFFu);
    } else {
        const u32 object = word(game, self + 0xB0u);
        const u32 stamp_low = word(game, record + 0x10u);
        const u32 stamp_high = word(game, record + 0x14u);
        const u32 extra_low = word(game, record + 0x18u);
        const u32 extra_high = word(game, record + 0x1Cu);
        const u64 stamp = static_cast<u64>(stamp_high) << 32 | stamp_low;
        const GuestResult both = call_virtual(game, object, 0x1Cu, {object, a1, a2, record, mode, a5, a6, a7});
        const u32 answer_low = both.v0;
        const u64 answer = static_cast<u64>(both.v1) << 32 | answer_low;
        const u64 extra = static_cast<u64>(extra_high) << 32 | extra_low;
        const u64 total = extra + (stamp - answer);
        const s64 half = static_cast<s64>(total + (total >> 63)) >> 1;
        put(game, self + 0x920u, static_cast<u32>(half));
        put(game, self + 0x924u, static_cast<u32>(static_cast<u64>(half) >> 32));
    }
    const u32 flag = u8_at(game, record + 0x20u);
    put8(game, self + 0xB9u, flag);
}

// 64-bit stamp throttle: reads the stamp from the virtual +0x1C of the object at self+0xB0, compares it with the stamp at
// self+0x918/+0x91C as a magnitude, and either returns early (v0 = the object at self+0x930 when its +0x644 word is 0x64,
// else 1/0 from the thresholds) or builds a record in a 0x550-byte frame with 0x08B47AB8/0x08B47AD4/0x08B47B40, stores
// the stamp and calls 0x08B426A8(self, virtual +0x94 of self, record, 1) and 0x08B47ACC(record).
GT_FUNCTION(0x08B42710u, func_08B42710, Void, (Game &game, u32 self, u32 a1)) {
    const u32 mode = a1 & 0xFFu;
    Frame frame(game, 0x550u);
    const u32 source = word(game, self + 0xB0u);
    const GuestResult both = call_virtual(game, source, 0x1Cu, {source});
    const u32 stamp_low = both.v0;
    const u32 stamp_high = both.v1;
    const u32 prev_low = word(game, self + 0x918u);
    const u32 prev_high = word(game, self + 0x91Cu);
    u32 low = stamp_low - prev_low;
    const u32 borrow = stamp_low < low ? 1u : 0u;
    u32 high = stamp_high - prev_high - borrow;
    const u32 sign = static_cast<u32>(static_cast<s32>(high) >> 31);
    low ^= sign;
    high ^= sign;
    const u32 low_magnitude = low - sign;
    const u32 high_magnitude = high - sign - (low < low_magnitude ? 1u : 0u);
    bool work = mode != 0u || static_cast<s32>(high_magnitude) > 0;
    if (!work && high_magnitude == 0u && low_magnitude >= 0x4E21u) work = true;
    if (!work) {
        const u32 previous = word(game, self + 0x930u);
        if (word(game, previous + 0x644u) == 0x64u) {
            return;
        }
        if (high_magnitude != 0u || low_magnitude < 0xBB9u) return;
    }
    func_08B47AB8(game, frame.at(0u));
    put(game, frame.at(0x14u), 2u);
    func_08B47AD4(game, frame.at(0u), 0x10u);
    const u32 record = func_08B47B40(game, frame.at(0u), 0u);
    put(game, record + 8u, stamp_low);
    put(game, record + 0xCu, stamp_high);
    put(game, record, 0u);
    put(game, record + 4u, 0u);
    put(game, self + 0x918u, stamp_low);
    put(game, self + 0x91Cu, stamp_high);
    const u32 handler = call_virtual(game, self, 0x94u, {self}).v0;
    func_08B426A8(game, self, handler, frame.at(0u), 1u);
    func_08B47ACC(game);
}

} // namespace gt::game
