// Structured rewrites of functions from 08AB8DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB8DFC_r241 {

using namespace gt::game::structured;

namespace {

// Stack bytes 08ADE5A4 reserves for the entry list: one word per entry of the capacity at 0x08D4069C, 16-byte aligned.
static u32 entry_list_bytes_r241(Runtime &rt) {
    return (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
}

} // namespace

// blocks = a0 (row pointers), count = a1 (rows), floats = a2 (floats per row, groups of 8), stride = a3 (in groups of
// 32 bytes), out_abs = t0, out_ratio = t1. Per row sums the squares of each 8-float group sum into a row total and keeps
// the best row total; tracks the min (f14) and max (f13) of the eight values of every group. Writes *out_abs =
// max(|max|, |min|) and *out_ratio = 0x08B49D7C(best / (floats * 8)), leaving the call result in v0.
void func_08AB8DFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 blocks = argument(ctx, 0);
    const s32 count = static_cast<s32>(argument(ctx, 1));
    const u32 floats = argument(ctx, 2);
    const u32 stride = argument(ctx, 3) * 32u;
    const u32 out_abs = argument(ctx, 4);
    const u32 out_ratio = argument(ctx, 5);
    GuestFrame frame(ctx, 0x10u);
    float min_value = 0.0f;
    float max_value = 0.0f;
    float best_total = 0.0f;
    if (count > 0) {
        const s32 groups = static_cast<s32>(floats) >> 3;
        u32 row = blocks;
        for (s32 r = 0; r != count; ++r, row += 4u) {
            float total = 0.0f;
            u32 at = word(rt, row);
            for (s32 g = 0; g < groups; ++g, at += stride) {
                const float x0 = float_at(rt, at + 0x00u);
                const float x1 = float_at(rt, at + 0x04u);
                const float x2 = float_at(rt, at + 0x08u);
                const float x3 = float_at(rt, at + 0x0Cu);
                const float x4 = float_at(rt, at + 0x10u);
                const float x5 = float_at(rt, at + 0x14u);
                const float x6 = float_at(rt, at + 0x18u);
                const float x7 = float_at(rt, at + 0x1Cu);
                const float max01 = (x0 < x1) ? x1 : x0;
                const float min01 = (x0 < x1) ? x0 : x1;
                const float min23 = (x2 < x3) ? x2 : x3;
                const float min03 = (min01 < min23) ? min01 : min23;
                const float max03 = (max01 < min23) ? min23 : max01;
                const float max45 = (x4 < x5) ? x5 : x4;
                float min45 = (x4 < x5) ? x4 : x5;
                const float min67 = (x6 < x7) ? x6 : x7;
                min45 = (min45 < min67) ? min45 : min67;
                const float max_low = (max45 < min67) ? min67 : max45;
                if (!(min_value < min03)) min_value = min03;
                if (max_value < max03) max_value = max03;
                if (!(min_value < min45)) min_value = min45;
                if (max_value < max_low) max_value = max_low;
                const float sum = ((x0 + x1) + (x2 + x3)) + ((x4 + x5) + (x6 + x7));
                total += sum * sum;
            }
            give(ctx, at);  // the row cursor stays in v0, also through 0x08B49D7C if it leaves it
            if (best_total < total) best_total = total;
        }
    }
    const float abs_max = std::fabs(max_value);
    const float abs_min = std::fabs(min_value);
    put_float(rt, out_abs, (abs_max < abs_min) ? abs_min : abs_max);
    const s32 scaled = static_cast<s32>(floats << 3);
    const float ratio = call_float(rt, ctx, 0x08B49D7Cu, {}, {best_total / static_cast<float>(scaled)});
    put_float(rt, out_ratio, ratio);
    give_float(ctx, ratio);
}

// Calls virtual slot +0x30 of the object (a0) with a1-a3, the low byte of t0, f12 = 0 and the incoming f12 as f13.
void func_08ABA618(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + 0x30u);
    give(ctx, table);  // v0 as the target finds it
    call(rt, ctx, method, {object, argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), flag}, {0.0f, float_argument(ctx, 0)});
}

