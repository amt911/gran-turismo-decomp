// Main-session batch 1572: functions drafted from tools.disasm, structured C. Each comment carries the asm evidence
// for the shape written into gt-ops/shapes/shapes_main1572.txt (delay slots, signedness, the argument registers a
// callee reads).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1572 {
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
u32 swapped(Runtime &rt, u32 address) { return __builtin_bswap32(word(rt, address)); }
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// 0x08933580 (a0 = object): while +0x100 and +0x104 are both -1 nothing happens and v0 = -1; otherwise
// 0x089363FC(a0 = -1) gives the table, 0x08936584(table, a1, +0x100, +0x104, sp) fills a 16-byte stack block and
// v0 = the byte at sp+6. Both `bne` paths run the delay slot `a0 = -1` (the second call's a0 is the first's v0).
void func_08933580(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[3] = word(rt, self + 0x100u);
    ctx.gpr[4] = 0xFFFFFFFFu;
    if (ctx.gpr[3] == 0xFFFFFFFFu && word(rt, self + 0x104u) == ctx.gpr[3]) {
        ctx.gpr[2] = ctx.gpr[4];
        return;
    }
    const u32 table = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    ctx.gpr[6] = word(rt, self + 0x100u);
    ctx.gpr[7] = word(rt, self + 0x104u);
    ctx.gpr[4] = table;
    call(rt, ctx, 0x08936584u, {table, a1, ctx.gpr[6], ctx.gpr[7], frame.at(0)});
    ctx.gpr[4] = rt.memory().load8(frame.at(6u));
    ctx.gpr[2] = ctx.gpr[4];
}

// 0x089B3190 (a0 = out vector, a1, a2 = source vector): zeroes a 16-byte stack block, 0x089B30F8(sp, a1, a2) fills it,
// then the four floats are copied out in the asm's order (+0, +0xC, +4, +8) — skipped when out is already sp.
// v0 is the callee's.
void func_089B3190(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0), 0u);
    put(rt, frame.at(4), 0u);
    put(rt, frame.at(8), 0u);
    put(rt, frame.at(0xC), 0u);
    ctx.gpr[6] = out;
    ctx.gpr[4] = frame.at(0);
    call(rt, ctx, 0x089B30F8u, {frame.at(0), a1, out});
    if (out == ctx.gpr[29]) return;
    const float first = float_at(rt, frame.at(0));
    const float last = float_at(rt, frame.at(0xC));
    put_float(rt, out + 0u, first);
    put_float(rt, out + 0xCu, last);
    const float second = float_at(rt, frame.at(4));
    const float third = float_at(rt, frame.at(8));
    put_float(rt, out + 4u, second);
    put_float(rt, out + 8u, third);
}

// 0x089B34F8 (a0 = object): walks +0xF4 and then each 0x08968E68 result while bit 0x10 of +0x60 is clear;
// 1 when a node has the bit, 0 when the chain is empty or ends. The bnel loads +0x60 before the null test.

// 0x08A008FC (a0 = object): the same walk over +0xF8, bit 0x1000 of +0xE0 and 0x08965D98, but it answers the first
// node without the bit (or 0 when the chain is empty / ends).

// 0x08B0B6E8 (a0 = object, a1 = record): 0x08B0B630(a0, a1); with a1 null v0 = 0x33620000 (only the lui ran), else
// the byte-reversed magic at *a1 is compared with 0x33627067 and a match hands a1 to 0x08B0B1F8 before storing it at
// +4 of the object with a zero at +0.
void func_08B0B6E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B0B630u, {self, record});
    if (record == 0u) {
        ctx.gpr[2] = 0x33620000u;
        return;
    }
    ctx.gpr[3] = swapped(rt, record);
    ctx.gpr[2] = 0x33627067u;
    if (ctx.gpr[3] != ctx.gpr[2]) return;
    call(rt, ctx, 0x08B0B1F8u, {record, record});
    put(rt, self + 4u, record);
    put(rt, self + 0u, 0u);
}

