// Structured rewrites of functions from 088DF790 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/088E.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DF790_r2299 {

using namespace gt::game::structured;

namespace {

// The FPU operations with the asm's operand order: a NaN operand comes back quieted, the first operand's first.
static bool nan_operand_r2299(float a, float b, float &out) {
    if (a != a) { out = float_of(bits_of(a) | 0x00400000u); return true; }
    if (b != b) { out = float_of(bits_of(b) | 0x00400000u); return true; }
    return false;
}
static float fadd_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a + b; }
static float fsub_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a - b; }
static float fdiv_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : a / b; }
static float fmul_r2299(float a, float b) { float out; return nan_operand_r2299(a, b, out) ? out : psp_mul(a, b); }

} // namespace

} // namespace st_088DF790_r2299
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DF790_r2299;

// self = object, value = a1: when +0x5D0 or +0x5D4 is zero, locks and unlocks +0x5E8 and re-reads +0x5D4; then
// tail-calls 0x088F9E38(word at +0x5D4, value) with that word also in v0.
GT_FUNCTION(0x088E0B78u, forward_value_to_entry_manager, Void, (Game &game, Ptr<Object_088E0B78> self, u32 value)) {
    const u32 member = self + 0x5E8u;
    Ptr<Object_088F9E38> target = 0u;
    {
        GT_FRAME(0x10u);
        // The caller's s2, s1, s0 and ra: the callees find them in the dead stack.
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        if (self->f5D0 == 0u || self->entry_manager == 0u) {
            gt_libc_page_heap_heap_lock(game, member);
            gt_libc_page_heap_heap_unlock(game, member);
        }
        target = self->entry_manager;
    }
    erase_list_entry_by_key(game, target, value);
}

} // namespace gt::game
