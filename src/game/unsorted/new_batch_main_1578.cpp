// New batch main 1578 (draft, unverified). Structured C from tools.disasm, one function per address.
// Each function's asm is quoted next to it; v0 is set on every exit path; delay slots run before the call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1578 {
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
u32 half(Runtime &rt, u32 address) { return static_cast<u32>(rt.memory().load16(address)); }
u32 byte_at(Runtime &rt, u32 address) { return static_cast<u32>(rt.memory().load8(address)); }
u32 bswap(u32 value) { return __builtin_bswap32(value); }

// Shared by 08A93944, 08A979A0, 08A9855C, 08A9BA28, 08AAF6B4, 08AB3E48 (they differ only in `first`):
// item = *(a1); item == 0 -> 0. x = first(a0, a1); g(item, x) == 0 -> 0. Else h(a0, *(a1)) and 1.
void chain_check(Runtime &rt, AllegrexContext &ctx, u32 first) {
    const u32 self = ctx.gpr[4];
    const u32 pointer = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 item = word(rt, pointer);
    if (item == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 x = call(rt, ctx, first, {self, pointer});
    if (call(rt, ctx, 0x08A76F20u, {item, x}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x08A5BAD8u, {self, word(rt, pointer)});
    ctx.gpr[2] = 1u;
}

void func_08A93944(Runtime &rt, AllegrexContext &ctx) { chain_check(rt, ctx, 0x08A93690u); }
void func_08A979A0(Runtime &rt, AllegrexContext &ctx) { chain_check(rt, ctx, 0x08A97344u); }
void func_08AAF6B4(Runtime &rt, AllegrexContext &ctx) { chain_check(rt, ctx, 0x08AAF4BCu); }
void func_08AB3E48(Runtime &rt, AllegrexContext &ctx) { chain_check(rt, ctx, 0x08AB3D54u); }

// 0x08AAB548: obj = *a0 (table), idx = word(a0+4). If idx < word(table-0xC): word(a0+4) = idx+1; if word(table-4) >= 0,
// call 0x08B88FF8(a0) and reload table = *a0; v0 = (signed byte) table[idx]. Otherwise v0 = -1.
void func_08AAB548(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 table = word(rt, self);
    const u32 index = word(rt, self + 4u);
    u32 value = 0xFFFFFFFFu;
    if (index < word(rt, table - 0xCu)) {
        put(rt, self + 4u, index + 1u);
        if (static_cast<s32>(word(rt, table - 4u)) >= 0) {
            call(rt, ctx, 0x08B88FF8u, {self});
            table = word(rt, self);
        }
        value = static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(byte_at(rt, table + index))));
    }
    ctx.gpr[2] = value;
}

// 0x08ABF704: walks the list from *(a0+4) through 0x08ABF6F0(a0, node) (the next node in v0); each node's
// words +0x18 and +0x1C (at node + 8 * word(a0+0xC)) are cleared. Ends with a0+4 and a0+8 cleared.
void func_08ABF704(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, self + 4u);
    if (node != 0u) {
        u32 next;
        do {
            next = call(rt, ctx, 0x08ABF6F0u, {self, node});
            const u32 base = (word(rt, self + 0xCu) << 3) + node;
            put(rt, base + 0x1Cu, 0u);
            put(rt, base + 0x18u, 0u);
            node = next;
        } while (node != 0u);
    }
    put(rt, self + 8u, 0u);
    put(rt, self + 4u, 0u);
}

// 0x08AEDAF4: for i in [0, table.count): if 0x08AEDA20(i, 0) != 0 then 0x08AEDAC4(i). v0 = 0 at the end.
// count = word(0x08D41AD0 + 0x47C); none when count <= 0 (v0 = the table address then).
void func_08AEDAF4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 table = 0x08D41AD0u;
    GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(word(rt, table + 0x47Cu));
    if (count <= 0) {
        ctx.gpr[2] = table;
        return;
    }
    u32 index = 0u;
    s32 limit = count;
    do {
        const u32 current = index;
        const u32 found = call(rt, ctx, 0x08AEDA20u, {current, 0u});
        index = current + 1u;
        if (found != 0u) {
            call(rt, ctx, 0x08AEDAC4u, {current});
        }
        limit = static_cast<s32>(word(rt, table + 0x47Cu));
    } while (static_cast<s32>(index) < limit);
    ctx.gpr[2] = 0u;
}

// 0x08AF9D84: found = 0x08C422AC(table, table + 4 * half(a0+0x2A)) with table = word(a0+0x54) (0 when none);
// the element is the word at `found`; it answers when half(element+4) == a1, else 0.