// 0x08B34430 (a1-a3 unused): 0x08B3433C(sp) fills three words; a negative answer gives v0 = v1 = -1, else the 64-bit
// product (sp+8) * (sp+0xC) * (sp+4) comes back as v0 = low, v1 = high (multu / madd accumulate).

// 0x0881A968 (a0 = object, a2 / a3 / t0): 0x0881A8C0(a0, a1, a2, a3, t0) > 0 stores t0 at +0xC, a2 at +0x10 and a3 at
// +0x14 and answers 1 (v1 = 1), otherwise 0 (v1 = 0, set in the branch's delay slot).
void func_0881A968(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    GuestFrame frame(ctx, 0x20u);
    const u32 answer = call(rt, ctx, 0x0881A8C0u, {self, ctx.gpr[5], a2, a3, t0});
    ctx.gpr[3] = 0u;
    if (static_cast<s32>(answer) <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    put(rt, self + 0xCu, t0);
    ctx.gpr[3] = 1u;
    put(rt, self + 0x10u, a2);
    put(rt, self + 0x14u, a3);
    ctx.gpr[2] = 1u;
}

// 0x08930AFC / 0x0893124C (a0 = key, a1, a2): lookup(a0, a1, a2); null answers 0 (a0 = 0), else getter(v0) gives the
// pair (v0, v1) that goes to the tail call as a0 / a1 with a1 / a2 of this frame as a2 / a3.
void lookup_forward_tail(Runtime &rt, AllegrexContext &ctx, u32 lookup, u32 getter, u32 tail) {
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    u32 object;
    u32 high;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, lookup, {ctx.gpr[4], a1, a2});
        ctx.gpr[4] = object;
        if (object == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const GuestResult pair = call_guest(rt, ctx, getter, {object}, {});
        object = pair.v0;
        high = pair.v1;
        ctx.gpr[2] = object;
        ctx.gpr[3] = high;
    }
    tail_call(ctx, tail, {object, high, a1, a2});
}
void func_08930AFC(Runtime &rt, AllegrexContext &ctx) {
    lookup_forward_tail(rt, ctx, 0x08930918u, 0x08930170u, 0x08930A9Cu);
}
void func_0893124C(Runtime &rt, AllegrexContext &ctx) {
    lookup_forward_tail(rt, ctx, 0x08930918u, 0x08930170u, 0x089311ECu);
}

// 0x08974F00 (a0 = object): installs the two vtables, 0x08BE5BC0(+0xA8, +0xAC, sp), releases +0xA8 through
// 0x08B35254 when it is non-null, and ends with 0x089D8D30(this); v0 is that call's.

// 0x089930F8 (a0 = object): installs the two vtables, releases +0x130 and +0x12C through 0x08A5B930 when non-null,
// then tail-calls 0x08A0DD40(this).

// 0x08AB7924 / 0x08AB7D88 / 0x08AB7DEC (a0 = table): 0x08B36018(entry, 0, 0xA4) over 32 entries 0xA4 bytes apart
// (the counter bumps in the call's delay slot), then a zero at +0x1480. v0 is the last call's.
void clear_entries(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    u32 entry = base;
    for (u32 i = 0u; i != 0x20u; ++i) {
        call(rt, ctx, 0x08B36018u, {entry, 0u, 0xA4u});
        entry += 0xA4u;
    }
    put(rt, base + 0x1480u, 0u);
}
void func_08AB7924(Runtime &rt, AllegrexContext &ctx) { clear_entries(rt, ctx); }
void func_08AB7D88(Runtime &rt, AllegrexContext &ctx) { clear_entries(rt, ctx); }
void func_08AB7DEC(Runtime &rt, AllegrexContext &ctx) { clear_entries(rt, ctx); }

