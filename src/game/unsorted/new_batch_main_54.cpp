// New batch, main session 54: short functions the recompiler emitted, none decompiled before, written by hand as structured C
// from `tools.disasm`. Most are thunks that fetch one or two words and jump or call on (the `lw a0,0(a0)` / vtable-slot
// family, the 0x08C7xxxx `a1 -= *a0; a2 -= a1` argument rebasings, the `a0 += vtable[-3]` this-adjusting forwarders), plus a
// few small initialisers and accessors. v0 is left as the original leaves it on every path, including a value loaded before
// a tail jump. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_54 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call as the compiler issues it: v0 / v1 / f0 keep the callee's values.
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

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
u32 signed_half(u32 value) { return static_cast<u32>(static_cast<std::int16_t>(value)); }

// `j 0x0885F430` with a0 = *a0 in the delay slot; the three instructions after it are not reached from this entry.

// --- 24 bytes
// Copies the half at a1 to a0, then continues with a0 + 4 and the word at a1 + 4; v0 = the original a0.

// --- 28 bytes
// The fifth argument (stack word 0) is 0 in this wrapper and 1 in the next one.

// --- 40 bytes
} // namespace
} // namespace new_batch_main_54
} // namespace gt::game

#define NEW_MAIN54(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_54::name, gt::ReturnKind::kind)
