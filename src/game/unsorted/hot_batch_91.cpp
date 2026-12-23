// Hot batch 91: reached functions that no earlier batch has written, from the batch-89 probe (`tools.decomp_gate probe b89p`: the five routes with --decomp off over the 1,403 not-yet-done functions of 71-120 instructions). (main includes batch 90, 6,229 functions.) Before reading any function its address
// was searched for in src/ (main and the open PR branches: `gh pr list` shows only the draft spec PR #214, no code; `git branch -r --no-merged origin/main` shows three branches without a function of this list).
//
// After batches 89 and 90 177 of the probe's reached functions were still absent from src/. 28 of them were read and left by those batches (their head comments list them), 7 have VFPU, 17 call the import stubs from 0x08C70000 or jump through a register, and about 25 are float-heavy (more than 12 FPU
// instructions, left for a float batch). `tools.family_members --list --any-template` over the probe logs finds no cluster of two or more pending members that was not already read (the two it lists, func_0883C988 / func_0883CCC8 and func_08BC0DFC / func_08BD0B30, were deferred or unregistered by batches 89-90), so this batch has no
// new masked-shape cluster; the two pairs it does share a body for were found by reading:
//  - `vector_assign<Shift>` (func_08B8AD88 with 2-byte elements, func_08BFBB38 with 4-byte ones): `this = other` for a vector {begin, end, capacity}; the shift is an instruction field (sra / sll / ins), the three callees are the row;
//  - `vector_insert_grow` (the reallocating half of func_08C1ABE0 and func_08C25730, two insertions into a vector of 4-byte elements whose room-left halves differ): its four values (the argument of func_08B5ADDC, the element construct, the range copy, the range destroy) are the row of each member. Both were
//    checked by hand against the words of their members: `tools.family_members --check` reads no row of this file (a template argument is not matched, and the grow rows are arguments of an inner call, not one-line wrappers), so 0 rows were checked that way.
// Every hexadecimal literal of every function was also compared with the function's own disassembly by the new `tools.literal_check` (52 functions, 0 literals missing; its one `--allow` is 0x08AD6AB8:0x3C, the displacement 8 + 0x34 of a store through s3 = s1 + 0x34): a literal typed wrongly on a path no route runs is
// exactly what the gate cannot see (batch 90's 0x11111111 for 0x01111111). The lui / ori values 0x1FFFFFFF, 0xFFF7EEC5, 0x80008001, 0x3FFFFFFF and 0x3E8E38E4 and the bare lui 0x3F800000 were also read digit by digit against their instructions.
//
// Registered (47): func_0882222C, func_0885C5C0, func_0889D738, func_089CB164, func_08A9CB38, func_08AD6AB8, func_08B166F8, func_08B6F37C (a 64-bit pair, `ReturnKind::DoubleWord`), func_08B20A78, func_089BDD18, func_08C20540, func_08A54830, func_08C34FE8, func_08A46DCC, func_08A9FFD0, func_08991490, func_08A206E8, func_0896DFCC, func_08A42E10,
// func_08A32678, func_08A4BBC0, func_08A4412C, func_08A3C544, func_08A4A960, func_08A4BA50, func_08A10468, func_089A44F0, func_08B9A5C4, func_0894D484, func_08988BB8, func_08A6CFC0, func_08C22B54, func_08C1ABE0, func_08C25730, func_08AA6B80, func_08B8AD88, func_08BFBB38, func_08C287AC, func_0880602C, func_08A6F704, func_08A954B8,
// func_089B6408, func_08826C50, func_0899CE20, func_0881D004, func_08898C10, func_0880C9B8. The role words in the comments (holder, string, vector, node, tree, cell, record, list, object, virtual slot, key) describe the shape of the accesses; none is a name from the game. Fourteen of the functions are registered under Adhoc script names in
// config/symbol_addrs.txt (from the registrations of the script classes); the comments keep the func_ names and say only what the asm does.
//
// Written but not registered (the commented HOT91 lines say why): func_089B439C (every case stops on `kernel isolation (LwMutex contention)`), func_089CA118 (the import stub sceIoRead), func_08A235F8 (the import stub sceSasCore::0x33D4AB37), func_08A243FC (`kernel isolation (sleep would block)`) - none compares - and func_08B666E8
// (`calls 0` on all five routes: its probe hits come from calls the dispatcher does not see). Read and left for a later batch: func_08ABEAEC, func_08ACCFF8, func_0884085C, func_088D7794, func_08877B68 and the float-heavy ones.
//
// Compared on their main path but with side paths read from the asm only: each function's comment lists, from `tools.decomp_gate coverage`, what the compared cases did not take and what was checked against the asm by hand. The weakest proofs are in the comments of func_08A9FFD0 (only the early return ran), func_08A4A960 (the loop never ran),
// func_08B9A5C4, func_08C1ABE0 and func_08C25730 (the room-left halves never ran), func_08A10468 and func_08A6F704 (one of two modes ran) and func_08B20A78 (three of four paths). Every registered function was compared at least once.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value. Every call goes through `call_keep` (the callee's v0, v1 and f0 stay in the registers like the original's), and the callee-saved
// registers (s0-s7, fp) hold the original's values around the calls (`SavedRegs` restores the entry values on the way out, like the original's epilogue; `SavedFloat` does the same for $f20): a callee may store the caller's s0 (FINDINGS, batch 84). The delay slot of a `jal` / `jalr` runs BEFORE the call (func_0899CE20's first run faulted
// because its `addu s1, v0, zero` in the delay slot of `jal func_08A5BA08` was read as the call's result), and a `bnel` / `beql` / `bgtzl` delay slot only when the branch is taken. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the early returns; the other caller-saved registers are set to the
// original's value where it is cheap and a callee could read them, not otherwise (the gate compares v0, s0-s7, sp, ra and RAM). The dead stack (spills the original makes and nothing reads) is not reproduced, the harness ignores it; the frames that callees read (holders, records passed by address) are.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_91 {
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

