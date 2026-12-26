// New batch main-1125 (draft, unverified): 30 functions, structured C from tools.disasm, in the style of new_batch_3.cpp.
// A register the asm passes on untouched is passed as the caller left it. v0 is the asm's v0 on every exit path. Callee-saved
// registers stay in C locals (never written to ctx), so the guest values survive as the asm restores them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1125 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// func_08B0CC6C / func_08B0CCEC: the object at a0 gets its vtable, the 8-byte value at a1 and the byte a2; v0 = 0x08B0C9B8.
void build_object(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0CBCCu, {self});
    put(rt, self, 0x08CD7B68u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    const u32 low = word(rt, source);
    const u32 high = word(rt, source + 4u);
    put_byte(rt, self + 0x14u, flag);
    put(rt, self + 0x28u, low);
    put(rt, self + 0x2Cu, high);
    put(rt, self + 0x18u, 0x08B0C9B8u);
    put_byte(rt, self + 0x30u, 0u);
    put(rt, self + 0x1Cu, 0u);
    ctx.gpr[2] = 0x08B0C9B8u;
}

// func_08A7C054: the object at a0 answers two virtuals (slots 0x10C and 0x118) with a word at sp; v0 = that word != 0.
void virtual_flag(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 sp = ctx.gpr[29];
    call(rt, ctx, 0x08A5D438u, {sp, a1});
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x10Cu), {self, sp, a1});
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x118u), {self, sp, a2});
    const u32 flag = word(rt, sp);
    call(rt, ctx, 0x08A5B9ECu, {sp});
    ctx.gpr[2] = (flag != 0u) ? 1u : 0u;
}

// func_08A7DB1C / func_08A7DC44: as virtual_flag, but the middle call is `fill` and the slot is sp+4; v0 = that word != 0.
void slot_virtual_flag(Runtime &rt, AllegrexContext &ctx, u32 fill) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = ctx.gpr[29];
    const u32 slot = sp + 4u;
    call(rt, ctx, 0x08A5D438u, {slot, a1});
    call(rt, ctx, fill, {sp, self, slot, a1});
    call(rt, ctx, 0x08A5B9ECu, {sp});
    call_indirect(rt, ctx, word(rt, word(rt, self) + 0x118u), {self, slot, a2});
    const u32 flag = word(rt, slot);
    call(rt, ctx, 0x08A5B9ECu, {slot});
    ctx.gpr[2] = (flag != 0u) ? 1u : 0u;
}

// func_08AC4570 / func_08AC6AA0 / func_08B17080: the base call on a0, then the vtable word `vtable` is stored at *a0; v0 = vtable.
void set_vtable_after(Runtime &rt, AllegrexContext &ctx, u32 base_call, u32 vtable) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, base_call, {self});
    put(rt, self, vtable);
    ctx.gpr[2] = vtable;
}

// func_08AF4580: a float argument (f12) goes to a virtual on a1 (slot 0x0C), then to two calls and a virtual on a1 (slot 0x08).

// func_08AFB39C / func_08AFB428: a base call on a0, the vtable at *a0, a call on a0+0x2C, then a tail call with the eight
// argument registers passed on (a4 and a5 are t0 and t1).
void vtable_then_tail(Runtime &rt, AllegrexContext &ctx, u32 base_call, u32 vtable, u32 inner_call, u32 tail) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, base_call, {self});
        put(rt, self, vtable);
        call(rt, ctx, inner_call, {self + 0x2Cu});
    }
    tail_call(ctx, tail, {self, a1, a2, a3, t0, t1});
}

// func_08B1A4F4: a new object (0x30 bytes) is stored at *a0 with a second block (0x10 bytes) at a0+4, then a tail call.

// The fill of a block from a global count: the count (word at 0x08D4069C) gives a stack block of 4 bytes per word, aligned to 16.
// fill gets (block, a0, 0); the block's result is the one `after` gets as its second argument, with a1 last.
void vla_fill(Runtime &rt, AllegrexContext &ctx, u32 fill) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u, {self});
    const u32 count = word(rt, 0x08D4069Cu);
    const u32 size = ((count << 2) + 0xFu) & ~0xFu;
    ctx.gpr[29] -= size;
    const u32 buffer = ctx.gpr[29];
    const u32 first = call(rt, ctx, fill, {buffer, self, 0u});
    call(rt, ctx, 0x08AEB82Cu, {ctx.gpr[4]});
    call(rt, ctx, 0x08ADFD8Cu, {buffer, first, a1});
}

void func_08ADFE20(Runtime &rt, AllegrexContext &ctx) { vla_fill(rt, ctx, 0x08ADE328u); }
void func_08ADFF74(Runtime &rt, AllegrexContext &ctx) { vla_fill(rt, ctx, 0x08ADE4ACu); }
}  // namespace
}  // namespace new_batch_main_1125
}  // namespace gt::game

#define NEW1125(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1125::name, gt::ReturnKind::kind)
NEW1125(0x08ADFE20u, func_08ADFE20, Word);
NEW1125(0x08ADFF74u, func_08ADFF74, Word);
