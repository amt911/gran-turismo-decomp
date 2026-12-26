// New batch main 2108 (main-session batch 2108). Phase A functions, structured C from tools.disasm. UNVERIFIED draft.
// func_08B708C4: unsigned 64-bit remainder (a1:a0 mod a3:a2), returned in v0 (low) / v1 (high). The original traps on a
//   zero divisor (`break 0,7`); that path is not reproduced here (C++ `%` by zero is undefined), so the gate must not
//   synthesise a zero divisor for it.
// func_08925424: constructor of a large object at a0 (writes its fields, allocates sub-objects through func_08B62344 and
//   hands each to a builder). Delay-slot copies of v0 are read as the value before the call (the previous allocation).
//   The last builder's v0 is the return value and is left in ctx.gpr[2].
// func_089A81C4 is skipped (stack-array loops and vtable slots not yet understood).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2108 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using u64 = std::uint64_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A callee that also reads t0 as its fifth argument: the caller sets the register before the jump.
u32 call_with_t0(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, u32 t0) {
    ctx.gpr[8] = t0;
    return call(rt, ctx, target, arguments);
}

// The game's allocator (func_08B62344): size in a0, pointer in v0.
u32 alloc(Runtime &rt, AllegrexContext &ctx, u32 size) { return call(rt, ctx, 0x08B62344u, {size}); }

// An 8-byte object: vtable word at +0, zero word at +4 (the asm stores the zero in the delay slot of the next allocation).
u32 vtable_object(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 object = alloc(rt, ctx, 8u);
    put(rt, object, vtable);
    put(rt, object + 4u, 0u);
    return object;
}

constexpr u32 kFloat50 = 0x42480000u;  // 50.0f
constexpr u32 kFloat33 = 0x42040000u;  // 33.0f

}  // namespace

}  // namespace new_batch_main_2108
}  // namespace gt::game

#define NEW3(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2108::name, gt::ReturnKind::kind)