// A floating-point register as it was at entry (the original saves the callee-saved $f20 in its frame and restores it before it returns or tail-calls).
class SavedFloat {
public:
    SavedFloat(psprecomp::AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    psprecomp::AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }

// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}


// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_089B439C(this, object): a holder at sp + 8 is built by func_08A0387C; the record at sp + 0xC = {D_08CCED90, sp + 0x10 cell = D_08D74FD0 + 0xC, -1, sp + 8} is passed to the virtual slot 8 of object (a1 = sp + 0xC); afterwards the record's vtable word is D_08CCD990 and the cell (sp[0x10] - 0xC,
// unless it is D_08D74FD0) is released: func_08B60804(cell - 4, -1) and, when that is not positive, func_08B8542C(cell - 0xC, sp). Then func_089B396C(this, sp + 8), func_08966040(this, 2); the object h = sp[8] (null: func_08A5BB7C(D_08CA5670) first) gets its virtual slot 0x12C called;
// func_089C9C34(sp + 4); the object g = sp[4] (null: func_08A5BB7C(D_08CA56DC) first) is passed to func_089C8294(g, sp + 8); the holders sp + 4 and sp + 8 are destroyed with func_08A5B9EC (v0 is the second one's).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): not compared (see its HOT91 line).
[[maybe_unused]] void func_089B439C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], object = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    constexpr std::uint32_t base = 0x08D74FD0u;
    const std::uint32_t p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu);
    ctx.gpr[16] = base;
    ctx.gpr[19] = self;
    ctx.gpr[20] = p4;
    ctx.gpr[18] = p8;
    ctx.gpr[17] = object;  // the delay slot of the first jal
    (void)call_set(rt, ctx, 0x08A0387Cu, {p8});
    const std::uint32_t vtable = word(rt, object);
    put(rt, frame.at(0x10u), base + 0xCu);
    put(rt, frame.at(0x14u), 0xFFFFFFFFu);
    put(rt, pC, 0x08CCED90u);
    put(rt, frame.at(0x18u), p8);
    const std::uint32_t slot = word(rt, vtable + 8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    (void)call_set(rt, ctx, slot, {object, pC});
    const std::uint32_t cell = word(rt, frame.at(0x10u));
    ctx.gpr[3] = cell;
    ctx.gpr[2] = 0x08CCD990u;
    ctx.gpr[17] = cell - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    put(rt, pC, 0x08CCD990u);
    ctx.gpr[4] = cell - 4u;  // the delay slot of the beq
    if (cell - 0xCu != base) {
        const std::uint32_t count = call_set(rt, ctx, 0x08B60804u, {cell - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = cell - 0xCu;
        ctx.gpr[5] = frame.at(0u);  // the delay slot of the bgtz
        if (signed_of(count) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {cell - 0xCu, frame.at(0u)});
    }
    (void)call_set(rt, ctx, 0x089B396Cu, {self, p8});
    (void)call_set(rt, ctx, 0x08966040u, {self, 2u});
    const std::uint32_t holder = word(rt, p8);
    ctx.gpr[16] = holder;
    if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA5670u});
    const std::uint32_t holder_vtable = word(rt, holder);
    const std::uint32_t holder_slot = word(rt, holder_vtable + 0x12Cu);
    ctx.gpr[2] = holder_vtable;
    ctx.gpr[3] = holder_slot;
    (void)call_set(rt, ctx, holder_slot, {holder});
    (void)call_set(rt, ctx, 0x089C9C34u, {p4});
    const std::uint32_t second = word(rt, p4);
    ctx.gpr[16] = second;
    if (second == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA56DCu});
    (void)call_set(rt, ctx, 0x089C8294u, {second, p8});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p4});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
}

// func_08A9CB38(this, key, value): func_08B344E0(this + 0x4C); n = func_08C2FB58(this + 0xC, key) (a lower-bound search; this + 0x10 is the end node). When n is not the end node the key string's length (the word at data - 0xC) is compared with the one of n's key (n[0x10]): func_08B36170(key data, n's key data,
// the smaller length) gives r (r, or when it is 0 the length difference, is the answer): a non-negative answer stores value at n[0x14]. Otherwise (the end node, or a negative answer) a new node comes from func_08C2FED8(this + 0xC, n, h) with the holder h at sp + 0xC filled by func_08B88F44(h, key) (sp[0x10] = 0 first), its value is stored at [0x14], and
// h's string data is released (func_08B60804(data - 4, -1), then func_08B8542C(data - 0xC, sp) when that is not positive; skipped when it is D_08D74FD0 + 0xC). func_08B3457C(this + 0x4C) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the key being found with a non-negative answer (0x08A9CBDC bgezl: node[0x14] = value, 0x08A9CC48) never happened (every case inserted a new node), func_08B36170 never returned 0 (the length difference, 0x08A9CBD8, was never the answer) and the string data was never released by func_08B8542C (0x08A9CC38-0x08A9CC40: its reference count was never <= 0 at 0x08A9CC20-0x08A9CC24 bgtz, which was always taken). Read from the asm only: those three paths.
void func_08A9CB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], key = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    constexpr std::uint32_t empty = 0x08D74FD0u;
    const std::uint32_t holder = frame.at(0xCu);
    ctx.gpr[22] = self + 0x4Cu;
    ctx.gpr[16] = self + 0x10u;
    ctx.gpr[21] = self + 0xCu;
    ctx.gpr[20] = key;
    ctx.gpr[30] = holder;
    ctx.gpr[23] = value;
    (void)call_set(rt, ctx, 0x08B344E0u, {self + 0x4Cu});
    const std::uint32_t node = call_set(rt, ctx, 0x08C2FB58u, {self + 0xCu, key});
    ctx.gpr[19] = node;
    ctx.gpr[18] = node;
    ctx.gpr[6] = frame.at(8u);  // the delay slot of the beq
    bool inserted = true;
    if (self + 0x10u != node) {
        const std::uint32_t text = word(rt, key);
        std::uint32_t length = word(rt, text - 0xCu);
        ctx.gpr[16] = length;
        put(rt, frame.at(4u), length);
        const std::uint32_t node_text = word(rt, node + 0x10u);
        ctx.gpr[2] = node_text;
        const std::uint32_t node_length = word(rt, node_text - 0xCu);
        ctx.gpr[17] = node_length;
        ctx.gpr[2] = frame.at(4u);
        ctx.gpr[3] = node_length < length ? 1u : 0u;
        put(rt, frame.at(8u), node_length);
        std::uint32_t shorter = node_length < length ? frame.at(8u) : frame.at(4u);
        ctx.gpr[6] = shorter;
        const std::uint32_t difference = length - node_length;
        ctx.gpr[16] = difference;
        shorter = word(rt, shorter);
        ctx.gpr[6] = shorter;
        const std::uint32_t order = call_set(rt, ctx, 0x08B36170u, {text, word(rt, node + 0x10u), shorter});
        ctx.gpr[16] = order != 0u ? order : difference;
        if (signed_of(ctx.gpr[16]) >= 0) {
            put(rt, node + 0x14u, value);  // the delay slot of the bgezl, only when taken
            inserted = false;
        }
    }
    if (inserted) {
        (void)call_set(rt, ctx, 0x08B88F44u, {holder, key});
        put(rt, frame.at(0x10u), 0u);  // the delay slot of the jal below
        const std::uint32_t fresh = call_set(rt, ctx, 0x08C2FED8u, {self + 0xCu, node, holder});
        ctx.gpr[17] = fresh;
        const std::uint32_t data = word(rt, holder);
        ctx.gpr[2] = empty;
        ctx.gpr[5] = 0xFFFFFFFFu;
        ctx.gpr[4] = data - 4u;
        ctx.gpr[16] = data - 0xCu;
        ctx.gpr[18] = fresh;  // the delay slot of the beq
        if (data - 0xCu != empty) {
            const std::uint32_t count = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            ctx.gpr[4] = data - 0xCu;
            ctx.gpr[5] = frame.at(0u);  // the delay slot of the bgtz
            if (signed_of(count) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0u)});
        }
        put(rt, fresh + 0x14u, value);
    }
    (void)call_set(rt, ctx, 0x08B3457Cu, {self + 0x4Cu});
}

