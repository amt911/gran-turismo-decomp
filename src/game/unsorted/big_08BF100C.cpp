// Big function 0x08BF100C (a0 = begin, a1 = end, a2 = destination): copies the 0x24-byte records [a0, a1) to the
// destination, word by word in order (0x0..0x20), skipping a null destination slot but still advancing it; v0 = the
// destination after the last record (a2 itself when the range is empty). Part of the vector<36-byte element> helpers.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BF100C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal` with its argument registers set as the original sets them (a0 in order); afterwards v0 / v1 / f0
// are the callee's.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08BF100C(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kRecord = 0x24u;
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 out = ctx.gpr[6];
    if (source == end) {
        ctx.gpr[2] = out;
        return;
    }
    for (;;) {
        if (out != 0u) {
            for (u32 offset = 0u; offset <= 0x20u; offset += 4u) put(rt, out + offset, word(rt, source + offset));
        }
        source += kRecord;
        out += kRecord;
        if (source == end) break;
    }
    ctx.gpr[2] = out;
}

}  // namespace
}  // namespace big_08BF100C
}  // namespace gt::game

GT_DECOMP(0x08BF100Cu, gt::game::big_08BF100C::func_08BF100C, gt::ReturnKind::Word);
