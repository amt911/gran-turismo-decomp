// New batch main-session 1583 (functions the gate mismatched or skipped twice; redrafted from the asm, unverified).
// Structured C from tools.disasm. Every guest call passes the argument registers the caller holds at that point (a0-a3, t0, t1),
// and v0 / v1 come back through call_regs. Frames: GuestFrame of the prologue's addiu sp; tail calls happen after the frame ends.
// Constants: the disasm's [LO] annotations are the effective addresses (the raw lui / addiu fields are placeholders), and a
// lui with no following addiu gives the high half of its address: (address + 0x8000) & 0xFFFF0000.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1583 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: v0, v1 and a1 come back in ctx the way the callee left them.
GuestResult call_regs(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_regs(rt, ctx, target, arguments).v0;
}
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// 0893431C / 089360C8: three guest calls chained through v0/v1, then a fourth call; the fifth call's answer decides whether the
// last callee's field (word at +0x1F0 of its answer) is the result, else the constant 0x08C8B264. `spill` is the frame word
// (sp+8 or sp+4) that the last call takes as its second argument.
u32 chained_lookup(Runtime &rt, AllegrexContext &ctx, u32 spill) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 result = 0x08C8B264u;
    GuestFrame frame(ctx, 0x20u);
    const u32 first = call(rt, ctx, 0x089363FCu, {a0, a1, a2, a3});
    const GuestResult second = call_regs(rt, ctx, 0x08932558u, {a0, a1, a2, a3});
    const u32 third = call(rt, ctx, 0x08936578u, {first, a1, second.v0, second.v1});
    const u32 fourth = call(rt, ctx, 0x089363FCu, {first, a1, second.v0, second.v1});
    const u32 fifth = call(rt, ctx, 0x08936544u, {fourth, third, 0x27u, frame.at(0)});
    if (fifth != 0u) {
        const u32 sixth = call(rt, ctx, 0x089363FCu, {fourth, third, 0x27u, frame.at(0)});
        result = call(rt, ctx, 0x08937D90u, {word(rt, sixth + 0x1F0u), word(rt, frame.at(spill)), 0x27u, frame.at(0)});
    }
    return result;
}
void func_0893431C(Runtime &rt, AllegrexContext &ctx) { ctx.gpr[2] = chained_lookup(rt, ctx, 8u); }
// func_0893431C with other constants:
void func_0893603C(Runtime &rt, AllegrexContext &ctx) { ctx.gpr[2] = chained_lookup(rt, ctx, 0u); }
void func_089360C8(Runtime &rt, AllegrexContext &ctx) { ctx.gpr[2] = chained_lookup(rt, ctx, 4u); }

// 08935E38: the count from 0893273C; for each index call 08935D44 into the frame and compare the masked word at +0x10 with a2.
void func_08935E38(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 result = 0xFFFFFFFFu;
    {
        GuestFrame frame(ctx, 0x40u);
        const s32 count = static_cast<s32>(call(rt, ctx, 0x0893273Cu, {a0, a1, a2, a3}));
        for (u32 i = 0; count > 0 && i < static_cast<u32>(count); ++i) {
            call(rt, ctx, 0x08935D44u, {a0, i, frame.at(0), a3});
            if ((word(rt, frame.at(0x10u)) & a1) == a2) {
                result = i;
                break;
            }
        }
    }
    ctx.gpr[2] = result;
}

// 08A0A12C: two conditional 08BEF574 calls on the object's sub-fields, then a tail call to 08C12E58 unless the last field is a3.

// 08AD9D5C: a byte-6 object with a non-negative a1 goes to 08AD9C18; the result is clamped against a cap chosen by the sub-kind.
void func_08AD9D5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    s32 result = -1;
    {
        GuestFrame frame(ctx, 0x10u);
        const s32 kind = signed_byte(rt, self + 8u);
        const bool negative = (mode & 0x80000000u) != 0u;
        if (kind == 6 && !negative) {
            const s32 sub = signed_byte(rt, self + 9u);
            const u32 r = call(rt, ctx, 0x08AD9C18u,
                               {static_cast<u32>(kind), static_cast<u32>(sub), word(rt, self + 0x10u), word(rt, self + 0x14u), 0u,
                                word(rt, self + 0x2Cu)});
            const s32 cap = sub < 3 ? 0x100 : 0x27D;
            const s32 limit = cap + static_cast<s32>(mode);
            result = static_cast<s32>(r) < limit ? static_cast<s32>(r) - cap : static_cast<s32>(mode);
        }
    }
    ctx.gpr[2] = static_cast<u32>(result);
}