// func_08C34FE8(this, key): a search in the tree whose end node is this + 4 and whose root is this[8] (a node: [8] left, [0xC] right, [0x10] a string pointer, [0x14] a word). With w = key[4]: from the root, a node whose [0x14] is below w goes right, one above goes left (remembering it as the candidate
// s4); on equal words the strings are compared (the lengths are the words at data - 0xC; func_08B36170(node's data, key data, the smaller length) gives r, or the length difference when r is 0): a negative answer goes right, otherwise left (and the node is the candidate). Afterwards the candidate (this + 4 when none) is checked: the end node
// is returned as it is; a candidate whose word is above w is returned as the end node; one whose word is below w is the answer; on equal words func_08B36170(key data, candidate's data, the smaller length) (key length - candidate length when 0) negative returns the end node, else the candidate.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the root being null (0x08C35018 beqz), a non-zero func_08B36170 result (it returned 0 each time, so the length difference decided, and the node's string was never shorter than the key's: the minimum was always the key's length, the stack word sp), a negative answer (0x08C3507C bltzl), a candidate equal to the end node (0x08C35094 beq), a candidate with a word below w (0x08C350B4 bnel) and, in the tail comparison, a non-zero result (0x08C350F0 movn) or a negative one (0x08C350F4 bltz) never occurred: every case ended with equal words and equal strings. Read from the asm only: those paths and the minimum-length selections (0x08C35064 movn, 0x08C350DC movz).
void func_08C34FE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], key = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t end = self + 4u;
    ctx.gpr[22] = end;
    ctx.gpr[21] = key;
    std::uint32_t node = word(rt, self + 8u);
    ctx.gpr[18] = node;
    ctx.gpr[20] = end;  // the delay slot of the beqz
    if (node != 0u) {
        const std::uint32_t wanted = word(rt, key + 4u);
        ctx.gpr[19] = wanted;
        std::uint32_t next = 0u;
        for (;;) {
            const std::uint32_t current = word(rt, node + 0x14u);
            ctx.gpr[2] = current;
            ctx.gpr[3] = wanted < current ? 1u : 0u;
            if (current < wanted) {
                next = word(rt, node + 0xCu);
            } else if (wanted < current) {
                next = word(rt, node + 8u);
                ctx.gpr[20] = node;
            } else {
                const std::uint32_t node_text = word(rt, node + 0x10u);
                const std::uint32_t key_text = word(rt, key);
                ctx.gpr[2] = node_text;
                ctx.gpr[4] = key_text;
                ctx.gpr[5] = key_text;
                const std::uint32_t node_length = word(rt, node_text - 0xCu), key_length = word(rt, key_text - 0xCu);
                ctx.gpr[16] = node_length;
                put(rt, frame.at(4u), node_length);
                ctx.gpr[17] = key_length;
                put(rt, frame.at(0u), key_length);
                ctx.gpr[3] = key_length < node_length ? 1u : 0u;
                const std::uint32_t shorter = key_length < node_length ? key_length : node_length;
                ctx.gpr[2] = key_length < node_length ? frame.at(0u) : frame.at(4u);
                const std::uint32_t difference = node_length - key_length;
                ctx.gpr[16] = difference;
                ctx.gpr[6] = shorter;
                const std::uint32_t order = call_set(rt, ctx, 0x08B36170u, {word(rt, node + 0x10u), key_text, shorter});
                ctx.gpr[16] = order != 0u ? order : difference;
                if (signed_of(ctx.gpr[16]) < 0) {
                    next = word(rt, node + 0xCu);  // the delay slot of the bltzl, only when taken
                } else {
                    next = word(rt, node + 8u);
                    ctx.gpr[20] = node;
                }
            }
            ctx.gpr[2] = next;
            ctx.gpr[18] = next;  // the delay slot of the bnez
            node = next;
            if (next == 0u) break;
        }
    }
    const std::uint32_t candidate = ctx.gpr[20];
    ctx.gpr[18] = end;  // the delay slot of the beq
    if (candidate == end) {
        ctx.gpr[2] = end;
        return;
    }
    const std::uint32_t wanted = word(rt, key + 4u);
    const std::uint32_t found = word(rt, candidate + 0x14u);
    ctx.gpr[4] = wanted;
    ctx.gpr[3] = found;
    ctx.gpr[2] = end;
    if (wanted < found) return;
    if (found < wanted) {
        ctx.gpr[18] = candidate;
        ctx.gpr[2] = candidate;
        return;
    }
    const std::uint32_t key_text = word(rt, key);
    ctx.gpr[4] = key_text;
    const std::uint32_t key_length = word(rt, key_text - 0xCu);
    ctx.gpr[16] = key_length;
    put(rt, frame.at(0u), key_length);
    const std::uint32_t candidate_text = word(rt, candidate + 0x10u);
    const std::uint32_t candidate_length = word(rt, candidate_text - 0xCu);
    ctx.gpr[17] = candidate_length;
    ctx.gpr[2] = frame.at(4u);
    ctx.gpr[3] = candidate_length < key_length ? 1u : 0u;
    put(rt, frame.at(4u), candidate_length);
    const std::uint32_t shorter = candidate_length < key_length ? candidate_length : key_length;
    ctx.gpr[2] = candidate_length < key_length ? frame.at(4u) : frame.at(0u);
    const std::uint32_t difference = key_length - candidate_length;
    ctx.gpr[16] = difference;
    ctx.gpr[6] = shorter;
    const std::uint32_t order = call_set(rt, ctx, 0x08B36170u, {key_text, word(rt, candidate + 0x10u), shorter});
    ctx.gpr[16] = order != 0u ? order : difference;
    ctx.gpr[2] = end;  // the delay slot of the bltz
    if (signed_of(ctx.gpr[16]) < 0) return;
    ctx.gpr[18] = candidate;
    ctx.gpr[2] = candidate;
}

// func_08A9FFD0(this, a, b): func_08B85EB8(sp + 8, b, sp + 1); r = func_08A69530(sp + 8); the string data d = sp[8] is released when it is not D_08D74FD0 + 0xC (func_08B60804(d - 4, -1), then func_08B8542C(d - 0xC, sp) when that is not positive); r == 0 returns 0.
// Otherwise func_08A9DD14(sp + 0xC); func_08A6D2D4(sp + 0x10, D_08CFF348); u = sp[0xC] (null: func_08A5BB7C(D_08CB277C) first); k = func_08A9BD30(u); m = k[0] (null: func_08A5BB7C(D_08CB2784) first); func_08A69B3C(sp + 4, b); func_08A7BFD0(m, sp + 0x10, sp + 4); func_08A69D68(sp + 4); q = sp[0x10]:
// non-zero gives func_08A6BFFC(q) and func_08B7C830(this, that result, a) with v0 = 1, zero leaves v0 = 0; the holders sp + 0x10 and sp + 0xC are destroyed with func_08A5B9EC.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): only the shortest path ran: func_08A69530 always returned 0 (0x08AA0050 beqz s1 to 0x08AA0108), the string data was always released with func_08B8542C (0x08AA0040 bgtz never taken). Everything from 0x08AA0058 to 0x08AA0104 is read from the asm only: the constants D_08CFF348, D_08CB277C, D_08CB2784, the holder copies and the bnel / beqz on sp[0x10], including the (v0 = 1) result.
void func_08A9FFD0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], first = ctx.gpr[5], second = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    const std::uint32_t p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    ctx.gpr[18] = second;
    ctx.gpr[16] = p8;
    ctx.gpr[21] = first;
    ctx.gpr[20] = self;
    (void)call_set(rt, ctx, 0x08B85EB8u, {p8, second, frame.at(1u)});
    const std::uint32_t result = call_set(rt, ctx, 0x08A69530u, {p8});
    const std::uint32_t text = word(rt, p8);
    ctx.gpr[4] = text;
    ctx.gpr[17] = result;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[16] = text - 0xCu;
    ctx.gpr[4] = text - 4u;  // the delay slot of the beq
    if (text - 0xCu != 0x08D74FD0u) {
        const std::uint32_t count = call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = text - 0xCu;
        if (signed_of(count) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
    ctx.gpr[16] = 0u;  // the delay slot of the beqz
    if (result == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    ctx.gpr[22] = pC;
    (void)call_set(rt, ctx, 0x08A9DD14u, {pC});
    ctx.gpr[19] = p10;
    (void)call_set(rt, ctx, 0x08A6D2D4u, {p10, 0x08CFF348u});
    const std::uint32_t unit = word(rt, pC);
    ctx.gpr[16] = unit;
    if (unit == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB277Cu});
    const std::uint32_t slot = call_set(rt, ctx, 0x08A9BD30u, {unit});
    const std::uint32_t middle = word(rt, slot);
    ctx.gpr[17] = middle;
    if (middle != 0u) {
        ctx.gpr[16] = p4;  // the delay slot of the bnel, only when taken
    } else {
        (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB2784u});
        ctx.gpr[16] = p4;
    }
    (void)call_set(rt, ctx, 0x08A69B3Cu, {p4, second});
    (void)call_set(rt, ctx, 0x08A7BFD0u, {middle, p10, p4});
    (void)call_set(rt, ctx, 0x08A69D68u, {p4});
    const std::uint32_t pending = word(rt, p10);
    ctx.gpr[4] = pending;
    ctx.gpr[16] = 0u;  // the delay slot of the beqz
    if (pending != 0u) {
        ctx.gpr[16] = 1u;  // the delay slot of the jal below
        const std::uint32_t made = call_set(rt, ctx, 0x08A6BFFCu, {pending});
        ctx.gpr[5] = made;
        (void)call_set(rt, ctx, 0x08B7C830u, {self, made, first});
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p10});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {pC});
    ctx.gpr[2] = ctx.gpr[16];
}

