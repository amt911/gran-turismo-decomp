// Functions that share the helpers of this file.
#include "gt/globals/08D6D.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

static u32 unwrap_707(Game &game, u32 holder) {
    const u32 value = word(game, holder);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 result = func_0884177C(game, value);
    gt_core_holder_destroy(game, holder);
    return result;
}
static u32 reverse_bytes_707(u32 value) {
    return value << 24 | (value & 0x0000FF00u) << 8 | (value >> 8 & 0x0000FF00u) | value >> 24;
}
static u32 move_to_holder_707(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// Puts into the holder `target` a new integer object with the byte-reversed word at +0xE0 of the record of the
// object that 0x088418B4 reads from `source`.
GT_FUNCTION(0x08842018u, func_08842018, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    func_088418B4(game, &local_4, source);
    const u32 object = unwrap_707(game, address_of(local_4));
    const Ptr<Object_08842018_record> record = func_0888EB9C(game, object);
    adhoc_new_integer_object(game, address_of(local_0), reverse_bytes_707(record->fE0));
    return move_to_holder_707(game, target, address_of(local_0));
}

// (self, -, source): when word(source) is zero, resets the slot self+0x14 with 0 unless source is that slot. Otherwise,
// if the child at self+0x14 exists and its virtual +0x28 is non-zero, tail-calls the child's virtual +0x64(child, source);
// else resets the slot with word(source) unless source is that slot.
GT_FUNCTION(0x08A74758u, func_08A74758, Word, (Game &game, Ptr<Object_08A74418> self, u32, Ptr<Object_08A74758_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<u32> slot = address_of(self->f14);
    const u32 value = source->f0;
    if (value == 0u) {
        if (source == slot) return 0u;
        frame.close();
        return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), 0u);
    }
    const Ptr<Object_0881B068> child = *slot;
    if (child != 0u) {
        const u32 result = call_virtual(game, child, 0x28u, {child}).v0;
        if (result != 0u) {
            const Ptr<Object_0881B068> receiver = *slot;
            if (receiver == 0u) gt_core_null_object_check(game);
            frame.close();
            return call_slot(game, receiver, 0x64u, {receiver, source}).v0;
        }
        if (source == slot) return result;
    } else if (source == slot) {
        return value;
    }
    frame.close();
    return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), source->f0);
}

// Can any of `count` points (x y z each, at any alignment) be inside the view? 0 when all of them are outside
// one same plane of the view volume, by the matrix 0x08B56C34 gives.
GT_FUNCTION(0x08B543B4u, func_08B543B4, Word, (Game &game, u32 count, u32 point)) {
    GT_FRAME(0x10u);
    GT_LOCAL(u32, local_C, 0xCu);
    const u32 matrix = func_08B56C34(game, pointer_cast<Object_08B55BC0>(&g_08D6D0E0));
    for (u32 column = 0u; column < 4u; ++column)
        vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + column * 0x10u);
    // One sign bit for each axis: every point so far is outside of that plane.
    u32 all_below = 0x00808080u;
    u32 all_above = 0x00808080u;
    do {
        const u32 x = unaligned_word(game, point);
        const u32 y = unaligned_word(game, point + 4u);
        const u32 z = unaligned_word(game, point + 8u);
        vfpu::move_to(game.ctx, x, 0x00u);
        vfpu::move_to(game.ctx, y, 0x20u);
        vfpu::move_to(game.ctx, z, 0x40u);
        vfpu::transform(game.ctx, 1u, 0x24u, 0u, 4u, 3u);
        vfpu::prefix(game.ctx, 1u, 0xF00FFu);  // the target reads as -w, -w, -w, -w
        vfpu::compare3(game.ctx, 0u, 1u, 1u, 4u, 5u);
        vfpu::prefix(game.ctx, 0u, 0xFFu);  // the source reads as w, w, w, w
        vfpu::compare3(game.ctx, 1u, 1u, 1u, 4u, 5u);
        vfpu::pack_ints(game.ctx, 1u, 0x00u, 0u, 4u);
        vfpu::pack_ints(game.ctx, 1u, 0x20u, 1u, 4u);
        vfpu::store_scalar(game.rt, game.ctx, 0x00u, address_of(local_C));
        all_below &= local_C;
        vfpu::store_scalar(game.rt, game.ctx, 0x20u, address_of(local_C));
        all_above &= local_C;
        if ((all_below | all_above) == 0u) return 1u;
        point += 0xCu;
        --count;
    } while (count != 0u);
    return 0u;
}

} // namespace gt::game
