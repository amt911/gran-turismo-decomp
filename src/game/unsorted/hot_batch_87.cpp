// Hot batch 87: reached functions that no earlier batch has written, picked from the call probe of batch 78 (every function of up to 70 instructions not yet decompiled, run on the five routes with --decomp off;
// batches 85 and 86 are in main, so no address of theirs is taken). Before reading any function its address was searched for in src/ (main and the open PR branches: none). Candidates without VFPU, without imports that the
// harness cannot replay (calls into the import stubs from 0x08C70000 on were left out, so were the sibling initialiser that tail-calls one, func_08AC45F4, and the variadic wrapper func_08C46D74), without endless loops
// and multi-entry blobs (the jump-table switches func_08AEFB40 and func_088A0DD4 among them); each was read by hand word by word with `tools/disasm.py` (branch targets and relocations resolved by the tool, every delay slot
// part of its branch's path; the words of the one jump table, D_08C8B3E8, were read from the ELF).
//
//  - destructors and teardowns (func_0887ED48, func_0886DE00, func_088AF1D0, func_088A11F8, func_08BD67B8, func_08BE46A8, func_089EF8A8, func_08ABF590) with the shared-pointer release (func_0889A4F0, func_08BAEF98, func_08BE45C4, func_08BC0808,
//    func_08BAC9EC, func_08BE0724) and the array destruction (`destroy_elements`);
//  - holder / string-temporary accessors of the script classes (func_08A83474, func_08A83AC0, func_08A52F9C, func_08A20EC0, func_089ADE38, func_089C0360, func_0880C1DC, func_088797F8, func_0887894C, func_08A57D74, func_08A1503C, func_08A2A724, ...);
//  - constructors with guarded statics (func_0889DA58, func_0892BE4C, func_08809650) and plain constructors (func_08ACFA08, func_08922CF8, func_089E6520, func_0894CD28), vector growth (func_08C4A4AC), a strtok-style split (func_08ABD5EC) and small
//    table or state readers (func_0894D934, func_088D2E78, func_08915DEC, func_08898D30).
//
// Written but not registered (the commented HOT87 lines and each function's comment say why): the two parents func_0880D564 and func_0880D478, whose single call per menu route destroys a member object with its whole
// decompiled descendant tree (their cases swallowed the compared calls of nine of this batch's destructors; FINDINGS, batch 86), eight that every case stops at a lock, a sleep, a thread start or an import the harness does not replay
// (func_0883B600, func_0897BFEC, func_089C1368, func_089C151C, func_08ABAFCC, func_08AC2BD8, func_08BCFEF8, func_08BD787C), three without a compared case that changed memory (func_0888CFCC, func_08ABECA0, func_08B8ECAC) and func_08B9355C, compared only with a null node.
// Five functions that only run inside the cases of their decompiled parents (the destructors of the members those parents destroy) are registered NESTED (return contract audited: `tools.contract_audit` 0), so the gate
// verifies them through the parents' equal cases: func_0889A4F0, func_088A11F8, func_088A23EC, func_088AF1D0, func_08BD67B8.
//
// Compared on their main path but with a side path read from the asm only (each comment lists what the cases did not take; the helpers `release_body` / `release_string` never met the shared empty body, `destroy_elements` never an empty
// array, `drop_holder` never a null holder): func_08A57D74 (mode 0), func_08A20EC0 and func_089C0360 (their second half), func_089ADE38 (the setter half), func_08A52F9C (n > 0), the counter releases of func_08BC0808, func_08BAC9EC,
// func_08BD67B8, func_08BE45C4, func_08BAEF98 (the old pointer's release) and func_0889A4F0 (its early returns), func_088A23EC (the tail call), func_08ABD5EC (all tokens found), func_0881D450 (a pair other than -1:-1),
// func_08C4A4AC (a vector that already holds enough, a non-null old block), func_08BE0724 (the virtual pointer-to-member) and func_0894D934 (which jump-table entries the cases used is not told by any branch).
// Measured: the gate ran with every route time doubled (the host was loaded: FINDINGS).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f14): the ones it leaves alone keep the caller's value, which call_guest copies from ctx.
// Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's), and the callee-saved registers (s0-s7, fp) hold the original's values around the calls (`SavedRegs`
// restores the entry values on the way out, like the original's epilogue): a callee may store the caller's s0 (FINDINGS, batch 84). The delay slot of a `jal` runs BEFORE the call: a move from v0 there captures the
// PREVIOUS call's result (func_0880D478 took the allocation for it and faulted in the first gate; FINDINGS).
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_87 {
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

// The callee-saved registers s0-s7 and fp as they were at entry: the original saves them in its frame and restores them before it returns or tail-calls.
class SavedRegs {
public:
    explicit SavedRegs(psprecomp::AllegrexContext &ctx) : ctx_(ctx) {
        for (unsigned i = 0; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
        saved_fp_ = ctx.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = saved_fp_;
    }
    SavedRegs(const SavedRegs &) = delete;
    SavedRegs &operator=(const SavedRegs &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    std::uint32_t saved_[8];
    std::uint32_t saved_fp_;
};

inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08A83AC0(this, out, a2, ptr): o = *ptr (null: func_08A5BB7C(D_08CB168C) runs first); lo:hi = o's vtable slot 0x40 called with (o); flag = (this[0x1C]:this[0x18]) < lo:hi as a signed 64-bit compare; func_08A97A6C(sp, flag), unless `out` is sp func_08A5BAD8(out, [sp]);
// func_08A5B9EC(sp). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): the object *ptr is never null (the `bnez s0` at 0x08A83AEC), the flag is always 0: the high words are equal (`slt` at 0x08A83B10 never 1, the `bne s3, v1` at 0x08A83B20 never taken) and the low word of this is never below the answer's (`beqz v0` at 0x08A83B28 always taken: a1 = 1 at 0x08A83B30 never ran), and `out` is never the holder at sp (`beq s1, sp` at 0x08A83B3C).
void func_08A83AC0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[5], ptr = ctx.gpr[7], self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t object = word(rt, ptr);
    ctx.gpr[16] = object;
    ctx.gpr[17] = out;
    const std::uint32_t low = word(rt, self + 0x18u), high = word(rt, self + 0x1Cu);
    ctx.gpr[18] = low;
    ctx.gpr[19] = high;
    ctx.gpr[4] = 0x08CB168Cu;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08CB168Cu});
    const std::uint32_t vtable = word(rt, object);
    const std::uint32_t function = word(rt, vtable + 0x40u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    ctx.gpr[4] = object;
    const GuestResult wide = call_keep(rt, ctx, function, {object}, {});
    ctx.gpr[6] = wide.v0;
    std::uint32_t flag = 0u;
    if (signed_of(high) < signed_of(wide.v1)) flag = 1u;
    else if (high == wide.v1 && low < wide.v0) flag = 1u;
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = flag;
    (void)call_keep(rt, ctx, 0x08A97A6Cu, {frame.at(0u), flag});
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

// func_08BC0808(a0, a1, a2, a3, t0, t1): a copy c of the shared pointer pair at t1 ([0], [4]) is made at sp (the counter at c[4] + 4 incremented when c[4] is non-null, ll / sc); func_08961928(a1, a2, D_088FC2FC, a0, a3, t0, sp, a0) runs;
// then the pair's release: s = c[4], when set: the strong counter at s + 4 is decremented (ll / sc) and, when it was 1, the virtual slot +8 of s runs on s, then the weak counter at s + 8 is decremented and, when it was 1, the slot +0xC runs on s. v0 is the last operation's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-null pair (the `beqz v1` at 0x08BC0834 skips the counter increment; the release of the copy, 0x08BC086C-0x08BC08D0: the strong decrement, the slot +8, the weak decrement, the slot +0xC) never ran: every compared case copied an empty pair -> the increment and the release are read from the asm only.
void func_08BC0808(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7], t0 = ctx.gpr[8], t1 = ctx.gpr[9];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const std::uint32_t pair_low = word(rt, t1), pair_high = word(rt, t1 + 4u);
    put(rt, frame.at(4u), pair_high);
    put(rt, frame.at(0u), pair_low);
    if (pair_high != 0u) {
        put(rt, pair_high + 4u, word(rt, pair_high + 4u) + 1u);
        ctx.gpr[2] = 1u;
    }
    ctx.gpr[4] = a1;
    ctx.gpr[5] = a2;
    ctx.gpr[6] = 0x088FC2FCu;
    ctx.gpr[7] = a0;
    ctx.gpr[8] = a3;
    ctx.gpr[9] = t0;
    ctx.gpr[10] = frame.at(0u);
    ctx.gpr[11] = a0;
    (void)call_keep(rt, ctx, 0x08961928u, {a1, a2, 0x088FC2FCu, a0, a3, t0, frame.at(0u), a0});
    const std::uint32_t shared = word(rt, frame.at(4u));
    ctx.gpr[16] = shared;
    if (shared == 0u) return;
    ctx.gpr[3] = shared + 4u;
    const std::uint32_t strong = word(rt, shared + 4u);
    put(rt, shared + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = strong;
    if (strong != 1u) return;
    const std::uint32_t vtable = word(rt, shared);
    const std::uint32_t function = word(rt, vtable + 8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    (void)call_keep(rt, ctx, function, {shared});
    ctx.gpr[3] = shared + 8u;
    const std::uint32_t weak = word(rt, shared + 8u);
    put(rt, shared + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = weak;
    if (weak != 1u) return;
    const std::uint32_t final_vtable = word(rt, shared);
    const std::uint32_t final_function = word(rt, final_vtable + 0xCu);
    ctx.gpr[3] = final_vtable;
    ctx.gpr[2] = final_function;
    ctx.gpr[4] = shared;
    (void)call_keep(rt, ctx, final_function, {shared});
}

// func_0881D450(out): a holder h at sp + 4 = func_0881BD98(sp + 4) (its object o = *h, null: func_08A5BB7C(D_08C98F48) first); r = func_0881B068(o); func_08A5B9EC(sp + 4); a record at sp + 8 = func_088A79AC(sp + 8, 0); with r[0x10] and r[0x14] not both -1 (the pair r[0x10]:r[0x14]):
// func_088A58A4(sp + 8, -1, r[0x10], r[0x14]) and func_088A599C(sp + 8, r[0xC]); func_08857EE4(sp, sp + 8, 0); unless `out` is sp func_08A5BAD8(out, [sp]); func_08A5B9EC(sp) and func_088A7548(sp + 8). v0 is the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null object (the assertion call skipped by `bnez s0` at 0x0881D484), a pair other than -1:-1 (the `bne v0, a1` at 0x0881D4C8 / `beql v1` at 0x0881D4D0 would run func_088A58A4 and func_088A599C, 0x0881D4D8-0x0881D4E8: read from the asm only) and `out` being sp (the copy skipped by `beq s3, sp`).
void func_0881D450(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t holder = frame.at(4u), record = frame.at(8u);
    ctx.gpr[19] = out;
    ctx.gpr[18] = holder;
    ctx.gpr[4] = holder;
    ctx.gpr[17] = record;
    (void)call_keep(rt, ctx, 0x0881BD98u, {holder});
    const std::uint32_t object = word(rt, holder);
    ctx.gpr[16] = object;
    ctx.gpr[4] = 0x08C98F48u;
    if (object == 0u) (void)call_keep(rt, ctx, 0x08A5BB7Cu, {0x08C98F48u});
    ctx.gpr[4] = object;
    const std::uint32_t found = call_keep(rt, ctx, 0x0881B068u, {object});
    ctx.gpr[4] = holder;
    ctx.gpr[16] = found;
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {holder});
    ctx.gpr[5] = 0u;
    ctx.gpr[4] = record;
    (void)call_keep(rt, ctx, 0x088A79ACu, {record, 0u});
    const std::uint32_t low = word(rt, found + 0x10u), high = word(rt, found + 0x14u);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = record;
    ctx.gpr[6] = low;
    ctx.gpr[7] = high;
    if (low != 0xFFFFFFFFu || high != 0xFFFFFFFFu) {
        (void)call_keep(rt, ctx, 0x088A58A4u, {record, 0xFFFFFFFFu, low, high});
        const std::uint32_t color = word(rt, found + 0xCu);
        ctx.gpr[5] = color;
        ctx.gpr[4] = record;
        (void)call_keep(rt, ctx, 0x088A599Cu, {record, color});
    }
    ctx.gpr[4] = frame.at(0u);
    ctx.gpr[5] = record;
    ctx.gpr[6] = 0u;
    (void)call_keep(rt, ctx, 0x08857EE4u, {frame.at(0u), record, 0u});
    ctx.gpr[4] = out;
    if (out != frame.at(0u)) (void)call_keep(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    ctx.gpr[4] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    ctx.gpr[4] = record;
    (void)call_keep(rt, ctx, 0x088A7548u, {record});
}

// func_08BAC9EC(a0, a1, a2, a3, t0, t1, t2, t3): a copy c of the shared pointer pair at t3 ([0], [1]) is made at sp + 0x10 (the counter at c[4] + 4 incremented when c[4] is non-null, ll / sc) and sp[0] = sp + 0x10; func_08961EF0(a1, a2, a3, t0, D_0889B6B0, a0, t1, t2) runs;
// then the pair's release: s = c[4], when set: the strong counter at s + 4 is decremented (ll / sc) and, when it was 1, the virtual slot +8 of s runs on s, then the weak counter at s + 8 is decremented and, when it was 1, the slot +0xC runs on s. v0 is the last operation's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a non-null pair (the `beqz v1` at 0x08BACA20 skips the counter increment; the release of the copy, 0x08BACA5C-0x08BACAC4) never ran: every compared case copied an empty pair -> the increment and the release are read from the asm only.
void func_08BAC9EC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7], t0 = ctx.gpr[8], t1 = ctx.gpr[9], t2 = ctx.gpr[10], t3 = ctx.gpr[11];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t pair_low = word(rt, t3), pair_high = word(rt, t3 + 4u);
    put(rt, frame.at(0x10u), pair_low);
    put(rt, frame.at(0x14u), pair_high);
    if (pair_high != 0u) {
        put(rt, pair_high + 4u, word(rt, pair_high + 4u) + 1u);
        ctx.gpr[2] = 1u;
    }
    ctx.gpr[2] = frame.at(0x10u);
    ctx.gpr[4] = a1;
    ctx.gpr[5] = a2;
    ctx.gpr[6] = a3;
    ctx.gpr[7] = t0;
    ctx.gpr[8] = 0x0889B6B0u;
    ctx.gpr[9] = a0;
    ctx.gpr[10] = t1;
    ctx.gpr[11] = t2;
    put(rt, frame.at(0u), frame.at(0x10u));
    (void)call_keep(rt, ctx, 0x08961EF0u, {a1, a2, a3, t0, 0x0889B6B0u, a0, t1, t2});
    const std::uint32_t shared = word(rt, frame.at(0x14u));
    ctx.gpr[16] = shared;
    if (shared == 0u) return;
    ctx.gpr[3] = shared + 4u;
    const std::uint32_t strong = word(rt, shared + 4u);
    put(rt, shared + 4u, strong - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = strong;
    if (strong != 1u) return;
    const std::uint32_t vtable = word(rt, shared);
    const std::uint32_t function = word(rt, vtable + 8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = function;
    (void)call_keep(rt, ctx, function, {shared});
    ctx.gpr[3] = shared + 8u;
    const std::uint32_t weak = word(rt, shared + 8u);
    put(rt, shared + 8u, weak - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = weak;
    if (weak != 1u) return;
    const std::uint32_t final_vtable = word(rt, shared);
    const std::uint32_t final_function = word(rt, final_vtable + 0xCu);
    ctx.gpr[3] = final_vtable;
    ctx.gpr[2] = final_function;
    ctx.gpr[4] = shared;
    (void)call_keep(rt, ctx, final_function, {shared});
}

// func_08C4A4AC(this, n): a vector of 16-bit elements (this[0] = begin, this[4] = end, this[8] = end of the capacity) grown to hold n: a negative n only calls func_08B5ADDC(D_08CB4AEC) (the length error; the original goes on with a0 clobbered, read from the asm only).
// With the capacity (this[2] - this[0]) >> 1 below n (unsigned) a new block is allocated (func_08B35DA0(2 n), nothing for n = 0), the elements are moved into it (func_08C499C0(begin, end, block, sp)), the old range is destroyed (func_08C499B0(this[0], this[1], sp + 1))
// and the old block freed (func_08B35254(this[0]), when set); this[0] = block, this[4] = block + 2 size, this[8] = block + 2 n. v0 = block + 2 size (0 without growth).
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): n < 0 (the `bgez a1` at 0x08C4A4CC calls func_08B5ADDC with the original going on with a0 clobbered), n = 0 (`beqz a1` at 0x08C4A508), a vector that already holds enough (the `beqz v0` at 0x08C4A4F4 returns 0) and a non-null old block (the free func_08B35254, `beqz a0` at 0x08C4A548) never ran: every compared case grew an empty vector.
void func_08C4A4AC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], count = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[16] = self;
    if (signed_of(count) < 0) {
        ctx.gpr[4] = 0x08CB4AECu;
        (void)call_keep(rt, ctx, 0x08B5ADDCu, {0x08CB4AECu});
        return;
    }
    const std::uint32_t begin = word(rt, self), end_of_storage = word(rt, self + 8u);
    ctx.gpr[17] = begin;
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(end_of_storage - begin) >> 1);
    const std::uint32_t grow = capacity < count ? 1u : 0u;
    ctx.gpr[2] = grow;
    ctx.gpr[19] = 0u;
    if (grow == 0u) return;
    const std::uint32_t end = word(rt, self + 4u);
    ctx.gpr[18] = end;
    ctx.gpr[20] = 0u;
    ctx.gpr[2] = end - begin;
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 1);
    std::uint32_t block = 0u, bytes = 0u;
    ctx.gpr[21] = size;
    if (count != 0u) {
        bytes = count << 1;
        ctx.gpr[20] = bytes;
        ctx.gpr[4] = bytes;
        block = call_keep(rt, ctx, 0x08B35DA0u, {bytes});
        ctx.gpr[19] = block;
    }
    ctx.gpr[4] = begin;
    ctx.gpr[5] = end;
    ctx.gpr[6] = block;
    ctx.gpr[7] = frame.at(0u);
    (void)call_keep(rt, ctx, 0x08C499C0u, {begin, end, block, frame.at(0u)});
    const std::uint32_t old_begin = word(rt, self), old_end = word(rt, self + 4u);
    ctx.gpr[4] = old_begin;
    ctx.gpr[5] = old_end;
    ctx.gpr[6] = frame.at(1u);
    (void)call_keep(rt, ctx, 0x08C499B0u, {old_begin, old_end, frame.at(1u)});
    const std::uint32_t old_block = word(rt, self);
    ctx.gpr[4] = old_block;
    ctx.gpr[2] = size << 1;
    if (old_block != 0u) {
        (void)call_keep(rt, ctx, 0x08B35254u, {old_block});
        ctx.gpr[2] = size << 1;
    }
    ctx.gpr[3] = block + bytes;
    put(rt, self + 8u, block + bytes);
    ctx.gpr[2] = block + (size << 1);
    put(rt, self + 4u, block + (size << 1));
    put(rt, self, block);
}

}  // namespace
}  // namespace hot_batch_87
}  // namespace gt::game

