// Hot batch 95: reached functions of 121-170 instructions left by batch 94 (the probe `tools.decomp_gate probe b93p`; 111 of its 192 reached functions had no `func_X` in src/) and, because that pool is nearly dry, a new probe over 171-230 instructions (`tools.decomp_gate probe b95p`: 348 not-done functions of that size, 104 reached). (main includes batch 94, 6,402 functions.) Before any function was read its address was searched for in src/ (main and the open PR branches: none is open).
//
// How the functions were found: `tools.shapes --skeleton` over the 111 left of the 121-170 pool finds no family (every cluster is one function). Over the 104 reached of the 171-230 pool it finds one: a 182-instruction hinted insertion into a string-keyed red-black tree (hinted_insert: func_08BF70B4 and four members that differ only in the two callees of their own tree: the search for the unique position and the node insertion; `tools.family_members --check` reads the five rows and finds them equal to their words), whose (word, string)-keyed sibling func_08C34C58 (228 instructions, 45,104 calls) was read from the asm separately.
// The rest were read one by one with `tools.disasm`, `tools.sp_loads` and `tools.arg_reads` (new, see below): three vector writers of 4-, 16- and 40-byte elements (func_08BEFA18, func_08C13A68, func_08BF56E4: n elements through the stream's virtual slot 8 after fitting the vector), two number-to-text natives that share number_text_tail (func_08A26744, func_08A26940), two array builders (func_0899BEC0, func_0899CB44), a tree-like registry lookup with virtual comparisons (func_08C29370), string natives that build text through holders and cells (func_08A6E974, func_08858090,
// func_08819170, func_08A43724, func_089C9F24, func_089CA474, func_08A31244, func_08858298), counted-pointer code (func_089170E0, func_08888988: shared_ptr copies with the ll/sc counts of release_counted), the reference-map copy func_08A7A3D4, a classifier (func_08B29070), a destructor (func_089F4140) and similar. The role words in the comments (holder, string, vector, record, cell, queue, slot, counted block) describe the shape of the accesses; none is a name from the game.
//
// Registered (33): see the HOT95 lines at the end (27 of the 121-170 pool and the 6 of the 171-230 pool). Written but not registered (4, each commented HOT95 line says why): func_089C9F24 (every case stops on the import stub IoFileMgrForUser::sceIoRead), func_089CA474 (its reached call stops on `kernel isolation (LwMutex contention)`), func_08A31244 (its reached call stops on the import stub sceWlanDrv::0x0C622081): none of the three was compared on any of the five routes; func_08A7A3D4 (compared 93 cases in the fast gate and 3000 in a dense race run of 15,907 calls, and not one changed memory: every call returns early, so the copy never ran).
// Left (read, not written): jump-table functions (func_0895E3F4, func_08ADC4E0), recursive sorts and tree rebalancing (func_08B8BF44, func_08C496A4, func_08B5F444, the recursive pool release func_08BB2CFC), a unit made of several tail-called blocks (func_08B3177C), map functions with shared pointers (func_08A535A4, func_08AACAF8), a wait/signal ring buffer (func_08AF0B78, import stubs), the 64-bit tail-calling func_088A66A4, the nested initialiser func_0891179C, the collision pass func_0895F7C0 (sqrt, nested loops),
// the string-escape routine func_08A6A40C and the natives with several modes (func_08A77940, func_08C23158).
//
// Gates (fast gate, five routes uncapped): every registered function compared at least once with 0 mismatches and at least one compared case that changed memory (func_08B29070, a pure classifier, writes nothing; its 49 cases are all equal); `tools.decomp_gate sabotage` pins 33 of 33 in the first round; `tools.contract_audit` finds nothing new (the two registrations of batch 90 whose callers read v1); `tools.family_members --check` reads 5 rows, all equal to their words; `tools.literal_check` finds 0 literals missing in 37 functions with 3 `--allow` entries
// (0x08D70000 of func_08A6E974 is the high half the asm leaves in v0 after `lui v0, 0xA`, the recompiled code loads `2263u << 16u`; 0x20 / 0x24 of func_08BF56E4 are the offsets of the default element's last two words from its base, sp + 0x5C and sp + 0x60 over sp + 0x3C, sp + 0x34 and sp + 0x38 over sp + 0x14); `tools.sp_loads` finds only loads the C++ models (a holder or object re-read after a callee stored it at sp + off).
// `tools.arg_reads` (new, 5 tests) lists six calls that pass fewer arguments than their callee reads, all harmless (see docs/agents/decomp-workflow.md).
// Branches the compared cases do not take are listed in each function's comment (from `tools.decomp_gate coverage`, then read against the asm by hand). The weakest proofs: func_08B29070 (only the lo < 100 classes ran: every other class and the whole 64-bit tree are read from the asm), func_08858090 (only the delegating call to func_08855990 ran, with count below 2), func_08819170 (count was always 3), func_089170E0 (count was always 1, no counted block was released), func_08C34C58 and the hinted_insert rows
// (the word-equality and string-compare arms and most of the neighbour arms), func_089936C4 (every optional object was present), func_08888988 (the early exits, the null pair and the "not ready" arms) and func_08A82864 (the arm that finds an existing node and does not insert).
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value, so a callee that reads a register this function never passes sees what an earlier call_set left. The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20 / $f21 are saved and restored by SavedFloat where they are used. The delay slot of a `jal` / `jalr` runs BEFORE the call,
// a `bnel` / `beql` / `bgtzl` / `blezl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths; every "the delay slot of ..." comment below names the instruction right after the branch it says. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the constant a string release that finds the shared empty cell leaves in v0 (FINDINGS batch 95); the dead stack (spills the original makes and nothing reads, the intermediate copies through sp, the pair {node, inserted} spilled by the unique-insert calls) is not reproduced, the harness ignores it; the frames that callees read are.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_95 {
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

inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]).
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }

// The release of a string cell whose data pointer is `data`: nothing happens when data - 0xC is D_08D74FD0 (the shared empty cell), otherwise func_08B60804(data - 4, -1) and, when its result is not positive, func_08B8542C(data - 0xC, flag). Leaves a0 / a1 like the original.
inline void release_cell(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, std::uint32_t flag) {
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the beq
    if (data - 0xCu == 0x08D74FD0u) return;
    const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, flag});
}

// A floating-point register as it was at entry (the original saves the callee-saved $f20 / $f21 in its frame and restores them before it returns).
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

// The release of a counted block (the asm's ll / sc pairs, one thread: a plain load and store; v0 = 1 and a0 = the old count after each): the strong count at c[4] is decremented and, when it was 1, the virtual slot 8 of c runs; then the weak count at c[8] is decremented and, when that was 1, the slot 0xC.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): the early returns after each decrement (`if (old != 1u) return;` was never false, so the virtual slots 8 and 0xC never ran from here).
inline void release_counted(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t counted) {
    std::uint32_t old = word(rt, counted + 4u);
    put(rt, counted + 4u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    (void)call_set(rt, ctx, slot_of(rt, counted, 8u), {counted});
    old = word(rt, counted + 8u);
    put(rt, counted + 8u, old - 1u);
    ctx.gpr[2] = 1u;
    ctx.gpr[4] = old;
    if (old != 1u) return;
    (void)call_set(rt, ctx, slot_of(rt, counted, 0xCu), {counted});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_089C9F24(this, out, name, flag): a string holder sp[4] = func_08B85EB8(sp + 4, D_08CA6680 (0x08CA6680), sp + 2) and func_089C8818(sp + 8, name, sp + 4) build a record at sp + 8, the first holder is released (release_cell, flag sp + 1); func_08B2E05C() and func_089C843C(this) bracket the work: when func_089C9CE4(sp + 8, out) answers non-zero
// this[0x3C] (null: func_08A5BB7C(D_08CA6384) first) gets func_08A7CE50(this[0x3C], out), then out[0] = o (null: func_08A5BB7C(D_08CA6378) first at each use) is given func_089B47EC(o, sp + 8), its virtual slots 0x12C and 0x130 run (a0 = o) and, when flag & 0xFF is non-zero, slot 0x150 with (o, this); the result flag s1 is 1 after
// slot 0x130 runs. func_089C83A4(this), func_08B2E05C(), the record at sp + 8 is released (flag sp) and v0 = s1 (0 or 1) on every path.
[[maybe_unused]] void func_089C9F24(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5], name = ctx.gpr[6], flag = ctx.gpr[7] & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    const std::uint32_t first = frame.at(4u), record = frame.at(8u);
    (void)call_set(rt, ctx, 0x08B85EB8u, {first, 0x08CA6680u, frame.at(2u)});
    (void)call_set(rt, ctx, 0x089C8818u, {record, name, first});
    release_cell(rt, ctx, word(rt, first), frame.at(1u));
    std::uint32_t done = 0u;  // s1
    (void)call_set(rt, ctx, 0x08B2E05Cu, {});
    (void)call_set(rt, ctx, 0x089C843Cu, {self});
    if (call_set(rt, ctx, 0x089C9CE4u, {record, out}) != 0u) {
        std::uint32_t object = word(rt, self + 0x3Cu);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6384u});
        (void)call_set(rt, ctx, 0x08A7CE50u, {object, out});
        object = word(rt, out);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6378u});
        (void)call_set(rt, ctx, 0x089B47ECu, {object, record});
        object = word(rt, out);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6378u});
        (void)call_set(rt, ctx, slot_of(rt, object, 0x12Cu), {object});
        object = word(rt, out);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6378u});
        done = 1u;  // the delay slot of the jalr
        (void)call_set(rt, ctx, slot_of(rt, object, 0x130u), {object});
        if (flag != 0u) {
            object = word(rt, out);
            if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6378u});
            done = 1u;
            (void)call_set(rt, ctx, slot_of(rt, object, 0x150u), {object, self});
        }
    }
    (void)call_set(rt, ctx, 0x089C83A4u, {self});
    (void)call_set(rt, ctx, 0x08B2E05Cu, {});
    release_cell(rt, ctx, word(rt, record), frame.at(0u));
    ctx.gpr[2] = done;
}

