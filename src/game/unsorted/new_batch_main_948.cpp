// New batch main 948: 30 functions the seed left behind (drafted before, skipped twice, or drafted off by a register),
// written as structured C from `tools.disasm`. DRAFT: the verifier gates these.
// Fixes against the old draft (commit 71efdd7, new_batch_main_14.cpp): the 0x000A0000 answer of 08B1A9E4 when the
// shutdown flag was already set, the -1 answer of 08B30110, the byte cleared before 08B28C74 in 08AC6B24, and the
// $a1 the callees leave live (print_int64's width, 088297A8's key).
// Before registering: run the four audits (frame_audit, literal_check, sp_loads, arg_reads) and the synthetic gate.
// Input shapes for the synthetic generator: /home/andres/repos/gt-ops/shapes/shapes_main948.txt (one line per address
// that dereferences an argument register; 0x08AC6B24 and 0x08B1A9E4 only touch globals).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>
#include <limits>

namespace gt::game {
namespace new_batch_main_948 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A `jal` with the argument registers set like the original sets them before it (a0-a3, t0-t3 in order): what the
// callee does not take stays as the caller had it. v0 / v1 / f0 afterwards are the callee's. `a1` (when given) is
// the $a1 the callee left: it is caller-saved, so a callee that leaves it live for the next call is followed here.
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
             u32 *a1 = nullptr) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    if (a1 != nullptr) *a1 = result.a1;
    return result.v0;
}
// The same with float arguments ($f12, $f13, ...).
u32 call_set_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                   std::initializer_list<float> floats) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
// Allegrex trunc.w.s: toward zero, NaN and out-of-range values give INT_MAX (portable: no C++ UB).
s32 trunc_w_s(float value) {
    if (!(value > -2147483648.0f && value < 2147483648.0f)) return std::numeric_limits<s32>::max();
    return static_cast<s32>(value);
}
// The Allegrex `wsbw`: byte order reversed within the word (a big-endian 64-bit load is two of these).
u32 swap_bytes(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

// --- 176-byte group ---------------------------------------------------------------------------------------
// 0x08AC7548 (a0 = object with a handle at +0x2C, a1 = a buffer, a2 = a destination word): under the global lock
// (func_08B344E0 / func_08B3457C) func_08C7AB40(handle, a1, a2, sp, sp + 4) runs with two frame words cleared. A
// non-negative answer stores the byte (+0x29) = (sp[0] != 0) and answers 0; a negative one answers 1 and clears *a2
// when it is one of the two Sony error codes (answer + 0x7F9CFFDD < 2), else answers 2 and sets the byte at +0x28.

// 0x08B471FC (a0 = object, a1 = holder pointer, a2 = a flag byte): func_08B3FA98(sp + 8, a1) then
// func_08B3F8A0(sp + 8) names the record func_08C7AE50(holder's object, name, sp, a0 + 0x8D, sp + 4, 0, 1) reads
// (sp + 4 = 0x2400). A non-negative answer with a clear flag calls the object's virtual +0xB0 with
// (object, sp + 8, a0 + 0x8D, sp + 4); otherwise v0 stays the call's answer.

// --- 180-byte group ---------------------------------------------------------------------------------------
// 0x08821558 (a0 = a pointer to the object pointer, a1 = a value, a2 = a byte selector): a frame pair is filled
// with a tag (0x08CBE7B0 when a2, else 0x08CBE7E0) and a1, handed to the object's func_08A997D0, and retagged
// 0x08CBE7C8; a null object is reported through func_08A5BB7C(0x08C99660) and used. v0 = 0x08CBE7C8.

// 0x0882F5C0 (a0 = destination): func_088297A8(sp + 4, a1) fills a holder (reported through
// func_08A5BB7C(0x08C9A2F8) when null), func_088294D0 turns it into an object that is released (func_08A5B9EC)
// right away; func_0885E9D8(object) answers a 64-bit value whose (-1, -1) leaves v0 = -1, else it is asked
// again and func_08A5DEE8(sp, -1, low, high) builds a value object that func_08A5BAD8 assigns to a0 unless it is
// the frame address; func_08A5B9EC releases it.

// A 64-bit value printed through a value object: 0x088418B4(sp + 4, a1) fills a holder (reported through
// func_08A5BB7C(0x08C9C584) when null), func_0884177C(object) is released at once, and func_0888EB9C(object)'s
// object holds a big-endian 64-bit value at `offset` (two wsbw byte swaps); func_08A83160(sp, a1, low, high)
// builds the value object that func_08A5BAD8 assigns to a0 unless it is the frame address; func_08A5B9EC ends it.
// $a1 is never reloaded by the original: it walks from the first callee to 0x08A83160.
void print_int64(Runtime &rt, AllegrexContext &ctx, u32 offset) {
    const u32 out = ctx.gpr[4];
    u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x088418B4u, {frame.at(4u), a1}, &a1);
    const u32 holder = word(rt, frame.at(4u));
    if (holder == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    const u32 object = call_set(rt, ctx, 0x0884177Cu, {holder, a1}, &a1);
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u), a1}, &a1);
    const u32 value = call_set(rt, ctx, 0x0888EB9Cu, {object, a1}, &a1);
    const u32 high = swap_bytes(word(rt, value + offset));
    const u32 low = swap_bytes(word(rt, value + offset + 4u));
    call_set(rt, ctx, 0x08A83160u, {frame.at(0u), a1, low, high});
    if (out != frame.at(0u)) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}


