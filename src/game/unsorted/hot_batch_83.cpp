// Hot batch 83: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with
// --decomp off; batch 82 = PR #203 excluded with --exclude-ref origin/decomp/hot-batch-82, and no address that #203 writes, registers or leaves unregistered is taken here). Before reading any function
// its address was searched for in src/ and in the branch of batch 82. The candidates are the reached singles ordered by calls on the five routes, without VFPU, without imports that the harness cannot
// replay (semaphores, the vblank wait, sasCore, threads, setjmp / longjmp), and without functions that are really several entry points; each was read by hand word by word with `tools/disasm.py` (branch
// targets and relocations resolved by the tool, every delay slot part of its branch's path).
//
//  - strings and containers of the engine: append (func_08B89054), range constructor (func_08B85E00), reverse find (func_08BFD224, func_08B7C9E4), substring (func_08B8D96C), representation allocator
//    (func_08B93B20), list / tree walkers and destructors (func_08BEE778, func_08BEEE28, func_08C1ED14, func_08BF913C, func_08A782D8), erase (func_08C01DFC), a sort of 16-bit values (func_08C49140);
//  - the heap's block list (func_08BE3B38, func_08BE40AC, func_08962918, func_089626C8), the thread record stack (func_08B77B1C), guarded statics and static-init holders (func_0890B2F4, func_08B5E0EC, func_08B6441C);
//  - maths: a lerp (func_08BB9130), a sine by range (func_08B66524), quaternion rotation (func_08BAC284, func_08AFEAB8), a component-wise select (func_08C465EC), soft-double helpers (func_08B71A90, func_08B71328);
//  - counters, pools and small initialisers (func_08C3DB68, func_08C3E24C, func_08B1C820, func_08B52730, func_08B344B0, func_08C3C6D4, func_08B515FC, func_08B658FC, func_088A8B14, ...).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest
// copies from ctx. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Compared only on an early exit or a side path (the comment of each function lists what was read from the asm only): func_08C30E0C (count 0 only), func_08A782D8 (empty source only),
// func_08B0B36C (the `*ok = 0` leave only; its success body was first read wrong in the v0 it returns), func_08C49140 (ranges of at most 16 values only), func_08B18A58 (flag clear only),
// func_08BEEE28 (the shared empty representation only), func_08B66524 (quadrant 1 only), func_089445D8 (answers 1 only), func_08ADBFE0 (finds an entry only).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_83 {
namespace {

using namespace gt::game::hot;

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

inline float fbits(std::uint32_t bits) { return std::bit_cast<float>(bits); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline std::int16_t half_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08A32618(this, a1, a2): a temporary holder (on the stack) is filled by func_08A40C24(holder, this[0x40C] - 4), func_08A322A8(this, a1, a2) runs and func_08A5B9EC(holder) destroys the holder;
// v0 is that last call's.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_08A32618(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    (void)call_keep(rt, ctx, 0x08A40C24u, {frame.at(0u), word(rt, self + 0x40Cu) - 4u});
    (void)call_keep(rt, ctx, 0x08A322A8u, {self, a1, a2});
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_08B344B0(this): this[0x24] = this[0x20] = 0 and the import sceKernelCreateLwMutex(this, D_08C93B48, 0x200, 0, 0) as the tail call (its results are the stub's).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_08B344B0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x20u, 0u);
    tail_call(ctx, 0x08C7AAB0u, {self, 0x08C93B48u, 0x200u, 0u, 0u});
}
// func_08B344B0 with other constants:
void func_08B34490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    put(rt, self + 0x24u, 0u);
    put(rt, self + 0x20u, 0u);
    tail_call(ctx, 0x08C7AAB0u, {self, 0x08C93B48u, 0x200u, 0u, 0u});
}

// func_08BFD224(this, character, from): the last position <= from of the byte `character` (compared as a signed byte) in the string this[0] (length at data - 0xC); -1 when there is none or the string is empty.
// v0 = v1 = the position.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty string (v0 = v1 = -1 at once) and a `from` below length - 1 (the `movn` keeps `from`).
void func_08BFD224(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t data = word(rt, ctx.gpr[4]);
    const std::uint32_t length = word(rt, data - 0xCu);
    const std::int32_t wanted = static_cast<std::int8_t>(ctx.gpr[5] & 0xFFu);
    const std::uint32_t from = ctx.gpr[6];
    std::uint32_t found = 0xFFFFFFFFu;
    if (length != 0u) {
        std::uint32_t last = length - 1u;
        if (from < last) last = from;
        const std::uint32_t count = last + 1u;
        for (std::uint32_t taken = 0u; taken != count; ++taken) {
            const std::uint32_t position = count - 1u - taken;
            if (byte_at(rt, data + position) == wanted) {
                found = position;
                break;
            }
        }
    }
    ctx.gpr[3] = found;
    ctx.gpr[2] = found;
}

// func_08BAC284(out, quaternion, vector): the vector (a2[0..2]) rotated by the quaternion {x, y, z, w} (a1[0..3]) as 2 * (R * v) with R built from half-sized products, written to out[0], out[2], out[1] in that
// order (note the swap: the first result goes to +0, the second to +8, the third to +4). The temporaries keep the asm's register names; every multiply is the PSP's.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_08BAC284(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], q = ctx.gpr[5], v = ctx.gpr[6];
    float f0 = float_at(rt, q + 8u), f7 = float_at(rt, q + 4u), f4 = float_at(rt, q);
    const float f12 = psp_mul(f0, f0);
    const float f14 = psp_mul(f7, f7);
    float f1 = float_at(rt, q + 0xCu);
    float f6 = fbits(0x3F000000u);
    float f5 = psp_mul(f4, f4);
    const float f11 = psp_mul(f0, f1);
    const float f15 = psp_mul(f4, f1);
    float f8 = psp_mul(f4, f7);
    f1 = psp_mul(f7, f1);
    f4 = psp_mul(f4, f0);
    f7 = psp_mul(f7, f0);
    float f10 = f6 - f12;
    float f2 = f6 - f14;
    float f3 = f4 - f1;
    const float f13 = f8 + f11;
    float f9 = f15 + f7;
    f6 = f6 - f5;
    f10 = f10 - f5;
    f2 = f2 - f12;
    f8 = f8 - f11;
    f0 = float_at(rt, v);
    f5 = float_at(rt, v + 4u);
    f4 = f4 + f1;
    f3 = psp_mul(f0, f3);
    f9 = psp_mul(f5, f9);
    f2 = psp_mul(f0, f2);
    f8 = psp_mul(f5, f8);
    f6 = f6 - f14;
    f0 = psp_mul(f0, f13);
    f5 = psp_mul(f5, f10);
    f7 = f7 - f15;
    f1 = float_at(rt, v + 8u);
    f2 = f2 + f8;
    f0 = f0 + f5;
    f6 = psp_mul(f1, f6);
    f4 = psp_mul(f1, f4);
    f3 = f3 + f9;
    f1 = psp_mul(f1, f7);
    f2 = f2 + f4;
    f3 = f3 + f6;
    f0 = f0 + f1;
    f2 = f2 + f2;
    f3 = f3 + f3;
    f0 = f0 + f0;
    put_float(rt, out, f2);
    put_float(rt, out + 8u, f3);
    put_float(rt, out + 4u, f0);
    ctx.fpr[0] = f0;
}

