// Structured rewrites of functions from 0897EBCC on, in address order (each was a register-style body before; same address, same behaviour).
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

// Reads up to 0x100 bytes from the reader's stream (reader+0x12C) into a stack buffer, splits them into lines at '\n'
// and stores each line's string in the slot array at reader+0x228, advancing the counters at +0x224/+0x220;
// returns the number of lines stored (0 when the stream is missing or the read fails).
void func_08990A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    GuestFrame frame(ctx, 0x150u);
    const u32 buffer = frame.at(0x1Cu);
    const u32 slot_index = frame.at(0x18u);
    const u32 string_holder = frame.at(0x10u);
    const u32 line_holder = frame.at(0xCu);
    const u32 final_holder = frame.at(8u);
    const u32 first_holder = frame.at(0x14u);
    // Drops the string a holder holds: the static empty string 0x08D74FD0 needs no release.
    const auto release_holder = [&](u32 holder, u32 flag) {
        if (holder - 0xCu != 0x08D74FD0u &&
            static_cast<s32>(call(rt, ctx, 0x08B60804u, {holder - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {holder - 0xCu, flag});
    };
    const u32 stream = word(rt, reader + 0x12Cu);
    if (stream == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 stream_length = word(rt, stream + 0x20u);
    const u32 length = call(rt, ctx, 0x08A39BE0u, {stream, buffer, 0x101u});
    if (static_cast<s32>(length) <= 0) {
        give(ctx, 0u);
        return;
    }
    u32 lines = 0u;
    const u32 index = word(rt, reader + 0x224u);
    const u32 limit = word(rt, reader + 0x220u);
    put8(rt, buffer + length, 0u);
    put(rt, slot_index, 0xFFFFFFFFu);
    if (index != limit) {
        put(rt, slot_index, index);
        call(rt, ctx, 0x0898D9E8u, {reader, slot_index, 0x80u, 0xFFFFFFFFu});
    } else {
        put(rt, first_holder, 0x08D74FDCu);
        call(rt, ctx, 0x08B855E0u, {reader + 0x228u + index * 4u, first_holder});
        release_holder(word(rt, first_holder), frame.at(3u));
        const u32 current = word(rt, reader + 0x224u);
        put8(rt, reader + 0x428u + current, 1u);
        put(rt, slot_index, current);
        call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x224u, 0x80u, 1u});
        if (word(rt, reader + 0x224u) == word(rt, reader + 0x220u))
            call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x220u, 0x80u, 1u});
        lines = 1u;
    }
    if (static_cast<s32>(stream_length) > 0) {
        u32 start = 0u;
        u32 position = 0u;
        do {
            // The byte at stream_length is looked at too: a '\n' there still ends a line.
            u32 end = position;
            s32 letter = s8_at(rt, buffer + end);
            while (letter != '\n' && signed_of(end) < signed_of(stream_length)) letter = s8_at(rt, buffer + ++end);
            const u32 slot = reader + 0x228u + word(rt, slot_index) * 4u;
            if (letter == '\n') {
                put8(rt, buffer + end, 0u);
                call(rt, ctx, 0x08B85EB8u, {string_holder, buffer + start, frame.at(5u)});
                call(rt, ctx, 0x08B89054u, {slot, string_holder});
                release_holder(word(rt, string_holder), frame.at(2u));
                put(rt, line_holder, 0x08D74FDCu);
                call(rt, ctx, 0x08B855E0u, {reader + 0x228u + word(rt, reader + 0x224u) * 4u, line_holder});
                release_holder(word(rt, line_holder), frame.at(1u));
                const u32 current = word(rt, reader + 0x224u);
                put8(rt, reader + 0x428u + current, 1u);
                put(rt, slot_index, current);
                call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x224u, 0x80u, 1u});
                if (word(rt, reader + 0x224u) == word(rt, reader + 0x220u))
                    call(rt, ctx, 0x0898D9E8u, {reader, reader + 0x220u, 0x80u, 1u});
                lines += 1u;
            } else {
                call(rt, ctx, 0x08B85EB8u, {final_holder, buffer + start, frame.at(4u)});
                call(rt, ctx, 0x08B89054u, {slot, final_holder});
                release_holder(word(rt, final_holder), frame.at(0u));
            }
            position = end + 1u;
            if (!(static_cast<s32>(position) < static_cast<s32>(stream_length))) break;
            start = position;
        } while (true);
    }
    give(ctx, lines);
}

} // namespace st_0897EBCC_r2130
} // namespace gt::game

GT_DECOMP(0x0897EBCCu, gt::game::st_0897EBCC_r2130::func_0897EBCC, gt::ReturnKind::Word);
GT_DECOMP(0x08990A1Cu, gt::game::st_0897EBCC_r2130::func_08990A1C, gt::ReturnKind::Word);
