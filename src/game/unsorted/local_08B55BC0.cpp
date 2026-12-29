// Functions that share the helpers of this file.
#include "gt/render/state.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// What `mfv` reads from the vector unit. It passes through a spare word of the frame, which gets its old value back.
u32 vector_scalar(Game &game, u32 scalar, u32 spare) {
    const u32 kept = word(game, spare);
    vfpu::store_scalar(game.rt, game.ctx, scalar, spare);
    const u32 bits = word(game, spare);
    put(game, spare, kept);
    return bits;
}

} // namespace

// Box visibility test (box in the VFPU, block = the graphics library's command block): the eight corners go through the block's
// current matrix into clip coordinates; 0 when some clip plane has every corner outside it, 1 otherwise. Matrix 4 columns are kept.
GT_FUNCTION(0x08B55BC0u, func_08B55BC0, Word, (Game &game, Ptr<render::Matrices> block)) {
    // VFPU register numbers
    constexpr u32 kC000 = 0x00u;
    constexpr u32 kC010 = 0x01u;
    constexpr u32 kC020 = 0x02u;
    constexpr u32 kC400 = 0x10u;
    constexpr u32 kC410 = 0x11u;
    constexpr u32 kE100 = 0x24u;
    constexpr u32 kS000 = 0x00u;
    constexpr u32 kS001 = 0x20u;
    constexpr u32 kS010 = 0x01u;
    constexpr u32 kS011 = 0x21u;
    constexpr u32 kS012 = 0x41u;
    constexpr u32 kS400 = 0x10u;
    constexpr u32 kS401 = 0x30u;
    constexpr u32 kS402 = 0x50u;
    constexpr u32 kS410 = 0x11u;
    constexpr u32 kS411 = 0x31u;
    constexpr u32 kS412 = 0x51u;
    constexpr u32 kCorners[8][3] = {
        {kS400, kS401, kS402}, {kS410, kS411, kS412}, {kS400, kS401, kS412}, {kS410, kS411, kS402},
        {kS400, kS411, kS402}, {kS410, kS401, kS412}, {kS400, kS411, kS412}, {kS410, kS401, kS402},
    };
    constexpr u32 kSignBytes = 0x00808080u;
    constexpr u32 kReplicateW = 0xFFu;
    GT_FRAME(0x30u);
    const SavedAndReloaded saved(game, frame, {{31u, 0x0u}});
    vfpu::store_quad(game.rt, game.ctx, kC410, frame.at(0x20u));
    vfpu::unary(game.ctx, 0u, kC410, kC010, 4u);
    vfpu::store_quad(game.rt, game.ctx, kC400, frame.at(0x10u));
    vfpu::unary(game.ctx, 0u, kC400, kC000, 4u);
    const u32 matrix = func_08B56C34(game, block);
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_column(game.rt, game.ctx, 1u, column, matrix + 0x10u * column);
    u32 plus_mask = kSignBytes;   // of (w + x, w + y, w + z, 2w): lane 3 carries the sign of w
    u32 minus_mask = kSignBytes;  // of (w - x, w - y, w - z, 0): lane 3 is never negative
    u32 visible = 0u;
    for (u32 corner = 0u; corner < 8u; ++corner) {
        // The first corner's difference goes to C010, the other seven's to C020.
        const u32 difference = corner == 0u ? kC010 : kC020;
        vfpu::unary(game.ctx, 0u, kS010, kCorners[corner][0], 1u);
        vfpu::unary(game.ctx, 0u, kS011, kCorners[corner][1], 1u);
        vfpu::unary(game.ctx, 0u, kS012, kCorners[corner][2], 1u);
        vfpu::transform(game.ctx, kC000, kE100, kC010, 4u, 3u);
        vfpu::prefix(game.ctx, 0u, kReplicateW);
        vfpu::binary(game.ctx, vfpu::Binary::Sub, difference, kC000, kC000, 4u);
        vfpu::prefix(game.ctx, 0u, kReplicateW);
        vfpu::binary(game.ctx, vfpu::Binary::Add, kC000, kC000, kC000, 4u);
        vfpu::pack_ints(game.ctx, 1u, kS000, kC000, 4u);
        vfpu::pack_ints(game.ctx, 1u, kS001, difference, 4u);
        minus_mask &= vector_scalar(game, kS001, frame.at(0x4u));
        plus_mask &= vector_scalar(game, kS000, frame.at(0x4u));
        if ((plus_mask | minus_mask) == 0u) {
            visible = 1u;
            break;
        }
    }
    vfpu::load_quad(game.rt, game.ctx, kC410, frame.at(0x20u));
    vfpu::load_quad(game.rt, game.ctx, kC400, frame.at(0x10u));
    return visible;
}

} // namespace gt::game
