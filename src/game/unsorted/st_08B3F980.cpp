// Structured rewrites of functions from 08B3F980 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3F980 {

using namespace gt::game::structured;

// (object, value): when 0x08B3F910(object, value) is non-zero returns 0x08B3F964(object, value, 4); else returns 1 when
// 0x08B36170(object+4, value+4, 4) is zero, else 0.
void func_08B3F980(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (call(rt, ctx, 0x08B3F910u, {object, value}) != 0u) {
        call(rt, ctx, 0x08B3F964u, {object, value, 4u});
        return;
    }
    const u32 compared = call(rt, ctx, 0x08B36170u, {object + 4u, value + 4u, 4u});
    give(ctx, compared == 0u ? 1u : 0u);
}

// Tail calls the handler at self+0x98C with (a3, word at self+0x988) when it is set and t0 is 0x348. v0 is untouched
// without a handler, else 0x348.
void func_08B40B7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    const u32 handler = word(rt, self + 0x98Cu);
    if (handler == 0u) return;
    give(ctx, 0x348u);
    if (mode != 0x348u) return;
    tail_call(ctx, handler, {record, word(rt, self + 0x988u)});
}

// With t0 (mode) == 0x28, halves the signed 64-bit delta of the record's +0x10 pair against the virtual +0x1C of the
// object at self+0xB0 (plus the record's +0x18 pair) into self+0x920; a zero flag byte at record+0x20 stores -1 at
// self+0xBC instead. The flag byte is copied to self+0xB9 and returned (0x28 when the mode differs).
void func_08B40C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    give(ctx, 0x28u);
    if (mode != 0x28u) return;
    if (u8_at(rt, record + 0x20u) == 0u) {
        put(rt, self + 0xBCu, 0xFFFFFFFFu);
    } else {
        const u32 object = word(rt, self + 0xB0u);
        const u32 stamp_low = word(rt, record + 0x10u);
        const u32 stamp_high = word(rt, record + 0x14u);
        const u32 extra_low = word(rt, record + 0x18u);
        const u32 extra_high = word(rt, record + 0x1Cu);
        const u64 stamp = static_cast<u64>(stamp_high) << 32 | stamp_low;
        const u32 answer_low = call_virtual(rt, ctx, object, 0x1Cu, {object});
        const u64 answer = static_cast<u64>(given_high(ctx)) << 32 | answer_low;
        const u64 extra = static_cast<u64>(extra_high) << 32 | extra_low;
        const u64 total = extra + (stamp - answer);
        const s64 half = static_cast<s64>(total + (total >> 63)) >> 1;
        put(rt, self + 0x920u, static_cast<u32>(half));
        put(rt, self + 0x924u, static_cast<u32>(static_cast<u64>(half) >> 32));
    }
    const u32 flag = u8_at(rt, record + 0x20u);
    put8(rt, self + 0xB9u, flag);
    give(ctx, flag);
}

// 64-bit stamp throttle: reads the stamp from the virtual +0x1C of the object at self+0xB0, compares it with the stamp at
// self+0x918/+0x91C as a magnitude, and either returns early (v0 = the object at self+0x930 when its +0x644 word is 0x64,
// else 1/0 from the thresholds) or builds a record in a 0x550-byte frame with 0x08B47AB8/0x08B47AD4/0x08B47B40, stores
// the stamp and calls 0x08B426A8(self, virtual +0x94 of self, record, 1) and 0x08B47ACC(record).
void func_08B42710(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x550u);
    const u32 source = word(rt, self + 0xB0u);
    const u32 stamp_low = call_virtual(rt, ctx, source, 0x1Cu, {source});
    const u32 stamp_high = given_high(ctx);
    const u32 prev_low = word(rt, self + 0x918u);
    const u32 prev_high = word(rt, self + 0x91Cu);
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
        const u32 previous = word(rt, self + 0x930u);
        if (word(rt, previous + 0x644u) == 0x64u) {
            give(ctx, previous);
            return;
        }
        give(ctx, low_magnitude < 0xBB9u ? 1u : 0u);
        if (high_magnitude != 0u || low_magnitude < 0xBB9u) return;
    }
    call(rt, ctx, 0x08B47AB8u, {frame.at(0u)});
    put(rt, frame.at(0x14u), 2u);
    call(rt, ctx, 0x08B47AD4u, {frame.at(0u), 0x10u});
    const u32 record = call(rt, ctx, 0x08B47B40u, {frame.at(0u), 0u});
    put(rt, record + 8u, stamp_low);
    put(rt, record + 0xCu, stamp_high);
    put(rt, record, 0u);
    put(rt, record + 4u, 0u);
    put(rt, self + 0x918u, stamp_low);
    put(rt, self + 0x91Cu, stamp_high);
    const u32 handler = call_virtual(rt, ctx, self, 0x94u, {self});
    call(rt, ctx, 0x08B426A8u, {self, handler, frame.at(0u), 1u});
    call(rt, ctx, 0x08B47ACCu, {frame.at(0u)});
}

} // namespace st_08B3F980
} // namespace gt::game

GT_DECOMP(0x08B3F980u, gt::game::st_08B3F980::func_08B3F980, gt::ReturnKind::Word);
GT_DECOMP(0x08B40B7Cu, gt::game::st_08B3F980::func_08B40B7C, gt::ReturnKind::Word);
GT_DECOMP(0x08B40C48u, gt::game::st_08B3F980::func_08B40C48, gt::ReturnKind::Word);
GT_DECOMP(0x08B42710u, gt::game::st_08B3F980::func_08B42710, gt::ReturnKind::Word);