// 08AFA064: if the object's +0x34 is set, two calls and a tail call to 08AF8434 with the same arguments; else return 0.
void func_08AFA064(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    if (word(rt, self + 0x34u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AF8904u, {self, a2, a2, a3});
        call(rt, ctx, 0x08AF9FB0u, {self, a1, a2, a3});
    }
    tail_call(ctx, 0x08AF8434u, {self, a1, a2, a3});
}

// 08B09AD0: one call on the global, then (when the object's flags allow) a call on the sub-object and the flag is set.
void func_08B09AD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    constexpr u32 kGlobal = 0x08D473C0u;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B344E0u, {kGlobal, a1, a2, a3});
        const u32 p = word(rt, self) + 0xD4u;
        if (rt.memory().load8(p + 0x29u) == 0u || rt.memory().load8(p + 0x28u) != 0u) {
            call(rt, ctx, 0x08B3457Cu, {kGlobal, a1, a2, a3});
        } else {
            call(rt, ctx, 0x08B09298u, {a1, p, a2, a3});
            put8(rt, p + 0x28u, 1u);
            call(rt, ctx, 0x08B3457Cu, {kGlobal, p, a2, a3});
            result = 1u;
        }
    }
    ctx.gpr[2] = result;
}

// 08B21D04: two calls to 08B2152C; the answer is the pair of masked xors (first & (second ^ first)) per word, or 0,0 when the flag is clear.
void func_08B21D04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    u32 v0 = 0u;
    u32 v1 = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 state = word(rt, word(rt, self + 0x60u) + 0xF4u);
        if ((rt.memory().load16(state + 2u) & 2u) != 0u) {
            const GuestResult first = call_regs(rt, ctx, 0x08B2152Cu, {word(rt, word(rt, self + 0x5Cu) + 0xF4u), a1, 0u, 0u});
            const GuestResult second = call_regs(rt, ctx, 0x08B2152Cu, {state, a1, 0u, 0u});
            const u32 x0 = second.v0 ^ first.v0;
            const u32 x1 = second.v1 ^ first.v1;
            v0 = first.v0 & x0;
            v1 = first.v1 & x1;
        }
    }
    ctx.gpr[2] = v0;
    ctx.gpr[3] = v1;
}

// 0886A538: clears the object's header, zeroes 0x80 records of 0x84 bytes (byte +0x83), runs the two setup calls and tail-calls 0886AF48.
void func_0886A538(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 inner = self + 0x4238u;
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
        call(rt, ctx, 0x08875038u, {self + 8u, inner, a2, a3});
        put16(rt, self + 0x420Cu, 0u);
        put16(rt, self + 0x420Eu, 0u);
        call(rt, ctx, 0x08B28DCCu, {self + 0x4210u, inner, a2, a3});
        for (u32 k = 0; k < 0x80u; ++k) put8(rt, self + 0xCu + k * 0x84u + 0x83u, 0u);
        call(rt, ctx, 0x0886CE44u, {inner, inner, a2, a3});
        put(rt, self + 0x4240u, 0x08CBF6C0u);
    }
    tail_call(ctx, 0x0886AF48u, {inner, self + 0x4240u});
}

// 0887B37C: one call, then (unless the head is 0 or the end marker) 24 records of 0x38 bytes from end-0x38 downwards, each with
// three calls and a conditional fourth; v0 is the last callee's answer, or the head when the loop does not run.

// 088E6D00: a virtual call on the object (vtable +0x50) and a count of the nonzero bytes among the first four bytes of its answer.
void func_088E6D00(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 count = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 obj = word(rt, a0);
        call(rt, ctx, 0x08B344E0u, {obj + 0xECu, a1, a2, a3});
        const u32 method = word(rt, word(rt, obj) + 0x50u);
        const u32 answer = call(rt, ctx, method, {obj, a1, a2, a3});
        if (answer != 0u) {
            for (u32 i = 0; i < 4u; ++i) {
                if (rt.memory().load8(answer + i) != 0u) ++count;
            }
        }
        call(rt, ctx, 0x08B3457Cu, {word(rt, a0) + 0xECu, a1, a2, a3});
    }
    ctx.gpr[2] = count;
}