// 0x08AB98E8 (a0 = argument): walks the list at 0x08D7717C; each node's +4 is asked through vtable slot 0x30 with
// (object, a0) and a non-zero answer gives 1. The beql nullifies its `s0 = *s0` on the true answer.
void func_08AB98E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7717Cu);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (;;) {
        const u32 object = word(rt, node + 4u);
        ctx.gpr[4] = object;
        const u32 target = word(rt, word(rt, object) + 0x30u);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[5] = argument;
        if (call_indirect(rt, ctx, target, {object, argument}) != 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
        node = word(rt, node + 0u);
        if (node == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
}
// func_08AB98E8 with other constants:
void func_08AB9624(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, 0x08D7717Cu);
    if (node == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (;;) {
        const u32 object = word(rt, node + 4u);
        ctx.gpr[4] = object;
        const u32 target = word(rt, word(rt, object) + 0x40u);
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[5] = argument;
        if (call_indirect(rt, ctx, target, {object, argument}) != 0u) {
            ctx.gpr[2] = 1u;
            return;
        }
        node = word(rt, node + 0u);
        if (node == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
}

// 0x08ADCD84 (a0 = index, a1 = table index): the table at 0x08ADB278(a0, 0x08C90FA8); v0 = the word at +8 of entry
// `a1` (8 bytes each) of its +0x28 array, when the array exists and 0 <= a1 <= count-1 (signed), else 0.
void func_08ADCD84(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 table = call(rt, ctx, 0x08ADB278u, {ctx.gpr[4], 0x08C90FA8u});
    u32 value = 0u;
    if (table != 0u) {
        const u32 entries = word(rt, table + 0x28u);
        if (entries != 0u && static_cast<s32>(index) >= 0) {
            const u32 last = word(rt, table + 0x30u) - 1u;
            if (!(static_cast<s32>(last) < static_cast<s32>(index))) value = word(rt, entries + (index << 3) + 8u);
        }
    }
    ctx.gpr[2] = value;
}

// 0x08B0A6E0 (a0 = object, a1 = mode, a2, a3): 0x08B0A5F0(a0, a1 ^ 2); the answer (a0) is asked through vtable slot
// 0xF0 with (a0, mode == 2 ? a2 : -1, a3) and both v0 and v1 take its result; a null answer gives 0.
void func_08B0A6E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[5] ^ 2u;
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    const u32 middle = mode == 0u ? ctx.gpr[6] : 0xFFFFFFFFu;
    const u32 object = call(rt, ctx, 0x08B0A5F0u, {ctx.gpr[4], mode});
    ctx.gpr[4] = object;
    ctx.gpr[5] = middle;
    ctx.gpr[6] = third;
    ctx.gpr[3] = 0u;
    if (object == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 vtable = word(rt, object);
    ctx.gpr[3] = vtable;
    const u32 answer = call_indirect(rt, ctx, word(rt, vtable + 0xF0u), {object, middle, third});
    ctx.gpr[3] = answer;
    ctx.gpr[2] = answer;
}

// 0x08B0C454 (a0 = object, a1): 0x08B0C43C(a0, a1); a null answer gives 0, else the tail call through vtable slot
// 0x98 with (object, a0, a1).
void func_08B0C454(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    u32 object;
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        object = call(rt, ctx, 0x08B0C43Cu, {self, a1});
        ctx.gpr[4] = object;
        ctx.gpr[5] = self;
        ctx.gpr[6] = a1;
        if (object == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        ctx.gpr[3] = word(rt, object);
        target = word(rt, ctx.gpr[3] + 0x98u);
        ctx.gpr[2] = target;
        ctx.gpr[25] = target;
    }
    tail_call(ctx, target, {object, self, a1});
}

// 0x08B1AD24 (a0 = out, a1 = u16 source, a2 = count): 0x08B1AC90(out, *source, 1) `count` times, source stepping two
// bytes (the count down in the call's delay slot), then a zero byte at the end; v0 = a0.
void func_08B1AD24(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 source = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x10u);
    u32 out = self;
    for (s32 remaining = count; remaining > 0; --remaining) {
        const u32 unit = rt.memory().load16(source);
        out = call(rt, ctx, 0x08B1AC90u, {out, unit, 1u});
        source += 2u;
    }
    rt.memory().store8(out, 0u);
    ctx.gpr[2] = self;
}

// The lazy globals: the signed guard byte at `guard` (0x08B6441C reads it, 0x08B64494 re-arms it) and the 12-byte
// object at `object`, zeroed (+8, +4, then +0 in the call's delay slot) the first time. v0 = the object, always.
void lazy_global(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 object) {
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[3] = static_cast<u32>(signed_byte(rt, guard));
    ctx.gpr[4] = guard;
    if (ctx.gpr[3] == 0u) {
        const u32 ready = call(rt, ctx, 0x08B6441Cu, {guard});
        ctx.gpr[4] = guard;
        if (ready != 0u) {
            put(rt, object + 8u, 0u);
            put(rt, object + 4u, 0u);
            put(rt, object + 0u, 0u);
            call(rt, ctx, 0x08B64494u, {guard});
        }
    }
    ctx.gpr[2] = object;
}
void func_08B8E7A4(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75138u, 0x08D75240u); }
void func_08B9B5B0(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75798u, 0x08D757DCu); }
void func_08B9B7A4(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D757C8u, 0x08D757E8u); }
void func_08B9B808(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75790u, 0x08D757F4u); }
void func_08B9B86C(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75708u, 0x08D75800u); }
void func_08B9B8D0(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75780u, 0x08D7580Cu); }
void func_08B9B934(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75778u, 0x08D75818u); }
void func_08B9B998(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75770u, 0x08D75824u); }
void func_08B9B9FC(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75768u, 0x08D75830u); }
void func_08B9BA60(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D757C0u, 0x08D7583Cu); }
void func_08B9BAC4(Runtime &rt, AllegrexContext &ctx) { lazy_global(rt, ctx, 0x08D75788u, 0x08D75848u); }

} // namespace
} // namespace new_batch_main_1572
} // namespace gt::game