// func_08991490(this): func_08A69B3C(sp, D_08CA3F0C); o = func_08A5BC20(0x38, 4); func_08A7E914(o, sp); the word o is stored at sp + 4 and func_08A76AB4(this, sp + 4) runs; func_08A69D68(sp). With h = this[0] (re-read before each, null: func_08A5BB7C(D_08CA3F18) first) func_08B86FB0(h, name, callback)
// registers five pairs: (D_08CA3F20, 0x08A11E08), (D_08CA3F28, 0x08A11E10), (D_08CA3F2C, 0x08A11E18), (D_08CA3F34, 0x08A11E20), (D_08CA3F44, 0x08A11E28). v0 = this.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null check of this[0] (0x089914EC, 0x0899151C, 0x0899154C, 0x0899157C, 0x089915AC; null-case call D_08CA3F18) never fired.
void func_08991490(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p4 = frame.at(4u);
    ctx.gpr[17] = self;
    (void)call_set(rt, ctx, 0x08A69B3Cu, {p0, 0x08CA3F0Cu});
    const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    ctx.gpr[16] = object;  // the delay slot of the next jal
    (void)call_set(rt, ctx, 0x08A7E914u, {object, p0});
    put(rt, p4, object);  // the delay slot of the jal below
    (void)call_set(rt, ctx, 0x08A76AB4u, {self, p4});
    (void)call_set(rt, ctx, 0x08A69D68u, {p0});
    const struct Pair {
        std::uint32_t name, callback;
    } pairs[] = {{0x08CA3F20u, 0x08A11E08u}, {0x08CA3F28u, 0x08A11E10u}, {0x08CA3F2Cu, 0x08A11E18u}, {0x08CA3F34u, 0x08A11E20u}, {0x08CA3F44u, 0x08A11E28u}};
    for (const Pair &pair : pairs) {
        const std::uint32_t holder = word(rt, self);
        ctx.gpr[16] = holder;
        if (holder == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA3F18u});
        (void)call_set(rt, ctx, 0x08B86FB0u, {holder, pair.name, pair.callback});
    }
    ctx.gpr[2] = self;
}

// The release of a string cell whose data pointer is `data`: nothing happens when data - 0xC is D_08D74FD0 (the shared empty cell), otherwise func_08B60804(data - 4, -1) and, when its result is not positive, func_08B8542C(data - 0xC, flag). Leaves a0 and s0 (or the register `holder`) like the loops below do.
inline void release_cell(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, std::uint32_t flag, unsigned holder) {
    ctx.gpr[holder] = data - 0xCu;
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the beq
    if (data - 0xCu == 0x08D74FD0u) return;
    const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, flag});
}

// func_08A3C544(out): func_08A3A9D0(sp + 0xC); u = sp[0xC] (null: func_08A5BB7C(D_08CAD544) first), s5 = u[0x14]; func_08A5B9EC(sp + 0xC); n = func_08ABCA48(s5); func_08A98C1C(sp + 0x10, n); for each i below n (n <= 0 skips the loop):
// d = the element sp[0x10][0x14] + 4 * i, func_08ABCA74(s5, i) is stored into the string at sp + 4 by func_08B85EB8(sp + 4, that, sp + 1), func_08A6D2D4(sp + 8, sp + 4), d gets the holder copied with func_08A5BAD8(d, sp[8]) unless d is sp + 8, func_08A5B9EC(sp + 8) and the string data
// sp[4] is released (func_08B60804(data - 4, -1), then func_08B8542C(data - 0xC, sp) when not positive; nothing when data - 0xC is D_08D74FD0). After the loop the holder sp + 0x10 is copied to `out` with func_08A5BAD8(out, sp[0x10]) unless it is `out`, and func_08A5B9EC(sp + 0x10) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null check of u (0x08A3C584, D_08CAD544) never fired, n was never 0 or less (0x08A3C5C0 blez: the loop never skipped), the destination equal to sp + 8 (0x08A3C61C) and `out` equal to sp + 0x10 (0x08A3C670) never happened.
void func_08A3C544(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x60u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p1 = frame.at(1u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    put(rt, frame.at(0x20u), out);
    ctx.gpr[17] = pC;
    (void)call_set(rt, ctx, 0x08A3A9D0u, {pC});
    const std::uint32_t object = word(rt, pC);
    ctx.gpr[16] = object;
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAD544u});
    const std::uint32_t source = word(rt, object + 0x14u);
    ctx.gpr[21] = source;
    (void)call_set(rt, ctx, 0x08A5B9ECu, {pC});
    const std::uint32_t count = call_set(rt, ctx, 0x08ABCA48u, {source});
    ctx.gpr[22] = p10;
    ctx.gpr[19] = count;
    (void)call_set(rt, ctx, 0x08A98C1Cu, {p10, count});
    ctx.gpr[2] = word(rt, frame.at(0x20u));  // the delay slot of the blez
    if (signed_of(count) > 0) {
        ctx.gpr[30] = 0x08D74FD0u;
        ctx.gpr[18] = p8;
        ctx.gpr[17] = 0u;
        ctx.gpr[20] = p4;
        ctx.gpr[23] = p1;
        std::uint32_t index = 0u;
        do {
            const std::uint32_t vector = word(rt, p10);
            ctx.gpr[3] = vector;
            const std::uint32_t element = word(rt, vector + 0x14u);
            ctx.gpr[17] = index + 1u;
            ctx.gpr[16] = element + (index << 2);  // the delay slot of the jal below
            const std::uint32_t item = call_set(rt, ctx, 0x08ABCA74u, {source, index});
            (void)call_set(rt, ctx, 0x08B85EB8u, {p4, item, p1});
            (void)call_set(rt, ctx, 0x08A6D2D4u, {p8, p4});
            ctx.gpr[4] = element + (index << 2);
            if (element + (index << 2) != p8) (void)call_set(rt, ctx, 0x08A5BAD8u, {element + (index << 2), word(rt, p8)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
            release_cell(rt, ctx, word(rt, p4), p0, 16u);
            ++index;
        } while (count != index);
        ctx.gpr[3] = word(rt, p10);
        ctx.gpr[2] = word(rt, frame.at(0x20u));
    }
    const std::uint32_t destination = ctx.gpr[2];
    ctx.gpr[5] = word(rt, p10);  // the delay slot of the beq
    if (destination != p10) (void)call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, p10)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p10});
}

