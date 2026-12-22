// shape_batch_59: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_59 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Empty function: returns at once.
void func_08B6474C(Runtime &, AllegrexContext &) {}

// Empty function: returns at once.
void func_08B64F84(Runtime &, AllegrexContext &) {}

// Getter: returns the word at +0x4CC of a0.
void func_08B729BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x4CCu);
}

// Getter: returns the word at +0x14 of a0.
void func_08C5465C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x14u);
}

// Tail call to 0x08C561C8 with the same arguments.
void func_08C564A0(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C561C8u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Tail call to 0x08C564B0 with the same arguments.
void func_08C565E4(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C564B0u, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Tail call to 0x08C75EFC with the same arguments.
void func_08C75FF0(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08C75EFCu, {ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
}

// Returns 1 when the word at +0x14 of a0 is zero, else 0.
void func_08C54BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    ctx.gpr[2] = word(rt, self + 0x14u) < 1u ? 1u : 0u;
}

// Virtual call through the object's first word: calls slot +8 of *(*a0) with a0.
void func_08C5A9DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 vtable = word(rt, self);
    const u32 fn = word(rt, vtable + 0x8u);
    gt::tail_call(ctx, fn, {self});
}

// Copies the two floats at address 0 into a0[0] and a0[4]; returns a0.
void func_08BE90C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put_float(rt, self + 0x0u, float_at(rt, 0x0u));
    ctx.gpr[2] = self;
    put_float(rt, self + 0x4u, float_at(rt, 0x4u));
}

// Sets the vtable at +0 to 0x08CDB9E0 and the word at +4 to (a1 != 0); returns nothing.
void func_08C5D1E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[6] != 0u ? 1u : 0u;
    put(rt, self + 0x0u, 0x08CDB9E0u);
    put(rt, self + 0x4u, flag);
}

// Sets the vtable at +0 to 0x08D77498 + 0xC; returns a0.
void func_08C614CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x0u, 0x08D774A4u);
    ctx.gpr[2] = self;
}

// Copies the pair {word, word+4} from a1 into the object at a0 + word(a1[0] - 0xC); returns nothing.
void func_08C70988(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 first = word(rt, src + 0x0u);
    const u32 second = word(rt, src + 0x4u);
    const u32 offset = word(rt, first - 0xCu);
    put(rt, self + 0x0u, first);
    put(rt, self + offset, second);
}

// Like func_08C70988: copies the pair from a1, zeroes +4 of a0 and stores the second word at a0 + offset.
void func_08C55D18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 src = ctx.gpr[5];
    const u32 first = word(rt, src + 0x0u);
    const u32 second = word(rt, src + 0x4u);
    const u32 offset = word(rt, first - 0xCu);
    put(rt, self + 0x0u, first);
    put(rt, self + 0x4u, 0u);
    put(rt, self + offset, second);
}

// Calls the virtual slot +0 of *(word at +0xC) when that word is non-null; v0 is the call's answer.
void func_08C3C850(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 object = word(rt, self + 0xCu);
    if (object != 0u) {
        const u32 vtable = word(rt, object);
        const u32 fn = word(rt, vtable);
        gt::tail_call(ctx, fn, {object});
    }
}

// Lock/unlock pair around a flag byte: 0x08B34888(a0), byte +0x2D = 1, 0x08B34CA0(a0), then tail call 0x08B34B24(a0).
void func_08B1A130(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    call(rt, ctx, 0x08B34888u, {self});
    rt.memory().store8(self + 0x2Du, 1u);
    call(rt, ctx, 0x08B34CA0u, {self});
    gt::tail_call(ctx, 0x08B34B24u, {self});
}

// Sets the vtable at +0 to 0x08CDBAD8, the word at +4 to (a1 != 0), and zeroes a series of fields.
void func_08C5DA78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self + 0x4u, flag);
    put(rt, self + 0x0u, 0x08CDBAD8u);
    rt.memory().store8(self + 0x64u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    rt.memory().store8(self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    rt.memory().store8(self + 0x24u, 0u);
    rt.memory().store8(self + 0x25u, 0u);
}

// Sets the vtable at +0 to 0x08CDBAB8, the word at +4 to (a1 != 0), and zeroes the rest of the object.
void func_08C5D6A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] != 0u ? 1u : 0u;
    put(rt, self + 0x4u, flag);
    put(rt, self + 0x0u, 0x08CDBAB8u);
    rt.memory().store8(self + 0x43u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    rt.memory().store8(self + 0x10u, 0u);
    rt.memory().store8(self + 0x11u, 0u);
    rt.memory().store8(self + 0x12u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x28u, 0u);
    put(rt, self + 0x2Cu, 0u);
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
}