// func_08B8D96C(out, string, position, count): out[0] = func_08B8D8B4(data + position, data + position + n, &local) with n = min(count, length - position) (unsigned) and data = string[0] (length at data - 0xC).
// A position past the length calls func_08B5AEDC(D_08C9C3CC) first (the error path; it does not come back in the original's use).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): position > length (the func_08B5AEDC(D_08C9C3CC) error call).
void func_08B8D96C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], string = ctx.gpr[5], position = ctx.gpr[6];
    std::uint32_t count = ctx.gpr[7];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t data = word(rt, string);
    const std::uint32_t length = word(rt, data - 0xCu);
    ctx.gpr[8] = data;
    ctx.gpr[3] = length;
    if (length < position) {
        ctx.gpr[4] = 0x08C9C3CCu;
        (void)call_keep(rt, ctx, 0x08B5AEDCu, {0x08C9C3CCu});
    }
    const std::uint32_t rest = length - position;
    if (!(count < rest)) count = rest;
    ctx.gpr[7] = count;
    ctx.gpr[6] = frame.at(0u);
    const std::uint32_t result = call_keep(rt, ctx, 0x08B8D8B4u, {data + position, position + (data + count), frame.at(0u), count});
    put(rt, out, result);
}

// func_08BEE778(list, key): over the circular list whose head is `list` (links at node + 0): node[8] is the owner (0 calls func_08A5BB7C(D_08CA2F7C), the assertion); when func_08A76F20(owner, key) answers
// non-zero the node is destroyed: func_08B5C094(node), func_08A5B9EC(node + 8) and func_08A5BC54(node, 0xC, 4) (a free of 12 bytes, alignment 4). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null owner (the func_08A5BB7C(D_08CA2F7C) assertion call).
void func_08BEE778(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t head = ctx.gpr[4], key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    std::uint32_t current = word(rt, head);
    ctx.gpr[4] = current;
    if (current == head) return;
    for (;;) {
        const std::uint32_t node = current;
        const std::uint32_t owner = word(rt, node + 8u);
        const std::uint32_t next = word(rt, node);
        ctx.gpr[4] = 0x08CA2F7Cu;
        if (owner == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CA2F7Cu});
        ctx.gpr[4] = owner;
        ctx.gpr[5] = key;
        if (call_keep(rt, ctx, 0x08A76F20u, {owner, key}) != 0u) {
            ctx.gpr[4] = node;
            (void)call_keep(rt, ctx, 0x08B5C094u, {node});
            ctx.gpr[4] = node + 8u;
            (void)call_keep(rt, ctx, 0x08A5B9ECu, {node + 8u});
            ctx.gpr[4] = node;
            ctx.gpr[5] = 0xCu;
            ctx.gpr[6] = 4u;
            (void)call_keep(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        }
        current = next;
        ctx.gpr[4] = next;
        if (head == next) break;
    }
}

