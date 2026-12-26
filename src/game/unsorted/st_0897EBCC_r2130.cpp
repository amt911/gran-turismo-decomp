// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0897EBCC_r2130 {

using namespace gt::game::structured;

// Script-binding setup on the object a0: builds a helper object through the virtual at +0x108, swaps the object's +0x38
// holder for a retained new one (0x08965B18), then registers the script names (0x08B8850C, 0x08B87108, 0x08BEEBB4,
// 0x08B878E8) with their handlers.
void func_0897EBCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 helper = frame.at(4u);
    const u32 scratch = frame.at(1u);

    // The helper object: the virtual +0x108 (looked up before the helper is built) runs on it.
    const u32 method = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {helper, 0x08CA3400u, scratch});
    call(rt, ctx, method, {self, helper});

    // Tear down the object at frame + 4 (the helper's previous content), unless it is the sentinel.
    const u32 object = word(rt, helper);
    const u32 node = object - 0xCu;
    if (node != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {object - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
    }

    // The new holder (retained when there is one) replaces the one at +0x38, which is released when there is one.
    const u32 replacement = call(rt, ctx, 0x08965B18u);
    if (replacement != 0u) call(rt, ctx, 0x08A5BA08u, {replacement});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, replacement);

    // Name/handler registrations, in the order of the original.
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0898307Cu});
    auto bind = [&](u32 name, u32 handler) { call(rt, ctx, 0x08B87108u, {self, name, handler}); };
    auto bind_ee = [&](u32 name, u32 handler) { call(rt, ctx, 0x08BEEBB4u, {self, name, 0u, handler}); };
    auto bind2 = [&](u32 name, u32 first, u32 second) { call(rt, ctx, 0x08B878E8u, {self, name, first, second}); };
    bind(0x08CA3498u, 0x0897E9E0u);
    bind(0x08CA34A0u, 0x0897E994u);
    bind_ee(0x08CA34A8u, 0x0897F474u);
    bind2(0x08CA34ACu, 0x0897FDE0u, 0x0897F54Cu);
    bind2(0x08CA34B4u, 0x0897E2D0u, 0x0897E2D8u);
    bind2(0x08CA34BCu, 0x0897FEBCu, 0x0897FEBCu);
    bind2(0x08CA33C8u, 0x0897FFA4u, 0x0897FFA4u);
    bind(0x08CA34C8u, 0x0897E948u);
    bind(0x08CA34D4u, 0x0897E8DCu);
    bind2(0x08CA34E0u, 0x089800E8u, 0x089800E8u);
    bind2(0x08CA34F0u, 0x089801B4u, 0x089801B4u);
    bind2(0x08CA3500u, 0x08980280u, 0x08980280u);
    bind2(0x08CA350Cu, 0x0898037Cu, 0x0898037Cu);
    bind(0x08CA3518u, 0x08980470u);
    bind2(0x08CA3524u, 0x089804F8u, 0x089804F8u);
    bind2(0x08CA352Cu, 0x0898060Cu, 0x0898060Cu);
    bind2(0x08CA3534u, 0x0898071Cu, 0x0898071Cu);
    bind2(0x08CA353Cu, 0x08980870u, 0x08980870u);
    bind2(0x08CA354Cu, 0x0898097Cu, 0x0898097Cu);
    bind2(0x08CA3560u, 0x08980A84u, 0x08980A84u);
    bind2(0x08CA3574u, 0x08980B8Cu, 0x08980B8Cu);
    bind2(0x08CA3580u, 0x08980C94u, 0x08980C94u);
    bind2(0x08CA358Cu, 0x08980D9Cu, 0x08980D9Cu);
    bind2(0x08CA3598u, 0x08980E98u, 0x08980E98u);
    bind2(0x08CA35A0u, 0x08980F94u, 0x08980F94u);
    bind2(0x08CA35A8u, 0x08981120u, 0x08981120u);
    bind2(0x08CA35B0u, 0x08981230u, 0x08981230u);
    bind2(0x08CA35C4u, 0x08981334u, 0x08981334u);
    bind2(0x08CA35D8u, 0x08981438u, 0x08981438u);
    bind2(0x08CA35E8u, 0x0898152Cu, 0x0898152Cu);
    bind2(0x08CA35F8u, 0x08981620u, 0x08981620u);
    bind2(0x08CA3600u, 0x08981718u, 0x08981718u);
    bind2(0x08CA3608u, 0x08981810u, 0x08981810u);
    bind2(0x08CA3618u, 0x08981904u, 0x08981904u);
    bind2(0x08CA3628u, 0x08981A28u, 0x08981A28u);
    bind2(0x08CA3638u, 0x08981B28u, 0x08981B28u);
    bind2(0x08CA3648u, 0x08981C1Cu, 0x08981C1Cu);
    bind2(0x08CA3658u, 0x08981D40u, 0x08981D40u);
    bind2(0x08CA3668u, 0x08981E40u, 0x08981E40u);
    bind2(0x08CA3674u, 0x08981F34u, 0x08981F34u);
    bind2(0x08CA3684u, 0x0898203Cu, 0x0898203Cu);
    bind(0x08CA3690u, 0x0897E884u);
}

} // namespace st_0897EBCC_r2130
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0897EBCC_r2130;

