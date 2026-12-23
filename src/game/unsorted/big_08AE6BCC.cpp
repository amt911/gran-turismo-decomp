// 0x08AE6BCC (a0 = the ring list of slots, a1 = the owner key, a2 = the kind 0..12+, a3 = the target value,
// t0 = the step count, t1 = a flag): schedules a value change. It drops the slot a previous call queued for the
// same kind (0x08AE6E94 walks the ring a0 and removes the slot whose half +0x14 is the kind), measures the current
// value of that kind (0x08AE69A0), adds it to the target when the flag is set, clamps the result per kind (the
// jump table at 0x08C919A8: +-0x1000, 0..0x1000, a 0x2000 wrap, 1..0x4000, +-0x1800, or unclamped) and, when it
// differs from the measured one, takes a free slot from the pool whose head the word at 0x08D409C0 holds and fills
// it: owner key +0x10, kind +0x14, clamped value +0x16, measured value +0x18, the float step count*0x08CB6138 at
// +0x20 and 0x08CB613C / that at +0x24, then links it into the ring a0. A zero step count applies the value at once
// (0x08AE6920). v0 is the slot or 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08AE6BCC {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }

} // namespace
} // namespace big_08AE6BCC
} // namespace gt::game

