// Main-session batch 694: drafts written by hand from `tools.disasm` (the gate verifies them later). No name has
// evidence, so they keep the recompiler's func_XXXXXXXX names. Every exit path leaves v0 as the asm does, and every
// argument register a callee reads is passed explicitly, since a guest call does not keep the caller's a1-a3.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_694 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose v1 (and f0) the original also reads afterwards.
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The callee-saved registers the original's prologue stores; restored on every exit.
struct SavedRegisters {
    AllegrexContext &ctx;
    unsigned regs[9]{};
    u32 saved[9]{};
    unsigned count = 0u;
    SavedRegisters(AllegrexContext &c, std::initializer_list<unsigned> which) : ctx(c) {
        for (const unsigned reg : which) {
            regs[count] = reg;
            saved[count] = c.gpr[reg];
            ++count;
        }
    }
    ~SavedRegisters() {
        for (unsigned i = 0; i < count; ++i) ctx.gpr[regs[i]] = saved[i];
    }
};
struct SavedFloats {
    AllegrexContext &ctx;
    unsigned regs[8]{};
    float saved[8]{};
    unsigned count = 0u;
    SavedFloats(AllegrexContext &c, std::initializer_list<unsigned> which) : ctx(c) {
        for (const unsigned reg : which) {
            regs[count] = reg;
            saved[count] = c.fpr[reg];
            ++count;
        }
    }
    ~SavedFloats() {
        for (unsigned i = 0; i < count; ++i) ctx.fpr[regs[i]] = saved[i];
    }
};
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
// The compiler's word-at-a-time struct copies (`bytes` a multiple of 4).
void copy_words(Runtime &rt, u32 dst, u32 src, u32 bytes) {
    for (u32 i = 0; i < bytes; i += 4u) put(rt, dst + i, word(rt, src + i));
}
// Arithmetic shift right, as `sra`.
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }
// `mult` + `mflo`: the low 32 bits of the signed product.
u32 mult_low(s32 a, s32 b) { return static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)); }
// `div` truncates toward zero; the original traps on a zero divisor, which its callers never pass.
s32 signed_quotient(s32 value, s32 divisor) { return divisor == 0 ? 0 : value / divisor; }
// `ll`/`addiu -1`/`sc` on a reference count: the value it had before the decrement.
u32 decrement_refcount(Runtime &rt, u32 address) {
    const u32 value = word(rt, address);
    put(rt, address, value - 1u);
    return value;
}

// ---- 0x08B376B4: variadic forwarder. The register arguments a1-a3 and t0-t3 are stored at sp+0x24, the
// argument-list pointer (sp+0x24 itself) at sp+0, and 0x08B3A710 runs with a0 and those eight values. ----
void func_08B376B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x24u), ctx.gpr[5]);
    put(rt, frame.at(0x28u), ctx.gpr[6]);
    put(rt, frame.at(0x2Cu), ctx.gpr[7]);
    put(rt, frame.at(0x30u), ctx.gpr[8]);
    put(rt, frame.at(0x34u), ctx.gpr[9]);
    put(rt, frame.at(0x38u), ctx.gpr[10]);
    put(rt, frame.at(0x3Cu), ctx.gpr[11]);
    put(rt, frame.at(0u), frame.at(0x24u));
    call(rt, ctx, 0x08B3A710u,
         {ctx.gpr[4], frame.at(0x24u), ctx.gpr[6], ctx.gpr[7], ctx.gpr[8], ctx.gpr[9], ctx.gpr[10], ctx.gpr[11]});
}

// ---- 0x088F1F84: constructor. Stores the vtable at +0, initializes the base at +4 (the call takes self+4 in its
// delay slot), clears +0x2C, installs the same sub-vtable at +0x30 and +0x438 (each with a zero word at +0x404 of
// the sub-object), writes the magic 0x12345678 at +0x840, initializes +0x844, then the fields +0x9B8, +0x9BC,
// +0x9C4, +0x9C8 and +0x9CC. v0 = -1. ----