// 089BCFF0: with a1's +0x3C object carrying a +4 word, one call on the object; else two calls, the second with the sp buffer.
void func_089BCFF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    constexpr u32 kTable = 0x08CA5DA8u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 obj = word(rt, a1 + 0x3Cu);
        if (obj != 0u && word(rt, obj + 4u) != 0u) {
            call(rt, ctx, 0x089BCE20u, {self, obj, 0u, kTable});
        } else {
            const u32 found = call(rt, ctx, 0x08A7BDB0u, {a1, a1, a2, a3});
            call(rt, ctx, 0x08B85EB8u, {self, found, frame.at(0), a3});
        }
    }
    ctx.gpr[2] = self;
}

// 08ACB048: a three-word output (call result, then a 0x08D771B0 pointer); a name byte decides whether 08B64494 runs.
void func_08ACB048(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    constexpr u32 kName = 0x08D771A8u;
    constexpr u32 kSlot = 0x08D771B0u;
    constexpr u32 kHigh = 0x08D70000u;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, out, call(rt, ctx, 0x08B62344u, {1u, a1, a2, a3}));
        if (signed_byte(rt, kName) != 0) {
            result = kHigh;
        } else {
            const u32 found = call(rt, ctx, 0x08B6441Cu, {kName, 0u, a2, a3});
            if (found == 0u) {
                result = 0u;
            } else {
                result = call(rt, ctx, 0x08B64494u, {kName, kHigh, a2, a3});
            }
        }
        put(rt, out + 4u, kSlot);
    }
    ctx.gpr[2] = result;
}

// 08ADBBD4 / 08AE0994 share the shape: a lookup (08ADB278 / 08ADDCD4), then a store into the answer's table
// (halfword at +0x19C, index < 4 / word at +0xB0, index < 8), else a call through the global at 0x08CDFB3C.
u32 indexed_store(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 name, u32 limit, u32 flagged_table, u32 flagged_b, u32 flagged_c,
                  u32 flagged_zero_result, bool halfword_store, u32 store_offset) {
    const u32 a0 = ctx.gpr[4];
    const u32 index = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    const u32 base = call(rt, ctx, lookup, {a0, name, value, a3});
    if (base == 0u) return 0u;
    if (index < limit) {
        const u32 slot = halfword_store ? base + (index << 1) : base + (index << 2);
        if (halfword_store) {
            put16(rt, slot + store_offset, value);
        } else {
            put(rt, slot + store_offset, value);
        }
        return slot;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        // a0 = the global's pointer; t0 = index (the fifth argument).
        return call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), flagged_table, flagged_b, flagged_c, index});
    }
    return flagged_zero_result;
}
void func_08ADBBD4(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = indexed_store(rt, ctx, 0x08ADB278u, 0x08C90E18u, 4u, 0x08C90D44u, 0x255u, 0x08C90E20u, 0x08CE0000u, true, 0x19Cu);
}
// func_08ADBBD4 with other constants:
void func_08AE1930(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = indexed_store(rt, ctx, 0x08ADDCD4u, 0x08C91318u, 4u, 0x08C90FE4u, 0xA2Bu, 0x08C911BCu, 0x08CE0000u, true, 0xA8u);
}
void func_08AE0994(Runtime &rt, AllegrexContext &ctx) {
    ctx.gpr[2] = indexed_store(rt, ctx, 0x08ADDCD4u, 0x08C911B4u, 8u, 0x08C90FE4u, 0x86Fu, 0x08C911BCu, 0x08CE0000u, false, 0xB0u);
}

// 08B01A9C: a call; if it answers 0, a second call and a halfword update of the record it returns (scaled by 3 bits).

// 08B0A650: a lookup (3065F0-style) returns an object; with a1 == 2 a method at slot +0xCC runs first; then the +0xF0 method.
void func_08B0A650(Runtime &rt, AllegrexContext &ctx) {
    const u32 obj = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 target = call(rt, ctx, 0x08B0A5F0u, {obj, a1, a2, a3});
        if (target != 0u) {
            u32 second_arg = 0xFFFFFFFFu;
            if (a1 == 2u) {
                second_arg = call(rt, ctx, word(rt, word(rt, target) + 0xCCu), {target, a2, 0xFFFFFFFFu, a3});
            }
            result = call(rt, ctx, word(rt, word(rt, target) + 0xF0u), {target, second_arg, a3, a3});
        }
    }
    ctx.gpr[2] = result;
}

