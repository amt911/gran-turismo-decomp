// Structured rewrites of functions from 0896ABF4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Scales object's rectangle by (f12, f13) and writes it back, then scales and rounds the four integers 0x08966B20 reports
// and hands them to 0x089668D8.
GT_FUNCTION(0x0896ABF4u, mWidget_scale_bounds_and_padding, Word, (Game &game, Ptr<Object_08808D54> object, float scale_x, float scale_y)) {
    GT_FRAME(0x50u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    GT_LOCAL(float, local_C, 0xCu);
    GT_LOCAL(u32, local_10, 0x10u);
    GT_LOCAL(u32, local_14, 0x14u);
    GT_LOCAL(u32, local_18, 0x18u);
    GT_LOCAL(u32, local_1C, 0x1Cu);
    GT_LOCAL(float, local_20, 0x20u);
    GT_LOCAL(float, local_24, 0x24u);
    GT_LOCAL(float, local_28, 0x28u);
    GT_LOCAL(float, local_2C, 0x2Cu);
    refresh_tree_kind_two(game, object, 0u);
    get_rectangle_by_mode(game, pointer_cast<Object_08965BE0>(object), &local_0, &local_4, &local_8, &local_C);
    const float x = psp_mul(local_0, scale_x);
    const float y = psp_mul(local_4, scale_y);
    const float width = psp_mul(scale_x, local_8);
    const float height = psp_mul(scale_y, local_C);
    local_2C = x;
    local_28 = y;
    local_24 = width;
    local_20 = height;
    local_0 = x;
    local_4 = y;
    local_8 = width;
    local_C = height;
    set_bounds_2(game, object, &local_2C, &local_28, &local_24, &local_20);
    reapply_current_size(game, object);
    get_padding(game, object, &local_10, &local_14, &local_18, &local_1C);
    const float first = static_cast<float>(s32_at(game, address_of(local_10)));
    const float second = static_cast<float>(s32_at(game, address_of(local_14)));
    const float third = static_cast<float>(s32_at(game, address_of(local_18)));
    const float fourth = static_cast<float>(s32_at(game, address_of(local_1C)));
    const u32 first_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, first) + 0.5f));
    const u32 second_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_x, second) + 0.5f));
    const u32 third_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, third) + 0.5f));
    const u32 fourth_scaled = static_cast<u32>(gt::trunc_word(psp_mul(scale_y, fourth) + 0.5f));
    local_14 = second_scaled;
    local_1C = fourth_scaled;
    local_10 = first_scaled;
    local_18 = third_scaled;
    return set_padding(game, object, first_scaled, second_scaled, third_scaled, fourth_scaled);
}

} // namespace gt::game
