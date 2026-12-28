// Structured rewrites of functions from 08B6D6B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B6.hpp"
#include "gt/types/08B7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B6D6B4 {

using namespace gt::game::structured;

} // namespace st_08B6D6B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B6D6B4;

// (a, b, c, d): stores the four words in the frame, converts (a, b) into sp + 0x10 and (c, d) into sp + 0x28 with
// 0x08B72314, flips sp + 0x2C, combines the two with 0x08B70F70 into sp + 0x40 and hands the result to 0x08B72030.
GT_FUNCTION(0x08B712B0u, func_08B712B0, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    GT_FRAME(0x70u);
    GT_LOCAL(Object_08B72314, local_0, 0u);
    GT_LOCAL(Object_08B72314, local_8, 8u);
    GT_LOCAL(Object_08B70F70, local_10, 0x10u);
    GT_LOCAL(Object_08B70F70, local_28, 0x28u);
    GT_LOCAL(Object_08B70F70, local_40, 0x40u);
    local_0.f0 = a0;
    local_0.f4 = a1;
    local_8.f0 = a2;
    local_8.f4 = a3;
    func_08B72314(game, &local_0, pointer_cast<Object_08B72314_1>(&local_10));
    func_08B72314(game, &local_8, pointer_cast<Object_08B72314_1>(&local_28));
    local_28.f4 = local_28.f4 ^ 1u;
    const Ptr<Object_08B70F70> result = func_08B70F70(game, &local_10, &local_28, &local_40);
    return func_08B72030(game, result);
}

// Builds a 0x20-byte record at sp (a0, a1, a2, t0, t1 in the words at +0, +4, +8, +0x10, +0x14) and passes it to 0x08B72030.
GT_FUNCTION(0x08B71E98u, func_08B71E98, DoubleWord, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32 a4, u32 a5)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08B70F70, local_0, 0u);
    local_0.f0 = a0;
    local_0.f4 = a1;
    local_0.f8 = a2;
    local_0.f10 = a4;
    local_0.f14 = a5;
    return func_08B72030(game, &local_0);
}

// (record, out): clears a 0x4E8-byte frame buffer with memset, sets the buffer's +0x4D0 to record + 1, runs 0x08B7394C on
// the buffer and its 0x4E8 record; returns 0 when that fails or the record kind is 2; else walks the 8-byte entries from
// sp + 0x4EC to sp + 0xE84 into out (bytes at +0x4E0, words at +0x10) and copies the record's fields into out; returns out.
GT_FUNCTION(0x08B73CB8u, func_08B73CB8, Word, (Game &game, u32 record, Ptr<Object_08B73CB8_1> out)) {
    GT_FRAME(0xEC0u);
    GT_LOCAL(Object_08B63574_1, local_0, 0u);
    gt_libc_memset(game, pointer_cast<u8>(&local_0), 0u, 0x4E8u);
    local_0.f4D0 = record + 1u;
    const u32 failed = func_08B7394C(game, &local_0, frame.at(0x4E8u));
    const u32 kind = word(game, frame.at(0xE90u));
    if (failed != 0u || kind == 2u) {
        return 0u;
    }
    const u32 end = frame.at(0xE84u);
    u32 source = frame.at(0x4ECu);
    u32 cell = out;
    u32 slot = out;
    do {
        const u32 flag = u8_at(game, source);
        put8(game, cell + 0x4E0u, flag);
        if (flag == 1u || flag == 2u) put(game, slot + 0x10u, word(game, source - 4u));
        else put(game, slot + 0x10u, 0u);
        source += 8u;
        cell += 1u;
        slot += 4u;
    } while (source != end);
    out->f8 = word(game, frame.at(0xE84u));
    out->f4DC = word(game, frame.at(0xE88u));
    out->f4DE = word(game, frame.at(0xEA4u));
    out->fC = local_0.f4E4;
    out->f4 = word(game, frame.at(0xEACu));
    return out;
}

} // namespace gt::game

