// Structured rewrites of functions from 08AE4518 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sends a 4/9-word message (kind 4, a1-a3 and t0-t3, and the signed half at the target of the word at object+0x24) to
// 0x08AE85E8, which receives the signed half at object+0x1A.
GT_FUNCTION(0x08AE4518u, func_08AE4518, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x50u);
    const u32 message = frame.at(0u);
    put(game, message, 0x4u);
    put(game, message + 0x4u, a1);
    const u32 target = word(game, object + 0x24u);
    put(game, message + 0x8u, static_cast<u32>(s16_at(game, target)));
    put(game, message + 0xCu, a2);
    put(game, message + 0x10u, a3);
    put(game, message + 0x14u, a4);
    put(game, message + 0x18u, a5);
    put(game, message + 0x1Cu, a6);
    put(game, message + 0x20u, a7);
    func_08AE85E8(game, static_cast<u32>(s16_at(game, object + 0x1Au)), message);
}

// Forwards to 0x08AE4814 with a2 = a3, a3 = t0, ... and the stack words moved up when a2 is zero; otherwise answers a2.
GT_FUNCTION(0x08AE493Cu, func_08AE493C, Void, (Game &game, u32 a0, u32 a1, u32 flag, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x20u);
    const u32 stacked_0 = word(game, frame.at(0x20u));
    if (flag != 0u) {
        return;
    }
    const u32 stacked_4 = word(game, frame.at(0x24u));
    const u32 stacked_8 = word(game, frame.at(0x28u));
    const u32 stacked_c = word(game, frame.at(0x2Cu));
    put(game, frame.at(0u), stacked_4);
    put(game, frame.at(0x4u), stacked_8);
    put(game, frame.at(0x8u), stacked_c);
    func_08AE4814(game, a0, a1, a3, a4, a5, a6, a7, stacked_0);
}

// Calls the object's +0x34 handler and sends {0xD, a1, 1, answer} to 0x08AE85E8 with the signed half at object+0x1A.
GT_FUNCTION(0x08AE5B50u, func_08AE5B50, Void, (Game &game, u32 object, u32 index)) {
    Frame frame(game, 0x50u);
    const u32 answer = call_pointer(game, word(game, object + 0x34u), {object}).v0;
    const u32 block = frame.at(0u);
    put(game, block, 0xDu);
    put(game, block + 0x4u, index);
    put(game, block + 0x8u, 1u);
    put(game, block + 0xCu, answer);
    func_08AE85E8(game, static_cast<u32>(s16_at(game, object + 0x1Au)), block);
}

// Calls the object's +0x34 handler twice; returns the second answer.
GT_FUNCTION(0x08AE5BA8u, func_08AE5BA8, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    call_pointer(game, word(game, object + 0x34u), {object, a1});
    call_pointer(game, word(game, object + 0x34u), {object});
}

// Looks up record a0 (160-byte records, table pointer at 0x08D40978+0x24, count at +0x28) whose +0xC has bit 0 set;
// answers the record, or 0 (first reporting through 0x08AD83B8 when a1 is non-null and 0x08CDFB3C bit 1 is set).
GT_FUNCTION(0x08AE655Cu, func_08AE655C, Word, (Game &game, s32 index, u32 reporter)) {
    Frame frame(game, 0x10u);
    const u32 table = 0x08D40978u;
    if (index >= 0) {
        const s32 last = static_cast<s32>(word(game, table + 0x28u) - 1u);
        if (!(last < index)) {
            const u32 record = word(game, table + 0x24u) + static_cast<u32>(index) * 160u;
            if ((word(game, record + 0xCu) & 1u) != 0u) {
                return record;
            }
        }
    }
    if (reporter != 0u && (word(game, 0x08CDFB3Cu) & 2u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB44u), 0x08C91908u, 0x17Cu, 0x08C91914u);
    }
    return 0u;
}

// Reads the words at +4..+0x20 of the record a1, runs 0x08AE753C on a0 with the +4 word (a2 = 0) and 0x08ADC1CC on the +8
// word; when that answers nonzero, 0x08AE7618 runs with the words (the +0xC one less 0x3E8) and a nonzero answer gets the
// +0x10 word stored at +0x40, then 0x08ADC230 runs on the +8 word. Returns the last call's answer.
GT_FUNCTION(0x08AE7CD8u, func_08AE7CD8, Word, (Game &game, u32 object, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 f04 = word(game, source + 4u);
    const u32 f08 = word(game, source + 8u);
    const u32 f0C = word(game, source + 0xCu);
    const u32 f10 = word(game, source + 0x10u);
    const u32 f14 = word(game, source + 0x14u);
    const u32 f18 = word(game, source + 0x18u);
    const u32 f1C = word(game, source + 0x1Cu);
    const u32 f20 = word(game, source + 0x20u);
    func_08AE753C(game, object, f04, 0u);
    const u32 answer = func_08ADC1CC(game, f08);
    if (answer != 0u) {
        const u32 result = func_08AE7618(game, object, f04, f08, f0C - 0x3E8u, f14, f18, f1C, f20);
        if (result != 0u) put16(game, result + 0x40u, f10);
        return func_08ADC230(game, f08);
    }
    return answer;
}

} // namespace gt::game