// ---- 0x08C54DE4: a0 = object, a1 = selector, a2 = fallback. The table at +0x7C (absent: 0x08B5A9FC, no return)
// holds a signed byte at +0x11D + (selector & 0xFF), which answers when it is not zero. Otherwise its virtual at
// vtable+0x20 runs with (table, selector, fallback), the answer is stored there unless it equals the fallback, and
// the sign-extended answer is v0. ----

// ---- 0x08936C84: constructor. vtable at +0, two 0x54-byte members initialized at +0x1F4 and +0x2D0, -1 at +8,
// zero at +4, two zero-filled arrays of 0x2C words at +0x8C and +0x13C, +0x1EC / +0x1F0 cleared, and the 8-byte
// default block at 0x08CA21E4 copied to +0xC. v0 = self + 0xC. ----

// ---- 0x08C74068: a0 = holder, a1 = offset, a2 = a limit, a3 = second holder, t0 = offset, t1 = a limit. The word
// 0x08CB5830 is passed to 0x08B5AEDC (no return) when either served length (at -0xC of the pointed-to block) is
// below its offset. Both served lengths then take the smaller of (limit, length - offset); the larger of those two
// is the compare length. v0 = 0x08B36170(source, destination, larger), or the difference of the two smaller values
// when it answered 0. ----

// ---- 0x08AD9C18: a0 = format (0..17), a1 = width, a3 = a third value, t1 = a size. A negative size comes back
// unchanged; otherwise the size is divided by the format's unit. The 18-word table at 0x08C90A90 gives the unit:
// formats 3, 5 and 6 scale the quotient (28, 6 and 3*512 bytes per unit), 16 and 17 use four bytes per unit, and
// every other format (and anything past the table) two. ----
void func_08AD9C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = ctx.gpr[4];
    const s32 width = static_cast<s32>(ctx.gpr[5]);
    const s32 third = static_cast<s32>(ctx.gpr[7]);
    const s32 size = static_cast<s32>(ctx.gpr[9]);
    if (size < 0) {
        ctx.gpr[2] = static_cast<u32>(size);
        return;
    }
    if (format < 0x12u) {
        switch (format) {
        case 3u:
            ctx.gpr[2] = static_cast<u32>(signed_quotient(size, width << 4)) * 28u;
            return;
        case 5u:
            ctx.gpr[2] = static_cast<u32>(signed_quotient(size, width << 2)) * 6u;
            return;
        case 6u:
            ctx.gpr[2] = (static_cast<u32>(signed_quotient(size, third)) * 3u) << 9;
            return;
        case 16u:
        case 17u:
            ctx.gpr[2] = static_cast<u32>(signed_quotient(size, width << 2));
            return;
        default:
            break;
        }
    }
    ctx.gpr[2] = static_cast<u32>(signed_quotient(size, width << 1));
}

// ---- 0x08BAC46C: a0 = a holder (its +4 word is the end of a run of 0x20-byte records), a1 = destination, a2 = the
// source record. Copies ((end - a2) >> 5) records of 0x20 bytes (seven words and one byte) from a2 to a1, then
// 0x08BAC45C(a1 advanced past the copies, word(a0+4), sp) runs with an unset third pointer at sp. The end shrinks
// by (a2 - a1) rounded down to 0x20. v0 = a1. ----

