// Structured rewrites of functions from 08AE4518 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sends a 4/9-word message (kind 4, a1-a3 and t0-t3, and the signed half at the target of the word at object+0x24) to
// 0x08AE85E8, which receives the signed half at object+0x1A.
GT_FUNCTION(0x08AE4518u, func_08AE4518, Void, (Game &game, Ptr<Object_08AE3678> object, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    GT_FRAME(0x50u);
    const u32 message = frame.at(0u);
    put(game, message, 0x4u);
    put(game, message + 0x4u, a1);
    const Ptr<s16> target = object->f24;
    put(game, message + 0x8u, static_cast<u32>(*target));
    put(game, message + 0xCu, a2);
    put(game, message + 0x10u, a3);
    put(game, message + 0x14u, a4);
    put(game, message + 0x18u, a5);
    put(game, message + 0x1Cu, a6);
    put(game, message + 0x20u, a7);
    func_08AE85E8(game, static_cast<u32>(object->f1A), message);
}

// Forwards to 0x08AE4814 with a2 = a3, a3 = t0, ... and the stack words moved up when a2 is zero; otherwise answers a2.
GT_FUNCTION(0x08AE493Cu, func_08AE493C, Void, (Game &game, Ptr<Object_08AE3678> a0, u32 a1, u32 flag, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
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
GT_FUNCTION(0x08AE5B50u, func_08AE5B50, Void, (Game &game, Ptr<Object_08AE3678> object, u32 index)) {
    GT_FRAME(0x50u);
    const u32 answer = call_pointer(game, object->f34, {object}).v0;
    const u32 block = frame.at(0u);
    put(game, block, 0xDu);
    put(game, block + 0x4u, index);
    put(game, block + 0x8u, 1u);
    put(game, block + 0xCu, answer);
    func_08AE85E8(game, static_cast<u32>(object->f1A), block);
}

// Calls the object's +0x34 handler twice; returns the second answer.
GT_FUNCTION(0x08AE5BA8u, func_08AE5BA8, Void, (Game &game, Ptr<Object_08AE3678> object, u32 a1)) {
    GT_FRAME(0x10u);
    call_pointer(game, object->f34, {object, a1});
    call_pointer(game, object->f34, {object});
}

// Looks up record a0 (160-byte records, table pointer at 0x08D40978+0x24, count at +0x28) whose +0xC has bit 0 set;
// answers the record, or 0 (first reporting through 0x08AD83B8 when a1 is non-null and 0x08CDFB3C bit 1 is set).
GT_FUNCTION(0x08AE655Cu, func_08AE655C, Word, (Game &game, s32 index, u32 reporter)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AE655C_table> table = pointer_cast<Object_08AE655C_table>(&g_08D40978);
    if (index >= 0) {
        const s32 last = static_cast<s32>(table->f28 - 1u);
        if (!(last < index)) {
            const Ptr<Object_08AE655C_result> record = table->f24 + static_cast<u32>(index) * 160u;
            if ((record->fC & 1u) != 0u) {
                return record;
            }
        }
    }
    if (reporter != 0u && (g_08CDFB3C->f0 & 2u) != 0u) {
        func_08AD83B8(game, g_08CDFB44, text_08C91908, 0x17Cu, text_08C91914);
    }
    return 0u;
}

// Reads the words at +4..+0x20 of the record a1, runs 0x08AE753C on a0 with the +4 word (a2 = 0) and 0x08ADC1CC on the +8
// word; when that answers nonzero, 0x08AE7618 runs with the words (the +0xC one less 0x3E8) and a nonzero answer gets the
// +0x10 word stored at +0x40, then 0x08ADC230 runs on the +8 word. Returns the last call's answer.
GT_FUNCTION(0x08AE7CD8u, func_08AE7CD8, Word, (Game &game, Ptr<Object_08AE753C> object, Ptr<Object_08AE7CD8_1> source)) {
    GT_FRAME(0x30u);
    const u32 f04 = source->f4;
    const u32 f08 = source->f8;
    const u32 f0C = source->fC;
    const u32 f10 = source->f10;
    const u32 f14 = source->f14;
    const u32 f18 = source->f18;
    const u32 f1C = source->f1C;
    const u32 f20 = source->f20;
    func_08AE753C(game, object, f04, 0u);
    const u32 answer = func_08ADC1CC(game, f08);
    if (answer != 0u) {
        const Ptr<Object_08AE740C> result = func_08AE7618(game, object, f04, f08, f0C - 0x3E8u, f14, f18, f1C, f20);
        if (result != 0u) result->f40 = f10;
        return func_08ADC230(game, f08);
    }
    return answer;
}

} // namespace gt::game
