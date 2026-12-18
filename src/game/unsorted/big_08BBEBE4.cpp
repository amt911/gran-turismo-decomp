// Big function 0x08BBEBE4 (a0 = begin, a1 = end): releases the std::string held in word 0 of each 16-byte element of
// [a0, a1) (libstdc++ copy-on-write strings: the rep sits 0xC below the characters). The shared empty rep 0x08D75298 is
// left alone; any other rep's count (chars - 4) goes through 0x08B60804 (__exchange_and_add, by -1) and a rep whose
// previous count was not positive is destroyed by 0x08B93554(rep, a frame slot). v0 = the last call's / load's value
// (untouched for an empty range).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BBEBE4 {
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

void release_element(Runtime &rt, AllegrexContext &ctx, u32 chars, GuestFrame &frame) {
    constexpr u32 kEmptyRep = 0x08D75298u;
    const u32 rep = chars - 0xCu;
    if (rep == kEmptyRep) return;
    const u32 previous = call_set(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu}).v0;
    if (static_cast<std::int32_t>(previous) <= 0) call_set(rt, ctx, 0x08B93554u, {rep, frame.at(0u)});
}

void func_08BBEBE4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    u32 element = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    if (element == end) return;
    u32 chars = word(rt, element);
    ctx.gpr[2] = chars;
    for (;;) {
        element += 0x10u;
        release_element(rt, ctx, chars, frame);
        if (element == end) break;
        chars = word(rt, element);
        ctx.gpr[2] = chars;
    }
}

}  // namespace
}  // namespace big_08BBEBE4
}  // namespace gt::game

GT_DECOMP(0x08BBEBE4u, gt::game::big_08BBEBE4::func_08BBEBE4, gt::ReturnKind::Word);
