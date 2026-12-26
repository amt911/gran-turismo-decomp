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

} // namespace
} // namespace new_batch_main_1571
} // namespace gt::game

#define NEW1571(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1571::name, gt::ReturnKind::kind)
