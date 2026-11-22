// ---- from main-session batch 466 (draft cdf64585a24e4b5731a9f2fe0cbb6524dc3bba9b) ----
// New batch, main session 466: two functions drafted by hand from `tools.disasm` as structured C (no emitter bodies),
// re-drafted from the drafts the gate had rejected. Not verified by the differential gate yet (draft-only pass;
// Claude runs the gate).
//
//  0x0881FEF4  walks the scene behind an object and fills an output block: a 16-byte value through the object's
//              vtable, a 0x3C-byte parse, two lookups through the block's +4 / +8 words, then per element an
//              identifier pair and a float into 0x0881FB28; every smart pointer on the frame is released at the end.
//              The mode test is `slti a1, a1, 5; bnez`: below 5 the function returns before touching its block. The
//              previous draft had that test inverted, ran the body for a negative mode and dereferenced the block —
//              the fault ("Guest memory access outside PSP RAM at 0x00000005") the gate reported.
//  0x0894FE10  the two normalised per-car ratios and the 0..2 gain of one car, into four output pointers.
//              The first gain curve (the record at table +0x10 / +0xC / +0x14) is taken when `ratio * limit <= 0`,
//              not when it is positive: the previous draft had the two curve blocks swapped, so it stored the wrong
//              curve's value at car+0x564 — the RAM mismatch ("original 9E, decompiled 00") the gate reported.
//
// Not written: 0x08C67F3C (with its twin 0x08C66844, 306 instructions each), which three drafting passes have now left
// recompiled. It is libstdc++'s formatted-output path: four data-dependent stack buffers (`subu sp, sp, v0`, whose
// sizes come from the precision argument, a length 0x08B64C80 answers and the field width), a sink object at [a2+0x6C]
// whose state byte +0x1C (0, 1, 2) drives the entry branches, virtual calls through the objects at [a1] and [a2], and a
// {word, byte} pair answered in v0/v1 (ReturnKind::DoubleWord, the byte read back out of a 4-byte frame slot). The
// synthetic arena gives it no live sink — the vtable words it calls are garbage, so the *original* faults and every
// case is "not comparable" — so a guessed body could never be verified; it needs a captured stream object as input.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_466 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call: afterwards v0 / v1 / f0 hold the callee's, as after the `jal` (v1 and f0 are compared too).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;  // a caller-saved register a later call may read, as the original leaves it
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// `c.lt.s f, 0; bc1tl; neg.s`: a NaN keeps its sign bit, which `fabsf` would clear.
float magnitude_of(float value) { return value < 0.0f ? -value : value; }

// --- 0x0881FEF4 ---------------------------------------------------------------------------------------------------
// a1 = a mode, a2 = the output block (a pointer at +0 and four slots at +4 / +8 / +0xC / +0x10 to fill).
//
// Evidence, from the asm: `slti a1, a1, 5; bnez` returns for every mode below 5. The word at *(a2) is asserted and
// asked through vtable +0xC for a 16-byte value (a0 = sp + 0x18), which 0x08B88F44 converts and 0x08B10204 parses
// into the 0x3C-byte block at sp + 0x90; that block is copied to sp + 0x48. A non-zero first word takes
// 0x08A40C14(sp + 0x1C, 0x08CF6ED8); a zero one builds a fresh list through 0x08A32A94 / 0x08A32350 (its data word
// sp + 0x68 and its size word sp + 0x58, the data released by 0x08B35254) and 0x08A40C24(sp + 0x1C, list + 0x14).
// The block's +4 and +8 words are then looked up (0x08A76ABC) and read through the object's +0x70 virtual
// (0x08A40CF8, 0x08A41258 for the first, 0x08A5BAD8 for the second). The element count from 0x08A40BF8 goes to
// 0x0881FAF8 with the block at +0x34. Per element: 0x08A41258(list, index) -> 0x08A5BAD8 -> 0x08A419E0, then the two
// argument slots name fields of it through its +0x9C virtual; the first field's text becomes a 64-bit number
// (0x08930170) and the second's +0x54 virtual a float, and 0x0881FB28(index, &{number, float, index}) keeps them.
// Every holder is released last: 0x08A5B9EC for a slot, and for the reference-counted ones 0x08B60804 decides (a
// count; 0 or less releases) before 0x08B8542C. The frame words at sp + 1 / +2 / +0 are the second argument of those
// releases (each release gets the address of the byte it writes).
void func_0881FEF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = ctx.gpr[5];
    const u32 block = ctx.gpr[6];
    GuestFrame frame(ctx, 0x100u);
    if (signed_of(mode) < 5) return;
    const auto slot = [&frame](u32 offset) { return frame.at(offset); };
    // The slot holds a pointer to a control block 0xC bytes into it; 0x08D74FD0 is the static one, kept as is.
    const auto release = [&](u32 slot_address, u32 extra) {
        const u32 value = word(rt, slot_address);
        const u32 control = value - 0xCu;
        if (control == 0x08D74FD0u) return;
        if (signed_of(call(rt, ctx, 0x08B60804u, {value - 4u, 0xFFFFFFFFu})) <= 0)
            call(rt, ctx, 0x08B8542Cu, {control, extra});
    };
    // A slot's object, reported to 0x08A5BB7C when empty (which the original does not treat as fatal).
    const auto held = [&](u32 slot_address, u32 report) {
        const u32 object = word(rt, slot_address);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {report});
        return object;
    };
    // `lw v0, 0(object); lw v1, offset(v0); jalr v1`: the target is in v1, so v0 keeps the vtable across the call.
    const auto virtual_call = [&](u32 object, u32 offset, std::initializer_list<u32> arguments) {
        const u32 table = word(rt, word(rt, object));
        const u32 target = word(rt, table + offset);
        ctx.gpr[2] = table;
        const GuestResult result = call_guest(rt, ctx, target, arguments, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.gpr[5] = result.a1;
        ctx.fpr[0] = result.f0;
    };

    const u32 object = held(block, 0x08C99294u);
    virtual_call(object, 0xCu, {slot(0x18u), object});
    call(rt, ctx, 0x08B88F44u, {slot(0x14u), slot(0x18u)});
    call(rt, ctx, 0x08B10204u, {slot(0x90u), word(rt, slot(0x14u)), 1u});
    for (u32 at = 0u; at < 0x3Cu; at += 4u) put(rt, slot(0x48u) + at, word(rt, slot(0x90u) + at));
    if (word(rt, slot(0x48u)) != 0u) {
        call(rt, ctx, 0x08A40C14u, {slot(0x1Cu), 0x08CF6ED8u});
    } else {
        call(rt, ctx, 0x08A32A94u, {slot(0x38u)});
        const u32 data = word(rt, slot(0x68u));
        const u32 made = held(slot(0x38u), 0x08C9931Cu);
        call(rt, ctx, 0x08A32350u, {made, data, word(rt, slot(0x58u)), 1u});
        call(rt, ctx, 0x08B35254u, {data});
        const u32 list = held(slot(0x38u), 0x08C9931Cu);
        call(rt, ctx, 0x08A40C24u, {slot(0x1Cu), list + 0x14u});
        call(rt, ctx, 0x08A5B9ECu, {slot(0x38u)});
    }
    release(slot(0x14u), slot(2u));
    call(rt, ctx, 0x08A76ABCu, {slot(0x20u), block + 4u});
    const u32 first = held(slot(0x1Cu), 0x08C99324u);
    virtual_call(first, 0x70u, {slot(0x10u), first, slot(0x20u)});
    call(rt, ctx, 0x08A40CF8u, {slot(0x24u), slot(0x10u)});
    call(rt, ctx, 0x08A5B9ECu, {slot(0x10u)});
    const u32 counted = held(slot(0x24u), 0x08C99330u);
    call(rt, ctx, 0x08A41258u, {slot(0x28u), counted, 0u});
    call(rt, ctx, 0x08A76ABCu, {slot(0x2Cu), block + 8u});
    const u32 third = held(slot(0x28u), 0x08C99324u);
    virtual_call(third, 0x70u, {slot(8u), third, slot(0x2Cu)});
    call(rt, ctx, 0x08A40CF8u, {slot(0xCu), slot(8u)});
    call(rt, ctx, 0x08A5BAD8u, {slot(0x24u), word(rt, slot(0xCu))});
    call(rt, ctx, 0x08A5B9ECu, {slot(0xCu)});
    call(rt, ctx, 0x08A5B9ECu, {slot(8u)});
    const u32 elements = call(rt, ctx, 0x08A40BF8u, {held(slot(0x24u), 0x08C99330u)});
    // One argument only: the original never sets a1 before this `jal` (a1 keeps the last callee's, as here).
    call(rt, ctx, 0x0881FAF8u, {elements});
    call(rt, ctx, 0x08A76ABCu, {slot(0x30u), block + 0xCu});
    call(rt, ctx, 0x08A76ABCu, {slot(0x34u), block + 0x10u});
    if (signed_of(elements) > 0) {
        for (u32 index = 0u; index != elements; ++index) {
            // The list word is re-read every iteration, as the original reloads it in the loop's delay slot.
            const u32 owner = held(slot(0x24u), 0x08C99330u);
            call(rt, ctx, 0x08A41258u, {slot(4u), owner, index});
            call(rt, ctx, 0x08A5BAD8u, {slot(0x28u), word(rt, slot(4u))});
            call(rt, ctx, 0x08A5B9ECu, {slot(4u)});
            call(rt, ctx, 0x08A419E0u, {slot(0x38u), held(slot(0x28u), 0x08C99324u)});
            const u32 fields = held(slot(0x38u), 0x08C99340u);
            call_indirect(rt, ctx, word(rt, word(rt, fields) + 0x9Cu), {slot(0x3Cu), fields, slot(0x30u)});
            const u32 inner = held(slot(0x3Cu), 0x08C99294u);
            call_indirect(rt, ctx, word(rt, word(rt, inner) + 0xCu), {slot(0x40u), inner});
            const GuestResult identifier = call_guest(rt, ctx, 0x08930170u, {word(rt, slot(0x40u))}, {});
            ctx.gpr[2] = identifier.v0;
            ctx.gpr[3] = identifier.v1;
            ctx.gpr[5] = identifier.a1;
            const u32 again = held(slot(0x38u), 0x08C99340u);
            call_indirect(rt, ctx, word(rt, word(rt, again) + 0x9Cu), {slot(0x44u), again, slot(0x34u)});
            const u32 number = held(slot(0x44u), 0x08C99294u);
            const GuestResult value =
                call_indirect(rt, ctx, word(rt, word(rt, number) + 0x54u), {number}, {});
            put(rt, slot(0x48u), identifier.v0);
            put(rt, slot(0x4Cu), identifier.v1);
            put_float(rt, slot(0x50u), value.f0);
            put(rt, slot(0x54u), index);
            call(rt, ctx, 0x0881FB28u, {index, slot(0x48u)});
            call(rt, ctx, 0x08A5B9ECu, {slot(0x44u)});
            release(slot(0x40u), slot(1u));
            call(rt, ctx, 0x08A5B9ECu, {slot(0x3Cu)});
            call(rt, ctx, 0x08A5B9ECu, {slot(0x38u)});
        }
    }
    for (const u32 offset : {0x34u, 0x30u, 0x2Cu, 0x28u, 0x24u, 0x20u, 0x1Cu})
        call(rt, ctx, 0x08A5B9ECu, {slot(offset)});
    release(slot(0x18u), slot(0u));
}

