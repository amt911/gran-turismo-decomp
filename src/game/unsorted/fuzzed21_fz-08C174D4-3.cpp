// New batch 128 (main session): functions emitted by the recompiler that no src/ file defines or
// registers. Written by hand from `tools/disasm` as structured C; this is a draft batch, not yet
// verified by the differential gate.
//
// Audits: frame_audit 0 wrong; literal_check clean (0x1F of func_08AFDCD8 is the mask `ext ...,25,5`
// implies); sp_loads lists two real stack loads and both are modelled — func_08A4E198's
// `lw s3,0(sp)` (the length slot 0x08A4DF6C writes) and func_08AFDCD8's `lw s6,0x168(sp)` (the third
// stack argument); arg_reads clean.
//
// The helpers below cover the shapes this batch repeats: a guest call that returns v0 (the batch
// files' convention), one that also hands back the callee's v1/f0 (several bodies here store a
// caller-saved register after a call, which is the callee's value), the compiler's virtual call
// (`lw v1, 0(a0); lw v0, off(v1); jalr v0`), and the sret store-and-release tail.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_128_f21 {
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
// A guest call that leaves v0/v1/f0 as the callee left them: a callee that never writes v0 hands the
// previous one on, and a body that stores v1 after the call stores the callee's v1.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The same with float arguments (f12-f15).
GuestResult call_keepf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// The compiler's virtual call: v1 = the vtable (object[0]), v0 = vtable[offset], a0 = `arguments`.
// v0/v1 stay the callee's afterwards; a callee that never writes v0 returns the target, as the
// original's `jalr v0` does.
GuestResult call_method(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                        std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    return call_keep(rt, ctx, function, arguments);
}
// The sret tail the stringbuilder-shaped bodies share: when the destination is not the temporary,
// move the constructed value there (the delay slot of the release call reads it), then release the
// temporary; v0 is the release's result, as the asm leaves it.
void release_result(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 temporary) {
    if (destination != temporary) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// 0x088CCE44 (a0 = state object, a1 = object whose +0x18 method is called, a2 = id, a3 = mode,
// t0 = argument for 0x088CB7F0/0x088CC988, t1 = object stepped through its +0x20 method). Copies the
// +0x2C/+0x30 slots, then walks the float window at +0x5E0..+0x5E8 one entry of a 40-byte-stride
// array up or down and queues the new entry through 0x088CC988; ends in a tail call of 0x08B3457C.
// v0 of every exit is what the asm leaves there: untouched when +0x63C is null, the call's result
// otherwise.

// 0x089EE49C (a0 = object, a1 = object with a vtable at +0x0). Builds three stack objects through
// 0x089E4BB8, asks the a1 object for a context (0x08A06E94) and calls its +0x108 method, releases
// each stack object whose virtual +0x28 says it is done, then dispatches on the int at +0x22C into
// one of four value writers; the tail releases the three objects and leaves v0 as the last release's.

// One 44-byte (11-word) element: two words, eight floats at +8..+0x24, a word at +0x28. The copies
// below repeat `*dst = *src` field by field, as the original's inlined assignment does.
void copy_element(Runtime &rt, u32 dst, u32 src) {
    const u32 w0 = word(rt, src);
    const u32 w1 = word(rt, src + 4u);
    put(rt, dst, w0);
    put(rt, dst + 4u, w1);
    for (u32 offset = 8u; offset <= 0x24u; offset += 4u) put_float(rt, dst + offset, float_at(rt, src + offset));
    put(rt, dst + 0x28u, word(rt, src + 0x28u));
}

// 0x08C174D4 (a0 = array, a1 = hole index, a2 = length, a3 = the value to put back, t0 = comparator
// object). The libstdc++ heap-repair shape: walk the hole down to its larger child (the comparison
// function at 0x08A15D54 takes two element pointers), taking the last even node when the length ends
// on one, then copy the value into a stack temporary and hand everything to 0x08C16480
// (__push_heap), releasing the temporary's vector. v0 is the deallocation's result, or the byte count
// when nothing was allocated.
void func_08C174D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 hole_index = ctx.gpr[5];
    const u32 length = ctx.gpr[6];
    const u32 value = ctx.gpr[7];
    const u32 comparator = ctx.gpr[8];
    GuestFrame frame(ctx, 0xB0u);

    u32 hole = hole_index;
    u32 child = 2u * hole + 2u;
    while (static_cast<s32>(child) < static_cast<s32>(length)) {
        u32 candidate = child - 1u;
        // A non-zero answer keeps the left child (child - 1); zero takes the right one.
        if (call(rt, ctx, 0x08A15D54u, {comparator, first + child * 44u, first + candidate * 44u}) == 0u)
            candidate = child;
        copy_element(rt, first + hole * 44u, first + candidate * 44u);
        hole = candidate;
        child = 2u * hole + 2u;
    }
    if (child == length) {
        copy_element(rt, first + hole * 44u, first + (length - 1u) * 44u);
        hole = length - 1u;
    }

    // The value and the comparator, copied onto the frame (the value at +4, the comparator at +0x30
    // and its second half at +0x44).
    const float value_tail_1 = float_at(rt, value + 0x14u);
    const float value_tail_2 = float_at(rt, value + 0x20u);
    const float value_tail_3 = float_at(rt, value + 0x24u);
    const u32 value_word = word(rt, value + 0x28u);
    const u32 comparand_0 = word(rt, comparator);
    const std::uint8_t comparator_16 = rt.memory().load8(comparator + 0x10u);
    const float comparand_1 = float_at(rt, comparator + 4u);
    const float comparand_2 = float_at(rt, comparator + 8u);
    const float comparand_3 = float_at(rt, comparator + 0xCu);
    const float value_1 = float_at(rt, value + 0xCu);
    const float value_2 = float_at(rt, value + 0x10u);
    const float value_4 = float_at(rt, value + 0x1Cu);
    const float value_0 = float_at(rt, value + 8u);
    const float value_3 = float_at(rt, value + 0x18u);
    const u32 value_first = word(rt, value);
    const u32 value_second = word(rt, value + 4u);

    put_float(rt, frame.at(0x18u), value_tail_1);
    put_float(rt, frame.at(0x24u), value_tail_2);
    put_float(rt, frame.at(0x28u), value_tail_3);
    put(rt, frame.at(0x2Cu), value_word);
    put(rt, frame.at(0x30u), comparand_0);
    rt.memory().store8(frame.at(0x40u), comparator_16);
    put(rt, frame.at(0x04u), value_first);
    put(rt, frame.at(0x08u), value_second);
    put_float(rt, frame.at(0x0Cu), value_0);
    put_float(rt, frame.at(0x10u), value_1);
    put_float(rt, frame.at(0x14u), value_2);
    put_float(rt, frame.at(0x1Cu), value_3);
    put_float(rt, frame.at(0x20u), value_4);
    put_float(rt, frame.at(0x34u), comparand_1);
    put_float(rt, frame.at(0x38u), comparand_2);
    put_float(rt, frame.at(0x3Cu), comparand_3);
    rt.memory().store8(frame.at(0x41u), rt.memory().load8(comparator + 0x11u));
    put_float(rt, frame.at(0x44u), float_at(rt, comparator + 0x14u));
    put_float(rt, frame.at(0x48u), float_at(rt, comparator + 0x18u));
    put_float(rt, frame.at(0x4Cu), float_at(rt, comparator + 0x1Cu));
    put_float(rt, frame.at(0x50u), float_at(rt, comparator + 0x20u));
    put_float(rt, frame.at(0x54u), float_at(rt, comparator + 0x24u));
    put_float(rt, frame.at(0x58u), float_at(rt, comparator + 0x28u));
    put_float(rt, frame.at(0x5Cu), float_at(rt, comparator + 0x2Cu));
    put_float(rt, frame.at(0x60u), float_at(rt, comparator + 0x30u));
    put(rt, frame.at(0x68u), word(rt, comparator + 0x38u));
    put(rt, frame.at(0x64u), word(rt, comparator + 0x34u));
    put(rt, frame.at(0x6Cu), 0u);
    put(rt, frame.at(0x70u), 0u);
    put(rt, frame.at(0x74u), 0u);

    const u32 bytes = (word(rt, comparator + 0x40u) - word(rt, comparator + 0x3Cu)) & ~15u;
    const u32 allocated = call(rt, ctx, 0x08A5BC20u, {bytes, 4u, comparand_0, comparator_16, rt.memory().load8(comparator + 0x11u)});
    put(rt, frame.at(0x74u), allocated + bytes);
    put(rt, frame.at(0x6Cu), allocated);
    put(rt, frame.at(0x70u), allocated);
    const u32 end = call(rt, ctx, 0x08C15F9Cu,
                         {word(rt, comparator + 0x3Cu), word(rt, comparator + 0x40u), allocated, frame.at(0x01u)});
    put(rt, frame.at(0x70u), end);
    put(rt, frame.at(0x78u), word(rt, comparator + 0x48u));

    call(rt, ctx, 0x08C16480u, {first, hole, hole_index, frame.at(0x04u), frame.at(0x30u)});
    call(rt, ctx, 0x08BF5B28u, {word(rt, frame.at(0x6Cu)), word(rt, frame.at(0x70u)), frame.at(0x00u)});
    const u32 block = word(rt, frame.at(0x6Cu));
    const u32 size = word(rt, frame.at(0x74u)) - block;
    if (block != 0u) {
        const s32 rounded = static_cast<s32>(size) >> 4;
        call(rt, ctx, 0x08A5BC54u, {block, static_cast<u32>(rounded) << 4, 4u});
    } else {
        // The `sra` sits in the beqz's delay slot: v0 is the element count even when nothing was allocated.
        ctx.gpr[2] = static_cast<u32>(static_cast<s32>(size) >> 4);
    }
}