// func_089CA474(out, name, kind, source): a string cell sp[0xC] starts as the shared empty cell (D_08D74FD0 + 0xC); kind 1 fills it with func_08B8A4C0(sp + 0xC, D_08CA668C (0x08CA668C), 8); kind 2 asks s = source[4] (null: func_08A5BB7C(D_08CA6304) first) for a string by its virtual slot 0xC (s, sp + 8), appends it with
// func_08B855E0(sp + 0xC, sp + 8) and releases it (release_cell, flag sp + 2). When the cell's length (the word at data - 0xC, which is v0) is non-zero: func_089C5850(sp + 0x10, name), func_089BAC14(sp + 0x14), o = source[0] (null: func_08A5BB7C(D_08CA6304); the first word of sp + 0x10 null: D_08CA63A0), o's slot 0xC fills sp + 4, func_089CA288(sp[0x10], sp + 0x14, sp + 4, sp + 0xC)
// runs, sp + 4 is released (flag sp + 1), the array at sp + 0x14 is assigned to *out (func_08A5BAD8(out, sp[0x14]) unless it is out) and both holders are destroyed. The cell sp + 0xC is released (flag sp) on every path. v0 = the last callee's (or the length when nothing is called after it).
[[maybe_unused]] void func_089CA474(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], name = ctx.gpr[5], kind = ctx.gpr[6], source = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t cell = frame.at(0xCu);
    put(rt, cell, 0x08D74FD0u + 0xCu);  // the delay slot of the bne
    if (kind == 1u) {
        (void)call_set(rt, ctx, 0x08B8A4C0u, {cell, 0x08CA668Cu, 8u});
    } else if (kind == 2u) {
        const std::uint32_t provider = word(rt, source + 4u);
        if (provider == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
        (void)call_set(rt, ctx, slot_of(rt, provider, 0xCu), {frame.at(8u), provider});
        (void)call_set(rt, ctx, 0x08B855E0u, {cell, frame.at(8u)});
        release_cell(rt, ctx, word(rt, frame.at(8u)), frame.at(2u));
    }
    std::uint32_t data = word(rt, cell);
    const std::uint32_t length = word(rt, data - 0xCu);
    ctx.gpr[2] = length;
    if (length != 0u) {
        const std::uint32_t names = frame.at(0x10u), array = frame.at(0x14u);
        (void)call_set(rt, ctx, 0x089C5850u, {names, name});
        (void)call_set(rt, ctx, 0x089BAC14u, {array});
        const std::uint32_t first = word(rt, frame.at(0x10u));
        if (first == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA63A0u});
        const std::uint32_t object = word(rt, source);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA6304u});
        (void)call_set(rt, ctx, slot_of(rt, object, 0xCu), {frame.at(4u), object});
        (void)call_set(rt, ctx, 0x089CA288u, {first, array, frame.at(4u), cell});
        release_cell(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
        if (out != array) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x14u))});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {array});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {names});
        data = word(rt, cell);
    }
    release_cell(rt, ctx, data, frame.at(0u));
}

