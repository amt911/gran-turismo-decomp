// New batch main 1566: functions the earlier main-session batches mismatched or skipped twice.
// Structured C written from tools.disasm; the asm comment above each body is the evidence.
// Leaf getters (0x08B48CB8 / 0x08B48DCC) and the destructor shapes (vtable slot 0 then clear) are the
// cheap ones; the tail-call forwarders assert on a null member and then jump, as the original does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1566 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The shape shared by 0x08AC32C4, 0x08AC3784, 0x08893E90 and 0x08ACC13C: obj = this->+4; when set, call
// its vtable slot 0 with (obj, this->+0), then clear both words.
void release_member(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 object = word(rt, self + 4u);
    if (object == 0u) return;
    const u32 target = word(rt, word(rt, object));
    const u32 argument = word(rt, self);
    call_indirect(rt, ctx, target, {object, argument});
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
}

// ---- 0x08AAFCC0: when this != other, 0x08A781D4(this, other); this->+0x14 (half) = other->+0x14; v0 = this. ----

// ---- 0x08AC32C4: obj = this->+4; when set, call its vtable slot 0 with (obj, this->+0) and clear both. ----

// ---- 0x08B599E0: 0x08C7AC18(a0) a0 times (signed count, blez skips); v0 = the word at 0x08D6CE00 + 0x20. ----
void func_08B599E0(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(ctx.gpr[4]);
    for (s32 i = 0; i < count; ++i) call(rt, ctx, 0x08C7AC18u, {ctx.gpr[4]});
    ctx.gpr[2] = word(rt, 0x08D6CE00u + 0x20u);
}

// ---- 0x08B8FF64: 0x08B8FE44(this->+0, this->+4, &local); when this->+0, 0x08B35254(it). ----

// ---- 0x08893E90: 0x08893C78(this); then the release shape of 0x08AC32C4. ----
void func_08893E90(Runtime &rt, AllegrexContext &ctx) { GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08893C78u, {self});
    release_member(rt, ctx, self);
}

// ---- 0x08A13B98: 0x08B34888(this + 0x10); this->+0x784 = a1; tail 0x08B34B24(this + 0x10). ----

// ---- 0x08AA634C: 0x08AA61D8(a0, &local, 4); v0 = the 4 bytes little-endian assembled. ----

// ---- 0x08AA9070: obj = this->+4 (checked); tail 0x08C31394(obj) with the original $f12 ($f20 restored). ----

// ---- 0x08ACC13C: 0x08ACC0EC(this); then the release shape of 0x08AC32C4. ----

} // namespace
} // namespace new_batch_main_1566
} // namespace gt::game

#define NEWMAIN1566(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1566::name, gt::ReturnKind::kind)
NEWMAIN1566(0x08B599E0u, func_08B599E0, Word);
NEWMAIN1566(0x08893E90u, func_08893E90, Word);
