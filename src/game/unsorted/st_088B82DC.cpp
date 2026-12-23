// Structured rewrites of functions from 088B82DC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B82DC {

using namespace gt::game::structured;

// Tail call to 088BA30C with a0 = 1 and a1 = 0xFFFF.
void func_088BA418(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088BA30Cu, {1u, 0xFFFFu});
}

// Leaf: a1 points to a state pointer; with the state it stores (at+0x1404 + at+0x1408) / at+0x13CC into a0+0x44 and, when
// the byte at+0x140F is 7, (at+0x141C * 0.8) / at+0x13CC into a0+0x48, else 0.
void func_088BB3F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = word(rt, argument(ctx, 1));
    const float scale = float_at(rt, state + 0x13CCu);
    put_float(rt, self + 0x44u, (float_at(rt, state + 0x1404u) + float_at(rt, state + 0x1408u)) / scale);
    float value = 0.0f;
    if (u8_at(rt, state + 0x140Fu) == 7u) {
        value = (float_at(rt, state + 0x141Cu) * float_of(0x3F4CCCCDu)) / float_at(rt, state + 0x13CCu);
    }
    put_float(rt, self + 0x48u, value);
    give(ctx, 7u);
}

// a + (u16 at self+0x68 / 32768) * (b - a), floats a = f12, b = f13; returns f0.
void func_088BB5C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const u32 raw = u16_at(rt, self + 0x68u);
    const float factor = static_cast<float>(raw) * float_of(0x38000000u);
    give_float(ctx, a + factor * (b - a));
    give(ctx, raw);
}

// a + (u16 at self+0x6A / 32768) * (b - a), floats a = f12, b = f13; returns f0.
void func_088BB63C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float a = float_argument(ctx, 0);
    const float b = float_argument(ctx, 1);
    const u32 raw = u16_at(rt, self + 0x6Au);
    const float factor = static_cast<float>(raw) * float_of(0x38000000u);
    give_float(ctx, a + factor * (b - a));
    give(ctx, raw);
}

// a0 = argument, a1 = owner (block = owner[0x24], object = owner[0x1C]). For each of block+0x58 / +0x5C above 5.0 calls the
// object's virtual slots 0x28 / 0x2C twice (first with the argument, then with the answer), keeping the second answer when
// it is not negative. Picks the result by block byte 0x13 (1 -> slot 0x28 answer, 2 -> slot 0x2C answer, else the first
// valid one, with byte 0x96 != 3/4 and byte 0x12 filters) or -1.
void func_088BBA00(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 block = word(rt, owner + 0x24u);
    const u32 object = word(rt, owner + 0x1Cu);
    s32 first = -1;
    if (5.0f < float_at(rt, block + 0x58u)) {
        first = signed_of(call_virtual(rt, ctx, object, 0x28u, {object, arg}));
        const s32 again = signed_of(call_virtual(rt, ctx, object, 0x28u, {object, static_cast<u32>(first)}));
        if (again >= 0) first = again;
    }
    s32 second = -1;
    if (5.0f < float_at(rt, block + 0x5Cu)) {
        second = signed_of(call_virtual(rt, ctx, object, 0x2Cu, {object, arg}));
        const s32 again = signed_of(call_virtual(rt, ctx, object, 0x2Cu, {object, static_cast<u32>(second)}));
        if (again >= 0) second = again;
    }
    const u32 kind = u8_at(rt, block + 0x13u);
    if (kind == 1u) {
        if (first >= 0) return give(ctx, static_cast<u32>(first));
    } else {
        if (kind == 2u && second >= 0) return give(ctx, static_cast<u32>(second));
        if (first >= 0 && s8_at(rt, block + 0x96u) != 3 && u8_at(rt, block + 0x12u) != 2u) {
            return give(ctx, static_cast<u32>(first));
        }
    }
    if (second < 0) return give(ctx, static_cast<u32>(-1));
    if (s8_at(rt, block + 0x96u) == 4) return give(ctx, static_cast<u32>(-1));
    if (u8_at(rt, block + 0x12u) != 1u) return give(ctx, static_cast<u32>(second));
    give(ctx, static_cast<u32>(-1));
}