// The shared tail of func_08A26744 and func_08A26940 (a number text in the buffer sp + 0x14 becomes a string *out): with count == 1, list[1] == 0 or list[1]'s virtual slot 0x3C answering 0, the buffer itself becomes the string (func_08B85EB8(sp + 4, buffer, sp + 2), a copy func_08A6D2D4(sp + 8, sp + 4) assigned to *out unless it is out, destroyed, sp + 4 released with flag sp);
// otherwise the unit text u = unit(D_08D6950C (0x08D6950C)) is appended: func_08B37640(sp + 0x54, D_08CAB28C (0x08CAB28C, "%s%s"), buffer, u), then the same through sp + 0xC / sp + 0x10 with the release of sp + 0xC (flag sp + 1). v0 = D_08D74FD0 (0x08D74FD0) after a release that finds the shared empty cell, else the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count != 1u) {`; `if (target != 0u) with_unit = call_set(rt, ctx, slot_of(rt, target, 0x3Cu), {target}) != 0u;`; `if (with_unit) {`; `if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, copy)});`
inline void number_text_tail(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t out, std::uint32_t count, std::uint32_t list, std::uint32_t unit_callee) {
    const std::uint32_t buffer = frame.at(0x14u);
    bool with_unit = false;
    if (count != 1u) {
        const std::uint32_t target = word(rt, list + 4u);
        if (target != 0u) with_unit = call_set(rt, ctx, slot_of(rt, target, 0x3Cu), {target}) != 0u;
    }
    if (with_unit) {
        const std::uint32_t unit = call_set(rt, ctx, unit_callee, {0x08D6950Cu});
        (void)call_set(rt, ctx, 0x08B37640u, {frame.at(0x54u), 0x08CAB28Cu, buffer, unit});
        const std::uint32_t made = frame.at(0xCu), copy = frame.at(0x10u);
        (void)call_set(rt, ctx, 0x08B85EB8u, {made, frame.at(0x54u), frame.at(3u)});
        (void)call_set(rt, ctx, 0x08A6D2D4u, {copy, made});
        if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, copy)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
        ctx.gpr[2] = 0x08D74FD0u;
        release_cell(rt, ctx, word(rt, made), frame.at(1u));
    } else {
        const std::uint32_t made = frame.at(4u), copy = frame.at(8u);
        (void)call_set(rt, ctx, 0x08B85EB8u, {made, buffer, frame.at(2u)});
        (void)call_set(rt, ctx, 0x08A6D2D4u, {copy, made});
        if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, copy)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
        ctx.gpr[2] = 0x08D74FD0u;
        release_cell(rt, ctx, word(rt, made), frame.at(0u));
    }
}

// func_08A31244(out, count, list): a text for an id into the string *out. With count > 0, s0 = the virtual slot 0x30 of *list (null: func_08A5BB7C(D_08CAC844 (0x08CAC844)) first), else 0. Six zero bytes at sp + 0x2C are filled by func_08B31C14(D_08D69170 (0x08D69170), sp + 0x2C, 6).
// Answer non-zero and s0 non-zero: the six bytes (big-endian, ORed into the low word and shifted left by 8 each step, so the 64-bit value is the 48-bit number << 8) go to func_08A5DEE8(sp + 0x28, _, lo, hi); *out = that string (func_08A5BAD8(out, sp[0x28]) unless it is out) and it is destroyed. Answer non-zero and s0 zero: func_08B36018(sp + 0x32, 0, 0x12) clears the
// buffer, func_08B3767C(sp + 0x32, 0x12, D_08CAC968 (0x08CAC968), b0, b1, b2, b3, b4, [sp] = b5) formats the bytes, func_08B85EB8(sp + 0x20, sp + 0x32, sp + 0x13) makes a string and func_08A6D2D4(sp + 0x24, sp + 0x20) a copy that is assigned to *out (and destroyed); sp + 0x20 is released (flag sp + 0x11). Answer zero with s0 non-zero: func_08A5DEE8(sp + 0x1C, _, 0, 0)
// assigned to *out; with s0 zero: func_08B85EB8(sp + 0x14, D_08C8E67C (0x08C8E67C), sp + 0x12), func_08A6D2D4(sp + 0x18, sp + 0x14) assigned to *out, sp + 0x14 released (flag sp + 0x10). When the release of the last two paths finds the shared empty cell v0 = D_08D74FD0 (0x08D74FD0), the constant the asm still holds; otherwise the last callee's.
[[maybe_unused]] void func_08A31244(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], count = ctx.gpr[5], list = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    std::uint32_t s0 = 0u;
    if (signed_of(count) > 0) {
        const std::uint32_t object = word(rt, list);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAC844u});
        s0 = call_set(rt, ctx, slot_of(rt, object, 0x30u), {object});
    }
    const std::uint32_t bytes = frame.at(0x2Cu);
    for (std::uint32_t i = 0u; i < 6u; ++i) put8(rt, bytes + i, 0u);
    const std::uint32_t answer = call_set(rt, ctx, 0x08B31C14u, {0x08D69170u, bytes, 6u});
    if (answer != 0u) {
        if (s0 != 0u) {
            std::uint32_t low = 0u, high = 0u;
            for (std::uint32_t i = 0u; i < 6u; ++i) {
                const std::uint32_t mixed = low | byte_u(rt, bytes + i);
                high = (high << 8) | (mixed >> 24);
                low = mixed << 8;
            }
            const std::uint32_t holder = frame.at(0x28u);
            (void)call_set(rt, ctx, 0x08A5DEE8u, {holder, bytes, low, high});
            if (out != holder) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x28u))});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
            return;
        }
        const std::uint32_t text = frame.at(0x32u);
        (void)call_set(rt, ctx, 0x08B36018u, {text, 0u, 0x12u});
        put(rt, frame.at(0u), byte_u(rt, frame.at(0x31u)));
        (void)call_set(rt, ctx, 0x08B3767Cu, {text, 0x12u, 0x08CAC968u, byte_u(rt, frame.at(0x2Cu)), byte_u(rt, frame.at(0x2Du)), byte_u(rt, frame.at(0x2Eu)), byte_u(rt, frame.at(0x2Fu)), byte_u(rt, frame.at(0x30u))});
        const std::uint32_t made = frame.at(0x20u), copy = frame.at(0x24u);
        (void)call_set(rt, ctx, 0x08B85EB8u, {made, text, frame.at(0x13u)});
        (void)call_set(rt, ctx, 0x08A6D2D4u, {copy, made});
        if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x24u))});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
        ctx.gpr[2] = 0x08D74FD0u;
        release_cell(rt, ctx, word(rt, frame.at(0x20u)), frame.at(0x11u));
        return;
    }
    if (s0 != 0u) {
        const std::uint32_t holder = frame.at(0x1Cu);
        (void)call_set(rt, ctx, 0x08A5DEE8u, {holder, bytes, 0u, 0u});
        if (out != holder) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x1Cu))});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
        return;
    }
    const std::uint32_t made = frame.at(0x14u), copy = frame.at(0x18u);
    (void)call_set(rt, ctx, 0x08B85EB8u, {made, 0x08C8E67Cu, frame.at(0x12u)});
    (void)call_set(rt, ctx, 0x08A6D2D4u, {copy, made});
    if (out != copy) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0x18u))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
    ctx.gpr[2] = 0x08D74FD0u;
    release_cell(rt, ctx, word(rt, frame.at(0x14u)), frame.at(0x10u));
}

