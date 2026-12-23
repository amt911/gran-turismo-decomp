// Structured rewrites of functions from 088CED68 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CED68 {

using namespace gt::game::structured;

// Clears the listed words of the object at a0 (+0xA8..+0xE4) and the ten words at a0 + 0xEC + 4i; v0 ends at a0 + 0x28.
void func_088CED68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (const u32 offset : {0xA8u, 0xACu, 0xB0u, 0xB4u, 0xB8u, 0xBCu, 0xC0u, 0xC4u, 0xCCu, 0xD0u, 0xD4u, 0xDCu, 0xE0u, 0xE4u}) {
        put(rt, self + offset, 0u);
    }
    for (u32 i = 0u; i < 10u; ++i) put(rt, self + 0xECu + 4u * i, 0u);
    give(ctx, self + 4u * 10u);
}

// Looks up the record of the object at a0 (pointer at +0, index at +0x10) with 0x088DA788; returns 1 when the
// record's words +0x14 and +0x18 are equal and its float at +0xC minus the one at +0 does not exceed 20.0f.
void func_088CF108(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x088DA788u, {word(rt, self), word(rt, self + 0x10u)});
    if (word(rt, record + 0x14u) != word(rt, record + 0x18u)) {
        give(ctx, 0u);
        return;
    }
    const float start = float_at(rt, record);
    const float end = float_at(rt, record + 0xCu);
    const float limit = float_of(0x41A00000u);
    const bool too_far = limit < end - start;
    give(ctx, too_far ? 0u : 1u);
}

// Returns min(a1 + a2, 999999).
void func_088CF2CC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    const u32 sum = argument(ctx, 1) + argument(ctx, 2);
    const u32 limit = 0xF423Fu;
    give(ctx, signed_of(sum) < signed_of(limit) ? sum : limit);
}

// Scales the float argument by 1/1000 then by 1/0.0167 and adds the scaled values at +0x154 into +0xCC and +0xD4.
void func_088CF2E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scaled = float_argument(ctx, 0) / 1000.0f;
    const float rate = float_of(0x3C88AB7Cu);
    const float increment = float_at(rt, self + 0x154u);
    const float first = float_at(rt, self + 0xCCu);
    const float second = float_at(rt, self + 0xD4u);
    put_float(rt, self + 0xCCu, first + increment);
    const float factor = scaled / rate;
    put_float(rt, self + 0xD4u, second + increment * factor);
}

// Returns 1.0f when the float argument is at or below the float at a0+0x2C, 0.0f when it is at or above the one at
// a0+0x30, else the linear fraction between the two bounds.
void func_088CF4AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float low = float_at(rt, self + 0x2Cu);
    const float value = float_argument(ctx, 0);
    if (value <= low) {
        give_float(ctx, 1.0f);
        return;
    }
    const float high = float_at(rt, self + 0x30u);
    if (high <= value) {
        give_float(ctx, 0.0f);
        return;
    }
    const float span = high - low;
    give_float(ctx, (high - value) * (1.0f / span));
}

// Normalises the float argument by the float at a0+0x150 into [0, 1.2], returning 0.0f below zero and 1.0f above 1.2.
void func_088CF4F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float scale = float_at(rt, self + 0x150u);
    const float limit = float_of(0x3F99999Au);
    if (!(0.0f < scale)) {
        give_float(ctx, 0.0f);
        return;
    }
    const float value = float_argument(ctx, 0) / scale;
    if (limit < value) {
        give_float(ctx, 1.0f);
        return;
    }
    if (value < 0.0f) {
        give_float(ctx, 0.0f);
        return;
    }
    give_float(ctx, value / limit);
}

// Updates the object at a0: saves the float at +0x13C to +0xE8, classifies 0x088CEF88's result over it into a mode at
// +0xE0, stores 0x088CEF98's float at +0xEC + 4 * 0x088CF6D0(), and adds +0xD4 into +0xD0.
void func_088CF6D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{31u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {20u, 0x10u}});
    const float saved_value = float_at(rt, object + 0x13Cu);
    const float ratio = call_float(rt, ctx, 0x088CEF88u, {object}) / saved_value;
    put_float(rt, object + 0xE8u, saved_value);
    if (ratio < float_of(0x3D4CCCCDu)) {
        put(rt, object + 0xE0u, 0u);
    } else if (ratio < float_of(0x3DCCCCCDu)) {
        put(rt, object + 0xE0u, 1u);
    } else if (ratio < float_of(0x3E19999Au)) {
        put(rt, object + 0xE0u, 2u);
    } else if (ratio < float_of(0x3E4CCCCDu)) {
        put(rt, object + 0xE0u, 3u);
    } else {
        put(rt, object + 0xE0u, 4u);
    }
    const u32 offset = call(rt, ctx, 0x088CF6D0u, {object}) * 4u;
    const float value = call_float(rt, ctx, 0x088CEF98u, {object});
    const float first = float_at(rt, object + 0xD0u);
    const float second = float_at(rt, object + 0xD4u);
    put_float(rt, object + offset + 0xECu, value);
    put(rt, object + 0xD4u, 0u);
    put_float(rt, object + 0xD0u, first + second);
}

