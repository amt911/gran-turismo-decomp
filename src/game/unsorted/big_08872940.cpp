// Big function 0x08872940 (a0 = a 3-float output, a1 = this): 0x0886B920(word(this + 8), 0x08C9F8A0, 0) looks an object
// up by name, and this's word +0x5C is a record whose word +0x10 (the kind) selects the output:
//   * kind 2 takes the three floats at this + 0x2C;
//   * kind 3 takes the same, then subtracts the vector at this + 0x20 (0x08B4AA68), normalizes the result with the
//     record's word +0x14 as the target length (0x08B4A720 squared length, sqrt, 0x08B4A5E8 scale) and adds the vector
//     at this + 0x20 back (0x08B4AA34);
//   * kind 0 or 1 asks the found object's virtual at +0x28 (object, sp, 0x08C9F8A4) and takes three floats from the
//     frame at +0x30; without an object (and every kind above 3) the output is zero.
// Last the record (read again) offset at +0x18 is added (0x08B4AA34(out, out, record + 0x18)). v0 = the output.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08872940 {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

void func_08872940(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x60u);
    const u32 output = ctx.gpr[4];
    const u32 self = ctx.gpr[5];
    const u32 found = call_guest(rt, ctx, 0x0886B920u, {word(rt, self + 8u), 0x08C9F8A0u, 0u});
    const u32 kind = word(rt, word(rt, self + 0x5Cu) + 0x10u);
    if (kind < 2u && found != 0u) {
        // The object's virtual at +0x28 (object, frame, name) leaves a vector in the frame at +0x30.
        const u32 function = word(rt, word(rt, found) + 0x28u);
        ctx.gpr[2] = function;
        call_guest(rt, ctx, function, {found, frame.at(0u), 0x08C9F8A4u}, {});
        const u32 x = word(rt, frame.at(0x30u));
        const u32 y = word(rt, frame.at(0x34u));
        const u32 z = word(rt, frame.at(0x38u));
        put(rt, output + 4u, y);
        put(rt, output, x);
        put(rt, output + 8u, z);
    } else if (kind == 2u || kind == 3u) {
        put(rt, output + 8u, word(rt, self + 0x34u));
        put(rt, output, word(rt, self + 0x2Cu));
        put(rt, output + 4u, word(rt, self + 0x30u));
        if (kind == 3u) {
            put(rt, frame.at(8u), word(rt, self + 0x28u));
            put(rt, frame.at(4u), word(rt, self + 0x24u));
            put(rt, frame.at(0u), word(rt, self + 0x20u));
            call_guest(rt, ctx, 0x08B4AA68u, {output, output, frame.at(0u)}, {});
            const float scale = float_at(rt, word(rt, self + 0x5Cu) + 0x14u);
            const GuestResult squared = call_guest(rt, ctx, 0x08B4A720u, {output}, {});
            const float length = std::sqrt(squared.f0);
            call_guest(rt, ctx, 0x08B4A5E8u, {output}, {scale / length});
            ctx.gpr[2] = call_guest(rt, ctx, 0x08B4AA34u, {output, output, frame.at(0u)});
        }
    } else {
        put(rt, output, 0u);
        put(rt, output + 4u, 0u);
        put(rt, output + 8u, 0u);
    }
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B4AA34u, {output, output, word(rt, self + 0x5Cu) + 0x18u});
    ctx.gpr[2] = output;
}

} // namespace big_08872940
} // namespace gt::game

GT_DECOMP(0x08872940u, gt::game::big_08872940::func_08872940, gt::ReturnKind::Word);
