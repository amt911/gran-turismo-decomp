// New batch (main session 972): the second pass over functions whose earlier drafts did not verify. Written as structured
// C from `tools.disasm`, starting from the batch-21 drafts (commit bea0d1f) and the batch-554 rework where it already
// differed: every body keeps the original's order (a delay slot runs before its branch or call), v0 as the asm leaves it
// on every exit path, every register the callee reads, and the callee-saved registers restored.
// 088B4178's mask copy is min(existing, size) (`movz a2, v0, v1` with v1 = existing < size, 0x088B4274).
// 08AE22E8's second helper gets a0 as 08ADE268 left it (the array advanced by its count).
// Synthetic input shapes: /home/andres/repos/gt-ops/shapes/shapes_main972.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_972 {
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

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// The callee-saved general registers: the originals save and restore them, the bodies set them because callees may read
// them (the harness compares them at return).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[10];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[28];
        saved[9] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[28] = saved[8];
        ctx.gpr[30] = saved[9];
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;
};

// $f20 is callee-saved too, and the basis builder keeps 1.0f in it across its calls.
struct SavedFloat20 {
    AllegrexContext &ctx;
    float saved;
    explicit SavedFloat20(AllegrexContext &c) : ctx(c), saved(c.fpr[20]) {}
    ~SavedFloat20() { ctx.fpr[20] = saved; }
    SavedFloat20(const SavedFloat20 &) = delete;
    SavedFloat20 &operator=(const SavedFloat20 &) = delete;
};

// A stack pointer the body lowers itself (`subu sp, sp, v0`, an alloca the prologue's size does not cover).
struct ScopedStackPointer {
    AllegrexContext &ctx;
    u32 saved;
    explicit ScopedStackPointer(AllegrexContext &c) : ctx(c), saved(c.gpr[29]) {}
    ~ScopedStackPointer() { ctx.gpr[29] = saved; }
    ScopedStackPointer(const ScopedStackPointer &) = delete;
    ScopedStackPointer &operator=(const ScopedStackPointer &) = delete;
};

// --- 08BC1CB4: a container teardown that searches a list for the entry whose key matches the one in *a1, unlinks it,
// releases the sub-list it owns, then releases the container itself.

// --- 0883F508: reserves `count` entries (a non-positive count is measured first), fills two alloca arrays through
// --- 0889B0B0: builds an orthonormal basis: the first axis is (a2 - a1) normalized into this[0..2], the second is
// --- 08AE22E8: clamps two range bounds to +/-0x1000 for sound category `index` (< 0x20), stores them when they changed,
// then walks the category's active objects and notifies each one (0x08ADDF88). v0 is the asm's: 0 for a rejected index,
// the notification call's result, the stored high word when nothing changed, or the category/helper results.

// --- 088B4178: copies a guest text stream into this's buffer (up to this->length bytes, counting only non-negative
// characters in this->count at +0x10), then moves the collected bit mask into the member at +8 when its bit length
// differs, copying the smaller of the two runs (`movz a2, v0, v1` with v1 = existing < size).

// --- 0898310C / 0898325C: a destructor: stores two vtable words, releases the members at 0x1F8, 0x1F4 and the object at
// (a3 - a1) kept at the frame, the third is their cross product into this[0x20..0x28] (0x088996D8) normalized, then
// this[0x10..0x18] = cross(third, first); the translation is a1 and w = 1.0f.
void func_0889B0B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 origin = ctx.gpr[5];
    const u32 first_axis = ctx.gpr[6];
    const u32 second_axis = ctx.gpr[7];
    SavedRegisters saved(ctx);
    SavedFloat20 saved_float(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 third = self + 0x20u;
    ctx.gpr[18] = third;
    ctx.gpr[17] = origin;
    ctx.gpr[16] = self;
    const float one = 1.0f;
    ctx.fpr[20] = one;
    const float ox = float_at(rt, origin);
    const float oy = float_at(rt, origin + 4u);
    const float oz = float_at(rt, origin + 8u);
    const float ax = float_at(rt, first_axis) - ox;
    const float ay = float_at(rt, first_axis + 4u) - oy;
    const float az = float_at(rt, first_axis + 8u) - oz;
    const float bx = float_at(rt, second_axis) - ox;
    const float by = float_at(rt, second_axis + 4u) - oy;
    const float bz = float_at(rt, second_axis + 8u) - oz;
    put_float(rt, frame.at(0u), bx);
    put_float(rt, frame.at(4u), by);
    put_float(rt, frame.at(8u), bz);
    const float scale = one / std::sqrt(psp_mul(ax, ax) + psp_mul(ay, ay) + psp_mul(az, az));
    put_float(rt, self, psp_mul(ax, scale));
    put_float(rt, self + 4u, psp_mul(ay, scale));
    put_float(rt, self + 8u, psp_mul(az, scale));
    call(rt, ctx, 0x088996D8u, {third, self, frame.at(0u)});
    const float tx = float_at(rt, third);
    const float ty = float_at(rt, third + 4u);
    const float tz = float_at(rt, third + 8u);
    const float tscale = one / std::sqrt(psp_mul(tx, tx) + psp_mul(ty, ty) + psp_mul(tz, tz));
    put_float(rt, third, psp_mul(tx, tscale));
    put_float(rt, third + 4u, psp_mul(ty, tscale));
    put_float(rt, third + 8u, psp_mul(tz, tscale));
    call(rt, ctx, 0x088996D8u, {self + 0x10u, third, self});
    put(rt, self + 0xCu, 0u);
    put(rt, self + 0x1Cu, 0u);
    put(rt, self + 0x2Cu, 0u);
    put_float(rt, self + 0x30u, float_at(rt, origin));
    put_float(rt, self + 0x34u, float_at(rt, origin + 4u));
    put_float(rt, self + 0x38u, float_at(rt, origin + 8u));
    put_float(rt, self + 0x3Cu, one);
}