// a0 = self (s = self[0x24]): fills the frame word at sp+0 with 088C50B8(&frame, self[0x1C], s[0x10]), then calls
// 088C50C4(&frame, 088C5324(&frame, frame.word == s[0x11] ? 0 : s[0x11])).
void func_088BBDB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 s = word(rt, self + 0x24u);
    const u32 frame_word = frame.at(0u);
    call(rt, ctx, 0x088C50B8u, {frame_word, word(rt, self + 0x1Cu), u8_at(rt, s + 0x10u)});
    const u32 value = word(rt, frame_word) == u8_at(rt, s + 0x11u) ? 0u : u8_at(rt, s + 0x11u);
    const u32 result = call(rt, ctx, 0x088C5324u, {frame_word, value});
    call(rt, ctx, 0x088C50C4u, {frame_word, result});
}

// a0 = self (state = self[0x24], object = self[0x2C]): countdown at state+0xA3. When state bytes 0xF and 0x6D are zero and
// state[0x6E] < 60, an odd word at object raises the count up to 180 while the squared distance between object and
// self[8] reaches 10000, otherwise lowers it; reaching zero (or an early exit) zeroes it and tail-calls 088BB5A0(state).
void func_088BC21C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 state = word(rt, self + 0x24u);
    const u32 object = word(rt, self + 0x2Cu);
    if (u8_at(rt, state + 0xFu) != 0u) {
        put8(rt, state + 0xA3u, 0u);
        tail_call(ctx, 0x088BB5A0u, {state});
        return;
    }
    if (u8_at(rt, state + 0x6Du) != 0u) {
        put8(rt, state + 0xA3u, 0u);
        tail_call(ctx, 0x088BB5A0u, {state});
        return;
    }
    if (u8_at(rt, state + 0x6Eu) >= 0x3Cu) {
        put8(rt, state + 0xA3u, 0u);
        tail_call(ctx, 0x088BB5A0u, {state});
        return;
    }
    if ((word(rt, object) & 1u) != 0u) {
        const u32 other = word(rt, self + 8u);
        const float across = float_at(rt, object + 0x14u) - float_at(rt, other + 0x10u);
        const float along = float_at(rt, object + 0x1Cu) + float_at(rt, other + 0x14u);
        const float distance2 = across * across + along * along;
        if (10000.0f <= distance2) {
            const u32 count = u8_at(rt, state + 0xA3u);
            if (count < 180u) {
                put8(rt, state + 0xA3u, count + 1u);
                give(ctx, count + 1u);
                return;
            }
            give(ctx, count);
            return;
        }
    }
    const u32 count = u8_at(rt, state + 0xA3u);
    if (count != 0u) {
        put8(rt, state + 0xA3u, count - 1u);
        give(ctx, count - 1u);
        if (count != 1u) return;
    }
    tail_call(ctx, 0x088BB5A0u, {state});
}

// (s8 at a0+1 * 0.01 + 1.0, at least 0.1) * f12, returned in f0.
void func_088BD23C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scale = float_argument(ctx, 0);
    const s32 raw = s8_at(rt, self + 1u);
    float value = static_cast<float>(raw) * float_of(0x3C23D70Au) + 1.0f;
    if (value < float_of(0x3DCCCCCDu)) value = float_of(0x3DCCCCCDu);
    value = value * scale;
    give_float(ctx, value);
    give(ctx, static_cast<u32>(raw));
}

} // namespace st_088B82DC
} // namespace gt::game

GT_DECOMP(0x088BA418u, gt::game::st_088B82DC::func_088BA418, gt::ReturnKind::Word);
GT_DECOMP(0x088BB3F8u, gt::game::st_088B82DC::func_088BB3F8, gt::ReturnKind::Word);
GT_DECOMP(0x088BB5C4u, gt::game::st_088B82DC::func_088BB5C4, gt::ReturnKind::Float);
GT_DECOMP(0x088BB63Cu, gt::game::st_088B82DC::func_088BB63C, gt::ReturnKind::Float);
GT_DECOMP(0x088BBA00u, gt::game::st_088B82DC::func_088BBA00, gt::ReturnKind::Word);
GT_DECOMP(0x088BBDB8u, gt::game::st_088B82DC::func_088BBDB8, gt::ReturnKind::Word);
GT_DECOMP(0x088BC21Cu, gt::game::st_088B82DC::func_088BC21C, gt::ReturnKind::Word);
GT_DECOMP(0x088BD23Cu, gt::game::st_088B82DC::func_088BD23C, gt::ReturnKind::Float);
