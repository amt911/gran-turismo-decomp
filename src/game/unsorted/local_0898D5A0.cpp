// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_list_node(Game &game, u32 link, u32 sentinel, u32 scratch) {
    const u32 node = link - 0xCu;
    if (node == sentinel) return;
    const s32 refs = static_cast<s32>(func_08B60804(game, link - 0x4u, 0xFFFFFFFFu));
    if (refs <= 0) func_08B8542C(game, node);
}

void release_vector(Game &game, u32 vec) {
    const u32 begin = word(game, vec);
    if (begin == 0u) return;
    func_08A5BC54(game, begin);
}

} // namespace

// 0x0898D5A0 (a0 = this): the vtable pair, two list nodes and two vectors released, then the tail work on this + 0xF0 and this.
GT_FUNCTION(0x0898D5A0u, func_0898D5A0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 sentinel = 0x08D74FD0u;
    const u32 scratch = frame.at(0u) + 0x3u;
    const u32 link = word(game, self + 0x1F4u);
    put(game, self, 0x08CBC030u);
    put(game, self + 0x38u, 0x08CBC26Cu);
    release_list_node(game, link, sentinel, scratch);
    gt_core_holder_destroy(game, self + 0x1E0u);
    put(game, self + 0xF0u, 0x08CCE158u);
    const u32 vec_a = self + 0x1D4u;
    func_08BEEA84(game, word(game, vec_a), word(game, vec_a + 4u));
    release_vector(game, vec_a);
    const u32 vec_b = self + 0x1BCu;
    func_08BEEA84(game, word(game, vec_b), word(game, vec_b + 4u));
    release_vector(game, vec_b);
    release_list_node(game, word(game, self + 0x120u), sentinel, frame.at(0u));
    func_0897D548(game, self + 0xF0u);
    return func_0896BC0C(game, self);
}

} // namespace gt::game
