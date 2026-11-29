// New batch main-session 951: functions that were drafted before and mismatched the gate, or were skipped twice. Written by
// hand as structured C from `tools.disasm` (draft, unverified: the writer does not run the gate). The gate detail for these
// addresses is not in the fix list, so each body was re-read against its asm; the comments name the shape and any register
// the caller leaves to a callee.
//
// Rules followed here: a `jal` / `jalr` delay slot runs BEFORE the call (arguments and stores are computed first); `jalr v0`
// hands the callee its own address in v0 (call_slot / call_indirect), a `jalr rs` does not (call_register); arithmetic shifts
// stay arithmetic; a `mult`/`mflo` pair keeps the low product (the /5 and /3 element counts of 0x08BF4814 and 0x08C4B43C);
// s-registers are saved and restored as the prologue does; v0 is set where the asm leaves it on every exit path, and a
// function that ends in `j` to another function uses tail_call.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_951 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; v0 afterwards is the callee's, as after the original's `jal` (which does not touch v0 before the jump).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// The same, keeping the callee's v0 / v1 / f0 in the context (a 64-bit result pair, a float result, or a caller-saved v1
// a following call reads).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// `lw v1, 0(object); lw v0, offset(v1); jalr v0`: v1 holds the table and v0 the slot's address when the callee starts.
GuestResult call_slot(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    ctx.gpr[3] = table;
    return call_result(rt, ctx, word(rt, table + offset), arguments, {});
}
// `jalr rs` (not v0): the callee inherits v0 as the caller left it.
GuestResult call_register(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_result(rt, ctx, target, arguments, {});
}
u32 shr1(u32 value) { return static_cast<u32>(static_cast<s32>(value) >> 1); }
// `ins rd, zero, 0, 4`: the low four bits cleared (0x08C122C8's shrink).
u32 cleared_low_nibble(u32 value) { return value & ~0xFu; }
u32 load8(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 load16(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// 0x088ECCD4 (a0 = an object with a vtable, a1 = a byte, a2 = an optional four-halfword source): the virtual at +0x18 of a0
// (called with a1 = 0) answers the first two words of a stack record at sp; +8 is the byte, +0xA is (a2 != 0), +0xC..+0x12 are
// a2's four halfwords when a2 exists, +0x14..+0x17 are the four bytes at a0+0x4AC. The virtual at +0xF4 of a0[0x538] takes
// (device, 0, -1, 3, &record, 0x18). v0 = that last call's result.

// 0x0898E358 (a0 = an out record, a1 / a2 unused, a3 = a pointer to an object): 0x0898E170(&temporary), the object's virtual
// at +0x3C with that temporary through 0x0898D8D4, released, then the result through 0x08A85B1C into a stack record given to
// a0. v0 = the release call's result.

// 0x0899DDA0 / 0x0899DE64 (a0 = self, a2 = a count, a3 = a pointer to an object): 0x0899DD60(&temporary), its 0x0899D164 as a
// float; with a positive count the object's virtual at +0x54 replaces it; then the second callee with that float. Both
// addresses are the same body but for that second callee (0x0899D214 and 0x0899D174). v0 = the release call's result.
void float_through(Runtime &rt, AllegrexContext &ctx, u32 setter) {
    GuestFrame frame(ctx, 0x30u);
    const u32 count = ctx.gpr[6];
    const u32 object_pointer = ctx.gpr[7];
    call(rt, ctx, 0x0899DD60u, {frame.at(0u)});
    u32 holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA496Cu});
    float value = call_result(rt, ctx, 0x0899D164u, {holder}, {}).f0;
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, object_pointer);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA485Cu});
        value = call_slot(rt, ctx, object, 0x54u, {object}).f0;
    }
    holder = word(rt, frame.at(0u));
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA496Cu});
    call_result(rt, ctx, setter, {holder}, {value});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08AB1F0C (a0 = an object, a1 = an out record, a3 = a pointer to a scale object): the byte at a0+0x14 and the scale
// object's virtual at +0x44 are the two values 0x08B67720 combines; the result is truncated to a word (`trunc.w.s`, with the
// 2^31 adjustment for values from 2^31 up), 0x08A85B1C builds it on the stack, it goes to a1 unless a1 is that slot, and the
// slot is released. v0 = the release call's result.

// 0x08B0C8D8 (a0 = self, a1..a3 and t0 as given): 0x08B0C778 with all five; 0x08B0EA48(self+0x20, a1) stored at self+8. A null
// block leaves mode 2 at +4 and answers -1; else block+0x54 = self, 0x08B0DE84(block), block+0x7C = a3, block+0x94 = t0,
// 0x08B0DF0C(block), 0x08B0C880(self) and - when negative - 0x08B0C358(self). v0 = that status.

