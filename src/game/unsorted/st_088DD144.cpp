// Structured rewrites of functions from 088DD144 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DD144 {

using namespace gt::game::structured;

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

GT_DECOMP(0x088F3140u, gt::game::st_088DD144::func_088F3140, gt::ReturnKind::Word);
