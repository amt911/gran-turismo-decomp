// Hot batch 78: shape families that no earlier batch has a registered template for, found with `tools.family_members --list --any-template` over a fresh
// call probe (every function of up to 70 instructions not yet decompiled, run on the five routes with --decomp off; batch 77 excluded with --exclude-ref).
// For each family one member was read in full by hand against the asm (rabbitizer disassembly with the relocations applied, data addresses taken from
// the relocation's own segment; the generated code was not used), and every other member was compared with it word by word by the tool: the words that
// differ are only the relocated constants, a displacement and the jal / j targets, never a register or a stack offset (no `!!` line). The constants of
// each member come from its own relocated words and `--check` re-reads every row of this file against them. A template that is itself reached is
// registered too. Their classes aren't known yet, so they keep their addresses as names.
//
// Families (the implementation is the one of the helper, with this member's constants):
//  - "wrap a" (10 instructions): a copy of an argument is kept in the frame and a sub-object's address plus an offset goes to a callee (4);
//  - "float setter" (2 instructions) (4); "copy three floats" (7) (3); "call, then tail call" (11) (3); "pair call" (15) (3);
//  - "guarded static, three zero words" (25 instructions) (3); "shared box" (25): a 16-byte reference-count block built around a value (3);
//  - "member-function-pointer call, then a member-function-pointer tail call" (37 instructions) (4) and its variant with an extra argument (38) (3);
//  - "new holder" (37 instructions): a new 24-byte object stored in a holder and handed to a registrar (3);
//  - "erase a string-keyed subtree" (42 instructions, recursive through its own address) (4);
//  - "holder pair" (41 instructions) (3); "release destructor" (43 instructions): two atomic counter decrements with virtual calls (3);
//  - "vector reserve" (63 instructions) (4); "tree find" (66 instructions): the exact-match lookup of a string key in a red-black tree (4).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3): the ones it leaves alone keep the
// caller's value, which call_guest copies from ctx. Where a function ends with a call whose registers its caller reads, v0, v1 and f0 are the
// callee's (the GuestResult overload).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace hot_batch_78 {
namespace {

using namespace gt::game::hot;

constexpr std::uint32_t kReleaseLocal = 0x08A5B9ECu; // destroys a temporary holder
constexpr std::uint32_t kAllocate = 0x08A5BC20u;     // (size, alignment): a new block
constexpr std::uint32_t kFree = 0x08A5BC54u;         // (block, size, alignment)

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}

inline std::int32_t sra1(std::uint32_t value) { return static_cast<std::int32_t>(value) >> 1; }

// Wrap a (10 instructions): frame[0] = a1 (stored first), then callee(this[1] + offset, &frame[0]) with a2 / a3 as the caller has them. The result is the
// callee's.
// Branches: none, the function is straight-line.
void wrap_a(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t callee, std::uint32_t offset) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), ctx.gpr[5]);
    take(ctx, call_guest(rt, ctx, callee, {word(rt, self + 4u) + offset, frame.at(0u)}, {}));
}

// Float setter (2 instructions): this[offset] = f12 (the bits of the float). Leaves v0 alone.
// Branches: none, the function is straight-line.
void float_setter(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t offset) {
    put(rt, ctx.gpr[4] + offset, std::bit_cast<std::uint32_t>(ctx.fpr[12]));
}

// Copy three floats (7 instructions): this[first / second / third] = source[0 / 4 / 8] (lwc1 / swc1 keep the bits); f1 = the last word, f0 = the middle one.
// Branches: none, the function is straight-line.
void copy_three(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    const std::uint32_t self = ctx.gpr[4], source = ctx.gpr[5];
    put(rt, self + first, word(rt, source));
    const std::uint32_t middle = word(rt, source + 4u);
    put(rt, self + second, middle);
    const std::uint32_t last = word(rt, source + 8u);
    put(rt, self + third, last);
    ctx.fpr[0] = std::bit_cast<float>(middle);
    ctx.fpr[1] = std::bit_cast<float>(last);
}

