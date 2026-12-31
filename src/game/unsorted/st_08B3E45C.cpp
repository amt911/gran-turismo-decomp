// Structured rewrites of functions from 08B3E45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B6.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3E45C {

using namespace gt::game::structured;

namespace {

// With two NaN operands the first argument's payload wins, whatever order the host compiler picks: keep the argument order.
static float mul_r304(float a, float b) { return std::isnan(a) ? a + a : psp_mul(a, b); }
static float add_r304(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

} // namespace st_08B3E45C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B3E45C;

// Formats `time` into `buffer` between calls of 0x08B79794: first with 0, then with the word at object+0x10, and at the end with what
// 0x08B7BBF4 made of the first call's result, which is then freed. Clears the first byte of the buffer when 0x08B7BC8C gave zero.
GT_FUNCTION(0x08B61010u, format_time_in_locale, Void, (Game &game, Ptr<Object_08B61010> object, Ptr<u8> buffer, u32 size, Ptr<s8> format, Ptr<Object_08B61010_4> time)) {
    GT_FRAME(0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const u32 current = set_name_if_known(game, 0u, 0u);
    const Ptr<u8> kept = duplicate_string_2(game, current);
    set_name_if_known(game, 0u, object->name);
    const u32 result = format_time_2(game, buffer, size, format, time);
    set_name_if_known(game, 0u, kept);
    gt_libc_free(game, kept);
    if (result == 0u) *buffer = 0u;
}

} // namespace gt::game
