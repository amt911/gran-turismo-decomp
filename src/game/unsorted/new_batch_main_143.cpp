// New batch main 143 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools.disasm` as structured C; a draft batch, not yet verified by the
// differential gate. The functions are large float / container routines; each is commented with what it does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>
#include <vector>

namespace gt::game {
namespace new_batch_main_143 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call with float arguments (f12...); returns the callee's f0.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
float bits(u32 value) { return std::bit_cast<float>(value); }
// The FPU's int-to-float of an unsigned byte read from memory.
// i * 280: the original builds it as (i * 40) * 8 - i * 40 with i * 40 = (i << 3) + (i << 5).
u32 stride_280(u32 i) {
    const u32 times_40 = (i << 3) + (i << 5);
    return (times_40 << 3) - times_40;
}
float byte_float(Runtime &rt, u32 a) { return static_cast<float>(static_cast<s32>(byte_at(rt, a))); }

constexpr u32 kEmptyRep = 0x08D74FD0u; // the shared empty string representation (refcounted strings: rep = data - 0xC)


// A function-local static float: when the guard byte is clear and 0x08B6441C (guard acquire) says to initialise, the
// value is stored and 0x08B64494 (guard release) called.
void init_static_float(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 value_address, u32 value_bits) {
    if (signed_byte(rt, guard) != 0) return;
    if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, value_address, value_bits);
    call(rt, ctx, 0x08B64494u, {guard});
}

// Shared-pointer control blocks (the original's ll / sc loops, single thread): the use count is at +4, the weak count at +8,
// the virtual at +8 disposes the object and the one at +0xC destroys the block.
void add_reference(Runtime &rt, u32 control) {
    if (control != 0u) put(rt, control + 4u, word(rt, control + 4u) + 1u);
}
// Drops one use of a non-null control block; v0 ends as the original leaves it (1 after each counter update, else the callee's).
void release_reference(Runtime &rt, AllegrexContext &ctx, u32 control) {
    const u32 uses = word(rt, control + 4u);
    put(rt, control + 4u, uses - 1u);
    ctx.gpr[2] = 1u;
    if (uses != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 8u), {control});
    const u32 weak = word(rt, control + 8u);
    put(rt, control + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    if (weak != 1u) return;
    call(rt, ctx, word(rt, word(rt, control) + 0xCu), {control});
}
// *slot = control, taking a use of the new block and dropping one of the old (nothing when they are the same block).
void assign_reference(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 control) {
    if (word(rt, slot) == control) return;
    add_reference(rt, control);
    const u32 old = word(rt, slot);
    if (old != 0u) release_reference(rt, ctx, old);
    put(rt, slot, control);
}

constexpr u32 kMaxRecords = (0x0FFFu << 16) | 0xFFFFu; // the vector's max_size in 16-byte records

} // namespace
} // namespace new_batch_main_143
} // namespace gt::game

#define NEW143(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_143::name, gt::ReturnKind::kind)