// --- 0x0894FE10 ---------------------------------------------------------------------------------------------------
// a0 = the object (word +8 is the car data, word +0xC the state block), a1 = float* ratio, a2 = byte* flag,
// a3 = float* span (kept on the frame at sp + 0), t0 = float* other, f12 = an input scale.
//
// Evidence, from the asm: the sum of the four +0x54 values 0x08955300(a0, i) is `f20`; when it is zero, or when the
// car's +0x6C4 scale does not exceed 2.777 (0x4031C71D), the function stores 0.0 through a1, a zero byte through a2,
// car+0x520 through t0, 1.0 at car+0x564 and returns 0. Otherwise 0x0894268C(record, i, byte 0xE9 of slot i) sums
// `f24`, 0x0895BB08(a0) decides whether the +0x51C angle moves by the input times table +4 or +8, 0x08B49F68 gives
// its sine (half the angle, 0x3F00), and the two ratios are `f21` = scale * sine / record[0] and `f20` = f24 /
// (scale * 4). `f20` goes through a3, the +0x520 value through t0, and a saturation in either direction sets the
// flag byte, writes twice the 0x08B4A430 angle through t0 and, when enabled, replaces `f21` by ±`f20`. The gain comes
// from two three-word curve records in the table at 0x08CF2F54: when `f21 * car+0x6F8 <= 0` from the record at
// +0x10 / mode +0xC / +0x14 on |scale * car+0x6F8 * 4 / f24|, otherwise from the record at +0x1C / +0x18 / +0x20 on
// |scale * (car+0x6F8 - f21) * 4 / f24| when f21 lies between 0 and car+0x6F8; otherwise the linear gain
// `car+0x6F8 / f21`, scaled by the curve between table +0x28 and +0x2C (squared when table+0x24 is 2) and by
// 1 - f21. `f21` goes through a1 and the gain to car+0x564 before 0x0895B8C4(a0, *a1); the result is 1 (or 0 on the
// early path).

} // namespace
} // namespace new_batch_main_466
} // namespace gt::game

#define MAIN466(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_466::name, gt::ReturnKind::kind)
MAIN466(0x0881FEF4u, func_0881FEF4, Word);

// ---- from main-session batch 468 (draft 8191f197055a891c590cd1c43100f36002c498de) ----
// Main-session batch 468: functions whose earlier drafts mismatched the differential gate. Written by hand as
// structured C from `tools/disasm` (m2c / Ghidra pseudocode as reading aids only). Draft, unverified here: the
// writer does not run the gate. Every body keeps the original's call order, the value a `jal` delay slot stores
// (it happens BEFORE the call), every argument register a callee reads, and v0 / v1 as the asm leaves them on
// every exit path. Callee-saved registers are set only where the asm sets them and the caller's values come back.
// No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_468 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// A guest call: v0 / v1 / f0 of the callee are what the next instruction sees.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A guest call with the argument registers written like the original writes them before the jal (a0-a3, t0-t3).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments).v0;
}

// s0-s7, fp and ra are callee-saved: the body sets them where the asm sets them, the caller's values come back.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        fp_ = ctx.gpr[30];
        ra_ = ctx.gpr[31];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
        ctx_.gpr[31] = ra_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 fp_;
    u32 ra_;
};

// --- the two sprite submissions 0x088C7948 / 0x088C9918 ------------------------------------------------------------
//
// The packed colour the submissions send: 255 unless `raw` is below `limit`; then the scaled value (raw * 0.125, or
// raw / limit for the second) is used — negative answers 0, above 1.0 answers scaled * 255, and the range in between
// stays 255. The word keeps the byte in bits 24..31 and 0xFFFFFF below it unless the value does not fit a byte.
u32 sprite_colour(float raw, float limit, bool eighth) {
    float value = std::bit_cast<float>(0x437F0000u);  // 255.0
    if (raw < limit) {
        const float scaled = eighth ? psp_mul(raw, std::bit_cast<float>(0x3E000000u)) : raw / limit;
        if (scaled < 0.0f) {
            value = 0.0f;
        } else if (std::bit_cast<float>(0x3F800000u) < scaled) {
            value = psp_mul(scaled, std::bit_cast<float>(0x437F0000u));
        }
    }
    // trunc.w.s, then the 2^31 split the compiler uses for the saturating conversion.
    u32 truncated;
    if (std::bit_cast<float>(0x4F000000u) <= value) {
        truncated = static_cast<u32>(static_cast<s32>(value - std::bit_cast<float>(0x4F000000u))) | 0x80000000u;
    } else {
        truncated = static_cast<u32>(static_cast<s32>(value));
    }
    return truncated < 0x100u ? ((truncated << 24u) | 0x00FFFFFFu) : 0xFFFFFFFFu;
}

// The four 0x18-byte vertices the submission fills at `out`; the first store (out + 8) sits in the delay slot of the
// branch that picks the variant, so it happens on both. `second`: {0, 1.0}, {1.0, 1.0}, {0, 0}, {1.0} as the two w
// words; otherwise {1.0, 1.0}, {0, 1.0}, {1.0, 0}, {0}. Every vertex carries the colour at +8 and three floats from
// the projection blocks the two 0x08B5A668 calls left in the frame (0x20, 0x30, 0x50, 0x40).
void sprite_vertices(Runtime &rt, u32 out, bool second, u32 colour, u32 base) {
    const u32 one = 0x3F800000u;
    put(rt, out + 0x08u, colour);
    if (second) {
        put(rt, out + 0x00u, 0u);
        put(rt, out + 0x04u, one);
        put(rt, out + 0x18u, one);
        put(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, 0u);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, one);
    } else {
        put(rt, out + 0x00u, one);
        put(rt, out + 0x04u, one);
        put(rt, out + 0x18u, 0u);
        put(rt, out + 0x1Cu, one);
        put(rt, out + 0x30u, one);
        put(rt, out + 0x34u, 0u);
        put(rt, out + 0x48u, 0u);
    }
    put(rt, out + 0x20u, colour);
    put(rt, out + 0x38u, colour);
    put(rt, out + 0x4Cu, 0u);
    put(rt, out + 0x50u, colour);
    put(rt, out + 0x0Cu, word(rt, base + 0x20u));
    put(rt, out + 0x10u, word(rt, base + 0x24u));
    put(rt, out + 0x14u, word(rt, base + 0x28u));
    put(rt, out + 0x24u, word(rt, base + 0x30u));
    put(rt, out + 0x28u, word(rt, base + 0x34u));
    put(rt, out + 0x2Cu, word(rt, base + 0x38u));
    put(rt, out + 0x3Cu, word(rt, base + 0x50u));
    put(rt, out + 0x40u, word(rt, base + 0x54u));
    put(rt, out + 0x44u, word(rt, base + 0x58u));
    put(rt, out + 0x54u, word(rt, base + 0x40u));
    put(rt, out + 0x58u, word(rt, base + 0x44u));
    put(rt, out + 0x5Cu, word(rt, base + 0x48u));
}