// func_08C49140(first, last, comparator): a sort of the 16-bit values [first, last) with the comparator pair (comparator[0], comparator[1]) copied to the stack: func_08C49038(first, last, &copy) alone when the
// range holds at most 16 values; otherwise the first 16 are sorted by func_08C49038(first, first + 0x20, &copy) and every following value is inserted with func_08C48FC4(&value, value, &copy) (the copy
// rebuilt on the stack as {comparator[0], the second word reloaded from the first copy}).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a range over 16 values (the first-16 sort, the insertion loop and the `beq s0, s1` leave): every compared range was small, the long path was read from the asm only (the copy of the comparator rebuilt as {comparator[0], the second word reloaded after the first call}, the loop's delay slots: a0 = the old cursor, the cursor +2 before the call).
void func_08C49140(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t first = ctx.gpr[4], last = ctx.gpr[5], comparator = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const bool small = signed_of(last - first) >> 1 < 0x11;
    const std::uint32_t second_word = word(rt, comparator + 4u);
    const std::uint32_t first_word = word(rt, comparator);
    put(rt, frame.at(0xCu), second_word);
    put(rt, frame.at(8u), first_word);
    ctx.gpr[3] = second_word;
    // v0 is the `slti` result (1 for a short range) when func_08C49038 is called: a callee that sets no v0 on its path hands it on, and the Driving
    // Challenges route (a one-value range) compared v0 original 1, decompiled 2 until it was set here.
    ctx.gpr[2] = small ? 1u : 0u;
    if (small) {
        ctx.gpr[5] = last;
        ctx.gpr[6] = frame.at(8u);
        (void)call_keep(rt, ctx, 0x08C49038u, {first, last, frame.at(8u)});
        return;
    }
    std::uint32_t cursor = first + 0x20u;
    ctx.gpr[5] = cursor;
    ctx.gpr[6] = frame.at(8u);
    (void)call_keep(rt, ctx, 0x08C49038u, {first, cursor, frame.at(8u)});
    const std::uint32_t reloaded = word(rt, frame.at(0xCu));
    ctx.gpr[2] = reloaded;  // `lw $v0, 0xC($sp)` before the `beq`
    put(rt, frame.at(0u), first_word);
    put(rt, frame.at(4u), reloaded);
    if (cursor == last) return;
    do {
        const std::uint32_t at = cursor;
        const std::uint32_t value = static_cast<std::uint32_t>(static_cast<std::int32_t>(half_at(rt, at)));
        ctx.gpr[5] = value;
        ctx.gpr[4] = at;
        ctx.gpr[6] = frame.at(0u);
        cursor += 2u;
        (void)call_keep(rt, ctx, 0x08C48FC4u, {at, value, frame.at(0u)});
        ctx.gpr[5] = cursor;
    } while (last != cursor);
}

// func_08C31920(a0, this, source): func_08C31444(source) answers a pair (v0, v1) and func_08C318F8(this, a1, v0, v1) is the tail call.
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_08C31920(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[5], source = ctx.gpr[6];
    GuestResult pair;
    {
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[4] = source;
        pair = call_keep(rt, ctx, 0x08C31444u, {source}, {});
        ctx.gpr[6] = pair.v0;
        ctx.gpr[4] = self;
        ctx.gpr[7] = pair.v1;
    }
    tail_call(ctx, 0x08C318F8u, {self, ctx.gpr[5], pair.v0, pair.v1});
}