#define NEW1572(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1572::name, gt::ReturnKind::kind)
NEW1572(0x08933580u, func_08933580, Word);
NEW1572(0x089B3190u, func_089B3190, Word);
NEW1572(0x08B0B6E8u, func_08B0B6E8, Word);
NEW1572(0x0881A968u, func_0881A968, Word);
NEW1572(0x08930AFCu, func_08930AFC, Word);
NEW1572(0x0893124Cu, func_0893124C, Word);
NEW1572(0x08AB7924u, func_08AB7924, Word);
NEW1572(0x08AB7D88u, func_08AB7D88, Word);
NEW1572(0x08AB7DECu, func_08AB7DEC, Word);
NEW1572(0x08AB98E8u, func_08AB98E8, Word);
NEW1572(0x08AB9624u, func_08AB9624, Word);
NEW1572(0x08ADCD84u, func_08ADCD84, Word);
NEW1572(0x08B0A6E0u, func_08B0A6E0, Word);
NEW1572(0x08B0C454u, func_08B0C454, Word);
NEW1572(0x08B1AD24u, func_08B1AD24, Word);
NEW1572(0x08B8E7A4u, func_08B8E7A4, Word);
NEW1572(0x08B9B5B0u, func_08B9B5B0, Word);
NEW1572(0x08B9B7A4u, func_08B9B7A4, Word);
NEW1572(0x08B9B808u, func_08B9B808, Word);
NEW1572(0x08B9B86Cu, func_08B9B86C, Word);
NEW1572(0x08B9B8D0u, func_08B9B8D0, Word);
NEW1572(0x08B9B934u, func_08B9B934, Word);
NEW1572(0x08B9B998u, func_08B9B998, Word);
NEW1572(0x08B9B9FCu, func_08B9B9FC, Word);
NEW1572(0x08B9BA60u, func_08B9BA60, Word);
NEW1572(0x08B9BAC4u, func_08B9BAC4, Word);