// ---- 0x08C78868: a0 = self. -1 unless self+0x2C has bit 3 set and the monitor at self+0x24 (0x08B61534) answers
// non-zero. The delta is word(self+0xC) - word(self+8). The object at self+0x90 (null: 0x08B5A9FC, no return) runs
// its virtual vtable+0x14; a negative answer returns the delta. Then 0x08B61A08(self+0x24) is divided by the
// object's virtual vtable+0x20 (the object is reloaded first, as the asm does) and delta + quotient is v0. ----
void func_08C78868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx, {16u, 17u, 18u});
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[17] = self;
    if ((word(rt, self + 0x2Cu) & 8u) == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    ctx.gpr[18] = 0xFFFFFFFFu;
    const u32 monitor = self + 0x24u;
    if (call(rt, ctx, 0x08B61534u, {monitor}) == 0u) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    const u32 delta = word(rt, self + 0xCu) - word(rt, self + 0x8u);
    ctx.gpr[18] = delta;
    const u32 object = word(rt, self + 0x90u);
    if (object == 0u) {
        (void)call(rt, ctx, 0x08B5A9FCu, {0u});
        return;
    }
    if (static_cast<s32>(call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object})) < 0) {
        ctx.gpr[2] = delta;
        return;
    }
    const u32 amount = call(rt, ctx, 0x08B61A08u, {monitor});
    const u32 target = word(rt, self + 0x90u);
    const u32 divisor = call_indirect(rt, ctx, word(rt, word(rt, target) + 0x20u), {target});
    ctx.gpr[2] = delta + static_cast<u32>(signed_quotient(static_cast<s32>(amount), static_cast<s32>(divisor)));
}

// ---- 0x08C581D0: a0 = self, a1 = an output word. 0x08C55FDC fills the scratch at sp+0 (a1 = self, a2 = 0); when
// its first byte is set, the base sub-object (self + word(word(self) - 0xC)) must have a handler at +0x84 (else
// 0x08B5A9FC, no return). The handler's virtual vtable+0xC runs with (handler, sp+0x1C, sp+0x14, base, sp+4, sp+8)
// after sp+0x1C = base+0x78, sp+0x18 = sp+0x20 = -1 and sp+0x14 = 0; its v0/v1 land at sp+0xC/sp+0x10 and
// sp+0x30/sp+0x34. When the flags at sp+4 have bit 4 set they are or-ed with 4 and *a1 is left alone; otherwise
// *a1 = word(sp+8). Nonzero flags also reach 0x08C54CFC(base, word(base+0x14) | flags). v0 = self. ----

// ---- 0x088CF168: a0 = self, a1 = an object whose vtable +0x8C answers a count (<= 0: v0 = 1). Over that many
// indices the five virtuals +0x9C, +0x90, +0x94 and +0x98 run with (object, index), and the non-zero answers are
// counted one per virtual. With no +0x9C answer v0 = 1; else the virtual +0x88 runs and a positive answer gives 2,
// as does either count equal to the number of indices. Otherwise (the +0x8C count not equal to the +0x98 count,
// whose path keeps the +0x88 answer) v0 = 2 when the float at self+0x28 is <= the one at self+0x140, else 0. ----

// ---- 0x0897837C: a1 = a descriptor, a2 = how many of the four elements the array at a3 offers (signed), a3 = the
// array. The elements 0..min(a2, 4)-1 are read in order: each is a pointer whose virtual vtable+0x54 answers a float
// (1.0 when the element is not requested, and a null element is the no-return 0x08A5BB7C path); element 0 also runs
// its virtual vtable+0x3C first, and that answer is the handler call's a1. 0x08978000 builds the handler at sp from
// the descriptor (a1), and its virtual vtable+0x138 runs with f12 = the first float, f13 / f14 the next two. The
// handler is destroyed by 0x08A5B9EC last, whose answer is v0. ----
float element_float(Runtime &rt, AllegrexContext &ctx, u32 element, u32 slot, float otherwise) {
    if (element == 0u) {
        (void)call(rt, ctx, 0x08A5BB7Cu, {0x08CA2F84u});
        return otherwise;
    }
    call_indirect(rt, ctx, word(rt, word(rt, element) + slot), {element});
    return ctx.fpr[0];
}

// ---- 0x08B01B2C: a0 = container (words +0x60 begin, +0x64 end, +0x68 capacity, table at +0x74, selector half at
// +0x6C), a1-a3, t0, t1 describe the 0x54-byte element built at sp+0x50. With selector -1 the element is appended
// (growing through 0x08C47924 at capacity). Otherwise the element is written over element `selector` of the table at
// +0x74 (the first two words of that table and a second table base go into the scratch at sp+0, whose other words
// come from the caller's stack) and 0x08C46CB0 fills sp+0xB0. v0 = the element's address. ----

