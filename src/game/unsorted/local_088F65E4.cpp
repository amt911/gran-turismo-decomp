// Functions that share the helpers of this file.
#include "gt/functions/088F.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Stores the two floats at self + 0x18 and + 0x20, turns the second (through 0x08B70F28 and the double helpers: times pi, then
// 0x08B71720 with 180.0) into an angle, and leaves 0x08B662C4(angle) at self + 0x24 and 0x08B66524(angle) at self + 0x28.
GT_FUNCTION(0x088F65E4u, func_088F65E4, Void, (Game &game, u32 self, float first, float degrees)) {
    Frame frame(game, 0x20u);
    put_float(game, self + 0x18u, first);
    put_float(game, self + 0x20u, degrees);
    const u64 wide = func_08B70F28(game, degrees);
    const u64 scaled = func_08B71394(game, static_cast<u32>(wide), static_cast<u32>(wide >> 32), 0x54442D18u, 0x400921FBu);
    const u64 radians = func_08B71720(game, static_cast<u32>(scaled), static_cast<u32>(scaled >> 32), 0u, 0x40668000u);
    const float angle = func_08B71EC8(game, static_cast<u32>(radians), static_cast<u32>(radians >> 32));
    put_float(game, self + 0x24u, func_08B662C4(game, angle));
    put_float(game, self + 0x28u, func_08B66524(game, angle));
}

// Tears down the object: its vtable becomes 0x08CCE158; the vectors at +0xE4 and +0xCC each go through 0x08BEEA84 and free their
// storage (0x08A5BC54) when the begin is not null; the owner at +0x30 is released by 0x08B60804 (and 0x08B8542C when that answers
// 0 or less) unless it is the shared empty one. Returns 0x0897D548(object).
GT_FUNCTION(0x08BEF6F4u, func_08BEF6F4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    put(game, object, 0x08CCE158u);
    const u32 list_e4 = object + 0xE4u;
    func_08BEEA84(game, word(game, list_e4), word(game, list_e4 + 4u));
    const u32 begin_e4 = word(game, list_e4);
    if (begin_e4 != 0u) func_08A5BC54(game, begin_e4);
    const u32 list_cc = object + 0xCCu;
    func_08BEEA84(game, word(game, list_cc), word(game, list_cc + 4u));
    const u32 begin_cc = word(game, list_cc);
    if (begin_cc != 0u) func_08A5BC54(game, begin_cc);
    const u32 owner = word(game, object + 0x30u);
    const u32 header = owner - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 released = func_08B60804(game, owner - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(released) <= 0) func_08B8542C(game, header);
    }
    return func_0897D548(game, object);
}

} // namespace gt::game