// The two submissions' common work, in the original's order: poke 1.0 into the first of the four 16-byte vertices at
// a1, ask 0x08B5A668 for the two projection blocks in the frame (the alpha is the frame's 0x18 value, so the colour is
// built between them), take a 0x60-byte display-list block, spin, transform each vertex into the frame through
// 0x08B5A7F0, fill the 0x60-byte vertex block and submit it through the graphics library.
void sprite_submit(Runtime &rt, AllegrexContext &ctx, u32 base, bool second, float limit, bool eighth) {
    const u32 vertices = ctx.gpr[5];
    const u32 one = 0x3F800000u;
    ctx.gpr[20] = vertices;  // s4
    put_float(rt, vertices + 0xCu, std::bit_cast<float>(one));
    call_set(rt, ctx, 0x08B5A668u, {0u, base, vertices, 0u, 0u});
    call_set(rt, ctx, 0x08B5A668u, {1u, base + 0x10u, base, 0u, 0u});
    const u32 colour = sprite_colour(float_at(rt, base + 0x18u), limit, eighth);
    const u32 out = call_set(rt, ctx, 0x08B550E0u, {0x60u});
    call_set(rt, ctx, 0x08B56A00u, {0u});
    ctx.gpr[17] = out;     // s1
    ctx.gpr[21] = colour;  // s5
    // The original's fixed four-pass delay: `v0 = 4`, then `v0 -= 1; bnez v0, self; v0 -= 1` — v0 ends at -1.
    ctx.gpr[2] = 4u;
    ctx.gpr[2] -= 1u;
    while (ctx.gpr[2] != 0u) ctx.gpr[2] -= 1u;
    ctx.gpr[2] -= 1u;
    for (u32 i = 0u; i < 4u; ++i) {
        put_float(rt, vertices + i * 16u + 0xCu, std::bit_cast<float>(one));
        call_set(rt, ctx, 0x08B5A7F0u, {base + 0x20u + i * 16u, vertices + i * 16u});
    }
    sprite_vertices(rt, out, second, colour, base);
    call_set(rt, ctx, 0x08B569A0u, {out + 0x48u});
    call_set(rt, ctx, 0x08B56510u, {out + 0x48u});
    call_set(rt, ctx, 0x08B555F8u, {out});
    call_set(rt, ctx, 0x08B556A0u, {0u, 0u, 0x103u, 0u, 3u, 0x103u});
    call_set(rt, ctx, 0x08B55588u, {4u, 4u});
    call_set(rt, ctx, 0x08B56940u, {4u});
}

// 0x088C7948 (a0 unused, a1 = four 16-byte vertices, a2 = a flag masked to a byte): the second vertex variant is
// taken when the low byte of a2 is set, and the alpha is the frame's 0x18 value scaled by 1/8 under 8.0.
void func_088C7948(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    SavedRegisters saved(ctx);
    ctx.gpr[22] = flag;  // s6, the variant flag
    sprite_submit(rt, ctx, frame.at(0u), flag != 0u, std::bit_cast<float>(0x41000000u), true);
}

// 0x088C9918 (a0 unused, a1 = four 16-byte vertices, a2 = the variant flag): the same submission with the alpha
// scaled by 1/12 under 12.0 and the second variant taken when a2 is zero.
void func_088C9918(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[6];
    GuestFrame frame(ctx, 0x90u);
    SavedRegisters saved(ctx);
    ctx.gpr[22] = flag;  // s6
    sprite_submit(rt, ctx, frame.at(0u), flag == 0u, std::bit_cast<float>(0x41400000u), false);
}

// --- the Adhoc matching member list 0x08A3013C ----------------------------------------------------------------------
//
// a0 = the output holder. The engine the global 0x08CF6648 points at is asked (0x08B09A04, then 0x08B2FC48) for up
// to 0x10 records of 0x98 bytes at sp+0x20; a count of 0 or less ends the function (v0 = that count). The count sizes
// a vector at sp+0x1C (0x08A98C1C) and a variable-length array of 4-byte holders just below the frame (0x08A6BA44
// each). Per record four labelled parts are appended to its holder — the 64-bit value at +0/+4 through 0x08A5DEE8,
// the text at +0x10 through 0x08B85EB8 and 0x08A6D2D4, the word at +8 through 0x08A85B1C, the byte at +0x90 through
// 0x08A97A6C — and the holder is assigned into the vector's element `index` (0x08A76ABC, then 0x08A5BAD8). The vector
// then replaces *out (0x08A5BAD8); the array's holders and the vector are destroyed, the array in reverse order.
// The string cell a text part builds is released like 0x08B85EB8's other callers: skipped when its data pointer is the
// shared empty cell 0x08D74FD0, else 0x08B60804(data - 4, -1) and, when that is not positive, 0x08B8542C(data - 0xC, sp).
void release_string(Runtime &rt, AllegrexContext &ctx, u32 data, u32 frame_base) {
    if (data - 0xCu == 0x08D74FD0u) return;
    const u32 references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame_base});
}

void func_08A3013C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0xA00u);
    const u32 fp = frame.at(0u);
    const u32 out = ctx.gpr[4];
    const u32 engine_object = word(rt, 0x08CF6648u);
    const u32 engine = call_set(rt, ctx, 0x08B09A04u, {engine_object});
    const u32 count = call_set(rt, ctx, 0x08B2FC48u, {engine, fp + 0x20u, 0x10u, 1u, 1u});
    if (signed_of(count) <= 0) return;
    const u32 vector = fp + 0x1Cu;
    (void)call_set(rt, ctx, 0x08A98C1Cu, {vector, count});
    const u32 array_bytes = (((count - 1u) * 4u) + 0x22u) & ~15u;
    ctx.gpr[29] -= array_bytes;
    const u32 array_base = ctx.gpr[29];
    for (u32 index = 0u; index < count; ++index) (void)call_set(rt, ctx, 0x08A6BA44u, {array_base + 4u * index});
    const u32 empty = fp + 4u;
    for (u32 index = 0u; index < count; ++index) {
        const u32 record = fp + 0x20u + 0x98u * index;
        const u32 text = fp + 0x30u + 0x98u * index;
        const u32 holder = array_base + 4u * index;
        {  // the 64-bit value at the record's +0 / +4
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7BCu});
            const u32 temporary = fp + 0x18u;
            (void)call_set(rt, ctx, 0x08A5DEE8u, {temporary, 0u, word(rt, record), word(rt, record + 4u)});
            if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        {  // the text at the record's +0x10
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7C4u});
            const u32 made = fp + 0x10u;
            const u32 part = fp + 0x14u;
            (void)call_set(rt, ctx, 0x08B85EB8u, {made, text, fp + 1u});
            (void)call_set(rt, ctx, 0x08A6D2D4u, {part, made});
            if (slot != part) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, part)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {part});
            release_string(rt, ctx, word(rt, made), fp);
        }
        {  // the word at the record's +8
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7D0u});
            const u32 temporary = fp + 0xCu;
            (void)call_set(rt, ctx, 0x08A85B1Cu, {temporary, word(rt, record + 8u)});
            if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        {  // the byte at the record's +0x90
            const u32 slot = call_set(rt, ctx, 0x08A6BBE8u, {holder, 0x08CAC7D8u});
            const u32 temporary = fp + 8u;
            (void)call_set(rt, ctx, 0x08A97A6Cu, {temporary, rt.memory().load8(record + 0x90u)});
            if (slot != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        // The holder becomes the vector's element `index`: the element address is `word(word(vector) + 0x14) + 4 * index`
        // (index * 4 is the word the first part's call delay slot saved at fp+0x9B0).
        const u32 element = word(rt, word(rt, vector) + 0x14u) + 4u * index;
        (void)call_set(rt, ctx, 0x08A76ABCu, {empty, holder});
        if (element != empty) (void)call_set(rt, ctx, 0x08A5BAD8u, {element, word(rt, empty)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {empty});
    }
    if (out != vector) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, vector)});
    for (u32 index = count; index > 0u; --index) (void)call_set(rt, ctx, 0x08A5B9ECu, {array_base + 4u * (index - 1u)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {vector});
    ctx.gpr[29] = fp;
}

// --- the byte-code interpreter 0x08B73410 --------------------------------------------------------------------------
//
// a0 = byte stream, a1 = its end, a2 = state, a3 = the 0x99C-byte machine object. Each round reads one opcode byte:
//   0x00..0x2F  the jump table at 0x08C967FC (data, decoded below),
//   0x30..0x3F  the unknown-opcode handler 0x08B77B04(0, end, accumulator, out), v0 = its result and return,
//   0x40..0x7F  accumulator += (opcode & 0x3F) * word(out+0x9B8)          (the `mtlo`/`madd` pair's low word),
//   0x80..0xBF  entry[opcode & 0x3F] = {word(out+0x9B4) * decoded, 1},
//   0xC0..0xFF  entry[opcode & 0x3F] = {kept value, 0}.
// The loop ends when the next position reaches `end` (unsigned) or the accumulator stops being below word(state+0x4D0);
// v0 is then 0. `out+0x998` is cleared on entry, `out+0x9C0` is the mode byte case 0x01 hands to 0x08B72704/0x08B72830,
// and the pushed frames of case 0x0A stay below sp for the rest of the run (the epilogue reloads sp from fp).
// Saved: s4 = end, s3 = state, s1 = out; s0 is the mode byte case 0x01 loads, s5 the recycled frame of cases 0x0A/0x0B.
void copy_machine(Runtime &rt, u32 destination, u32 source) {
    for (u32 offset = 0u; offset < 0x99Cu; offset += 4u) put(rt, destination + offset, word(rt, source + offset));
}

