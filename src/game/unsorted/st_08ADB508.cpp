// Structured rewrites of functions from 08ADB508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADB508 {

using namespace gt::game::structured;

// Builds a stack array of (word at 0x08D4069C) words rounded up to 16 bytes, fills it with 0x08ADE2B4(buffer, 0) (which
// returns the count) and hands buffer, count, self to 0x08ADFD8C, all under 0x08AEB808 / 0x08AEB82C.
void func_08ADFFF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u);
    const u32 buffer = frame.alloca_bytes(word(rt, 0x08D4069Cu) * 4u, 0xFu, 4);
    const u32 count = call(rt, ctx, 0x08ADE2B4u, {buffer, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADFD8Cu, {buffer, count, self});
}

} // namespace st_08ADB508
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADB508;

// Decodes the arithmetic-coded string at a1 into the length table at a0: bytes below 0x81 end a run; otherwise the low
// seven bits index the signed-byte pair at 0x08CDFB84 (destination, bit count) and the value after the byte is base-128
// digits up to a byte with the high bit set, or for kind 4 the run of non-negative bytes starting there (the cursor).
// Destination >= 0 sets bit 1<<count of the word before entry `destination` and stores the value at entry + count.
GT_FUNCTION(0x08ADDBE8u, func_08ADDBE8, Void, (Game &game, u32 table, u32 cursor)) {
    constexpr u32 kRecords = 0x08CDFB84u;
    u32 key = u8_at(game, cursor);
    if (key < 0x81u) {  return; }  // the sltiu test's 1
    for (;;) {
        const u32 index = key & 0x7Fu;
        ++cursor;
        u32 value = 0u;
        if (index == 4u) {
            value = cursor;
            while (s8_at(game, cursor) >= 0) ++cursor;
        } else {
            u32 digit = u8_at(game, cursor);
            while (s8_at(game, cursor) >= 0) {
                ++cursor;
                const u32 next = u8_at(game, cursor);
                value = (value << 7) | digit;
                digit = next;
            }
        }
        const u32 record = kRecords + index * 2u;
        const s32 destination = s8_at(game, record);
        const s32 count = s8_at(game, record + 1u);
        if (destination >= 0) {
            const u32 slot = table + static_cast<u32>(destination) * 4u;
            put(game, slot - 4u, word(game, slot - 4u) | (1u << (count & 31)));
            put(game, table + static_cast<u32>(destination + count) * 4u, value);
        }
        key = u8_at(game, cursor);
        if (key < 0x81u) {  return; }
    }
}

// (self, flag, f12 = float): with 0 < f12 runs 0x08AE0EB0(self, 0, 1). Otherwise 0x08AD97CC() decides whether to mark; if
// not, 0x08AEB954() and 0x08AD9798() must differ, else a negative halfword +0x22 ends through 0x08ADE0E4(self, flag) and
// a non-negative one marks. Marking sets bit 0x10 (when flag is set) and bit 2 of the two bytes at +0x8A under
// 0x08AEB808 / 0x08AEB82C.
GT_FUNCTION(0x08ADF670u, func_08ADF670, Word, (Game &game, u32 self, u32 flag, float value)) {
    Frame frame(game, 0x10u);
    if (0.0f < value) {
        return func_08AE0EB0(game, self, 0u, 1u, value);
    }
    const s32 field = s16_at(game, self + 0x22u);
    if (field >= 0) func_08ADAFAC(game, static_cast<u32>(field), 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u);
    bool marks = func_08AD97CC(game) != 0u;
    if (!marks) {
        const u32 first = func_08AEB954(game);
        const u32 second = func_08AD9798(game);
        if (first != second) marks = true;
        else if (s16_at(game, self + 0x22u) >= 0) marks = true;
        else {
            return func_08ADE0E4(game, self, flag);
              // v0 = the halfword the test left
        }
    }
    const u32 bits = self + 0x8Au;
    if (flag != 0u && (u8_at(game, bits + 1u) & 0x10u) == 0u) {
        func_08AEB808(game);
        put8(game, self + 0x8Au, u8_at(game, self + 0x8Au) | 0x10u);
        put8(game, bits + 1u, u8_at(game, bits + 1u) | 0x10u);
        func_08AEB82C(game);
    }
    if ((u8_at(game, bits + 1u) & 2u) == 0u) {
        func_08AEB808(game);
        put8(game, self + 0x8Au, u8_at(game, self + 0x8Au) | 2u);
        put8(game, bits + 1u, u8_at(game, bits + 1u) | 2u);
        return func_08AEB82C(game);
    } else {
        return 2u;  // the tested bit, left in v0
    }
}

} // namespace gt::game

GT_DECOMP(0x08ADFFF4u, gt::game::st_08ADB508::func_08ADFFF4, gt::ReturnKind::Word);