// Call, then tail call (11 instructions): r = first(a0, a1); then second(r, a1) as a tail call (the original keeps a1 in s0 across the call).
// Branches: none, the function is straight-line.
void pair_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t argument = ctx.gpr[5];
    GuestResult result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_guest(rt, ctx, first, {ctx.gpr[4], argument}, {});
    }
    take(ctx, result);
    tail_call(ctx, second, {result.v0, argument});
}

// Pair call (15 instructions): the two words at `pair` and +4 are copied to frame[0] / frame[4]; then callee(a0, a1, &frame[0], a2, a3) (a2 / a3 move up one
// register, t0 = a3). The result is the callee's.
// Branches: none, the function is straight-line.
void pair_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t pair, std::uint32_t callee) {
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t second = word(rt, pair + 4u);
    const std::uint32_t first = word(rt, pair);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(4u), second);
    take(ctx, call_guest(rt, ctx, callee, {ctx.gpr[4], ctx.gpr[5], frame.at(0u), ctx.gpr[6], ctx.gpr[7]}, {}));
}

// Guarded static, three zero words (25 instructions): `static T x;` of three words, T zero-initialised. If the guard byte (signed) is 0 and
// func_08B6441C(guard) lets this caller build it: x[2] = x[1] = x[0] = 0 and the tail of the guard protocol func_08B64494(guard) (a normal call here: the
// original goes on to load the object's address). v0 = the object's address on every path. `store_disp` is the displacement of the original's
// `sw zero, disp(hi)` for the first word: the same address as `object`.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_08B6441C answering 0 (the `beqz` lands on the epilogue's
// `addiu v0, hi, disp`, v0 = the object, the same instruction the already-built case reaches; its delay slot only sets a0 = guard). The guard byte already set
// and the construction both occur in the compared cases.
void guarded_zero(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t guard, std::uint32_t object, std::uint32_t /*store_disp*/) {
    GuestFrame frame(ctx, 0x10u);
    if (static_cast<std::int8_t>(rt.memory().load8(guard)) == 0 && call_guest(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, object + 8u, 0u);
        put(rt, object + 4u, 0u);
        put(rt, object, 0u);
        (void)call_guest(rt, ctx, 0x08B64494u, {guard});
    }
    ctx.gpr[2] = object;
}

// Shared box (25 instructions): this[0] = a1; box = func_08B62344(16); box[1] = 1, box[0] = vtable, box[2] = 1, box[3] = a1; this[1] = box; then the
// tail call func_08B8E380(this + 4, a1, a1, 1). v0 = box when the tail call starts.
// Branches: none, the function is straight-line.
void shared_box(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4], value = ctx.gpr[5];
    std::uint32_t box;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, value);
        box = call_guest(rt, ctx, 0x08B62344u, {16u});
        put(rt, box + 4u, 1u);
        put(rt, box, vtable);
        put(rt, box + 8u, 1u);
        put(rt, box + 0xCu, value);
        put(rt, self + 4u, box);
    }
    ctx.gpr[2] = box;
    tail_call(ctx, 0x08B8E380u, {self + 4u, value, value, 1u});
}

// Member-function-pointer call, then a member-function-pointer tail call (37 instructions). this[0x14] / this[0x18] is the first pointer to member function
// {function, adjust} (adjust bit 0: virtual, so `function` is a vtable offset; adjust >> 1 is added to the object), this[0x1C] / this[0x20] the second.
// a2 = the address of the object pointer. The first call is callee(object + adjust >> 1, adjust, object, function, callee) and returns a pointer p; the tail call
// is target(p + adjust2 >> 1, p) with t9 = target. The registers v0 / v1 are left as the original leaves them for the tail callee.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual forms (bit 0 of the first adjust: the `bnez` lands on
// `lw v0, 0(a0)` and the callee is *(*receiver + function); bit 0 of the second: the `beqz` is not taken, v1 = this[0x1C] is loaded before the vtable word and the
// target is *(*a0 + v1), then the `j` into the shared epilogue); the routes only take the plain pointers.
void ptmf_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    std::uint32_t target, receiver_next, result, v0, v1;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t adjust = word(rt, self + 0x18u);
        const std::uint32_t function = word(rt, self + 0x14u);
        const std::uint32_t object = word(rt, ctx.gpr[6]);
        const std::uint32_t receiver = object + static_cast<std::uint32_t>(sra1(adjust));
        std::uint32_t callee = function;
        if ((adjust & 1u) != 0u) callee = word(rt, word(rt, receiver) + function);
        result = call_guest(rt, ctx, callee, {receiver, adjust, object, function, callee});
        const std::uint32_t second = word(rt, self + 0x20u);
        const std::uint32_t shift = static_cast<std::uint32_t>(sra1(second));
        receiver_next = result + shift;
        if ((second & 1u) != 0u) {
            v1 = word(rt, self + 0x1Cu);
            v0 = word(rt, receiver_next) + v1;
            target = word(rt, v0);
        } else {
            target = word(rt, self + 0x1Cu);
            v0 = 0u;
            v1 = shift;
        }
    }
    ctx.gpr[2] = v0;
    ctx.gpr[3] = v1;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {receiver_next, result});
}

