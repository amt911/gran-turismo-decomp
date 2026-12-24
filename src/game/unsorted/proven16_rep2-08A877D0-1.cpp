// New batch main-3450 (draft, for proof). Structured C from tools.disasm: call-then-tail-call forwarders, release-a-member
// helpers, field copies (value at +0x14 of a0 from a1, through 0x08A781D4), two lookups and small stores.
// Every path, including the early returns, is kept; v0/v1/f0 as the asm on each exit.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3450_p16 {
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

// Saves s0 and s1 on entry and puts them back on every exit (the asm restores them from the frame).
struct SavedS {
    AllegrexContext &ctx;
    u32 s0;
    u32 s1;
    explicit SavedS(AllegrexContext &c) : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]) {}
    ~SavedS() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
    }
};

// Shape A: s0 = a0, s1 = a1; jal first(a0, constant); then the frame is popped and `tail` runs with the original a0, a1.
void forward_after_call(Runtime &rt, AllegrexContext &ctx, u32 first, u32 constant, u32 tail) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    {
        SavedS saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[16] = a1;
        ctx.gpr[17] = a0;
        call(rt, ctx, first, {a0, constant});
        ctx.gpr[4] = a0;
        ctx.gpr[5] = a1;
    }
    tail_call(ctx, tail, {a0, a1});
}

// Shape B: s0 = this. If first_call is set it runs first with this. Then, when the member at +4 is non-null, its slot 0 runs
// with (member, *this) and *this and +4 are cleared. v0 is the first call's result (or untouched without it).
void release_member(Runtime &rt, AllegrexContext &ctx, bool has_first_call, u32 first_call) {
    const u32 self = ctx.gpr[4];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = self;
    if (has_first_call) {
        call(rt, ctx, first_call, {self});
    }
    const u32 member = word(rt, self + 4u);
    ctx.gpr[3] = member;
    if (member == 0u) {
        return;
    }
    ctx.gpr[4] = member;
    const u32 vtable = word(rt, member);
    ctx.gpr[3] = vtable;
    const u32 slot = word(rt, vtable);
    ctx.gpr[2] = slot;
    call(rt, ctx, slot, {member, word(rt, self)});
    rt.memory().store32(self, 0u);
    rt.memory().store32(self + 4u, 0u);
}

// Shape C: if a0 != a1, jal 0x08A781D4(a0, a1) and then the field at +0x14 of a1 is copied to a0; v0 = a0 on every exit.
enum class Field { Word, Half, UnsignedByte, Float };
void copy_field_at_14(Runtime &rt, AllegrexContext &ctx, Field kind) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[16] = dst;
    ctx.gpr[17] = src;
    if (dst != src) {
        call(rt, ctx, 0x08A781D4u, {dst, src});
        switch (kind) {
        case Field::Word: {
            const u32 value = word(rt, src + 0x14u);
            ctx.gpr[3] = value;
            rt.memory().store32(dst + 0x14u, value);
            break;
        }
        case Field::Half: {
            const u32 value = rt.memory().load16(src + 0x14u);
            ctx.gpr[3] = value;
            rt.memory().store16(dst + 0x14u, static_cast<std::uint16_t>(value));
            break;
        }
        case Field::UnsignedByte: {
            const u32 value = rt.memory().load8(src + 0x14u);
            ctx.gpr[3] = value;
            rt.memory().store8(dst + 0x14u, static_cast<std::uint8_t>(value));
            break;
        }
        case Field::Float: {
            ctx.fpr[0] = std::bit_cast<float>(word(rt, src + 0x14u));
            rt.memory().store32(dst + 0x14u, std::bit_cast<std::uint32_t>(ctx.fpr[0]));
            break;
        }
        }
    }
    ctx.gpr[2] = dst;
}

} // namespace

// 0x0899AF8C: jal 0x089948F4(a0, 0x08CF6ED8); then tail 0x0899AEA0(a0, a1).

