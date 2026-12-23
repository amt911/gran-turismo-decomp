// New batch main 186: 30 functions written as structured C from `tools.disasm`.
// DRAFT: none of these has been through the differential gate yet (the main session writes, the verifier gates).
// No names: none has evidence. The repeated shapes get one helper each, noted above it:
//   * optional_value_test          (0x08A2AB38, 0x08A2ABF0, 0x08A2ACA8)
//   * release_reference_range      (0x08B8ECAC, 0x08BA8FB0)
//   * tagged_pair_call             (0x08BF0570, 0x08C08E1C, 0x08C13230)
//   * tagged_pair_tail             (0x08C25A3C, 0x08C2CDC4, 0x08C37E8C)
//   * release_reference_destructor (0x08978B04, 0x08978BBC — byte-identical bodies)
// Every body leaves v0 (or $f0 for the one float answer) as the original does on each exit path: the last call's
// result, the constant the asm loads, the value its ll/sc leaves, or the caller's own v0 where the original
// returns without writing it. Input shapes for the synthetic generator: /tmp/claude-1000/shapes_main186.txt.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_186 {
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
// The same with float arguments (EABI: they go in $f12-$f15).
u32 callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
          std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// The shared empty / counted block the reference holders compare a released cell against (a fixed .bss address).
constexpr u32 kEmptyHolder = 0x08D74FD0u;
// The stride of one record / one element of the two tables of 0x088A1A3C. The original builds both by shifts only
// (0x430 = ((count << 2) + (count << 6) - count) << 4, 0x690 = ((count << 7) - (count << 4)) * 15), so neither
// appears as an immediate in its disassembly.
constexpr u32 kRecordStride = 0x430u;
constexpr u32 kElementStride = 0x690u;

// --- the 180-byte group ------------------------------------------------------------------------------------
// 0x08B10754: the weighted mean of a list. func_08B34888(0x08D47468) takes the lock, every node of the list at
// 0x08D47460 weighs 1.0 (added in the virtual call's delay slot, so a node counts before its own call) and adds
// its virtual +0x38 float result to the sum, func_08B34B24(0x08D47468) releases the lock, and $f0 = sum / weight
// — 1.0 when the list was empty (the division sits in a branch-likely delay slot and is skipped then).

// 0x08C53ED0 (a0 = a rope node, a1 = an index within it): the byte at that index. A node with a data pointer at
// +0x10 answers the byte there; otherwise the kind byte at +0xC picks: 0 answers the byte at [[node + 0x18] +
// index]; 1 descends into [node + 0x18] while the index is below its length word, else into [node + 0x1C] with
// the length subtracted (the data test is NOT repeated on a descended node — the original re-enters at the kind
// load); 2 and 3 call the virtual at [[node + 0x18]]'s +8 with (that object, index, 1, sp) and answer the byte it
// wrote to the frame. Kinds 4 and above re-run the kind test forever in the original, which therefore never
// returns; this version sends them down the 2/3 path (no case can reach the difference).
s32 rope_byte(Runtime &rt, AllegrexContext &ctx, u32 node, u32 index) {
    GuestFrame frame(ctx, 0x20u);
    const u32 data = word(rt, node + 0x10u);
    if (data != 0u) return signed_byte(rt, data + index);
    for (;;) {
        const u32 kind = rt.memory().load8(node + 0xCu);
        if (kind == 0u) return signed_byte(rt, word(rt, node + 0x18u) + index);
        if (kind == 1u) {
            const u32 inner = word(rt, node + 0x18u);
            const u32 length = word(rt, inner);
            if (index < length) {
                node = inner;
            } else {
                node = word(rt, node + 0x1Cu);
                index -= length;
            }
            continue;
        }
        const u32 extractor = word(rt, node + 0x18u);
        call_indirect(rt, ctx, word(rt, word(rt, extractor) + 8u), {extractor, index, 1u, frame.at(0u)});
        return signed_byte(rt, frame.at(0u));
    }
}


// 0x08C73B40 (a0 = an object whose word 0 is a byte base, a1 = a value, a2 = a start index, a3 = a context): the
// count is the word at (base - 0xC) — a zero count, or a null context, answers -1. From max(index, count - 1)
// downwards each byte of the base goes to func_08B79998(value, byte, context): the first non-zero answer returns
// that index, and running off the start answers -1. The base pointer is re-read from the object every step.