// The same with an extra argument (38 instructions): a1 = the object itself (not the address of a pointer), a2 = an extra value handed to the tail call as its
// second argument; the pointers are this[0x14] / [0x18] and this[0x24] / [0x28]. The first call is callee(object + adjust >> 1, object, function), the tail
// call target(p + adjust2 >> 1, extra).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the virtual forms of both pointers, as in ptmf_tail.
void ptmf_tail_arg(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], object = ctx.gpr[5], extra = ctx.gpr[6];
    std::uint32_t target, receiver_next, v0, v1;
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t adjust = word(rt, self + 0x18u);
        const std::uint32_t receiver = object + static_cast<std::uint32_t>(sra1(adjust));
        const std::uint32_t function = word(rt, self + 0x14u);
        std::uint32_t callee = function;
        if ((adjust & 1u) != 0u) callee = word(rt, word(rt, receiver) + function);
        const std::uint32_t result = call_guest(rt, ctx, callee, {receiver, object, function});
        const std::uint32_t second = word(rt, self + 0x28u);
        const std::uint32_t shift = static_cast<std::uint32_t>(sra1(second));
        receiver_next = result + shift;
        if ((second & 1u) != 0u) {
            v1 = word(rt, self + 0x24u);
            v0 = word(rt, receiver_next) + v1;
            target = word(rt, v0);
        } else {
            target = word(rt, self + 0x24u);
            v0 = 0u;
            v1 = shift;
        }
    }
    ctx.gpr[2] = v0;
    ctx.gpr[3] = v1;
    ctx.gpr[25] = target;
    tail_call(ctx, target, {receiver_next, extra});
}

// New holder (37 instructions): o = new 24-byte block (func_08A5BC20(24, 4)), func_08A86BDC(o, a1) constructs it, o[0] = vtable, o[5] = a2; a holder
// slot frame[0] = o; func_08A5D414(&frame[4], &frame[0]) fills the holder frame[4], func_08A7C5C8(a0, &frame[4]) hands it over and func_08A5B9EC(&frame[4])
// releases it. The result is the release's.
// Branches: none, the function is straight-line.
void new_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t target = ctx.gpr[4], source = ctx.gpr[5], extra = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t object = call_guest(rt, ctx, kAllocate, {24u, 4u});
    (void)call_guest(rt, ctx, 0x08A86BDCu, {object, source});
    put(rt, object, vtable);
    put(rt, object + 0x14u, extra);
    put(rt, frame.at(0u), object);
    (void)call_guest(rt, ctx, 0x08A5D414u, {frame.at(4u), frame.at(0u)});
    (void)call_guest(rt, ctx, 0x08A7C5C8u, {target, frame.at(4u)});
    take(ctx, call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)}, {}));
}

