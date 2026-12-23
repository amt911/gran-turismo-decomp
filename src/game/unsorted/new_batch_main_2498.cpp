// New batch main-2498 (draft, unverified): one function, structured C from tools.disasm, in the style of new_batch_3.cpp.
// A callee-saved register the asm sets is set where the asm does and put back at the end; v0 is the asm's v0 on every exit
// path (including the holder-byte early return); delay slots run before the call they belong to; every argument register a
// callee reads is passed.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2498 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose v0 / v1 / f0 stay in the context as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                  std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// s0-s7, fp and (like the original) f20/f21 are callee-saved: the body sets them where the asm does and the caller's values
// come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8; ++i) gpr_[i] = ctx.gpr[16 + i];
        fp_ = ctx.gpr[30];
        f20_ = ctx.fpr[20];
        f21_ = ctx.fpr[21];
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < 8; ++i) ctx_.gpr[16 + i] = gpr_[i];
        ctx_.gpr[30] = fp_;
        ctx_.fpr[20] = f20_;
        ctx_.fpr[21] = f21_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 gpr_[8];
    u32 fp_;
    float f20_;
    float f21_;
};

// 0x088D0DC4 (a0 = this, a1 = passed on, a2 = a source whose word +4 is an object, a3 = a holder whose byte +0 gates the
// body, t0 = an object): the byte at holder +0 is the early answer (v0), and when it is set the fixed-point word at
// self +0x1C read as a float, times 0x088FB028(object), plus the float at self +0x20 is a limit; the word at self +0x18
// likewise times 0x088FB028(object), plus the float at self +0, is a measurement and only when it is not below the limit
// does the body run. Up to four slots: the fixed-point answer of 0x088D6218(source + 4, index) that is not negative is
// scaled by 0x088FB0C8(object, value), tested by 0x088FB144(object, scaled, self + 4, self + 0) and, when that answers
// positively and the slot's own word at self + 4*index + 0x184 is 0x481907FF, rescaled by 0x088FB17C(object, ...), self's
// byte +0x5A set and the slot re-stored from 0x088D0C80(self, holder).
void func_088D0DC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[6];
    const u32 holder = ctx.gpr[7];
    const u32 object = ctx.gpr[8];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[16] = self;    // s0
    ctx.gpr[18] = object;  // s2
    ctx.gpr[21] = holder;  // s5
    ctx.gpr[17] = source;  // s1 (replaced by self + 4 * index before the loop)
    ctx.gpr[2] = byte_at(rt, holder);  // lbu v0, 0x0(a3)
    if (ctx.gpr[2] == 0u) return;

    // A fixed-point word read as a float (cvt.s.w), scaled by 0x088FB028(object); the `add.s` from self +0x20 sits in the
    // second call's delay slot, so it runs before that call.
    float f21 = static_cast<float>(static_cast<s32>(word(rt, self + 0x1Cu)));
    const float first_scale = callf(rt, ctx, 0x088FB028u, {object}, {}).f0;
    f21 = psp_mul(f21, first_scale);
    float f20 = static_cast<float>(static_cast<s32>(word(rt, self + 0x18u)));
    f21 = f21 + float_at(rt, self + 0x20u);
    const float second_scale = callf(rt, ctx, 0x088FB028u, {object}, {}).f0;
    f20 = psp_mul(f20, second_scale);
    f20 = f20 + float_at(rt, self);
    if (f20 < f21) return;

    f21 = 0.0f;                          // the `bc1t` delay slot
    const u32 slot_base = source + 4u;   // s4
    for (u32 index = 0u; index != 4u; ++index) {
        ctx.gpr[19] = index;             // s3
        ctx.gpr[17] = self + index * 4u; // s1
        const u32 raw = call(rt, ctx, 0x088D6218u, {slot_base, index});
        const float value = static_cast<float>(static_cast<s32>(raw));
        if (value < f21) continue;
        const float scaled = callf(rt, ctx, 0x088FB0C8u, {object}, {value}).f0;
        f20 = scaled;
        const s32 answer = static_cast<s32>(callf(rt, ctx, 0x088FB144u, {object},
                                                  {f20, float_at(rt, self + 4u), float_at(rt, self)}).v0);
        if (answer <= 0) continue;
        ctx.gpr[2] = word(rt, self + index * 4u + 0x184u);
        if (ctx.gpr[2] != (0x4819u << 16u | 0x7FFu)) continue;  // the asm's `lui 0x4819` / `ori 0x7FF`
        put_byte(rt, self + 0x5Au, 1u);  // the `jal 0x088FB17C` delay slot
        const float rescaled = callf(rt, ctx, 0x088FB17Cu, {object},
                                     {f20, float_at(rt, self + 4u), float_at(rt, self)}).f0;
        const u32 next = callf(rt, ctx, 0x088D0C80u, {self, holder}, {rescaled}).v0;
        put(rt, self + index * 4u + 0x184u, next);
    }
}

} // namespace
} // namespace new_batch_main_2498
} // namespace gt::game

#define NEW2498(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2498::name, gt::ReturnKind::kind)
NEW2498(0x088D0DC4u, func_088D0DC4, Word);