void func_08B73410(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    SavedRegisters saved(ctx);
    const u32 base = frame.at(0u);  // the asm's fp: the frame base, which the pushed blocks do not move
    const u32 end = ctx.gpr[5];
    const u32 state = ctx.gpr[6];
    const u32 out = ctx.gpr[7];
    ctx.gpr[17] = out;    // s1
    ctx.gpr[19] = state;  // s3
    ctx.gpr[20] = end;    // s4
    u32 pos = ctx.gpr[4];
    put(rt, out + 0x998u, 0u);  // the prologue stores it even when the first test returns
    if (!(pos < end)) {
        ctx.gpr[2] = 0u;
        return;
    }
    u32 accumulator = word(rt, out + 0x9ACu);
    u32 node = 0u;  // s5, the frame case 0x0B recycles
    if (!(accumulator < word(rt, state + 0x4D0u))) {
        ctx.gpr[2] = 0u;
        return;
    }
    for (;;) {
        const u32 opcode = rt.memory().load8(pos);
        const u32 family = opcode & 0xC0u;
        u32 next = pos + 1u;
        if (family == 0x40u) {
            accumulator += (opcode & 0x3Fu) * word(rt, out + 0x9B8u);
            put(rt, out + 0x9ACu, accumulator);
        } else if (family == 0x80u) {
            accumulator = opcode & 0x3Fu;
            ctx.gpr[6] = accumulator;
            put(rt, base + 0u, accumulator);
            const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {next, base + 4u});
            const u32 entry = out + (word(rt, base + 0u) << 3u);
            put(rt, entry + 4u, 1u);
            put(rt, entry, word(rt, out + 0x9B4u) * word(rt, base + 4u));
            next = decoded;
        } else if (family == 0xC0u) {
            accumulator = opcode & 0x3Fu;
            ctx.gpr[6] = accumulator;
            put(rt, base + 0u, accumulator);
            put(rt, out + accumulator * 8u + 4u, 0u);
        } else if (opcode >= 0x30u) {
            // 0x30..0x3F: the handler gets a0 = 0 (the family), a1 = end (as it stands on the first round), the
            // accumulator in a2 and out in a3.
            ctx.gpr[2] = call_set(rt, ctx, 0x08B77B04u, {0u, end, accumulator, out});
            return;
        } else {
            switch (opcode) {
            case 0u:
                break;  // nothing but the round tail
            case 1u: {  // mode byte: 0x08B72704(mode, state) then 0x08B72830(mode, first, next, out+0x9AC)
                const u32 mode = rt.memory().load8(out + 0x9C0u);
                ctx.gpr[16] = mode;
                const u32 first = call_set(rt, ctx, 0x08B72704u, {mode, state});
                next = call_set(rt, ctx, 0x08B72830u, {mode, first, next, out + 0x9ACu});
                break;
            }
            case 2u:  // one-byte operand scaled by word(out+0x9B8)
                accumulator += rt.memory().load8(next) * word(rt, out + 0x9B8u);
                put(rt, out + 0x9ACu, accumulator);
                next = pos + 2u;
                break;
            case 3u: {  // two-byte operand, low byte first
                const u32 half = rt.memory().load8(next) | (rt.memory().load8(next + 1u) << 8u);
                accumulator += half * word(rt, out + 0x9B8u);
                put(rt, out + 0x9ACu, accumulator);
                next = pos + 3u;
                break;
            }
            case 4u:  // four-byte operand (an unaligned word at next)
                accumulator += word(rt, next) * word(rt, out + 0x9B8u);
                put(rt, out + 0x9ACu, accumulator);
                next = pos + 5u;
                break;
            case 5u: {  // two decodes: index from the first, value from the second
                const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, base + 0u});
                const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {first, base + 4u});
                const u32 entry = out + (word(rt, base + 0u) << 3u);
                put(rt, entry + 4u, 1u);
                put(rt, entry, word(rt, out + 0x9B4u) * word(rt, base + 4u));
                next = decoded;
                break;
            }
            case 6u:
            case 7u:
            case 8u: {  // one decode: clear the entry's type
                const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {next, base + 0u});
                put(rt, out + (word(rt, base + 0u) << 3u) + 4u, 0u);
                next = decoded;
                break;
            }
            case 9u: {  // type 2 entry: value = the second decode's output word
                const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, base + 0u});
                const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {first, base + 0xCu});
                const u32 entry = out + (word(rt, base + 0u) << 3u);
                put(rt, entry, word(rt, base + 0xCu));
                put(rt, entry + 4u, 2u);
                next = decoded;
                break;
            }
            case 10u: {  // push: save the whole object into a frame from s5's list, or into a fresh 0x9B0 block
                u32 target;
                if (node != 0u) {
                    target = node;
                    node = word(rt, node + 0x998u);
                } else {
                    ctx.gpr[29] -= 0x9B0u;
                    target = ctx.gpr[29];
                }
                copy_machine(rt, target, out);
                put(rt, out + 0x998u, target);
                break;
            }
            case 11u: {  // pop: the object becomes the frame's saved state, which goes on s5's list
                const u32 popped = word(rt, out + 0x998u);
                copy_machine(rt, out, popped);
                put(rt, popped + 0x998u, node);
                node = popped;
                break;
            }
            case 12u:  // type 1 entry from word(out+0x99C)
                {
                    const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, out + 0x9A0u});
                    const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {first, base + 4u});
                    put(rt, out + 0x9A8u, 1u);
                    put(rt, out + 0x99Cu, word(rt, base + 4u));
                    next = decoded;
                }
                break;
            case 13u:
                next = call_set(rt, ctx, 0x08B727A4u, {next, out + 0x9A0u});
                put(rt, out + 0x9A8u, 1u);
                break;
            case 14u:
                next = call_set(rt, ctx, 0x08B727A4u, {next, base + 4u});
                put(rt, out + 0x99Cu, word(rt, base + 4u));
                break;
            case 15u: {  // the operand pointer is kept and next skips the decoded length
                put(rt, out + 0x9A4u, next);
                put(rt, out + 0x9A8u, 2u);
                const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {next, base + 4u});
                next = decoded + word(rt, base + 4u);
                break;
            }
            case 16u: {  // type 3 entry: the first decode's result, then next skips the second's length
                const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, base + 0u});
                const u32 entry = out + (word(rt, base + 0u) << 3u);
                put(rt, entry + 4u, 3u);
                put(rt, entry, first);
                const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {first, base + 4u});
                next = decoded + word(rt, base + 4u);
                break;
            }
            case 17u: {  // type 1 entry scaled by word(out+0x9B4), the operand word read at base+8
                const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, base + 0u});
                const u32 decoded = call_set(rt, ctx, 0x08B727D8u, {first, base + 8u});
                const u32 entry = out + (word(rt, base + 0u) << 3u);
                put(rt, entry + 4u, 1u);
                put(rt, entry, word(rt, out + 0x9B4u) * word(rt, base + 8u));
                next = decoded;
                break;
            }
            case 18u: {
                const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, out + 0x9A0u});
                next = call_set(rt, ctx, 0x08B727D8u, {first, out + 0x99Cu});
                put(rt, out + 0x9A8u, 1u);
                break;
            }
            case 19u:
                next = call_set(rt, ctx, 0x08B727D8u, {next, out + 0x99Cu});
                break;
            case 45u: {
                // Entries 0x10..0x1F get {4 * (index - 0x10), 1}; the loop ends with the index at 0x20, which is
                // kept in the frame word at base+0 and becomes the accumulator, so this case jumps to the exit test
                // without reloading out+0x9AC.
                u32 index = 0x10u;
                u32 value = 0u;
                while (index < 0x20u) {
                    put(rt, base + 0u, index);
                    const u32 entry = out + index * 8u;
                    put(rt, entry, value);
                    put(rt, entry + 4u, 1u);
                    value += 4u;
                    ++index;
                }
                put(rt, base + 0u, index);
                next = pos + 1u;
                accumulator = 0x20u;
                if (!(next < end)) {
                    ctx.gpr[2] = 0u;
                    return;
                }
                ctx.gpr[8] = next;
                if (!(accumulator < word(rt, state + 0x4D0u))) {
                    ctx.gpr[2] = 0u;
                    return;
                }
                pos = next;
                ctx.gpr[21] = node;
                continue;
            }
            case 46u:
                next = call_set(rt, ctx, 0x08B727A4u, {next, state + 0x4E4u});
                break;
            case 47u: {  // type 1 entry: minus word(out+0x9B4) * the operand word
                const u32 first = call_set(rt, ctx, 0x08B727A4u, {next, base + 0u});
                const u32 decoded = call_set(rt, ctx, 0x08B727A4u, {first, base + 4u});
                const u32 entry = out + (word(rt, base + 0u) << 3u);
                put(rt, entry + 4u, 1u);
                put(rt, entry, 0u - word(rt, out + 0x9B4u) * word(rt, base + 4u));
                next = decoded;
                break;
            }
            default:  // 0x14..0x2C: the unknown-opcode handler, then the epilogue
                ctx.gpr[2] = call_set(rt, ctx, 0x08B77B04u, {0u, end, accumulator, out});
                return;
            }
        }
        // 0x08B7352C: the round tail, v0 = 0 on both exits.
        if (!(next < end)) {
            ctx.gpr[2] = 0u;
            return;
        }
        accumulator = word(rt, out + 0x9ACu);
        ctx.gpr[8] = next;
        if (!(accumulator < word(rt, state + 0x4D0u))) {
            ctx.gpr[2] = 0u;
            return;
        }
        pos = next;
        ctx.gpr[21] = node;
    }
}

} // namespace
} // namespace new_batch_main_468
} // namespace gt::game

#define MAIN468(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_468::name, gt::ReturnKind::kind)
MAIN468(0x088C7948u, func_088C7948, Word);
MAIN468(0x088C9918u, func_088C9918, Word);
MAIN468(0x08A3013Cu, func_08A3013C, Word);
MAIN468(0x08B73410u, func_08B73410, Word);

// ---- from main-session batch 470 (draft 6b9b23d21bb29bbe19d565b5b813ffaa27f20d47) ----
// New batch 470 (main session): two functions an earlier draft mismatched the original on
// (0x089FA8B4 faulted on a missing array holder, 0x088F7D54 returned a stale v0), rewritten from
// `tools.disasm`. Unverified until the differential gate runs.
//
// Every call passes the argument registers the original sets before the jal; a jal's delay slot runs
// before the callee (a store there is overwritten by the callee, not after it); v0 is set where the
// original sets it and left alone elsewhere, so every exit returns what the asm returns; frames the
// callees read are reproduced (GuestFrame), the dead stack is not.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/vfpu.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_470 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result, as after the original's jal (a callee that never
// writes v0 leaves it what it was called with, and call_guest does the same).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A guest call with float arguments in $f12-$f14 and a float result in $f0.
GuestResult call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// --- 0x089FA8B4 ---