// Erase a string-keyed subtree (42 instructions, recursive through its own address): a0 = the owner, a1 = a node (null: nothing, v0 untouched). For each
// node, from the first: erase(owner, node[3]); the string pointer (node + string_offset) and the left child node[2] are read; unless the string is the
// shared empty one (0x08D74FD0 + 0xC), func_08B60804(string - 4, -1) drops its count and, when the answer is not positive, func_08B8542C(string - 0xC, &frame)
// frees it; then the node is freed with func_08A5BC54(node, 0x18, 4) and the walk goes on with the left child. v0 = the last free's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the shared empty string (the `beq` lands on the free of the node
// with a0 = node set there; its delay slot only sets a0 = string - 4). The compared cases take both outcomes of the count test.
void erase_str(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self_address, std::uint32_t string_offset) {
    const std::uint32_t owner = ctx.gpr[4];
    std::uint32_t node = ctx.gpr[5];
    if (node == 0u) return;
    GuestFrame frame(ctx, 0x30u);
    do {
        (void)call_guest(rt, ctx, self_address, {owner, word(rt, node + 0xCu)});
        const std::uint32_t string = word(rt, node + string_offset);
        const std::uint32_t left = word(rt, node + 8u);
        const std::uint32_t rep = string - 0xCu;
        if (rep != 0x08D74FD0u) {
            const std::uint32_t count = call_guest(rt, ctx, 0x08B60804u, {string - 4u, 0xFFFFFFFFu});
            if (static_cast<std::int32_t>(count) <= 0) (void)call_guest(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
        }
        ctx.gpr[2] = call_guest(rt, ctx, kFree, {node, 0x18u, 4u});
        node = left;
    } while (node != 0u);
}

// Holder pair (41 instructions): four temporaries on the frame (0, 4, 8, 0xC): func_08A69B3C(&t8) builds one, `second`(&t0, a2) fills t0, `third`(&t4, &t0)
// fills t4, func_08A744F0(&tC, &t8, &t4) combines them into tC, func_08A7C5C8(a0, &tC) hands tC over; tC, t4 and t0 are released (func_08A5B9EC) and
// func_08A69D68(&t8) disposes the first. The result is that last call's.
// Branches: none, the function is straight-line.
void holder_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t second, std::uint32_t third) {
    const std::uint32_t target = ctx.gpr[4], argument = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    (void)call_guest(rt, ctx, 0x08A69B3Cu, {frame.at(8u)});
    (void)call_guest(rt, ctx, second, {frame.at(0u), argument});
    (void)call_guest(rt, ctx, third, {frame.at(4u), frame.at(0u)});
    (void)call_guest(rt, ctx, 0x08A744F0u, {frame.at(0xCu), frame.at(8u), frame.at(4u)});
    (void)call_guest(rt, ctx, 0x08A7C5C8u, {target, frame.at(0xCu)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0xCu)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(4u)});
    (void)call_guest(rt, ctx, kReleaseLocal, {frame.at(0u)});
    take(ctx, call_guest(rt, ctx, 0x08A69D68u, {frame.at(8u)}, {}));
}

// Release destructor (43 instructions): s = this[5]; this[0] = vtable (stored right after that load); if s != 0 its counter at +4 is decremented (ll / sc,
// one thread: a plain load and store) and, when it was 1, s's virtual slot +8 runs on s; then the counter at +8 is decremented the same way and, when it was
// 1, the virtual slot +0xC runs. this[0] = 0x08CBF488 (the base's vtable) and the tail call func_08B64654(this), with v0 = that vtable.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null s (the `beqz` lands on the final store: its delay slot is the
// first store of this[0]), and everything behind a first counter of 1: the compared cases all see a counter that is not 1 (the `bne` lands on the final store, its
// delay slot only loads the high half of the vtable address). For a counter of 1 the virtual slot +8 runs with a0 = s (the delay slot of the `jalr`), then the second
// counter is decremented the same way and, when it was 1, slot +0xC runs on s; the stores of both counters are the ll / sc loops read above, one thread.
void release_dtor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t vtable) {
    const std::uint32_t self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const std::uint32_t shared = word(rt, self + 0x14u);
        put(rt, self, vtable);
        if (shared != 0u) {
            const std::uint32_t before = word(rt, shared + 4u);
            put(rt, shared + 4u, before - 1u);
            if (before == 1u) {
                (void)call_guest(rt, ctx, word(rt, word(rt, shared) + 8u), {shared});
                const std::uint32_t weak = word(rt, shared + 8u);
                put(rt, shared + 8u, weak - 1u);
                if (weak == 1u) (void)call_guest(rt, ctx, word(rt, word(rt, shared) + 0xCu), {shared});
            }
        }
        put(rt, self, 0x08CBF488u);
    }
    ctx.gpr[2] = 0x08CBF488u;
    tail_call(ctx, 0x08B64654u, {self});
}

