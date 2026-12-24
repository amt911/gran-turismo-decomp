// Structured rewrites of functions from 088DD144 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DD144 {

using namespace gt::game::structured;

// Sets up the car and screen of entry a1 of race a0: a2 is the kind passed to the info builder (replaced for start type 2),
// a3 (byte) skips the on-screen updates and t0 (byte) skips the last view notification.
void func_088DD144(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    u32 kind = argument(ctx, 2);
    const u32 hidden = argument(ctx, 3) & 0xFFu;
    const u32 quiet = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0xA0u);
    const u32 car = word(rt, self + 0xC0u) + index * 760u;
    put(rt, frame.at(0x58u), hidden);
    call(rt, ctx, 0x088E7F1Cu, {car});
    put(rt, frame.at(0x5Cu), quiet);
    if (call(rt, ctx, 0x088E8920u, {car, hidden}) == 0u) return;

    const u32 race = self + 4u;
    u32 mode = call(rt, ctx, guest::start_type, {race});
    const u32 entry = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    put(rt, frame.at(0x54u), entry);
    const u32 is_one = word(rt, car + 0x1Cu) == 1u ? 1u : 0u;
    u32 full = 1u;
    if (call(rt, ctx, guest::race_type, {race}) != 0u) {
        full = u8_at(rt, word(rt, self + 0x130u) + 0x18u) != 0u ? 1u : 0u;
    }
    put(rt, frame.at(0x50u), is_one);
    if (is_one != 0u) {
        const u32 source = word(rt, self + 0x640u);
        if (source != 0u && call_wide(rt, ctx, 0x088E4860u, {source, index}) != 0u) full = 1u;
    }
    const u32 info = frame.at(0x24u);
    const u32 info_2 = frame.at(0x30u);
    call(rt, ctx, 0x088D2F9Cu, {info});
    s32 laps = 0;
    if (is_one == 0u || full != 0u) {
        mode = call(rt, ctx, guest::start_type, {race});
        if (mode == 2u && call(rt, ctx, guest::race_type, {race}) == 1u) {
            mode = call(rt, ctx, 0x088DB2C8u, {self, index}) == 0u ? 1u : 2u;
        }
        if (mode == 0u || mode == 10u || mode == 13u || mode == 14u) {
            call(rt, ctx, 0x088E8A44u, {car, 1u});
        } else if (mode == 2u) {
            call(rt, ctx, 0x088E8A44u, {car, 3u});
            kind = call(rt, ctx, 0x088E7F14u, {car});
        } else {
            call(rt, ctx, 0x088E8A44u, {car, 7u});
        }
        call(rt, ctx, 0x088D414Cu, {frame.at(0u), word(rt, self + 0x620u), kind, mode});
        call(rt, ctx, 0x088D2FC8u, {info, frame.at(0u)});
        laps = s32_at(rt, frame.at(0x40u));
        call(rt, ctx, 0x088E7FA4u, {car, info, info_2});
    } else {
        call(rt, ctx, 0x088E7FECu, {car, info, info_2});
    }
    call(rt, ctx, 0x088E8CC0u, {car});
    put8(rt, word(rt, self + 0x598u) + index * 8u, 1u);
    if (hidden == 0u) {
        const u32 view = word(rt, self + 0x148u);
        call_virtual(rt, ctx, view, 0x24u, {view, index});
    }

    const u32 screen = word(rt, self + 0x130u);
    const u32 cars = word(rt, self + 0xC0u);
    const u32 view = word(rt, self + 0x148u);
    const s32 other = s8_at(rt, index + screen + 0x54u);
    const u32 view_table = word(rt, view);
    const u32 other_state = word(rt, static_cast<u32>(other) * 760u + cars + 0x1Cu);
    const u32 pick = call(rt, ctx, 0x088DD0E4u, {self, index});
    const u32 other_is_one = other_state == 1u ? 1u : 0u;
    call(rt, ctx, word(rt, view_table + 0x30u),
         {view, index, info, info_2, other_is_one, pick, entry, word(rt, self + 0x5D0u)});

    if (mode != 12u && laps > 0) {
        const u32 board = word(rt, self + 0x14Cu);
        const float shown_speed = float_at(rt, frame.at(0x3Cu));
        const s32 limit = signed_of(call_virtual(rt, ctx, board, 0x34u, {board, index}, {shown_speed}));
        if (limit > 0) laps = limit < laps ? limit : laps;
        const float speed = static_cast<float>(laps) * float_of(0x3E8E38E4u);
        const u32 target = word(rt, self + 0x148u);
        call_virtual(rt, ctx, target, 0x44u, {target, index}, {speed});
    }
    const u32 found = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    if (found != 0u) put(rt, found + 0x10u, 0u);
    const u32 sound = word(rt, car + 0xCu);
    call(rt, ctx, 0x088DA704u, {self, index});
    call(rt, ctx, 0x088DA74Cu, {self, index});
    if (s32_at(rt, car + 0x1FCu) < -1) {
        call_virtual(rt, ctx, sound, 0x60u, {sound});
        call(rt, ctx, 0x088DA964u, {self, index});
    }
    const u32 clock_source = word(rt, self + 0x14u);
    const u32 timer = word(rt, self + 0x618u);
    const u32 clock = call(rt, ctx, 0x088FE518u, {clock_source});
    const float level = float_at(rt, frame.at(0x3Cu));
    u32 running = 1u;
    if (call(rt, ctx, guest::race_type, {race}) != 1u) {
        running = call(rt, ctx, guest::race_type, {race}) == 2u ? 1u : 0u;
    }
    call(rt, ctx, 0x088E9054u, {car, timer, clock, running}, {level});

    if (hidden == 0u) {
        const u32 board = word(rt, self + 0x14Cu);
        call_virtual(rt, ctx, board, 8u, {board, index});
        const u32 overlay = word(rt, self + 0x5CCu);
        if (overlay != 0u) call_virtual(rt, ctx, overlay, 0x14u, {overlay, index});
    }
    if (word(rt, self + 0x5CCu) != 0u) {
        u32 penalty = call(rt, ctx, guest::penalty_level, {race});
        const u32 target = call(rt, ctx, 0x088DA588u, {self, index});
        if (is_one != 0u || target == 0u || call_virtual(rt, ctx, target, 0x58u, {target}) == 0u) penalty = 0u;
        const u32 overlay = word(rt, self + 0x5CCu);
        call_virtual(rt, ctx, overlay, 0x28u, {overlay, index, penalty});
        const u32 again = word(rt, self + 0x5CCu);
        call_virtual(rt, ctx, again, 0x20u, {again, index});
    }
    const u32 clock_owner = word(rt, self + 0x14u);
    const u32 count = call(rt, ctx, 0x088DAA84u, {self});
    call(rt, ctx, 0x088E8C88u, {car, clock_owner, index, count});
    if (call(rt, ctx, 0x088D5D34u, {race}) != 0xFFFFFFFFu) {
        const u64 time = call_wide(rt, ctx, 0x088D9C70u, {self});
        call(rt, ctx, 0x088E84B8u, {car, 0u, static_cast<u32>(time), static_cast<u32>(time >> 32)});
    }
    const u32 marker = word(rt, self + 0x134u);
    if (marker != 0u && hidden == 0u) {
        const u32 table = word(rt, marker);
        const u32 field_C = word(rt, car + 0xCu);
        const u32 function = word(rt, table + 0x10u);
        give(ctx, table);
        call(rt, ctx, function, {marker, index, is_one, field_C, entry});
    }
    const u32 driver = call(rt, ctx, 0x088DA588u, {self, index});
    if (driver != 0u && call(rt, ctx, 0x088DC858u, {self, index}) == 0u &&
        call_virtual(rt, ctx, driver, 0x58u, {driver}) != 0u) {
        const u32 audio = call(rt, ctx, 0x088CBFD4u);
        call(rt, ctx, 0x088CB3A4u, {audio});
    }
    if (call(rt, ctx, 0x088DA0BCu, {self}) == 0u || quiet != 0u) return;
    const u32 view_now = word(rt, self + 0x148u);
    const u32 state = word(rt, car + 0x1Cu);
    const u32 table = word(rt, view_now);
    const u32 state_is_one = state == 1u ? 1u : 0u;
    const u32 function = word(rt, table + 0x3Cu);
    give(ctx, table);
    call(rt, ctx, function, {view_now, index, state_is_one, driver});
}

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
void func_088F3140(Runtime &rt, AllegrexContext &ctx) {
    const u32 system = argument(ctx, 0);
    const u32 particle = argument(ctx, 1);
    GuestFrame frame(ctx, 0x60u);
    const u32 record = word(rt, system + 4u) + (word(rt, particle + 0xCu) << 6);
    const u32 colour = call(rt, ctx, 0x088F3084u, {system, particle});
    const float angle = float_at(rt, record + 0x14u);
    const u32 frame_index = u8_at(rt, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    call(rt, ctx, 0x08B580F0u, {low_slot, high_slot}, {angle});
    const float low = float_at(rt, low_slot);
    const float high = float_at(rt, high_slot);
    const float size = float_at(rt, record + 8u);
    const float x = float_at(rt, particle);
    const float y = float_at(rt, particle + 4u);
    const float z = float_at(rt, particle + 8u);
    const float sum = psp_mul(size, high + low);
    const float difference = psp_mul(high - low, size);
    const u32 corners = frame.at(8u);
    put_float(rt, corners, difference + x);
    put_float(rt, corners + 0x4u, sum + y);
    put_float(rt, corners + 0x8u, z);
    put_float(rt, corners + 0xCu, x - sum);
    put_float(rt, corners + 0x10u, difference + y);
    put_float(rt, corners + 0x14u, z);
    put_float(rt, corners + 0x18u, sum + x);
    put_float(rt, corners + 0x1Cu, y - difference);
    put_float(rt, corners + 0x20u, z);
    put_float(rt, corners + 0x24u, x - difference);
    put_float(rt, corners + 0x28u, y - sum);
    put_float(rt, corners + 0x2Cu, z);
    put_float(rt, corners + 0x30u, z);
    put_float(rt, corners + 0x34u, z);
    call(rt, ctx, 0x088F2F90u, {system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u});
}

} // namespace st_088DD144
} // namespace gt::game

GT_DECOMP(0x088DD144u, gt::game::st_088DD144::func_088DD144, gt::ReturnKind::Word);
GT_DECOMP(0x088F3140u, gt::game::st_088DD144::func_088F3140, gt::ReturnKind::Word);
