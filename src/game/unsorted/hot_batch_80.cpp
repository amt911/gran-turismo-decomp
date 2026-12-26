// Hot batch 80: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet
// decompiled, run on the five routes with --decomp off; batch 79 excluded with --exclude-ref) in two groups. Before reading any member its address was searched
// for in src/ and in the branch of batch 79: the ones that earlier batches wrote and left unregistered (the "clamp", "release a vector" and organizer families, ...) are
// not rewritten here.
//
// Group 1, shape families (`tools.family_members --list --limit 0 --any-template --min-reached 1`): one member of each family was read in full by hand against the
// asm (rabbitizer disassembly with the relocations applied, data addresses taken from the relocation's own segment; the generated code was not used), and every
// other member was compared with it word by word by the tool: the words that differ are only the relocated constants, a displacement and the jal / j targets, never a
// register or a stack offset (no `!!` line; the one member that did differ by a register, func_08B8705C, got its own wrapper). The constants of each member come from its
// own relocated words and `--check` re-reads every row of this file against them. Their classes aren't known yet, so they keep their addresses as names.
//  - "string assign" (52 instructions): the reference-counted string's copy assignment, func_08B855E0 with 984,732 calls on the routes (2);
//  - "vector erase of pointers" (50): func_08B85798 with 14,545 calls (2); "new holder from a temporary" (43) (2 + a sibling that moves a3 instead of a2);
//  - "erase a string-keyed subtree with a holder" (44, recursive) (2); "forward to a member's virtual slot" (11) (2);
//  - small ones: "pair call" (14), "set a1, tail call" (3), "fields to arguments, tail call" (3), "three float stores" (7), "one float store" (3),
//    "call, then tail call with a constant" (11), "vtable, call, tail call at an offset" (13), "call, vtable, tail call" (13), "vtable, destructor, free" (15).
//
// Group 2, singles: reached functions with no sibling of the same shape, ordered by calls on the five routes (up to 40 instructions); each was read by hand, word by
// word, with its branch targets and delay slots.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep the
// caller's value, which call_guest copies from ctx. Every call goes through `call_keep`, which leaves the callee's v0, v1 and f0 in the registers like the original
// (a callee that sets no v0 hands the previous one on: func_089FE57C and func_088B46A8 mismatched on that in the first gate run).
//
// Written but not registered (the commented HOT80 lines above say why): func_08870448, func_08BD2D24, func_08BF7980, func_08C2B76C — no compared case changed memory, so the
// gate cannot see their stores. Left out entirely: see the ROADMAP entry of this batch.

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_80 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu; // destroys a temporary holder
constexpr std::uint32_t kAllocate = 0x08A5BC20u;     // (size, alignment): a new block
constexpr std::uint32_t kFree = 0x08A5BC54u;         // (block, size, alignment)
constexpr std::uint32_t kReportNull = 0x08A5BB7Cu;   // (message): the original's null-object assert
constexpr std::uint32_t kNullMessage = 0x08CB0284u;  // the message the null-object asserts of the holder code pass

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees, and a callee that sets
// no v0 hands the previous one on to the code after it (the caller's own v0 is what call_guest starts the callee with).
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline std::uint32_t call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}

inline std::int32_t sra1(std::uint32_t value) { return static_cast<std::int32_t>(value) >> 1; }

// The high half the loader writes into a `lui` of a relocated address (the paired low half is signed).
inline std::uint32_t hi16(std::uint32_t address) { return (address + 0x8000u) & 0xFFFF0000u; }

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Group 1: families
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// Pair call, 14 instructions (batch 78's 15-instruction shape without the move of a3 into t0): the two words at `pair` and +4 are copied to frame[0] / frame[4];
// then callee(a0, a1, &frame[0], a2) with a3 = the caller's a2, and the two words also stay in t0 / t1 (the callee's 5th and 6th arguments). The result is the
// callee's.
// Branches: none, the function is straight-line.
void pair_call_e(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pair, std::uint32_t callee) {
    const std::uint32_t second = word(rt, pair + 4u);
    const std::uint32_t first = word(rt, pair);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), second);
    take(ctx, call_keep(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), ctx.gpr[6], first, second}, {}));
}

