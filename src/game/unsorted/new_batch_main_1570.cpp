// New batch main 1570 (drafted for the main-session batch 1570, unverified). Structured C from tools.disasm; v0 = the asm's on every exit.
// Lookups and vtable walks over the global lists (0x08D7734C, 0x08D7717C): the synthetic cases need the list and item shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1570 {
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
// A call that passes a0..a3 as they stand in the registers (the asm sets only some of them).
u32 call_regs(Runtime &rt, AllegrexContext &ctx, u32 target) {
    return call(rt, ctx, target, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// 0x08B0D0C8 family: walks the list at 0x08D7734C (node: next +0, item +4); each item's vtable slot `slot` answers. 0 for any
// answer 0 (v0 = 0); 1 when every answer is nonzero or the list is empty.
u32 all_items_answer(Runtime &rt, AllegrexContext &ctx, u32 slot) {
    u32 node = word(rt, 0x08D7734Cu);
    if (node == 0u) return 1u;
    do {
        const u32 item = word(rt, node + 4u);
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, item) + slot), {item});
        if (answer == 0u) return 0u;
        node = word(rt, node);
    } while (node != 0u);
    return 1u;
}

// 0x08AE0DF8 (a0 = object, a1, a2): lookup 0x08ADDCD4(a0, 0x08C91298); when found, +0xE7 gets a2 and +0xE6 gets a1, both -1 when
// a1 | a2 is negative (the sign of the OR decides, the a2 store is skipped on that path). v0 = the found pointer.
void func_08AE0DF8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 s1 = ctx.gpr[5];
    u32 s0 = ctx.gpr[6];
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {ctx.gpr[4], 0x08C91298u});
    if (found != 0u) {
        if ((s0 | s1) & 0x80000000u) {
            s0 = 0xFFFFFFFFu;
            s1 = 0xFFFFFFFFu;
            put8(rt, found + 0xE7u, 0xFFu);
        } else {
            put8(rt, found + 0xE7u, s0);
        }
        put8(rt, found + 0xE6u, s1);
    }
    ctx.gpr[2] = found;
}

// 0x08AF9E30 (a0 = object, a1 = key): the slot table at +0x54 indexed by the halfword at +0x2A; v0 = 0 when no table or the
// lookup answers the slot itself, else the word the answer points at.
void func_08AF9E30(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 object = ctx.gpr[4];
    const u32 key = ctx.gpr[5];
    const u32 table = word(rt, object + 0x54u);
    if (table == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 slot = table + (static_cast<u32>(rt.memory().load16(object + 0x2Au)) << 2);
    const u32 found = call(rt, ctx, 0x08C42530u, {table, slot, key});
    ctx.gpr[2] = found == slot ? 0u : word(rt, found);
}

// 0x08B0A400 (a0 = self): the global at 0x08D473BC is cleared when it equals self (it keeps its value otherwise, xored with self
// first); a nonzero object at +4 gets its vtable slot 0 called with the object and the word +0, then self's +0 and +4 are zeroed.
// v0 = 0x00070000 on the paths without the call.

// The eight list-of-items answers (0x08B0D0C8 slot 0x50, 0x08B0D120 0x3C, 0x08B0D25C 0x14, 0x08B0D2B4 0x18, 0x08B0D30C 0x2C,
// 0x08B0D364 0x28, 0x08B0D3BC 0x24, 0x08B0D414 0x1C): all_items_answer over the global list.
void func_08B0D0C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = all_items_answer(rt, ctx, 0x50u);
}
void func_08B0D25C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = all_items_answer(rt, ctx, 0x14u);
}
void func_08B0D2B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = all_items_answer(rt, ctx, 0x18u);
}
void func_08B0D30C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = all_items_answer(rt, ctx, 0x2Cu);
}
void func_08B0D364(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = all_items_answer(rt, ctx, 0x28u);
}
void func_08B0D3BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = all_items_answer(rt, ctx, 0x24u);
}

