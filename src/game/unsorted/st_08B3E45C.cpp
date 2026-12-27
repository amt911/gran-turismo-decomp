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

// (a0 = object, a1 = byte address, a2 / a3 / t0 = values): 0x08B79794(0, 0), 0x08B7BBF4(first), 0x08B79794(0, object+0x10),
// 0x08B7BC8C(byte address, a2, a3, t0), 0x08B79794(0, second) and 0x08B35254(second); clears the byte at the address when
// 0x08B7BC8C gave zero. Returns what 0x08B35254 leaves.
GT_FUNCTION(0x08B61010u, func_08B61010, Void, (Game &game, Ptr<Object_08B61010> a0, Ptr<u8> a1, u32 a2, Ptr<s8> a3, Ptr<Object_08B61010_4> a4)) {
    const Ptr<Object_08B61010> object = a0;
    const Ptr<u8> byte_address = a1;
    const u32 arg2 = a2;
    const Ptr<s8> arg3 = a3;
    const Ptr<Object_08B61010_4> arg4 = a4;
    Frame frame(game, 0x20u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0u}, {17u, 4u}, {18u, 8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}});
    const Ptr<u8> first = func_08B79794(game, 0u, 0u);
    const Ptr<u8> second = func_08B7BBF4(game, first);
    func_08B79794(game, 0u, object->f10);
    const u32 result = func_08B7BC8C(game, byte_address, arg2, arg3, arg4);
    func_08B79794(game, 0u, second);
    gt_libc_free(game, second);
    if (result == 0u) *byte_address = 0u;
}

} // namespace gt::game