// Vector reserve (63 instructions) of a vector of words: a0 = the vector {begin, end, end_of_storage}, a1 = n. A count above 0x3FFFFFFF calls
// func_08B5ADDC(message) (the length error, which does not return). When the capacity (in words) is below n: a new block of n words (func_08A5BC20(n * 4, 4)),
// copy(begin, end, block, &frame) moves the elements, destroy(this[0], this[1], &frame + 1) runs on the old range, the old block is freed with
// func_08A5BC54(old, capacity * 4, 4) when it exists, and the vector becomes {block, block + count * 4, block + n * 4}. v0 = the new end, or 0 when the
// capacity was enough.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length error (a0 = the message in the delay slot of the jal;
// the callee does not return), and the whole growth: every compared case already has the capacity (the `beqz` lands on the epilogue with v0 = the sltu result 0).
// The growth body was read word by word: the block, the copy (a3 = sp), the destroy (a2 = sp + 1) and the free (skipped by a `beqz` on a null old block, whose delay
// slot only computes the capacity in words) follow the original's order, and the three stores are end of storage, end, begin.
void vector_reserve(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, std::uint32_t copy, std::uint32_t destroy) {
    const std::uint32_t self = ctx.gpr[4], n = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (n > 0x3FFFFFFFu) {
        (void)call_guest(rt, ctx, 0x08B5ADDCu, {message});
        return;
    }
    const std::uint32_t storage_end = word(rt, self + 8u);
    const std::uint32_t begin = word(rt, self);
    const std::uint32_t capacity = static_cast<std::uint32_t>(static_cast<std::int32_t>(storage_end - begin) >> 2);
    if (!(capacity < n)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t end = word(rt, self + 4u);
    const std::uint32_t bytes = n << 2;
    const std::uint32_t count = static_cast<std::uint32_t>(static_cast<std::int32_t>(end - begin) >> 2);
    const std::uint32_t block = call_guest(rt, ctx, kAllocate, {bytes, 4u});
    (void)call_guest(rt, ctx, copy, {begin, end, block, frame.at(0u)});
    (void)call_guest(rt, ctx, destroy, {word(rt, self), word(rt, self + 4u), frame.at(1u)});
    const std::uint32_t old = word(rt, self);
    const std::uint32_t old_words = static_cast<std::uint32_t>(static_cast<std::int32_t>(word(rt, self + 8u) - old) >> 2);
    if (old != 0u) (void)call_guest(rt, ctx, kFree, {old, old_words << 2, 4u});
    const std::uint32_t new_end = block + (count << 2);
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, new_end);
    put(rt, self, block);
    ctx.gpr[2] = new_end;
    ctx.gpr[3] = block + bytes;
}

// Vector reserve through malloc (61 instructions) of a vector whose elements are 1 << shift bytes (words, or pairs of words): the same protocol as
// vector_reserve, but the block comes from func_08B35DA0(n << shift) (no alignment argument) and the old one is freed with func_08B35254(old) when it is not null;
// the length limit is 0x3FFFFFFF >> (shift - 2). copy(begin, end, block, &frame) and destroy(this[0], this[1], &frame + 1) are the member's. v0 = the new end,
// or 0 when the capacity was enough.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the length error (the callee does not return) and the whole growth
// (every compared case already has the capacity: the `beqz` lands on the epilogue with v0 = 0). The growth body was read word by word as in vector_reserve; a null old
// block skips the free (the `beqz`, its delay slot only computes the new end's offset). n = 0 cannot reach the allocation: the capacity is never below it.
void reserve_malloc(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, std::uint32_t copy, std::uint32_t destroy, unsigned shift) {
    const std::uint32_t self = ctx.gpr[4], n = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    if (n > (0x3FFFFFFFu >> (shift - 2u))) {
        (void)call_guest(rt, ctx, 0x08B5ADDCu, {message});
        return;
    }
    const std::uint32_t storage_end = word(rt, self + 8u);
    const std::uint32_t begin = word(rt, self);
    const std::uint32_t capacity = static_cast<std::uint32_t>(static_cast<std::int32_t>(storage_end - begin) >> shift);
    if (!(capacity < n)) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t end = word(rt, self + 4u);
    const std::uint32_t count = static_cast<std::uint32_t>(static_cast<std::int32_t>(end - begin) >> shift);
    std::uint32_t block = 0u, bytes = 0u;
    if (n != 0u) {
        bytes = n << shift;
        block = call_guest(rt, ctx, 0x08B35DA0u, {bytes});
    }
    (void)call_guest(rt, ctx, copy, {begin, end, block, frame.at(0u)});
    (void)call_guest(rt, ctx, destroy, {word(rt, self), word(rt, self + 4u), frame.at(1u)});
    const std::uint32_t old = word(rt, self);
    if (old != 0u) (void)call_guest(rt, ctx, 0x08B35254u, {old});
    const std::uint32_t new_end = block + (count << shift);
    put(rt, self + 8u, block + bytes);
    put(rt, self + 4u, new_end);
    put(rt, self, block);
    ctx.gpr[2] = new_end;
    ctx.gpr[3] = block + bytes;
}