// 0x08B1E998 (a0 = self): a nonzero +8 is passed to 0x08B61FC0; then the object at +0, when nonzero, tail-calls its vtable slot 4
// with the object as a0 (v0 = the vtable); a null object gives v0 = 0.
void func_08B1E998(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 object;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 inner = word(rt, self + 8u);
        if (inner != 0u) call(rt, ctx, 0x08B61FC0u, {inner});
        object = word(rt, self);
    }
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + 4u);
    ctx.gpr[2] = vtable;
    ctx.gpr[4] = object;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {object});
}

// 0x08B3FB28 (a0 = table, a1, a2 = key halfword): the key is a2 with its two bytes swapped (wsbh); lookup 0x08B3FAC4(a0, a1, a2);
// v0 = 1 when found and the halfword at +2 of a0 equals the swapped key, else 0.
void func_08B3FB28(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 key = ((a2 & 0xFFu) << 8) | ((a2 >> 8) & 0xFFu);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08B3FAC4u, {a0, a1, a2});
    u32 result = 0u;
    if (found != 0u && static_cast<u32>(rt.memory().load16(a0 + 2u)) == key) result = 1u;
    ctx.gpr[2] = result;
}

// 0x089659E0 (a0 = self, a1, a2 = a value): 0x089B9EA4 first; then the vtable 0x08CC6970 at +0 and a2 at +0x20. v0 = the vtable;
// a2 nonzero tail-calls 0x08A5BA08(a2, a1).
void func_089659E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 s0 = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x089B9EA4u, {self, a1, s0});
        put(rt, self, 0x08CC6970u);
        put(rt, self + 0x20u, s0);
        ctx.gpr[2] = 0x08CC6970u;
    }
    if (s0 == 0u) return;
    ctx.gpr[4] = s0;
    tail_call(ctx, 0x08A5BA08u, {s0, a1});
}

// 0x08967324 (a0 = self, a1 = out1, a2 = out2): a nonzero out1 gets the byte from 0x0896716C(a0, a1, a2); a nonzero out2 gets the
// byte from 0x089671B4(a0). v0 is the last call's answer (the entry v0 when neither store happens).

// 0x0896A040 / 0x0896A300 (a0 = self): the vtable slot 0x19C answers; 0 returns 0. Else the chain at +0xF4: visit(node, 0) then
// step(node) gives the next node; a zero next ends with v0 = 0; an empty chain keeps v0 = the answer.
void chain_walk(Runtime &rt, AllegrexContext &ctx, u32 visit, u32 step) {
    const u32 self = ctx.gpr[4];
    const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x19Cu), {self});
    ctx.gpr[2] = answer;
    if (answer == 0u) return;
    u32 node = word(rt, self + 0xF4u);
    if (node == 0u) return;
    for (;;) {
        call(rt, ctx, visit, {node, 0u});
        const u32 next = call(rt, ctx, step, {node});
        if (next == 0u) return;
        node = next;
    }
}
void func_0896A040(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    chain_walk(rt, ctx, 0x08969F64u, 0x08968A38u);
}
void func_0896A300(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    chain_walk(rt, ctx, 0x0896A254u, 0x08968A38u);
}

// 0x0899360C / 0x08999970 (a0 = self): 0x08B344E0(key) first; the node at +off is kept when its word +4 is nonzero (else 0);
// 0x08B3457C(key) last, v0 = the node.
void keyed_node(Runtime &rt, AllegrexContext &ctx, u32 key, u32 offset) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = key;
    call_regs(rt, ctx, 0x08B344E0u);
    const u32 node = word(rt, self + offset);
    u32 result = 0u;
    if (node != 0u && word(rt, node + 4u) != 0u) result = node;
    ctx.gpr[4] = key;
    call_regs(rt, ctx, 0x08B3457Cu);
    ctx.gpr[2] = result;
}
void func_0899360C(Runtime &rt, AllegrexContext &ctx) { keyed_node(rt, ctx, 0x08CF442Cu, 0x144u); }
void func_08999970(Runtime &rt, AllegrexContext &ctx) { keyed_node(rt, ctx, 0x08CF45FCu, 0x138u); }