// Stores in out_a/out_b (a2, a3) the word pair at +0x3FC/+0x400 of entry i (a1, 236 bytes each) of table a0
// when 0 <= i <= the signed count at +0x328; otherwise stores (0, 0). v0 keeps the last load or comparison.
void func_08ACCB50(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 out_a = argument(ctx, 2);
    const u32 out_b = argument(ctx, 3);
    give(ctx, argument(ctx, 1) * 4u);  // left in v0 for a negative index
    if (index >= 0) {
        const u32 entry = table + static_cast<u32>(index) * 236u;
        if (s32_at(rt, table + 0x328u) >= index) {
            const u32 first = word(rt, entry + 0x3FCu);
            put(rt, out_a, first);
            put(rt, out_b, word(rt, entry + 0x400u));
            give(ctx, first);
            return;
        }
        give(ctx, 1u);  // the failed bound test
    }
    put(rt, out_a, 0u);
    put(rt, out_b, 0u);
}

// Passes the float triple at self+0x40 (f12-f14), its sum with the one at self+0x4C (f15-f17) and the triple at
// self+0x58 (f18, f19, the last one on the stack; also its address in a1) and calls 0x08B509EC (look-at matrix into self+0x40).
void func_08AD1040(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = self + 0x40u;
    const u32 second = self + 0x4Cu;
    const u32 tail = self + 0x58u;
    GuestFrame frame(ctx, 0x20u);
    const float first_x = float_at(rt, first);
    const float first_y = float_at(rt, first + 4u);
    const float first_z = float_at(rt, first + 8u);
    const float second_x = float_at(rt, second);
    const float second_y = float_at(rt, second + 4u);
    const float second_z = float_at(rt, second + 8u);
    const float sum_z = first_z + second_z;
    const float sum_x = first_x + second_x;
    const float sum_y = first_y + second_y;
    const float tail_x = float_at(rt, tail);
    const float tail_y = float_at(rt, tail + 4u);
    const float tail_z = float_at(rt, tail + 8u);
    put_float(rt, frame.at(0u), tail_z);
    call(rt, ctx, 0x08B509ECu, {self, tail}, {first_x, first_y, first_z, sum_x, sum_y, sum_z, tail_x, tail_y});
}

// Scales (f12, f13): x clamped at 0 (an unordered c.lt.s leaves x as it is) times 1 / sqrt(x*x + 4*y*y), times
// self[0x258] * self[0x25C]; returned in f0.
void func_08AD23E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    const float squared_length = psp_mul(x, x) + psp_mul(psp_mul(y, y), 4.0f);
    const float length = std::sqrt(squared_length);
    float scale = psp_mul(x, 1.0f / length);
    if (scale < 0.0f) scale = 0.0f;
    const float factor = float_at(rt, self + 0x258u);
    const float weight = float_at(rt, self + 0x25Cu);
    give_float(ctx, psp_mul(scale, psp_mul(factor, weight)));
}

