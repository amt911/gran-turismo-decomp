// New batch main 1571 (draft-only, unverified). Structured C from tools.disasm; the gate has not run on these.
// Groups: destructor-shaped vtable calls (0x08881CA4, 0x088F1110, 0x08AD075C), a modulo getter (0x08ADA9D8), comparers and
// loops (0x08AFC8D0, 0x089180E8), a u16 string copier (0x08B1AD88), three dispatch-then-tail functions (0x08B2B1D0 family),
// and nineteen cached-byte getters (0x08932E00 family, one key pair per object, output byte read from the frame).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1571 {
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

// 0x08AD075C: 0x08B1A3F4(this+0x368); obj = [this+0x364]. When obj is set, call vtable[0] of obj with (obj, [this+0x360]),
// then clear [this+0x364] and [this+0x360]. Tail-call 0x08B0C808(this+0x248, a1) after the frame is popped.

// 0x088F1110: obj = [a1+8]; r = obj->vtable[0x20](obj, a2). r == 0 gives f0 = 0.0 and v0 = 0. Otherwise tail-call
// r->vtable[0x20](r, a3, a2); a2 is never changed here, so the callee sees the entry value.

// 0x08B2B1D0 family: r = 0x08B2B118(a0). r == 0 gives 0. Else tail-call the slot at +OFF of r's vtable with (r, a0, a1).



// The cached-byte getters (caller holds the frame): the key pair at [a0+key] (both -1 means none) returns -1 at once.
// Else x = 0x089363FC(-1); t0 = sp; 0x08936584(x, a1, key pair) fills the byte at sp+out, which is the result
// (sign-extended for the lb variant).
void cached_byte(Runtime &rt, AllegrexContext &ctx, u32 key, u32 out, bool signed_result) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    if (word(rt, self + key) == 0xFFFFFFFFu && word(rt, self + key + 4u) == 0xFFFFFFFFu) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 x = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 slot = ctx.gpr[29];
    ctx.gpr[8] = slot;
    call(rt, ctx, 0x08936584u, {x, a1, word(rt, self + key), word(rt, self + key + 4u)});
    const u32 raw = rt.memory().load8(slot + out);
    ctx.gpr[2] = signed_result ? static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(raw))) : raw;
}

void func_08932E00(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x18u, 0x2u, false); }
void func_08932E60(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x20u, 0x2u, false); }
void func_08932EC0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0xB0u); cached_byte(rt, ctx, 0x48u, 0x1Au, true); }
void func_08932F20(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0x38u, 0xEu, false); }
void func_08932F80(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0x50u, 0x2u, false); }
void func_08932FE0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0x78u, 0xAu, false); }
void func_08933040(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0xD8u, 0x2u, false); }
void func_089330A0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xE0u, 0x2u, false); }
void func_08933100(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x70u, 0x4u, false); }
void func_08933160(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x80u, 0x6u, false); }
void func_089331C0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x88u, 0x6u, false); }
void func_08933220(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x90u, 0x6u, false); }
void func_08933280(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0x98u, 0x6u, false); }
void func_089332E0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xA0u, 0x8u, false); }
void func_08933340(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x30u); cached_byte(rt, ctx, 0xA8u, 0x8u, false); }
void func_08933400(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xB8u, 0x2u, false); }
void func_08933460(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xC0u, 0x2u, false); }
void func_089334C0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xD0u, 0x6u, false); }
void func_08933520(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x20u); cached_byte(rt, ctx, 0xF0u, 0x4u, false); }

} // namespace
} // namespace new_batch_main_1571
} // namespace gt::game

#define NEW1571(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1571::name, gt::ReturnKind::kind)
NEW1571(0x08932E00u, func_08932E00, Word);
NEW1571(0x08932E60u, func_08932E60, Word);
NEW1571(0x08932EC0u, func_08932EC0, Word);
NEW1571(0x08932F20u, func_08932F20, Word);
NEW1571(0x08932F80u, func_08932F80, Word);
NEW1571(0x08932FE0u, func_08932FE0, Word);
NEW1571(0x08933040u, func_08933040, Word);
NEW1571(0x089330A0u, func_089330A0, Word);
NEW1571(0x08933100u, func_08933100, Word);
NEW1571(0x08933160u, func_08933160, Word);
NEW1571(0x089331C0u, func_089331C0, Word);
NEW1571(0x08933220u, func_08933220, Word);
NEW1571(0x08933280u, func_08933280, Word);
NEW1571(0x089332E0u, func_089332E0, Word);
NEW1571(0x08933340u, func_08933340, Word);
NEW1571(0x08933400u, func_08933400, Word);
NEW1571(0x08933460u, func_08933460, Word);
NEW1571(0x089334C0u, func_089334C0, Word);
NEW1571(0x08933520u, func_08933520, Word);
