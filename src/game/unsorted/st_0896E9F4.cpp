// Structured rewrites of functions from 0896E9F4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0896E9F4 {

using namespace gt::game::structured;

// (a0 = self, a1 = stream): reads a text (string) from the stream through its virtual +8 (vtable = *stream), drops the
// temporary text, and stores at self + 0x70 the float 1.0f when the text word at frame+4 is zero, else 0.0f.
void func_0898564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 text_object = frame.at(8u);
    const u32 data = frame.at(0xCu);
    const u32 vtable = word(rt, stream);
    const u32 reader = word(rt, vtable + 8u);
    put(rt, data, 0x08D74FD0u + 0xCu);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), text);
    put(rt, text_object, 0x08CCD978u);
    call_pointer(rt, ctx, reader, {stream, text_object});
    const u32 payload = word(rt, data);
    put(rt, text_object, 0x08CCD990u);
    const u32 owner = payload - 0xCu;
    if (owner != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {payload - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {owner, frame.at(0u)});
        }
    }
    const u32 flag = word(rt, text);
    const float value = flag == 0u ? 1.0f : 0.0f;
    put_float(rt, self + 0x70u, value);
    give(ctx, flag);
    give_float(ctx, value);
}

// Splits the text read from the reader's stream (reader+0x12C) into lines stored in the slot array at reader+0x228,
// advancing the line counters at +0x220/+0x224; returns the number of lines that advanced them (0 when the stream is
// missing or empty).
void func_08990A1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    GuestFrame frame(ctx, 0x150u);
    const u32 slot_index = frame.at(0x18u);
    const u32 string_holder = frame.at(0x10u);
    const u32 line_holder = frame.at(0xCu);
    const u32 final_holder = frame.at(8u);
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
    const u32 length = call(rt, ctx, 0x08A39BE0u, {stream, frame.at(0x1Cu), 0x101u});
    if (static_cast<s32>(length) <= 0) {
        give(ctx, 0u);
        return;
    }
    put8(rt, frame.at(0x1Cu + length), 0u);
    u32 lines = 0u;
    const u32 index = word(rt, reader + 0x224u);
    if (index != word(rt, reader + 0x220u)) {
        put(rt, slot_index, 0xFFFFFFFFu);
        put(rt, slot_index, index);
        call(rt, ctx, 0x0898D9E8u, {reader, slot_index, 0x80u, 0xFFFFFFFFu});
    } else {
        put(rt, line_holder, 0x08D74FDCu);
        call(rt, ctx, 0x08B855E0u, {reader + 0x228u + index * 4u, line_holder});
        release_holder(word(rt, line_holder), frame.at(3u));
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
            u32 end = position;
            while (end < stream_length && s8_at(rt, frame.at(0x1Cu + end)) != '\n') ++end;
            const u32 slot = reader + 0x228u + word(rt, slot_index) * 4u;
            if (end < stream_length) {
                put8(rt, frame.at(0x1Cu + end), 0u);
                call(rt, ctx, 0x08B85EB8u, {string_holder, frame.at(0x1Cu) + start, frame.at(5u)});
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
                call(rt, ctx, 0x08B85EB8u, {final_holder, frame.at(0x1Cu) + start, frame.at(4u)});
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

// Length of the curve 0x08996A18 evaluates for `self`, summed over 8 chords at t = 0.125 .. 1.0.
// The total is stored at self + 0x20 and returned in f0.
void func_08996CBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x60u);
    const u32 end_point = frame.at(0u);
    const u32 end_delta = frame.at(8u);
    const u32 delta = frame.at(0x10u);
    const u32 previous = frame.at(0x18u);
    const u32 point = frame.at(0x20u);
    put_float(rt, self + 0x20u, 0.0f);
    call(rt, ctx, 0x08996A18u, {previous, self}, {0.0f});
    float t = 0.0f;
    float total = 0.0f;
    for (u32 segment = 0u; segment < 7u; ++segment) {
        t += 0.125f;
        call(rt, ctx, 0x08996A18u, {point, self}, {t});
        const u32 y = word(rt, point + 4u);
        const u32 x = word(rt, point);
        put(rt, delta + 4u, y);
        put(rt, delta, x);
        const float accumulated = float_at(rt, self + 0x20u);
        call(rt, ctx, 0x08B4AC30u, {delta, delta, previous});
        const float squared = call_float(rt, ctx, 0x08B4A708u, {delta});
        const float length = std::sqrt(squared);
        const u32 next_x = word(rt, point);
        const u32 next_y = word(rt, point + 4u);
        put(rt, previous, next_x);
        put(rt, previous + 4u, next_y);
        total = accumulated + length;
        put_float(rt, self + 0x20u, total);
    }
    call(rt, ctx, 0x08996A18u, {end_point, self}, {1.0f});
    const u32 end_x = word(rt, end_point);
    const u32 end_y = word(rt, end_point + 4u);
    put(rt, end_delta, end_x);
    put(rt, end_delta + 4u, end_y);
    call(rt, ctx, 0x08B4AC30u, {end_delta, end_delta, previous});
    const float squared = call_float(rt, ctx, 0x08B4A708u, {end_delta});
    const float length = total + std::sqrt(squared);
    put_float(rt, self + 0x20u, length);
    give_float(ctx, length);
}

} // namespace st_0896E9F4
} // namespace gt::game

GT_DECOMP(0x0898564Cu, gt::game::st_0896E9F4::func_0898564C, gt::ReturnKind::Word);
GT_DECOMP(0x08990A1Cu, gt::game::st_0896E9F4::func_08990A1C, gt::ReturnKind::Word);
GT_DECOMP(0x08996CBCu, gt::game::st_0896E9F4::func_08996CBC, gt::ReturnKind::Float);