// 0x08B5A204: idx = 0x08B5A018(a0..a3); slot = a0 + (idx << 4). If idx != 0xFF: slot+0xC = a2 (before the call),
// 0x08B59B7C(a0, a0+0x204, 3, idx), then v0 = word(slot+8). Otherwise v0 = 0.

// 0x08874258: *a0 = 0x08CBFA98 (before the call); 0x088740A8(word(a0+0xC), a1); then a non-null word(a0+0x10)
// gets its slot 0 called with (obj, word(a0+0xC)), and a0+0xC and a0+0x10 are cleared; *a0 = 0x08CBF428; v0 = 0x08CBF428.
void func_08874258(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CBFA98u);
    call(rt, ctx, 0x088740A8u, {word(rt, self + 0xCu), ctx.gpr[5]});
    const u32 inner = word(rt, self + 0x10u);
    if (inner != 0u) {
        const u32 vtable = word(rt, inner);
        call(rt, ctx, word(rt, vtable), {inner, word(rt, self + 0xCu)});
        put(rt, self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
    }
    put(rt, self, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}

// 0x08890BC8 / 0x08890FA4: first = 0x08890B44(a0, a1) (a1 = 1, or 0 in 08890FA4); second = 0x0888F548(a0) and s0 = first.
// When bswap(word(second+4)) != 0: v0 = bswap(word(first+8)). Else v0 = bswap(word(first+8)) + word(a0).
void func_08890BC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 first = call(rt, ctx, 0x08890B44u, {self, 1u});
    const u32 second = call(rt, ctx, 0x0888F548u, {self, ctx.gpr[5]});
    const u32 extra = word(rt, first + 8u);
    if (bswap(word(rt, second + 4u)) != 0u) {
        ctx.gpr[2] = bswap(extra);
    } else {
        ctx.gpr[2] = bswap(extra) + word(rt, self);
    }
}

void func_08890FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 first = call(rt, ctx, 0x08890B44u, {self, 0u});
    const u32 second = call(rt, ctx, 0x0888F548u, {self, ctx.gpr[5]});
    const u32 extra = word(rt, first + 8u);
    if (bswap(word(rt, second + 4u)) != 0u) {
        ctx.gpr[2] = bswap(extra);
    } else {
        ctx.gpr[2] = bswap(extra) + word(rt, self);
    }
}

// 0x0889836C: *a0 = 0x08CC20A8; a0+0x38 (if non-null) gets slot 1 called; a0+0x30 (if non-null) gets slot 1 called
// and its result is v0 (0 otherwise); a0+0x38 and a0+0x30 are cleared; tail call 0x088F897C(a0).

// 0x08A0F858: for each node from word(a0+0x4C): if slot 0x174 of its vtable answers 0, tail call the slot 0x168
// of that node's vtable with a0 = node (v0 = that target). Otherwise continue; v0 = 0 when the chain runs out.
void func_08A0F858(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 tail_target = 0u;
    u32 tail_node = 0u;
    bool tail_path = false;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 node = word(rt, self + 0x4Cu);
        if (node == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        while (node != 0u) {
            const u32 r = call(rt, ctx, word(rt, word(rt, node) + 0x174u), {node});
            if (r == 0u) {
                tail_target = word(rt, word(rt, node) + 0x168u);
                tail_node = node;
                tail_path = true;
                break;
            }
            node = word(rt, node + 0x4Cu);
        }
        if (!tail_path) {
            ctx.gpr[2] = 0u;
        }
    }
    if (tail_path) {
        ctx.gpr[2] = tail_target;
        ctx.gpr[25] = tail_target;
        tail_call(ctx, tail_target, {tail_node});
    }
}

// 0x08AAD580: 0x08AACE40(a0, 0); 0x08B28DC4(a0+0x84); 0x08C345A8(a0+0x68, word(a0+0x70)). If a0 != 0 and a0 != a0+0x68:
// 26 times { 0x08A69D68(cursor); cursor -= 4 } with cursor starting at a0+0x64.

// 0x08AB9998 (a0 = self, a1 = arg): for each node of the list at 0x08D7717C: obj = word(node+4);
// r = slot 0x38 of obj's vtable(obj, self, arg); a non-zero r is returned. Otherwise v0 = 0.
void func_08AB9998(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7717Cu);
    while (node != 0u) {
        const u32 obj = word(rt, node + 4u);
        const u32 target = word(rt, word(rt, obj) + 0x38u);
        const u32 r = call(rt, ctx, target, {obj, self, arg});
        if (r != 0u) {
            return;
        }
        node = word(rt, node);
    }
    ctx.gpr[2] = 0u;
}