// func_08A7A3D4(dest, source): copies the map `source` (its tree object source[0x10]: a header whose end node is header + 4, whose first node is header[0xC]; a node: [0x10] key, [0x14] value cell, the key's word at +0x14) into a new tree object func_08A5BC20(0x240, 4) = dest[0x10] ({[4], [8] = 0, [0xC] = [0x10] = header + 4, [0x14] = 0}). Nothing happens (v0 as it was) when source is
// null or source[0x10] is 0. For each source node n in order (func_08B5F100 steps): k = n + 0x10; h = func_08C25AF4(dest tree, k) is the insertion hint; the node is inserted with func_08C25E64(tree, h, key holder) when h is the end node or n[0x10] < h[0x10] (unsigned), the key holder being sp + 0x18 (func_08A6972C(sp + 0x18, k), a pair func_08A76AA0(sp + 4) / func_08A76ABC(sp + 0x1C, sp + 4) around it) when k[4] is non-zero
// and sp + 0x10 (pair sp + 0 / sp + 0x14) when it is zero; the value cell of the node found or inserted (+0x14) is assigned n[0x14] (a copy func_08A77444(sp + 0xC, n[0x14]), null: func_08A5BB7C(D_08CB0E38 (0x08CB0E38)) first) in the first case and an empty holder (func_08A76AA0(sp + 8)) in the second, with func_08A5BAD8 unless it is the source itself. v0 = source header + 4 (the loop test's) when it ends.
[[maybe_unused]] void func_08A7A3D4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t dest = ctx.gpr[4], source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    if (source == 0u) return;
    ctx.gpr[2] = word(rt, source + 0x10u);
    if (ctx.gpr[2] == 0u) return;
    const std::uint32_t tree = call_set(rt, ctx, 0x08A5BC20u, {0x240u, 4u});
    put(rt, tree + 0xCu, tree + 4u);
    put(rt, tree + 0x10u, tree + 4u);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 4u, 0u);
    put(rt, tree + 8u, 0u);
    put(rt, dest + 0x10u, tree);
    const std::uint32_t header = word(rt, source + 0x10u);
    std::uint32_t node = word(rt, header + 0xCu);
    ctx.gpr[2] = header + 4u;
    if (node == header + 4u) return;
    for (;;) {
        const std::uint32_t key = node + 0x10u;
        const std::uint32_t destination_tree = word(rt, dest + 0x10u);
        const bool has_value = word(rt, key + 4u) != 0u;
        const std::uint32_t hint = call_set(rt, ctx, 0x08C25AF4u, {destination_tree, key});
        std::uint32_t found = hint;  // s0
        // The rows of the two halves: the default holder, the key copy, the pair, then the value tail.
        const std::uint32_t plain = has_value ? frame.at(4u) : frame.at(0u), copy = has_value ? frame.at(0x18u) : frame.at(0x10u), pair = has_value ? frame.at(0x1Cu) : frame.at(0x14u);
        if (hint == destination_tree + 4u || word(rt, node + 0x10u) < word(rt, hint + 0x10u)) {
            (void)call_set(rt, ctx, 0x08A76AA0u, {plain});
            (void)call_set(rt, ctx, 0x08A6972Cu, {copy, key});
            (void)call_set(rt, ctx, 0x08A76ABCu, {pair, plain});
            found = call_set(rt, ctx, 0x08C25E64u, {destination_tree, hint, copy});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {pair});
            (void)call_set(rt, ctx, 0x08A69D68u, {copy});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {plain});
        }
        found += 0x14u;
        if (has_value) {
            const std::uint32_t value = word(rt, node + 0x14u);
            if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0E38u});
            const std::uint32_t temporary = frame.at(0xCu);
            (void)call_set(rt, ctx, 0x08A77444u, {temporary, value});
            if (found != temporary) (void)call_set(rt, ctx, 0x08A5BAD8u, {found, word(rt, temporary)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {temporary});
        } else {
            const std::uint32_t empty = frame.at(8u);
            (void)call_set(rt, ctx, 0x08A76AA0u, {empty});
            if (found != empty) (void)call_set(rt, ctx, 0x08A5BAD8u, {found, word(rt, empty)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {empty});
        }
        node = call_set(rt, ctx, 0x08B5F100u, {node});
        ctx.gpr[2] = word(rt, source + 0x10u) + 4u;
        if (node == ctx.gpr[2]) break;
    }
}

