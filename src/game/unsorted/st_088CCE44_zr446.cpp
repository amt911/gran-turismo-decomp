// Structured rewrites of functions from 088CCE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CCE44_zr446 {

using namespace gt::game::structured;

// Updates the owner's two 0x50-byte records at +0x128 / +0x178 (halfword and mode at +0/+2, 64-bit key at +8/+0xC, 16-word
// payload t1 at +0x10) from (a1, a2, a3, t0, t1); t0 = -1 does nothing. The tail call unlocks the mutex at owner+0x1C8.
void func_088E4C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner_holder = argument(ctx, 0);
    const u32 half = argument(ctx, 1);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    const u32 mode = argument(ctx, 4);
    const u32 payload = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {31u, 0x14u}});

    if (mode == 0xFFFFFFFFu) return;
    const u32 owner = word(rt, owner_holder);
    const u32 first = owner + 0x128u;
    const u32 second = owner + 0x178u;
    const s32 first_half = s16_at(rt, first);
    if (first_half != -1) {
        const u32 stored_low = word(rt, first + 8u);
        const u32 stored_high = word(rt, first + 0xCu);
        if (stored_low == low && stored_high == high) {
            give(ctx, static_cast<u32>(first_half));
            return;
        }
        const u32 ordering = u8_at(rt, owner + 0x52Au);
        const bool stored_smaller = stored_high < high || (stored_high == high && stored_low < low);
        if (ordering != (stored_smaller ? 1u : 0u)) {
            give(ctx, stored_high < high ? 1u : (stored_low < low ? 1u : 0u));
            return;
        }
    }
    put16(rt, first, half);
    put16(rt, first + 2u, mode);
    put(rt, first + 4u, 0u);
    put(rt, first + 8u, low);
    put(rt, first + 0xCu, high);
    for (u32 i = 0; i < 16u; ++i) put(rt, first + 0x10u + 4u * i, word(rt, payload + 4u * i));
    call(rt, ctx, 0x08B344E0u, {word(rt, owner_holder) + 0x1C8u});
    bool copy = true;
    u32 result = 0xFFFFFFFFu;
    if (s16_at(rt, second) != -1) {
        const u32 stored_low = word(rt, second + 8u);
        const u32 stored_high = word(rt, second + 0xCu);
        if (stored_low == low && stored_high == high) {
            copy = false;
        } else {
            const u32 ordering = u8_at(rt, word(rt, owner_holder) + 0x52Au);
            const bool new_smaller = high < stored_high || (high == stored_high && low < stored_low);
            result = high < stored_high ? 1u : (low < stored_low ? 1u : 0u);
            if (ordering == (new_smaller ? 1u : 0u)) copy = false;
        }
    }
    if (copy) {
        for (u32 i = 0; i < 20u; ++i) put(rt, second + 4u * i, word(rt, first + 4u * i));
        result = word(rt, owner_holder);
        put8(rt, result + 0x528u, 1u);
        put8(rt, word(rt, owner_holder) + 0x529u, 1u);
    }
    give(ctx, result);
    tail_call(ctx, 0x08B3457Cu, {word(rt, owner_holder) + 0x1C8u});
}

// Sends the state of the object at word(a0) (records at +0x548, +0x54C, +0x550) to the command channel at +0xAC through
// 0x088EF438 / 0x088EF430, with a1 as a final signed value, and flushes it with 0x088EF440.
void func_088E6E14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 command = word(rt, word(rt, self) + 0xACu);
    const u64 pair = call_wide(rt, ctx, 0x088E6D90u, {self, 0xFFFFFFFFu});
    call(rt, ctx, 0x088EF438u, {command, 0x50u, static_cast<u32>(pair), static_cast<u32>(pair >> 32)});
    const u32 manager = call(rt, ctx, 0x08B0979Cu);
    const u32 name = call(rt, ctx, 0x08B09974u, {manager});
    call(rt, ctx, 0x088EF430u, {command, 3u, name});
    const u32 first_owner = word(rt, self);
    give(ctx, first_owner);
    const u32 first = call(rt, ctx, 0x08B08A88u, {word(rt, first_owner + 0xA8u)});
    call(rt, ctx, 0x088EF438u, {command, 0x18u, first, 0u});
    const u32 second_owner = word(rt, self);
    give(ctx, second_owner);
    const u32 second = call(rt, ctx, 0x08B08A70u, {word(rt, second_owner + 0xA8u)});
    call(rt, ctx, 0x088EF438u, {command, 5u, second, static_cast<u32>(signed_of(second) >> 31)});
    const u32 third = word(rt, word(rt, self) + 0x550u);
    give(ctx, third);
    call(rt, ctx, 0x088EF438u, {command, 6u, third, static_cast<u32>(signed_of(third) >> 31)});
    const u32 object = word(rt, self);
    const u32 current = word(rt, object + 0x548u);
    u32 flag = 0u;
    give(ctx, 0xFFFFFFFFu);
    if (current != 0xFFFFFFFFu) {
        const u32 limit = word(rt, object + 0x54Cu);
        give(ctx, limit);
        flag = current == limit ? 1u : 0u;
    }
    call(rt, ctx, 0x088EF438u, {command, 4u, flag, 0u});
    const u32 fourth = word(rt, word(rt, self) + 0x548u);
    give(ctx, fourth);
    call(rt, ctx, 0x088EF438u, {command, 1u, fourth, static_cast<u32>(signed_of(fourth) >> 31)});
    const u32 fifth_owner = word(rt, self);
    give(ctx, fifth_owner);
    const u32 fifth = call(rt, ctx, 0x08B08AA0u, {word(rt, fifth_owner + 0xA8u)});
    call(rt, ctx, 0x088EF430u, {command, 0x2Eu, fifth});
    const u32 sixth = word(rt, word(rt, self) + 0x54Cu);
    give(ctx, sixth);
    call(rt, ctx, 0x088EF438u, {command, 2u, sixth, static_cast<u32>(signed_of(sixth) >> 31)});
    call(rt, ctx, 0x088EF438u, {command, 0x17u, value, static_cast<u32>(signed_of(value) >> 31)});
    tail_call(ctx, 0x088EF440u, {command});
}

} // namespace st_088CCE44_zr446
} // namespace gt::game

GT_DECOMP(0x088E4C28u, gt::game::st_088CCE44_zr446::func_088E4C28, gt::ReturnKind::Word);
GT_DECOMP(0x088E6E14u, gt::game::st_088CCE44_zr446::func_088E6E14, gt::ReturnKind::Word);