// --- the 184-byte group ------------------------------------------------------------------------------------
// 0x0887F704 (a0 = an object): a destructor. Vtable 0x08CC11C8 at +0 and 0x08CC1204 at +0x70 (in the delay slot of
// the first call); func_0886AA0C releases the members 5, 2, 4, 6 and 3 in that order; the member pointer at +0x78
// goes through its virtual 0 with the word at +0x74 and both words are cleared; vtable 0x08CC1180 at +0x70,
// func_0886A858(a0), and the work ends in a tail call of func_08B64654(a0).
void func_0887F704(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 member_cell = self + 0x74u;  // the original keeps this in $s1 and reads the member at +4 of it
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC11C8u);
        put(rt, self + 0x70u, 0x08CC1204u);
        call(rt, ctx, 0x0886AA0Cu, {self, 5u});
        call(rt, ctx, 0x0886AA0Cu, {self, 2u});
        call(rt, ctx, 0x0886AA0Cu, {self, 4u});
        call(rt, ctx, 0x0886AA0Cu, {self, 6u});
        call(rt, ctx, 0x0886AA0Cu, {self, 3u});
        const u32 member = word(rt, member_cell + 4u);
        if (member != 0u) {
            call_indirect(rt, ctx, word(rt, word(rt, member)), {member, word(rt, member_cell)});
            put(rt, member_cell + 4u, 0u);
            put(rt, member_cell, 0u);
        }
        put(rt, self + 0x70u, 0x08CC1180u);
        call(rt, ctx, 0x0886A858u, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// 0x0888B748 (a0 = a registry with its key table at +4 and its reporter at +0x18, a1 = a key): func_088DA588(key
// table, key) names the entry and func_088DA788's +0x54 is its kind. When the entry's byte +8 is clear,
// func_088DC858(key table, key) finds nothing, func_088DB2C8(key table) is non-null and the kind is 5, a kind
// 0x23 descriptor carrying the key at +8 goes to func_088936A4 at the reporter. Then the entry is looked up again
// and its virtual +0x1C is called with (entry, 0).

// 0x088A1A3C (a0 = an object with an s16 index table at +0x10, a record base at +8 and a second table at +0x4C;
// a1 = an index into the s16 table, a2 = a value, a3 = a byte flag): the entry's s16 (at least 0) picks record
// `count` — base + count * 0x430 + 8 — which takes the value through func_088A5814 (flag set) or func_088A6C48,
// and the second table's count * 0x690 element goes to func_088A6068 with that record. v0 = the record.
void func_088A1A3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[5] << 1;
    const u32 value = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const s32 entry = signed_half(rt, word(rt, self + 0x10u) + index);
    const u32 count = static_cast<u32>(entry > 0 ? entry : 0);
    const u32 record = word(rt, self + 8u) + count * kRecordStride + 8u;
    // The original holds count, record and self in s0-s2 across the calls; the callees spill them.
    const u32 saved[3] = {ctx.gpr[16], ctx.gpr[17], ctx.gpr[18]};
    ctx.gpr[16] = count;
    ctx.gpr[17] = record;
    ctx.gpr[18] = self;
    if (flag != 0u) {
        call(rt, ctx, 0x088A5814u, {record, value});
    } else {
        call(rt, ctx, 0x088A6C48u, {record, value});
    }
    call(rt, ctx, 0x088A6068u, {record, word(rt, self + 0x4Cu) + count * kElementStride});
    ctx.gpr[16] = saved[0];
    ctx.gpr[17] = saved[1];
    ctx.gpr[18] = saved[2];
    ctx.gpr[2] = record;
}

// 0x088E7A04 (a0 = an object with the world at +0, a1 = a value): func_088D414C(sp, [world] + 0x620, value, 2)
// fills the frame; a clear byte at sp + 0x20 takes func_088E798C(a0, value, sp), else func_088E7894(a0, value, sp,
// sp + 0xC) with two zero floats. Then [world] + 0x14C's func_088F8D58(value) answer has its virtual +0x1C and
// then +0x10 called with (it, 1); v0 = the last of them.

// 0x08937CA0 (a0 = the answer, a1-a3 = the descriptor, t0 is forced to 1): func_08B10170(sp + 0x40, a1, a2, a3, 1)
// fills a 0x3C-byte record that is copied down to sp (0x30 bytes in 0x10-byte steps, then three words); a2 lands
// at +4 and a3 at +8 of the answer; func_08937B0C(answer, the copied word at sp + 0x34) runs and a non-zero answer
// makes v0 = a3, else -1 (the original's `movn`).

