// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08C1.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The bits of one VFPU lane (`mfv`), passed through a spare stack word that keeps its old value.
u32 lane_bits(Game &game, u32 lane, u32 scratch) {
    const u32 kept = word(game, scratch);
    vfpu::store_scalar(game.rt, game.ctx, lane, scratch);
    const u32 bits = word(game, scratch);
    put(game, scratch, kept);
    return bits;
}

// Releases the object held in the global `slot` when it is set: frees what `slot + field` points to, then clears `size` bytes of the global.
void release_global(Game &game, u32 slot, u32 field, u32 size) {
    if (word(game, slot) == 0u) return;
    func_08AD85C8(game, word(game, slot + field));
    gt_libc_memset(game, slot, 0u, size);
}

} // namespace

// Releases the record mapped at `index` (16-bit table at self+0x10, -1 = none); if the byte self+0x18 is set, goes on to
// 0x088A2364(self[0x3C], index).
GT_FUNCTION(0x088A23ECu, func_088A23EC, Void, (Game &game, Ptr<Object_08891080_2> self, u32 index)) {
    GT_FRAME(0x20u);
    const s32 slot = self->f10[index];
    if (slot < 0) return;
    func_088A3978(game, self->f8 + static_cast<u32>(slot) * 0x430u);
    self->f10[index] = 0xFFFFu;
    self->fC[slot] = 0u;
    const u32 used = self->f1C - 1u;
    const Ptr<Object_088A3710_1> area = self->f60 + static_cast<u32>(slot) * 20u;
    self->f1C = used;
    func_0892C034(game, pointer_cast<u8>(area));
    if (self->f18 == 0u) return;
    const Ptr<Object_088A11F8> listener = self->f3C;
    frame.close();
    func_088A2364(game, listener, index);
}

// Constructor of the object with vtable 0x08CD0A28 (same code as 0x08A1EA50).
GT_FUNCTION(0x08A1E99Cu, func_08A1E99C, Word, (Game &game, Ptr<Object_08A1D658> object)) {
    GT_FRAME(0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(object));
    object->f0 = methods_08CD0A28;
    const Ptr<Object_08ACB6A0> member = static_cast<u32>(func_08B62344(game, 0x60Cu));
    func_08ACB6A0(game, member);
    member->f608 = 0u;
    object->f14 = member;
    const Ptr<s8> guard = table_08D77128;
    const Ptr<Object_08C1926C> descriptor = &g_08D77130;
    u32 result = static_cast<u32>(*guard);
    if (result == 0u) {
        result = static_cast<u32>(func_08B6441C(game, guard));
        if (result != 0u) {
            descriptor->f0 = pointer_cast<Object_08C1926C_0>(methods_08CD0DB8);
            result = static_cast<u32>(func_08B64494(game, pointer_cast<Object_08B64494>(guard)));
        }
    }
    object->f18 = descriptor;
    return result;
}

// Releases the object held in the global 0x08D40628 when it is set.
GT_FUNCTION(0x08ADB4BCu, func_08ADB4BC, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_global(game, &g_08D40628, 4u, 0x4Cu);
}

// Releases the object held in the global 0x08D40674 when it is set.
GT_FUNCTION(0x08ADDF3Cu, func_08ADDF3C, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_global(game, &g_08D40674, 0x24u, 0x2BCu);
}

// Releases the object held in the global 0x08D40A38 when it is set.
GT_FUNCTION(0x08AE94DCu, func_08AE94DC, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_global(game, &g_08D40A38, 4u, 0x108Cu);
}

// Draws a textured rectangle: the first four floats are its corners (x, y, x, y), scaled and moved by the 2D transform of the
// graphics state, the last four the texture coordinates of the corners. Both go on as pairs of 16-bit integers.
GT_FUNCTION(0x08B55218u, func_08B55218, Void, (Game &game, float left, float top, float right, float bottom,
                                             float start_u, float start_v, float end_u, float end_v)) {
    constexpr Ptr<render::State> state = &render_state;
    // VFPU registers; a lane is its column plus 0x20 per row.
    constexpr u32 c000 = 0x00u;
    constexpr u32 c010 = 0x01u;
    constexpr u32 c400 = 0x10u;
    constexpr u32 c410 = 0x11u;
    constexpr u32 c420 = 0x12u;
    constexpr u32 c430 = 0x13u;
    u32 first_corner;
    u32 second_corner;
    u32 first_texture;
    u32 second_texture;
    {
        GT_FRAME(0x50u);
        vfpu::move_to(game.ctx, bits_of(left), c010);
        vfpu::move_to(game.ctx, bits_of(top), c010 + 0x20u);
        vfpu::move_to(game.ctx, bits_of(right), c010 + 0x40u);
        vfpu::move_to(game.ctx, bits_of(bottom), c010 + 0x60u);
        vfpu::store_quad(game.rt, game.ctx, c430, frame.at(0x40u));
        vfpu::store_quad(game.rt, game.ctx, c420, frame.at(0x30u));
        vfpu::store_quad(game.rt, game.ctx, c410, frame.at(0x20u));
        vfpu::store_quad(game.rt, game.ctx, c400, frame.at(0x10u));
        vfpu::load_quad(game.rt, game.ctx, c400, address_of(state->flat_scale));
        vfpu::load_quad(game.rt, game.ctx, c000, address_of(state->flat_offset));
        vfpu::prefix(game.ctx, 1u, 0x44u);  // vpfxt X, Y, X, Y
        vfpu::binary(game.ctx, vfpu::Binary::Mul, c400, c010, c400, 4u);
        vfpu::move_to(game.ctx, bits_of(start_u), c010);
        vfpu::move_to(game.ctx, bits_of(start_v), c010 + 0x20u);
        vfpu::move_to(game.ctx, bits_of(end_u), c010 + 0x40u);
        vfpu::move_to(game.ctx, bits_of(end_v), c010 + 0x60u);
        vfpu::prefix(game.ctx, 1u, 0x44u);  // vpfxt X, Y, X, Y
        vfpu::binary(game.ctx, vfpu::Binary::Add, c400, c400, c000, 4u);
        vfpu::float_to_int(game.ctx, 16u, c410, c010, 16u, 4u);
        func_08B59118(game, state, render::Pending::All & ~(render::Pending::Matrices | render::Pending::Lights));
        vfpu::pack_ints(game.ctx, 3u, c410, c410, 4u);
        vfpu::float_to_int(game.ctx, 16u, c400, c400, 16u, 4u);
        vfpu::unary(game.ctx, 0u, c430, c410, 4u);
        first_texture = lane_bits(game, c410, frame.at(8u));
        second_texture = lane_bits(game, c430 + 0x20u, frame.at(8u));
        vfpu::pack_ints(game.ctx, 3u, c400, c400, 4u);
        vfpu::load_quad(game.rt, game.ctx, c430, frame.at(0x40u));
        vfpu::load_quad(game.rt, game.ctx, c410, frame.at(0x20u));
        vfpu::unary(game.ctx, 0u, c420, c400, 4u);
        first_corner = lane_bits(game, c400, frame.at(8u));
        vfpu::load_quad(game.rt, game.ctx, c400, frame.at(0x10u));
        second_corner = lane_bits(game, c420 + 0x20u, frame.at(8u));
        vfpu::load_quad(game.rt, game.ctx, c420, frame.at(0x30u));
    }
    func_08B552EC(game, state, first_corner, second_corner, first_texture, second_texture);
}

} // namespace gt::game
