// Main-session batch 2271: one function re-drafted from the asm after its batch-2084 gate mismatch (fix_info.txt:
// v0: original 0x08D70000, decompiled 0x08D7C500). The old draft hardcoded the address pair's pre-relocation value;
// the recompiler normalizes the `lui`/`addiu` pair, so the lone `lui` that builds the guard's address leaves
// high_half(0x08D75128) = 0x08D70000 in v0 (FINDINGS 2026-10-31). Shape: a0 is a 0x20-byte object (writes at +0,
// +0x14, +0x18); its globals 0x08D75128 / 0x08D75130 are not expressible as shapes. No name: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2271 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A lone `lui` holds the high half of the relocated address, `(address + 0x8000) & 0xFFFF0000`, not the address minus
// the immediate the disassembly shows (FINDINGS 2026-10-31: the base's 0x4000 hides in the pair).
constexpr u32 high_half(u32 address) { return (address + 0x8000u) & 0xFFFF0000u; }

} // namespace
} // namespace new_batch_main_2271
} // namespace gt::game

#define NEW2271(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2271::name, gt::ReturnKind::kind)
