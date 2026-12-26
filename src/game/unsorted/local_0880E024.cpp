// Functions that share the helpers of this file.
#include "gt/functions/0880.hpp"
#include "gt/functions/089D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x0880E024u, func_0880E024, Float, (Game &game, u32 holder, u32 target, u32 index, u32 number, float first, float second)) {
    Frame frame(game, 0x30u);
    const u32 table = word(game, holder);
    const s32 count = trunc_w_s(float_at(game, table + 8u));
    const u32 record = table + ((number - static_cast<u32>(count - 1)) << 4);
    (void)func_089DB078(game, target, index, float_at(game, record), float_at(game, record + 4u), float_at(game, record + 8u), float_at(game, record + 0xCu));
    const u32 current = word(game, holder);
    const float third = hot::psp_mul(float_at(game, record + 8u), float_at(game, current));
    const float fourth = hot::psp_mul(float_at(game, record + 0xCu), float_at(game, current + 4u));
    (void)func_089DAEA0(game, target, index, first, second, third, fourth);
    return hot::psp_mul(float_at(game, record + 8u), float_at(game, word(game, holder)));
}

} // namespace gt::game