// 0x08A94FAC: jal 0x08A76AB4(a0, 0x08CF6ED8); then tail 0x08A94CF4(a0, a1).

// 0x08A377BC: jal 0x08A76AB4(a0, 0x08CF6ED8); then tail 0x08A376D0(a0, a1).

// 0x08A317C8: jal 0x08A76AB4(a0, 0x08CF6ED8); then tail 0x08A3171C(a0, a1).

// 0x0890B158: release the member at +4 (no first call).

// 0x08AC32C4: release the member at +4 (no first call).

// 0x08ACC13C: jal 0x08ACC0EC(this), then release the member at +4.

// 0x08ACC9D0: jal 0x08ACC6B4(this), then release the member at +4.

// 0x08A97484: copy the byte at +0x14 of a1 to a0 (a0 != a1 after 0x08A781D4); v0 = a0.

// 0x08A5F4C0: copy the word at +0x14 of a1 to a0; v0 = a0.

// 0x08AAFCC0: copy the halfword at +0x14 of a1 to a0; v0 = a0.

// 0x08A72E00: copy the halfword at +0x14 of a1 to a0; v0 = a0.

// 0x08A877D0: if a0 != a1, jal 0x08A781D4(a0, a1); then the float at +0x14 of a1 is copied (lwc1/swc1) to a0 and
// f0 holds it. The frame saves s0 at +0, s1 at +4 and ra at +8 on every path (guest memory, read back on exit); v0 = a0.
void func_08A877D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    SavedS saved(ctx);
    GuestFrame frame(ctx, 0x10u);
    rt.memory().store32(frame.at(0x0u), saved.s0);
    rt.memory().store32(frame.at(0x4u), saved.s1);
    rt.memory().store32(frame.at(0x8u), ctx.gpr[31]);
    ctx.gpr[16] = dst;
    ctx.gpr[17] = src;
    if (dst != src) {
        call(rt, ctx, 0x08A781D4u, {dst, src});
        ctx.fpr[0] = std::bit_cast<float>(word(rt, src + 0x14u));
        // swc1 stores f0 back from the float register, as the original does (not the integer that was loaded).
        rt.memory().store32(dst + 0x14u, std::bit_cast<u32>(ctx.fpr[0]));
    }
    ctx.gpr[2] = dst;
}

// 0x08985EE8: jal 0x089ECAE0(this); then *this = 0x08CCE1A8, this+0x30 = 0x08D74FDC, this+0x34 = 0; v0 = 0x08CCE1A8.

// 0x08B8FF64: jal 0x08B8FE44(*this, this+4 word, sp); then the object *this, when non-null, goes to 0x08B35254. v0 = the object.

// 0x08B468BC: jal 0x08B46880(this); v0 = 0x08C7AED0(0x08B46868, this); v0 < 0 gives 0, else the word at +0x4898 = v0 and 1.

// 0x08AC1264 (a2 = 8-byte source, a3 = flag): copies the source to a stack record, zeroes four more stack words and
// calls 0x08AC1060(a0, a1, sp, sp+8, flag & 0xFF); v0 is the callee's result.

// 0x08AC12E4 (a3 = source, a4 = flag): as 0x08AC1264 but the callee is 0x08AC0F08 and the flag goes in a5.

// 0x08A67074: *this = 0x26 in the byte at +4 and the vtable 0x08CD2E80 at +0; the word at +4 is the byte 0x26 with the
// rest cleared; jal 0x08A75D04(this + 8); then the word at +0x14 = 0. v0 = 0x08CD2E80 before the call.

// 0x08ABB16C is skipped: its v0 on the empty-list path comes from a lui whose relocated value the draft could not pin.

// Registration: the function address, its body, and what the return value is (v0 is the result on every path).
#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3450_p16::name, gt::ReturnKind::kind)
NEWM(0x08A877D0u, func_08A877D0, Word);

} // namespace new_batch_main_3450_p16
} // namespace gt::game
