// New batch main-913 (draft, unverified). Structured C from tools.disasm: container destructor loops
// (stride 4 and 0x10), the std::string-like copy with a byte buffer, six shared-pointer factory-shaped
// constructors, four two-base initialisers, a range insert/move pair, a float argmax over an array and
// three teardown/tail-call shapes.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_913 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using s16 = std::int16_t;

// A nested call: v0 comes back as the callee left it, and so does $a1 — the original passes the callee's
// leftover $a1 on whenever it does not set one itself (start of a call: the caller's own $a1, which is what
// call_guest copies into the callee).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[5] = result.a1;
    return ctx.gpr[2];
}
u32 half_u(Runtime &rt, u32 a) { return rt.memory().load16(a); }
s32 half_s(Runtime &rt, u32 a) { return static_cast<s16>(rt.memory().load16(a)); }
u32 byte_u(Runtime &rt, u32 a) { return rt.memory().load8(a); }
void put_byte(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put_half(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
u32 sra(u32 value, u32 amount) { return static_cast<u32>(static_cast<s32>(value) >> (amount & 31u)); }

// 0x08939828: builds a stack buffer of ((this->field_4->field_18 + 0x1E) & ~0xF) bytes and runs two
// calls over it: 0x089393B4(this, a1, buffer) then 0x089396F8(this, buffer, a2).
void func_08939828(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 count = word(rt, word(rt, self + 4u) + 0x18u);
    ctx.gpr[29] -= (count + 0x1Eu) & ~0xFu;
    const u32 buffer = frame.at(0u);
    call(rt, ctx, 0x089393B4u, {self, ctx.gpr[5], buffer});
    call(rt, ctx, 0x089396F8u, {self, buffer, second});
}

// 0x08AE753C: walks the tree rooted at this->field_1C while the child key is negative (movz picks the
// child), compares (key >> a2) with a1 and calls 0x08AE740C(node, next) on a hit; v0 is the shift-negativity
// flag, or the call's result once a hit happened.

// 0x08AE91CC: walks the same tree while the child key is non-negative, each round ORs the callee's
// 0x160 mask into this->field_C and the half at this->field_10+0x70 into the node's half at +0x5C; v0 = 0.

// The range destructor of both element sizes: per element, unless the stored word-0xC is the 0x08D75298
// sentinel, 0x08B60804(word-4, -1) decides and a non-positive answer releases the element (0x08B93554).
void destroy_range(Runtime &rt, AllegrexContext &ctx, u32 stride) {
    const u32 last = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    for (u32 p = ctx.gpr[4]; p != last; p += stride) {
        const u32 value = word(rt, p);
        const u32 element = value - 0x0Cu;
        if (element != 0x08D75298u) {
            const u32 answer = call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu});
            if (static_cast<s32>(answer) <= 0) call(rt, ctx, 0x08B93554u, {element, frame.at(0u)});
        }
    }
}

// 0x08C2B76C: uninitialised copy of 0xC-byte elements into a2: 0x08A6972C(dest, src), the word at +4, then
// 0x08A76ABC(dest+8, src+8); v0 is the final destination.
void func_08C2B76C(Runtime &rt, AllegrexContext &ctx) {
    const u32 last = ctx.gpr[5];
    u32 source = ctx.gpr[4];
    u32 dest = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    while (source != last) {
        if (dest != 0u) {
            call(rt, ctx, 0x08A6972Cu, {dest, source});
            const u32 tail = word(rt, source + 4u);
            put(rt, dest + 4u, tail);
            call(rt, ctx, 0x08A76ABCu, {dest + 8u, source + 8u});
        }
        source += 0x0Cu;
        dest += 0x0Cu;
    }
    ctx.gpr[2] = dest;
}

// 0x0880C0AC: releases the two-word block of this->field_30 (the small 0x0880C838 stub when the argument
// holds a pointer, the zeroed pair otherwise), swaps the member at +0x208 and unlocks.

// 0x08843680 / 0x08843DF4: opens a guarded local, formats the global record's member (+0x84 / +0x7C) into
// the caller's string, releases both locals and closes the guard.
void format_member(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    const u32 other = frame.at(4u);
    call(rt, ctx, 0x088435A8u, {frame.at(0u)});
    const u32 handle = word(rt, frame.at(0u));
    if (handle == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C7CCu});
    const u32 record = call(rt, ctx, 0x08843404u, {handle});
    call(rt, ctx, 0x08A85B1Cu, {other, word(rt, record + offset)});
    if (out != other) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, other)});
    call(rt, ctx, 0x08A5B9ECu, {other});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08C24358 and its siblings: allocates a 0x24-byte record, constructs it at a1, fills the vtable and the