// 0x08978B04 and 0x08978BBC (a0 = an object; the two bodies are byte-identical): a destructor. Vtable 0x08CBB740
// at +0; the four reference cells at +0x1A8, +0x1A4, +0x1A0 and +0x19C are released with func_08A5B9EC in that
// (descending) order; func_08BEDDC4 runs on +0x18C and +0x184; the block at +0x74, its end at +0x84 rounded down
// to words, is released with func_08A5BC54; then func_08B28BE0(+0x48), func_08B28DC4(+0x20), func_08BEDD64(+0x18)
// and the work ends in a tail call of func_08A780B0(a0). (The original also tests `a0 + 0x19C` for null and skips
// the four releases then, which no object address can satisfy; the count is the loop's own 4.)
void release_reference_destructor(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBB740u);
        for (u32 step = 0u; step < 4u; ++step) {
            call(rt, ctx, 0x08A5B9ECu, {self + 0x1A8u - step * 4u});
        }
        call(rt, ctx, 0x08BEDDC4u, {self + 0x18Cu});
        call(rt, ctx, 0x08BEDDC4u, {self + 0x184u});
        const u32 block = word(rt, self + 0x74u);
        if (block != 0u) {
            call(rt, ctx, 0x08A5BC54u, {block, (word(rt, self + 0x84u) - block) & ~3u, 4u});
        }
        call(rt, ctx, 0x08B28BE0u, {self + 0x48u});
        call(rt, ctx, 0x08B28DC4u, {self + 0x20u});
        call(rt, ctx, 0x08BEDD64u, {self + 0x18u});
    }
    tail_call(ctx, 0x08A780B0u, {self});
}

void func_08978B04(Runtime &rt, AllegrexContext &ctx) { release_reference_destructor(rt, ctx); }
void func_08978BBC(Runtime &rt, AllegrexContext &ctx) { release_reference_destructor(rt, ctx); }

// 0x089A22EC (a0 = a destination, a1 = an object): a value object is built on the frame — vtable 0x08CCD9F0 at
// sp + 8, the empty holder 0x08D74FDC at sp + 0xC, -1 at sp + 0x10 and a pointer to the float storage at sp + 0x14
// — and the object's virtual +8 is called with (object, it). The cell it leaves at sp + 0xC then goes through the
// reference release — unless it is still the empty holder: func_08B60804(cell - 4, -1) answers whether the block is
// shared, and func_08B8542C(cell - 0xC, sp) releases it. func_089A0A40(a0, $f12 = the float the value object left
// at sp + 4) ends the function.

// An optional-value test (three instances; a0 = the destination): a container is built at sp + 8
// (func_08ACC220), `test` answers whether it holds a value — when it does, func_08A2AA84(sp + 8) runs first —
// func_08A97A6C(cell, bool) builds the answer value object at sp + 4 (empty) or sp (holds one), which
// func_08A5BAD8 assigns to a0 unless a0 is that cell; func_08A5B9EC releases it and func_08ACC0F4 destroys the
// container. v0 = the last call's answer.
void optional_value_test(Runtime &rt, AllegrexContext &ctx, u32 test) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08ACC220u, {frame.at(8u)});
    const bool has_value = call(rt, ctx, test, {frame.at(8u)}) != 0u;
    const u32 cell = has_value ? frame.at(0u) : frame.at(4u);
    if (has_value) call(rt, ctx, 0x08A2AA84u, {frame.at(8u)});
    call(rt, ctx, 0x08A97A6Cu, {cell, has_value ? 1u : 0u});
    if (out != cell) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, cell)});
    call(rt, ctx, 0x08A5B9ECu, {cell});
    call(rt, ctx, 0x08ACC0F4u, {frame.at(8u)});
}


// 0x08A33C70 (a0 = the destination): func_08B2DEE4()'s two-word answer goes to func_08B1B740, whose two words then
// fill the frame's four cells (+4/+8 and +0x10/+0x14 — the original re-composes them from halves, a no-op);
// func_08A337A8(sp) fills the holder at sp, reported through func_08A5BB7C(0x08CACCEC) when null and read anyway,
// whose +0x14 and +0x18 take the two words; func_08A5BAD8 assigns it to a0 unless a0 is the frame cell, and
// func_08A5B9EC releases it. (tools.sp_loads flags the original's `lw $s0, 0(sp)` after func_08A337A8: it is that
// call's frame word, not a restore — modelled by reading frame + 0 below.)