// The colour conversion the original applies to each component: below zero gives 0, up to one scales by
// 255 (truncated toward zero), above one clamps at 255. NaN takes the scaling path, as `c.lt.s`
// against 0 and 1 both answer false; trunc.w.s of the NaN is the PSP's 0x7FFFFFFF.
u32 component_byte(AllegrexContext &ctx, float value) {
    if (value < 0.0f) return ctx.fpu_float_to_word(0.0f, 1u);
    if (!(1.0f < value)) return ctx.fpu_float_to_word(psp_mul(value, 255.0f), 1u);
    return ctx.fpu_float_to_word(255.0f, 1u);
}

// `dst = *scratch` unless they are the same holder, then the scratch is destroyed (the original's
// func_08A5BAD8 / func_08A5B9EC pair).
void hand_back(Runtime &rt, AllegrexContext &ctx, u32 dst, u32 scratch) {
    if (dst != scratch) call(rt, ctx, 0x08A5BAD8u, {dst, word(rt, scratch)});
    call(rt, ctx, 0x08A5B9ECu, {scratch});
}

// The reference-counted release of a std::string's representation (the same sequence as
// src/game/adhoc/value.cpp's string_release): the shared empty representation is left alone, a
// positive last count stops it, otherwise the allocation at chars - 0xC is freed with `allocator`.
void string_release(Runtime &rt, AllegrexContext &ctx, u32 chars, u32 allocator) {
    const u32 representation = chars - 0xCu;
    if (representation == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {representation, allocator});
}

// 0x089FA8B4 (a0 = out holder, a1 = source): *out = nil, then out gets a new Adhoc array of four
// entries built at sp + 0x2C (0x08A98C1C out, 4 on both paths). A one-element source gives the four
// colour components of its single value; otherwise each entry i is an array of the four components of
// value i (component flag +0x10 negative), or one element holding value i as a string (flag at least
// zero). The scratch holders are built at sp + 0x28 - 4*i / sp + 0x10 - 4*i, as the original's
// unrolled blocks do.
void func_089FA8B4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    const u32 array_holder = frame.at(0x2Cu);

    call(rt, ctx, 0x08A76AA0u, {out});  // *out = the global nil

    if (call(rt, ctx, 0x089FA8A0u, {source}) == 1u) {
        call(rt, ctx, 0x08A98C1Cu, {array_holder, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 slots = word(rt, word(rt, array_holder) + 0x14u) + 4u * i;
            const u32 value = call(rt, ctx, 0x089F9B54u, {source, 0u});
            call(rt, ctx, 0x08A85B1Cu,
                 {frame.at(0x28u - 4u * i), component_byte(ctx, float_at(rt, value + 4u * i))});
            hand_back(rt, ctx, slots, frame.at(0x28u - 4u * i));
        }
    } else {
        call(rt, ctx, 0x08A98C1Cu, {array_holder, 4u});
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 inner_holder = frame.at(0x30u);
            if (static_cast<s32>(word(rt, call(rt, ctx, 0x089F9B54u, {source, i}) + 0x10u)) >= 0) {
                call(rt, ctx, 0x08A98C1Cu, {inner_holder, 1u});
                const u32 temp_slot = word(rt, word(rt, inner_holder) + 0x14u);
                const u32 value = call(rt, ctx, 0x089F9B54u, {source, i});
                call(rt, ctx, 0x08A0AD70u, {frame.at(0x14u), value});
                call(rt, ctx, 0x08A6D2D4u, {frame.at(0x18u), frame.at(0x14u)});
                hand_back(rt, ctx, temp_slot, frame.at(0x18u));
                string_release(rt, ctx, word(rt, frame.at(0x14u)), frame.at(0u));
            } else {
                call(rt, ctx, 0x08A98C1Cu, {inner_holder, 4u});
                for (u32 j = 0u; j < 4u; ++j) {
                    const u32 slots = word(rt, word(rt, inner_holder) + 0x14u) + 4u * j;
                    const u32 value = call(rt, ctx, 0x089F9B54u, {source, i});
                    call(rt, ctx, 0x08A85B1Cu,
                         {frame.at(0x10u - 4u * j), component_byte(ctx, float_at(rt, value + 4u * j))});
                    hand_back(rt, ctx, slots, frame.at(0x10u - 4u * j));
                }
            }
            hand_back(rt, ctx, word(rt, word(rt, array_holder) + 0x14u) + 4u * i, inner_holder);
        }
    }

    hand_back(rt, ctx, out, array_holder);
    ctx.gpr[2] = out;
}

// --- 0x088F7D54 ---

