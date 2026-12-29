// Functions that share the helpers of this file.
#include "gt/globals/08CB0.hpp"
#include "gt/globals/08CD3.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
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
    if (header == &g_08D74FD0) return;
    const s32 count = static_cast<s32>(func_08B60804(game, block - 4u, 0xFFFFFFFFu));
    if (count <= 0) func_08B8542C(game, header);
}

} // namespace

// 0x08A755B4 (a0 = out, a1 = source, a2 = arg, a3 = last): three temporaries at sp+4, sp+8 and sp+0xC, released in that order.
GT_FUNCTION(0x08A755B4u, func_08A755B4, Word, (Game &game, Ptr<Object_08A7531C> out, Ptr<Object_08A755B4_1> source, Ptr<Object_08808D54> arg, Ptr<u32> last)) {
    GT_FRAME(0x30u);
    const u32 sp = frame.at(0u);
    const Ptr<u32> t1 = sp + 4u;
    const Ptr<u32> t2 = sp + 8u;
    const Ptr<Object_08A755B4_t3> t3 = sp + 0xCu;
    func_08A98220(game, address_of(out->f0), source);
    out->f0 = methods_08CD3AE8;
    func_08A7F8E8(game, t1, arg, 0u, text_08CB0D94);
    func_08B88F44(game, pointer_cast<Object_08B88F44>(t2), t1);
    func_08BEED1C(game, pointer_cast<Object_08BEED1C>(t2), text_08CB0D94, 2u);
    const Ptr<Object_08A755B4_inner> inner = source->f0;
    const Ptr<u8> s2 = inner->f4;
    func_08B88F44(game, pointer_cast<Object_08B88F44>(t3), t2);
    const u32 r = gt_libc_strlen(game, s2);
    func_08BEED1C(game, pointer_cast<Object_08BEED1C>(t3), s2, r);
    func_08A69654(game, out + 0x14u, t3);
    own_release_block(game, t3->f0, sp + 2u);
    own_release_block(game, *t2, sp + 1u);
    own_release_block(game, *t1, sp);
    return func_08A76ABC(game, out + 0x18u, last);
}

} // namespace gt::game