// 0x08C122C8 (a0 = a vector, a1 = the destination, a2 = the source): move (vector[4] - a2) / 0x10 records of 0x10 bytes from
// a2 on to a1 through 0x089FB570, then 0x08C12284(next, vector[4], &temporary) and shrink vector[4] by (source - destination)
// with the low nibble cleared. v0 = the destination.

// 0x08B2EBE4 (a0 = a function pointer, a1 = its argument): 0x08C7A9E8(a0) answers a value compared with the global at
// 0x08D690F0. Equal: the callback runs with a1 (or, when a0 is null, the marker itself is returned). Otherwise the lock
// 0x08D690C4 is taken, sp is chained through 0x08D690C0 (the old value at [sp]) with (a0, a1) at sp+0x30/sp+0x34, then
// 0x08B34B24 / 0x08B34888 / 0x08B34C1C / 0x08B34B24 on the lock and 0x08B28C44 / 0x08B28BE0 on sp+4. v0 = the last call's.

// 0x08ACB3B4 (a0 = an object whose lock is at +0x60): 0x08B34888(lock), then 0x08C7B1A8() decides. With a nonzero state byte
// at +0x8C and a status outside 1..4, 0x08C7B190(word(+0x94)) is stored at +0x90, a zero answer raises byte +0x8D, and the
// state byte is cleared. Otherwise status 0 clears +0x8D (through 0x08B34CA0), 2 calls 0x08C7B1D8(1), 3 calls 0x08C7B1C0.
// Every exit unlocks: a tail call to 0x08B34B24(lock).

// 0x08B62934 (a0..a3, t0..t3 = eight values): when a0[4] equals a3[4], t0 goes to t3[0], a2 to t3[4], and t3[0xC] takes 6 when
// t2 == t0 + a1, else 1 (an a1 of -2 stores 1 as well); a1 < 0 stores nothing else. When they differ and t0 equals t2, t1[4] is
// compared with a0[4] and, equal, a2 goes to t3[8]. Anything else calls the virtual at +0x1C of the object in a0[8]. v0 = 0 or
// that virtual's result.
void func_08B62934(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    const u32 fourth = ctx.gpr[8];
    const u32 fifth = ctx.gpr[9];
    const u32 sixth = ctx.gpr[10];
    const u32 record = ctx.gpr[11];
    if (word(rt, self + 4u) == word(rt, third + 4u)) {
        const u32 category = second == fourth + first ? 6u : 1u;
        put(rt, record + 4u, second);
        put(rt, record + 0u, fourth);
        if (static_cast<s32>(first) >= 0) {
            put(rt, record + 0xCu, category);
        } else if (first == 0xFFFFFFFEu) {
            put(rt, record + 0xCu, 1u);
        }
        ctx.gpr[2] = 0u;
        return;
    }
    if (fourth == sixth) {
        if (word(rt, fifth + 4u) == word(rt, self + 4u)) {
            put(rt, record + 8u, second);
            ctx.gpr[2] = 0u;
            return;
        }
    }
    const u32 holder = word(rt, self + 8u);
    ctx.gpr[2] = call_slot(rt, ctx, holder, 0x1Cu, {holder}).v0;
}

// 0x08BAB554 (a0 = an object with a vtable at +0, 3 nodes of 0x50 bytes from +0xB0 down to +0x10, a vector pair at +8/+0xC):
// store the first vtable, then for each node 0x08BAA4E0(node[0x40], node[0x44], &temporary) and, when node[0x40] is set,
// 0x08B35254(node[0x40]); the owned pointer at +0xC goes through its virtual [0] with +8 as its argument and both are
// cleared, the second vtable is stored, and 0x08B64654(self) is called. v0 = that call's result.

// 0x08BF4814 (a0 = a container whose end pointer is at +4, a1 = the row to drop): the rows after a1 (0x28 bytes each) move
// down one row, the container end shrinks by 0x28, and the dropped row's first word goes through its virtual [0] with the
// leftover a0 / a1 of the copy loop (a0 = the last row or the source, a1 = the source or the old end; modelled per path).
// v0 = a1.

// 0x08C3A1A4 (a0 = object, a1 = out object, a2 = a pointer to a base): two indexed dispatches through the size/pointer pairs
// at a0+0x18/+0x14 and a0+0x20/+0x1C (an odd size takes the entry at word(at) + base, an even one the base itself), the second
// on the first call's result, then 0x08C3141C builds a temporary at sp from (a1 = first result, a2 = second result, a3 = the
// v1 the second callee left); the temporary is assigned to a1 when a1 is not sp and released. v0 = the release's result.