// 08B0F164: a 0x120-byte frame buffer filled by 0C C0CC / 0EA48 and used by 0DE3C / 0EA58 on the answer; v0 is 0x15 or the field at +0xA8.

// 08B15D9C / 08B15E2C: a 0x30-byte record is filled by 08B15CB8 on the stack, copied into a0 with three more words.
void fill_and_copy(Runtime &rt, AllegrexContext &ctx, u32 first_word, u32 second_word) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a3 = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    put(rt, frame.at(0), first_word);
    put(rt, frame.at(4), second_word);
    call(rt, ctx, 0x08B15CB8u, {frame.at(0x10u), a1, frame.at(0), a3});
    for (u32 block = 0; block < 0x30u; block += 0x10u) {
        for (u32 w = 0; w < 0x10u; w += 4u) {
            put(rt, out + block + w, word(rt, frame.at(0x10u + block + w)));
        }
    }
    put(rt, out + 0x30u, word(rt, frame.at(0x40u)));
    put(rt, out + 0x34u, word(rt, frame.at(0x44u)));
    put(rt, out + 0x38u, word(rt, frame.at(0x48u)));
    ctx.gpr[2] = out;
}
void func_08B15D9C(Runtime &rt, AllegrexContext &ctx) { fill_and_copy(rt, ctx, ctx.gpr[6], ctx.gpr[7]); }
void func_08B15E2C(Runtime &rt, AllegrexContext &ctx) { fill_and_copy(rt, ctx, 0u, 0u); }

// 08B35184: walks the global list at 0x08D69408; each node's array gets 08C7A938 per element, then the node's own call.
// v0 is the last callee's answer, or the high half of the list address when the list is empty.
void func_08B35184(Runtime &rt, AllegrexContext &ctx) {
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    constexpr u32 kHead = 0x08D69408u;
    u32 result = 0x08D70000u;
    {
        GuestFrame frame(ctx, 0x20u);
        u32 node = word(rt, kHead);
        if (node != 0u) {
            do {
                const u32 next = word(rt, node + 4u);
                if (word(rt, node + 0xCu) != 0u) {
                    u32 entry = node + 0x10u;
                    u32 k = 0u;
                    do {
                        const u32 element = word(rt, entry);
                        ++k;
                        entry += 0xCu;
                        result = call(rt, ctx, 0x08C7A938u, {word(rt, element + 0xCu), a1, a2, a3});
                    } while (k < word(rt, node + 0xCu));
                }
                result = call(rt, ctx, 0x08C7A938u, {word(rt, node + 8u), a1, a2, a3});
                node = next;
            } while (node != 0u);
        }
    }
    ctx.gpr[2] = result;
}

// 08889AE8: stores two vtables, zeroes three 12-byte records, then three calls on the sub-objects and a tail call to 08BA9CC4.
void func_08889AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088899D4u, {self, a1, a2, a3});
        put(rt, self, 0x08CC19B0u);
        put(rt, self + 8u, 0x08CC19ECu);
        for (u32 n = 0; n < 3u; ++n) {
            const u32 cell = self + 0x1Cu + n * 0xCu;
            put(rt, cell, 0u);
            put(rt, cell + 4u, 0u);
            put(rt, cell + 8u, 0u);
        }
        call(rt, ctx, 0x08B1C2BCu, {self + 0x40u, a1, a2, a3});
        call(rt, ctx, 0x08BA9CC4u, {self + 0x1Cu, 0x10u, a2, a3});
        call(rt, ctx, 0x08BA9CC4u, {self + 0x28u, 0x10u, a2, a3});
    }
    tail_call(ctx, 0x08BA9CC4u, {self + 0x34u, 0x10u});
}
// func_08889AE8 with other constants:
void func_08889A54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x088899D4u, {self, a1, a2, a3});
        put(rt, self, 0x08CC19B0u);
        put(rt, self + 8u, 0x08CC19ECu);
        for (u32 n = 0; n < 3u; ++n) {
            const u32 cell = self + 0x1Cu + n * 0xCu;
            put(rt, cell, 0u);
            put(rt, cell + 4u, 0u);
            put(rt, cell + 8u, 0u);
        }
        call(rt, ctx, 0x08B1C2BCu, {self + 0x40u, a1, a2, a3});
        call(rt, ctx, 0x08BA9CC4u, {self + 0x1Cu, 0x10u, a2, a3});
        call(rt, ctx, 0x08BA9CC4u, {self + 0x28u, 0x10u, a2, a3});
    }
    tail_call(ctx, 0x08BA9CC4u, {self + 0x34u, 0x10u});
}