// func_08A4A960(out): n = func_08B36278() (stored in s4 before the next call), a = func_08B36284(); func_08A98C1C(sp + 0xC, n); then for each i below n (n <= 0 skips the loop): func_08B85EB8(sp + 4, a[i], sp + 1) fills the string at sp + 4, func_08A6D2D4(sp + 8, sp + 4), the destination
// d = sp[0xC][0x14] + 4 * i gets the holder copied with func_08A5BAD8(d, sp[8]) unless d is sp + 8, func_08A5B9EC(sp + 8), and the string data sp[4] is released (func_08B60804(data - 4, -1), then func_08B8542C(data - 0xC, sp) when not positive; nothing when data - 0xC is D_08D74FD0).
// After the loop the holder sp + 0xC is copied to `out` with func_08A5BAD8(out, sp[0xC]) unless it is `out`, and func_08A5B9EC(sp + 0xC) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the loop never ran: n was always 0 or less (0x08A4A9B0 blez to 0x08A4AA5C); the whole loop body (0x08A4A9C0-0x08A4AA58: func_08B85EB8, func_08A6D2D4, the copy to d, the release of sp[4]) is read from the asm only, and `out` equal to sp + 0xC (0x08A4AA5C) never happened.
void func_08A4A960(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p1 = frame.at(1u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu);
    put(rt, frame.at(0x10u), out);
    ctx.gpr[23] = pC;
    const std::uint32_t count = call_set(rt, ctx, 0x08B36278u, {});
    ctx.gpr[20] = count;  // the delay slot of the next jal
    const std::uint32_t items = call_set(rt, ctx, 0x08B36284u, {});
    ctx.gpr[16] = items;  // the delay slot of the next jal
    (void)call_set(rt, ctx, 0x08A98C1Cu, {pC, count});
    ctx.gpr[2] = word(rt, frame.at(0x10u));  // the delay slot of the blez
    if (signed_of(count) > 0) {
        ctx.gpr[30] = 0x08D74FD0u;
        ctx.gpr[17] = items;
        ctx.gpr[19] = p8;
        ctx.gpr[18] = 0u;
        ctx.gpr[21] = p4;
        ctx.gpr[22] = p1;
        std::uint32_t index = 0u;
        do {
            const std::uint32_t vector = word(rt, pC);
            ctx.gpr[2] = vector;
            const std::uint32_t element = word(rt, vector + 0x14u);
            ctx.gpr[3] = element;
            const std::uint32_t item = word(rt, items + (index << 2));
            ctx.gpr[16] = (index << 2) + element;  // the delay slot of the jal below
            (void)call_set(rt, ctx, 0x08B85EB8u, {p4, item, p1});
            (void)call_set(rt, ctx, 0x08A6D2D4u, {p8, p4});
            const std::uint32_t destination = (index << 2) + element;
            ++index;
            ctx.gpr[18] = index;
            ctx.gpr[17] += 4u;
            ctx.gpr[4] = destination;
            if (destination != p8) (void)call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, p8)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
            release_cell(rt, ctx, word(rt, p4), p0, 16u);
        } while (count != index);
        ctx.gpr[2] = word(rt, pC);
        ctx.gpr[2] = word(rt, frame.at(0x10u));
    }
    const std::uint32_t destination = ctx.gpr[2];
    ctx.gpr[5] = word(rt, pC);  // the delay slot of the beq
    if (destination != pC) (void)call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, pC)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {pC});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// vector_assign<Shift>(copy, destroy, tail): func_08B8AD88 (2-byte elements, Shift 1) and func_08BFBB38 (4-byte elements, Shift 2), the same function twice: this = other for vectors {begin, end, capacity} (this == other returns this). With the other vector's range [ob, oe), bytes = oe - ob, n = bytes >> Shift and nb = n << Shift:
//   - capacity (in elements) below n: block = func_08A5BC20(nb, 4); copy(ob, oe, block, sp); destroy(begin, end, sp + 3); a non-null begin is freed with func_08A5BC54(begin, ((capacity - begin) >> Shift) << Shift, 4); the vector becomes {block, ., block + nb};
//   - size (elements) at least n: func_08B79BAC(begin, ob, bytes) moves the bytes, then tail(begin + bytes, end, sp + 2);
//   - otherwise func_08B79BAC(begin, ob, size << Shift), then copy(ob + ((end - begin) with its low Shift bits cleared), oe, end, sp + 1).
// The end becomes begin' + nb (begin' read again); v0 = this. The shift is an instruction field (`sra` / `sll` / `ins`), so it is a template argument; the three callees are the wrapper's arguments.
template <unsigned Shift>
inline void vector_assign(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t copy, std::uint32_t destroy, std::uint32_t tail) {
    const std::uint32_t self = ctx.gpr[4], other = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = other;
    ctx.gpr[16] = self;
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    const std::uint32_t begin = word(rt, self), capacity_end = word(rt, self + 8u);
    const std::uint32_t other_begin = word(rt, other), other_end = word(rt, other + 4u);
    ctx.gpr[18] = begin;
    ctx.gpr[19] = other_begin;
    ctx.gpr[22] = other_end;
    const std::uint32_t capacity = static_cast<std::uint32_t>(signed_of(capacity_end - begin) >> Shift);
    const std::uint32_t bytes = other_end - other_begin;
    ctx.gpr[20] = bytes;
    const std::uint32_t count = static_cast<std::uint32_t>(signed_of(bytes) >> Shift);
    ctx.gpr[21] = count;
    const std::uint32_t count_bytes = count << Shift;
    ctx.gpr[23] = count_bytes;
    ctx.gpr[2] = capacity < count ? 1u : 0u;
    ctx.gpr[5] = 4u;
    ctx.gpr[4] = count_bytes;  // the delay slot of the beqz
    if (capacity < count) {
        const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {count_bytes, 4u});
        ctx.gpr[17] = block;  // the delay slot of the next jal
        (void)call_set(rt, ctx, copy, {other_begin, other_end, block, frame.at(0u)});
        (void)call_set(rt, ctx, destroy, {word(rt, self), word(rt, self + 4u), frame.at(3u)});
        const std::uint32_t old_begin = word(rt, self);
        const std::uint32_t old_bytes = static_cast<std::uint32_t>(signed_of(word(rt, self + 8u) - old_begin) >> Shift) << Shift;
        ctx.gpr[2] = old_begin;
        ctx.gpr[5] = old_bytes;
        ctx.gpr[6] = 4u;
        ctx.gpr[4] = old_begin;
        if (old_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_begin, old_bytes, 4u});
        ctx.gpr[2] = block + count_bytes;
        ctx.gpr[4] = count_bytes;
        put(rt, self + 8u, block + count_bytes);
        put(rt, self, block);  // the delay slot of the j
    } else {
        const std::uint32_t end = word(rt, self + 4u);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> Shift);
        ctx.gpr[2] = size;
        ctx.gpr[3] = size < count ? 1u : 0u;
        ctx.gpr[6] = bytes;  // the delay slot of the bnez
        if (size >= count) {
            (void)call_set(rt, ctx, 0x08B79BACu, {begin, other_begin, bytes});
            (void)call_set(rt, ctx, tail, {begin + bytes, word(rt, self + 4u), frame.at(2u)});
        } else {
            (void)call_set(rt, ctx, 0x08B79BACu, {begin, other_begin, size << Shift});
            const std::uint32_t this_end = word(rt, self + 4u), this_begin = word(rt, self);
            const std::uint32_t head = word(rt, other), other_stop = word(rt, other + 4u);
            const std::uint32_t done = (this_end - this_begin) & ~((1u << Shift) - 1u);
            (void)call_set(rt, ctx, copy, {head + done, other_stop, this_end, frame.at(1u)});
        }
        ctx.gpr[4] = count << Shift;
    }
    const std::uint32_t front = word(rt, self);
    ctx.gpr[2] = ctx.gpr[4] + front;
    put(rt, self + 4u, ctx.gpr[4] + front);
    ctx.gpr[2] = self;
}
void func_08B8AD88(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vector_assign<1u>(rt, ctx, 0x08B8A654u, 0x08B8A644u, 0x08B8A7C0u); }
void func_08BFBB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { vector_assign<2u>(rt, ctx, 0x08BF8DE8u, 0x08BF8B48u, 0x08BF91D8u); }