// four words read from a2/a3, then 0x08A5D414(local, record), 0x08A7C5C8(a0, local) and releases the local.
void construct_record(Runtime &rt, AllegrexContext &ctx, u32 vtable) {
    const u32 out = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 left = ctx.gpr[6];
    const u32 right = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const u32 local = frame.at(4u);
    const u32 right_first = word(rt, right);
    const u32 left_first = word(rt, left);
    const u32 right_second = word(rt, right + 4u);
    const u32 left_second = word(rt, left + 4u);
    const u32 memory = call(rt, ctx, 0x08A5BC20u, {0x24u, 4u});
    call(rt, ctx, 0x08A80214u, {memory, argument});
    put(rt, memory, vtable);
    put(rt, memory + 0x18u, left_second);
    put(rt, memory + 0x14u, left_first);
    put(rt, memory + 0x20u, right_second);
    put(rt, memory + 0x1Cu, right_first);
    put(rt, frame.at(0u), memory);
    call(rt, ctx, 0x08A5D414u, {local, frame.at(0u)});
    call(rt, ctx, 0x08A7C5C8u, {out, local});
    call(rt, ctx, 0x08A5B9ECu, {local});
}
void func_08C2DA9C(Runtime &rt, AllegrexContext &ctx) { construct_record(rt, ctx, 0x08CD46E8u); }
void func_08C37934(Runtime &rt, AllegrexContext &ctx) { construct_record(rt, ctx, 0x08CD5720u); }

// 0x08C24FDC / 0x08C311E0: insert-move of the four-byte range [a2, this->field_4) over a1 with per-element
// `element`(dest, src), then `finish`(end, this->field_4, sp); the size shrinks by (a2 - a1) & ~3 and v0 = a1.
void insert_range(Runtime &rt, AllegrexContext &ctx, u32 element_call, u32 finish_call) {
    const u32 self = ctx.gpr[4];
    const u32 begin = ctx.gpr[5];
    const u32 first = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 count = static_cast<u32>(static_cast<s32>(word(rt, self + 4u) - first) >> 2);
    u32 source = first;
    u32 dest = begin;
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; i != count; ++i) {
            call(rt, ctx, element_call, {dest, source});
            source += 4u;
            dest += 4u;
        }
    }
    call(rt, ctx, finish_call, {dest, word(rt, self + 4u), frame.at(0u)});
    put(rt, self + 4u, word(rt, self + 4u) - ((first - begin) & ~3u));
    ctx.gpr[2] = begin;
}

// 0x08C4F268: copies 0x10-byte elements into a2, re-allocating the byte block at +0 (0x08B6461C) for the
// count at +4 and copying it byte by byte; v0 is the final destination.

// 0x08C5CC70 and its sibling: stores the flag (a2 != 0) at +4, `derived` at +0, runs `base_init` on
// (this, 0, 0), swaps the vtable to `vtable`, and when a1 answers both 0x08B35FD8 probes, rebuilds the
// stored string from the stack local (0x08B61B90 / `base_init` / 0x08B61BC8).
void init_two_words(Runtime &rt, AllegrexContext &ctx, u32 derived, u32 vtable, u32 base_init) {
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    put(rt, self + 4u, ctx.gpr[6] != 0u ? 1u : 0u);
    put(rt, self, derived);
    put(rt, self + 8u, 0u);
    call(rt, ctx, base_init, {self, 0u, 0u});
    put(rt, self, vtable);
    if (call(rt, ctx, 0x08B35FD8u, {argument, 0x08CB57E4u}) != 0u) {
        if (call(rt, ctx, 0x08B35FD8u, {argument, 0x08CB57E8u}) != 0u) {
            call(rt, ctx, 0x08B61B90u, {frame.at(0u), argument, 0u});
            call(rt, ctx, base_init, {self, word(rt, frame.at(0u)), 0u});
            call(rt, ctx, 0x08B61BC8u, {frame.at(0u)});
        }
    }
}

// 0x0880D564: drops the owned block at +0xE8/+0xEC (0x0896D6A4 first, then 0x0880C020 with the saved a1,
// then the virtual slot 0, then the lazily built global at 0x08D750F8/0x08D75100).