// func_08BF913C(tree, node): destroys a chain of 0x18-byte nodes: for each node, the subtree in node[0xC] first (recursively, func_08BF913C(tree, node[0xC])), then the node itself is freed by
// func_08A5BC54(node, 0x18, 4) and the walk continues with node[8] (read before the free) until it is 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a chain of more than one node (`bnez s0`: the walk continues); every compared chain had one node.
void func_08BF913C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t tree = ctx.gpr[4];
    std::uint32_t node = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    if (node == 0u) return;
    for (;;) {
        ctx.gpr[5] = word(rt, node + 0xCu);
        ctx.gpr[4] = tree;
        (void)call_keep(rt, ctx, 0x08BF913Cu, {tree, ctx.gpr[5]});
        const std::uint32_t next = word(rt, node + 8u);
        ctx.gpr[4] = node;
        ctx.gpr[5] = 0x18u;
        ctx.gpr[6] = 4u;
        (void)call_keep(rt, ctx, 0x08A5BC54u, {node, 0x18u, 4u});
        const std::uint32_t follow = next;
        node = next;
        if (follow == 0u) break;
    }
}

// func_08B93B20(length, capacity): allocates a string representation for `length` characters when the old capacity is `capacity`: a length over 0x3FFFFFFC calls func_08B5ADDC(D_08C9F670) (the error);
// a length above the old capacity is raised to twice the capacity when that is bigger; sizes (length + 0x1D) over 0x1000 that grew are rounded up to a whole 0x1000 page (and clamped to 0x3FFFFFFC,
// size 0x40000009); func_08B35DA0(length + 0xD) allocates and the capacity is stored at +4 of the block. v0 = the block.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a length over 0x3FFFFFFC (the error call), a length below twice the old capacity (the doubling), sizes over 0x1000 (the page rounding and the clamp to 0x3FFFFFFC / request 0x40000009) and a zero request; the compared cases take the plain allocation.
void func_08B93B20(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    std::uint32_t length = ctx.gpr[4];
    const std::uint32_t old = ctx.gpr[5];
    constexpr std::uint32_t kMax = 0x3FFFFFFCu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[6] = kMax;
    const std::uint32_t original = length;
    if (kMax < length) {
        ctx.gpr[4] = 0x08C9F670u;
        (void)call_keep(rt, ctx, 0x08B5ADDCu, {0x08C9F670u});
    }
    std::uint32_t request;
    std::uint32_t size = original + 0x1Du;
    if (old < original) {
        const std::uint32_t twice = old << 1;
        if (original < twice) length = twice;
        size = length + 0x1Du;
    }
    request = length + 0xDu;
    ctx.gpr[3] = size;
    if (!(size < 0x1001u) && old < length) {
        size = 0x1000u - (size & 0xFFFu);
        ctx.gpr[3] = size;
        length += size;
        request = length + 0xDu;
        if (kMax < length) {
            length = kMax;
            request = 0x40000009u;
        }
    }
    ctx.gpr[2] = 0u;
    if (request != 0u) {
        ctx.gpr[4] = request;
        ctx.gpr[2] = call_keep(rt, ctx, 0x08B35DA0u, {request});
    }
    put(rt, ctx.gpr[2] + 4u, length);
}

// func_08BEEE28(list): destroys a circular list of 12-byte nodes whose [8] is the characters of a string representation: for every node the representation (characters - 0xC) that is not the shared empty
// one (D_08D74FD0) gets func_08B60804(characters - 4, -1) (the reference count decrement); a result of 0 or less runs func_08B8542C(representation, &local); the node is freed by func_08A5BC54(node, 0xC, 4).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty list, a representation other than the shared empty one (the func_08B60804 decrement and, for an answer of 0 or less, func_08B8542C) and a list of more than one node; every compared node held the shared empty representation.
void func_08BEEE28(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t head = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    std::uint32_t node = word(rt, head);
    if (node == head) return;
    for (;;) {
        const std::uint32_t characters = word(rt, node + 8u);
        ctx.gpr[5] = 0xFFFFFFFFu;
        const std::uint32_t next = word(rt, node);
        const std::uint32_t representation = characters - 0xCu;
        ctx.gpr[4] = characters - 4u;
        if (representation != 0x08D74FD0u) {
            const std::uint32_t answer = call_keep(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu});
            ctx.gpr[4] = representation;
            ctx.gpr[5] = frame.at(0u);
            if (!(signed_of(answer) > 0)) (void)call_keep(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
        }
        ctx.gpr[4] = node;
        ctx.gpr[5] = 0xCu;
        ctx.gpr[6] = 4u;
        (void)call_keep(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
        if (next == head) break;
    }
}

// func_08A34DA8(this): f12 = this's float at +0x24, f13 = 0.0, f14 = 1.0 and the tail call func_08A34D78(this).
// Branches: none that the compared cases skip (a straight line, or every branch took both ways).
void func_08A34DA8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    ctx.fpr[12] = float_at(rt, self + 0x24u);
    ctx.fpr[14] = 1.0f;
    ctx.fpr[13] = 0.0f;
    tail_call(ctx, 0x08A34D78u, {self});
}

