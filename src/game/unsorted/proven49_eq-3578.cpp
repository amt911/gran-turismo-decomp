// Main-session batch 3578: functions no route reaches, structured C from tools.disasm, to be verified by formal proof.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3578_p49 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A nested call that leaves v0, v1 and f0 as the callee left them.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float first) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {first});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put_byte(Runtime &rt, u32 a, u32 value) { rt.memory().store8(a, static_cast<std::uint8_t>(value)); }

// The callee-saved registers the originals use.
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 s[6];
    float f20;
    explicit SavedRegisters(AllegrexContext &c) : ctx(c), f20(c.fpr[20]) {
        for (int i = 0; i < 6; ++i) s[i] = c.gpr[16 + i];
    }
    ~SavedRegisters() {
        for (int i = 0; i < 6; ++i) ctx.gpr[16 + i] = s[i];
        ctx.fpr[20] = f20;
    }
};

// Two passes over the linked objects of `self` (240-byte records, next index at +0xE8).

// Normalises the path in *path against the base path in *base into the string object `out`; returns `out`.

} // namespace
} // namespace new_batch_main_3578_p49
} // namespace gt::game

#define NEW3578(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3578_p49::name, gt::ReturnKind::kind)
