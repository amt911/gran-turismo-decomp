// New batch main 321 (main session): one hand-written function from `tools/disasm` alone. Draft batch, not verified by
// the differential gate yet — the synthetic gate has to compare it (and its sabotage be pinned on it) before it counts.
//
// 0x08C437F8: the interpreter of one byte-coded record of a display list. The caller (0x08C44434) walks a list of
// records; each call reads the record's opcode byte through the cursor word *t0 and runs it:
//   a0 = self, the object whose +0x38 is an array of 0x30-byte entries (opcodes 3, 4, 59 and 60 call 0x08AF8624
//        with one entry of it),
//   a1 = an object whose first word those array opcodes pass on as the call's second argument,
//   a2 = an index (the asm moves it to a1 at entry; no opcode of this function reads it afterwards),
//   a3 = the context record: +4 is the output object (its vtable slots 0x10/0x14/0x18 take a byte, an object and the
//        spacing), +0xC a table of 4-byte entries the table opcodes index, +0x28 a flag that skips the block check,
//   t0 = the word holding the cursor into the byte stream, t1 = the mode the 10000/10001/10002 rows compare.
// The opcode dispatch is the jump table at 0x08CD75C8 (0x49 entries). Every opcode stores the advanced cursor and
// answers 1 to continue; opcode 0 answers 0, which ends the caller's loop. The output opcodes hand the graphics
// library's emitters (0x08B55FB0..0x08B56A00, each a GE command block) three conventions of float arguments: three
// big-endian stream words as $f12-$f14, four as $f12-$f15, or the floats of the table entry
// `word(a3+0xC) + 4*be16(+1)`. Opcode 8 scales the float at +0x0D by 0x08B5420C's answer and by 1000 and passes it as
// the spacing. The case labels are decimal so `tools.literal_check` sees no opcode value as a constant (no instruction
// of the function holds one: only the jump table's index does).
//
// Register note: the four opcodes that call through the context object's vtable (5, 6, 7, 8) leave a2 at the entry
// value word(a3+0xC) and t0 at self, as the asm does; everything else they see is the callee's leftovers in the
// original and this draft's own context, as in every batch file (the harness compares v0, the saved registers and RAM,
// never the caller-saved temporaries).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_321 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A call whose only arguments are floats in $f12-$f15 (the GE command emitters).
void call_floats(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
}
// A call that takes one value in $f12 (0x08AF826C, the spacing's size class).
u32 call_float(Runtime &rt, AllegrexContext &ctx, u32 target, float value) {
    const GuestResult result = call_guest(rt, ctx, target, {}, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}

// The stream's 16-bit and 32-bit values are built byte by byte big-endian (`lbu` + shifts + adds), and their float
// form goes through `mtc1`.
u32 big_endian16(Runtime &rt, u32 address) {
    return (static_cast<u32>(rt.memory().load8(address)) << 8) | static_cast<u32>(rt.memory().load8(address + 1u));
}
u32 big_endian32(Runtime &rt, u32 address) {
    return (static_cast<u32>(rt.memory().load8(address)) << 24) |
           (static_cast<u32>(rt.memory().load8(address + 1u)) << 16) |
           (static_cast<u32>(rt.memory().load8(address + 2u)) << 8) |
           static_cast<u32>(rt.memory().load8(address + 3u));
}
float stream_float(Runtime &rt, u32 address) { return std::bit_cast<float>(big_endian32(rt, address)); }
s32 signed_half(u32 value) { return static_cast<std::int16_t>(value); }

// 0x08C437F8 (a0 = self, a1 = object, a2 = index, a3 = context, t0 = cursor word, t1 = mode): one display-list record.
void func_08C437F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source_object = ctx.gpr[5];
    const u32 context = ctx.gpr[7];
    const u32 cursor_owner = ctx.gpr[8];
    const u32 mode = ctx.gpr[9];

    GuestFrame frame(ctx, 0x40u);
    const u32 start = word(rt, cursor_owner);            // lw s0, 0(t0)
    const u32 context_table = word(rt, context + 0xCu);  // lw a2, 0xC(a3)
    ctx.gpr[8] = self;                                   // addu t0, a0
    ctx.gpr[6] = context_table;                          // the a2 the vtable calls that set none read
    put(rt, cursor_owner, start + 1u);                   // the delay slot of the range check

    const u32 command = rt.memory().load8(start);
    if (command >= 0x49u) {  // sltiu v0, v1, 0x49
        ctx.gpr[2] = 1u;
        return;
    }

    // Every opcode's exit: the cursor it stored (a `sw` before or after its call) and the answer 1 (`addiu a2, zero, 1`).
    const auto finish = [&](u32 next) {
        put(rt, cursor_owner, next);
        ctx.gpr[2] = 1u;
    };
    // The array opcodes' first argument: entry `index` of the array of 48-byte entries at self+0x38 (the asm's
    // (i<<6)-(i<<4), read through its +0x38 only in these opcodes).
    const auto array_entry = [&](u32 index) { return word(rt, self + 0x38u) + index * 48u; };
    // The table opcodes' entry address: word(a3+0xC) + 4 * the stream's 16-bit index at +1.
    const auto table_entry = [&]() { return context_table + (big_endian16(rt, start + 1u) << 2); };

    switch (command) {
    case 0:  // end of the block: the caller's loop stops (the only exit that answers 0)
        ctx.gpr[2] = 0u;
        return;

    case 1:  // nothing to do (the cursor already points past the opcode)
    case 12:
    case 24:
    case 25:
    case 27:
    case 28:
    case 30:
    case 31:
    case 32:
    case 33:
    case 35:
    case 36:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 44:
    case 48:
    case 61:
    case 63:
    case 64:
    case 70:
    case 71:
        ctx.gpr[2] = 1u;
        return;

    case 2:  // 0x08AFA208(self, word(a1), 1, be16(+1), context), five arguments
        call(rt, ctx, 0x08AFA208u, {self, word(rt, source_object), 1u, big_endian16(rt, start + 1u), context});
        finish(start + 3u);
        return;

    case 3:  // the array entry of the byte index at +1, word(a1) beside it
        put(rt, cursor_owner, start + 2u);
        call(rt, ctx, 0x08AF8624u, {array_entry(static_cast<u32>(rt.memory().load8(start + 1u))),
                                    word(rt, source_object)});
        ctx.gpr[2] = 1u;
        return;

    case 4:  // the same call with the 16-bit index at +1 (three bytes of record)
        put(rt, cursor_owner, start + 3u);
        call(rt, ctx, 0x08AF8624u, {array_entry(big_endian16(rt, start + 1u)), word(rt, source_object)});
        ctx.gpr[2] = 1u;
        return;

    case 5: {
        // A 16-bit code from +1. 10000/10001/10002 pick a row count from the mode and the tables at 0x08D472B0 /
        // 0x08D47264; any other code asks the context object's slot 0x10, with the code in a1. The count byte at +3
        // caps the rows: fewer rows advance 2*rows and then read a 16-bit relative displacement, otherwise 2*count.
        const s32 code = signed_half(big_endian16(rt, start + 1u));
        const u32 count = rt.memory().load8(start + 3u);
        put(rt, cursor_owner, start + 4u);  // the asm also stores +3 just before; nothing runs in between
        u32 rows;
        if (code < 10000) {
            const u32 object = word(rt, context + 4u);
            rows = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x10u), {object, static_cast<u32>(code)});
        } else if (code == 10000) {
            rows = word(rt, 0x08D472B0u) == 1u ? 1u : (mode == 5u ? 2u : 0u);
        } else if (code == 10001) {
            rows = mode == 1u || mode == 4u ? 1u : (mode == 2u ? 2u : 0u);
        } else if (code == 10002) {
            rows = word(rt, 0x08D47264u + 4u) == 0u ? 1u : (word(rt, 0x08D47264u) == 1u ? 2u : 0u);
        } else {
            rows = 0u;
        }
        const u32 cursor = word(rt, cursor_owner);  // lw v1, 0(s3)
        if (static_cast<s32>(rows) < static_cast<s32>(count)) {
            const u32 at = cursor + (rows << 1);
            put(rt, cursor_owner, at);
            finish(at + 2u + static_cast<u32>(signed_half(big_endian16(rt, at))));
            return;
        }
        finish(cursor + (count << 1));
        return;
    }

    case 6: {  // the byte at +1 to the context object's slot 0x10
        const u32 object = word(rt, context + 4u);
        put(rt, cursor_owner, start + 2u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x10u),
                      {object, static_cast<u32>(rt.memory().load8(start + 1u))});
        ctx.gpr[2] = 1u;
        return;
    }

    case 7: {  // the same with the signed 16-bit value at +1 (the delay slot's `seh` sign-extends it)
        const u32 object = word(rt, context + 4u);
        const s32 value = signed_half(big_endian16(rt, start + 1u));
        put(rt, cursor_owner, start + 3u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x10u), {object, static_cast<u32>(value)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 8: {
        // The 12-byte block at +1 and the float at +0x0D. 0x08B5420C(block, word(0x08CE0A08)) scales the float, which
        // becomes the spacing ($f12) of the output call at the context object's slot 0x18 — or, when that object is
        // null, of 0x08AF826C, whose answer is the index into the byte at +0x11 (clamped up to count-1). The block is
        // built at sp only when the object's slot 0x14 answers null.
        float spacing = 0.0f;
        if (rt.memory().load8(0x08CE0A0Du) != 0u) {
            u32 source = 0u;
            const u32 object = word(rt, context + 4u);
            if (object != 0u) source = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x14u), {object});
            if (source == 0u) {
                put(rt, frame.at(0u), big_endian32(rt, start + 1u));
                put(rt, frame.at(4u), big_endian32(rt, start + 5u));
                put(rt, frame.at(8u), big_endian32(rt, start + 9u));
                source = frame.at(0u);
            }
            const float value = stream_float(rt, start + 0xDu);
            const float scale = call_guest(rt, ctx, 0x08B5420Cu, {source, word(rt, 0x08CE0A08u)}, {}).f0;
            spacing = psp_mul(psp_mul(value, scale), 1000.0f);
        }
        const u32 next = word(rt, cursor_owner) + 0x10u;
        put(rt, cursor_owner, next);
        const u32 object = word(rt, context + 4u);  // read again, after the calls above
        u32 index;
        if (object != 0u) {
            index = call_indirect(rt, ctx, word(rt, word(rt, object) + 0x18u), {object}, {spacing}).v0;
        } else {
            index = call_float(rt, ctx, 0x08AF826Cu, spacing);
        }
        const u32 count = rt.memory().load8(next);
        const s32 limit = static_cast<s32>(count) - 1;
        if (static_cast<s32>(index) < limit) index = static_cast<u32>(limit);  // movz v1, count-1, slt
        const u32 at = next + 1u + (index << 1);
        put(rt, cursor_owner, at);
        finish(at + 2u + static_cast<u32>(signed_half(big_endian16(rt, at))));
        return;
    }

    case 9:  // a byte displacement after the opcode
        finish(start + 2u + static_cast<u32>(rt.memory().load8(start + 1u)));
        return;

    case 10:  // a signed 16-bit displacement
        finish(start + 3u + static_cast<u32>(signed_half(big_endian16(rt, start + 1u))));
        return;

    case 11: {
        // A run of `count` 12-byte entries right after the count byte. When the context's flag +0x28 bit 0 is clear
        // and 0x08B543B4(count, start+2) answers 0, a signed 16-bit displacement follows the run.
        const u32 count = rt.memory().load8(start + 1u);
        const u32 cursor = start + 2u + count * 12u;
        put(rt, cursor_owner, cursor);
        if ((word(rt, context + 0x28u) & 1u) == 0u && call(rt, ctx, 0x08B543B4u, {count, start + 2u}) == 0u) {
            const u32 at = word(rt, cursor_owner);
            finish(at + 2u + static_cast<u32>(signed_half(big_endian16(rt, at))));
            return;
        }
        finish(cursor + 2u);
        return;
    }

    case 13:  // the byte at +1 to 0x08B56A00 (a GE command taking its two words from a1)
        put(rt, cursor_owner, start + 2u);
        call(rt, ctx, 0x08B56A00u, {static_cast<u32>(rt.memory().load8(start + 1u))});
        ctx.gpr[2] = 1u;
        return;

    case 14:  // 0x08B569A0: a GE state command, no record data
        call(rt, ctx, 0x08B569A0u);
        ctx.gpr[2] = 1u;
        return;

    case 15:  // 0x08B56940: ditto
        call(rt, ctx, 0x08B56940u);
        ctx.gpr[2] = 1u;
        return;

    case 16:  // 0x08B568DC(start+1), then the cursor jumps 0x40
        call(rt, ctx, 0x08B568DCu, {start + 1u});
        finish(word(rt, cursor_owner) + 0x40u);
        return;

    case 17:  // 0x08B565F8(start+1), then the cursor jumps 0x40
        call(rt, ctx, 0x08B565F8u, {start + 1u});
        finish(word(rt, cursor_owner) + 0x40u);
        return;

    case 18:  // three stream floats at +1, +5, +9 -> 0x08B56364
        put(rt, cursor_owner, start + 0xDu);
        call_floats(rt, ctx, 0x08B56364u,
                    {stream_float(rt, start + 1u), stream_float(rt, start + 5u), stream_float(rt, start + 9u)});
        ctx.gpr[2] = 1u;
        return;

    case 19:  // the same three floats -> 0x08B562E0
        put(rt, cursor_owner, start + 0xDu);
        call_floats(rt, ctx, 0x08B562E0u,
                    {stream_float(rt, start + 1u), stream_float(rt, start + 5u), stream_float(rt, start + 9u)});
        ctx.gpr[2] = 1u;
        return;

    case 20:  // four stream floats at +1, +5, +9, +0xD -> 0x08B56250 ($f12-$f15)
        put(rt, cursor_owner, start + 0x11u);
        call_floats(rt, ctx, 0x08B56250u,
                    {stream_float(rt, start + 1u), stream_float(rt, start + 5u), stream_float(rt, start + 9u),
                     stream_float(rt, start + 0xDu)});
        ctx.gpr[2] = 1u;
        return;

    case 21:  // one stream float at +1 -> 0x08B56128
        put(rt, cursor_owner, start + 5u);
        call_floats(rt, ctx, 0x08B56128u, {stream_float(rt, start + 1u)});
        ctx.gpr[2] = 1u;
        return;

    case 22:  // one stream float at +1 -> 0x08B5606C
        put(rt, cursor_owner, start + 5u);
        call_floats(rt, ctx, 0x08B5606Cu, {stream_float(rt, start + 1u)});
        ctx.gpr[2] = 1u;
        return;

    case 23:  // one stream float at +1 -> 0x08B55FB0
        put(rt, cursor_owner, start + 5u);
        call_floats(rt, ctx, 0x08B55FB0u, {stream_float(rt, start + 1u)});
        ctx.gpr[2] = 1u;
        return;

    case 26:  // the cursor jumps two bytes
    case 34:
    case 69:
        finish(start + 2u);
        return;

    case 29:  // the cursor jumps three bytes
    case 53:
    case 65:
        finish(start + 3u);
        return;

    case 37:  // the cursor jumps nine bytes
    case 57:
    case 58:
        finish(start + 9u);
        return;

    case 43:  // the cursor jumps five bytes
    case 66:
    case 67:
        finish(start + 5u);
        return;

    case 45: {  // the table entry of the 16-bit index at +1, as a pointer -> 0x08B565F8
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call(rt, ctx, 0x08B565F8u, {entry});
        ctx.gpr[2] = 1u;
        return;
    }

    case 46: {  // three floats of the table entry -> 0x08B56364
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call_floats(rt, ctx, 0x08B56364u,
                    {float_at(rt, entry), float_at(rt, entry + 4u), float_at(rt, entry + 8u)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 47: {  // three floats of the table entry -> 0x08B562E0
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call_floats(rt, ctx, 0x08B562E0u,
                    {float_at(rt, entry), float_at(rt, entry + 4u), float_at(rt, entry + 8u)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 49: {  // four floats of the table entry -> 0x08B56250
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call_floats(rt, ctx, 0x08B56250u,
                    {float_at(rt, entry), float_at(rt, entry + 4u), float_at(rt, entry + 8u),
                     float_at(rt, entry + 0xCu)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 50: {  // the table entry's first float -> 0x08B56128
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call_floats(rt, ctx, 0x08B56128u, {float_at(rt, entry)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 51: {  // the table entry's first float -> 0x08B5606C
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call_floats(rt, ctx, 0x08B5606Cu, {float_at(rt, entry)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 52: {  // the table entry's first float -> 0x08B55FB0
        const u32 entry = table_entry();
        put(rt, cursor_owner, start + 3u);
        call_floats(rt, ctx, 0x08B55FB0u, {float_at(rt, entry)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 54: {
        // A table entry word selects one of `count` (the byte at +3) two-byte displacements after them: a negative
        // word, or one not below the count, jumps past all of them (`start+4 + 2*count`); otherwise the word's own
        // displacement is read and added.
        const u32 entry = table_entry();
        const u32 count = rt.memory().load8(start + 3u);
        const s32 rows = static_cast<s32>(word(rt, entry));
        put(rt, cursor_owner, start + 4u);
        if (rows >= 0 && rows < static_cast<s32>(count)) {
            const u32 at = start + 4u + static_cast<u32>(rows) * 2u;
            put(rt, cursor_owner, at);
            finish(at + 2u + static_cast<u32>(signed_half(big_endian16(rt, at))));
            return;
        }
        finish(start + 4u + count * 2u);
        return;
    }

    case 55:  // the cursor jumps 0x11
    case 56:
        finish(start + 0x11u);
        return;

    case 59:  // the array entry of the byte index at +1, three bytes of record
        put(rt, cursor_owner, start + 3u);
        call(rt, ctx, 0x08AF8624u, {array_entry(static_cast<u32>(rt.memory().load8(start + 1u))),
                                    word(rt, source_object)});
        ctx.gpr[2] = 1u;
        return;

    case 60:  // the same with the 16-bit index at +1, five bytes of record
        put(rt, cursor_owner, start + 5u);
        call(rt, ctx, 0x08AF8624u, {array_entry(big_endian16(rt, start + 1u)), word(rt, source_object)});
        ctx.gpr[2] = 1u;
        return;

    case 62:  // 0x08B569A0, then the cursor jumps two bytes
        call(rt, ctx, 0x08B569A0u);
        finish(word(rt, cursor_owner) + 2u);
        return;

    case 68: {
        // Two blocks of three stream floats: the first at +1 goes to 0x08B56364, the second at +0xD to 0x08B562E0.
        put(rt, cursor_owner, start + 0xDu);
        call_floats(rt, ctx, 0x08B56364u,
                    {stream_float(rt, start + 1u), stream_float(rt, start + 5u), stream_float(rt, start + 9u)});
        const u32 second = word(rt, cursor_owner);  // start + 0xD, as the asm reloads it
        put(rt, cursor_owner, second + 0xCu);
        call_floats(rt, ctx, 0x08B562E0u,
                    {stream_float(rt, second + 1u), stream_float(rt, second + 5u), stream_float(rt, second + 9u)});
        ctx.gpr[2] = 1u;
        return;
    }

    case 72:  // the cursor jumps four bytes
        finish(start + 4u);
        return;
    }
}
} // namespace
} // namespace new_batch_main_321
} // namespace gt::game

#define NEWMAIN321(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_321::name, gt::ReturnKind::kind)
NEWMAIN321(0x08C437F8u, func_08C437F8, Word);