// 0x08B452EC (a0 = object, a1/a2 kept for the callees, a3 = descriptor object, t0 = an index compared
// with 24, t1 unused). Two keyed tables at +0x154 and +0x454, each with a byte of "used" flags at
// +0x400 and keys at +0x200; a match whose entry is set hands its address back, otherwise the routine
// allocates a 0x60-byte object through 0x08B2CB18, inserts it into a free slot of the +0x454 table
// (linking it into the neighbouring slots' chains) and finishes with 0x08B3F098 on the +0x8DC map.

// 0x08AFDCD8 (a0 = object, a1/a2/a3 = passed on, t0 = the vertex table, t1, t2 = the second body, t3,
// stack: +0 = a row index, +4 = the return slot, +8 = a pair bitmask). Walks the flag pairs at
// +0x1C0 of the requested row of `word(t2+0xD8)`, skips the pairs the mask already has, and for each
// remaining pair tests the two vertices with 0x08B032A8/0x08B036F8 and builds a contact through
// 0x08B01F0C. v0 on every exit is the word the caller keeps at stack +4 (the slot 0x08B01F0C was
// handed as its output).

// 0x08A4E198 (a0 = object, a1 = a char** in the caller's frame). A printf-style format walker: it
// reads a character, then dispatches on it and its successor ('B', '%', 'C', "[C" vs any other
// character), writing each piece through 0x08A4F3CC; a writer that reports failure ends the walk with
// -1. Otherwise it returns the accumulated length.

} // namespace
} // namespace new_batch_main_128_f21
} // namespace gt::game

#define NEW128(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_128_f21::name, gt::ReturnKind::kind)
NEW128(0x08C174D4u, func_08C174D4, Word);