// 0x088549C4 (a0 = destination, a1 = the first key, a3 = the second key): two lookups, each func_088547C4(cell,
// key) + func_08854678(holder) (reported through func_08A5BB7C(0x08C9E188) when null) + func_08A5B9EC(cell), then
// func_088A6C48(first, second) combines them.

// 0x088E5A34 (a0 = object with the owner at +0, a child at +4): func_088E59A0(a0) and func_088E57CC(a0) clear it;
// when the owner has a child at +0xA4, func_08B2E2B8(0x4E20) runs, the child's virtual +0x2C is called and the
// child cleared; the owner's +0xA4 is cleared again; a member at +4 has its virtual +4 called; a non-null owner
// ends the function with its virtual +4 as a tail call.

// 0x089061F4 (a0 = a holder of five members at +4..+0x14, f12 = a value): the value is scaled by 1000, added to
// the word accumulator at 0x08CE9F2C and stored at 0x08CE9F28; each member is passed to func_08905984 and then
// to func_089061D8; the function ends with a tail call of func_08905EB4(a0, -1) with f12 = the incoming value.

// 0x08AC6B24: six records of 0x1C bytes from 0x08CFFD90 are torn down (func_08B28C74 on the word at +4, the byte
// at +0xC cleared, func_08B1B99C on the word at +0, then func_08B28BE0 + func_08B64654 on the words at +4 and
// +8 when non-null); the function ends with a tail call of func_08B35254(func_08B2B6F4(0x08CFFD58)).

// 0x08ACEA8C (a0 = unused, a1 = the object at +0xD8 float / +0xE4 buffer / +0xE8 handle / +0xED byte):
// func_08B35840(0x40, 0x2000) allocates the buffer (stored at +0xE4) that func_08B36018 clears and func_08AF0508
// (0, 2, buffer, 0x2000) registers; func_08AF0A74(0, f12 = f13 = the float at +0xD8) starts it, the byte at
// +0xED is set, a four-word descriptor on the frame (0, 0x2800, 0x08ACE6D4, the object) goes to
// func_08B1B92C(descriptor + 8, descriptor, func_08B2E134(func_08B2E314(3, -1)), 0) whose answer is the handle at
// +0xE8.

// 0x08B1A9E4: the shutdown walk. The byte 0x08D689E0 and (inside the lock 0x08D689E4) 0x08D68A2F are set; when
// 0x08D68A2F was clear, every node of the list at 0x08D773DC calls its entry's callback at [word(node + 4) + 8]
// with [entry + 0xC] and the finalizer at 0x08D68A28 (a tail call when non-null). v0 = 0x000A0000 when the byte
// was already set, 0x00090000 otherwise.

// 0x08B28470 (a0 = object with a buffer at +0x5C and a length at +0x64): func_08B273CC(a0, a1), func_08B27384(a0)
// and func_08B27460(a0) start it; while bytes remain, func_08B2811C(a0, cursor, remaining) consumes them (a
// negative answer answers 0); then func_08B273A0(a0, 0x100) gates func_08B2740C / func_08B27780 / func_08B27C28,
// whose non-zero answer is the result. v0 = 0 or 1.