// Per-frame update of the listed entries by dt (f12): advances their timed fades, latches the pending state bytes, then runs
// the callbacks of each active entry's table (+0x90) according to its state and flag bits.
void func_08ADE5A4(Runtime &rt, AllegrexContext &ctx) {
    const float dt = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08AEB808u);
    GuestFrame list(ctx, entry_list_bytes_r241(rt));
    const u32 entries = list.at(0u);
    const s32 count = signed_of(call(rt, ctx, 0x08ADE268u, {entries}));
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        if (float_at(rt, entry + 0x34u) <= 0.0f) continue;
        if (s8_at(rt, entry + 0xE9u) <= 0 && (u8_at(rt, entry + 0x8Fu) & 4u) != 0u) continue;
        const s32 field_E9 = s8_at(rt, entry + 0xE9u);
        give(ctx, field_E9 > 0 ? static_cast<u32>(field_E9) : 0u);
        call(rt, ctx, 0x08AEB808u);
        const float elapsed = float_at(rt, entry + 0x30u) + dt;
        const float duration = float_at(rt, entry + 0x34u);
        put_float(rt, entry + 0x30u, elapsed);
        float ratio = elapsed / duration;
        if (duration <= elapsed) {
            put(rt, entry + 0x30u, 0u);
            put(rt, entry + 0x34u, 0u);
            ratio = float_at(rt, 0x08CB6074u);
        }
        const u32 start = u16_at(rt, entry + 0x2Eu);
        const s32 span = s16_at(rt, entry + 0x2Cu) - static_cast<s16>(start);
        const float progress = psp_mul(ratio, static_cast<float>(span));
        const u32 step = static_cast<u32>(gt::trunc_word(progress));
        put16(rt, entry + 0x2Au, start + step);
        give(ctx, step);
        call(rt, ctx, 0x08ADDF88u, {entry, 0u, static_cast<u32>(span)});
        call(rt, ctx, 0x08AEB82Cu);
    }

    call(rt, ctx, 0x08AEB808u);
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        call(rt, ctx, 0x08AD8DB4u, {entry + 0x70u, entry + 0x56u});
        const u32 state = u8_at(rt, entry + 0x8Cu);
        const u32 field_F8 = word(rt, entry + 0xF8u);
        const u32 flags = u8_at(rt, entry + 0x8Du);
        put8(rt, entry + 0x8Eu, state);
        put8(rt, entry + 0x8Fu, flags);
        put(rt, entry + 0xFCu, field_F8);
        put(rt, entry + 0xF8u, 0u);
        put16(rt, entry + 0x56u, 0u);
        put8(rt, entry + 0x8Cu, 0u);
    }
    call(rt, ctx, 0x08AEB82Cu);

    for (s32 i = 0; i < count; ++i) {
        const u32 entry = word(rt, entries + static_cast<u32>(i) * 4u);
        const u32 flags = static_cast<u32>(s8_at(rt, entry + 0x8Fu));
        const u32 state = static_cast<u32>(s8_at(rt, entry + 0x8Eu));
        if ((flags & 1u) == 0u) {
            give(ctx, 0u);
            continue;
        }
        if ((state & 1u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u));
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry});
        }
        if ((state & 2u) != 0u) {
            give(ctx, 2u);
            call(rt, ctx, 0x08ADE0E4u, {entry, bit_field(flags, 4, 1)});
            continue;
        }
        if ((state & 8u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x18u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, 0u});
        }
        if ((state & 4u) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x10u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, bit_field(flags, 2, 1)});
        }
        const s32 field_EA = s16_at(rt, entry + 0xEAu);
        give(ctx, static_cast<u32>(field_EA));
        if (field_EA >= 0 && call(rt, ctx, 0x08ADE52Cu, {entry}, {dt}) != 0u) {
            const u32 callback = word(rt, word(rt, entry + 0x90u) + 0x14u);
            if (callback != 0u) call_pointer(rt, ctx, callback, {entry, static_cast<u32>(s8_at(rt, entry + 0xE8u))});
            if (callback == 0u) give(ctx, 0u);
            call(rt, ctx, 0x08AEB808u);
            const s32 field_E8 = s8_at(rt, entry + 0xE8u);
            give(ctx, static_cast<u32>(field_E8));
            if (field_E8 != 0) {
                const u32 cleared = word(rt, entry + 0xCu) & ~0x42u;
                put(rt, entry + 0xCu, cleared);
                give(ctx, cleared);
            }
            call(rt, ctx, 0x08AEB82Cu);
        }
        const u32 update = word(rt, word(rt, entry + 0x90u) + 8u);
        if (update != 0u) {
            call_pointer(rt, ctx, update, {entry}, {dt});
        } else {
            give(ctx, 0u);
        }
    }
}

} // namespace st_08AB8DFC_r241
} // namespace gt::game

GT_DECOMP(0x08AB8DFCu, gt::game::st_08AB8DFC_r241::func_08AB8DFC, gt::ReturnKind::Float);
GT_DECOMP(0x08ABA618u, gt::game::st_08AB8DFC_r241::func_08ABA618, gt::ReturnKind::Word);
GT_DECOMP(0x08ACCB50u, gt::game::st_08AB8DFC_r241::func_08ACCB50, gt::ReturnKind::Word);
GT_DECOMP(0x08AD1040u, gt::game::st_08AB8DFC_r241::func_08AD1040, gt::ReturnKind::Word);
GT_DECOMP(0x08AD23E4u, gt::game::st_08AB8DFC_r241::func_08AD23E4, gt::ReturnKind::Float);
GT_DECOMP(0x08ADE5A4u, gt::game::st_08AB8DFC_r241::func_08ADE5A4, gt::ReturnKind::Word);