// func_08B66524(x) (f12): the sine by range: |x| (bit pattern, sign cleared) up to 0x3F490FD8 (pi / 4): func_08B6DEF8(0, x, 0) (the sine kernel: an odd polynomial, x * z); a non-finite x (above 0x7F7FFFFF) answers x - x; otherwise
// func_08B6BAFC(&y) reduces x into y0, y1 (the stack) and the quadrant (v0 & 3): 0 -> kernel_sin(1, y0, y1) (func_08B6DEF8), 1 -> kernel_cos(y0, y1) (func_08B6D564, the 1 - z/2 polynomial), 2 -> -kernel_sin(1, y0, y1), 3 -> -kernel_cos(y0, y1).
// The same shape as batch 81's func_08B662C4 (the cosine by range) with the quadrants swapped, as sin and cos are. f0 is compared (ReturnKind::Float).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-finite x (x - x), the quadrants 0, 2 and 3 (func_08B6DEF8(1) plain / negated, func_08B6D564 negated): the compared cases take |x| below pi / 4 and quadrant 1.
void func_08B66524(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const float x = ctx.fpr[12];
    const std::uint32_t magnitude = std::bit_cast<std::uint32_t>(x) & 0x7FFFFFFFu;
    GuestFrame frame(ctx, 0x20u);
    if (!(signed_of(0x3F490FD8u) < signed_of(magnitude))) {
        ctx.fpr[13] = 0.0f;
        ctx.fpr[0] = call_keep(rt, ctx, 0x08B6DEF8u, {0u}, {x, 0.0f}).f0;
        return;
    }
    if (signed_of(0x7F7FFFFFu) < signed_of(magnitude)) {
        ctx.fpr[0] = x - x;
        return;
    }
    const std::uint32_t quadrant = call_keep(rt, ctx, 0x08B6BAFCu, {frame.at(0u)}, {}).v0 & 3u;
    const float y0 = float_at(rt, frame.at(0u)), y1 = float_at(rt, frame.at(4u));
    ctx.fpr[12] = y0;
    ctx.fpr[13] = y1;
    if ((quadrant & 1u) == 0u) {
        float f0 = call_keep(rt, ctx, 0x08B6DEF8u, {1u}, {y0, y1}).f0;
        if (quadrant == 2u) f0 = -f0;
        ctx.fpr[0] = f0;
    } else {
        float f0 = call_keep(rt, ctx, 0x08B6D564u, {}, {y0, y1}).f0;
        if (quadrant == 3u) f0 = -f0;
        ctx.fpr[0] = f0;
    }
}

}  // namespace
}  // namespace hot_batch_83
}  // namespace gt::game

#define HOT83(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_83::name, gt::ReturnKind::kind)
HOT83(0x08A32618u, func_08A32618, Word);
// Not registered: installing func_08A9DD14 stops ~330 functions that run once at start-up from running at all (calls 0 instead of 1 on every
// route), with 0 mismatches in the gate; its body matches the asm word for word, so the difference is in running its calls nested (call_guest).
// See docs/FINDINGS.md. // HOT83(0x08A9DD14u, func_08A9DD14, Word);
HOT83(0x08B344B0u, func_08B344B0, Word);
HOT83(0x08B34490u, func_08B34490, Word);
HOT83(0x08BFD224u, func_08BFD224, Word);
HOT83(0x08BAC284u, func_08BAC284, Word);
HOT83(0x08B8D96Cu, func_08B8D96C, Word);
HOT83(0x08BEE778u, func_08BEE778, Word);
HOT83(0x08C49140u, func_08C49140, Word);
HOT83(0x08C31920u, func_08C31920, Word);
HOT83(0x08B93B20u, func_08B93B20, Word);
HOT83(0x08BEEE28u, func_08BEEE28, Word);
HOT83(0x08A34DA8u, func_08A34DA8, Word);
HOT83(0x08B66524u, func_08B66524, Float);
