// Functions that share the helpers of this file.
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/shared.hpp"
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
    const s32 refs = static_cast<s32>(exchange_and_add(game, link - 0x4u, 0xFFFFFFFFu));
    if (refs <= 0) String_free_block(game, node);
}

void release_vector(Game &game, u32 vec) {
    const u32 begin = word(game, vec);
    if (begin == 0u) return;
    free_memory(game, begin);
}

} // namespace

// 0x0898D5A0 (a0 = this): the vtable pair, two list nodes and two vectors released, then the tail work on this + 0xF0 and this.
GT_FUNCTION(0x0898D5A0u, mTextFace_destroy_2, Word, (Game &game, Ptr<Object_08969B48> self)) {
    GT_FRAME(0x30u);
    const u32 sentinel = &g_empty_string_sentinel;
    const u32 scratch = frame.at(0u) + 0x3u;
    const u32 link = self->text;
    self->method_table = methods_of_mTextFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CBC26C);
    release_list_node(game, link, sentinel, scratch);
    gt_core_holder_destroy(game, address_of(self->name_string));
    self->f38.fB8 = float_of(methods_08CCE158);
    const Ptr<Object_0898D5A0_vec_a> vec_a = address_of(self->vec_a);
    func_08BEEA84(game, vec_a->f0, vec_a->f4);
    release_vector(game, vec_a);
    const Ptr<Object_0898D5A0_vec_b> vec_b = address_of(self->vec_b);
    func_08BEEA84(game, vec_b->f0, vec_b->f4);
    release_vector(game, vec_b);
    release_list_node(game, self->f38.right_vector.end, sentinel, frame.at(0u));
    func_0897D548(game, self + 0xF0u);
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

} // namespace gt::game