// 0x089B89B4 / 0x089B8A10 (a0 = list, a1 = key object): walks the chain from +0xC via +0x54; the first node whose 0x08A7BCC0(node)
// answer points at a word equal to word(a1) is returned; else 0.
void find_in_chain(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, ctx.gpr[4] + 0xCu);
    const u32 wanted = ctx.gpr[5];
    ctx.gpr[2] = 0u;
    while (node != 0u) {
        const u32 answer = call(rt, ctx, 0x08A7BCC0u, {node, wanted});
        if (word(rt, answer) == word(rt, wanted)) {
            ctx.gpr[2] = node;
            return;
        }
        node = word(rt, node + 0x54u);
    }
    ctx.gpr[2] = 0u;
}
void func_089B89B4(Runtime &rt, AllegrexContext &ctx) { find_in_chain(rt, ctx); }
void func_089B8A10(Runtime &rt, AllegrexContext &ctx) { find_in_chain(rt, ctx); }

// 0x08A4FD54 (a0 = self): 0x08A4F6EC(self) first; the head word (at self) minus 0xC is the node; the sentinel 0x08D75298 ends
// with v0 = sentinel. Else 0x08B60804(head - 4, -1); a result > 0 (signed) is kept, else 0x08B93554(node, sp).
void func_08A4FD54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_regs(rt, ctx, 0x08A4F6ECu);
    const u32 head = word(rt, self);
    const u32 node = head - 0xCu;
    constexpr u32 sentinel = 0x08D75298u;
    if (node == sentinel) {
        ctx.gpr[2] = sentinel;
        return;
    }
    ctx.gpr[4] = head - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    const u32 answer = call_regs(rt, ctx, 0x08B60804u);
    ctx.gpr[4] = node;
    ctx.gpr[5] = ctx.gpr[29];
    if (static_cast<s32>(answer) > 0) return;
    call_regs(rt, ctx, 0x08B93554u);
}

// 0x08A61D78 (a0 = self): the table at +0x34; v0 = 0 when none, else (word(self+0x38) - the table's owner word +0x1C) >> 2 (arithmetic),
// the owner being word(table+0x30); a null owner calls 0x08A5BB7C(0x08CB02A4) first.
void func_08A61D78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[5] = self;
    const u32 table = word(rt, self + 0x34u);
    if (table == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 owner = word(rt, table + 0x30u);
    const u32 end = word(rt, self + 0x38u);
    if (owner == 0u) {
        ctx.gpr[4] = 0x08CB02A4u;
        call_regs(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 base = word(rt, owner + 0x1Cu);
    ctx.gpr[2] = static_cast<u32>(static_cast<s32>(end - base) >> 2);
}

// 0x08A8C104 (a0 = self, a1 = out): node = word(out), created by 0x08A5BB7C(0x08CB1C98) when null; 0x08B855E0(node + 0x10,
// self + 0x74) answers; node +0x14 gets self's word +0x78. v0 = the answer.
void func_08A8C104(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 node = word(rt, out);
    if (node == 0u) {
        ctx.gpr[4] = 0x08CB1C98u;
        call_regs(rt, ctx, 0x08A5BB7Cu);
    }
    const u32 value = word(rt, self + 0x78u);
    ctx.gpr[4] = node + 0x10u;
    ctx.gpr[5] = self + 0x74u;
    call_regs(rt, ctx, 0x08B855E0u);
    put(rt, node + 0x14u, value);
}

// 0x08A9A6A8 (a0 = self, a1 = other): self == other returns self; else 0x08A781D4(self, other), the +0x14 blocks copied by
// 0x08C2F130 when they differ, then self +0x20 is cleared. v0 = self.

// 0x08A9DD70 (a0 = self): 0x08A9DCB0(0) gives a value stored at sp+0, then 0x08A5BAB8(self, sp); the probe 0x08A9DCB0(0) with
// its byte +0x7C nonzero returns the probe; else 0x08A9C340(0x08A9DCB0(0)).
void func_08A9DD70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[4] = 0u;
    const u32 first = call_regs(rt, ctx, 0x08A9DCB0u);
    ctx.gpr[4] = self;
    ctx.gpr[5] = ctx.gpr[29];
    put(rt, ctx.gpr[29], first);
    call_regs(rt, ctx, 0x08A5BAB8u);
    ctx.gpr[4] = 0u;
    const u32 probe = call_regs(rt, ctx, 0x08A9DCB0u);
    if (rt.memory().load8(probe + 0x7Cu) != 0u) {
        ctx.gpr[2] = probe;
        return;
    }
    ctx.gpr[4] = 0u;
    const u32 made = call_regs(rt, ctx, 0x08A9DCB0u);
    ctx.gpr[4] = made;
    call_regs(rt, ctx, 0x08A9C340u);
}

// 0x08AADA3C (a0 = base): 0x08AAD7A0(base) first. A null base gives v0 = 0x8000; else 0x800 pairs of calls walk down the block
// from base + 0x8000 - 0x10 in steps of 0x10: 0x08A5B9EC(p + 0xC), then 0x08A69D68(p + 8).

// 0x08AB8AA0 (a0 = out): the global at 0x08CFF980 is made by 0x08B62344(0x40E0) and 0x08AD31E0 when null; out gets it.
void func_08AB8AA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[4] = 0x40E0u;
    u32 value = word(rt, 0x08CFF980u);
    if (value == 0u) {
        value = call_regs(rt, ctx, 0x08B62344u);
        ctx.gpr[4] = value;
        call_regs(rt, ctx, 0x08AD31E0u);
        put(rt, 0x08CFF980u, value);
    }
    put(rt, out, value);
}