// ---- 0x08C47C08: a0 = container (begin/end/capacity at +0/+4/+8), a1 = position, a2 = an 8-byte value. Inserts
// the value when there is room: the last element is copied up to the new end, the elements from position to the old
// last element shift one slot up, and the value lands at position. At capacity the buffer grows through 0x08B35DA0
// (twice the element count; 0x08B5ADDC raises past 0x1FFFFFFF elements), 0x08C47104 / 0x08C470F4 rebuild it and
// 0x08B35254 releases the old one. v0 = the value's first word when it was inserted, else the new capacity. ----

// ---- 0x0887F184: a0 = self, a1 = a string. 0x08AC26D4 builds the temporary at sp+0x14, then the four-character
// signature (0x08AC2690) picks the branch. 0x52455346 ("RESF"): a word read into sp+0x10, the temporary at sp+0x14
// replaced by the second token, and 0x08B7B8C4 decides between the 0x08CA03A8 path (a third token into sp+8,
// 0x0887EC04(word(self+0x74), value), then 0x0887EE40(self, word(sp+0x14), two bytes of self+0x74)), the 0x08CA03AC
// path (0x0886C798(sp+0x18, word(self+0x1C), word(sp+0x14)), one token into sp+4, 0x0887EE68, and the release of the
// block at sp+0x18 when it is not 0x08D75298 and its count is not positive) and a last tag probe with 0x08CA03B0.
// v0 = the final 0x08AC26DC call's result. ----

// ---- 0x08B98D98: destructor. vtable 0x08CBFBC8, then the handler at +8 is released through 0x08AF75A0 (a1 = what
// it was), then vtable 0x08CC2F78. Each of the members at +0x28, +0x20, +0x14 and +0x0C: its counter at +4 is
// decremented, and when it was 1 its virtual vtable+8 runs, then its counter at +8, and when that was 1 its virtual
// vtable+0xC runs. 0x08B64654(self) finishes as a tail call. ----

// ---- 0x08C3C898: a0 = container of 0x0C-byte elements (begin/end/capacity at +0/+4/+8), a1 = position, a2 = the
// element to insert. With room, the last element is copied up to the new end, the tail shifts one element right and
// three words of the value land at position. At capacity, twice the element count is allocated through 0x08B35DA0
// (0x08B5ADDC raises at 0x15555555 elements), 0x08C3C800 rebuilds both parts, 0x08C3C7F0 destroys the old contents
// and 0x08B35254 releases the old buffer. v0 = the value's first word when inserted, else the new capacity. ----

// ---- 0x08C454D0: the static initialization chain. Each stage runs 0x08B6441C on its guard byte when that byte is
// zero and the answer is non-zero; the 0x08D774FC.. objects then get their vtable at +8, a link at +4 and a zero at
// +0 before 0x08B64494 marks the guard. The stages are F78, F98, FA8 (which also stores 0x08D772B8), FC8, FA0,
// F90 and F70, and each stage's link store and unlock run even when its object already existed. v0 = 0x08D77300. ----
bool guard_ready(Runtime &rt, AllegrexContext &ctx, u32 guard) {
    if (rt.memory().load8(guard) != 0u) return false;
    return call(rt, ctx, 0x08B6441Cu, {guard}) != 0u;
}
void create_guarded(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 object, u32 vtable, u32 link) {
    if (!guard_ready(rt, ctx, guard)) return;
    put(rt, object + 0x8u, vtable);
    put(rt, object + 0x4u, link);
    put(rt, object, 0u);
    call(rt, ctx, 0x08B64494u, {guard});
}

} // namespace
} // namespace new_batch_main_694
} // namespace gt::game

#define NEW694(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_694::name, gt::ReturnKind::kind)
NEW694(0x08B376B4u, func_08B376B4, Word);
NEW694(0x08AD9C18u, func_08AD9C18, Word);
NEW694(0x08C78868u, func_08C78868, Word);
