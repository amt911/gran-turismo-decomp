// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CAF.hpp"
#include "gt/types/0886.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

u32 owner_target(Game &game, u32 owner, u32 text) {
    const u32 direct = word(game, owner + 0x1Cu);
    if (direct != 0u) return direct;
    const u32 holder = word(game, owner + 0x18u);
    if (holder == 0u) gt_core_null_object_check(game);
    return word(game, holder + 0xCu);
}

} // namespace

// (count at +0x40 minus start at +0x38) / 59.94 as a float, truncated toward zero; -1 when the count is 0.
GT_FUNCTION(0x088DADB4u, func_088DADB4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    float answer = 0.0f;
    float kept_f1 = 0.0f;
    const Ptr<Object_0889867C_1> count = word(game, self + 0x40u);
    GT_FRAME(0x10u);
    if (count == 0u) return 0xFFFFFFFFu;
    const Ptr<Object_088C4D5C> start = word(game, self + 0x38u);
    const u32 span = count - start;
    kept_f1 = static_cast<float>(static_cast<s32>(span));
    const float next_f0 = kept_f1 / std::bit_cast<float>(0x426FC28Fu);
    {
        const float result = func_08B661E8(game, next_f0);
         answer = result;
    }
    const u32 whole = static_cast<u32>(trunc_w_s(answer));
    return whole;
}

GT_FUNCTION(0x08A58FC8u, func_08A58FC8, Void, (Game &game, Ptr<Object_08A58DEC>, Ptr<Object_08A54104_1> owner)) {
    GT_FRAME(0x10u);
    *Ptr<u32>{owner_target(game, owner, text_08CAF864)} = 0u;
}

GT_FUNCTION(0x08B86C5Cu, func_08B86C5C, Word, (Game &game, Ptr<Object_08A54104_1> owner)) {
    GT_FRAME(0x10u);
    return owner_target(game, owner, text_08C97DBC);
}

} // namespace gt::game
