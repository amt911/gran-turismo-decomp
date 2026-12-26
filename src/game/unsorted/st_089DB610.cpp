// Structured rewrites of functions from 089DB610 on, in address order (each was a register-style body before; same address, same behaviour).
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
GT_FUNCTION(0x089DB610u, func_089DB610, Word, (Game &game, u32 self, u32 arg, u32, u32, u32, u32, u32, u32)) {
    constexpr u32 kSentinel = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    const u32 cell = self + 0x134u;
    const u32 left = word(game, arg);
    const u32 right = word(game, cell);
    const u32 left_size = word(game, left - 0xCu);
    put(game, frame.at(8u), left_size);
    const u32 right_size = word(game, right - 0xCu);
    put(game, frame.at(0xCu), right_size);
    const u32 smaller = right_size < left_size ? frame.at(0xCu) : frame.at(8u);
    const u32 compared = gt_libc_memcmp(game, left, right, word(game, smaller));
    if (compared == 0u && left_size == right_size) {
        const u32 size_now = word(game, right - 0xCu);
        if (size_now == 0u) {
            return size_now;
        }
        const u32 field_13c = word(game, self + 0x13Cu);
        if (field_13c != 0u) {
            return field_13c;
        }
    }
    const u32 size_now = word(game, left - 0xCu);
    if (size_now != 0u) {
        func_08B855E0(game, cell, arg);
    } else {
        put(game, frame.at(4u), kSentinel + 0xCu);
        func_08BEEF60(game, frame.at(4u), cell);
        const u32 stored = word(game, frame.at(4u));
        const u32 node = stored - 0xCu;
        if (node != kSentinel) {
            if (signed_of(func_08B60804(game, stored - 4u, 0xFFFFFFFFu)) <= 0) {
                func_08B8542C(game, node);
            }
        }
    }
    return func_089DB454(game, self, 1u);
}

// With `flag` set, runs the object's virtual +0x108 on (object, self + 0x160), then ends in 0x089E0768(self, object, flag, 0, 0)
// with the floats at self + 0x150 / 0x154; otherwise ends in 0x08A07B70(self, object, flag).
GT_FUNCTION(0x089E0D60u, func_089E0D60, Void, (Game &game, u32 self, u32 object, u32 flag)) {
    if (flag == 0u) {
        func_08A07B70(game, self, object);
        return;
    }
    {
        Frame frame(game, 0x10u);
        call_virtual(game, object, 0x108u, {object, self + 0x160u, flag});
    }
    // A call, not tail_call: the callee takes two float arguments.
    const float first = float_at(game, self + 0x150u);
    const float second = float_at(game, self + 0x154u);
    func_089E0768(game, self, object, flag, 0u, 0u, first, second);
}

} // namespace gt::game
