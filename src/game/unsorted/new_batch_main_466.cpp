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