// 0x08AB9448 (a0 = self, a1 = size): the size is rounded up to 16; when self +4 is null, 0x08B2B4D8(0x10, size) gives the block,
// stored at +4 with the size at +8. v0 = the block (0 when already present).
void func_08AB9448(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 size = (ctx.gpr[5] + 0xFu) & ~0xFu;
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (word(rt, self + 4u) == 0u) {
        ctx.gpr[4] = 0x10u;
        ctx.gpr[5] = size;
        result = call_regs(rt, ctx, 0x08B2B4D8u);
        put(rt, self + 8u, size);
        put(rt, self + 4u, result);
    }
    ctx.gpr[2] = result;
}

// 0x08AB97E0: the list at 0x08D7717C (node: next +0, item +4); the vtable slot 0x24 of each item answering nonzero gives 1; else 0.
void func_08AB97E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7717Cu);
    ctx.gpr[2] = 0u;
    while (node != 0u) {
        const u32 item = word(rt, node + 4u);
        const u32 answer = call_indirect(rt, ctx, word(rt, word(rt, item) + 0x24u), {item});
        if (answer != 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
        node = word(rt, node);
    }
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace new_batch_main_1570
} // namespace gt::game

#define NEW1570(address, name) GT_DECOMP(address, gt::game::new_batch_main_1570::name, gt::ReturnKind::Word)
NEW1570(0x08AE0DF8u, func_08AE0DF8);
NEW1570(0x08AF9E30u, func_08AF9E30);
NEW1570(0x08B0D0C8u, func_08B0D0C8);
NEW1570(0x08B0D25Cu, func_08B0D25C);
NEW1570(0x08B0D2B4u, func_08B0D2B4);
NEW1570(0x08B0D30Cu, func_08B0D30C);
NEW1570(0x08B0D364u, func_08B0D364);
NEW1570(0x08B0D3BCu, func_08B0D3BC);
NEW1570(0x08B1E998u, func_08B1E998);
NEW1570(0x08B3FB28u, func_08B3FB28);
NEW1570(0x089659E0u, func_089659E0);
NEW1570(0x0896A040u, func_0896A040);
NEW1570(0x0896A300u, func_0896A300);
NEW1570(0x0899360Cu, func_0899360C);
NEW1570(0x08999970u, func_08999970);
NEW1570(0x089B89B4u, func_089B89B4);
NEW1570(0x089B8A10u, func_089B8A10);
NEW1570(0x08A4FD54u, func_08A4FD54);
NEW1570(0x08A61D78u, func_08A61D78);
NEW1570(0x08A8C104u, func_08A8C104);
NEW1570(0x08A9DD70u, func_08A9DD70);
NEW1570(0x08AB8AA0u, func_08AB8AA0);
NEW1570(0x08AB9448u, func_08AB9448);
NEW1570(0x08AB97E0u, func_08AB97E0);
