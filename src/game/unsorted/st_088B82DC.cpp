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
GT_DECOMP(0x088BB5C4u, gt::game::st_088B82DC::func_088BB5C4, gt::ReturnKind::Float);
GT_DECOMP(0x088BB63Cu, gt::game::st_088B82DC::func_088BB63C, gt::ReturnKind::Float);
GT_DECOMP(0x088BBDB8u, gt::game::st_088B82DC::func_088BBDB8, gt::ReturnKind::Word);
GT_DECOMP(0x088BD23Cu, gt::game::st_088B82DC::func_088BD23C, gt::ReturnKind::Float);
