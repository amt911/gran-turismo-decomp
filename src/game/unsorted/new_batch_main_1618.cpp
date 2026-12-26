// Main-session batch 1618 (draft, UNVERIFIED): functions written by hand from `tools.disasm` as structured C, several
// started from earlier drafts (0x08B7B2E4 and 0x08C7A688 from batch 14, commit db6a712) and repaired against the asm.
// Delay slots are read as "before the branch / call" (a value set there is set before the callee runs), `v0` ends as the
// asm leaves it on every exit path, and every callee-saved register the original keeps a value in stays untouched: the
// work lives in C++ locals, never in ctx.gpr[16..23], so nothing has to be saved or restored. No names: none has
// evidence beyond what its comment says.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1618 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u64 = std::uint64_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;

// A `jal`: afterwards v0 holds the callee's result, as the instruction after the call sees it.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same where the code after the call reads v1 or f0: those are the callee's.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<u16>(value)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<u8>(value)); }

// 0x088DCEF4 (a0 = state, a1 = index): the element a1 of a 760-byte record array (base word at +0xC0) is handed to
// 0x08E9054 with the word at +0x618, the low half of `word(state + 0x14)`'s +0x20 field read through 0x08FE518 (its
// `v0 = v1 != 0 ? v1 : 0`) and f12 = 0; a3 = 0.

// 0x0885F22C (a0 = object holder, f12 = a value): the value is stored as a float at word(a0) + 0x4634 and clamped below at
// 2 (f20 = 0 when it is negative, 2 when it is at most 1, 2 * value otherwise: `bc1fl` runs its delay slot only when the
// branch is not taken), then 0x0885F0B8's object gets f20 + 1 at +0x18. v0 = that object.

// 0x08B7B2E4 (a0 = a 0x5C-byte record): the callee-saved registers and f20..f31 are stored into it (no frame, nothing
// restored). v0 = 0.

// 0x08C7A688 (a0 = this, a1 = source): the source's vtable word goes to this, its +0x20 goes to this + the offset the
// vtable keeps at -0xC, its +0x24 to this + 8; then 0x08C786B4(this + 0xC, that +0x20 value) and 0x08C553B0(this, source + 4).
// v0 = the last call's result.

// 0x08A7C8A4 (a0 = this, a2 = a parameter): two stack objects (sp and sp + 4) are built by 0x08A69654 and 0x08A74F00 (the
// second from the first and the parameter), handed to 0x08A7C5C8(this, sp + 4), and released by 0x08A5B9EC and 0x08A69D68.

// 0x08A7C910: the same shape as 0x08A7C8A4 with the second builder 0x08A74A4C.

// 0x08A7C97C: the same shape as 0x08A7C8A4 with the first builder 0x08A69B3C.

// 0x08A7C9E8: both builders differ from 0x08A7C8A4 (0x08A69B3C and 0x08A74A4C).

// 0x08B1CD20 (a0 = a buffer descriptor, a1 = a format, a2..t3 = six arguments): a six-word record of the arguments is built
// at sp + 0x28 and its address is also the fifth argument on the stack; 0x08B375C8(buffer + word(+8), word(+4) - word(+8),
// a1, &record) formats into the buffer ((+0) is its base, (+4) its end, (+8) the write offset), then 0x08B1CB80(this).

// 0x08993E5C (a0 = this, a1 = a parameter): 0x08A0D658(this, a1), vtable 0x08CC89D0, the table at +0x38 = 0x08CC8C28, the
// member at +0x120 built by 0x08A17B10(self + 0x120, a1), words +0x134..+0x14C zero. v0 = that call's result.

} // namespace
} // namespace new_batch_main_1618
} // namespace gt::game

#define NEW1618(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1618::name, gt::ReturnKind::kind)
