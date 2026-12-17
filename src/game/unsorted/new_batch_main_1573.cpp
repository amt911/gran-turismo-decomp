// New batch main-session 1573 (drafted, unverified: Claude's verdict runs the gate). Structured C from tools.disasm.
// 0x08B9BB28 .. 0x08BBCF3C, 0x08C4CBD8: one-time guard getters (22 functions, the same shape): a guard byte at G is tested;
// while it is zero, 0x08B6441C(G) answers whether to clear the slot S and run 0x08B64494(G). v0 = S on every path.
// 0x0886C0C4, 0x088D4570, 0x088F11B4, 0x08915D24, 0x08968708, 0x089DA284, 0x08A3DB0C, 0x08A8E1A4: see each comment.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1573 {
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

// The guard template: `if (byte(G) == 0 && 0x08B6441C(G) != 0) { S+8 = S+4 = S = 0; 0x08B64494(G); } v0 = S`.
// The three zero stores run before the second call (the last one sits in its delay slot).
void guard_slot(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 slot) {
    GuestFrame frame(ctx, 0x10u);
    if (signed_byte(rt, guard) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, slot + 8u, 0u);
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    ctx.gpr[2] = slot;
}

void func_08B9BB28(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D75760u, 0x08D75854u); }
void func_08B9BB8C(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D75758u, 0x08D75860u); }
void func_08B9BBF0(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D757B8u, 0x08D7586Cu); }
void func_08B9BC54(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D75290u, 0x08D75878u); }
void func_08BB94AC(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76048u, 0x08D76078u); }
void func_08BB9510(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76050u, 0x08D76084u); }
void func_08BBC9C4(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76380u, 0x08D76394u); }
void func_08BBCA28(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76378u, 0x08D763A0u); }
void func_08BBCA8C(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76370u, 0x08D763ACu); }
void func_08BBCAF0(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76368u, 0x08D763B8u); }
void func_08BBCB54(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76360u, 0x08D763C4u); }
void func_08BBCBB8(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76358u, 0x08D763D0u); }
void func_08BBCC1C(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76350u, 0x08D763DCu); }
void func_08BBCC80(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76348u, 0x08D763E8u); }
void func_08BBCCE4(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76340u, 0x08D763F4u); }
void func_08BBCD48(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D76338u, 0x08D76400u); }
void func_08BBCDAC(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D762D0u, 0x08D7640Cu); }
void func_08BBCE10(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D762C8u, 0x08D76418u); }
void func_08BBCE74(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D762B8u, 0x08D76424u); }
void func_08BBCED8(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D762B0u, 0x08D76430u); }
void func_08BBCF3C(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D762C0u, 0x08D7643Cu); }
void func_08C4CBD8(Runtime &rt, AllegrexContext &ctx) { guard_slot(rt, ctx, 0x08D77378u, 0x08D77380u); }

// 0x0886C0C4 (a0 = object): when the word at +0x6C of the object at +4 is set, 0x088B0754 runs on it; then the chain from the
// object's +4 is walked: each node's object gets its slot 0x10 method called, the next node is the word at +8. v0 = the last answer.
void func_0886C0C4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 holder = word(rt, self + 4u);
    const u32 owner = word(rt, holder + 0x6Cu);
    if (owner != 0u) call(rt, ctx, 0x088B0754u, {owner});
    u32 node = word(rt, word(rt, self + 4u) + 4u);
    while (node != 0u) {
        const u32 object = word(rt, node);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x10u), {object});
        node = word(rt, node + 8u);
    }
}

// 0x088D4570 (a0 = array of 0x28-byte items, a1 = argument): three calls to 0x08B09F98 on items 0, 1, 2; then 0x088D43E4(a0),
// then a tail call 0x088D44BC(a0, a1). The loop decrement sits in the call's delay slot.
void func_088D4570(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x20u);
        u32 remaining = 3u;
        u32 item = self;
        do {
            remaining -= 1u;
            call(rt, ctx, 0x08B09F98u, {item});
            item += 0x28u;
        } while (remaining != 0u);
        call(rt, ctx, 0x088D43E4u, {self});
    }
    tail_call(ctx, 0x088D44BCu, {self, argument});
}

// 0x088F11B4 (a0 = object, a1 = source; returns a float in f0): f0 = 0; the word at source+4 is the item. When it is set:
// 0x088C50B8(out, item, 6) fills the block at out (sp); the index is object.+0x30 (halfword) - 1 when that is >= 0, else
// word(out) - 1; f0 = |float at 0x088C50C4(out, index) + 0x18|.
void func_088F11B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    const u32 out = ctx.gpr[29];
    ctx.fpr[0] = 0.0f;
    const u32 item = word(rt, source + 4u);
    if (item != 0u) {
        call(rt, ctx, 0x088C50B8u, {out, item, 6u});
        s32 index = signed_half(rt, self + 0x30u) - 1;
        if (index < 0) index = static_cast<s32>(word(rt, out)) - 1;
        const u32 entry = call(rt, ctx, 0x088C50C4u, {out, static_cast<u32>(index)});
        ctx.fpr[0] = std::fabs(float_at(rt, entry + 0x18u));
    }
}