// Fields to arguments, tail call (3 instructions): a1 = *(this + offset_a1), a0 = *(this + offset_a0) (loaded in the delay slot, after a1), then the jump.
// Branches: none, the function is straight-line.
void fields_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset_a1, std::uint32_t target, std::uint32_t offset_a0) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t first = word(rt, self + offset_a1);
    const std::uint32_t second = word(rt, self + offset_a0);
    tail_call(ctx, target, {second, first});
}

// Float store through a sub-object (3 instructions): p = this[3]; p[offset] = f12 (the bits of the float argument). v0 = p.
// Branches: none, the function is straight-line.
void float_setter1(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    const std::uint32_t pointer = word(rt, ctx.gpr[4] + 0xCu);
    put(rt, pointer + offset, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
    ctx.gpr[2] = pointer;
}

// Call, then tail call with a constant (11 instructions): callee(this); then tail_call(target)(this, constant). v0 / v1 / f0 are the callee's.
// Branches: none, the function is straight-line.
void call_then_tail_const(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee, std::uint32_t constant, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4];
    GuestResult result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_keep(rt, ctx, callee, {self}, {});
    }
    take(ctx, result);
    tail_call(ctx, target, {self, constant});
}

// Set the vtable, call, tail call at an offset (13 instructions): this[0] = vtable; callee(this); then tail_call(target)(this + offset). v0 / v1 / f0 are the
// callee's.
// Branches: none, the function is straight-line.
void vtable_call_tail_offset(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t callee, std::uint32_t offset,
                             std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self, vtable);
    GuestResult result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_keep(rt, ctx, callee, {self}, {});
    }
    take(ctx, result);
    tail_call(ctx, target, {self + offset});
}

// Call, then set the vtable, then tail call (13 instructions): callee(this); this[0] = vtable (the high half in v0 is built after the call); tail_call(target)(this).
// v0 = vtable (the address the `addiu` leaves in v0), v1 = the callee's.
// Branches: none, the function is straight-line.
void call_vtable_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee, std::uint32_t vtable, std::uint32_t target) {
    const std::uint32_t self = ctx.gpr[4];
    GuestResult result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_keep(rt, ctx, callee, {self}, {});
        put(rt, self, vtable);
    }
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    tail_call(ctx, target, {self});
}

// Vtable store, base destructor, free (15 instructions): this[0] = vtable; callee(this); then tail_call(free)(this, size, 4) (the block's size and alignment).
// v0 / v1 / f0 are the callee's.
// Branches: none, the function is straight-line.
void vtable_dtor_free(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable, std::uint32_t callee, std::uint32_t size) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self, vtable);
    GuestResult result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_keep(rt, ctx, callee, {self}, {});
    }
    take(ctx, result);
    tail_call(ctx, kFree, {self, size, 4u});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Group 2: singles
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08A1AAB8(this): o = func_08A1AA6C(); when o != 0 and func_08B1A844() == 0: f = (float)(int)(*(0x08CFFAAC))[0xF0] * 1.0e-6; unless the byte at
// 0x08CFFB70 is set, o's virtual slot 0x11C runs with f; then slot 0x120 runs with f as a tail call. When o == 0 the function leaves with v0 = 0, and when
// func_08B1A844 answered non-zero v0 = hi(0x08CFFAAC) (the delay slot of that branch is the `lui`).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null object (the `beqz` lands on the epilogue, v0 = 0), a busy answer from func_08B1A844
// (the `bnez` lands on the epilogue with v0 = hi(0x08CFFAAC) from its delay slot, the `lui`) and the flag byte set (the `bnez` skips the first virtual call, its delay slot already
// computed the float, and lands on `lw v0, 0(s0)` for the tail call).
void func_08A1AAB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr std::uint32_t kTimeBase = 0x08CFFAACu, kFlag = 0x08CFFB70u;
    std::uint32_t object;
    {
        GuestFrame frame(ctx, 0x20u);
        object = call_keep(rt, ctx, 0x08A1AA6Cu, {});
        if (object == 0u) {
            ctx.gpr[2] = 0u;
            return;
        }
        const std::uint32_t busy = call_keep(rt, ctx, 0x08B1A844u, {});
        if (busy != 0u) {
            ctx.gpr[2] = hi16(kTimeBase);
            return;
        }
        const std::uint32_t block = word(rt, kTimeBase);
        const std::uint32_t skip = rt.memory().load8(kFlag);
        const float ticks = static_cast<float>(static_cast<std::int32_t>(word(rt, block + 0xF0u)));
        const float seconds = psp_mul(ticks, std::bit_cast<float>(0x358637BDu));
        if (skip == 0u) (void)call_keep(rt, ctx, word(rt, word(rt, object) + 0x11Cu), {object}, {seconds});
        ctx.fpr[12] = seconds;
    }
    const std::uint32_t vtable = word(rt, object);
    ctx.gpr[2] = vtable;
    tail_call(ctx, word(rt, vtable + 0x120u), {object});
}

inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

// func_08BDB970(first, last): a range of 8-byte elements shorter than 17 elements is the tail call func_08BDB8A0(first, last) (v0 = 1); otherwise
// func_08BDB8A0(first, first + 0x80) sorts the first sixteen and every later element is inserted with func_08BDB52C(&element, element[0], element[1]).
// v0 / v1 / f0 are the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): seventeen elements or more (the `bnez` falls through; the loop's `bnel` reloads a2
// in its likely delay slot, a3 at the top). The routes only call it with short ranges, which take the tail call.
void func_08BDB970(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t first = ctx.gpr[4], last = ctx.gpr[5];
    if (static_cast<std::int32_t>(last - first) < 0x88) {
        ctx.gpr[2] = 1u;
        tail_call(ctx, 0x08BDB8A0u, {first, last});
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    std::uint32_t cursor = first + 0x80u;
    GuestResult result = call_keep(rt, ctx, 0x08BDB8A0u, {first, cursor}, {});
    if (last != cursor) {
        do {
            const std::uint32_t element = cursor;
            const std::uint32_t low = word(rt, element), high = word(rt, element + 4u);
            cursor += 8u;
            result = call_keep(rt, ctx, 0x08BDB52Cu, {element, ctx.gpr[5], low, high}, {});
        } while (last != cursor);
    }
    take(ctx, result);
}

// func_089D9DA4(this, flag): when the byte this[0x8C] is already flag (low 8 bits), v0 = that byte. Otherwise a = func_089D83F4(this), b = func_089D8410(this)
// (floats), this[0x8C] = flag and the tail call func_089D9B88(this) with f12 = b + ((this[0x27] - (a + b)) - (this[0x24] - a)).
// Branches: both outcomes of every test occur in the compared cases.
void func_089D9DA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], flag = ctx.gpr[5] & 0xFFu;
    float argument;
    {
        GuestFrame frame(ctx, 0x20u);
        const std::uint32_t current = rt.memory().load8(self + 0x8Cu);
        if (current == flag) {
            ctx.gpr[2] = current;
            return;
        }
        const float a = call_keep(rt, ctx, 0x089D83F4u, {self}, {}).f0;
        const float b = call_keep(rt, ctx, 0x089D8410u, {self}, {}).f0;
        float tail = float_at(rt, self + 0x9Cu);
        const float sum = a + b;
        float other = float_at(rt, self + 0x90u);
        rt.memory().store8(self + 0x8Cu, static_cast<std::uint8_t>(flag));
        other = other - a;
        tail = tail - sum;
        tail = tail - other;
        argument = b + tail;
    }
    ctx.fpr[12] = argument;
    tail_call(ctx, 0x089D9B88u, {self});
}

