// Main batch 2293: 0x0882D758, re-drafted from `tools.disasm` (it had faulted because the second smart-pointer build call reads a1, which
// the asm sets again in a delay slot). 0x08B17848 was here too: it calls setjmp, so it stays recompiled (README, "What stays recompiled").
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2293 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x0882D758 (a0 = self): the base constructor 0x08A2A154(self) then the vtable 0x08CBBBC0 at +0; a 0x10-byte block from
// 0x08B62344(0x10) is built by 0x08865D1C(block) with 0x08A21F8C(block + 8, 0x08CF6ED8) and 0x08835AA8(block + 0xC,
// 0x08CF6ED8) — the asm re-loads a1 with that same constant before each of the two, and the second one dereferences it — and
// stored at +0x18. The one-time global 0x08D75160 (vtable 0x08CBE908 stored at 0x08D75168) is initialized when its signed byte
// is zero and 0x08B6441C(0x08D75160) answers non-zero; +0x1C = 0x08D75168, then 0x08860050(block) answers into +0x14.

} // namespace
} // namespace new_batch_main_2293
} // namespace gt::game

#define NEW2293(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2293::name, gt::ReturnKind::kind)