// func_08A243FC(out, count, args): count < 2 returns with v0 untouched. Holders sp + 0x10 and sp + 0x14 are built from args[0] and args[1] with func_08A6C410; t = func_08ABB9E8(0); h = sp[0x10] (null: func_08A5BB7C(D_08CAACD8) first) with its virtual slot 0xC called as (sp + 0xC, h); h2 = sp[0x14] (same) with the slot 0xC as (sp + 8, h2);
// r = func_08ABBAE0(t, sp[0xC], sp[8]); the string data sp[8] and then sp[0xC] are released (func_08B60804(data - 4, -1), func_08B8542C(data - 0xC, sp + 1 / sp) when that is not positive; nothing for the shared empty cell D_08D74FD0 + 0xC); func_08A97A6C(sp + 4, r); the holder sp + 4 is copied to `out` with func_08A5BAD8(out, sp[4]) unless it is `out`;
// func_08A5B9EC on sp + 4, sp + 0x14 and sp + 0x10 (v0 is the last one's).
// Not compared by any case (see its HOT91 line): none of its branches was exercised, every path is read from the asm only.
[[maybe_unused]] void func_08A243FC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], count = ctx.gpr[5], args = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    constexpr std::uint32_t empty = 0x08D74FD0u;
    const std::uint32_t p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u), p14 = frame.at(0x14u);
    ctx.gpr[5] = signed_of(count) < 2 ? 1u : 0u;
    ctx.gpr[19] = out;
    ctx.gpr[16] = args;
    if (signed_of(count) < 2) return;
    ctx.gpr[21] = p10;
    ctx.gpr[20] = p14;  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A6C410u, {p10, args});
    (void)call_set(rt, ctx, 0x08A6C410u, {p14, args + 4u});
    const std::uint32_t table = call_set(rt, ctx, 0x08ABB9E8u, {0u});
    ctx.gpr[18] = table;  // the delay slot of the bnez
    std::uint32_t object = word(rt, p10);
    ctx.gpr[16] = object;
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAACD8u});
    std::uint32_t vtable = word(rt, object);
    std::uint32_t slot = word(rt, vtable + 0xCu);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    ctx.gpr[5] = object;
    (void)call_set(rt, ctx, slot, {pC, object});
    object = word(rt, p14);
    ctx.gpr[16] = object;
    ctx.gpr[17] = word(rt, pC);  // the delay slot of the bnez
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAACD8u});
    vtable = word(rt, object);
    slot = word(rt, vtable + 0xCu);
    ctx.gpr[2] = vtable;
    ctx.gpr[3] = slot;
    (void)call_set(rt, ctx, slot, {p8, object});
    const std::uint32_t result = call_set(rt, ctx, 0x08ABBAE0u, {table, ctx.gpr[17], word(rt, p8)});
    ctx.gpr[18] = result;
    const std::uint32_t first = word(rt, p8);
    ctx.gpr[17] = empty;
    ctx.gpr[16] = first - 0xCu;
    std::uint32_t second = 0u;
    if (first - 0xCu == empty) {
        second = word(rt, pC);  // the delay slot of the beql, only when taken
        ctx.gpr[4] = second;
    } else {
        ctx.gpr[4] = first - 4u;
        const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        second = word(rt, pC);  // the delay slot of the bgtz
        ctx.gpr[4] = second;
        if (signed_of(references) <= 0) {
            ctx.gpr[4] = first - 0xCu;
            (void)call_set(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(1u)});
            second = word(rt, pC);
            ctx.gpr[4] = second;
        }
    }
    ctx.gpr[16] = second - 0xCu;
    bool skip_release = second - 0xCu == empty;
    if (skip_release) {
        ctx.gpr[16] = p4;  // the delay slot of the beql, only when taken
    } else {
        ctx.gpr[4] = second - 4u;
        const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        if (signed_of(references) > 0) {
            ctx.gpr[16] = p4;  // the delay slot of the bgtzl, taken
        } else {
            ctx.gpr[4] = ctx.gpr[16];
            (void)call_set(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0u)});
            ctx.gpr[16] = p4;
        }
    }
    (void)call_set(rt, ctx, 0x08A97A6Cu, {p4, result});
    ctx.gpr[5] = word(rt, p4);  // the delay slot of the beq
    if (out != p4) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, p4)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p4});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p14});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p10});
}

// func_089CA118(out, a1, count, args): the holder sp + 8 = func_089B395C(sp + 8, D_08CF6ED8); count <= 0 ends with func_08A5B9EC(sp + 8). Otherwise func_089C5850(sp + 0xC, a1); s6 = 1, but for a count of exactly 2: o = args[1] (null: func_08A5BB7C(D_08CA6304) first) and s6 = its virtual slot 0x30 called with (o).
// u = sp[0xC] (null: func_08A5BB7C(D_08CA63A0) first), p = args[0] (null: func_08A5BB7C(D_08CA6304) first) with its virtual slot 0xC called as (sp + 4, p); func_089C9F24(u, sp + 8, sp + 4, s6); the string data sp[4] is released (func_08B60804(data - 4, -1), func_08B8542C(data - 0xC, sp) when not positive; nothing for the shared empty cell D_08D74FD0 + 0xC);
// the holder sp + 8 is copied to `out` with func_08A5BAD8(out, sp[8]) unless it is `out`; func_08A5B9EC(sp + 0xC) and func_08A5B9EC(sp + 8) end it.
// Not compared by any case (see its HOT91 line): none of its branches was exercised, every path is read from the asm only.
[[maybe_unused]] void func_089CA118(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], source = ctx.gpr[5], count = ctx.gpr[6], args = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu);
    ctx.gpr[20] = p8;
    ctx.gpr[17] = source;
    ctx.gpr[21] = out;
    ctx.gpr[16] = count;
    ctx.gpr[19] = args;
    (void)call_set(rt, ctx, 0x089B395Cu, {p8, 0x08CF6ED8u});
    ctx.gpr[23] = pC;  // the delay slot of the blez
    if (signed_of(count) > 0) {
        (void)call_set(rt, ctx, 0x089C5850u, {pC, source});
        ctx.gpr[2] = 2u;
        ctx.gpr[22] = 1u;  // the delay slot of the bne
        if (count == 2u) {
            const std::uint32_t object = word(rt, args + 4u);
            ctx.gpr[16] = object;
            if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
            const std::uint32_t vtable = word(rt, object);
            const std::uint32_t slot = word(rt, vtable + 0x30u);
            ctx.gpr[3] = vtable;
            ctx.gpr[2] = slot;
            ctx.gpr[22] = call_set(rt, ctx, slot, {object});
        }
        const std::uint32_t unit = word(rt, pC);
        ctx.gpr[18] = unit;
        ctx.gpr[17] = word(rt, args);  // the delay slot of the bnel, only when taken
        if (unit == 0u) {
            (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
            ctx.gpr[17] = word(rt, args);
        }
        const std::uint32_t first = ctx.gpr[17];
        if (first == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
        const std::uint32_t vtable = word(rt, first);
        const std::uint32_t slot = word(rt, vtable + 0xCu);
        ctx.gpr[3] = vtable;
        ctx.gpr[2] = slot;
        ctx.gpr[16] = p4;
        (void)call_set(rt, ctx, slot, {p4, first});  // the delay slot sets a1 = s1
        (void)call_set(rt, ctx, 0x089C9F24u, {unit, p8, p4, ctx.gpr[22]});
        const std::uint32_t data = word(rt, p4);
        ctx.gpr[4] = data;
        ctx.gpr[2] = 0x08D74FD0u;
        ctx.gpr[16] = data - 0xCu;
        ctx.gpr[4] = data - 4u;  // the delay slot of the beq
        if (data - 0xCu != 0x08D74FD0u) {
            const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
            ctx.gpr[4] = data - 0xCu;  // the delay slot of the bgtz
            if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, p0});
        }
        ctx.gpr[5] = word(rt, p8);  // the delay slot of the beq
        if (out != p8) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, p8)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {pC});
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
}

