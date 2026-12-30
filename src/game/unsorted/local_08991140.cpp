// Functions that share the helpers of this file.
#include "gt/globals/08CCC.hpp"
#include "gt/globals/08CCE.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void release_string(Game &game, u32 chars, u32 scratch) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    const s32 before = static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu));
    if (before <= 0) String_free_block(game, rep);
}

} // namespace

GT_FUNCTION(0x08991140u, mTextBoxFace_destroy_2, Word, (Game &game, Ptr<mTextBoxFace> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, ref, 4u);
    self->method_table = methods_of_mTextBoxFace;
    self->f38.method_table = pointer_cast<Object_0897D5D0_0>(methods_08CCCA9C);
    func_08A399C0(game, &ref, &g_empty_holder);
    if (self + 0x12Cu != address_of(ref)) gt_core_holder_reset(game, self + 0x12Cu, ref);
    gt_core_holder_destroy(game, &ref);

    const Ptr<u32> first = self + 0x228u;
    const Ptr<u32> end = self + 0x428u;
    if (first != 0u && first != end) {
        u32 slot = end;
        do {
            slot -= 4u;
            release_string(game, *Ptr<u32>{slot}, frame.at(0x3u));
        } while (first != slot);
    }
    self->f130 = methods_08CCE158;
    {
        Ptr<Object_08991140_vector> vector = address_of(self->f214);
        u32 scratch = frame.at(0x2u);
        func_08BEEA84(game, vector->f0, vector->f4);
        const u32 begin = vector->f0;
        const s32 bytes = static_cast<s32>(vector->f8 - begin) >> 2;
        if (begin != 0u) free_memory(game, begin);
    }
    {
        Ptr<Object_08991140_vector_v2> vector = address_of(self->f1FC);
        u32 scratch = frame.at(0x1u);
        func_08BEEA84(game, vector->f0, vector->f4);
        const u32 begin = vector->f0;
        const s32 bytes = static_cast<s32>(vector->f8 - begin) >> 2;
        if (begin != 0u) free_memory(game, begin);
    }
    release_string(game, word(game, self + 0x160u), frame.at(0x0u));
    func_0897D548(game, address_of(self->f130));
    gt_core_holder_destroy(game, address_of(self->stream_holder));
    return mScrollRange_destroy_2(game, pointer_cast<mScrollRange>(self));
}

} // namespace gt::game
