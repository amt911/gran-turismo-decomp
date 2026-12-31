// Functions that share the helpers of this file.
#include "gt/globals/08CF6.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Empties the buffer {begin, end, capacity}: moves it into `moved` on the stack, destroys its elements and frees its storage.
template <class Destroy>
void empty_buffer(Game &game, u32 buffer, u32 moved, Destroy destroy) {
    const u32 begin = word(game, buffer);
    const u32 end = word(game, buffer + 4u);
    const u32 capacity = word(game, buffer + 8u);
    put(game, moved, begin);
    put(game, moved + 4u, end);
    const u32 first = word(game, moved);
    const u32 last = word(game, moved + 4u);
    put(game, buffer, 0u);
    put(game, buffer + 4u, 0u);
    put(game, buffer + 8u, 0u);
    put(game, moved + 8u, capacity);
    destroy(game, first, last);
    const u32 storage = word(game, moved);
    if (storage != 0u) gt_libc_free(game, storage);
}

} // namespace

// Resets `self` after mWidget_reset_value_and_destroy_tree(self, x): clears bits 10..12 of self+0x140 and self+0x1B8 / +0x1BC, empties two slots of
// three buffers (self+0xEC, +0x104, +0x11C), then gives self+0x138 and self+0x13C each a fresh value from func_089E4C14.
GT_FUNCTION(0x089DEA00u, mImageShape_reset_value_and_destroy_tree, Word, (Game &game, Ptr<mImageShape> self, u32 x)) {
    GT_FRAME(0x60u);
    mWidget_reset_value_and_destroy_tree(game, pointer_cast<Object_08969B48>(self), x);
    const u32 bits = word(game, self + 0x140u);
    self->reload_flag = 0u;
    put(game, self + 0x140u, bits & ~0x1C00u);
    self->f1BC = 0u;
    for (u32 slot = 0u; slot < 2u; ++slot) {
        empty_buffer(game, self + 0xECu + slot * 0xCu, frame.at(0x24u), func_08BF0BF0);
        empty_buffer(game, self + 0x104u + slot * 0xCu, frame.at(0x18u), func_08BF0BF0);
        empty_buffer(game, self + 0x11Cu + slot * 0xCu, frame.at(0xCu), func_08C06684);
    }
    GT_LOCAL(u32, first, 8u);
    func_089E4C14(game, &first, &g_empty_holder);
    if (self + 0x138u != address_of(first)) gt_core_holder_reset(game, self + 0x138u, first);
    gt_core_holder_destroy(game, &first);
    GT_LOCAL(u32, second, 4u);
    func_089E4C14(game, &second, &g_empty_holder);
    if (self + 0x13Cu != address_of(second)) gt_core_holder_reset(game, self + 0x13Cu, second);
    return gt_core_holder_destroy(game, &second);
}

} // namespace gt::game
