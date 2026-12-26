// Main-session batch 1111: 28 functions drafted from tools.disasm (draft only, unverified; the gate has not run).
// Skipped: 0x08AD9708 (float argument and return through f12/f0 across two calls) and 0x08AF4B1C (virtual call whose
// a1 leftover the second call reads).
// Vtable constructors: the base constructor gets this (a0) in the first call, the vtable is stored at *this and v0 keeps it.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1111 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// 0x08B2E030: low = 0x08B2DF58() (a0 passed through); v0 = low + 0x7E90 with the carry added to the callee's v1.

} // namespace
} // namespace new_batch_main_1111
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1111::name, gt::ReturnKind::kind)
