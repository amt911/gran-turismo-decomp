// Functions that share the helpers of this file.
#include "gt/globals/08CDB.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 sext(u32 value, unsigned bits) {
    const unsigned shift = 32u - bits;
    return static_cast<u32>(static_cast<s32>(value << shift) >> shift);
}

// A destructor: set the vtable and, when the byte at +0x43 is set, release the objects at +8 / +0x14 / +0x1C / +0x24 (0x08B61FC0),
// then continue into 0x08B5C280(self).
u32 release_four_then_base(Game &game, u32 self, u32 vtable) {
    {
        GT_FRAME(0x10u);
        const u32 owns = u8_at(game, self + 0x43u);
        put(game, self, vtable);
        if (owns != 0u) {
            for (const u32 offset : {0x8u, 0x14u, 0x1Cu, 0x24u}) {
                const u32 object = word(game, self + offset);
                if (object != 0u) operator_delete_array(game, object);
            }
        }
    }
    return func_08B5C280(game, self);
}

// a0 = self, a1 = a destination string: the 64-bit value at +0x18 / +0x1C goes through `transform(lo, hi, 0, 0x3FF00000)` and is
// written back; 0x08A8B098(scratch, lo, hi) builds a string from the old value, copied into a1 (0x08A5BAD8) unless it is a1 itself
// and released (0x08A5B9EC).
u32 rescale_and_describe(Game &game, u32 self, u32 destination, u32 transform) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 low = word(game, self + 0x18u);
    const u32 high = word(game, self + 0x1Cu);
    const GuestResult scaled = call_address(game, transform, {low, high, 0u, 0x3FF00000u});
    put(game, self + 0x18u, scaled.v0);
    put(game, self + 0x1Cu, scaled.v1);
    high_word_before(game, scaled.v1);
    construct_double_holder_in_place(game, &local_0, high, low, high);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

} // namespace

// a1 = the object: 0x088C4D28(obj) first; if the word at obj+8 points at a block whose byte +3 is 2, the block at
// obj+0x18 supplies bytes +0x98 (gate), +0x97 and +0x99; when either of the last two is set, the halfword
// (+0x99 << 8 | +0x97) is stored at (word obj+0x24) +0x68 and the function tail-calls 0x088BB57C. Otherwise it returns.
GT_FUNCTION(0x088BBE4Cu, Class_08CC3288_propagate_flags_and_advance_seed, Word, (Game &game, Ptr<u32>, Ptr<Object_088BBA00_1> self)) {
    Ptr<Object_088BB57C> target = 0u;
    {
        GT_FRAME(0x10u);
        pass_fifty_or_zero(game, self);
        const Ptr<Object_088BC000_result> block = pointer_cast<Object_088BC000_result>(self->f4.scale_object);
        if (sext(u8(block->mode), 8) != 2u) return block;
        const Ptr<Object_088BB664_1> source = self->point;
        const u32 gate = source->enabled;
        if (gate == 0u) return gate;
        const u32 high_flag = source->high_flag;
        const u32 other = source->level;
        if (high_flag == 0u && other == 0u) return other;
        target = self->state;
        const u32 value = (other << 8) | high_flag;
        target->random_seed = value;
    }
    return advance_random_seed(game, target);
}

// Constructor: stores the vtable 0x08CD2338 at self and runs 0x08A6AFBC(self). When the object at self+0x1C is not the
// 0x08D74FD0 sentinel, 0x08B60804 runs on it (and 0x08B8542C when its result is not positive). Then 0x08A72308(self) and
// 0x08A5BC54(self, 0x24, 4) finish it.
// Destructor-like: vtable 0x08CCD748. 0x08C249F8(*(self+0x18), *(self+0x1C), &tmp) runs first; then when the pointer at
// self+0x18 is set, 0x08A5BC54(it, *(self+0x20) - it, 4). After that 0x08A5B9EC(self+0x14) and 0x08A780B0(self) run, and
// 0x08A5BC54(self, 0x24, 4) finishes.
GT_FUNCTION(0x08A8BC0Cu, func_08A8BC0C, Word, (Game &game, Ptr<Object_08A8BC0C> self, u32 destination)) {
    return rescale_and_describe(game, self, destination, 0x08B71328u);
}

GT_FUNCTION(0x08A8BC94u, func_08A8BC94, Word, (Game &game, Ptr<Object_08A8BC0C> self, u32 destination)) {
    return rescale_and_describe(game, self, destination, 0x08B712B0u);
}

GT_FUNCTION(0x08C58E34u, destroy_releasing_four_then_base, Word, (Game &game, u32 self)) {
    return release_four_then_base(game, self, methods_08CDBAB8);
}

GT_FUNCTION(0x08C58EBCu, MoneypunctCache_destroy, Word, (Game &game, Ptr<Object_08C58EBC> self)) {
    return release_four_then_base(game, self, methods_08CDBAB8);
}

GT_FUNCTION(0x08C58FD4u, func_08C58FD4, Word, (Game &game, u32 self)) {
    return release_four_then_base(game, self, methods_08CDBAC8);
}

GT_FUNCTION(0x08C5905Cu, MoneypunctInternationalCache_destroy, Word, (Game &game, Ptr<Object_08C5905C> self)) {
    return release_four_then_base(game, self, methods_08CDBAC8);
}

} // namespace gt::game