// Interpolates the float at a0+0x58 over the signed index at +0xC0 between the bounds at +0x4C/+0x4E (values +0x54/+0x58)
// and below the lower bound from +0x50 with a step of 1.0 per index down to the minimum at +0x4A.
void func_088CF8B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = s32_at(rt, self + 0xC0u);
    const s32 high = s16_at(rt, self + 0x4Eu);
    if (index >= high) {
        give_float(ctx, float_at(rt, self + 0x58u));
        return;
    }
    const s32 low = s16_at(rt, self + 0x4Cu);
    if (index >= low) {
        const float base = float_at(rt, self + 0x54u);
        const float end = float_at(rt, self + 0x58u);
        const float fraction = static_cast<float>(index - low);
        const float span = static_cast<float>(high - low);
        give_float(ctx, base + (end - base) * fraction / span);
        return;
    }
    const s32 minimum = s16_at(rt, self + 0x4Au);
    if (minimum < index) {
        const float base = float_at(rt, self + 0x50u);
        const float end = float_at(rt, self + 0x54u);
        const float fraction = static_cast<float>(index - minimum);
        const float span = static_cast<float>(low - minimum);
        give_float(ctx, base + (end - base) * fraction / span);
        return;
    }
    const float base = float_at(rt, self + 0x50u);
    const float fraction = static_cast<float>(index);
    const float span = static_cast<float>(minimum);
    give_float(ctx, 1.0f + (base - 1.0f) * fraction / span);
}

// Returns 0 when word(a0 + 0xC0) < word(a0 + 0x64) (signed); else the word at a0 + 0xB8 as a float times the result of
// 0x088CF8B0(a0), truncated toward zero.
void func_088CF978(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{31u, 0x0u}, {20u, 0x10u}});
    if (s32_at(rt, self + 0xC0u) < s32_at(rt, self + 0x64u)) {
        give(ctx, 0u);
        return;
    }
    const float scale = static_cast<float>(s32_at(rt, self + 0xB8u));
    const float value = call_float(rt, ctx, 0x088CF8B0u, {self});
    give(ctx, static_cast<u32>(static_cast<s32>(scale * value)));
}

// Returns the word at a0+0xB0 unless +0x9C is set and the mode at +0x12C is neither 2 nor 3; then tail-calls 0x088CFA28.
void func_088CFA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    if (word(rt, self + 0x9Cu) != 0u) {
        const u32 mode = word(rt, self + 0x12Cu);
        if (mode != 3u && mode != 2u) {
            tail_call(ctx, 0x088CFA28u, {self, word(rt, self + 0x12Cu)});
            return;
        }
    }
    give(ctx, word(rt, self + 0xB0u));
}

// Copies the 16 floats at a0 to a0+0x40, then tail-calls 0x088D04FC(a0 + 0x90, a0 + 0x88).
void func_088D0590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    for (u32 i = 0u; i < 0x10u; ++i) {
        put_float(rt, self + 0x40u + i * 4u, float_at(rt, self + i * 4u));
    }
    tail_call(ctx, 0x088D04FCu, {self + 0x90u, self + 0x88u});
}

// Fills the word at a0+0x7C and the two 16-word tables at a0+0x80 and a0+0x144 with 0x481907FF.
void func_088D07C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = 0x481907FFu;
    put(rt, self + 0x7Cu, value);
    for (u32 i = 0u; i < 16u; ++i) {
        put(rt, self + 0x80u + i * 4u, value);
        put(rt, self + 0x144u + i * 4u, value);
    }
    give(ctx, value);
}

} // namespace st_088CED68
} // namespace gt::game

GT_DECOMP(0x088CED68u, gt::game::st_088CED68::func_088CED68, gt::ReturnKind::Word);
GT_DECOMP(0x088CF108u, gt::game::st_088CED68::func_088CF108, gt::ReturnKind::Word);
GT_DECOMP(0x088CF2CCu, gt::game::st_088CED68::func_088CF2CC, gt::ReturnKind::Word);
GT_DECOMP(0x088CF2E0u, gt::game::st_088CED68::func_088CF2E0, gt::ReturnKind::Word);
GT_DECOMP(0x088CF4ACu, gt::game::st_088CED68::func_088CF4AC, gt::ReturnKind::Float);
GT_DECOMP(0x088CF4F8u, gt::game::st_088CED68::func_088CF4F8, gt::ReturnKind::Float);
GT_DECOMP(0x088CF6D8u, gt::game::st_088CED68::func_088CF6D8, gt::ReturnKind::Word);
GT_DECOMP(0x088CF8B0u, gt::game::st_088CED68::func_088CF8B0, gt::ReturnKind::Float);
GT_DECOMP(0x088CF978u, gt::game::st_088CED68::func_088CF978, gt::ReturnKind::Word);
GT_DECOMP(0x088CFA54u, gt::game::st_088CED68::func_088CFA54, gt::ReturnKind::Word);
GT_DECOMP(0x088D0590u, gt::game::st_088CED68::func_088D0590, gt::ReturnKind::Word);
GT_DECOMP(0x088D07C0u, gt::game::st_088CED68::func_088D07C0, gt::ReturnKind::Word);