#define HOT87(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_87::name, gt::ReturnKind::kind)
#define HOT87N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_87::name, gt::ReturnKind::kind)
// Not registered (every case stops at a sleep that would block (not comparable)): HOT87(0x08AC2BD8u, func_08AC2BD8, Word);
// Not registered (no compared case changed memory): HOT87(0x08B8ECACu, func_08B8ECAC, Word);
// Not registered (its case swallows the compared calls of its decompiled descendants: the destructor chain of this[0xEC]; compared 4, equal 4): HOT87(0x0880D564u, func_0880D564, Word);
// Not registered (every case stops at a sleep that would block (not comparable)): HOT87(0x0883B600u, func_0883B600, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x089C1368u, func_089C1368, Word);
// Not registered (every case would start a thread (not comparable)): HOT87(0x089C151Cu, func_089C151C, Word);
// Not registered (no compared case changed memory): HOT87(0x0888CFCCu, func_0888CFCC, Word);
// Not registered (compared only with a null node (the early return: the tree walk, the shared-pointer release and the string release never ran) and no compared case changed memory): HOT87(0x08B9355Cu, func_08B9355C, Word);
// Not registered (no compared case changed memory): HOT87(0x08ABECA0u, func_08ABECA0, Word);
// Not registered (its case swallows the compared calls of its decompiled descendants: the destructor chain of this[0xEC]): HOT87(0x0880D478u, func_0880D478, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x08ABAFCCu, func_08ABAFCC, Word);
// Not registered (every case reaches an import stub (not comparable: sceDisplay)): HOT87(0x0897BFECu, func_0897BFEC, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x08BD787Cu, func_08BD787C, Word);
// Not registered (every case stops on a held LwMutex (not comparable)): HOT87(0x08BCFEF8u, func_08BCFEF8, Word);
HOT87(0x08A83AC0u, func_08A83AC0, Word);
HOT87(0x08BC0808u, func_08BC0808, Word);
HOT87(0x0881D450u, func_0881D450, Word);
HOT87(0x08BAC9ECu, func_08BAC9EC, Word);
HOT87(0x08C4A4ACu, func_08C4A4AC, Word);
