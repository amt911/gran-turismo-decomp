// Functions that share the helpers of this file.
#include "gt/globals/08CBC.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void destroy_range(Game &game, u32 first, u32 last, u32 destroy, u32 marker) {
    if (first == 0u || first == last) return;
    u32 element = last;
    do {
        element -= 0xCu;
        call_address(game, destroy, {word(game, element), word(game, element + 4u), marker});
        const u32 pointer = word(game, element);
        if (pointer != 0u) gt_libc_free(game, pointer);
    } while (element != first);
}

} // namespace

GT_FUNCTION(0x089DBE58u, mImageShape_destroy_2, Word, (Game &game, Ptr<mImageShape> self)) {
    constexpr u32 kEmptyStringRep = &g_empty_string_sentinel;
    constexpr u32 kDestroyFirst = 0x08C06684u;
    constexpr u32 kDestroyOther = 0x08BF0BF0u;
    GT_FRAME(0x30u);
    self->method_table = methods_of_mImageShape;
    self->f38 = methods_08CBC970;
    gt_core_holder_destroy(game, self + 0x13Cu);
    gt_core_holder_destroy(game, self + 0x138u);
    const u32 chars = self->image_path;
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        if (static_cast<s32>(exchange_and_add(game, chars - 4u, 0xFFFFFFFFu)) <= 0)
            String_free_block(game, rep);
    }
    destroy_range(game, self + 0x11Cu, self + 0x134u, kDestroyFirst, frame.at(2u));
    destroy_range(game, self + 0x104u, self + 0x11Cu, kDestroyOther, frame.at(1u));
    destroy_range(game, self + 0xECu, self + 0x104u, kDestroyOther, frame.at(0u));
    return mWidget_destroy_2(game, pointer_cast<mWidget>(self));
}

} // namespace gt::game