// String assignment (52 instructions; basic_string::operator=(const basic_string &) of the 1-byte-character string with its reference-counted
// representation at data - 0xC: {length, capacity, refcount}): this = a0 (one word, the data pointer), a1 = the source (the address of its data pointer).
// The same representation: nothing happens (v0 = this). Otherwise the source's share is taken: when its refcount (rep + 8, signed) is not negative the data
// is shared (the count is raised with func_08B6085C(data - 4, 1) unless it is the empty representation `empty`), else `clone`(rep, &frame, 0) makes a copy;
// the old representation of this loses a reference (func_08B60804(data - 4, -1)) unless it is the empty one and is freed with `release`(rep, &frame) when
// the count answers not-positive; this[0] = the new data. v0 = this.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the source being the shared empty representation (the `beql` is taken: its likely delay
// slot sets s3 = the source data and the code goes straight to the release of the old one, with v1 still the old data pointer).
void string_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t empty, std::uint32_t clone, std::uint32_t release) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t current = word(rt, self);
    const std::uint32_t source = word(rt, ctx.gpr[5]);
    const std::uint32_t source_rep = source - 0xCu;
    if (current - 0xCu == source_rep) {
        ctx.gpr[2] = self;
        return;
    }
    std::uint32_t next;
    if (static_cast<std::int32_t>(word(rt, source_rep + 8u)) < 0) {
        next = call_keep(rt, ctx, clone, {source_rep, frame.at(0u), 0u});
        current = word(rt, self);
    } else {
        next = source;
        if (source_rep != empty) {
            (void)call_keep(rt, ctx, 0x08B6085Cu, {source - 4u, 1u});
            current = word(rt, self);
        }
    }
    const std::uint32_t old_rep = current - 0xCu;
    if (old_rep != empty) {
        const std::uint32_t count = call_keep(rt, ctx, 0x08B60804u, {current - 4u, 0xFFFFFFFFu});
        if (static_cast<std::int32_t>(count) <= 0) (void)call_keep(rt, ctx, release, {old_rep, frame.at(0u)});
    }
    put(rt, self, next);
    ctx.gpr[2] = self;
}

// Vector erase of reference-counted pointers (50 instructions; vector<holder>::erase(first, last)): a0 = the vector {begin, end, ...}, a1 = the destination
// (first), a2 = the first element kept. The elements from a2 to the end are assigned one by one to the destination and up (func_08A5BAD8(dst, *src), skipped when
// the two addresses are the same), then `destroy`(dst_end, end, &frame) destroys what is left, and end -= (a2 - a1) & ~3. v0 = the destination.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a positive count (the `blez` falls into the loop; the `beq` skips the assignment when
// source and destination are the same, its delay slot sets a0; the `bne` repeats until the counter reaches the count). The compared cases have nothing to move.
void vector_erase_pointers(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t destroy) {
    const std::uint32_t self = ctx.gpr[4], destination = ctx.gpr[5], from = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const std::int32_t count = static_cast<std::int32_t>(word(rt, self + 4u) - from) >> 2;
    std::uint32_t source = from, target = destination;
    for (std::int32_t i = 0; i < count; ++i) {
        if (source != target) (void)call_keep(rt, ctx, 0x08A5BAD8u, {target, word(rt, source)});
        source += 4u;
        target += 4u;
    }
    (void)call_keep(rt, ctx, destroy, {target, word(rt, self + 4u), frame.at(0u)});
    const std::uint32_t end = word(rt, self + 4u) - ((from - destination) & ~3u);
    put(rt, self + 4u, end);
    ctx.gpr[2] = destination;
    ctx.gpr[3] = end;
}

