// Hot batch 85: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with
// --decomp off; batch 84 = PR #206 excluded with --exclude-ref origin/decomp/hot-batch-84, and no address that #206 writes, registers or leaves unregistered is taken here). Before reading any function its
// address was searched for in src/ and in the branch of batch 84. The pool of hot singles is nearly drained (the hot ones left are VFPU, multi-entry or tangled), so this batch takes medium functions
// (10-60 instructions) the routes reach a few times and callees of already-decompiled functions; each was read by hand word by word with `tools/disasm.py` (branch targets and relocations resolved by the
// tool, every delay slot part of its branch's path).
//
//  - settings loaders that turn the bytes of the settings table at 0x08CDE508 into floats (func_089571E0, func_08958354, func_08954F2C, func_0894F438);
//  - a 64-bit counter wait (func_08B1C590), vector erases (func_08BBB6F8, func_08C49B00, func_08C46DDC), a lookup in a sorted table (func_08C40C90, func_08C40B9C), a final insertion sort (func_08BDA64C),
//    a tree insert (func_08B93F38), a tree swap (func_08C1CE44), constructors and forwarders (func_08BD3F30, func_08BD3650, func_088744FC, func_08884420, func_088FA158, func_088F9970, ...).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest copies from ctx.
// Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's; a callee that sets no v0 hands the previous one on).
//
// Written but not registered (their comments and the notes at the registrations say why): func_08B1C590 (every case reaches a thread wait), func_08A4D508 / func_08AD5460 / func_08B32228 (every case reaches
// an import the harness does not replay or a sleep), func_08BBB6F8 / func_08C49B00 / func_08C1CE44 (the compared cases changed no memory: erases at the end of an array, swaps of empty trees) and func_08BEE82C /
// func_08BDA64C / func_08947A30 (every compared call took the early exit; the loop, the insertion sort and the formula never ran).
//
// Compared on their main path but with a side path read from the asm only (each comment lists what the cases did not take): func_08C48120 (the element address: every index was -1), func_08BB3AE4 (the append in
// place: the array was always full), func_08B64CD0 (a1 != 0), func_08B93F38 (the key comparison), func_08B5D1E0 (the release), func_088A79AC (kind != 0), func_08C40554 (one round of the loop only),
// func_08A62D08 (the grow path), func_08ADDE30 (the failure exit), func_08B1AEAC (the exhausted count) and func_08AD97D8 (indexes of 3 or more).

