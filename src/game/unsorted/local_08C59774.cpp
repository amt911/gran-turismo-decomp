// Functions that share the helpers of this file.
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// pair_virtual(this, pair *a, pair *b) with the member's vtable slot: a and b copied to the stack (a at +0x10, b at
// +8), then this's virtual at that slot runs with (this, &a copy, &b copy); t2-t5 and v1 hold the words as the
// original leaves them.
u32 pair_virtual(Game &game, u32 self, u32 left_pair, u32 second_pair, u32 slot) {
    const u32 table = word(game, self);
    const u32 b0 = word(game, second_pair);
    const u32 left_high = word(game, left_pair + 4u);
    const u32 left_low = word(game, left_pair);
    const u32 b1 = word(game, second_pair + 4u);
    GT_FRAME(0x40u);
    GT_LOCAL(u32[2], local_8, 8u);
    put(game, frame.at(0x14u), left_high);
    put(game, frame.at(0x10u), left_low);
    local_8[1] = b1;
    local_8[0] = b0;
    const u32 target = word(game, table + slot);
    return call_pointer(game, target, {self, frame.at(0x10u), address_of(local_8[0])}).v0;
}

} // namespace

// Templates of their families (the members are the batch 145 rows below).
GT_FUNCTION(0x08C59774u, call_pair_virtual_for_eight_bytes, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 8u);
}

GT_FUNCTION(0x08C597CCu, func_08C597CC, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 12u);
}

GT_FUNCTION(0x08C59824u, func_08C59824, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 16u);
}

GT_FUNCTION(0x08C5987Cu, func_08C5987C, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 20u);
}

GT_FUNCTION(0x08C598D4u, func_08C598D4, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 24u);
}

GT_FUNCTION(0x08C5992Cu, func_08C5992C, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 28u);
}

GT_FUNCTION(0x08C59984u, func_08C59984, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 32u);
}

GT_FUNCTION(0x08C599DCu, func_08C599DC, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 36u);
}

GT_FUNCTION(0x08C59A34u, func_08C59A34, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 40u);
}

GT_FUNCTION(0x08C59A8Cu, func_08C59A8C, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 44u);
}

GT_FUNCTION(0x08C59AE4u, func_08C59AE4, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 48u);
}

GT_FUNCTION(0x08C5A378u, func_08C5A378, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 12u);
}

GT_FUNCTION(0x08C5A3D0u, func_08C5A3D0, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 16u);
}

GT_FUNCTION(0x08C5A428u, func_08C5A428, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 20u);
}

GT_FUNCTION(0x08C5A480u, func_08C5A480, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 24u);
}

GT_FUNCTION(0x08C5A4D8u, func_08C5A4D8, Word, (Game &game, u32 self, u32 left_pair, u32 right_pair)) {
    return pair_virtual(game, self, left_pair, right_pair, 28u);
}

} // namespace gt::game
