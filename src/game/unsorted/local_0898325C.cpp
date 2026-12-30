// Functions that share the helpers of this file.
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08D74.hpp"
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

// --- 0898310C / 0898325C: a destructor: stores two vtable words, releases the members at 0x1F8, 0x1F4 and the object at
// 0x1E4, frees the blocks behind 0x1E0, 0x1D4, 0x1BC and 0x120 (each a reference-counted block with a 0xC-byte header,
// released through 0x08B60804 / 0x08B8542C unless it is the shared empty block), then destroys the sub-objects at 0xF0
// and `this`. The two bodies are byte-identical.
u32 destroy_with_members(Game &game, u32 self) {
    GT_FRAME(0x30u);
    const u32 empty = &g_empty_string_sentinel;
    put(game, self, methods_of_mToolTipFace);
    put(game, self + 0x38u, methods_08CCCCF4);
    gt_core_holder_destroy(game, self + 0x1F8u);
    gt_core_holder_destroy(game, self + 0x1F4u);
    clear_string_list(game, self + 0x1E4u);
    u32 block = word(game, self + 0x1E0u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, block - 0xCu);
        }
    }
    put(game, self + 0xF0u, methods_08CCE158);
    func_08BEEA84(game, word(game, self + 0x1D4u), word(game, self + 0x1D8u));
    if (word(game, self + 0x1D4u) != 0u) {
        free_memory(game, word(game, self + 0x1D4u));
    }
    func_08BEEA84(game, word(game, self + 0x1BCu), word(game, self + 0x1C0u));
    if (word(game, self + 0x1BCu) != 0u) {
        free_memory(game, word(game, self + 0x1BCu));
    }
    block = word(game, self + 0x120u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(exchange_and_add(game, block - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, block - 0xCu);
        }
    }
    func_0897D548(game, self + 0xF0u);
    return mWidget_destroy_2(game, self);
}

} // namespace

GT_FUNCTION(0x0898325Cu, mToolTipFace_destroy, Word, (Game &game, Ptr<mToolTipFace> self)) {
    return destroy_with_members(game, self);
}

} // namespace gt::game
