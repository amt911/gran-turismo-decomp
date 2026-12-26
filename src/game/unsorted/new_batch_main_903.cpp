// New batch main 903 (main-session functions that were never gated with useful inputs). Structured C from tools.disasm.
// Both are constructors: they only store into the object they get in a0 and call their bases / member initialisers, so the
// frames are the prologue's and the return value is the last call's that the asm lets through (v0 untouched to the epilogue).
// To verify: the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_903 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x089B1124 (a0 = object, a1 kept at +0x14, 0x20-byte frame): constructor. Base 0x08A76ACC(this, a1), the vtable at +0,
// then a flat block of words/bytes up to +0x17C (the two floats at +0xA8 / +0xAC come from 0x08CDE764 / 0x08CDE760 and the
// +0xE4 / +0xE8 pair is those globals times 0.5), the 0x089A7644 member at +0x68 and the 0x089B4108 member at +0xB8 with
// +0x74 / +0x80 / +0x8C as its other three arguments, a self-linked pair at +0x178 / +0x17C, then two 0x08B35840
// allocations (0x10 x 0x400 into +0x58, 0x10 x 0x1000 into +0xB0) whose second result is v0.
} // namespace
} // namespace new_batch_main_903
} // namespace gt::game

#define NEW903(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_903::name, gt::ReturnKind::kind)