// 0x1E4, frees the blocks behind 0x1E0, 0x1D4, 0x1BC and 0x120 (each a reference-counted block with a 0xC-byte header,
// released through 0x08B60804 / 0x08B8542C unless it is the shared empty block), then destroys the sub-objects at 0xF0
// and `this`. The two bodies are byte-identical.
void destroy_with_members(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    SavedRegisters saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    ctx.gpr[17] = self;
    const u32 empty = 0x08D74FD0u;
    ctx.gpr[19] = empty;
    put(rt, self, 0x08CCCAB8u);
    put(rt, self + 0x38u, 0x08CCCCF4u);
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1F8u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x1F4u});
    call(rt, ctx, 0x08BEEE28u, {self + 0x1E4u});
    u32 block = word(rt, self + 0x1E0u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(3u)});
        }
    }
    put(rt, self + 0xF0u, 0x08CCE158u);
    ctx.gpr[18] = self + 0xF0u;
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1D4u), word(rt, self + 0x1D8u), frame.at(2u)});
    u32 count = word(rt, self + 0x1DCu) - word(rt, self + 0x1D4u);
    if (word(rt, self + 0x1D4u) != 0u) {
        call(rt, ctx, 0x08A5BC54u, {word(rt, self + 0x1D4u), (count >> 2u) << 2u, 4u});
    }
    call(rt, ctx, 0x08BEEA84u, {word(rt, self + 0x1BCu), word(rt, self + 0x1C0u), frame.at(1u)});
    count = word(rt, self + 0x1C4u) - word(rt, self + 0x1BCu);
    if (word(rt, self + 0x1BCu) != 0u) {
        call(rt, ctx, 0x08A5BC54u, {word(rt, self + 0x1BCu), (count >> 2u) << 2u, 4u});
    }
    block = word(rt, self + 0x120u);
    if (block - 0xCu != empty) {
        if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {block - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {block - 0xCu, frame.at(0u)});
        }
    }
    call(rt, ctx, 0x0897D548u, {self + 0xF0u});
    call(rt, ctx, 0x0896BC0Cu, {self});
}

void func_0898325C(Runtime &rt, AllegrexContext &ctx) { destroy_with_members(rt, ctx); }

// --- 08B20330: initializes a state block: -1 at +0 and zeros at +4..+0xC, two 0x100-byte tables copied in at +0x10
// --- 08B3265C: starts a subsystem: asks 0x08B321C8 whether it is available, opens 0x08D69110, then copies this's 9-byte
// descriptor at +0xC into a local (its first word goes to 0x08B2E0B0), allocates a 0x2C00-byte pool (0x08C7AF18) and
// registers this with 0x08C7AED0. Returns 1 on success, 0 otherwise.

// --- 08B57968: a graphics-library command dispatcher on (a1 - 6) with five cases; each forwards to a library helper and
// --- 08BBEA18: walks the intrusive list starting at this and releases every node that is not marked busy and whose
// holder is empty: destroys its sub-list (0x08BBD1B8 + the virtual at +4), drops the reference at +0x10 (atomic
// decrement, virtual at +0xC at zero) and frees the block at +8 (0x08B60804 / 0x08B93554), then frees the node itself.

// --- 0880B184: fills a text table: four words at +0xC..+0x18, three entries built from the strings at 0x08C98400,
// 0x08C98408 and 0x08C98410 through 0x08A69B3C/0x08969160/0x08A7BFD0, each released afterwards, then the ready byte.
// The first holder also takes the caller's a2 (the asm copies it to a1); the three literals use the frame's +8, +4 and
// +0 slots, and the second and third entries are built on the first entry's object.

// --- 0896275C: releases the two reference-counted members at +0 and +8 (each with the sub-object at +0x6C / +0x40 and a
// pair of counters at +4 / +8 whose last release runs the virtual at +8 / +0xC); the last release is a tail call.

// --- 08ADD8D8: looks `name` (a1) up in the table behind a0 (guarding a negative a0 and an empty a1), optionally
// --- 08B666E8: resolves a 64-bit key (a0, a1) through 0x08B67E04 and the global at 0x08C96698; on the slow path it fills
// --- 08B78850: copies a0 into a0 (a0 = destination, a1 = block size, a2 = count, a3 = source cursor) block by block,
// --- 08B93734: registers this object's type once: builds the two shared descriptors at 0x08D750F0 and 0x08D75060 when
} // namespace
} // namespace new_batch_main_972
} // namespace gt::game

#define NEW972(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_972::name, gt::ReturnKind::kind)
NEW972(0x0889B0B0u, func_0889B0B0, Word);
NEW972(0x0898325Cu, func_0898325C, Void);
