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
// 08A0A12C: two conditional 08BEF574 calls on the object's sub-fields, then a tail call to 08C12E58 unless the last field is a3.

// 0887B37C: one call, then (unless the head is 0 or the end marker) 24 records of 0x38 bytes from end-0x38 downwards, each with
// three calls and a conditional fourth; v0 is the last callee's answer, or the head when the loop does not run.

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
// 08B01A9C: a call; if it answers 0, a second call and a halfword update of the record it returns (scaled by 3 bits).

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

NEW1583(0x08870FBCu, func_08870FBC, Word);
NEW1583(0x08B15D9Cu, func_08B15D9C, Word);
NEW1583(0x08B15E2Cu, func_08B15E2C, Word);
NEW1583(0x0890F078u, func_0890F078, Word);
