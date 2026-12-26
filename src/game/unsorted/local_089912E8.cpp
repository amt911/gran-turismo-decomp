// Functions that share the helpers of this file.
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
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyStringRep) return;
    const s32 before = static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu));
    if (before <= 0) func_08B8542C(game, rep);
}

} // namespace

GT_FUNCTION(0x089912E8u, func_089912E8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 ref = frame.at(0x4u);
    put(game, self, 0x08CCC840u);
    put(game, self + 0x38u, 0x08CCCA9Cu);
    func_08A399C0(game, ref, 0x08CF6ED8u);
    if (self + 0x12Cu != ref) gt_core_holder_reset(game, self + 0x12Cu, word(game, ref));
    gt_core_holder_destroy(game, ref);

    const u32 first = self + 0x228u;
    const u32 end = self + 0x428u;
    if (first != 0u && first != end) {
        u32 slot = end;
        do {
            slot -= 4u;
            release_string(game, word(game, slot), frame.at(0x3u));
        } while (first != slot);
    }
    put(game, self + 0x130u, 0x08CCE158u);
    {
        u32 vector = self + 0x214u;
        u32 scratch = frame.at(0x2u);
        func_08BEEA84(game, word(game, vector), word(game, vector + 4u));
        const u32 begin = word(game, vector);
        const s32 bytes = static_cast<s32>(word(game, vector + 8u) - begin) >> 2;
        if (begin != 0u) func_08A5BC54(game, begin);
    }
    {
        u32 vector = self + 0x1FCu;
        u32 scratch = frame.at(0x1u);
        func_08BEEA84(game, word(game, vector), word(game, vector + 4u));
        const u32 begin = word(game, vector);
        const s32 bytes = static_cast<s32>(word(game, vector + 8u) - begin) >> 2;
        if (begin != 0u) func_08A5BC54(game, begin);
    }
    release_string(game, word(game, self + 0x160u), frame.at(0x0u));
    func_0897D548(game, self + 0x130u);
    gt_core_holder_destroy(game, self + 0x12Cu);
    return func_08995714(game, self);
}

} // namespace gt::game
