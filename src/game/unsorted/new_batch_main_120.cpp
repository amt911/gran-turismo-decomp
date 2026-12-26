// New batch main-120 (draft, unverified). Structured C from tools.disasm: small constructors / destructors, list helpers and float helpers.
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate; drop what never compares.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_120 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A `jal`: v0 is the callee's result.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `jal` with float arguments (f12, f13, ...); v0 / v1 / f0 back as the callee left them; returns f0.
float callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
float bitf(u32 bits) { return std::bit_cast<float>(bits); }
// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// 0x0887336C (a0 = this): destructor. The owned object at +0x60 (when set) has its virtual at +0 of its vtable called with
// (it, word +0x5C); both fields are cleared; then 0x08AF484C(this + 0xC). v0 = that call's result.

// 0x0886A704 (a0 = this): constructor. A 0x4244-byte object from 0x08B62344, set up by 0x0886A5C8, stored at +4; a function-local
// static (guard byte 0x08D752D0, slot 0x08D752D8) is created on first use and its address stored at +8. v0: 0x000A0000 when the
// guard was set, else the acquire's answer (0) or the release call's result.

} // namespace
} // namespace new_batch_main_120
} // namespace gt::game

#define NEWMAIN120(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_120::name, gt::ReturnKind::kind)