// Reads up to 0x100 bytes from the reader's stream (reader+0x12C) into a stack buffer, splits them into lines at '\n'
// and stores each line's string in the slot array at reader+0x228, advancing the counters at +0x224/+0x220;
// returns the number of lines stored (0 when the stream is missing or the read fails).
GT_FUNCTION(0x08990A1Cu, func_08990A1C, Word, (Game &game, u32 reader)) {
    Frame frame(game, 0x150u);
    const u32 buffer = frame.at(0x1Cu);
    const u32 slot_index = frame.at(0x18u);
    const u32 string_holder = frame.at(0x10u);
    const u32 line_holder = frame.at(0xCu);
    const u32 final_holder = frame.at(8u);
    const u32 first_holder = frame.at(0x14u);
    // Drops the string a holder holds: the static empty string 0x08D74FD0 needs no release.
    const auto release_holder = [&](u32 holder, u32 flag) {
        if (holder - 0xCu != 0x08D74FD0u &&
            static_cast<s32>(func_08B60804(game, holder - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, holder - 0xCu);
    };
    const u32 stream = word(game, reader + 0x12Cu);
    if (stream == 0u) {
        return 0u;
    }
    const u32 stream_length = word(game, stream + 0x20u);
    const u32 length = func_08A39BE0(game, stream, buffer, 0x101u);
    if (static_cast<s32>(length) <= 0) {
        return 0u;
    }
    u32 lines = 0u;
    const u32 index = word(game, reader + 0x224u);
    const u32 limit = word(game, reader + 0x220u);
    put8(game, buffer + length, 0u);
    put(game, slot_index, 0xFFFFFFFFu);
    if (index != limit) {
        put(game, slot_index, index);
        func_0898D9E8(game, reader, slot_index, 0x80u, 0xFFFFFFFFu);
    } else {
        put(game, first_holder, 0x08D74FDCu);
        func_08B855E0(game, reader + 0x228u + index * 4u, first_holder);
        release_holder(word(game, first_holder), frame.at(3u));
        const u32 current = word(game, reader + 0x224u);
        put8(game, reader + 0x428u + current, 1u);
        put(game, slot_index, current);
        func_0898D9E8(game, reader, reader + 0x224u, 0x80u, 1u);
        if (word(game, reader + 0x224u) == word(game, reader + 0x220u))
            func_0898D9E8(game, reader, reader + 0x220u, 0x80u, 1u);
        lines = 1u;
    }
    if (static_cast<s32>(stream_length) > 0) {
        u32 start = 0u;
        u32 position = 0u;
        do {
            // The byte at stream_length is looked at too: a '\n' there still ends a line.
            u32 end = position;
            s32 letter = s8_at(game, buffer + end);
            while (letter != '\n' && signed_of(end) < signed_of(stream_length)) letter = s8_at(game, buffer + ++end);
            const u32 slot = reader + 0x228u + word(game, slot_index) * 4u;
            if (letter == '\n') {
                put8(game, buffer + end, 0u);
                func_08B85EB8(game, string_holder, buffer + start, frame.at(5u));
                func_08B89054(game, slot, string_holder);
                release_holder(word(game, string_holder), frame.at(2u));
                put(game, line_holder, 0x08D74FDCu);
                func_08B855E0(game, reader + 0x228u + word(game, reader + 0x224u) * 4u, line_holder);
                release_holder(word(game, line_holder), frame.at(1u));
                const u32 current = word(game, reader + 0x224u);
                put8(game, reader + 0x428u + current, 1u);
                put(game, slot_index, current);
                func_0898D9E8(game, reader, reader + 0x224u, 0x80u, 1u);
                if (word(game, reader + 0x224u) == word(game, reader + 0x220u))
                    func_0898D9E8(game, reader, reader + 0x220u, 0x80u, 1u);
                lines += 1u;
            } else {
                func_08B85EB8(game, final_holder, buffer + start, frame.at(4u));
                func_08B89054(game, slot, final_holder);
                release_holder(word(game, final_holder), frame.at(0u));
            }
            position = end + 1u;
            if (!(static_cast<s32>(position) < static_cast<s32>(stream_length))) break;
            start = position;
        } while (true);
    }
    return lines;
}

} // namespace gt::game

GT_DECOMP(0x0897EBCCu, gt::game::st_0897EBCC_r2130::func_0897EBCC, gt::ReturnKind::Word);