// Constructor: stores vtable 0x08CDBDF0, zeroes +4..+0x18, calls 0x08B5E0EC on a0 + 0x1C, then sets vtable 0x08CDBD28,
// the word at +0x24 to -1 and the word at +0x20 to a1.
void func_08C6FD74(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    put(rt, self + 0x0u, 0x08CDBDF0u);
    put(rt, self + 0x4u, 0u);
    put(rt, self + 0x8u, 0u);
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    call(rt, ctx, 0x08B5E0ECu, {self + 0x1Cu});
    put(rt, self + 0x24u, 0xFFFFFFFFu);
    put(rt, self + 0x0u, 0x08CDBD28u);
    put(rt, self + 0x20u, arg);
}

// Constructor: vtable 0x08CDC170, +4 = (t0 != 0), then a byte flag and two zeroed buffers (256 bytes each).
void func_08B650AC(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 arg1 = ctx.gpr[6];
    const u32 arg3 = ctx.gpr[7] & 0xFFu;
    const u32 flag = ctx.gpr[8] != 0u ? 1u : 0u;
    put(rt, self + 0x0u, 0x08CDC170u);
    put(rt, self + 0x4u, flag);
    if (arg1 == 0u) {
        rt.memory().store8(self + 0xCu, 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x14u, 0u);
        const u32 value = call(rt, ctx, 0x08B64CC0u);
        put(rt, self + 0x18u, value);
    } else {
        rt.memory().store8(self + 0xCu, arg3 != 0u ? 1u : 0u);
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0x14u, 0u);
        put(rt, self + 0x18u, arg1);
    }
    call(rt, ctx, 0x08B36018u, {self + 0x1Du, 0u, 0x100u});
    rt.memory().store8(self + 0x1Cu, 0u);
    call(rt, ctx, 0x08B36018u, {self + 0x11Du, 0u, 0x100u});
    rt.memory().store8(self + 0x21Du, 0u);
}

// Reads one character from the stream's buffer; a -1 end marker sets the stream's state bits 1|2 and returns the
// stream, otherwise returns the character in *a1 (a1 = a0 when that path is taken).
void func_08C564B0(Runtime &rt, AllegrexContext &ctx) {
    const GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    call(rt, ctx, 0x08C55FDCu, {frame.at(0u), self, 0u});
    if (rt.memory().load8(frame.at(0u)) == 0u) {
        ctx.gpr[2] = self;
        return;
    }
    const u32 vtable = word(rt, self);
    const u32 base = self + word(rt, vtable - 0xCu);
    const u32 buffer = word(rt, base + 0x78u);
    const u32 position = word(rt, buffer + 0x8u);
    const u32 limit = word(rt, buffer + 0xCu);
    u32 ch;
    if (position < limit) {
        ch = rt.memory().load8(position);
        put(rt, buffer + 0x8u, position + 1u);
    } else {
        const u32 fn = word(rt, word(rt, buffer) + 0x28u);
        ch = call(rt, ctx, fn, {buffer});
    }
    if (ch != 0xFFFFFFFFu) {
        rt.memory().store8(out + 0x0u, ch);
        ctx.gpr[2] = self;
        return;
    }
    const u32 vtable2 = word(rt, self);
    const u32 base2 = self + word(rt, vtable2 - 0xCu);
    call(rt, ctx, 0x08C54CFCu, {base2, word(rt, base2 + 0x14u) | 0x6u});
    ctx.gpr[2] = self;
}


} // namespace shape_batch_59
} // namespace gt::game

#define SHAPE59(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_59::name, gt::ReturnKind::kind)
SHAPE59(0x08B6474Cu, func_08B6474C, Void);
SHAPE59(0x08B64F84u, func_08B64F84, Void);
SHAPE59(0x08B729BCu, func_08B729BC, Word);
SHAPE59(0x08C5465Cu, func_08C5465C, Word);
SHAPE59(0x08C564A0u, func_08C564A0, Void);
SHAPE59(0x08C565E4u, func_08C565E4, Void);
SHAPE59(0x08C75FF0u, func_08C75FF0, Void);
SHAPE59(0x08C54BECu, func_08C54BEC, Word);
SHAPE59(0x08C5A9DCu, func_08C5A9DC, Void);
SHAPE59(0x08BE90C0u, func_08BE90C0, Word);
SHAPE59(0x08C5D1E8u, func_08C5D1E8, Void);
SHAPE59(0x08C614CCu, func_08C614CC, Word);
SHAPE59(0x08C70988u, func_08C70988, Void);
SHAPE59(0x08C55D18u, func_08C55D18, Void);
SHAPE59(0x08C3C850u, func_08C3C850, Void);
SHAPE59(0x08B1A130u, func_08B1A130, Void);
SHAPE59(0x08C5DA78u, func_08C5DA78, Void);
SHAPE59(0x08C5D6A8u, func_08C5D6A8, Void);
SHAPE59(0x08C6FD74u, func_08C6FD74, Void);
SHAPE59(0x08B650ACu, func_08B650AC, Void);
SHAPE59(0x08C564B0u, func_08C564B0, Word);
