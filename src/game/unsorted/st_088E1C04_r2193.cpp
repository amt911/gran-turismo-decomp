// Structured rewrites of functions from 088E1C04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088F.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Draws particle a1 of system a0 as a rotated quad: colour from 0x088F3084, corners from the rotation 0x08B580F0 gives
// for the record's angle, texture coordinates chosen by the top bits of the record's byte +2.
GT_FUNCTION(0x088F3140u, func_088F3140, Void, (Game &game, u32 system, u32 particle)) {
    Frame frame(game, 0x60u);
    const u32 record = word(game, system + 4u) + (word(game, particle + 0xCu) << 6);
    const u32 colour = func_088F3084(game, system, particle);
    const float angle = float_at(game, record + 0x14u);
    const u32 frame_index = u8_at(game, record + 2u) >> 6;
    const u32 low_slot = frame.at(0u);
    const u32 high_slot = frame.at(4u);
    func_08B580F0(game, low_slot, high_slot, angle);
    const float low = float_at(game, low_slot);
    const float high = float_at(game, high_slot);
    const float size = float_at(game, record + 8u);
    const float x = float_at(game, particle);
    const float y = float_at(game, particle + 4u);
    const float z = float_at(game, particle + 8u);
    const float sum = size * (high + low);
    const float difference = (high - low) * size;
    const u32 corners = frame.at(8u);
    put_float(game, corners + 0x0u, difference + x);
    put_float(game, corners + 0x4u, sum + y);
    put_float(game, corners + 0x8u, z);
    put_float(game, corners + 0xCu, x - sum);
    put_float(game, corners + 0x10u, difference + y);
    put_float(game, corners + 0x14u, z);
    put_float(game, corners + 0x18u, sum + x);
    put_float(game, corners + 0x1Cu, y - difference);
    put_float(game, corners + 0x20u, z);
    put_float(game, corners + 0x24u, x - difference);
    put_float(game, corners + 0x28u, y - sum);
    put_float(game, corners + 0x2Cu, z);
    func_088F2F90(game, system, corners, 0x08C8A2A0u + frame_index * 32u, colour, colour, 4u);
}

} // namespace gt::game
