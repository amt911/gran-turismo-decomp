// Structured rewrites of functions from 088CA2BC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CA2BC_r2144 {

using namespace gt::game::structured;

namespace {

// Reloads the caller's f20-f23 from their frame slots, as the epilogue does: a callee may have written over them.
static void reload_floats_r2144(Runtime &rt, AllegrexContext &ctx, const GuestFrame &frame) {
    for (u32 i = 0u; i < 4u; ++i) ctx.fpr[20u + i] = float_at(rt, frame.at(0xD0u + i * 4u));
}

} // namespace

// Contact probe of the world object at self + 0xC, offered to the listener at self + 0x14 with up to three candidate pairs (low/high first).
// On acceptance point_out (and normal_out, when given) receive the hit; returns the last candidate pair in v0:v1.
void func_088CA2BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    u32 low = argument(ctx, 2);
    u32 high = argument(ctx, 3);
    const float radius = float_argument(ctx, 0);
    const float extra = float_argument(ctx, 1);
    const u32 point_out = argument(ctx, 4);
    const u32 normal_out = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0xC4u}, {30u, 0xC0u}, {23u, 0xBCu}, {22u, 0xB8u}, {21u, 0xB4u}, {20u, 0xB0u},
                       {19u, 0xACu}, {18u, 0xA8u}, {17u, 0xA4u}, {16u, 0xA0u}});
    // The caller's f20-f23 (float argument n is f12 + n), saved in the frame.
    put_float(rt, frame.at(0xD0u), float_argument(ctx, 8u));
    put_float(rt, frame.at(0xD4u), float_argument(ctx, 9u));
    put_float(rt, frame.at(0xD8u), float_argument(ctx, 10u));
    put_float(rt, frame.at(0xDCu), float_argument(ctx, 11u));
    put(rt, frame.at(0x38u), 3u);
    put(rt, frame.at(0x3Cu), kind == 4u ? 2u : 0u);
    const u32 world = word(rt, self + 0xCu);
    if (call_virtual(rt, ctx, world, 0x18u, {world}) != 0u) {
        const u32 queried = word(rt, self + 0xCu);
        put(rt, frame.at(0x40u), call_virtual(rt, ctx, queried, 0x24u, {queried, kind}));
    } else {
        put(rt, frame.at(0x40u), 6u);
    }
    const u32 querier = word(rt, self + 0xCu);
    put(rt, frame.at(0x48u), bits_of(extra));
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    const u32 helper = call_virtual(rt, ctx, querier, 0x1Cu, {querier});
    call_virtual(rt, ctx, helper, 8u, {helper, word(rt, self + 0xCu), frame.at(0x38u)});
    const float y = -float_at(rt, frame.at(0x64u));
    const float x = float_at(rt, frame.at(0x60u));
    const float z = float_at(rt, frame.at(0x68u));
    const u32 first_low = word(rt, frame.at(0x50u));
    const u32 first_high = word(rt, frame.at(0x54u));
    const u32 second_low = word(rt, frame.at(0x58u));
    const u32 second_high = word(rt, frame.at(0x5Cu));
    put(rt, frame.at(0x90u), first_low);
    put(rt, frame.at(0x94u), first_high);
    call(rt, ctx, 0x089545BCu, {frame.at(0u)});
    put8(rt, frame.at(0x2Cu), 1u);
    put_float(rt, frame.at(4u), radius);
    put_float(rt, point_out, x);
    put_float(rt, point_out + 8u, y);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(8u), y);
    for (u32 attempt = 0u; attempt < 3u; ++attempt) {
        if (attempt == 1u) {
            put(rt, frame.at(0x30u), second_low);
            put(rt, frame.at(0x34u), second_high);
        } else if (attempt == 2u) {
            const u32 saved_low = word(rt, frame.at(0x90u));
            const u32 saved_high = word(rt, frame.at(0x94u));
            put(rt, frame.at(0x30u), saved_low);
            put(rt, frame.at(0x34u), saved_high);
        } else {
            put(rt, frame.at(0x30u), low);
            put(rt, frame.at(0x34u), high);
        }
        const u32 listener = word(rt, self + 0x14u);
        if (listener != 0u) call_virtual(rt, ctx, listener, 0x18u, {listener, frame.at(0u)});
        if (u8_at(rt, frame.at(0x2Cu)) == 0u) {
            const u32 reflect_y = word(rt, frame.at(0xCu));
            low = word(rt, frame.at(0x30u));
            high = word(rt, frame.at(0x34u));
            put(rt, point_out + 4u, reflect_y);
            if (normal_out != 0u) {
                const u32 normal_y = word(rt, frame.at(0x1Cu));
                const u32 normal_x = word(rt, frame.at(0x18u));
                put(rt, frame.at(0x3Cu), normal_y);
                const u32 normal_z = word(rt, frame.at(0x20u));
                put(rt, frame.at(0x38u), normal_x);
                put(rt, frame.at(0x40u), normal_z);
                put(rt, frame.at(0x44u), 0u);
                const float squared = call_float(rt, ctx, 0x08B4A744u, {frame.at(0x38u)});
                const float scale = 1.0f / std::sqrt(squared);
                call_float(rt, ctx, 0x08B4A6A0u, {frame.at(0x38u)}, {scale});
                const float unit_y = float_at(rt, frame.at(0x3Cu));
                const float unit_z = float_at(rt, frame.at(0x40u));
                const float unit_x = float_at(rt, frame.at(0x38u));
                put_float(rt, normal_out + 4u, unit_y);
                put_float(rt, normal_out, unit_x);
                put_float(rt, normal_out + 8u, unit_z);
            }
            break;
        }
        if (attempt == 2u) {
            put_float(rt, point_out + 4u, z);
            if (normal_out != 0u) {
                put_float(rt, normal_out + 4u, 1.0f);
                put(rt, normal_out + 8u, 0u);
                put(rt, normal_out, 0u);
            }
        }
    }
    give_pair(ctx, low, high);
    reload_floats_r2144(rt, ctx, frame);
}

} // namespace st_088CA2BC_r2144
} // namespace gt::game

GT_DECOMP(0x088CA2BCu, gt::game::st_088CA2BC_r2144::func_088CA2BC, gt::ReturnKind::DoubleWord);
