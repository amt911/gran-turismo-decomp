// 0x089A9E58: from the equivalence fuzzer's draft, re-read against the asm and verified with synthetic cases (see the commit).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089A9E58 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
u32 address_high(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}

// --- 0x089A9E58 ---------------------------------------------------------------------------------------------------
// (self = a0, pairs = a1, extra = a2, f12 = a scale): builds two point pairs and hands them to the virtual at vtable
// +0x10C of self. With a positive scale: the direction from pairs[0]/pairs[1] to pairs[2]/pairs[3] times the scale
// halved and divided by its length gives (step_x, step_y), and two steps along pairs (8 bytes each, two points per
// step: (x + step_y, y - step_x) then (x - step_y, y + step_x)) fill frame +0..+0x1F while extra's 16-byte records
// fill frame +0x20..+0x3F; the call gets (self, word 0x08C8CC14, 4, frame, extra ? frame + 0x20 : 0). Otherwise the
// frame gets extra's first and second records around pairs' two points and the call gets (self, word 0x08C8CC24, 2,
// frame + 0x20, extra ? frame : 0). v0 = that answer. The register spins before each block only spend time.
void func_089A9E58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 pairs = ctx.gpr[5];
    const u32 extra = ctx.gpr[6];
    const float scale = ctx.fpr[12];
    GuestFrame frame(ctx, 0x50u);
    if (0.0f < scale) {
        const float first_x = float_at(rt, pairs);
        const float first_y = float_at(rt, pairs + 4u);
        const float delta_x = float_at(rt, pairs + 8u) - first_x;
        const float delta_y = float_at(rt, pairs + 0xCu) - first_y;
        const float factor = (scale * 0.5f) / std::sqrt(psp_mul(delta_x, delta_x) + psp_mul(delta_y, delta_y));
        const float step_x = psp_mul(delta_x, factor);
        const float step_y = psp_mul(delta_y, factor);
        for (u32 i = 0u; i != 4u; i += 2u) {
            const u32 slot = i << 3;
            const u32 next = (i + 1u) << 3;
            const u32 record = extra + i * 8u;  // extra + 0, then extra + 0x10
            if (extra != 0u) {
                put_float(rt, frame.at(0x20u) + slot, float_at(rt, record));
                put_float(rt, frame.at(0x24u) + slot, float_at(rt, record + 4u));
            }
            const float x = float_at(rt, pairs + i * 4u);
            const float y = float_at(rt, pairs + i * 4u + 4u);
            put_float(rt, frame.at(0u) + slot, step_y + x);
            put_float(rt, frame.at(4u) + slot, y - step_x);
            if (extra != 0u) {
                put_float(rt, frame.at(0x20u) + next, float_at(rt, record + 8u));
                put_float(rt, frame.at(0x24u) + next, float_at(rt, record + 0xCu));
            }
            put_float(rt, frame.at(0u) + next, x - step_y);
            put_float(rt, frame.at(4u) + next, step_x + y);
        }
        const u32 target = word(rt, word(rt, self) + 0x10Cu);
        ctx.gpr[2] = address_high(0x08C8CC14u);  // v0 holds the `lui` half when the `jalr` runs
        (void)call_keep(rt, ctx, target, {self, word(rt, 0x08C8CC14u), 4u, frame.at(0u),
                                          extra == 0u ? 0u : frame.at(0x20u), 0u});
    } else {
        if (extra != 0u) {
            put_float(rt, frame.at(0u), float_at(rt, extra));
            put_float(rt, frame.at(4u), float_at(rt, extra + 4u));
        }
        put_float(rt, frame.at(0x20u), float_at(rt, pairs));
        put_float(rt, frame.at(0x24u), float_at(rt, pairs + 4u));
        if (extra != 0u) {
            put_float(rt, frame.at(8u), float_at(rt, extra + 0x10u));
            put_float(rt, frame.at(0xCu), float_at(rt, extra + 0x14u));
        }
        put_float(rt, frame.at(0x2Cu), float_at(rt, pairs + 0xCu));
        put_float(rt, frame.at(0x28u), float_at(rt, pairs + 8u));
        const u32 target = word(rt, word(rt, self) + 0x10Cu);
        ctx.gpr[2] = address_high(0x08C8CC24u);  // v0 holds the `lui` half when the `jalr` runs
        (void)call_keep(rt, ctx, target, {self, word(rt, 0x08C8CC24u), 2u, frame.at(0x20u),
                                          extra == 0u ? 0u : frame.at(0u), 0u});
    }
}


} // namespace
} // namespace big_089A9E58
} // namespace gt::game

#define BIG_089A9E58(address, name, kind) GT_DECOMP(address, gt::game::big_089A9E58::name, gt::ReturnKind::kind)
BIG_089A9E58(0x089A9E58u, func_089A9E58, Word);