// 0x08AF9544: found = 0x08C40D84(word(a0+0x58), half(a0+0x1E), a1); 0 returns 0. Else table = a3, or word(a0+0x68)
// when a3 is null; the word at (half(found+6) << 2) + word(table+0x10) gets a2; v0 = that address.
void func_08AF9544(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    u32 table = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08C40D84u, {word(rt, self + 0x58u), half(rt, self + 0x1Eu), wanted});
    if (found == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (table == 0u) {
        table = word(rt, self + 0x68u);
    }
    const u32 address = (half(rt, found + 6u) << 2) + word(rt, table + 0x10u);
    put(rt, address, value);
    ctx.gpr[2] = address;
}

// 0x08B18EA8: walks the list from word(a0+0x1C): r = 0x08B35FD8(word(node+4), a1). r == 0 answers word(node+8)
// (0 if node is null); otherwise continue with the next node; v0 = 0 at the end.
void func_08B18EA8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, self + 0x1Cu);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    do {
        const u32 r = call(rt, ctx, 0x08B35FD8u, {word(rt, node + 4u), arg});
        if (r == 0u) {
            ctx.gpr[2] = node != 0u ? word(rt, node + 8u) : 0u;
            return;
        }
        node = word(rt, node);
        ctx.gpr[2] = node;
    } while (node != 0u);
    ctx.gpr[2] = 0u;
}

// 0x08B1AA98 (a0 = flag): 0x08B344E0(0x08D689E4); gate = byte 0x08D68A2D; previous = byte 0x08D68A2E;
// byte 0x08D68A2E = flag & 0xFF; if gate != 0 and flag == 0: 0x08B1A9E4(). Then 0x08B3457C(0x08D689E4); v0 = previous.
void func_08B1AA98(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[4] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {0x08D689E4u});
    const u32 gate = byte_at(rt, 0x08D68A2Du);
    const u32 previous = byte_at(rt, 0x08D68A2Eu);
    rt.memory().store8(0x08D68A2Eu, static_cast<std::uint8_t>(flag));
    if (gate != 0u && flag == 0u) {
        call(rt, ctx, 0x08B1A9E4u);
    }
    call(rt, ctx, 0x08B3457Cu, {0x08D689E4u});
    ctx.gpr[2] = previous;
}

// 0x08B1CDC8 (a0 = buffer record, a2 = offset): base = word(a0) + word(a0+8), length = word(a0+4) - word(a0+8);
// 0x08B7C830(base, a1, length); if offset < length, byte base+offset = 0; tail call 0x08B1CB80(a0, a1).
void func_08B1CDC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 offset = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 base = word(rt, self) + word(rt, self + 8u);
        const u32 length = word(rt, self + 4u) - word(rt, self + 8u);
        call(rt, ctx, 0x08B7C830u, {base, ctx.gpr[5], length});
        if (offset < length) {
            rt.memory().store8(base + offset, 0u);
        }
    }
    tail_call(ctx, 0x08B1CB80u, {self, ctx.gpr[5]});
}

// 0x08B1F56C (a0 = object, a1 = key, a2 = value): 0x08B34D40(a0+8, a1, a2, a3); when word(a0) == a1: word(a0+4) = a2
// and the answer is 1. Then 0x08B34D80(a0+8). v0 = answer (0 otherwise).
void func_08B1F56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34D40u, {self + 8u, wanted, value, ctx.gpr[7]});
        if (word(rt, self) == wanted) {
            put(rt, self + 4u, value);
            result = 1u;
        }
        call(rt, ctx, 0x08B34D80u, {self + 8u, ctx.gpr[5]});
    }
    ctx.gpr[2] = result;
}

// 0x08B21D90 (a0 = object, a1 = key): state = word(word(a0+0x60)+0xF4); if half(state+2) & 2:
// x = 0x08B21410(word(word(a0+0x5C)+0xF4), a1); s = x & 0xFF; y = 0x08B21410(state, a1);
// answer = s & ((y & 0xFF) ^ s) != 0. Otherwise 0.
void func_08B21D90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, word(rt, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((half(rt, state + 2u) & 2u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B21410u, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), wanted});
        const u32 mask = first & 0xFFu;
        const u32 second = call(rt, ctx, 0x08B21410u, {state, wanted});
        const u32 mixed = mask & ((second & 0xFFu) ^ mask);
        result = mixed != 0u ? 1u : 0u;
    }
    ctx.gpr[2] = result;
}

// 0x08B21E68 (same shape as 0x08B21ED8 with 0x08B21484): state as above with flag bit 2; x = 0x08B21484(other, a1);
// y = 0x08B21484(state, a1); answer = x & (y ^ x). Otherwise 0.
void func_08B21E68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, word(rt, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((half(rt, state + 2u) & 2u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B21484u, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), wanted});
        const u32 second = call(rt, ctx, 0x08B21484u, {state, wanted});
        result = first & (second ^ first);
    }
    ctx.gpr[2] = result;
}