// func_08A954B8(this, out, a2, args): a = the virtual slot 0xD8 of this[0] called with (this); o = args[0] (null: func_08A5BB7C(D_08CB211C) first); b = the virtual slot 0xD8 of o[0] with (o). a != b: func_08A97A6C(sp, 1), the holder sp copied to `out` with func_08A5BAD8(out, sp[0]) unless it is `out`, func_08A5B9EC(sp).
// a == b: x = the slot 0xDC of this[0] with (this, 0); o again (args[0], null: func_08A5BB7C(D_08CB211C) first) with its slot 0xDC as (o, 0) gives y; z = the slot 0xD8 of this[0] with (this); r = func_08B36170(x, y, z); func_08A97A6C(sp + 4, r != 0); the holder sp + 4 is copied to `out` with func_08A5BAD8(out, sp[4]) unless it is `out`; func_08A5B9EC(sp + 4).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null checks of args[0] (0x08A954F4, 0x08A95538; D_08CB211C) and the unequal answers (0x08A95518 bne taken: func_08A97A6C(sp, 1) and the copy of sp) never occurred, `out` equal to sp + 4 (0x08A95594) never either, and func_08B36170 always returned non-zero (a1 = 1).
void func_08A954B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5], args = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p4 = frame.at(4u);
    ctx.gpr[20] = out;
    ctx.gpr[19] = args;
    std::uint32_t vtable = word(rt, self);
    std::uint32_t slot = word(rt, vtable + 0xD8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    ctx.gpr[18] = self;  // the delay slot of the jalr
    const std::uint32_t first = call_set(rt, ctx, slot, {self});
    std::uint32_t object = word(rt, args);
    ctx.gpr[16] = object;
    ctx.gpr[17] = first;  // the delay slot of the bnez
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB211Cu});
    vtable = word(rt, object);
    slot = word(rt, vtable + 0xD8u);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    ctx.gpr[4] = object;  // the delay slot of the jalr
    const std::uint32_t second = call_set(rt, ctx, slot, {object});
    ctx.gpr[4] = p0;  // the delay slot of the bne
    if (first != second) {
        (void)call_set(rt, ctx, 0x08A97A6Cu, {p0, 1u});
        ctx.gpr[5] = word(rt, p0);  // the delay slot of the beq
        if (out != p0) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, p0)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {p0});
        return;
    }
    vtable = word(rt, self);
    slot = word(rt, vtable + 0xDCu);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    ctx.gpr[4] = self;
    ctx.gpr[5] = 0u;  // the delay slot of the jalr
    const std::uint32_t x = call_set(rt, ctx, slot, {self, 0u});
    object = word(rt, args);
    ctx.gpr[16] = object;
    ctx.gpr[21] = x;  // the delay slot of the bnez
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB211Cu});
    vtable = word(rt, object);
    slot = word(rt, vtable + 0xDCu);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    ctx.gpr[4] = object;
    ctx.gpr[5] = 0u;
    ctx.gpr[17] = p4;  // the delay slot of the jalr
    const std::uint32_t y = call_set(rt, ctx, slot, {object, 0u});
    vtable = word(rt, self);
    ctx.gpr[3] = vtable;
    ctx.gpr[16] = y;  // the delay slot of the next load
    slot = word(rt, vtable + 0xD8u);
    ctx.gpr[2] = slot;
    ctx.gpr[4] = self;  // the delay slot of the jalr
    const std::uint32_t z = call_set(rt, ctx, slot, {self});
    ctx.gpr[6] = z;
    ctx.gpr[5] = y;
    ctx.gpr[4] = x;
    const std::uint32_t order = call_set(rt, ctx, 0x08B36170u, {x, y, z});
    ctx.gpr[5] = order != 0u ? 1u : 0u;
    ctx.gpr[4] = p4;  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A97A6Cu, {p4, order != 0u ? 1u : 0u});
    ctx.gpr[5] = word(rt, p4);  // the delay slot of the beq
    if (out != p4) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, p4)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p4});
}

// func_08826C50(out): func_088248E4(sp + 4); u = sp[4] (null: func_08A5BB7C(D_08C99B4C) first), s4 = u[0x14]; func_08A5B9EC(sp + 4); n = func_0885C2B4(s4); func_08A98C1C(sp + 8, n); then for i from 0 while i < n and i < 4 (n <= 0 skips the loop): item = func_0885C1AC(s4, i), func_08A98C1C(sp + 0xC, 2),
// the destination d = sp[8][0x14] + 4 * i gets func_08857EE4(sp, item, 0), the holder sp copied to d with func_08A5BAD8(d, sp[0]) unless d is sp, and func_08A5B9EC on sp and sp + 0xC. After the loop the holder sp + 8 is copied to `out` with func_08A5BAD8(out, sp[8]) unless it is `out`, and func_08A5B9EC(sp + 8) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the null check of u (0x08826C90; D_08C99B4C), n <= 0 (0x08826CCC blez), the destination equal to sp (0x08826D2C beq), the loop ending by `i == n` (0x08826CE4 beq) rather than by `i == 4` (0x08826D4C) and `out` equal to sp + 8 (0x08826D54) never occurred.
void func_08826C50(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu);
    ctx.gpr[17] = p4;
    ctx.gpr[21] = out;
    (void)call_set(rt, ctx, 0x088248E4u, {p4});
    const std::uint32_t unit = word(rt, p4);
    ctx.gpr[16] = unit;
    if (unit == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08C99B4Cu});
    const std::uint32_t list = word(rt, unit + 0x14u);
    ctx.gpr[20] = list;
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p4});
    const std::uint32_t count = call_set(rt, ctx, 0x0885C2B4u, {list});
    ctx.gpr[19] = p8;
    ctx.gpr[17] = count;
    (void)call_set(rt, ctx, 0x08A98C1Cu, {p8, count});
    ctx.gpr[30] = p0;  // the delay slot of the blez
    if (signed_of(count) > 0) {
        ctx.gpr[22] = pC;
        ctx.gpr[18] = 0u;
        ctx.gpr[23] = 4u;  // the delay slot of the j
        std::uint32_t index = 0u;
        for (;;) {
            const std::uint32_t item = call_set(rt, ctx, 0x0885C1ACu, {list, index});
            ctx.gpr[16] = item;  // the delay slot of the next jal
            (void)call_set(rt, ctx, 0x08A98C1Cu, {pC, 2u});
            const std::uint32_t array = word(rt, p8);
            const std::uint32_t destination = word(rt, array + 0x14u) + (index << 2);
            ctx.gpr[2] = array;
            ctx.gpr[3] = index << 2;
            ctx.gpr[16] = destination;
            ctx.gpr[18] = index + 1u;  // the delay slot of the jal below
            (void)call_set(rt, ctx, 0x08857EE4u, {p0, item, 0u});
            ++index;
            ctx.gpr[4] = destination;
            if (destination != p0) (void)call_set(rt, ctx, 0x08A5BAD8u, {destination, word(rt, p0)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {p0});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {pC});
            if (index == 4u) break;
            if (count == index) break;
        }
    }
    ctx.gpr[5] = word(rt, p8);  // the delay slot of the beq
    if (out != p8) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, p8)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
}