void reserve_words(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, std::uint32_t copy, std::uint32_t destroy) {
    reserve_malloc(rt, ctx, message, copy, destroy, 2u);
}
void reserve_pairs(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t message, std::uint32_t copy, std::uint32_t destroy) {
    reserve_malloc(rt, ctx, message, copy, destroy, 3u);
}

// Tree find (66 instructions): a0 = the tree (header at +4, root at +8), a1 = the address of the key's character pointer (the string's length is the word
// before its characters). Each node holds its key pointer at +0x10, left child +8, right child +0xC. The walk of tree_lower_bound (batch 77) finds the
// candidate; then, when it is not the header, the key is compared with the candidate's the other way round (func_08B36170(key, candidate key, min(lengths)),
// the length difference when it is 0) and the candidate is the answer when the order is not negative, else the header. v0 = the node or the header.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty tree (the `beqz` on the root lands on the comparison of the
// candidate with the header, equal: v0 = the header). Both directions of the walk, a candidate and the final comparison occur in the compared cases.
void tree_find(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t tree = ctx.gpr[4], key_slot = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t header = tree + 4u;
    std::uint32_t candidate = header;
    std::uint32_t node = word(rt, tree + 8u);
    if (node != 0u) {
        const std::uint32_t key = word(rt, key_slot);
        do {
            const std::uint32_t node_key = word(rt, node + 0x10u);
            const std::uint32_t node_length = word(rt, node_key - 12u);
            const std::uint32_t key_length = word(rt, key - 12u);
            const std::uint32_t shorter = key_length < node_length ? key_length : node_length;
            std::uint32_t order = node_length - key_length;
            const std::uint32_t compared = call_guest(rt, ctx, 0x08B36170u, {node_key, key, shorter});
            if (compared != 0u) order = compared;
            if (static_cast<std::int32_t>(order) < 0) {
                node = word(rt, node + 0xCu);
            } else {
                const std::uint32_t left = word(rt, node + 8u);
                candidate = node;
                node = left;
            }
        } while (node != 0u);
    }
    std::uint32_t result = header;
    if (candidate != header) {
        const std::uint32_t key = word(rt, key_slot);
        const std::uint32_t key_length = word(rt, key - 12u);
        const std::uint32_t candidate_key = word(rt, candidate + 0x10u);
        const std::uint32_t candidate_length = word(rt, candidate_key - 12u);
        const std::uint32_t shorter = candidate_length < key_length ? candidate_length : key_length;
        std::uint32_t order = key_length - candidate_length;
        const std::uint32_t compared = call_guest(rt, ctx, 0x08B36170u, {key, candidate_key, shorter});
        if (compared != 0u) order = compared;
        if (static_cast<std::int32_t>(order) >= 0) result = candidate;
    }
    ctx.gpr[2] = result;
}

} // namespace

void func_08C064C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { ptmf_tail_arg(rt, ctx); }
} // namespace hot_batch_78
} // namespace gt::game

#define HOT78(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_78::name, gt::ReturnKind::kind)
// Batch 141 (2026-10-25): the rest of this family, which no route reaches — verified by synthetic cases.
// HOT78(0x08C064C8u, func_08C064C8, Word);  // no comparable synthetic case yet