// New holder from a temporary (43 instructions; batch 78's "new holder" with a temporary built first): t = a temporary holder on the frame (func_08A69B3C(&t)),
// o = new 24-byte block (func_08A5BC20(24, 4)), `ctor`(o, &t) constructs it, o[0] = vtable, o[5] = the extra argument (a2 in func_08B86FB0's shape, a3 in func_08B8705C's), the temporary is disposed (func_08A69D68(&t)); a holder slot
// frame[0] = o; func_08A5D414(&frame[4], &frame[0]) fills the holder frame[4], func_08A7C5C8(a0, &frame[4]) hands it over and func_08A5B9EC(&frame[4]) releases it.
// The result is the release's.
// Branches: none, the function is straight-line.
void new_holder_temp(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t ctor, std::uint32_t vtable, std::uint32_t extra) {
    const std::uint32_t target = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    (void)call_keep(rt, ctx, 0x08A69B3Cu, {frame.at(8u)});
    const std::uint32_t object = call_keep(rt, ctx, kAllocate, {24u, 4u});
    (void)call_keep(rt, ctx, ctor, {object, frame.at(8u)});
    put(rt, object, vtable);
    put(rt, object + 0x14u, extra);
    (void)call_keep(rt, ctx, 0x08A69D68u, {frame.at(8u)});
    put(rt, frame.at(0u), object);
    (void)call_keep(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    (void)call_keep(rt, ctx, 0x08A7C5C8u, {target, frame.at(4u)});
    take(ctx, call_keep(rt, ctx, kReleaseLocal, {frame.at(4u)}, {}));
}

void new_holder_temp_a2(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t ctor, std::uint32_t vtable) {
    new_holder_temp(rt, ctx, ctor, vtable, ctx.gpr[6]);
}
void new_holder_temp_a3(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t ctor, std::uint32_t vtable) {
    new_holder_temp(rt, ctx, ctor, vtable, ctx.gpr[7]);
}

// Erase a string-keyed subtree with a holder (44 instructions, recursive through its own address; batch 78's "erase_str" plus a holder in each node): a0 = the owner,
// a1 = a node (null: nothing, v0 untouched). For each node, from the first: erase(owner, node[3]); the holder at node + holder_offset is released
// (func_08A5B9EC), the left child node[2] is read before that call; unless the string at node[4] is the shared empty one (0x08D74FD0 + 0xC),
// func_08B60804(string - 4, -1) drops its count and, when the answer is not positive, func_08B8542C(string - 0xC, &frame) frees it; then the node is freed with
// func_08A5BC54(node, node_size, 4) and the walk goes on with the left child. v0 = the last free's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty string (the `beq` lands on the free of the node, a0 = string - 4 from
// its delay slot) and a count above zero after the decrement (the `bgtz` lands on the free of the node).
void erase_release(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_address, std::uint32_t holder_offset, std::uint32_t node_size) {
    const std::uint32_t owner = ctx.gpr[4];
    std::uint32_t node = ctx.gpr[5];
    if (node == 0u) return;
    GuestFrame frame(ctx, 0x30u);
    do {
        (void)call_keep(rt, ctx, self_address, {owner, word(rt, node + 0xCu)});
        const std::uint32_t left = word(rt, node + 8u);
        (void)call_keep(rt, ctx, kReleaseLocal, {node + holder_offset});
        const std::uint32_t string = word(rt, node + 0x10u);
        const std::uint32_t rep = string - 0xCu;
        if (rep != 0x08D74FD0u) {
            const std::uint32_t count = call_keep(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu});
            if (static_cast<std::int32_t>(count) <= 0) (void)call_keep(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
        }
        ctx.gpr[2] = call_keep(rt, ctx, kFree, {node, node_size, 4u});
        node = left;
    } while (node != 0u);
}

// Forward to a member's virtual slot (11 instructions): p = this[member_offset / 4]; no p leaves v0 = 0; otherwise the tail call to the slot at (*(p + vtable_offset)
// + slot) on p, with v0 / v1 as the loads leave them (the slot's address / the vtable).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null member (the `beqz` lands on `jr ra` with v0 = 0, v1 = 0; its delay slot only sets a0).
void member_virtual_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t member_offset, std::uint32_t vtable_offset, std::uint32_t slot) {
    const std::uint32_t member = word(rt, ctx.gpr[4] + member_offset);
    ctx.gpr[2] = 0u;
    ctx.gpr[3] = member;
    if (member == 0u) return;
    const std::uint32_t vtable = word(rt, member + vtable_offset);
    const std::uint32_t target = word(rt, vtable + slot);
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {member});
}


// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Registered wrappers of the families
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08B3FA98 with other constants:
void func_08B3FA6C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { call_then_tail_const(rt, ctx, 0x08B3F838u, 0x00000002u, 0x08B3F7A8u); }

}  // namespace
}  // namespace hot_batch_80
}  // namespace gt::game

#define HOT80(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_80::name, gt::ReturnKind::kind)
// Group 1
// Not registered (every compared case stored the value already there (no case changed memory), so the gate cannot see its stores): HOT80(0x08870448u, func_08870448, Word);
// Not registered (the only compared case saw a null field (nothing stored), so the gate cannot see its store or the tail call): HOT80(0x08BD2D24u, func_08BD2D24, Word);
HOT80(0x08B3FA6Cu, func_08B3FA6C, Word);
// Not registered (its compared cases changed no memory (the family's body is proven through func_08C012FC, but this member's own constants were not seen by a case that changed memory)): HOT80(0x08BF7980u, func_08BF7980, Word);
// Group 2
HOT80(0x08A1AAB8u, func_08A1AAB8, Word);
// Not registered (the compared cases all had an empty range, so the gate cannot see its stores): HOT80(0x08C2B76Cu, func_08C2B76C, Word);
HOT80(0x08BDB970u, func_08BDB970, Word);
HOT80(0x089D9DA4u, func_089D9DA4, Word);