// func_08B666E8(a, b): (s2, s3) = the register pair func_08B67E04() leaves (a0 / a1 are the entry ones). With m = the word D_08C96698: m == -1 returns that pair; otherwise func_08B6E4FC(a, b) non-zero returns it too. Otherwise (u, w) = func_08B6E268(a, b) and func_08B71A90(u, w, D_08CB65D8 pair) not positive returns the pair.
// A positive answer builds the record at sp = {1, D_08CB5E30, a, b, a, b, 0, 0, 0} (words 0..3 and 4..8, sp[0x20] = 0) and, unless m == 2, calls func_08B6E524(sp); m == 2 or a zero answer calls func_08B77D40() and stores 0x21 through the pointer it returns. Then, in both cases: sp[0x20] non-zero calls func_08B77D40() and stores sp[0x20] through its pointer;
// the pair returned is (s2, s3) = (sp[0x18], sp[0x1C]). v0 / v1 are that pair.
// Not compared by any case (see its HOT91 line): none of its branches was exercised, every path is read from the asm only.
[[maybe_unused]] void func_08B666E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t first = ctx.gpr[4], second = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    ctx.gpr[17] = second;
    ctx.gpr[16] = first;
    (void)call_keep(rt, ctx, 0x08B67E04u, {});
    ctx.gpr[18] = ctx.gpr[2];
    const std::uint32_t mode = word(rt, 0x08C96698u);
    ctx.gpr[20] = mode;
    ctx.gpr[19] = ctx.gpr[3];
    ctx.gpr[3] = 0xFFFFFFFFu;
    ctx.gpr[4] = first;  // the delay slot of the beq
    const auto finish = [&]() {
        ctx.gpr[2] = ctx.gpr[18];
        ctx.gpr[3] = ctx.gpr[19];
    };
    if (mode != 0xFFFFFFFFu) {
        const std::uint32_t known = call_set(rt, ctx, 0x08B6E4FCu, {first, second});
        ctx.gpr[4] = first;  // the delay slot of the beqz
        if (known != 0u) return finish();
    } else {
        return finish();
    }
    const std::uint32_t reduced = call_set(rt, ctx, 0x08B6E268u, {first, second});
    ctx.gpr[5] = second;
    const std::uint32_t reduced_high = ctx.gpr[3];
    ctx.gpr[6] = word(rt, 0x08CB65D8u);
    ctx.gpr[7] = word(rt, 0x08CB65DCu);
    ctx.gpr[5] = reduced_high;
    ctx.gpr[4] = reduced;  // the delay slot of the jal
    const std::uint32_t answer = call_set(rt, ctx, 0x08B71A90u, {reduced, reduced_high, ctx.gpr[6], ctx.gpr[7]});
    ctx.gpr[2] = 1u;  // the delay slot of the blez
    if (signed_of(answer) <= 0) return finish();
    ctx.gpr[3] = 0x08CB5E30u;
    put(rt, frame.at(0u), 1u);
    put(rt, frame.at(4u), 0x08CB5E30u);
    ctx.gpr[2] = 2u;
    put(rt, frame.at(8u), first);
    put(rt, frame.at(0xCu), second);
    put(rt, frame.at(0x20u), 0u);
    put(rt, frame.at(0x10u), first);
    put(rt, frame.at(0x14u), second);
    put(rt, frame.at(0x18u), 0u);
    put(rt, frame.at(0x1Cu), 0u);  // the delay slot of the beq
    bool failed = mode == 2u;
    if (!failed) {
        const std::uint32_t handled = call_set(rt, ctx, 0x08B6E524u, {frame.at(0u)});
        failed = handled == 0u;
    }
    if (failed) {
        const std::uint32_t slot = call_keep(rt, ctx, 0x08B77D40u, {});
        ctx.gpr[3] = 0x21u;
        put(rt, slot, 0x21u);
    }
    const std::uint32_t errno_value = word(rt, frame.at(0x20u));
    ctx.gpr[2] = errno_value;
    if (errno_value != 0u) {
        const std::uint32_t slot = call_keep(rt, ctx, 0x08B77D40u, {});
        ctx.gpr[3] = word(rt, frame.at(0x20u));
        put(rt, slot, ctx.gpr[3]);
    }
    ctx.gpr[18] = word(rt, frame.at(0x18u));
    ctx.gpr[19] = word(rt, frame.at(0x1Cu));
    finish();
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

}  // namespace
}  // namespace hot_batch_91
}  // namespace gt::game

#define HOT91(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_91::name, gt::ReturnKind::kind)
#define HOT91N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_91::name, gt::ReturnKind::kind)
// Not registered (every case stops on 'kernel isolation (LwMutex contention)': 17 not comparable cases in the fast gate, compared 0): HOT91(0x089B439Cu, func_089B439C, Word);
HOT91(0x08A9CB38u, func_08A9CB38, Word);
HOT91(0x08C34FE8u, func_08C34FE8, Word);
HOT91(0x08A9FFD0u, func_08A9FFD0, Word);
HOT91(0x08991490u, func_08991490, Word);
HOT91(0x08A3C544u, func_08A3C544, Word);
HOT91(0x08A4A960u, func_08A4A960, Word);
HOT91(0x08B8AD88u, func_08B8AD88, Word);
HOT91(0x08BFBB38u, func_08BFBB38, Word);
// Not registered (all 10 cases stop on 'kernel isolation (sleep would block)', compared 0): HOT91(0x08A243FCu, func_08A243FC, Word);
// Not registered (all 12 cases stop on the import stub sceIoRead (not comparable), compared 0): HOT91(0x089CA118u, func_089CA118, Word);
HOT91(0x08A954B8u, func_08A954B8, Word);
HOT91(0x08826C50u, func_08826C50, Word);
// Not registered (calls 0 on all five routes of the fast gate although the batch-89 probe counted 12 hits: the original is only called from code the dispatcher does not see, so nothing is compared): HOT91(0x08B666E8u, func_08B666E8, DoubleWord);
