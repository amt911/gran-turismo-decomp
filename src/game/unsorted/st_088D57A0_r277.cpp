// Structured rewrites of functions from 088D57A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088D57A0_r277 {

using namespace gt::game::structured;

// (holder, source): copies 0x60 bytes from source to *holder, re-reads *holder and copies 0x20 bytes from source + 0x60 and the
// two bytes at source + 0x80; 0x088EF51C(*holder + 0x82) runs and 0x088D4800() answers the length; v0 = source + length.
void func_088D57A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    u32 destination = word(rt, holder);
    // The source may sit at any address; blocks of four words are read whole before they are written.
    for (u32 offset = 0u; offset < 0x60u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(rt, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(rt, destination + offset + i * 4u, block[i]);
    }
    destination = word(rt, holder);
    // Here the destination may be unaligned too.
    const bool aligned = ((source + 0x60u) | (destination + 0x60u)) % 4u == 0u;
    for (u32 offset = 0x60u; offset < 0x80u; offset += 0x10u) {
        u32 block[4];
        for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(rt, source + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            if (aligned) put(rt, destination + offset + i * 4u, block[i]);
            else put_unaligned(rt, destination + offset + i * 4u, block[i]);
        }
    }
    put8(rt, destination + 0x80u, u8_at(rt, source + 0x80u));
    put8(rt, destination + 0x81u, u8_at(rt, source + 0x81u));
    call(rt, ctx, 0x088EF51Cu, {word(rt, holder) + 0x82u});
    const u32 length = call(rt, ctx, 0x088D4800u);
    give(ctx, source + length);
}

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
    put(rt, frame.at(0x5Cu), quiet);
    call(rt, ctx, 0x088E7F1Cu, {car});
    if (call(rt, ctx, 0x088E8920u, {car, hidden}) == 0u) return;

    const u32 race = self + 4u;
    u32 mode = call(rt, ctx, guest::start_type, {race});
    const u32 entry = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), index});
    put(rt, frame.at(0x54u), entry);
    const u32 is_one = word(rt, car + 0x1Cu) == 1u ? 1u : 0u;
    put(rt, frame.at(0x50u), is_one);
    u32 full = 1u;
    if (call(rt, ctx, guest::race_type, {race}) != 0u) {
        full = u8_at(rt, word(rt, self + 0x130u) + 0x18u) != 0u ? 1u : 0u;
    }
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

} // namespace st_088D57A0_r277
} // namespace gt::game

GT_DECOMP(0x088D57A0u, gt::game::st_088D57A0_r277::func_088D57A0, gt::ReturnKind::Word);
GT_DECOMP(0x088DD144u, gt::game::st_088D57A0_r277::func_088DD144, gt::ReturnKind::Word);