#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_85 {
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
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::int8_t byte_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline std::int16_t half_at(psprecomp::Runtime &rt, std::uint32_t address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
// cvt.s.w of an integer register (mtc1 + cvt.s.w).
inline float to_float(std::uint32_t value) { return static_cast<float>(static_cast<std::int32_t>(value)); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_088744FC(this) and func_08884420(this): the same shape: func_0887E1E0(this), this[0] = the vtable; a block (func_08B62344(SIZE)) is initialised by func_08874338 / func_08884314 and stored at this[0xC]; a
// function-local static (guard byte, object) is built on first use: when the guard byte is 0 and func_08B6441C(guard) lets this caller build it, the static gets its vtable and func_08B64494(guard) releases
// the guard; this[0x10] = the static's address. func_08884420 then tail-calls func_088824F8(this, 0).
struct StaticObjectShape {
    std::uint32_t vtable, size, initialiser, guard, object, object_vtable;
};

void static_object_constructor(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const StaticObjectShape &shape) {
    const std::uint32_t self = ctx.gpr[4];
    (void)call_keep(rt, ctx, 0x0887E1E0u, {self});
    put(rt, self, shape.vtable);
    const std::uint32_t block = call_keep(rt, ctx, 0x08B62344u, {shape.size});
    (void)call_keep(rt, ctx, shape.initialiser, {block});
    put(rt, self + 0xCu, block);
    ctx.gpr[3] = 0x08D70000u;
    ctx.gpr[2] = 0x08D70000u;
    const std::uint32_t flag = static_cast<std::uint32_t>(static_cast<std::int32_t>(byte_at(rt, shape.guard)));
    ctx.gpr[5] = flag;
    ctx.gpr[4] = shape.guard;
    if (flag == 0u) {
        const std::uint32_t built = call_keep(rt, ctx, 0x08B6441Cu, {shape.guard});
        ctx.gpr[5] = 0x08D70000u;
        ctx.gpr[4] = shape.guard;
        if (built != 0u) {
            ctx.gpr[2] = shape.object_vtable;
            put(rt, shape.object, shape.object_vtable);
            (void)call_keep(rt, ctx, 0x08B64494u, {shape.guard});
        }
    }
    put(rt, self + 0x10u, shape.object);
}

// func_08C40C90(tree, index, key) and func_08C40B9C(tree, index, key): the key is kept on the stack; end = tree + index * 8; for a non-null tree, found = LOOKUP(tree, end, &key) (func_08C40C04 / func_08C40B10);
// a result other than `end` whose first word passes func_08B35FD8(found[0], key) == 0 is the answer, else 0 (a null tree answers 0 too).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null tree (the `beqz` to 08C40CDC / 08C40BE8), a lookup that answers `end` (the `beq`) and func_08B35FD8 answering non-zero (the final `beqz`): every compared call finds the entry (answer = the entry).
void lookup_in_tree(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t lookup) {
    const std::uint32_t tree = ctx.gpr[4], key = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const std::uint32_t end = tree + (ctx.gpr[5] << 3);
    put(rt, frame.at(0u), key);
    ctx.gpr[5] = end;
    ctx.gpr[6] = frame.at(0u);
    std::uint32_t found = 0u;
    if (tree != 0u) {
        const std::uint32_t result = call_keep(rt, ctx, lookup, {tree, end, frame.at(0u)});
        if (result != end) {
            ctx.gpr[4] = word(rt, result);
            ctx.gpr[5] = word(rt, frame.at(0u));
            const std::uint32_t verdict = call_keep(rt, ctx, 0x08B35FD8u, {word(rt, result), word(rt, frame.at(0u))});
            ctx.gpr[2] = result;
            if (verdict == 0u) found = result;
        }
    }
    ctx.gpr[2] = found;
}
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_088A6508(this, a1) and func_088A6494(this, a1): func_0892F95C(this[0][0x4C0], K, a1) answers a pair (v0, v1) (K = 0x1A / 0x19); unless both words are -1 the object at this[0] + this[0][8] * 0x180 + 0x38 is handed on
// to func_089348D0(object, 0 when v0 == -1 else K, v0, v1) and the answer is 1; both words -1 give 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): func_0892F95C answering a pair whose first word is -1 (the `bne` not taken: a1 = 0 for the call) and the pair (-1, -1) (answer 0 without a call); every compared call has a first word other than -1.
void lookup_then_apply(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t kind) {
    const std::uint32_t self = ctx.gpr[4], a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[6] = a1;
    ctx.gpr[5] = kind;
    const std::uint32_t owner = word(rt, self);
    ctx.gpr[2] = owner;
    const GuestResult pair = call_keep(rt, ctx, 0x0892F95Cu, {word(rt, owner + 0x4C0u), kind, a1}, {});
    ctx.gpr[4] = 0xFFFFFFFFu;
    ctx.gpr[6] = pair.v0;
    ctx.gpr[7] = pair.v1;
    std::uint32_t result = kind;
    if (pair.v0 == 0xFFFFFFFFu) {
        ctx.gpr[5] = 0u;
        result = 0u;
        if (pair.v1 == 0xFFFFFFFFu) {
            ctx.gpr[2] = 0u;
            return;
        }
    }
    const std::uint32_t current = word(rt, self);
    const std::uint32_t slot = static_cast<std::uint32_t>(static_cast<std::int32_t>(byte_at(rt, current + 8u)));
    ctx.gpr[3] = slot;
    const std::uint32_t object = current + (slot << 9) - (slot << 7) + 0x38u;
    ctx.gpr[4] = object;
    ctx.gpr[2] = current;
    (void)call_keep(rt, ctx, 0x089348D0u, {object, result, pair.v0, pair.v1});
    ctx.gpr[5] = 1u;
    ctx.gpr[2] = 1u;
}
// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08B7DCA4(a0, a1): a tail call of func_08B7DCE4(a0, a1, func_08B796C4() + 0x5C, 1). (The code after its `j` is another entry point of the same blob.)
// Branches the routes do not take: none (a straight line).
void func_08B7DCA4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5];
    std::uint32_t reentrant;
    {
        GuestFrame frame(ctx, 0x10u);
        reentrant = call_keep(rt, ctx, 0x08B796C4u, {a0, a1});
    }
    tail_call(ctx, 0x08B7DCE4u, {a0, a1, reentrant + 0x5Cu, 1u});
}

}  // namespace
}  // namespace hot_batch_85
}  // namespace gt::game

#define HOT85(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_85::name, gt::ReturnKind::kind)

// Not registered: every case reaches a wait (kernel isolation: sleep would block): compared 0, not comparable in all cases.
// HOT85(0x08B1C590u, func_08B1C590, DoubleWord);
// Not registered: every compared case swaps two empty trees (no memory changed).
// HOT85(0x08C1CE44u, func_08C1CE44, Word);
// Not registered: every compared range was shorter than 0x88 bytes (only the tail call to func_08BDA574 ran; the insertion loop never did).
// HOT85(0x08BDA64Cu, func_08BDA64C, Word);
// Not registered: the compared cases erase at the end of the array (nothing moves, no memory changed).
// HOT85(0x08BBB6F8u, func_08BBB6F8, Word);
// Not registered: the compared cases erase at the end of the array (nothing moves, no memory changed).
// HOT85(0x08C49B00u, func_08C49B00, Word);
// Not registered: every compared object has a kind other than 7 (the formula after func_089475F0 never ran).
// HOT85(0x08947A30u, func_08947A30, Float);
// Not registered: every compared call had an empty list (the loop that tests, unlinks and frees nodes never ran).
// HOT85(0x08BEE82Cu, func_08BEE82C, Word);
HOT85(0x08B7DCA4u, func_08B7DCA4, Word);
// Not registered: its one call per route is not comparable (import stub 0x08C7A900, ModuleMgrForUser).
// HOT85(0x08A4D508u, func_08A4D508, Word);
// Not registered: its two calls per route are not comparable (kernel isolation: sleep would block).
// HOT85(0x08AD5460u, func_08AD5460, Word);
// Not registered: its one call per route is not comparable (import stub 0x08C7B168, sceUtility).
// HOT85(0x08B32228u, func_08B32228, Word);