// 0890F078: a call, then a reference count on the object at +4: when it drops to zero, a virtual call (+8) and, when the second
// count drops too, a tail call through the vtable (+0xC). Otherwise v0 is 1 (or the first call's answer when there is no object).
void func_0890F078(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 result = 0u;
    bool tail = false;
    u32 tail_target = 0u;
    u32 tail_object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x0890EFC0u, {self, a1, a2, a3});
        const u32 object = word(rt, self + 4u);
        if (object != 0u) {
            result = 1u;
            const u32 old = word(rt, object + 4u);
            put(rt, object + 4u, old - 1u);
            if (old == 1u) {
                call(rt, ctx, word(rt, word(rt, object) + 8u), {object, a1, a2, a3});
                const u32 old2 = word(rt, object + 8u);
                put(rt, object + 8u, old2 - 1u);
                if (old2 == 1u) {
                    tail = true;
                    tail_object = object;
                    tail_target = word(rt, word(rt, object) + 0xCu);
                }
            }
        }
    }
    if (tail) {
        tail_call(ctx, tail_target, {tail_object});
        return;
    }
    ctx.gpr[2] = result;
}

// 08A8D14C: a call fills a pointer in the frame; when it is set, the pointer is passed to 2AA358 and, if the second word is set,
// 2AA5F0 runs with the record at +0x10; then 2579EC on the frame words. Ends with 2579EC on the frame's first word.
void func_08A8D14C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08A8CE2Cu, {frame.at(0), self, arg, a3});
        const u32 pointer = word(rt, frame.at(0));
        u32 a1 = pointer;
        if (pointer != 0u) {
            call(rt, ctx, 0x08AAE358u, {frame.at(4), a1, arg, a3});
            const u32 second = word(rt, frame.at(4));
            if (second != 0u) {
                const u32 record = word(rt, frame.at(0));
                if (record == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1D60u, a1, arg, a3});
                a1 = record + 0x10u;
                call(rt, ctx, 0x08AAE5F0u, {second, a1, arg, a3});
            }
            call(rt, ctx, 0x08A5B9ECu, {frame.at(4), a1, arg, a3});
        }
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0), a1, arg, a3});
    }
}

// 08A94630 / 08A946C4 (the same code): fills the object's header from a source record, one call, and a tail call to 08B79A88
// when the source's +0x14 is set; else v0 is 0.
void fill_from_record(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    u32 result = 0u;
    bool tail = false;
    u32 t0 = 0u;
    u32 t1 = 0u;
    u32 t2 = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08A782D8u, {self, src, a2, a3});
        const u32 v0 = word(rt, src + 0x1Cu);
        const u32 x = word(rt, src + 0x20u);
        put(rt, self, 0x08CBE0E0u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, v0);
        put(rt, self + 0x1Cu, v0);
        put(rt, self + 0x20u, x);
        if (v0 != 0u) {
            const u32 r1 = call(rt, ctx, 0x08B35840u, {x, v0, x, a3});
            put(rt, self + 0x14u, r1);
            const u32 next = word(rt, src + 0x14u);
            if (next != 0u) {
                tail = true;
                t0 = r1;
                t1 = next;
                t2 = word(rt, src + 0x1Cu);
            }
        }
    }
    if (tail) {
        tail_call(ctx, 0x08B79A88u, {t0, t1, t2});
        return;
    }
    ctx.gpr[2] = result;
}
void func_08A94630(Runtime &rt, AllegrexContext &ctx) { fill_from_record(rt, ctx); }
void func_08A946C4(Runtime &rt, AllegrexContext &ctx) { fill_from_record(rt, ctx); }

// 08A9BE40 / 08A9C014 (one body): a table lookup of the object's member (field +0x78 / +0x74), a virtual call on the entry and a
// call to 08B3457C; v0 is the output pointer a0.
void dispatch_member(Runtime &rt, AllegrexContext &ctx, u32 member_offset) {
    const u32 out = ctx.gpr[4];
    const u32 obj = ctx.gpr[5];
    const u32 index = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 sub = obj + 0x4Cu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B344E0u, {sub, obj, index, a3});
        const u32 table = word(rt, word(rt, obj + member_offset) + 0x14u);
        const u32 entry = word(rt, table + (index << 2));
        if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2568u, obj, index, a3});
        const u32 method = word(rt, word(rt, entry) + 0xCu);
        call(rt, ctx, method, {out, entry, index, a3});
        call(rt, ctx, 0x08B3457Cu, {sub, entry, index, a3});
    }
    ctx.gpr[2] = out;
}

