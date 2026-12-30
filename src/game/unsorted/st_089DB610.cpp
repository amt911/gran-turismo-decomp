// Structured rewrites of functions from 089DB610 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Compares the two nodes `*arg` and `*(self + 0x134)` (size words 0xC below each) with 0x08B36170 over the smaller size.
// Unless they match as non-empty with `self + 0x13C` set (or both empty), stores one in `self + 0x134` and runs 0x089DB454.
GT_FUNCTION(0x089DB610u, mImageShape_set_image_path, Word, (Game &game, Ptr<mImageShape> self, Ptr<u32> arg, u32, u32, u32, u32, u32, u32)) {
    constexpr u32 kSentinel = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    const Ptr<u32> cell = address_of(self->image_path);
    const Ptr<Object_08838DA8_1> left = *arg;
    const Ptr<Object_08838DA8_1> right = *cell;
    const u32 left_size = word(game, left - 0xCu);
    put(game, frame.at(8u), left_size);
    const u32 right_size = word(game, right - 0xCu);
    put(game, frame.at(0xCu), right_size);
    const Ptr<Object_089DB610_smaller> smaller = right_size < left_size ? frame.at(0xCu) : frame.at(8u);
    const u32 compared = gt_libc_memcmp(game, left, right, smaller->f0);
    if (compared == 0u && left_size == right_size) {
        const u32 size_now = word(game, right - 0xCu);
        if (size_now == 0u) {
            return size_now;
        }
        const u32 field_13c = self->image_id;
        if (field_13c != 0u) {
            return field_13c;
        }
    }
    const u32 size_now = word(game, left - 0xCu);
    if (size_now != 0u) {
        String_assign(game, cell, arg);
    } else {
        put(game, frame.at(4u), kSentinel + 0xCu);
        swap_strings(game, frame.at(4u), cell);
        const u32 stored = word(game, frame.at(4u));
        const u32 node = stored - 0xCu;
        if (node != kSentinel) {
            if (signed_of(exchange_and_add(game, stored - 4u, 0xFFFFFFFFu)) <= 0) {
                String_free_block(game, node);
            }
        }
    }
    return reload_image_from_name(game, self, 1u);
}

// With `flag` set, runs the object's virtual +0x108 on (object, self + 0x160), then ends in 0x089E0768(self, object, flag, 0, 0)
// with the floats at self + 0x150 / 0x154; otherwise ends in 0x08A07B70(self, object, flag).
GT_FUNCTION(0x089E0D60u, draw_textured_or_back_border, Void, (Game &game, Ptr<Object_089BE884> self, Ptr<Object_08809BB0_1> object, Ptr<Object_089E02C4_2> flag)) {
    if (flag == 0u) {
        draw_back_border(game, pointer_cast<Object_08A076B4>(self), object);
        return;
    }
    {
        GT_FRAME(0x10u);
        call_virtual(game, object, 0x108u, {object, self + 0x160u, flag});
    }
    // A call, not tail_call: the callee takes two float arguments.
    const float first = self->f150;
    const float second = self->f154;
    draw_textured_quad_2(game, self, object, flag, 0u, 0u, first, second);
}

} // namespace gt::game