// 0x08AB5620 (a0 = an object, a1 = a pointer to a holder pointer): a null holder ends the function with no work.
// Otherwise the holder's virtual +0xDC is called with (holder, 0) while the object's +0x108 slot is fetched as the
// tail target, the holder is re-read (reported through func_08A5BB7C(0x08CB3EC4) when null and read anyway) and its
// virtual +0xD8 called; the object's +0x108 handler ends the function with (a0, the first answer, the second).

// 0x08ABD034 (a0 = an object): the state word at +0x10 takes func_08B2E750(a0)'s answer; the virtual +0x2C runs,
// then — while the virtual +8 answers non-zero — the virtual +0x34, the virtual +0x38, the virtual +8 again and,
// when it is still non-zero, the virtual +0x3C before the loop repeats. The virtual +0x30 ends the function, which
// leaves -1 in the state word and in v0.

// 0x08AC7EDC (a0 = an object with a member at +4, a worker at +8, a callback at +0x10 with its argument at +0x14,
// a reporter at +0x18 and the loop flags at +0xC / +0xD): until the byte at +0xC is clear: func_08B2E0B0,
// func_08B28C44([a0 + 4]), func_08B34888(worker), func_08B34B24(worker), func_08B2E0EC(reporter), the callback
// (a0 = its argument) when non-null, the byte at +0xD cleared, then func_08B34888(worker), func_08B28BE8(worker)
// (the clear sits in that call's delay slot) and func_08B34B24(worker) again. v0 = 0 on the way out (the byte).

// 0x08B301C4 (a0 = an object with a state byte at +4, a lock at +0x8FC and a handle at +0x12A8): func_08B30110(a0)
// first; with the byte at +4 set, the func_08B2E0B0 / func_08B35214 / func_08B344E0 lock sequence, func_08C7AE88,
// func_08B2F17C(0x1800, 1) stored at 0x08D69164, func_08B3457C, and func_08B2E0A4 — which takes the *older*
// answer, the delay slot's `move s1, v0` runs before func_08B35214 (the trap this body keeps). Then the lock at
// +0x8FC, func_08B2F548(a0), the handle -1, and the byte at +4 and the word at +0x14 cleared. Ends in a tail call
// of func_08B3457C(lock).

// 0x08B62260 (a0 = the argument func_08B62178 takes): the holder func_08B62178 answers is cleared and its object
// freed through func_08B733F0(object + 0x30) unless the object carries the C++ ABI's string id (0x432B2B00 at
// +0x30, 0x474E5543 at +0x34). With the id, the count at +0x14 is handled: negative counts are bumped towards -1
// (a bump that reaches 0 hands the holder the word at +0x10 and reports that word), a count of 1 hands the holder
// +0x10 and frees the string, a count above 1 is stored back (and v0 = the count), and a count of 0 reports
// through func_08B6459C first: its answer + 1 becomes the count, or a -1 answer hands the holder +0x10.

// A range of counted references (two instances; a0 = first, a1 = end, records of 8 bytes): each record's object at
// +4 is skipped when null; its counters at +4 and +8 are decremented and a counter that reaches zero calls the
// object's virtual +8 (first) or +0xC (second) with the object. The original's ll/sc pairs leave 1 in v0, which
// this models (a plain read-modify-write otherwise: one guest thread runs here).
void release_reference_range(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    for (u32 at = begin; at != end; at += 8u) {
        const u32 object = word(rt, at + 4u);
        if (object == 0u) continue;
        const u32 first = word(rt, object + 4u);
        put(rt, object + 4u, first - 1u);
        ctx.gpr[2] = 1u;
        if (first != 1u) continue;
        call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
        const u32 second = word(rt, object + 8u);
        put(rt, object + 8u, second - 1u);
        ctx.gpr[2] = 1u;
        if (second != 1u) continue;
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
    }
}


// 0x08BBC804 (a0 unused, a1 = a pointer to the holder pointer, a2 = the source): func_08B62344(0x4B0) allocates
// the object, its vtable 0x08CC43E8 is stored and 0x4AC bytes (0x4A0 in 0x10-byte steps, then three words) are
// copied from the source; the holder takes the new object and a previous one, when non-null, is released through
// its virtual +4 as the tail call. With no previous object v0 = the last word copied (the original loads it and
// never overwrites it).