// 0x08C4B43C (a0 = container with an end pointer at +4, a1 = destination, a2 = source): copy the whole range [a2, end) in
// 0x18-byte rows (the count is the `mult` by 0xAAAAAAAB, i.e. the low product), append it through 0x08C4B42C and shrink the
// container by the copied byte count with the low three bits cleared. v0 = the destination.

// 0x0880E024 (a0 = a range object whose first word is a 16-byte-element array, a1 / a2 = call arguments, a3 = an index, f12 /
// f13 = floats): the element is a3 - (int)trunc(float(head+8)) + 1, then two scaled float pairs of it are forwarded to
// 0x089DAEA0 after the first four floats go to 0x089DB078. v0 = the head pointer; f0 = element[8] * head[0].

// 0x08828024 / 0x088280F8 / 0x088281CC / 0x088282A0 (a0 = an out object): 0x088248E4(&first), first[0x14] through the family's
// converter (0x0885C398, 0x0885C3A4, 0x0885C3B0, 0x0885C3BC), 0x08824774(&second), then 0x08A52AB8(&record, second, value, -1,
// 0, 0) assigned to a0 when a0 is not the record, both temporaries released. v0 = the last release's result.
void look_up_through(Runtime &rt, AllegrexContext &ctx, u32 converter) {
    GuestFrame frame(ctx, 0x30u);
    const u32 out = ctx.gpr[4];
    const u32 first_slot = frame.at(4u);
    const u32 second_slot = frame.at(8u);
    call(rt, ctx, 0x088248E4u, {first_slot});
    const u32 holder = word(rt, first_slot);
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const u32 element = word(rt, holder + 0x14u);
    call(rt, ctx, 0x08A5B9ECu, {first_slot});
    const u32 value = call(rt, ctx, converter, {element});
    call(rt, ctx, 0x08824774u, {second_slot});
    const u32 second = word(rt, second_slot);
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9A1A8u});
    call(rt, ctx, 0x08A52AB8u, {frame.at(0u), second, value, 0xFFFFFFFFu, 0u, 0u});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {second_slot});
}

// 0x0883B600 (a0 unused, a1 = a count, a2 = a pointer to an object pointer): with a positive count and a non-null object, the
// object's virtual at +0xC fills sp+4, 0x08B855E0(sp+8, sp+4) coerces it, and the 0x08D74FD0 sentinel at sp+8 decides whether
// 0x08B60804 / 0x08B8542C release it. Either way 0x0892EE54(sentinel or 0) runs; the tail of the function releases sp+8 the
// same way, and v0 is whichever of 0x0892EE54 / 0x08B60804 / 0x08B8542C ran last.

// 0x0886A464 (a0 = self, a1 = an argument kept for 0x08B7C830, a2 = a flag byte, a3 = a value): with a zero flag the function
// is a tail call to 0x088750AC(self[4] + 8). Otherwise it locks self[4]+0x4210 through 0x08B344E0, takes the 16-bit index at
// self[4]+0x420C and the tag at +0x420E, picks element self[4]+0xC+index*0x84: when the tag differs from (index+1)&0x7F its
// byte +4 is cleared, 0x08B7C830(byte +5, a1, 0x7E) runs, a3 goes to its first word and the index advances; then it tail calls
// 0x08B3457C(lock).
void func_0886A464(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    const u32 kept = ctx.gpr[5];
    const u32 flag = ctx.gpr[6] & 0xFFu;
    const u32 value = ctx.gpr[7];
    if (flag == 0u) {
        tail_call(ctx, 0x088750ACu, {word(rt, self + 4u) + 8u});
        return;
    }
    const u32 base = word(rt, self + 4u);
    const u32 lock = base + 0x4210u;
    const u32 record = base + 0xCu;
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 index = load16(rt, record + 0x4200u);
    const u32 tag = load16(rt, record + 0x4202u);
    const u32 element = record + (index << 7) + (index << 2);
    const u32 next = (index + 1u) & 0x7Fu;
    if (tag != next) {
        put8(rt, element + 4u, 0u);
        call(rt, ctx, 0x08B7C830u, {element + 5u, kept, 0x7Eu});
        put(rt, element, value);
        put16(rt, record + 0x4200u, next);
    }
    tail_call(ctx, 0x08B3457Cu, {lock});
}

