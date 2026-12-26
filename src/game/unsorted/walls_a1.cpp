// Functions whose original reaches an import that blocks or has side effects (spec
// docs/superpowers/specs/2026-12-21-synth-blocking-imports-design.md). Hand-written from `tools.disasm`; every import call keeps the
// original's order and argument registers. DRAFT: not yet verified by the gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace walls_a1 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest `jal`: v0 / v1 / f0 afterwards are the callee's.
GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x08B4665C (a0 = this, a1 = packet, a2 = byte flag): receives up to 0x2400 bytes at this+0x8D (import 0x08C7AE30) and hands
// each `u16 length` + 0x1C byte message there to the virtual at vtable +0xB0; a message cut at the end is kept in the packet's
// buffer (+0x40, size at +0x34) and prepended next time.
constexpr u32 kWouldBlock = 0x80410709u;
// 0x08AB7754 (no arguments): reads the console language (system parameter 8), maps it to the game's language id, keeps it only
// if the disc offers it (the list 0x08ABD5EC fills; else its first entry), stores it at 0x08D69524 and passes the matching
// console language and button assignment (parameter 9) to sceImposeSetLanguageMode (0x08C7AC60).
constexpr u32 kRegionName = 0x08CB42D0u;
constexpr u32 kLanguageSlot = 0x08D69524u;
}  // namespace
}  // namespace walls_a1
}  // namespace gt::game