// hinted_insert(tree, hint, value): the insertion of a string-keyed node with a position hint (a red-black tree: header = tree + 4 is the end node, tree[0xC] the leftmost, tree[0x10] the rightmost, tree[0x14] the size; a node: [0xC] right child, [0x10] its key's string data (the length is the word at data - 0xC); `value` points at the key's data pointer). Returns the node.
// Keys are ordered by func_08B36170(a, b, min length), whose answer, when zero, is replaced by the difference of the lengths. `find_position(tree, value)` is the member's own unique-insert search (the columns of the table rows: find_position, insert_node) and `insert_node(tree, left, parent, value)` its node insertion;
// func_08B5F174 / func_08B5F100 are the previous / next node. hint == end: an empty tree or a key not above the rightmost node searches (find_position), otherwise it is appended (insert_node(tree, 0, rightmost, value)). Otherwise key < hint key: the leftmost hint inserts before it (left = parent = hint); else with p = previous node: key not above p searches, p having a right child inserts before the hint (left = parent = hint) and otherwise below p (insert_node(tree, 0, p, value));
// key >= hint key: equal keys return the hint; with the hint the rightmost node the key is appended below it; else with n = next node: key not below n searches, a hint with a right child inserts before n (left = parent = n), otherwise below the hint (insert_node(tree, 0, hint, value)). The pair {node, inserted} that find_position returns is spilled to dead stack (the harness ignores it); v0 = the node.
inline std::int32_t compare_keys(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t first, std::uint32_t second) {
    const std::uint32_t first_length = word(rt, first - 0xCu), second_length = word(rt, second - 0xCu);
    const std::uint32_t shorter = first_length < second_length ? first_length : second_length;
    const std::uint32_t answer = call_set(rt, ctx, 0x08B36170u, {first, second, shorter});
    return signed_of(answer != 0u ? answer : first_length - second_length);
}
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `result = compare_keys(rt, ctx, word(rt, rightmost + 0x10u), key) < 0 ? insert(0u, rightmost) : search();`; `if (compare_keys(rt, ctx, key, word(rt, hint + 0x10u)) < 0) {`; `if (compare_keys(rt, ctx, word(rt, previous + 0x10u), key) >= 0) result = search();`; `} else if (compare_keys(rt, ctx, word(rt, hint + 0x10u), key) >= 0) {`; `} else if (word(rt, tree + 0x10u) == hint) {`; `} else {`; `if (compare_keys(rt, ctx, key, word(rt, next + 0x10u)) >= 0) result = search();`; `else if (word(rt, hint + 0xCu) != 0u) result = insert(next, next);`; `else result = insert(0u, hint);`
inline void hinted_insert(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t find_position, std::uint32_t insert_node) {
    const std::uint32_t tree = ctx.gpr[4], hint = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    const auto search = [&]() { return call_set(rt, ctx, find_position, {tree, value}); };
    const auto insert = [&](std::uint32_t left, std::uint32_t parent) { return call_set(rt, ctx, insert_node, {tree, left, parent, value}); };
    std::uint32_t result;
    if (hint == tree + 4u) {
        if (word(rt, tree + 0x14u) == 0u) {
            result = search();
        } else {
            const std::uint32_t rightmost = word(rt, tree + 0x10u), key = word(rt, value);
            result = compare_keys(rt, ctx, word(rt, rightmost + 0x10u), key) < 0 ? insert(0u, rightmost) : search();
        }
    } else {
        const std::uint32_t key = word(rt, value);
        if (compare_keys(rt, ctx, key, word(rt, hint + 0x10u)) < 0) {
            if (hint == word(rt, tree + 0xCu)) {
                result = insert(hint, hint);
            } else {
                const std::uint32_t previous = call_set(rt, ctx, 0x08B5F174u, {hint});
                if (compare_keys(rt, ctx, word(rt, previous + 0x10u), key) >= 0) result = search();
                else if (word(rt, previous + 0xCu) != 0u) result = insert(hint, hint);
                else result = insert(0u, previous);
            }
        } else if (compare_keys(rt, ctx, word(rt, hint + 0x10u), key) >= 0) {
            result = hint;
        } else if (word(rt, tree + 0x10u) == hint) {
            result = insert(0u, hint);
        } else {
            const std::uint32_t next = call_set(rt, ctx, 0x08B5F100u, {hint});
            if (compare_keys(rt, ctx, key, word(rt, next + 0x10u)) >= 0) result = search();
            else if (word(rt, hint + 0xCu) != 0u) result = insert(next, next);
            else result = insert(0u, hint);
        }
    }
    ctx.gpr[2] = result;
}
// func_08C23660(this, host): s1 = this[0xC] (null: func_08A5BB7C(D_08CB02F0 (0x08CB02F0)) first); a new 0x34-byte block func_08A5BC20(0x34, 4) is made (func_08A90D6C(block, s1)) and handed to func_08A90470(sp + 4, sp) (sp[0] = block). With o = host[0x34][0x30] (null: func_08A5BB7C(D_08CB02A4 (0x08CB02A4))) and its word o[0x34]: at least 8 copies the vector of 3-word entries sp[4][0x24] ({begin, end}) into
// the array func_08A6159C(host, count) returns (count = (end - begin) / 12 as ((end - begin) >> 2) * 0xAAAAAAAB), entry i's word at begin + 12 * i + 8 getting func_08A5BAD8(dest, *source) unless it is the source (the source advances 4 per entry); at least 7 does the same for the vector at sp[4][0x18]. Then s1 = func_08A61624(host), func_08A90BF4(sp[4] (null: D_08CB02F0 first), s1),
// func_08A7C868(s1, this + 8, sp + 4) and func_08A5B9EC(sp + 4). v0 = the last callee's.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});`; `if (signed_of(word(rt, object + 0x34u)) < signed_of(pass.threshold)) continue;`; `if (owner == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});`; `if (cursor != dest) {`
void func_08C23660(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], host = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t holder = frame.at(4u);
    const std::uint32_t source = word(rt, self + 0xCu);
    if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});
    const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {0x34u, 4u});
    (void)call_set(rt, ctx, 0x08A90D6Cu, {block, source});
    put(rt, frame.at(0u), block);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A90470u, {holder, frame.at(0u)});
    const struct {
        std::uint32_t threshold, vector;
    } passes[2] = {{8u, 0x24u}, {7u, 0x18u}};
    for (const auto &pass : passes) {
        std::uint32_t object = word(rt, word(rt, host + 0x34u) + 0x30u);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});
        if (signed_of(word(rt, object + 0x34u)) < signed_of(pass.threshold)) continue;
        const std::uint32_t owner = word(rt, holder);
        if (owner == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});
        const std::uint32_t vector = owner + pass.vector;
        const std::uint32_t count = static_cast<std::uint32_t>(signed_of(word(rt, vector + 4u) - word(rt, owner + pass.vector)) >> 2) * 0xAAAAAAABu;
        std::uint32_t cursor = call_set(rt, ctx, 0x08A6159Cu, {host, count});
        std::uint32_t a1 = word(rt, owner + pass.vector), a2 = word(rt, vector + 4u);
        std::uint32_t index = 0u, offset = 0u;
        for (;;) {
            const std::uint32_t entries = static_cast<std::uint32_t>(signed_of(a2 - a1) >> 2) * 0xAAAAAAABu;
            const std::uint32_t dest = offset + a1 + 8u;
            offset += 0xCu;
            const bool more = index < entries;
            ++index;
            if (!more) break;
            if (cursor != dest) {
                (void)call_set(rt, ctx, 0x08A5BAD8u, {dest, word(rt, cursor)});
                a2 = word(rt, vector + 4u);
                a1 = word(rt, vector);
            }
            cursor += 4u;
        }
    }
    const std::uint32_t result = call_set(rt, ctx, 0x08A61624u, {host});
    const std::uint32_t owner = word(rt, holder);
    if (owner == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});
    (void)call_set(rt, ctx, 0x08A90BF4u, {owner, result});
    (void)call_set(rt, ctx, 0x08A7C868u, {result, self + 8u, holder});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
}
// func_08C23660 with other constants:
void func_08C233D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], host = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const std::uint32_t holder = frame.at(4u);
    const std::uint32_t source = word(rt, self + 0xCu);
    if (source == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});
    const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {0x34u, 4u});
    (void)call_set(rt, ctx, 0x08A90D6Cu, {block, source});
    put(rt, frame.at(0u), block);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A90470u, {holder, frame.at(0u)});
    const struct {
        std::uint32_t threshold, vector;
    } passes[2] = {{8u, 0x24u}, {7u, 0x18u}};
    for (const auto &pass : passes) {
        std::uint32_t object = word(rt, word(rt, host + 0x34u) + 0x30u);
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02A4u});
        if (signed_of(word(rt, object + 0x34u)) < signed_of(pass.threshold)) continue;
        const std::uint32_t owner = word(rt, holder);
        if (owner == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});
        const std::uint32_t vector = owner + pass.vector;
        const std::uint32_t count = static_cast<std::uint32_t>(signed_of(word(rt, vector + 4u) - word(rt, owner + pass.vector)) >> 2) * 0xAAAAAAABu;
        std::uint32_t cursor = call_set(rt, ctx, 0x08A6159Cu, {host, count});
        std::uint32_t a1 = word(rt, owner + pass.vector), a2 = word(rt, vector + 4u);
        std::uint32_t index = 0u, offset = 0u;
        for (;;) {
            const std::uint32_t entries = static_cast<std::uint32_t>(signed_of(a2 - a1) >> 2) * 0xAAAAAAABu;
            const std::uint32_t dest = offset + a1 + 8u;
            offset += 0xCu;
            const bool more = index < entries;
            ++index;
            if (!more) break;
            if (cursor != dest) {
                (void)call_set(rt, ctx, 0x08A5BAD8u, {dest, word(rt, cursor)});
                a2 = word(rt, vector + 4u);
                a1 = word(rt, vector);
            }
            cursor += 4u;
        }
    }
    const std::uint32_t result = call_set(rt, ctx, 0x08A61624u, {host});
    const std::uint32_t owner = word(rt, holder);
    if (owner == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB02F0u});
    (void)call_set(rt, ctx, 0x08A90BF4u, {owner, result});
    (void)call_set(rt, ctx, 0x08A7C82Cu, {result, self + 8u, holder});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {holder});
}

}  // namespace
}  // namespace hot_batch_95
}  // namespace gt::game

#define HOT95(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_95::name, gt::ReturnKind::kind)
#define HOT95N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_95::name, gt::ReturnKind::kind)
// HOT95(0x0899CB44u, func_0899CB44, Word);  // unregistered 2026-11-05: the verdict of #486 (loaded machine) compared 6-7 cases per
// route in race, dirt and trialmtn and one mismatched identically each time (a0=0x09C7A7D0): "RAM at 0x09C7AC97: original F8, decompiled 9C
// (3 bytes differ)". Not reproduced since (fast gate, two full gates, the clean verdict of #486 after it: 0 mismatched), the cause is not
// known (the C matches the asm read line by line; the 250 ms case bound, a stale frame slot and a refcount ordering were considered), so it
// counts as real until a case shows the bytes (the RAM-mismatch text now lists the entry sp and the first differing bytes).
HOT95(0x08C23660u, func_08C23660, Word);
HOT95(0x08C233D0u, func_08C233D0, Word);