// 0x088F7D54 (a0 = particle, a1 = emitter, f12 = step): advances one particle of an emitter.
//   * the life at +0x30 grows by the step; the decay at +0x38 is replaced by itself * 1.0273 and the
//     growth at +0x6C is integrated through the VFPU's exp2 (mtv S020, vmov.q C000, C020,
//     vexp2.s S010, S000; the prefix is vpfxs X, X, X, X, whose data field is 0), with
//     1.4426950 = log2 e; the tick (1 - step * decay) clamps at 0.01.
//   * the spawn ring at +0x74 (20-byte entries, the signed halfword at +0x10 a 1/4096 position)
//     advances one index at +0xFC per entry up to the count at +0xFD, converting each position and
//     reporting a resting entry through 0x088F7528 (mode 6) once.
//   * the flag word at +0x100 selects the paths: 0x800 one 0x088F6F04 update, 0x400 the surface
//     normal, 0x200 a bounce, otherwise the free-flight integration; 0x100 is cleared when the life is
//     above the position, and +0x100 comes back as v0 then.
void func_088F7D54(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x80u);
    const u32 object = ctx.gpr[4];
    const u32 emitter = ctx.gpr[5];
    const u32 state = object + 0x34u;  // +0x34 flags source, +0x38 decay, +0x6C growth, +0x70 log2 rate
    float step = ctx.fpr[12];

    put_float(rt, object + 0x30u, float_at(rt, object + 0x30u) + step);

    const float exponent = psp_mul(psp_mul(step, float_at(rt, state + 0x3Cu)), std::bit_cast<float>(0x3FB8AA3Bu));
    const float decay = psp_mul(step, float_at(rt, state + 4u));
    const float dust = psp_mul(float_at(rt, state + 4u), std::bit_cast<float>(0x3F83D70Au));
    float position = float_at(rt, state + 0x38u) - float_at(rt, emitter + 0x10u);
    float tick = 1.0f - decay;
    put_float(rt, state + 4u, dust);
    gt::vfpu::prefix(ctx, 0u, 0u);              // vpfxs X, X, X, X (data field 0)
    gt::vfpu::move_to(ctx, std::bit_cast<u32>(exponent), 2u);  // mtv v0, S020
    gt::vfpu::unary(ctx, 0u, 0u, 2u, 4u);       // vmov.q C000, C020
    gt::vfpu::unary(ctx, 20u, 1u, 0u, 1u);      // vexp2.s S010, S000
    position = psp_mul(position, std::bit_cast<float>(ctx.vfpu_scalar_bits(1u)));
    put_float(rt, state + 0x38u, float_at(rt, emitter + 0x10u) + position);
    if (tick < std::bit_cast<float>(0x3C23D70Au)) tick = std::bit_cast<float>(0x3C23D70Au);

    const u32 count = rt.memory().load8(object + 0xFDu);
    if (static_cast<s32>(count) > 0) {
        u32 index = rt.memory().load8(object + 0xFCu);
        const u32 ring = object + 0x74u;
        u32 resting = 0u;
        for (u32 i = 0u; i < count; ++i) {
            const u32 entry = ring + 20u * index;
            const float value = psp_mul(tick, psp_mul(static_cast<float>(signed_half(rt, entry + 0x10u)),
                                                     std::bit_cast<float>(0x39800000u))) -
                                std::bit_cast<float>(0x3CA3D70Au);
            const float scaled = psp_mul(value, std::bit_cast<float>(0x45800000u));
            // trunc.w.s, with the >= 2^31 case as trunc(x - 2^31) | 0x80000000 (the PSP's unsigned form).
            u32 converted = ctx.fpu_float_to_word(scaled, 1u);
            if (std::bit_cast<float>(0x4F000000u) <= scaled)
                converted = ctx.fpu_float_to_word(scaled - std::bit_cast<float>(0x4F000000u), 1u) | 0x80000000u;
            rt.memory().store16(entry + 0x10u, static_cast<std::uint16_t>(converted));
            if (value <= 0.0f) {
                if (resting == 0u) resting = 1u;
                else call(rt, ctx, 0x088F7528u, {object, 6u});
            } else {
                resting = 0u;
            }
            ++index;
            if (index >= 6u) index = 0u;
        }
    }

    u32 flags = word(rt, object + 0x100u);
    const bool one_shot = (flags & 0x800u) != 0u;
    ctx.gpr[2] = flags & 0x400u;  // the `andi v0, v1, 0x400` in the beqz's delay slot
    if (one_shot) {
        call_f(rt, ctx, 0x088F6F04u, {object, object + 0xECu, 0u}, {tick});
        flags = word(rt, object + 0x100u) & ~0x800u;
        put(rt, object + 0x100u, flags);
        ctx.gpr[2] = flags & 0x400u;
    }
    if (ctx.gpr[2] != 0u) {
        // 0x400: the surface normal at +0x50..+0x5C against the position, so a particle below the
        // plane's height at +4 is lifted onto it (0x088F67C0).
        const float facing = psp_mul(float_at(rt, object), float_at(rt, state + 0x1Cu)) +
                             psp_mul(float_at(rt, object + 4u), float_at(rt, state + 0x20u)) +
                             psp_mul(float_at(rt, object + 8u), float_at(rt, state + 0x24u)) +
                             float_at(rt, state + 0x28u);
        if (facing < 0.0f) {
            const float height = call_f(rt, ctx, 0x088F67C0u, {state + 0x1Cu},
                                        {float_at(rt, object), float_at(rt, object + 8u)}).f0;
            put_float(rt, object + 4u, height);
            flags = word(rt, object + 0x100u);
        }
        flags &= ~0x400u;
        put(rt, object + 0x100u, flags);
    } else {
        const u32 inner = object + 0x10u;
        // The position block, pinned in f23 across the calls below (the original loads it before the
        // 0x200 test, in both paths).
        const float kept_z = float_at(rt, object + 0x18u);
        put_float(rt, frame.at(0x1Cu), float_at(rt, object));
        put_float(rt, frame.at(0x20u), float_at(rt, object + 4u));
        put_float(rt, frame.at(0x24u), float_at(rt, object + 8u));
        put_float(rt, frame.at(0x28u), float_at(rt, object + 0xCu));
        put_float(rt, frame.at(0x4u), float_at(rt, object + 0x10u));
        put_float(rt, frame.at(0x8u), float_at(rt, object + 0x14u));
        put_float(rt, frame.at(0xCu), kept_z);
        ctx.gpr[2] = flags & 0x200u;
        if (ctx.gpr[2] != 0u) {
            // 0x200: the bounce — 0x088F6C78 pushes the inner vector against the object's plane, then
            // the height is recomputed. v0 = s1 is 0x088F6C78's (set in the next call's delay slot).
            put(rt, frame.at(0x10u), 0u);
            put(rt, frame.at(0x14u), 0u);
            put(rt, frame.at(0x18u), 0u);
            const u32 bounced = call_f(rt, ctx, 0x088F6C78u,
                                       {inner, frame.at(0x10u), object + 0x1Cu, emitter, state + 0x1Cu},
                                       {std::bit_cast<float>(0x3E19999Au), step})
                                    .v0;
            call_f(rt, ctx, 0x088F6804u, {object, inner}, {step});
            const float height = call_f(rt, ctx, 0x088F67C0u, {state + 0x1Cu},
                                        {float_at(rt, object), float_at(rt, object + 8u)}).f0;
            put_float(rt, object + 4u, height + psp_mul(float_at(rt, object + 0x2Cu), 0.5f));
            if (bounced != 0u) {
                ctx.gpr[2] = word(rt, object + 0x100u) & ~0x100u;
                put(rt, object + 0x100u, ctx.gpr[2]);
            }
        } else {
            // Free flight: 0x088F6A74 pushes the inner vector, 0x088F6804 moves the position, and when
            // 0x088F7B48 says the step crosses the object's plane the move is split at the crossing
            // (0x088F6678), the rest of the step applied, and 0x088F77F4 asked whether the surface was hit.
            const float source_height = float_at(rt, emitter + 4u);
            const float ratio = source_height / float_at(rt, object + 0x1Cu);
            const float seed = psp_mul(float_at(rt, state + 0x18u), source_height);
            const float spread = psp_mul(float_at(rt, emitter), 1.0f - ratio);
            call_f(rt, ctx, 0x088F6A74u, {inner}, {seed, spread, step});
            call_f(rt, ctx, 0x088F6804u, {object, inner}, {step});
            if (call(rt, ctx, 0x088F7B48u, {object, frame.at(0x1Cu), state + 0x1Cu}) != 0u) {
                // A zero answer from 0x088F6678 leaves its output word zeroed (the beql's own store).
                if (call(rt, ctx, 0x088F6678u, {state + 0x1Cu, frame.at(0x1Cu), inner, frame.at(0u)}) == 0u)
                    put_float(rt, frame.at(0u), 0.0f);
                float remaining = float_at(rt, frame.at(0u));
                if (remaining < 0.0f) {
                    remaining = 0.0f;
                    put_float(rt, frame.at(0u), 0.0f);
                }
                if (step < remaining) {
                    remaining = step;
                    put_float(rt, frame.at(0u), step);
                }
                put_float(rt, object + 8u, float_at(rt, frame.at(0x24u)));
                put_float(rt, object + 0xCu, float_at(rt, frame.at(0x28u)));
                put_float(rt, object, float_at(rt, frame.at(0x1Cu)));
                step = step - remaining;
                put_float(rt, object + 4u, float_at(rt, frame.at(0x20u)));
                call_f(rt, ctx, 0x088F6804u, {object, inner}, {remaining});
                put_float(rt, object + 0x10u, float_at(rt, frame.at(0x4u)));
                put_float(rt, inner + 4u, float_at(rt, frame.at(0x8u)));
                put_float(rt, inner + 8u, kept_z);
                call_f(rt, ctx, 0x088F6A74u, {inner}, {seed, spread, float_at(rt, frame.at(0u))});
                call(rt, ctx, 0x088F66F8u, {state + 0x1Cu, inner});
                if (call_f(rt, ctx, 0x088F77F4u, {inner},
                           {std::bit_cast<float>(0x3F666666u), std::bit_cast<float>(0x3F333333u),
                            std::bit_cast<float>(0x3E800000u)})
                        .v0 != 0u) {
                    put(rt, object + 0x100u, word(rt, object + 0x100u) | 0x200u);
                }
                call_f(rt, ctx, 0x088F6A74u, {inner}, {seed, spread, step});
                call_f(rt, ctx, 0x088F6804u, {object, inner}, {step});
                ctx.gpr[2] = call(rt, ctx, 0x088F7B48u, {object, frame.at(0x1Cu), state + 0x1Cu});
                flags = word(rt, object + 0x100u);
                if (ctx.gpr[2] != 0u) {
                    flags |= 0x200u;
                    put(rt, object + 0x100u, flags);
                }
                ctx.gpr[2] = flags & 0x200u;
                if (ctx.gpr[2] != 0u) {
                    const float height = call_f(rt, ctx, 0x088F67C0u, {state + 0x1Cu},
                                                {float_at(rt, object), float_at(rt, object + 8u)}).f0;
                    put_float(rt, object + 4u, height + psp_mul(float_at(rt, object + 0x2Cu), 0.5f));
                }
            }
        }
    }

    // Above the particle's position: the life is over, so bit 8 (0x100) is cleared and comes back in v0.
    if (float_at(rt, state) < float_at(rt, object + 0x30u)) {
        ctx.gpr[2] = word(rt, object + 0x100u) & ~0x100u;
        put(rt, object + 0x100u, ctx.gpr[2]);
    }
}

} // namespace
} // namespace new_batch_main_470
} // namespace gt::game

#define MAIN470(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_470::name, gt::ReturnKind::kind)
MAIN470(0x088F7D54u, func_088F7D54, Word);
MAIN470(0x089FA8B4u, func_089FA8B4, Word);

// ---- from main-session batch 471 (draft 84443d2c06784c553b07aeb25370e2a855ac58fc) ----
// New batch, main session 471: two functions drafted from `tools.disasm`, each replacing an earlier draft that never
// passed the gate.
//
//  - 0x08B7E8D8 (tzset): the TZ string parser. Sketched only in comments by main batch 131, never written. It reads the
//    string through 0x08B807B8, caches a copy, and parses "STD<offset>[DST[<offset>]][,rule[,rule]]" where a rule is
//    "Mm.w.d[/time]", "Jn[/time]" or "n[/time]".
//  - 0x08B907F8 (constructor): re-drafted from the new_batch_main_53.cpp draft the gate rejected (RAM at self+0x8E and
//    +0x4626 differed, 818 bytes in all: the draft's `for (offset = 0x7C; offset <= 0x98; offset += 4)` loop cleared
//    +0x8C after it had been set to 0x00020000, and it wrote 80.0f where the asm's `lui $at, 0x4250` is 52.0f).
//
// Both leave v0 as the original does on every exit, including the exits whose delay-slot load overwrites it (a `blez`
// followed by `lw v0, 0xC($sp)`) and the empty lock/unlock stubs at 0x08B7E8C8 / 0x08B7E8D0, which never write v0.
// Neither is verified: the differential gate runs after this draft.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_471 {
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

u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// The TZ state the parser fills: two 0x1C-byte zone records from 0x08CE11FC (kind byte +0, the M rule's month / week /
// day at +4 / +8 / +0xC, the rule's seconds at +0x10), each record's +0x18 word the zone's offset in seconds, and the two
// name pointers at +0x3C / +0x40 of the block.
constexpr u32 kZoneRecords = 0x08CE11FCu;              // `addiu $v1, $s6, 0x4CFC` (also `[$s6 + 0x4CFC]`)
constexpr u32 kZoneRecord1 = kZoneRecords + 0x1Cu;     // the second record
constexpr u32 kZoneFirstText = kZoneRecords + 0x10u;   // `addiu $s2, $v0, 0x4D0C`: record 0 + 0x10
constexpr u32 kZoneStdOffset = kZoneRecords + 0x18u;   // `sw $t0, 0x18($v0)`
constexpr u32 kZoneDstOffset = kZoneRecords + 0x34u;   // `sw $a2, 0x34($v0)`
constexpr u32 kZoneStdName = 0x08CE1238u;              // `addiu $v0, $a1, 0x4D38`
constexpr u32 kZoneDstName = kZoneStdName + 4u;        // `sw $v0, 0x4($a0)`

// ---- 0x08B7E8D8: tzset ----------------------------------------------------------------------------------------------
//
// a0 is the tag 0x08B35DAC allocates the cached string with. The whole parse happens under the (empty) lock
// 0x08B7E8C8 / unlock 0x08B7E8D0 pair, which write nothing — so every path that ends in the unlock returns whatever v0
// held when the unlock was issued: the `lui` at 0x08B7EDB8 (0x08D70000) when there is no string, the `addiu` making
// 0x08CE1238 when the destination name fails to scan, and the comparison result on the normal path.

