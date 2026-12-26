// New batch main 1927: functions drafted from tools.disasm (main session). Structured C: named typed locals,
// `G[n]` only at the call boundary, delay slots read as "before the call / branch", a branch-likely's delay slot
// only when the branch is taken, v0 as the original leaves it on every path. Draft batch, not verified by the
// differential gate; nothing here is claimed done until the gate passes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1927 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u8 = std::uint8_t;

// A guest call whose v0 / v1 / f0 stay in the context as the callee left them.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    return call_full(rt, ctx, target, arguments).v0;
}
inline s32 sext8(u32 value) { return static_cast<s32>(static_cast<std::int8_t>(value)); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// Releases one use of a shared object: use count (+4) down, then virtual slot 8; weak count (+8) down, then slot 0xC.
// The `ll/sc` pair is a plain read-modify-write here (single-threaded); true when the old count was 1.
inline bool count_down(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    put(rt, address, old - 1u);
    return old == 1u;
}
inline void call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    const GuestResult result = call_guest(rt, ctx, function, {object}, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline void release_shared(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (!count_down(rt, ctx, object + 4u)) return;
    call_slot(rt, ctx, object, 8u);
    if (count_down(rt, ctx, object + 8u)) call_slot(rt, ctx, object, 0xCu);
}

// func_08B00484(self = a0, owner = a1, position = a2, orientation = a3, extra = t0, source = t1, flags_lo = t2,
// flags_hi = t3, arg8 = stack +0x60, arg9 = stack +0x64, arg10 = stack +0x68): fills the object's transform,
// flags (a half at +0xE2 from the masked bytes), the -1 halves, and the three sub-objects at +0x80 / +0x8C; the
// orientation/position blocks go to func_08BAE278 -> func_08BAC284, then a further 8 calls. two flags are
// `movz`/`movn` defaults (0x10 only when t3 != 0, 0x20 only when arg8 == 0, 0x80 only when arg10 == 0).

// func_08950438(self = a0, flag_a = a1, flag_b = a2, flag_c = a3, state = t0): reads the block at (self + 0xC) +
// 0x270, runs func_08949E8C(self) (its v0 is the time), func_0895534C (count), func_08955960 (a float) and
// func_0895596C (another float), then sets a state word and picks one of three byte flags from time windows of
// 1000 / 300 / 500 / 1000 units and the two floats (0.1f / 0.7f). v0 = 1 when a flag was set on the last test, else 0.

} // namespace
} // namespace new_batch_main_1927
} // namespace gt::game

#define NEW1927(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1927::name, gt::ReturnKind::kind)