// 0x088EBAC8: 0x08B08754(device, 0x088EE14C), the device's virtual slot 0xD4, and when the flag at +0x521
// is set the owner's slot 0x10, three device resets, slot 0xF8, the four reset words, then a tail call to
// the device's slot 0xD8.
void func_088EBAC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 target = 0u;
    u32 argument = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B08754u, {word(rt, self + 0x538u), 0x088EE14Cu});
        call(rt, ctx, word(rt, word(rt, word(rt, self + 0x538u)) + 0xD4u), {word(rt, self + 0x538u)});
        if (byte_u(rt, self + 0x521u) != 0u) {
            call(rt, ctx, word(rt, word(rt, self) + 0x10u), {self});
            call(rt, ctx, 0x08B08544u, {word(rt, self + 0x538u), 0u, 0u});
            call(rt, ctx, 0x08B0859Cu, {word(rt, self + 0x538u), 0u, 0u});
            call(rt, ctx, 0x08B085F4u, {word(rt, self + 0x538u), 0u, 0u});
            call(rt, ctx, word(rt, word(rt, word(rt, self + 0x538u)) + 0xF8u), {word(rt, self + 0x538u), 0u, 0u});
            put(rt, self + 0x580u, 0xFFFFFFFFu);
            put(rt, self + 0x578u, 0xFFFFFFFFu);
            put(rt, self + 0x57Cu, 0xFFFFFFFFu);
            put_byte(rt, self + 0x588u, 0u);
        }
        argument = word(rt, self + 0x538u);
        target = word(rt, word(rt, argument) + 0xD8u);
    }
    tail_call(ctx, target, {argument});
}

// 0x08908F70: over the count (half at +4) of 0x10-byte entries at this->field_24, keeps the entry whose
// 0x08908DD0(entry, a1) float beats the running best (starting at 0x7F7FFFFF); v0 = best entry, v1 = the
// best float's bits, f0 = the last callee's float.
void func_08908F70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    float best = std::bit_cast<float>(0x7F7FFFFFu);
    u32 best_entry = 0u;
    const u32 count = half_u(rt, self + 4u);
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0u; static_cast<s32>(i) < static_cast<s32>(half_u(rt, self + 4u)); ++i) {
            const u32 entry = word(rt, self + 0x24u) + (i << 4);
            const GuestResult result = call_guest(rt, ctx, 0x08908DD0u, {entry, other}, {});
            ctx.gpr[2] = result.v0;
            ctx.gpr[3] = result.v1;
            ctx.fpr[0] = result.f0;
            if (result.f0 < best) {
                best = result.f0;
                best_entry = entry;
            }
        }
    }
    ctx.gpr[2] = best_entry;
    ctx.gpr[3] = std::bit_cast<u32>(best);
}

// 0x08938BEC: 0x08938DC8 fills the 0x3C-byte record at sp+0x40, which is copied over sp, its words 0x20/0x10
// land at this+4/+8; when the first one starts with 0x42445447 the base is set up (0x08938AA4 and
// 0x0893A31C(this+0x28, field_C, 3)) and this+8 is returned, otherwise -1.

// 0x08978C74: destructor: swaps in the 0x08CBB740 vtable, releases the four members at +0x1A8..+0x19C, the
// two 0x08BEDDC4 sub-objects, the 0x74 block (0x08A5BC54 with (end-start)&~3), then the three sub-objects and
// the base, and tail calls 0x08A5BC54(this, 0x210, 4).

// 0x089C677C: under the 0x08CF4E98 guard, scans the list at this+0x54 while it is not the this+0x4C
// sentinel: the node's +0x14 object decides through 0x089F0B0C(object, *a1); 0x08B5F100(node) advances.
// v0 = 1 when found, 0 otherwise.

} // namespace
} // namespace new_batch_main_913
} // namespace gt::game

GT_DECOMP(0x08939828u, gt::game::new_batch_main_913::func_08939828, gt::ReturnKind::Word);
GT_DECOMP(0x08C2B76Cu, gt::game::new_batch_main_913::func_08C2B76C, gt::ReturnKind::Word);
GT_DECOMP(0x08C2DA9Cu, gt::game::new_batch_main_913::func_08C2DA9C, gt::ReturnKind::Word);
GT_DECOMP(0x08C37934u, gt::game::new_batch_main_913::func_08C37934, gt::ReturnKind::Word);
GT_DECOMP(0x088EBAC8u, gt::game::new_batch_main_913::func_088EBAC8, gt::ReturnKind::Word);
GT_DECOMP(0x08908F70u, gt::game::new_batch_main_913::func_08908F70, gt::ReturnKind::DoubleWord);