// ---- 0x08B907F8: constructor of a 0x46A8-byte object ---------------------------------------------------------------
//
// 0x08AD023C builds the base, then the two vtables (+0 and +0x64), the fixed words at +0x68..+0x8C, one member
// construction per sub-object, and the scalars between them. The two 0x1C38-byte units at +0x608 are built in a loop,
// four 8-byte records at +0x3FEC and four slot tables at +0x4260 clear in loops. The GCC 4.0.4 build keeps the
// uninitialised fields of the arithmetic structs at +0x3FEC/+0x4260 cleared with a fixed-step loop (`addiu`, `sw`,
// `bne`, delay `addiu`): four iterations there, and the two no-op `addiu` countdown loops after them touch nothing.

} // namespace
} // namespace new_batch_main_471
} // namespace gt::game

#define NEW_MAIN471(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_471::name, gt::ReturnKind::kind)

// ---- from main-session batch 473 (draft 3d7a92aec830528da4548d806dcd28bbc78074c3) ----
// Batch 473 (main session): two script-native functions of the Adhoc bridge, structured C from tools.disasm.
// Both are the same body compiled with different constants (descriptor table offsets, argument count, output slot and
// frame size), so the body is written once and parameterised; the two wrappers at the bottom are the originals.
//
// What the body does, from the asm (all offsets are the 0x08C5E4B0 variant's):
//  * It reserves a slot from the script engine (0x08B5C2B0 on the 0x08D77478 table), looks the slot up in the member
//    table at object+0x6C (else 0x08B5A9FC, which throws), reads the entry's descriptor (entry+8) and copies
//    `count` words of it (descriptor+0x48 / descriptor+0x94) into the frame.
//  * 0x08C5C4B4 (a 495-instruction parser, not decompiled yet) gets the two argument pairs (a1/a2), the object, the
//    error-flag word (t0) and the copied table, and returns a pair (v0, v1) plus an index at the frame word a3 points
//    to. The frame slots it writes through a1/a2 are re-stored with the results, as the original does.
//  * The pair is reduced to two "characters" (0xFFFFFFFF = none): if the flag word is zero and both are in the wrong
//    state, the text at table+4*index is walked against the streams (descriptor+0x2C / descriptor+0x64 is copied into
//    the frame again first); otherwise the pair is used directly.
//  * The tail reads one more character from each stream and sets bit 1 of the flag word when the two disagree about
//    being spent, then returns the value pair in v0/v1.
//
// Branches no input reaches: the original's second text walk (0x08C5E8F0-0x08C5EA08) only runs when the second
// strlen of the same text is larger than the first one, i.e. when a callee of the character read in between changed
// the text. It is kept here (it is two stream reads, a matching loop and the stream's scroll/consume operations).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_473 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// Sign-extended low byte, as `seb`.
inline s32 signed_byte(u32 value) { return static_cast<std::int8_t>(value & 0xFFu); }

// One character from a script stream: { object at +0 whose virtual slot 0x24 answers when the cursor is spent,
// cursor at +8, end at +0xC }. The byte is unsigned (`lbu`); -1 means the stream is spent.
u32 stream_byte(Runtime &rt, AllegrexContext &ctx, u32 stream) {
    const u32 cursor = word(rt, stream + 8u);
    if (cursor < word(rt, stream + 0xCu)) return rt.memory().load8(cursor);
    return call_indirect(rt, ctx, word(rt, word(rt, stream) + 0x24u), {stream});
}

struct NativeShape {
    u32 frame_size;    // the original's `addiu $sp, $sp, -N`
    u32 first_table;   // descriptor offset of the copy taken before 0x08C5C4B4
    u32 second_table;  // descriptor offset of the copy taken before the text walk
    u32 count;         // words in both copies (also the parser's argument count, t1)
    u32 output_slot;   // word index in the caller's output array (t1) that receives the parser's index
};

void script_native(Runtime &rt, AllegrexContext &ctx, const NativeShape &shape) {
    const u32 a0 = ctx.gpr[4];
    const u32 pair1 = ctx.gpr[5];
    const u32 pair2 = ctx.gpr[6];
    const u32 object = ctx.gpr[7];
    const u32 flags = ctx.gpr[8];
    const u32 output = ctx.gpr[9];

    GuestFrame frame(ctx, shape.frame_size);
    const u32 table = frame.at(0x1Cu);                                   // `count` argument-descriptor words
    const u32 slot_output = frame.at(shape.frame_size - 0x4Cu);           // 0x54 / 0x64: the caller's t1
    const u32 slot_value = frame.at(shape.frame_size - 0x40u);            // 0x60 / 0x70: the returned v0
    const u32 slot_other = frame.at(shape.frame_size - 0x3Cu);            // 0x64 / 0x74: the returned v1
    const u32 slot_length = frame.at(shape.frame_size - 0x48u);           // 0x58 / 0x68: strlen of the walked text
    const u32 slot_pointer = frame.at(shape.frame_size - 0x50u);          // 0x50 / 0x60: the walk's text cursor

    u32 stream2 = word(rt, pair1);        // A: s6, the second stream
    u32 second_object = word(rt, pair2);  // A: s2, the second pair's object
    u32 value = word(rt, pair1 + 4u);     // A: s5, the first pair's value (later the parser's v0)
    u32 next = word(rt, pair2 + 4u);      // A: s4, the second pair's value

    put(rt, slot_output, output);
    const u32 index = call(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    put(rt, slot_value, 0u);
    put(rt, slot_other, 0u);

    const u32 holder = word(rt, object + 0x6Cu);
    const u32 entries = word(rt, holder + 8u);
    u32 entry = 0u;
    if (index < entries) entry = word(rt, word(rt, holder + 4u) + index * 4u);
    if (index >= entries || entry == 0u) {  // func_08B5A9FC: out-of-range, it does not return
        call(rt, ctx, 0x08B5A9FCu, {object + 0x6Cu});
        return;
    }

    call(rt, ctx, 0x08B64C80u, {object + 0x6Cu});
    const u32 descriptor = word(rt, entry + 8u);
    for (u32 i = 0u; i < shape.count; ++i) {
        put(rt, table + 4u * i, word(rt, descriptor + shape.first_table + 4u * i));
    }
    put(rt, frame.at(0x18u), value);
    put(rt, frame.at(0x14u), stream2);
    put(rt, frame.at(0x10u), next);
    put(rt, frame.at(0x0Cu), second_object);

    // a0/a1/a2: the two pairs and the caller's a0, a3: the parser's index output (frame+0), t0: the copied table
    // (it also writes the index there), t1: the count, t2: the object, t3: the flag word.
    const GuestResult parsed = call_guest(rt, ctx, 0x08C5C4B4u,
        {a0, frame.at(0x14u), frame.at(0x0Cu), frame.at(0u), table, shape.count, object, flags}, {});
    ctx.gpr[2] = parsed.v0;
    ctx.gpr[3] = parsed.v1;

    value = parsed.v0;
    u32 current = parsed.v1;
    put(rt, frame.at(shape.frame_size - 0x60u), parsed.v0);
    put(rt, frame.at(shape.frame_size - 0x5Cu), parsed.v1);
    put(rt, frame.at(0x14u), parsed.v0);
    put(rt, frame.at(0x18u), parsed.v1);

    u32 first = 0u;      // A: s1, a character of the first stream
    u32 s0_value = 0u;   // A: s0, a character of the second one

    if (word(rt, flags) != 0u) {
        first = parsed.v1;
        stream2 = second_object;
        s0_value = next;
    } else {
        if (parsed.v0 == 0u) {
            first = parsed.v1;
            current = 0xFFFFFFFFu;
        } else if (parsed.v1 == 0xFFFFFFFFu) {
            current = stream_byte(rt, ctx, parsed.v0);
            if (current != 0xFFFFFFFFu) {
                first = current;
            } else {
                first = 0xFFFFFFFFu;
                value = 0u;
            }
        } else {
            first = parsed.v1;
            current = parsed.v1;
        }

        // A: s6 becomes 0 here; the second pair (s2/s4) is reduced the same way into s6 and s4.
        stream2 = 0u;
        u32 second = 0xFFFFFFFFu;
        if (second_object != 0u) {
            if (next == 0xFFFFFFFFu) next = stream_byte(rt, ctx, second_object);
            if (next != 0xFFFFFFFFu) {
                stream2 = second_object;
                second = next;
            }
        }

        if ((current == 0xFFFFFFFFu) == (second == 0xFFFFFFFFu)) {
            s0_value = next;
        } else {
            // The pair disagrees: walk the text the parser selected (table+4*index).
            const u32 selected = word(rt, frame.at(0u));
            const u32 text = word(rt, table + 4u * selected);
            const u32 length = call(rt, ctx, 0x08B35F60u, {text});
            const u32 walker = word(rt, entry + 8u);
            for (u32 i = 0u; i < shape.count; ++i) {
                put(rt, table + 4u * i, word(rt, walker + shape.second_table + 4u * i));
            }
            const u32 text2 = word(rt, table + 4u * selected);
            const s32 terminator = static_cast<std::int8_t>(rt.memory().load8(text2 + length));
            u32 expected = 0xFFFFFFFFu;  // a1 = seb(s1), or -1 when there is no first stream
            if (value != 0u) {
                if (first == 0xFFFFFFFFu) {
                    first = stream_byte(rt, ctx, value);
                    if (first != 0xFFFFFFFFu) expected = static_cast<u32>(signed_byte(first));
                } else {
                    expected = static_cast<u32>(static_cast<s32>(signed_byte(first)));
                }
            }
            if (static_cast<u32>(terminator) == expected) {
                // The terminator matches: strlen of the same text, then the walk below (which runs only if the text
                // grew in between), then `s1 = s0; s0 = s2`.
                const u32 length2 = call(rt, ctx, 0x08B35F60u, {text2});
                put(rt, slot_length, length2);
                u32 walk_s0 = first;   // A: s0 = s1
                u32 walk_s2 = next;    // A: s2 = s4
                u32 counter = length;  // A: s3 = fp
                if (length < length2) {
                    u32 w_s0 = first;
                    u32 w_s1 = first;
                    u32 w_s2 = next;
                    u32 w_s3 = length;
                    u32 w_s5 = value;
                    u32 w_s6 = stream2;
                    u32 cursor = text2 + length;
                    put(rt, slot_pointer, cursor);
                    for (;;) {
                        // One character from each stream (A: s5/s0 and s6/s2).
                        if (w_s5 == 0u) {
                            w_s1 = w_s0;
                            w_s0 = 0xFFFFFFFFu;
                        } else {
                            w_s1 = w_s0;
                            if (w_s0 == 0xFFFFFFFFu) {
                                w_s0 = stream_byte(rt, ctx, w_s5);
                                if (w_s0 != 0xFFFFFFFFu) {
                                    w_s1 = w_s0;
                                } else {
                                    w_s1 = 0xFFFFFFFFu;
                                    w_s5 = 0u;
                                }
                            }
                        }
                        u32 probe = 0xFFFFFFFFu;  // v0 = value+1 below; 0 = no second character
                        if (w_s6 != 0u) {
                            if (w_s2 == 0xFFFFFFFFu) {
                                w_s2 = stream_byte(rt, ctx, w_s6);
                                probe = w_s2;
                                if (w_s2 == 0xFFFFFFFFu) w_s6 = 0u;
                            } else {
                                probe = w_s2;
                            }
                        }
                        const bool first_spent = w_s0 == 0xFFFFFFFFu;
                        probe += 1u;
                        w_s0 = w_s1;
                        if (first_spent == (probe == 0u)) break;  // both streams agree: done
                        // Compare the text's byte with the first stream's character.
                        const s32 text_byte = static_cast<std::int8_t>(rt.memory().load8(word(rt, slot_pointer)));
                        u32 expect = 0xFFFFFFFFu;
                        if (w_s5 != 0u) {
                            if (w_s1 == 0xFFFFFFFFu) {
                                const u32 fetched = stream_byte(rt, ctx, w_s5);
                                if (fetched != 0xFFFFFFFFu) {
                                    w_s0 = fetched;
                                    expect = static_cast<u32>(signed_byte(fetched));
                                } else {
                                    w_s5 = 0u;
                                }
                            } else {
                                expect = static_cast<u32>(signed_byte(w_s1));
                            }
                        }
                        if (static_cast<u32>(text_byte) != expect) break;
                        // Equal: consume one character of the first stream and advance the text cursor.
                        if (w_s5 != 0u) {
                            const u32 at = word(rt, w_s5 + 8u);
                            if (at < word(rt, w_s5 + 0xCu)) {
                                put(rt, w_s5 + 8u, at + 1u);
                            } else {
                                call_indirect(rt, ctx, word(rt, word(rt, w_s5) + 0x28u), {w_s5});
                            }
                            w_s0 = 0xFFFFFFFFu;
                        }
                        w_s3 += 1u;
                        cursor = word(rt, slot_pointer) + 1u;
                        put(rt, slot_pointer, cursor);
                        if (word(rt, slot_length) != w_s3) continue;
                        break;
                    }
                    walk_s0 = w_s0;
                    walk_s2 = w_s2;
                    counter = w_s3;
                }
                if (word(rt, slot_length) != counter) put(rt, flags, word(rt, flags) | 4u);
                first = walk_s0;
                s0_value = walk_s2;
            } else {
                s0_value = next;
            }
        }
    }

    // Tail: the parser's index goes to the caller's output array when no flag is set.
    if (word(rt, flags) == 0u) put(rt, word(rt, slot_output) + 4u * shape.output_slot, word(rt, frame.at(0u)));

    // One more character from the first stream, then from the second one; bit 1 says the two disagree.
    u32 fetched = 0xFFFFFFFFu;
    if (value != 0u) {
        if (first == 0xFFFFFFFFu) {
            fetched = stream_byte(rt, ctx, value);
            if (fetched != 0xFFFFFFFFu) {
                first = fetched;
            } else {
                first = 0xFFFFFFFFu;
                value = 0u;
            }
        } else {
            fetched = first;
        }
    }
    if (stream2 == 0u) {
        s0_value = 0xFFFFFFFFu;
    } else if (s0_value == 0xFFFFFFFFu) {
        s0_value = stream_byte(rt, ctx, stream2);
    }
    if (fetched != 0xFFFFFFFFu) {
        if (s0_value != 0xFFFFFFFFu) put(rt, flags, word(rt, flags) | 2u);
    } else if (s0_value == 0xFFFFFFFFu) {
        put(rt, flags, word(rt, flags) | 2u);
    }

    put(rt, slot_value, value);
    put(rt, slot_other, first);
    ctx.gpr[2] = word(rt, slot_value);
    ctx.gpr[3] = word(rt, slot_other);
}

} // namespace

