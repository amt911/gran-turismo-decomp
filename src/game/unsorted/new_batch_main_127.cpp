// New batch main-127 (main session draft, unverified): ten functions the recompiler emitted that no src/ file defines or registers.
// Written by hand from `tools.disasm` as structured C. Skipped (not registered): 0x088B7F74 (float math with jumps into the middle of
// the body), 0x08AE5878 and 0x0892AE14 (jump tables), 0x08A2BA74 (alloca + fp frame), 0x08BB404C (allocator + list insert).
// Every `jal`'s delay slot runs before the callee; `v0` is the last call's result unless the asm sets it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_127 {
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
// A guest call with float arguments that leaves v0/v1/f0 as the callee left them.
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v1 = the vtable (object[0]), the callee = vtable[slot]; the arguments include the object.
GuestResult vcall(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_indirect(rt, ctx, word(rt, table + slot), arguments, {});
}
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kRelease = 0x08A5B9ECu;

// ---------------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08884788 (a0 = object, a2 = chunk): dispatch on the chunk's tag ('DISP', 'REND', 'LPRB'); returns 0.
// One chunk field: 0x08AC2730 builds the reader at `slot`, 0x08AC2894 reads it, 0x08AC26DC closes it.
u32 read_field(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 chunk, u32 index) {
    call(rt, ctx, 0x08AC2730u, {slot, chunk, index});
    const u32 value = call(rt, ctx, 0x08AC2894u, {slot});
    call(rt, ctx, 0x08AC26DCu, {slot});
    return value;
}

// ---------------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------------


// ---------------------------------------------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_127
} // namespace gt::game

#define NEW127(address, name) GT_DECOMP(address, gt::game::new_batch_main_127::name, gt::ReturnKind::Word)
