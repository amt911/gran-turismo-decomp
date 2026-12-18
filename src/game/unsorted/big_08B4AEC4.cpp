// Big function 0x08B4AEC4 (a0 = out, a1 = first vector, a2 = second vector, f12 = t): out = first * (1 - t) + second * t
// over three floats. Each vector is copied to the frame (raw words, as lwc1/swc1 do), scaled in place by 0x08B4A5E8
// (a0 = the vector, f12 = the factor) and the two are added by 0x08B4AA34 (out, lhs, rhs) into a third frame vector,
// which is copied to a0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08B4AEC4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

void copy_vector(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 12u; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}

} // namespace

void func_08B4AEC4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 out = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const float t = ctx.fpr[12];
    copy_vector(rt, frame.at(0xCu), first);
    call_guest(rt, ctx, 0x08B4A5E8u, {frame.at(0xCu)}, {1.0f - t});
    copy_vector(rt, frame.at(0u), second);
    call_guest(rt, ctx, 0x08B4A5E8u, {frame.at(0u)}, {t});
    copy_vector(rt, frame.at(0x18u), frame.at(0xCu));
    ctx.gpr[2] = call_guest(rt, ctx, 0x08B4AA34u, {frame.at(0x18u), frame.at(0x18u), frame.at(0u)});
    copy_vector(rt, out, frame.at(0x18u));
    ctx.fpr[0] = std::bit_cast<float>(word(rt, out));
}

} // namespace big_08B4AEC4
} // namespace gt::game

GT_DECOMP(0x08B4AEC4u, gt::game::big_08B4AEC4::func_08B4AEC4, gt::ReturnKind::Word);