// 0x08C5E4B0: descriptor tables at +0x48 and +0x2C, 7 arguments, the index goes to output word 6.
void func_08C5E4B0(Runtime &rt, AllegrexContext &ctx) {
    constexpr NativeShape shape{0xA0u, 0x48u, 0x2Cu, 7u, 6u};
    script_native(rt, ctx, shape);
}

// 0x08C5EB14: the same body with descriptor tables at +0x94 and +0x64, 12 arguments, output word 4.
void func_08C5EB14(Runtime &rt, AllegrexContext &ctx) {
    constexpr NativeShape shape{0xB0u, 0x94u, 0x64u, 0xCu, 4u};
    script_native(rt, ctx, shape);
}

} // namespace new_batch_main_473
} // namespace gt::game

#define MAIN473(address, name) GT_DECOMP(address, gt::game::new_batch_main_473::name, gt::ReturnKind::DoubleWord)
MAIN473(0x08C5E4B0u, func_08C5E4B0);
MAIN473(0x08C5EB14u, func_08C5EB14);

// ---- from main-session batch 476 (draft 7b7ff57be26dfb55505faa64da0850b73228d4f3) ----
// New batch, main session 476: a function drafted before that mismatched the original in the synthetic gate (the four words it
// writes to its second argument differed in their top byte only: the draft's final value was built by a different sequence of
// operations). Written by hand from `tools/disasm`, structured C. Drafted unverified: run the four audits (frame_audit,
// literal_check, sp_loads, arg_reads) and the gate before registering.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_476 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// The two words the object's vector helpers hand back in $v0 / $v1: an operand pair — a scalar (or a pointer to one) in `first`
// and the vector the helper applies it to in `second` — which the caller parks in its frame and passes on by address.
struct Pair {
    u32 first;
    u32 second;
};

// A guest call that leaves the callee's v0 / v1 / f0 in the registers like the original: the helpers below write only some of
// these, and a callee that sets no v0 hands the previous one on (call_guest starts it with the caller's).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
Pair pair_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
               std::initializer_list<float> floats = {}) {
    const GuestResult result = call_keep(rt, ctx, target, arguments, floats);
    return {result.v0, result.v1};
}
void park(Runtime &rt, u32 at, Pair pair) {
    put(rt, at, pair.first);
    put(rt, at + 4u, pair.second);
}

// The quaternion product the compiler inlines four times (x, y, z, w at +0, +4, +8, +0xC): `out` = a * b, one multiply and one
// add/sub per instruction in the asm's own order — the rounding of each step is part of the result.
void quat_product(Runtime &rt, u32 out, u32 a, u32 b) {
    const float a0 = float_at(rt, a), a1 = float_at(rt, a + 4u), a2 = float_at(rt, a + 8u), a3 = float_at(rt, a + 0xCu);
    const float b0 = float_at(rt, b), b1 = float_at(rt, b + 4u), b2 = float_at(rt, b + 8u), b3 = float_at(rt, b + 0xCu);
    const float t10 = psp_mul(a0, b2), t15 = psp_mul(a0, b0), t14 = psp_mul(a2, b1), t11 = psp_mul(a1, b0);
    float x = psp_mul(a1, b2);  // f2
    float w = psp_mul(a3, b3);  // f3
    float z = psp_mul(a2, b0);  // f1
    float y = psp_mul(a0, b1);  // f0
    x = x - t14;
    const float t4 = psp_mul(a0, b3);
    w = w - t15;
    y = y - t11;
    z = z - t10;
    const float t10b = psp_mul(a1, b1);
    const float t5 = psp_mul(a1, b3);
    const float t6 = psp_mul(a2, b3);
    const float t8 = psp_mul(a3, b0);
    const float t7 = psp_mul(a2, b2);
    const float t9 = psp_mul(a3, b1);
    w = w - t10b;
    const float t13 = psp_mul(a3, b2);
    x = x + t4;
    z = z + t5;
    y = y + t6;
    w = w - t7;
    x = x + t8;
    z = z + t9;
    y = y + t13;
    put_float(rt, out + 0xCu, w);
    put_float(rt, out, x);
    put_float(rt, out + 4u, z);
    put_float(rt, out + 8u, y);
}

// 0x08AFED50 (a0 = object, a1 = quaternion output, a2 = vec3 output, f12 = an angle): nothing when the float at +0x60 of the
// object's +0xD8 member is zero (v0 = that member). Otherwise the vec3 out receives vec3(a0 + 0x20) + angle * vec3(a0 + 0x38) and
// the quaternion goes through four stages: each one scales the vec4 {a0[0x50..0x58], 0} by 0.5 and multiplies it into the quaternion
// of the previous stage, adds angle/2 (the full angle at the third) times that to `a0` read as a quaternion, normalizes, builds the
// matrix pair (0x08AFE3F8, then 0x08C45E2C with a0 + 0x44) and puts the first three floats of the product back into the vec4; the
// weights 1, 2, 2, 1 and the angle/6 confirm the four stages as the slopes of a fourth-order step. a1 receives the normalized sum.
// Branches: none after the first test; the early return leaves v0 = the +0xD8 member.

} // namespace
} // namespace new_batch_main_476
} // namespace gt::game

#define NEW_MAIN476(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_476::name, gt::ReturnKind::kind)