// 0x08B21ED8: as 0x08B21E68 with 0x08B214D8.
void func_08B21ED8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, word(rt, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((half(rt, state + 2u) & 2u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B214D8u, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), wanted});
        const u32 second = call(rt, ctx, 0x08B214D8u, {state, wanted});
        result = first & (second ^ first);
    }
    ctx.gpr[2] = result;
}

// 0x08B220CC (a0 = object, a1 = key): state as above with flag bit 1; mask = 0x08B21458(state, a1) & 0xFF;
// y = 0x08B21458(word(word(a0+0x5C)+0xF4), a1); answer = (mask ^ y) & mask. Otherwise 0.
void func_08B220CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 wanted = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 state = word(rt, word(rt, self + 0x60u) + 0xF4u);
    u32 result = 0u;
    if ((half(rt, state + 2u) & 1u) != 0u) {
        const u32 first = call(rt, ctx, 0x08B21458u, {state, wanted});
        const u32 mask = first & 0xFFu;
        const u32 second = call(rt, ctx, 0x08B21458u, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), wanted});
        result = (mask ^ second) & mask;
    }
    ctx.gpr[2] = result;
}

// 0x08B802B4 (a0 = self, a1, a2): x = 0x08B796C4(self); if word(x+0x38) == 0: 0x08B78430(0x08B796C4(self)).
// Then x2 = 0x08B796C4(self) and tail call 0x08B7F220(x2, self, a1, a2).
void func_08B802B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    u32 x2 = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 x = call(rt, ctx, 0x08B796C4u, {self, a1, a2});
        if (word(rt, x + 0x38u) == 0u) {
            const u32 z = call(rt, ctx, 0x08B796C4u, {self, a1, a2});
            call(rt, ctx, 0x08B78430u, {z, ctx.gpr[5], ctx.gpr[6]});
        }
        x2 = call(rt, ctx, 0x08B796C4u, {self, a1, a2});
    }
    tail_call(ctx, 0x08B7F220u, {x2, self, a1, a2});
}

// 0x08866AB0 (a0, a1, a2): first = 0x08866A9C(a0, a1, a2); 0 returns 0. second = slot 0x1C of first's vtable (first, a2);
// 0 returns 0. Then slot 0x10 of second's vtable (second, a1); v0 = 1.
void func_08866AB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 first = call(rt, ctx, 0x08866A9Cu, {self, a1, a2});
    if (first == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 second = call(rt, ctx, word(rt, word(rt, first) + 0x1Cu), {first, a2});
    if (second == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, word(rt, word(rt, second) + 0x10u), {second, a1});
    ctx.gpr[2] = 1u;
}

// 0x08882D4C: as 0x08874258 with vtable 0x08CC1460 and first call 0x08882854(word(a0+0xC), word(a0+8)).

} // namespace
} // namespace new_batch_main_1578
} // namespace gt::game

#define NEW1578(address, name) GT_DECOMP(address, gt::game::new_batch_main_1578::name, gt::ReturnKind::Word)
NEW1578(0x08A93944u, func_08A93944);
NEW1578(0x08A979A0u, func_08A979A0);
NEW1578(0x08AAB548u, func_08AAB548);
NEW1578(0x08AAF6B4u, func_08AAF6B4);
NEW1578(0x08AB3E48u, func_08AB3E48);
NEW1578(0x08ABF704u, func_08ABF704);
NEW1578(0x08AEDAF4u, func_08AEDAF4);
NEW1578(0x08874258u, func_08874258);
NEW1578(0x08890BC8u, func_08890BC8);
NEW1578(0x08890FA4u, func_08890FA4);
NEW1578(0x08A0F858u, func_08A0F858);
NEW1578(0x08AB9998u, func_08AB9998);
NEW1578(0x08AF9544u, func_08AF9544);
NEW1578(0x08B18EA8u, func_08B18EA8);
NEW1578(0x08B1AA98u, func_08B1AA98);
NEW1578(0x08B1CDC8u, func_08B1CDC8);
NEW1578(0x08B1F56Cu, func_08B1F56C);
NEW1578(0x08B21D90u, func_08B21D90);
NEW1578(0x08B21E68u, func_08B21E68);
NEW1578(0x08B21ED8u, func_08B21ED8);
NEW1578(0x08B220CCu, func_08B220CC);
NEW1578(0x08B802B4u, func_08B802B4);
NEW1578(0x08866AB0u, func_08866AB0);
