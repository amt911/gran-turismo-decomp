// Functions that share the helpers of this file.
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void own_release_block(Game &game, u32 block, u32 scratch) {
    const u32 header = block - 0xCu;
    if (header == 0x08D74FD0u) return;
    const s32 count = static_cast<s32>(func_08B60804(game, block - 4u, 0xFFFFFFFFu));
    if (count <= 0) func_08B8542C(game, header);
}

} // namespace

// 0x08A755B4 (a0 = out, a1 = source, a2 = arg, a3 = last): three temporaries at sp+4, sp+8 and sp+0xC, released in that order.
GT_FUNCTION(0x08A755B4u, func_08A755B4, Word, (Game &game, u32 out, u32 source, u32 arg, u32 last)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 t1 = sp + 4u;
    const u32 t2 = sp + 8u;
    const u32 t3 = sp + 0xCu;
    func_08A98220(game, out, source);
    put(game, out, 0x08CD3AE8u);
    func_08A7F8E8(game, t1, arg, 0u, 0x08CB0D94u);
    func_08B88F44(game, t2, t1);
    func_08BEED1C(game, t2, 0x08CB0D94u, 2u);
    const u32 inner = word(game, source);
    const u32 s2 = word(game, inner + 4u);
    func_08B88F44(game, t3, t2);
    const u32 r = gt_libc_strlen(game, s2);
    func_08BEED1C(game, t3, s2, r);
    func_08A69654(game, out + 0x14u, t3);
    own_release_block(game, word(game, t3), sp + 2u);
    own_release_block(game, word(game, t2), sp + 1u);
    own_release_block(game, word(game, t1), sp);
    return func_08A76ABC(game, out + 0x18u, last);
}

} // namespace gt::game