// 0x08B30110 (a0 = object with a thread handle at +0xC and a block at +0x964C): a negative handle returns it;
// else func_08C7AE78(handle), func_08B2E0B0()'s answer kept for later, func_08B35214()'s answer is locked
// (func_08B344E0), func_08C7AEB8(handle) runs, func_08B2F17C(0x4C00, 0) allocates the block when it is null
// (then func_08B35238(0)), the lock is released (func_08B3457C) and func_08B2E0A4 undoes func_08B2E0B0; the
// handle becomes -1 and v0 = -1.
void func_08B30110(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 handle = word(rt, self + 0xCu);
    if (static_cast<s32>(handle) < 0) {
        ctx.gpr[2] = handle;
        return;
    }
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08C7AE78u, {handle});
    const u32 first = call_set(rt, ctx, 0x08B2E0B0u);
    const u32 thread = call_set(rt, ctx, 0x08B35214u);
    call_set(rt, ctx, 0x08B344E0u, {thread});
    call_set(rt, ctx, 0x08C7AEB8u, {word(rt, self + 0xCu)});
    if (word(rt, self + 0x964Cu) == 0u) {
        put(rt, self + 0x964Cu, call_set(rt, ctx, 0x08B2F17Cu, {0x4C00u, 0u}));
        call_set(rt, ctx, 0x08B35238u, {0u});
    }
    call_set(rt, ctx, 0x08B3457Cu, {thread});
    call_set(rt, ctx, 0x08B2E0A4u, {first});
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    ctx.gpr[2] = 0xFFFFFFFFu;
}

// 0x08BB0D40 (a0 = first, a1 = end, a2 = descriptor: function at +0, stride at +4): for each 0x400-byte block
// from a0 to a1 the descriptor's function is called with (block + stride/2); a set low bit of the stride makes
// the target [word(argument) + function] instead. v0 = the function, v1 = the stride.

// 0x08BE864C (a0 = first, a1 = end, a2 = destination): copies 0x40-byte records from a0 to the destination
// (words at +4 and +8, the float words +0xC..+0x1C and the vtable 0x08CCFC90 at +0) while both advance, calling
// func_089FA280 on the sub-objects at +0x20 and +0x30; a null destination is skipped. v0 = the destination.

// 0x08BEBF8C (a0 = destination, a1 = an object with the tagged pairs at +0x14/+0x18 and +0x1C/+0x20, a2 = a base
// pointer): the first pair's callback answers `first` (a1 = the pair's own word), the second pair's callback runs
// with (first + tag/2, first) and its answer's two words are copied as floats into the destination. v0 = a0.

// 0x08C18D28 (a0 = the sentinel of a circular list): every node up to the sentinel is freed: the word at +0xC
// through func_08A5B930, the block at +8 through func_08B60804(-1) and func_08B8542C unless it is the shared
// empty 0x08D74FD0 and func_08B60804 answers > 0, and the node (0x10 bytes, align 4) with func_08A5BC54.

// 0x08C53ED0 (a0 = a rope node, a1 = an index): the byte at the index of the rope. A node with data at +0x10
// answers its byte; kind 0 (byte +0xC) answers node[0x18][index]; kind 1 descends into [node+0x18] while the
// index is below its length, else into [node+0x1C] with the length subtracted; kinds 2 and 3 call the virtual at
// [node+0x18]'s +8 with (that object, index, 1, sp) and answer the byte it wrote to sp. Kinds >= 4 loop on the
// kind test in the original (never returning); this version treats them as the 2/3 case.

// 0x08C54C20 (a0 = the answer, a1 = an object with a child at +0x78, a2 = a value): func_08B5C450(a0, a1 + 0x6C),
// func_08B6594C(sp + 4, a1, a2) with func_08B5D34C(sp + 4), func_08C548C4(a1, a2), and — when the child exists —
// func_08B5C450(sp, child + 0x1C), the child's virtual +8(a1 = a2), func_08B5D1E0(child + 0x1C, a2) and
// func_08B5D34C(sp). v0 = a0.

// --- 184-byte group ---------------------------------------------------------------------------------------
// 0x0887F704 (a0 = object): the destructor: vtable 0x08CC11C8 at +0, 0x08CC1204 at +0x70, func_0886AA0C five
// times with 5, 2, 4, 6 and 3, the member at +0x78 released through its virtual 0 (a1 = the word at +0x74) and
// its slots cleared, the vtable 0x08CC1180 at +0x70, func_0886A858(a0), and a tail call of func_08B64654(a0).