// 0x088BF978 (a0 = the value 0x088BF82C echoes, a1 = a flag byte, a2 = a record): a2[0x1C]'s virtual at +0x24 is called with
// (a0 = a2, a1 = the first argument) and the word at a2[0x24] is its owner. A result of -1 answers 0. With the flag set,
// 0x088BF94C(result, a2); else the owner's byte +0x15 equal to the first argument flips its +0x20 float (1 - x, else 1), its
// byte +0x10 is replaced with the result's low byte, 0x088BF82C(a2, a2) runs and byte +0x15 gets the old +0x10 back. v0 = 1.

// 0x089F9234 / 0x089F9308 (a0 = self, a1 = a pointer to an object): 0x089FA09C(&temporary), a three-word stack record
// initialized to 0x08CCFCB0 / 0x08D74FDC / -1 with the temporary at +0xC, the object's virtual at +8 called with (&record), the
// 0x08D74FD0 sentinel at record+4 decides whether 0x08B60804 / 0x08B8542C release it, then 0x089F7C44 / 0x089F7BD4(self,
// &temporary) and 0x089F9B74(&temporary). v0 = that last call's result.
void channel_through(Runtime &rt, AllegrexContext &ctx, u32 finalizer) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    const u32 slot = frame.at(4u);
    call(rt, ctx, 0x089FA09Cu, {slot});
    put(rt, frame.at(0x18u), 0x08D74FDCu);
    put(rt, frame.at(0x1Cu), 0xFFFFFFFFu);
    put(rt, frame.at(0x14u), 0x08CCFCB0u);
    put(rt, frame.at(0x20u), slot);
    const u32 object = word(rt, argument);
    call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {argument, frame.at(0x14u)}, {});
    const u32 stored = word(rt, frame.at(0x18u));
    put(rt, frame.at(0x14u), 0x08CCD990u);
    const u32 node = stored - 0xCu;
    if (node != 0x08D74FD0u) {
        const u32 count_left = call(rt, ctx, 0x08B60804u, {stored - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count_left) <= 0) call(rt, ctx, 0x08B8542Cu, {node, frame.at(0u)});
    }
    call(rt, ctx, finalizer, {self, slot});
    ctx.gpr[2] = call(rt, ctx, 0x089F9B74u, {slot});
}

// 0x08A22090 (a0 unused, a2 = a count, a3 = the object pair): 0x08A22050(&temporary) released at once; with a count of at
// least 2 the first object's virtual at +0x54 gives a float, the second's virtual at +0x30 a word, and 0x08AB87C0(temporary +
// 0x14, that word, float) takes both. v0 = its result, else 0.

// 0x08A5E40C / 0x08A835B0 / 0x08A83684 (a0 = owner whose +0x18/+0x1C are the builder's arguments, a1 = out, a3 = a pointer to
// an object pointer): two calls through the object's virtual slot (0x50 or 0x40), the first discarded, then the family's
// combiner (owner[0x18], owner[0x1C], second answer, the v1 the second callee left) and its collector into a stack record
// that a1 takes when a1 is not that record, which is then released. v0 = the release's result.
void pair_through(Runtime &rt, AllegrexContext &ctx, u32 slot_offset, u32 guard_constant, u32 combiner, u32 collector) {
    GuestFrame frame(ctx, 0x30u);
    const u32 owner = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 pointer = ctx.gpr[7];
    const u32 first = word(rt, pointer);
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_constant});
    call_indirect(rt, ctx, word(rt, word(rt, first) + slot_offset), {first}, {});
    const u32 second = word(rt, pointer);
    const u32 left = word(rt, owner + 0x18u);
    const u32 right = word(rt, owner + 0x1Cu);
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {guard_constant});
    const GuestResult inner = call_indirect(rt, ctx, word(rt, word(rt, second) + slot_offset), {second}, {});
    const GuestResult produced = call_result(rt, ctx, combiner, {left, right, inner.v0, inner.v1}, {});
    call_result(rt, ctx, collector, {frame.at(0u), right, produced.v0, produced.v1}, {});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[2] = call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// 0x08A78A4C (a0 = out, a1 = a pointer to an object pointer): 0x08B85EB8(&first, object's virtual at +0x10, &byte) makes a
// temporary, 0x08A6D2D4(&second, &first) another, the second is assigned to a0 when a0 is not it and released; then the first
// one is released through the 0x08D74FD0 sentinel check (0x08B60804 / 0x08B8542C). v0 = the sentinel when it is untouched,
// else that release's result.

} // namespace
} // namespace new_batch_main_951
} // namespace gt::game

#define NEW951(address, name) GT_DECOMP(address, gt::game::new_batch_main_951::name, gt::ReturnKind::Word)
NEW951(0x08B62934u, func_08B62934);
NEW951(0x0886A464u, func_0886A464);
