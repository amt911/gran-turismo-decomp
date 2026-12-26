// New batch 902 (main session, draft-only): constructors and float helpers the gate could not pose inputs for, written by hand
// from `tools.disasm`; role words describe access shapes, none is a game name. Input shapes live in
// shapes_main902.txt (config/synth_shapes format): one line per function, asm evidence next to it.
//
// Every call passes the argument registers the original sets before the jal (`call_set`); the delay slot of a `jal` runs
// before the call; v0 is set as the original leaves it on every path; frames that callees read are reproduced
// (`GuestFrame`, offsets as in the original), the dead stack is not.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_902 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of the callee are what the next instruction sees, like the original's registers.
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// The same with float argument registers (f12-f15) as well.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
// `ins rt, rs, pos, size`: the size bits at pos of `base` become the low bits of `value`, the rest stand.
inline u32 ins(u32 base, u32 value, unsigned position, unsigned size) {
    const u32 low = size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u);
    const u32 mask = low << position;
    return (base & ~mask) | ((value << position) & mask);
}
// Signed half of a word: `srl v, x, 31; addu v, v, x; sra v, v, 1` — a division by two truncating toward zero.
inline s32 half_word(s32 value) { return value / 2; }

// 0x089A5DD0: constructor — two vtables, a name/descriptor call at +0x128, a flag word at +0x138 (bit 7 from the global byte
// at 0x08CF38F0), two two-way lists and a flag word at +0x60; v0 is that last word.

// 0x08918498: two matrix products over a stack matrix built from an array element (a0 + 4*a1 + 8) and two stack vectors;
// the projected point goes to a3 and v0 is whether the depth was positive.

// 0x08A13FC8: constructor — a base call, a vtable, a descriptor looked up through two calls and a stack record, four
// sub-objects, a float pair and a long block of zeroed fields; v0 is the last registration call's answer.

// 0x08984608: constructor — a vtable at +0, three two-word float/flag records built through 0x08964224 + 0x0896418C, a byte
// flag block and two 32-byte allocations split into two halves; v0 is the second half's end.

} // namespace
} // namespace new_batch_main_902
} // namespace gt::game

#define NEW902(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_902::name, gt::ReturnKind::kind)