// A tagged callback pair (a0 = the destination, a1 = an object with the pairs at +0x14/+0x18 and +0x1C/+0x20,
// a2 = a base pointer). Each pair is a tagged pointer: a clear low bit calls the pair's own word at +0x14
// (resp. +0x1C) with base + (tag >> 1), a set one calls [word(base + (tag >> 1)) + that word]; the first call also
// gets the pair's own word in a1, the second the first answer. func_0896418C(destination, second answer) runs, the
// word at +0x10 of the second answer is copied to the destination's +0x10, and v0 = the destination (three
// instances: 0x08BF0570, 0x08C08E1C, 0x08C13230).
void tagged_pair_call(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 base = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    const u32 first_tag = word(rt, holder + 0x18u);
    const u32 first_base = word(rt, holder + 0x14u);
    const u32 first_argument = base + static_cast<u32>(static_cast<s32>(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(rt, word(rt, first_argument) + first_base);
    const u32 first = call_indirect(rt, ctx, first_target, {first_argument, first_base});
    const u32 second_tag = word(rt, holder + 0x20u);
    const u32 second_base = word(rt, holder + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(rt, word(rt, second_argument) + second_base);
    const u32 second = call_indirect(rt, ctx, second_target, {second_argument, first});
    call(rt, ctx, 0x0896418Cu, {self, second});
    put(rt, self + 0x10u, word(rt, second + 0x10u));
    ctx.gpr[2] = self;
}


// A tagged pair whose second half is the tail call (three instances: 0x08C25A3C and 0x08C2CDC4 with 0x08AA2920,
// 0x08C37E8C with 0x08AA2AFC; a0 = the pair object, a2 = a pointer to the argument object, t0 = the first free
// argument). `prepare(t0, a1)` runs first, then the two tagged calls described at tagged_pair_call — the pairs at
// +0x14/+0x18 and +0x1C/+0x20, the argument object's word as the base; the first call gets the pair's tag in a1 —
// and the second target is the tail call with (its argument, the prepared value).
void tagged_pair_tail(Runtime &rt, AllegrexContext &ctx, u32 prepare) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 prepared = call(rt, ctx, prepare, {ctx.gpr[8], ctx.gpr[5]});
    const u32 base = word(rt, ctx.gpr[6]);  // the original reads the argument object only after the prepare call
    const u32 first_tag = word(rt, self + 0x18u);
    const u32 first_base = word(rt, self + 0x14u);
    const u32 first_argument = base + static_cast<u32>(static_cast<s32>(first_tag) >> 1);
    u32 first_target = first_base;
    if ((first_tag & 1u) != 0u) first_target = word(rt, word(rt, first_argument) + first_base);
    const u32 first = call_indirect(rt, ctx, first_target, {first_argument, first_tag});
    const u32 second_tag = word(rt, self + 0x20u);
    const u32 second_base = word(rt, self + 0x1Cu);
    const u32 second_argument = first + static_cast<u32>(static_cast<s32>(second_tag) >> 1);
    u32 second_target = second_base;
    if ((second_tag & 1u) != 0u) second_target = word(rt, word(rt, second_argument) + second_base);
    tail_call(ctx, second_target, {second_argument, prepared});
}


// 0x08C491E4 (a0 = the low end of a range of s16 indices, a1 = the high end, a2 = the pivot index as an s16,
// a3 = a descriptor whose word +0 is a fixed byte offset and whose word +4 holds the record table at its word 0):
// one partition step of a sort over 0xF0-byte records keyed by the float at +0x98. The low index advances while
// its key is below the pivot's and the high one steps back while the pivot's is below its key; when they cross the
// answer is the low end, else the two indices are swapped and the walk repeats (the pivot key and its address stay
// in registers; the table pointer is re-read after the stores). No frame: a leaf.

} // namespace
} // namespace new_batch_main_186
} // namespace gt::game

// 08B10754 answers in $f0, the others in $v0.
#define NEW186(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_186::name, gt::ReturnKind::kind)
NEW186(0x0887F704u, func_0887F704, Word);
NEW186(0x088A1A3Cu, func_088A1A3C, Word);
NEW186(0x08978B04u, func_08978B04, Word);
NEW186(0x08978BBCu, func_08978BBC, Word);