// 08AAB67C: appends a byte to a counted buffer whose header sits 0xC bytes below the pointer stored at a0; grows it first when
// needed (08B864EC), then writes the terminator byte from 0x08CB7430 after the new end.
void func_08AAB67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 ch = ctx.gpr[5] & 0xFFu;
    const u32 a3 = ctx.gpr[7];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 base0 = word(rt, self);
        const u32 size0 = word(rt, base0 - 0xCu);
        const u32 cap = word(rt, base0 - 8u);
        const u32 need = size0 + 1u;
        const bool grow = cap < need || static_cast<s32>(word(rt, base0 - 4u)) > 0;
        if (grow) call(rt, ctx, 0x08B864ECu, {self, need, base0, a3});
        const u32 base = word(rt, self);
        const u32 size = word(rt, base - 0xCu);
        put8(rt, base + size, ch);
        put(rt, base - 4u, 0u);
        put(rt, base - 0xCu, need);
        put8(rt, base + need, rt.memory().load8(0x08CB7430u));
    }
    ctx.gpr[2] = self;
}

// 08870FBC: stores a vtable, calls the method at +0x2C on the object's sub-object (when set), then the second object's method at
// slot 0 with the first object as the record; both pointers are cleared. v0 is the second vtable.
void func_08870FBC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    put(rt, self, 0x08CBF948u);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first_obj = word(rt, self + 0xCu);
        const u32 x = word(rt, first_obj + 0x80u);
        if (x != 0u) {
            call(rt, ctx, word(rt, word(rt, x) + 0x2Cu), {x, a1, a2, a3});
            put(rt, word(rt, self + 0xCu) + 0x80u, 0u);
        }
        const u32 second_obj = word(rt, self + 0x10u);
        if (second_obj != 0u) {
            const u32 method = word(rt, word(rt, second_obj));
            a1 = word(rt, self + 0xCu);
            call(rt, ctx, method, {second_obj, a1, a2, a3});
            put(rt, self + 0xCu, 0u);
            put(rt, self + 0x10u, 0u);
        }
    }
    put(rt, self, 0x08CBF428u);
    ctx.gpr[2] = 0x08CBF428u;
}

#define NEW1583(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1583::name, gt::ReturnKind::kind)
} // namespace
} // namespace new_batch_main_1583
} // namespace gt::game

NEW1583(0x0893431Cu, func_0893431C, Word);
NEW1583(0x0893603Cu, func_0893603C, Word);
NEW1583(0x08935E38u, func_08935E38, Word);
NEW1583(0x089360C8u, func_089360C8, Word);
NEW1583(0x08AD9D5Cu, func_08AD9D5C, Word);
NEW1583(0x08AFA064u, func_08AFA064, Word);
NEW1583(0x08B09AD0u, func_08B09AD0, Word);
NEW1583(0x08B21D04u, func_08B21D04, Word);
NEW1583(0x0886A538u, func_0886A538, Word);
NEW1583(0x08870FBCu, func_08870FBC, Word);
NEW1583(0x088E6D00u, func_088E6D00, Word);
NEW1583(0x089BCFF0u, func_089BCFF0, Word);
NEW1583(0x08ACB048u, func_08ACB048, Word);
NEW1583(0x08ADBBD4u, func_08ADBBD4, Word);
NEW1583(0x08AE1930u, func_08AE1930, Word);
NEW1583(0x08AE0994u, func_08AE0994, Word);
NEW1583(0x08B0A650u, func_08B0A650, Word);
NEW1583(0x08B15D9Cu, func_08B15D9C, Word);
NEW1583(0x08B15E2Cu, func_08B15E2C, Word);
NEW1583(0x08B35184u, func_08B35184, Word);
NEW1583(0x08889AE8u, func_08889AE8, Word);
NEW1583(0x08889A54u, func_08889A54, Word);
NEW1583(0x0890F078u, func_0890F078, Word);
NEW1583(0x08A8D14Cu, func_08A8D14C, Word);
NEW1583(0x08A94630u, func_08A94630, Word);
NEW1583(0x08A946C4u, func_08A946C4, Word);
NEW1583(0x08AAB67Cu, func_08AAB67C, Word);
