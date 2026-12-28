// Functions that share the helpers of this file.
#include "gt/types/0880.hpp"
#include "gt/types/shared.hpp"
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

GT_FUNCTION(0x0880E024u, func_0880E024, Float, (Game &game, Ptr<Object_0880E024> holder, Ptr<Object_0880E024_1> target, u32 index, u32 number, float first, float second)) {
    Frame frame(game, 0x30u);
    const Ptr<Vector4> table = holder->f0;
    const s32 count = trunc_w_s(table->z);
    const Ptr<Vector4> record = table + ((number - static_cast<u32>(count - 1)) << 4);
    (void)func_089DB078(game, target, index, record->x, record->y, record->z, record->w);
    const Ptr<Vector4> current = holder->f0;
    const float third = hot::psp_mul(record->z, current->x);
    const float fourth = hot::psp_mul(record->w, current->y);
    (void)func_089DAEA0(game, target, index, first, second, third, fourth);
    return hot::psp_mul(record->z, holder->f0->x);
}

} // namespace gt::game
