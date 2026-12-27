// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Returns word(table+0x10) + index * word(table+0xC) + extra, or 0 when index is outside [0, word(table+8)).
u32 scaled_entry(Game &game, u32 table, u32 index, u32 extra) {
    const s32 signed_index = static_cast<s32>(index);
    if (signed_index < 0 || signed_index >= static_cast<s32>(word(game, table + 8u))) return 0u;
    return word(game, table + 0x10u) + index * word(game, table + 0xCu) + extra;
}

} // namespace

// Tails to 0x08957930(object, a1, f12 = self[0x34]) where object = self[0xC]; without one returns 0 in v0 and 0.0 in f0.
GT_FUNCTION(0x088A9060u, func_088A9060, Float, (Game &game, u32 self, u32 input)) {
    const u32 object = word(game, self + 0xCu);
    if (object == 0u) return 0.0f;
    return func_08957930(game, object, input);
}

// func_088D43E4(this): func_088D43A8(this), +0x7C = -1, +0x84 = 0, bytes +0x80 = +0x81 = 0.
GT_FUNCTION(0x088D43E4u, func_088D43E4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088D43A8(game, self);
    put(game, self + 0x7Cu, 0xFFFFFFFFu);
    put(game, self + 0x84u, 0u);
    put8(game, self + 0x80u, 0u);
    put8(game, self + 0x81u, 0u);
    return 0xFFFFFFFFu;
}

// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 4u; 0 when a1 is negative or not below word(a0+8).
GT_FUNCTION(0x0893A104u, func_0893A104, Word, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    return scaled_entry(game, table, index, 4u);
}

// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 8u; 0 when a1 is negative or not below word(a0+8).
GT_FUNCTION(0x0893A3A4u, func_0893A3A4, Word, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    return scaled_entry(game, table, index, 8u);
}

// Returns the low word of HI:LO after adding a1 * word(a0+0xC) to word(a0+0x10), plus 0x10u; 0 when a1 is negative or not below word(a0+8).
GT_FUNCTION(0x0893A3DCu, func_0893A3DC, Word, (Game &game, Ptr<Object_08939F4C> table, u32 index)) {
    return scaled_entry(game, table, index, 0x10u);
}

// func_08964254(color, f12 = alpha) -> the colour's four floats clamped to [0, 1], times 255, the fourth also times
// alpha, truncated and packed into bytes (vsat0, vscl, vmul, vf2iz 23, vi2uc).
GT_FUNCTION(0x08964254u, func_08964254, Word, (Game &game, u32 color, float alpha)) {
    Frame frame(game, 0x10u);
    put_float(game, frame.at(0u), alpha);
    vfpu::load_quad(game.rt, game.ctx, 0x00u, color);
    vfpu::unary(game.ctx, 4u, 0x00u, 0x00u, 4u);
    vfpu::move_to(game.ctx, 0x437F0000u, 0x01u);
    vfpu::load_scalar(game.rt, game.ctx, 0x21u, frame.at(0u));
    vfpu::scale(game.ctx, 0x00u, 0x00u, 0x01u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0x60u, 0x60u, 0x21u, 1u);
    vfpu::float_to_int(game.ctx, 17u, 0x00u, 0x00u, 23u, 4u);
    vfpu::pack_ints(game.ctx, 0u, 0x00u, 0x00u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, frame.at(0u));
    return word(game, frame.at(0u));
}

// func_08A17C48(this) -> func_08A17B28(this), after which the words at +0x4..+0x14 are cleared.
GT_FUNCTION(0x08A17C48u, func_08A17C48, Void, (Game &game, u32 self, u32 value)) {
    Frame frame(game, 0x10u);
    func_08A17B28(game, self, value);
    put(game, self + 0x14u, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
}

// Allocates an 8-byte-aligned pair from the arena at self+0x24, advances the arena pointer, and calls 0x08B71EC8 with
// the pair's two words.
GT_FUNCTION(0x08A9E1B0u, func_08A9E1B0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 entry = (word(game, self + 0x24u) + 7u) & ~7u;
    put(game, self + 0x24u, entry + 8u);
    const u32 low = word(game, entry);
    const u32 high = word(game, entry + 4u);
    return call_address(game, 0x08B71EC8u, {low, high}).v0;
}

// nothing rows
GT_FUNCTION(0x08B34DB0u, func_08B34DB0, Void, (Game &game)) {
}

// This-adjusting thunk (-8).
GT_FUNCTION(0x08BD2ACCu, func_08BD2ACC, Void, (Game &game, u32 self)) {
    const u32 object = self - 8u;
    put(game, object, 0x08CC4338u);
    put(game, object + 8u, 0x08CC4320u);
    put(game, object + 4u, 0x08CD7118u);
    func_08B64654(game, object);
}

// Forwards to 0x08BBD0E4 with the eight argument registers a0-t3, after storing a2-t3 in the frame's outgoing slots (a2 is then 0).
GT_FUNCTION(0x08BD2B14u, func_08BD2B14, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 fifth,
                                              u32 sixth, u32 seventh, u32 eighth)) {
    Frame frame(game, 0x30u);
    put(game, frame.at(0x18u), third);
    put(game, frame.at(0x1Cu), fourth);
    put(game, frame.at(0x20u), fifth);
    put(game, frame.at(0x24u), sixth);
    put(game, frame.at(0x28u), seventh);
    put(game, frame.at(0x2Cu), eighth);
    func_08BBD0E4(game, first, second, 0u, fourth, fifth, sixth, seventh, eighth);
}

// This-adjusting thunk (-8).
GT_FUNCTION(0x08BD2B80u, func_08BD2B80, Word, (Game &game, u32 self)) {
    const u32 object = self - 8u;
    put(game, object, 0x08CC4338u);
    put(game, object + 8u, 0x08CC4320u);
    put(game, object + 4u, 0x08CD7118u);
    return 0x08CD7118u;
}

} // namespace gt::game
