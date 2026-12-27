// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 insert_range_move(Game &game, u32 self, u32 start, u32 end, u32 move, unsigned mask_bits) {
    Frame frame(game, 0x30u);
    const u32 masked = (end - start) & ~((1u << mask_bits) - 1u);
    const u32 tail = word(game, self + 4u) - end;
    gt_libc_memmove(game, start, end, tail);
    call_address(game, move, {tail + start, word(game, self + 4u), frame.at(0u)});
    put(game, self + 4u, word(game, self + 4u) - masked);
    return start;
}

} // namespace

GT_FUNCTION(0x08B8A828u, func_08B8A828, Void, (Game &game, Ptr<Object_088219F8> a0, Ptr<u8> a1, Ptr<u8> a2)) {
    insert_range_move(game, a0, a1, a2, 0x08B8A7C0u, 1u);
}

GT_FUNCTION(0x08BB1324u, func_08BB1324, Void, (Game &game, Ptr<Object_08BB1324> a0, Ptr<u8> a1, Ptr<u8> a2)) {
    insert_range_move(game, a0, a1, a2, 0x08BB1314u, 2u);
}

} // namespace gt::game