// 0x08915D24 (a0, a1 = two arrays of 12-byte records): seven calls 0x08915CB4(a0 + 12i, a1 + 12i), i = 0..6. v0 = the last answer.
void func_08915D24(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    for (u32 i = 0; i < 7u; ++i) call(rt, ctx, 0x08915CB4u, {first + 0xCu * i, second + 0xCu * i});
}

// 0x08968708 (a0): r = 0x08965D98(a0); when r is zero the answer is 0. Otherwise, while the word at +0xE0 of the current object has
// bit 0x1000, the current object becomes 0x08965D98(current) (0 ends the walk with 0). The answer is the object where it stops.
void func_08968708(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 current = call(rt, ctx, 0x08965D98u, {ctx.gpr[4]});
    if (current != 0u && (word(rt, current + 0xE0u) & 0x1000u) != 0u) {
        for (;;) {
            current = call(rt, ctx, 0x08965D98u, {current});
            if (current == 0u || (word(rt, current + 0xE0u) & 0x1000u) == 0u) break;
        }
    }
    ctx.gpr[2] = current;
}

// 0x089DA284 (a0 = object, a1 = index): the method at vtable+0x1D0 is the last callee. When the byte at +0x8C is set, the index
// becomes word(vtable+0x1C8)(object, index) - index - 1; then the method runs with (object, index) and v0 = word(answer + 4).

// 0x08A3DB0C (a0 = this): this+0 = the constant 0x004CD3B0 (a lui/addiu pair with no relocation in the disassembly, stored before
// the first call); 0x08A3D718(word(this+0x14)); when the object at this+0x18 exists, its slot 0 gets (object, word(this+0x14)), then
// this+0x18 and this+0x14 are zeroed. Then the tail call 0x08A780B0(this).

// 0x08A8E1A4 (a0 = this): 0x08A8E0E8(this, 0); block = 0x08A5BC20(12, 4); when block+8 is nonzero, block+8 = word(this+0x50);
// then 0x08B5C078(block, this+0x54); holder = word(this+0x60); word(holder+8) += 1, and v0 = the new value.
void func_08A8E1A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A8E0E8u, {self, 0u});
    const u32 block = call(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
    if (block + 8u != 0u) put(rt, block + 8u, word(rt, self + 0x50u));
    call(rt, ctx, 0x08B5C078u, {block, self + 0x54u});
    const u32 holder = word(rt, self + 0x60u);
    const u32 count = word(rt, holder + 8u) + 1u;
    put(rt, holder + 8u, count);
    ctx.gpr[2] = count;
}
} // namespace
} // namespace new_batch_main_1573
} // namespace gt::game

#define NEW1573(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1573::name, gt::ReturnKind::kind)
NEW1573(0x08B9BB28u, func_08B9BB28, Word);
NEW1573(0x08B9BB8Cu, func_08B9BB8C, Word);
NEW1573(0x08B9BBF0u, func_08B9BBF0, Word);
NEW1573(0x08B9BC54u, func_08B9BC54, Word);
NEW1573(0x08BB94ACu, func_08BB94AC, Word);
NEW1573(0x08BB9510u, func_08BB9510, Word);
NEW1573(0x08BBC9C4u, func_08BBC9C4, Word);
NEW1573(0x08BBCA28u, func_08BBCA28, Word);
NEW1573(0x08BBCA8Cu, func_08BBCA8C, Word);
NEW1573(0x08BBCAF0u, func_08BBCAF0, Word);
NEW1573(0x08BBCB54u, func_08BBCB54, Word);
NEW1573(0x08BBCBB8u, func_08BBCBB8, Word);
NEW1573(0x08BBCC1Cu, func_08BBCC1C, Word);
NEW1573(0x08BBCC80u, func_08BBCC80, Word);
NEW1573(0x08BBCCE4u, func_08BBCCE4, Word);
NEW1573(0x08BBCD48u, func_08BBCD48, Word);
NEW1573(0x08BBCDACu, func_08BBCDAC, Word);
NEW1573(0x08BBCE10u, func_08BBCE10, Word);
NEW1573(0x08BBCE74u, func_08BBCE74, Word);
NEW1573(0x08BBCED8u, func_08BBCED8, Word);
NEW1573(0x08BBCF3Cu, func_08BBCF3C, Word);
NEW1573(0x08C4CBD8u, func_08C4CBD8, Word);
NEW1573(0x0886C0C4u, func_0886C0C4, Word);
NEW1573(0x088D4570u, func_088D4570, Word);
NEW1573(0x088F11B4u, func_088F11B4, Float);
NEW1573(0x08915D24u, func_08915D24, Word);
NEW1573(0x08968708u, func_08968708, Word);
NEW1573(0x08A8E1A4u, func_08A8E1A4, Word);