// 0x088A1A3C (a0 = object with a s16 table at +0x10, a record base at +8 and a second table at +0x4C;
// a1 = an index, a2 = a value, a3 = a byte): the entry's s16 (max with 0) is `n`; the record at
// base + n * 0x430 + 8 gets a2 through func_088A5814 (a3) or func_088A6C48, and the second table's
// n * 0x690 element goes through func_088A6068; v0 = the record.

// 0x088E7A04 (a0 = object with the world at +0, a1 = a value): func_088D414C(sp, world's +0x620, a1, 2) fills
// the frame; a clear byte at sp + 0x20 takes func_088E798C(a0, a1, sp), else func_088E7894(a0, a1, sp, sp + 0xC)
// with two zero floats. Then the world's +0x14C object's func_088F8D58 answer has its virtual +0x1C and then +0x10
// called with (it, 1).

// 0x08937CA0 (a0 = the answer, a1/a2/a3 = the caller's other arguments, t0 = 1): func_08B10170(sp + 0x40,
// a1, t0 = 1) fills a 0x3C-byte record that is copied down to sp (0x30 bytes in 0x10-byte steps, then three
// words); a2 lands at +4 and a3 at +8 of the answer; func_08937B0C(answer, copied word at sp + 0x34) runs and a
// non-zero answer makes v0 = a3, else -1.

// 0x08978BBC (a0 = object): the destructor: vtable 0x08CBB740 at +0; the four references at +0x1A8..+0x19C are
// released with func_08A5B9EC; func_08BEDDC4 on +0x18C and +0x184; the block at +0x74 (its end at +0x84 rounded
// down to words) is released with func_08A5BC54; func_08B28BE0(+0x48), func_08B28DC4(+0x20) and
// func_08BEDD64(+0x18); a tail call of func_08A780B0(a0).

// 0x089A22EC (a0 = destination, a1 = a value object): a frame value object (vtable 0x08CCD9F0, tag 0x08D74FDC,
// -1, sp + 4) takes the object's virtual +8 (a0 = the object, a1 = sp + 8); then the cell at sp + 0xC is freed
// through func_08B60804(-1) and func_08B8542C unless it is the shared empty 0x08D74FD0, and func_089A0A40(a0,
// f12 = the float at sp + 4) runs.

// An optional-value test (three instances: 0x08A2AB38, 0x08A2ABF0, 0x08A2ACA8; a0 = destination): a container is
// built at sp + 8 (func_08ACC220), `test` answers whether it holds a value — when it does, func_08A2AA84(sp + 8)
// runs first — func_08A97A6C(cell, bool) builds the result value object at sp + 4 (empty) or sp (holds one), which
// func_08A5BAD8 assigns to a0 unless it is that cell, func_08A5B9EC releases it and func_08ACC0F4 destroys the
// container. v0 = the last call's answer.
void optional_value_test(Runtime &rt, AllegrexContext &ctx, u32 test) {
    const u32 out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    call_set(rt, ctx, 0x08ACC220u, {frame.at(8u)});
    const bool has_value = call_set(rt, ctx, test, {frame.at(8u)}) != 0u;
    const u32 cell = has_value ? frame.at(0u) : frame.at(4u);
    if (has_value) call_set(rt, ctx, 0x08A2AA84u, {frame.at(8u)});
    call_set(rt, ctx, 0x08A97A6Cu, {cell, has_value ? 1u : 0u});
    if (out != cell) call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, cell)});
    call_set(rt, ctx, 0x08A5B9ECu, {cell});
    call_set(rt, ctx, 0x08ACC0F4u, {frame.at(8u)});
}


// 0x08A33C70 (a0 = destination): func_08B2DEE4()'s 2-word answer goes to func_08B1B740, whose two answers fill the
// frame's four words (+4/+8 and +0x10/+0x14, each half rewritten in place so the value is whole); func_08A337A8(sp)
// fills the object at sp (reported through func_08A5BB7C(0x08CACCEC) when null and read anyway), whose +0x14 /
// +0x18 take the two words; func_08A5BAD8 assigns it to a0 unless it is the frame address, and func_08A5B9EC
// releases it.

} // namespace
} // namespace new_batch_main_948
} // namespace gt::game

#define NEW948(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_948::name, gt::ReturnKind::kind)
NEW948(0x08B30110u, func_08B30110, Word);
