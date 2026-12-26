// Hot batch 93: reached functions of 121-170 instructions (a new probe, `tools.decomp_gate probe b93p`: the five routes with --decomp off over the 557 not-yet-done functions of that size; 192 reached) plus one candidate batch 90 left (func_08B0ACDC, the parent of two functions written then). (main includes batch 92, 6,326 functions.) Before any function was read its address was searched for in src/ (main and the open PR branches).
//
// Why a new probe: after batch 92 the batch-89 probe (71-120 instructions) had 80 reached functions left without an active registration; the ones not yet written are VFPU, call the import stubs from 0x08C70000 or jump through a register, are float-heavy (more than 12 FPU instructions), write no memory of their own or are tangled (the head comments of batches 89-92 give the reasons function by function). Only func_08B0ACDC was left to write. The 121-170 pool is bigger and, clustered with the new `tools.shapes --skeleton` (instruction kinds only: registers, immediates and branch
// offsets ignored, so one function compiled into two register allocations is one cluster), it holds families the masked shape and `tools.family_members` keep apart: the same 154-instruction parser four times (scan_block), a flag handler in two shapes (flag_dispatch_a / _b, 2 + 2 members) with a variant that notifies first (notify_then_gate_b) and one that builds a three-element array (object_call_c), a counted holder assignment twice (assign_holder), a script native twice (args_to_vector, not registered)
// and a vector fill-insert twelve times: a vector of 4- or 16-byte elements with the moves done by callees (vector_fill_insert, 5 members), of 2-byte elements with an inlined byte copy (fill_insert_bytes, 2), and of scalars with a memmove (fill_insert_scalar: halfword, word, float and byte, 5); their reallocating half is one helper (fill_insert_grow) with the size shift, the length limit and the allocator as its row. 26 of the 44 registered functions are instances of nine templates,
// each member's own constants in its row (the wrapper `func_X` carries them, so `tools.literal_check` reads them against that function's own words); the other 18 were read one by one with `tools.disasm`, branch TARGETS and the delay slot of every branch and jal included. The role words in the comments (holder, string, vector, object, virtual slot, key, record) describe the shape of the accesses; none is a name from the game.
//
// Registered (44): see the HOT93 lines at the end; written but not registered (4, each commented HOT93 line says why): func_089B2014 and func_089B2324 (every case stops on `kernel isolation (sleep would block)` / the import stub sceDisplay::0x46F186C3: not comparable, compared 0), func_088EFA1C (its one compared case changed no memory) and func_08A17818 (its 8 compared cases changed no memory: the singleton always existed).
// Left (read, not written): func_0883C988 / func_0883CCC8 (a formatter that passes an `a1` the previous call leaves undefined), the 16- and 32-byte fill-inserts func_08C0E3B8 (an extra word per element), func_08C4BB10 and func_08BF1768 (word elements copied unaligned), and the tangled or float-heavy ones (func_08B22694 has mtlo / madd, func_08AF9010 and func_088DEA1C are likely-branch mazes, func_08B13B84 a table state machine).
//
// Gates (fast gate, five routes uncapped): every registered function compared at least once with 0 mismatches and at least one compared case that changed memory; `tools.decomp_gate sabotage` pins 44 of 44 (the first round pinned 37; its race route was killed by the timeout while another agent's gates held the machine, so the 7 functions only race reaches were sabotaged again alone and all pinned); `tools.contract_audit` finds nothing new (the two registrations of batch 90 whose callers read v1);
// `tools.family_members --check` reads no row of this file; `tools.literal_check` finds 0 literals missing in the 48 functions with 33 `--allow` entries, every one a displacement written as base + step in the asm (`4($v1)` with v1 = this + 0x18 is this + 0x1C here: func_089B0EAC has 26, func_08920E78 4, func_08B0ACDC 2) or a bit the asm tests with bgez / ins (0x80000000 in func_0896EFAC); each one was checked against the asm by hand and all of them are on paths every compared case takes (the three displacements of func_08983F74's `visible` branch, which no case
// takes, are written as base + step so the tool reads them). The helper and template bodies, which the tool skips, were checked by hand: fill_insert_grow (limit 0xFFFFFFFF >> shift = 0x3FFFFFFF / 0x7FFFFFFF / 0x0FFFFFFF, the overflow size -(1 << shift), allocators 08A5BC20(bytes, 4) / 08B35DA0(bytes) / 08B35840(16, bytes), message of each row), release_cell, release_counted, assign_counted_pointer (offsets 4, 8, 0xC), scan_block (0x7D, 0x08D74FDC, the two literals of each member), flag_dispatch_* (the masks 0x04000000 / 0x08000000 / 0x40000000 / 0x80000000 / 0x10000000 / 0x20000000, 0x08CA2878),
// object_call_c (0x08CA2878), copy_0x92 (0x90 and 0x92 bytes in blocks of 16 / 8) and the words of the display list of func_08B544B0 (0xEB000000, 0xEC000000, 0xEE000000, 0xEA000000, 0x10000000, 0x08000000, 0x0B000000 with their ins fields 0/10, 10/10, 0/10, 0/24, 16/8).
// Findings of the first gate: the four members of scan_block faulted because the virtual slot after the loop reads `a1` (the stream) that the original sets in the delay slot of a `bne`; func_08896780 because func_0892B968 / func_0892BB10 take `a0` = this[0x6C] set 30 instructions earlier; func_08BFB68C returned the destination of the previous call where the original has `sll v0, s3, 2` (the void fill callee hands v0 on). A scratch audit of each literal call's argument count against the callee's reads found one more on a path no route runs: func_08BF9B6C takes the end as `a2` (FINDINGS).
// Branches the compared cases do not take are listed in each function's comment (from `tools.decomp_gate coverage`, then read against the asm by hand). The weakest proofs: the loop of func_08896780 and its table walk (race only), the overlap-copy loop of fill_insert_bytes (neither member ever moved elements), the room-left halves of three of the five vector_fill_insert members (the reallocating half ran in two), the second literal and the end-of-block loop exits of scan_block, the `visible != 0` half of func_08983F74, and every path of func_08A6F4D8 with no separator.
//
// Every call_guest / tail_call passes the argument registers the original sets before the jal (a0-a3, t0-t3, f12-f15): `call_set` writes them to ctx like the original and the ones it leaves alone keep the caller's value, so a callee that reads a register this function never passes sees what an earlier call_set left (the lesson of the first gate). The callee-saved registers are never written here (the original restores them before it returns or tail-calls), so there is no SavedRegs; $f20 is saved and restored by SavedFloat where it is used. The delay slot of a `jal` / `jalr` runs BEFORE the call,
// a `bnel` / `beql` / `bgtzl` / `blezl` delay slot only when the branch is taken, and the delay slot of a non-likely branch on both paths; every "the delay slot of ..." comment below names the instruction right after the branch it says. v0 (and v1 / f0 where a caller could read them) is set as the original leaves it on every path, including the early returns and the `sll v0` temporaries between two calls; the dead stack (spills the original makes and nothing reads) is not reproduced, the harness ignores it; the frames that callees read are.
//
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>

namespace gt::game {
namespace hot_batch_93 {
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

inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }

inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }

inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (call_indirect's rule).
inline std::uint32_t call_set_v0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}

// The ll / sc counters (one thread: a plain load and store). A decrement leaves the old value in a0, v0 = 1 (the sc's success flag) and v1 = the address; an increment leaves v0 = 1 and v1 = the address.
inline std::uint32_t atomic_decrement(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address) {
    const std::uint32_t old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[3] = address;
    ctx.gpr[4] = old;
    ctx.gpr[2] = 1u;
    return old;
}
// A virtual call: the slot at `offset` of the object's vtable (the word at object[0]) with the object as a0 and the remaining arguments after it.
inline std::uint32_t slot_of(psprecomp::Runtime &rt, std::uint32_t object, std::uint32_t offset) { return word(rt, word(rt, object) + offset); }

// The release of a string cell whose data pointer is `data`: nothing happens when data - 0xC is D_08D74FD0 (the shared empty cell), otherwise func_08B60804(data - 4, -1) and, when its result is not positive, func_08B8542C(data - 0xC, flag). Leaves a0 / a1 like the original (the callee-saved register that holds data - 0xC is not touched: the callee-saved registers are never set by this batch, the original restores them before it returns).
inline void release_cell(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t data, std::uint32_t flag) {
    ctx.gpr[5] = 0xFFFFFFFFu;
    ctx.gpr[4] = data - 4u;  // the delay slot of the beq
    if (data - 0xCu == 0x08D74FD0u) return;
    const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
    ctx.gpr[4] = data - 0xCu;
    ctx.gpr[5] = flag;  // the delay slot of the bgtz
    if (signed_of(references) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, flag});
}

inline std::uint32_t ins_bits(std::uint32_t target, std::uint32_t source, unsigned pos, unsigned size) {
    const std::uint32_t mask = (size >= 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (target & ~mask) | ((source << pos) & mask);
}

// A counted pointer slot replaced by `incoming` (the ll / sc counters read as plain load and store): the new object gets one more reference at +4 first (v0 = 1 and v1 = its counter's address, the sc's flag), the old one loses its reference at +4 and, when that was the last, its virtual slot 8 runs, it loses the reference
// at +8 and, when that was the last too, its virtual slot 0xC runs; the slot is stored at the end on every path.
inline void assign_counted_pointer(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t incoming) {
    if (incoming != 0u) {
        put(rt, incoming + 4u, word(rt, incoming + 4u) + 1u);
        ctx.gpr[3] = incoming + 4u;
        ctx.gpr[2] = 1u;
    }
    const std::uint32_t old = word(rt, slot);
    ctx.gpr[3] = old + 4u;
    if (old != 0u && atomic_decrement(rt, ctx, old + 4u) == 1u) {
        ctx.gpr[2] = 1u;
        (void)call_set(rt, ctx, slot_of(rt, old, 8u), {old});
        ctx.gpr[3] = old + 8u;
        if (atomic_decrement(rt, ctx, old + 8u) == 1u) {
            ctx.gpr[2] = 1u;
            (void)call_set(rt, ctx, slot_of(rt, old, 0xCu), {old});
        }
    }
    put(rt, slot, incoming);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// scan_block<First, Second>(this, stream): a copy t of the string at this + 4 is compared with the literal First (the common length, then the length difference when the bytes agree); when it is not equal the same copy is compared with the literal Second;
// each literal string and the copy are released (release_cell). When one of the two compares was equal, the cell sp[0x20] is set to the shared empty cell + 0xC (D_08D74FDC) and func_08987A74(stream, &cell) is called twice (the result of the first call is
// dropped); then, while the next func_08987A74(stream, &cell) is neither -1 nor 0x7D, the virtual slot 8 of this[0xC] decides: with a zero answer func_0898682C(stream, 0) runs. The cell is released at the end. Four members (func_08975314, func_089A16CC, func_089F8B2C, func_08A05D3C) differ only in the two literals.
// v0 is the last call's answer on every path (the call results stay in v0 like the original's; the delay slots that load a0 or s1 have no effect on it).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (answer != 0u) difference = answer;`; `if (difference != 0u)`; `if (answer2 != 0u) difference2 = answer2;`; `if (!equal) return;`; `if (item == 0xFFFFFFFFu || item == 0x7Du) break;`; `if (decided == 0u) (void)call_set(rt, ctx, 0x0898682Cu, {stream, 0u});`
template <std::uint32_t First, std::uint32_t Second>
void scan_block(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], stream = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    const std::uint32_t copy_a = frame.at(0x14u), copy_b = frame.at(0x10u), cell = frame.at(0x20u);
    (void)call_set(rt, ctx, 0x08B88F44u, {copy_a, self + 4u});
    (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(0xCu), First, frame.at(6u)});
    const std::uint32_t text = word(rt, copy_a), literal = word(rt, frame.at(0xCu));
    const std::uint32_t text_length = word(rt, text - 0xCu), literal_length = word(rt, literal - 0xCu);
    std::uint32_t difference = text_length - literal_length;  // s0
    const std::uint32_t answer = call_set(rt, ctx, 0x08B36170u, {text, literal, std::min(literal_length, text_length)});
    if (answer != 0u) difference = answer;  // the movn in the delay slot of the beq: both paths
    release_cell(rt, ctx, literal, frame.at(5u));
    bool equal = true;  // s1 = 1 in the delay slot of the beqz
    if (difference != 0u) {
        (void)call_set(rt, ctx, 0x08B88F44u, {copy_b, self + 4u});
        (void)call_set(rt, ctx, 0x08B85EB8u, {frame.at(8u), Second, frame.at(4u)});
        const std::uint32_t text2 = word(rt, copy_b), literal2 = word(rt, frame.at(8u));
        const std::uint32_t text2_length = word(rt, text2 - 0xCu), literal2_length = word(rt, literal2 - 0xCu);
        std::uint32_t difference2 = text2_length - literal2_length;  // s1
        const std::uint32_t answer2 = call_set(rt, ctx, 0x08B36170u, {text2, literal2, std::min(literal2_length, text2_length)});
        if (answer2 != 0u) difference2 = answer2;
        release_cell(rt, ctx, literal2, frame.at(3u));
        equal = difference2 == 0u;  // sltiu s1, s1, 1 in the delay slot of the beq
        release_cell(rt, ctx, word(rt, copy_b), frame.at(2u));
    }
    release_cell(rt, ctx, word(rt, copy_a), frame.at(1u));
    if (!equal) return;  // the beqz s1: v0 stays the last call's
    ctx.gpr[2] = 0x08D74FDCu;  // the empty cell + 0xC
    put(rt, cell, 0x08D74FDCu);
    (void)call_set(rt, ctx, 0x08987A74u, {stream, cell});
    for (;;) {
        const std::uint32_t item = call_set(rt, ctx, 0x08987A74u, {stream, cell});
        if (item == 0xFFFFFFFFu || item == 0x7Du) break;
        const std::uint32_t owner = word(rt, self + 0xCu);
        ctx.gpr[5] = stream;  // the delay slot of the bne
        ctx.gpr[6] = cell;
        const std::uint32_t decided = call_set(rt, ctx, slot_of(rt, owner, 8u), {owner, stream, cell});
        ctx.gpr[4] = stream;
        ctx.gpr[5] = 0u;  // the delay slot of the bnez
        if (decided == 0u) (void)call_set(rt, ctx, 0x0898682Cu, {stream, 0u});
    }
    release_cell(rt, ctx, word(rt, cell), frame.at(0u));
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// The shared middle of func_0896ED94, func_0896EFAC, func_0896F5AC and func_0896F7C4 (a handler that builds a small object `first` = sp[0x14] from `self` and a literal, then, when it is non-empty, a second object sp[0x18] and a 2-element array sp[0x1C..0x24)): returns false when
// `first` came back empty (nothing else was built). Otherwise two func_08A76AAC pairs record `item` and `value`, the virtual slot 0xCC of `first` runs with (second, 2, array), and when sp[0x18] is non-zero its virtual slot 0x3C gives `result` (otherwise `result` = `empty_result`); the array, `second` and
// `first` are destroyed (func_08A5B9EC, the array from its end) on the way out. Every call passes the argument registers the original sets before the jal; the delay slot stores before the jalr / jal run first (sp[8] = item, sp[0] = value).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `std::uint32_t &result)`; `if (made == 0u) return false;`; `if (array != frame.at(0xCu)) (void)call_set(rt, ctx, 0x08A5BAD8u, {array, word(rt, frame.at(0xCu))});`; `if (frame.at(0x20u) != frame.at(4u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x20u), word(rt, frame.at(`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u});`; `if (child == 0u)`; `if (cursor == array) break;`; `if (cursor == array) break;`
inline bool flag_object_call(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t self, std::uint32_t item, std::uint32_t value, std::uint32_t literal, std::uint32_t empty_result,
                             std::uint32_t &result) {
    const std::uint32_t first = frame.at(0x14u), second = frame.at(0x18u), array = frame.at(0x1Cu), array_end = frame.at(0x24u);
    (void)call_set(rt, ctx, 0x08A76AA0u, {first});
    (void)call_set(rt, ctx, 0x08A69B3Cu, {frame.at(0x10u), literal});
    (void)call_set(rt, ctx, 0x08A7BFD0u, {self, first, frame.at(0x10u)});
    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0x10u)});
    const std::uint32_t made = word(rt, first);
    ctx.gpr[2] = made;
    if (made == 0u) return false;
    (void)call_set(rt, ctx, 0x08A76AA0u, {second});
    (void)call_set(rt, ctx, 0x08A76AA0u, {array});
    (void)call_set(rt, ctx, 0x08A76AA0u, {array + 4u});
    put(rt, frame.at(8u), item);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    if (array != frame.at(0xCu)) (void)call_set(rt, ctx, 0x08A5BAD8u, {array, word(rt, frame.at(0xCu))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    put(rt, frame.at(0u), value);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A76AACu, {frame.at(4u), frame.at(0u)});
    if (frame.at(0x20u) != frame.at(4u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x20u), word(rt, frame.at(4u))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const std::uint32_t object = word(rt, first);
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u});
    (void)call_set(rt, ctx, slot_of(rt, object, 0xCCu), {object, second, 2u, array});
    const std::uint32_t child = word(rt, second);
    ctx.gpr[4] = child;
    if (child == 0u) {
        result = empty_result;  // the delay slot of the beql (s0 = array_end) runs, then the loop below
        for (std::uint32_t cursor = array_end - 4u;; cursor -= 4u) {
            (void)call_set(rt, ctx, 0x08A5B9ECu, {cursor});
            if (cursor == array) break;
        }
        (void)call_set(rt, ctx, 0x08A5B9ECu, {second});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {first});
        ctx.gpr[2] = result;
        return true;
    }
    result = call_set(rt, ctx, slot_of(rt, child, 0x3Cu), {child});
    for (std::uint32_t cursor = array_end - 4u;; cursor -= 4u) {
        (void)call_set(rt, ctx, 0x08A5B9ECu, {cursor});
        if (cursor == array) break;
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {second});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {first});
    ctx.gpr[2] = result;
    return true;
}

// flag_dispatch_a<Mask, Literal>(this, item, value): func_0896ED94 (Mask 0x40000000) and func_0896EFAC (Mask 0x80000000). When this[0x60] has bit 2 and this[0xE0] has Mask, flag_object_call(this, item, value, Literal) runs and its result is returned (0 when `first` was empty
// after it is destroyed); otherwise this[0xE0] is stored back with Mask cleared and the result is 0. v0 = the result on every path.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if ((word(rt, self + 0x60u) & 4u) == 0u || (word(rt, self + 0xE0u) & Mask) == 0u)`; `if (!flag_object_call(rt, ctx, frame, self, item, value, Literal, 0u, result))`
template <std::uint32_t Mask, std::uint32_t Literal>
void flag_dispatch_a(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], item = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    if ((word(rt, self + 0x60u) & 4u) == 0u || (word(rt, self + 0xE0u) & Mask) == 0u) {
        put(rt, self + 0xE0u, word(rt, self + 0xE0u) & ~Mask);
        ctx.gpr[2] = 0u;
        return;
    }
    std::uint32_t result = 0u;
    if (!flag_object_call(rt, ctx, frame, self, item, value, Literal, 0u, result)) {
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        result = 0u;
    }
    ctx.gpr[2] = result;
}

// flag_gate_b(this, item, value, Mask, Literal, Fail): the handler body of func_0896F5AC and func_0896F7C4 (Fail 1) and of func_0897006C and func_089702C8 after their first steps (Fail 0): without bit 2 of this[0x60] or without Mask in this[0xE0] the result is Fail and nothing is stored; otherwise flag_object_call; when `first` came back
// empty this[0xE0] is stored back with Mask cleared, `first` is destroyed and the result is Fail. v0 = the result.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if ((word(rt, self + 0x60u) & 4u) == 0u || (word(rt, self + 0xE0u) & mask) == 0u)`; `if (!flag_object_call(rt, ctx, frame, self, item, value, literal, fail, result))`
inline void flag_gate_b(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t self, std::uint32_t item, std::uint32_t value, std::uint32_t mask, std::uint32_t literal, std::uint32_t fail) {
    GuestFrame frame(ctx, 0x50u);
    if ((word(rt, self + 0x60u) & 4u) == 0u || (word(rt, self + 0xE0u) & mask) == 0u) {
        ctx.gpr[2] = fail;
        return;
    }
    std::uint32_t result = fail;
    if (!flag_object_call(rt, ctx, frame, self, item, value, literal, fail, result)) {
        put(rt, self + 0xE0u, word(rt, self + 0xE0u) & ~mask);
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        result = fail;
    }
    ctx.gpr[2] = result;
}

// flag_dispatch_b<Mask, Literal>(this, item, value): func_0896F5AC (Mask 0x04000000) and func_0896F7C4 (Mask 0x08000000), result 1 where flag_dispatch_a has 0.
template <std::uint32_t Mask, std::uint32_t Literal>
void flag_dispatch_b(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    flag_gate_b(rt, ctx, ctx.gpr[4], ctx.gpr[5], ctx.gpr[6], Mask, Literal, 1u);
}

// notify_then_gate_b<Mask, Literal, Notify>(this, item, owner): func_0897006C (Mask 0x10000000, with the extra steps `Notify` = 0) and func_089702C8 (Mask 0x20000000, Notify = 1): the virtual slot 0x118 of `owner` (a2) is called; when it answers `this` and item is non-zero, item is handled first:
// func_08968B9C(item, this) (Notify 0, after func_089AAC8C(item) and, when that is non-zero, func_089A4CBC(its answer)) or func_08968B00(item, this) (Notify 1). Then flag_gate_b(this, item, owner, Mask, Literal, 0) decides the result (its `value` is the a2 of the entry).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (answer == self && item != 0u)`; `if (Notify == 0u)`; `if (found != 0u) (void)call_set(rt, ctx, 0x089A4CBCu, {found});`; `} else`
template <std::uint32_t Mask, std::uint32_t Literal, unsigned Notify>
void notify_then_gate_b(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], item = ctx.gpr[5], owner = ctx.gpr[6];
    const std::uint32_t answer = call_set(rt, ctx, slot_of(rt, owner, 0x118u), {owner});
    if (answer == self && item != 0u) {
        if (Notify == 0u) {
            ctx.gpr[4] = item;  // the delay slot of the beql chain
            const std::uint32_t found = call_set(rt, ctx, 0x089AAC8Cu, {item});
            ctx.gpr[4] = item;  // the delay slot of the beqz
            if (found != 0u) (void)call_set(rt, ctx, 0x089A4CBCu, {found});
            (void)call_set(rt, ctx, 0x08968B9Cu, {item, self});
        } else {
            ctx.gpr[4] = item;  // the delay slot of the beqz
            (void)call_set(rt, ctx, 0x08968B00u, {item, self});
        }
    }
    flag_gate_b(rt, ctx, self, item, owner, Mask, Literal, 0u);
}

// object_call_c<Literal>(self, item, value): func_0896F9DC and func_0896FE3C (they differ in the literal only). Without bit 2 of self[0x60] the result is 0. Otherwise, as in flag_object_call, an object `first` = sp[0x1C] is built from `self` and Literal (empty: destroyed, result 0), then a second object sp[0x20] and a 3-element array sp[0x24..0x30)
// whose elements are filled by three func_08A76AAC pairs (item, value, self); the virtual slot 0xCC of `first` runs with (second, 3, array); with sp[0x20] non-zero its virtual slot 0x3C is the result (otherwise 0); the array (from its end), the second and the first object are destroyed (func_08A5B9EC).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if ((word(rt, self + 0x60u) & 4u) == 0u)`; `if (made == 0u)`; `if (array != frame.at(0x14u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {array, word(rt, frame.at(0x14u))});`; `if (frame.at(0x28u) != frame.at(0xCu)) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x28u), word(rt, frame.a`; `if (frame.at(0x2Cu) != frame.at(4u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x2Cu), word(rt, frame.at(`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u});`; `if (child != 0u) result = call_set(rt, ctx, slot_of(rt, child, 0x3Cu), {child});`; `if (cursor == array) break;`
template <std::uint32_t Literal>
void object_call_c(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], item = ctx.gpr[5], value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x60u);
    if ((word(rt, self + 0x60u) & 4u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const std::uint32_t first = frame.at(0x1Cu), second = frame.at(0x20u), array = frame.at(0x24u), array_end = frame.at(0x30u);
    (void)call_set(rt, ctx, 0x08A76AA0u, {first});
    (void)call_set(rt, ctx, 0x08A69B3Cu, {frame.at(0x18u), Literal});
    (void)call_set(rt, ctx, 0x08A7BFD0u, {self, first, frame.at(0x18u)});
    (void)call_set(rt, ctx, 0x08A69D68u, {frame.at(0x18u)});
    const std::uint32_t made = word(rt, first);
    ctx.gpr[2] = made;
    if (made == 0u) {
        (void)call_set(rt, ctx, 0x08A5B9ECu, {first});
        ctx.gpr[2] = 0u;
        return;
    }
    (void)call_set(rt, ctx, 0x08A76AA0u, {second});
    (void)call_set(rt, ctx, 0x08A76AA0u, {array});
    (void)call_set(rt, ctx, 0x08A76AA0u, {array + 4u});
    (void)call_set(rt, ctx, 0x08A76AA0u, {array + 8u});
    put(rt, frame.at(0x10u), item);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A76AACu, {frame.at(0x14u), frame.at(0x10u)});
    if (array != frame.at(0x14u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {array, word(rt, frame.at(0x14u))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
    put(rt, frame.at(8u), value);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A76AACu, {frame.at(0xCu), frame.at(8u)});
    if (frame.at(0x28u) != frame.at(0xCu)) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x28u), word(rt, frame.at(0xCu))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0xCu)});
    put(rt, frame.at(0u), self);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08A76AACu, {frame.at(4u), frame.at(0u)});
    if (frame.at(0x2Cu) != frame.at(4u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {frame.at(0x2Cu), word(rt, frame.at(4u))});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    const std::uint32_t object = word(rt, first);
    if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA2878u});
    (void)call_set(rt, ctx, slot_of(rt, object, 0xCCu), {object, second, 3u, array});
    const std::uint32_t child = word(rt, second);
    ctx.gpr[4] = child;
    std::uint32_t result = 0u;
    if (child != 0u) result = call_set(rt, ctx, slot_of(rt, child, 0x3Cu), {child});
    for (std::uint32_t cursor = array_end - 4u;; cursor -= 4u) {
        (void)call_set(rt, ctx, 0x08A5B9ECu, {cursor});
        if (cursor == array) break;
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {second});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {first});
    ctx.gpr[2] = result;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// assign_holder<Offset, ReturnsThis>(this, src): func_088D8F8C (the holder at this + 0x65C, v0 untouched) and func_08B9A958 (the holder is `this`, v0 = this). With d = the holder: nothing happens when d == src. Otherwise d's vector {begin, end, capacity} (d[0], d[4], d[8]) is cleared and handed to func_08B8FE44(begin, end, sp) with the three words at sp[4], sp[8], sp[0xC];
// a non-zero sp[4] is freed (func_08B35254); func_08B90024(d, src) copies src's vector; d[0xC] = src[0xC]; the counted pointer d[0x10] becomes src[0x10] when they differ (assign_counted_pointer); d[0x14] = src[0x14]; the counted pointer d[0x18] becomes src[0x18] when they differ.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (holder == src)`; `if (ReturnsThis) ctx.gpr[2] = self;`; `if (buffer != 0u) (void)call_set(rt, ctx, 0x08B35254u, {buffer});`; `if (first != ctx.gpr[2]) assign_counted_pointer(rt, ctx, holder + 0x10u, first);`; `if (second != current) assign_counted_pointer(rt, ctx, holder + 0x18u, second);`; `if (ReturnsThis) ctx.gpr[2] = self;`
template <std::uint32_t Offset, bool ReturnsThis>
void assign_holder(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], src = ctx.gpr[5];
    const std::uint32_t holder = self + Offset;
    GuestFrame frame(ctx, 0x30u);
    if (holder == src) {
        if (ReturnsThis) ctx.gpr[2] = self;
        return;
    }
    const std::uint32_t begin = word(rt, holder), end = word(rt, holder + 4u), capacity = word(rt, holder + 8u);
    put(rt, holder, 0u);
    put(rt, holder + 4u, 0u);
    put(rt, holder + 8u, 0u);
    put(rt, frame.at(0xCu), capacity);
    put(rt, frame.at(4u), begin);
    put(rt, frame.at(8u), end);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08B8FE44u, {begin, end, frame.at(0u), capacity});
    const std::uint32_t buffer = word(rt, frame.at(4u));
    ctx.gpr[4] = holder;  // the delay slot of the beql
    if (buffer != 0u) (void)call_set(rt, ctx, 0x08B35254u, {buffer});
    (void)call_set(rt, ctx, 0x08B90024u, {holder, src});
    const std::uint32_t word_c = word(rt, src + 0xCu);
    ctx.gpr[2] = word(rt, holder + 0x10u);
    put(rt, holder + 0xCu, word_c);
    const std::uint32_t first = word(rt, src + 0x10u);
    if (first != ctx.gpr[2]) assign_counted_pointer(rt, ctx, holder + 0x10u, first);
    const std::uint32_t word_14 = word(rt, src + 0x14u);
    ctx.gpr[2] = word_14;
    const std::uint32_t current = word(rt, holder + 0x18u);
    ctx.gpr[3] = current;
    put(rt, holder + 0x14u, word_14);
    const std::uint32_t second = word(rt, src + 0x18u);
    if (second != current) assign_counted_pointer(rt, ctx, holder + 0x18u, second);
    if (ReturnsThis) ctx.gpr[2] = self;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// The reallocating half shared by the fill-insert functions (func_08B85F30, func_08C02A4C, func_08C254A8, func_08B8AB38, func_08BEF324, func_08BFB68C, func_08BDDD68, func_08BDE864, func_08C4B8C0): the vector {begin, end, capacity} of elements of (1 << shift) bytes receives `count` copies of *value before `position`.
// size = (end - begin) >> shift; a size over `limit` - count calls func_08B5ADDC(message) first; bytes = (size + max(size, count)) << shift (-(1 << shift) on overflow of the sum); the block comes from func_08A5BC20(bytes, 4) (the old block is freed with func_08A5BC54(begin, ((capacity - begin) >> shift) << shift, 4)) or, with
// `plain`, from func_08B35DA0(bytes) (nothing is allocated when the sum is 0; the old block is freed with func_08B35254(begin)). Then e = copy_block(begin, position, block, sp + 3), fill_block(e, count, value, sp + 2), last = copy_block(position, end', e + (count << shift), sp + 1), destroy_range(begin, end', sp), the old block is freed and the vector becomes {block, last, block + bytes}; v0 = block + bytes.
struct GrowRow {
    std::uint32_t copy_block, fill_block, destroy_range, message, limit;
    unsigned shift;
    bool plain;
    std::uint32_t align = 0u;  // non-zero: the block comes from func_08B35840(align, bytes) (no zero check) and is freed like the plain one
};
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (g.limit - size < count) (void)call_set(rt, ctx, 0x08B5ADDCu, {g.message});`; `const std::uint32_t larger = size < count ? count : size;`; `if (g.align != 0u)`; `if (!overflow) bytes = sum << g.shift;`; `} else if (!g.plain)`; `if (!overflow) bytes = sum << g.shift;`; `if (!overflow)`; `if (sum == 0u)`; `if (allocate)`; `if (!g.plain && g.align == 0u)`; `if (old_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<std::uint32_t>(signed_of(cap`; `if (old_begin != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old_begin});`
inline void fill_insert_grow(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t vector, std::uint32_t position, std::uint32_t count, std::uint32_t value, const GrowRow &g) {
    const std::uint32_t end = word(rt, vector + 4u);
    std::uint32_t begin = word(rt, vector);
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> g.shift);
    put(rt, frame.at(0xCu), size);
    if (g.limit - size < count) (void)call_set(rt, ctx, 0x08B5ADDCu, {g.message});
    const std::uint32_t larger = size < count ? count : size;
    const std::uint32_t sum = size + larger;
    const bool overflow = sum < size;
    std::uint32_t bytes = 0u - (1u << g.shift);
    std::uint32_t block = 0u;
    if (g.align != 0u) {
        if (!overflow) bytes = sum << g.shift;
        block = call_set(rt, ctx, 0x08B35840u, {g.align, bytes});
        begin = word(rt, vector);
    } else if (!g.plain) {
        if (!overflow) bytes = sum << g.shift;
        block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    } else {
        bool allocate = true;
        if (!overflow) {
            bytes = 0u;
            if (sum == 0u) {
                allocate = false;
            } else {
                bytes = sum << g.shift;
            }
        }
        if (allocate) {
            block = call_set(rt, ctx, 0x08B35DA0u, {bytes});
            begin = word(rt, vector);
        }
    }
    const std::uint32_t first = call_set(rt, ctx, g.copy_block, {begin, position, block, frame.at(3u)});
    (void)call_set(rt, ctx, g.fill_block, {first, count, value, frame.at(2u)});
    const std::uint32_t last = call_set(rt, ctx, g.copy_block, {position, word(rt, vector + 4u), (count << g.shift) + first, frame.at(1u)});
    (void)call_set(rt, ctx, g.destroy_range, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    const std::uint32_t old_begin = word(rt, vector), capacity = word(rt, vector + 8u);
    if (!g.plain && g.align == 0u) {
        ctx.gpr[4] = old_begin;
        ctx.gpr[2] = static_cast<std::uint32_t>(signed_of(capacity - old_begin) >> g.shift);
        if (old_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {old_begin, static_cast<std::uint32_t>(signed_of(capacity - old_begin) >> g.shift) << g.shift, 4u});
    } else {
        ctx.gpr[2] = block + bytes;  // the delay slot of the beqz
        if (old_begin != 0u) (void)call_set(rt, ctx, 0x08B35254u, {old_begin});
    }
    ctx.gpr[2] = block + bytes;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, last);
    put(rt, vector, block);
}

// The callees of vector_fill_insert (the row of each member): `temp_construct(sp + 8, value)`, `move_tail(end - 4n, end, end, sp + 6)`, `fill(first, last, temp)`, `fill_uninit(end, count, temp, sp + 5)`, `copy_uninit(position, end, dest, sp + 4)`, and for the reallocating half `copy_to_block(first, last, dest, sp + 3 / sp + 1)`,
// `fill_block(e, n, value, sp + 2)`, `destroy_range(begin, end, sp)` and the message of the length error (the argument of func_08B5ADDC).
struct FillInsertRow {
    std::uint32_t temp_construct, move_tail, fill, fill_uninit, copy_uninit, copy_to_block, fill_block, destroy_range, message;
    std::uint32_t temp_destroy;  // func_08A5B9EC, or the member's own
    std::uint32_t assign;        // 0: the element move is func_08A5BAD8(dest, *source) (skipped when dest == source); otherwise assign(dest, source) always
    unsigned shift;              // log2 of the element size
    std::uint32_t align;         // 0: func_08A5BC20(bytes, 4) allocates; otherwise func_08B35840(align, bytes)
    std::uint32_t frame_bytes = 0x40u, count_at = 0x10u, temp_at = 8u;  // the stack frame: its size and where count and the temporary sit
};

// vector_fill_insert<Row>(vector, position, count, value): insert `count` copies of *value before `position` into a vector of 4-byte elements {begin, end, capacity} (func_08B85F30, func_08C02A4C). Nothing happens when count == 0 (v0 untouched). With room (count <= (capacity - end) >> 2) a temporary copy of the value
// is made at sp + 8; with n = (end - position) >> 2 elements behind the position: n > count moves the last `count` elements up (move_tail, then one func_08A5BAD8(dest, *source) per element of the overlap, from the back), moves the end by count and fills [position, position + count); otherwise the tail is filled
// past the end (count - n copies), the end moves, the old tail is copied after it, the end moves by n and [position, old end) is filled; the temporary is destroyed (func_08A5B9EC, v0 = its result). Without room: size = (end - begin) >> 2, a size over 0x3FFFFFFF - count calls func_08B5ADDC(message) first, bytes = 4 * (size + max(size, count)) (-4 on overflow),
// block = func_08A5BC20(bytes, 4), e = copy_to_block(begin, position, block), e' = fill_block(e, count, value), copy_to_block(position, end, e + 4 * count), destroy_range(begin, end), the old block is freed with func_08A5BC54(begin, ((capacity - begin) >> 2) * 4, 4) and the vector becomes {block, new end, block + bytes}; v0 = block + bytes.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (room < count)`; `const std::uint32_t temp = frame.at(8u);`; `if (count < tail)`; `if (signed_of(tail) > 0)`; `for (std::uint32_t done = 0u; done != tail; ++done)`; `if (Row.assign != 0u)`; `} else if (to != from)`; `if (Row.temp_destroy != 0u) (void)call_set(rt, ctx, Row.temp_destroy, {temp});`
template <FillInsertRow Row>
void vector_fill_insert(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr unsigned shift = Row.shift;
    constexpr std::uint32_t size = 1u << shift;
    const std::uint32_t vector = ctx.gpr[4], position = ctx.gpr[5], count = ctx.gpr[6], value = ctx.gpr[7];
    GuestFrame frame(ctx, Row.frame_bytes);
    put(rt, frame.at(Row.count_at), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const std::uint32_t end = word(rt, vector + 4u);
    const std::uint32_t room = static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - end) >> shift);
    if (room < count) {
        fill_insert_grow(rt, ctx, frame, vector, position, count, value, GrowRow{Row.copy_to_block, Row.fill_block, Row.destroy_range, Row.message, 0xFFFFFFFFu >> shift, shift, false, Row.align});
        return;
    }
    const std::uint32_t temp = frame.at(Row.temp_at);
    (void)call_set(rt, ctx, Row.temp_construct, {temp, value});
    std::uint32_t tail = static_cast<std::uint32_t>(signed_of(end - position) >> shift);  // s3
    if (count < tail) {
        (void)call_set(rt, ctx, Row.move_tail, {end - (count << shift), end, end, frame.at(6u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (count << shift));
        ctx.gpr[2] = word(rt, vector + 4u);  // addu v0, v0, v1
        std::uint32_t from = end - (count << shift);  // s0
        tail = static_cast<std::uint32_t>(signed_of(from - position) >> shift);
        if (signed_of(tail) > 0) {
            std::uint32_t to = end;  // s2
            for (std::uint32_t done = 0u; done != tail; ++done) {
                to -= size;
                from -= size;
                if (Row.assign != 0u) {
                    ctx.gpr[5] = from;  // the delay slot of the jal
                    (void)call_set(rt, ctx, Row.assign, {to, from});
                } else if (to != from) {
                    (void)call_set(rt, ctx, 0x08A5BAD8u, {to, word(rt, from)});
                }
            }
        }
        (void)call_set(rt, ctx, Row.fill, {position, position + (count << shift), temp});
    } else {
        ctx.gpr[2] = end - position;
        (void)call_set(rt, ctx, Row.fill_uninit, {end, count - tail, temp, frame.at(5u)});
        const std::uint32_t new_end = word(rt, vector + 4u) + ((count - tail) << shift);
        put(rt, vector + 4u, new_end);
        ctx.gpr[2] = (count - tail) << shift;
        (void)call_set(rt, ctx, Row.copy_uninit, {position, end, new_end, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (tail << shift));
        ctx.gpr[2] = tail << shift;  // sll v0, s3, shift
        (void)call_set(rt, ctx, Row.fill, {position, end, temp});
    }
    if (Row.temp_destroy != 0u) (void)call_set(rt, ctx, Row.temp_destroy, {temp});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// The callees of fill_insert_bytes (the row of each member): move_tail(end - 2n, end, end, sp + 6), fill(first, last, temp), fill_uninit(end, count, temp, sp + 5), copy_uninit(position, end, dest, sp + 4), fill_block(e, n, value, sp + 2), copy_block(first, last, dest, sp + 3 / sp + 1), destroy_range(begin, end, sp)
// and the message of the length error (the argument of func_08B5ADDC).
struct FillInsertBytesRow {
    std::uint32_t move_tail, fill, fill_uninit, copy_uninit, fill_block, copy_block, destroy_range, message;
};

// fill_insert_bytes<Row>(vector, position, count, value): vector_fill_insert for a vector of 2-byte elements {begin, end, capacity} (func_08BDDD68, func_08BDE864): the element is two bytes that the function copies itself (the temporary at sp + 7 / sp + 8, the overlap of the move is a byte-pair loop), the room is
// counted in halfwords, the reallocating half is fill_insert_grow (plain allocator, limit 0x7FFFFFFF). Nothing happens when count == 0 (v0 untouched); v0 = the last call's result, or block + bytes after a reallocation.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (count == 0u) return;`; `if (room < count)`; `const std::uint32_t low = byte_u(rt, value), high = byte_u(rt, value + 1u);`; `if (count < tail)`; `if (signed_of(moved) > 0)`; `for (std::uint32_t done = 0u; done != moved; ++done)`
template <FillInsertBytesRow Row>
void fill_insert_bytes(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t vector = ctx.gpr[4], position = ctx.gpr[5], count = ctx.gpr[6], value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const std::uint32_t end = word(rt, vector + 4u);
    const std::uint32_t room = static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - end) >> 1);
    if (room < count) {
        fill_insert_grow(rt, ctx, frame, vector, position, count, value, GrowRow{Row.copy_block, Row.fill_block, Row.destroy_range, Row.message, 0x7FFFFFFFu, 1u, true});
        return;
    }
    const std::uint32_t low = byte_u(rt, value), high = byte_u(rt, value + 1u);
    std::uint32_t tail = static_cast<std::uint32_t>(signed_of(end - position) >> 1);
    put8(rt, frame.at(7u), low);
    put8(rt, frame.at(8u), high);
    const std::uint32_t temp = frame.at(7u);
    if (count < tail) {
        (void)call_set(rt, ctx, Row.move_tail, {end - (count << 1), end, end, frame.at(6u)});
        std::uint32_t from = end - (count << 1);
        const std::uint32_t moved = static_cast<std::uint32_t>(signed_of(from - position) >> 1);
        put(rt, vector + 4u, word(rt, vector + 4u) + (count << 1));
        ctx.gpr[2] = word(rt, vector + 4u);  // addu v0, v0, v1
        std::uint32_t to = end;
        if (signed_of(moved) > 0) {
            for (std::uint32_t done = 0u; done != moved; ++done) {
                from -= 2u;
                to -= 2u;
                put8(rt, to, byte_u(rt, from));
                ctx.gpr[2] = byte_u(rt, from + 1u);  // lbu v0, 1(a1)
                put8(rt, to + 1u, ctx.gpr[2]);
            }
        }
        (void)call_set(rt, ctx, Row.fill, {position, position + (count << 1), temp});
    } else {
        ctx.gpr[2] = end - position;
        (void)call_set(rt, ctx, Row.fill_uninit, {end, count - tail, temp, frame.at(5u)});
        const std::uint32_t new_end = word(rt, vector + 4u) + ((count - tail) << 1);
        put(rt, vector + 4u, new_end);
        ctx.gpr[2] = (count - tail) << 1;
        (void)call_set(rt, ctx, Row.copy_uninit, {position, end, new_end, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (tail << 1));
        ctx.gpr[2] = tail << 1;  // sll v0, s3, 1
        (void)call_set(rt, ctx, Row.fill, {position, end, temp});
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// The callees of fill_insert_scalar (the row of each member).
struct FillInsertScalarRow {
    std::uint32_t move_tail, fill, fill_uninit, copy_uninit, copy_block, fill_block, destroy_range, message;
    unsigned kind;  // 0: a halfword element (lhu / sh), 1: a word (lw / sw), 2: a float (lwc1 / swc1: the value also stays in $f0), 3: a byte (lbu / sb)
    bool plain;     // the allocator of fill_insert_grow
};

// fill_insert_scalar<Row>(vector, position, count, value): vector_fill_insert for a vector of scalars {begin, end, capacity}: func_08B8AB38 (halfwords), func_08BFB68C (words), func_08BEF324 (floats) and func_08C4B8C0 (halfwords, the plain allocator). Nothing happens when count == 0 (v0 untouched). With room, the element is copied to sp + 8; with
// n = (end - position) >> shift: n > count moves the last `count` elements up with move_tail(end - count*size, end, end, sp + 6), then func_08B79BAC(end - bytes, position, bytes) moves the overlap (bytes = (end - count*size - position) with its low `shift` bits cleared), the end grows by count*size and fill(position, position + count*size, temp) runs; otherwise
// fill_uninit(end, count - n, temp, sp + 5), the end grows, copy_uninit(position, end, new end, sp + 4), the end grows by n*size and fill(position, end, temp) runs. v0 = the last call's result. Without room fill_insert_grow does it.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `constexpr unsigned shift = Row.kind == 0u ? 1u : (Row.kind == 3u ? 0u : 2u);`; `if (count == 0u) return;`; `if (room < count)`; `if (Row.kind == 0u)`; `} else if (Row.kind == 3u)`; `ctx.gpr[2] = count < tail ? 1u : 0u;`; `if (Row.kind == 2u) ctx.fpr[0] = float_at(rt, value);`; `if (count < tail)`; `if (shift != 0u) ctx.gpr[2] = tail << shift;`
template <FillInsertScalarRow Row>
void fill_insert_scalar(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    constexpr unsigned shift = Row.kind == 0u ? 1u : (Row.kind == 3u ? 0u : 2u);
    const std::uint32_t vector = ctx.gpr[4], position = ctx.gpr[5], count = ctx.gpr[6], value = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    put(rt, frame.at(0x10u), count);  // the delay slot of the beqz
    if (count == 0u) return;
    const std::uint32_t end = word(rt, vector + 4u);
    const std::uint32_t room = static_cast<std::uint32_t>(signed_of(word(rt, vector + 8u) - end) >> shift);
    if (room < count) {
        const GrowRow grow{Row.copy_block, Row.fill_block, Row.destroy_range, Row.message, 0xFFFFFFFFu >> shift, shift, Row.plain};
        fill_insert_grow(rt, ctx, frame, vector, position, count, value, grow);
        return;
    }
    const std::uint32_t temp = frame.at(8u);
    std::uint32_t tail = static_cast<std::uint32_t>(signed_of(end - position) >> shift);
    if (Row.kind == 0u) {
        put16(rt, temp, half_u(rt, value));
        ctx.gpr[2] = half_u(rt, value);
    } else if (Row.kind == 3u) {
        put8(rt, temp, byte_u(rt, value));
        ctx.gpr[2] = count < tail ? 1u : 0u;  // the sltu that picks the branch
    } else {
        put(rt, temp, word(rt, value));
        if (Row.kind == 2u) ctx.fpr[0] = float_at(rt, value);
        else ctx.gpr[2] = word(rt, value);
    }
    if (count < tail) {
        (void)call_set(rt, ctx, Row.move_tail, {end - (count << shift), end, end, frame.at(6u)});
        const std::uint32_t step = count << shift;
        std::uint32_t bytes = end - step - position;
        bytes &= ~((1u << shift) - 1u);
        put(rt, vector + 4u, word(rt, vector + 4u) + step);  // the delay slot of the jal
        (void)call_set(rt, ctx, 0x08B79BACu, {end - bytes, position, bytes});
        (void)call_set(rt, ctx, Row.fill, {position, position + step, temp});
    } else {
        (void)call_set(rt, ctx, Row.fill_uninit, {end, count - tail, temp, frame.at(5u)});
        const std::uint32_t new_end = word(rt, vector + 4u) + ((count - tail) << shift);
        put(rt, vector + 4u, new_end);
        ctx.gpr[2] = (count - tail) << shift;
        (void)call_set(rt, ctx, Row.copy_uninit, {position, end, new_end, frame.at(4u)});
        put(rt, vector + 4u, word(rt, vector + 4u) + (tail << shift));
        if (shift != 0u) ctx.gpr[2] = tail << shift;  // sll v0, s3, shift: the fill callee leaves v0 as it finds it
        (void)call_set(rt, ctx, Row.fill, {position, end, temp});
    }
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// args_to_vector<Callee>(a0, handle, count, holder): func_089B2014 (Callee func_089B1FCC) and func_089B2324 (Callee func_089B22A4), a script native that gathers `count` arguments into a vector of words {begin, end, capacity} at sp + 0x1C. With count <= 0 nothing happens (v0 untouched). Otherwise
// the object o = *holder (a null one calls func_08A5BB7C(D_08CA50BC) first, every time it is read) answers its virtual slot 0x78: a non-zero answer makes n = the virtual slot 0x7C of o the count, the vector is resized to n words (func_08BF9B6C(vec, begin + 4n) when it is longer, else func_08BFB68C(vec, end, n - size, &0) fills with zero)
// and each word i is the answer of func_089A354C(&tmp, tmp2) after the virtual slot 0x84 of o with (tmp2, o, i) (the temporaries are destroyed with func_08A5B9EC); a zero answer resizes to `count` words the same way and each word i is func_089A354C(&tmp, holder + 4i). Then func_089AB370(&cell, handle), the object cell[0] (null: func_08A5BB7C(D_08CA50C4)) gets Callee(cell[0], &vec), the cell is destroyed, func_08BF8B48(begin, end, sp)
// destroys the elements and the block is freed with func_08A5BC54(begin, ((capacity - begin) >> 2) << 2, 4). v0 = the last call's result, or the capacity in words when there is no block.
// Branches the routes do not take: not registered, see its HOT93 lines (read against the asm only; the callee func_08BF9B6C takes the end of the range as a2, found by reading the callee).
template <std::uint32_t Callee>
void args_to_vector(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t handle = ctx.gpr[5], count = ctx.gpr[6], holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x60u);
    if (signed_of(count) <= 0) return;
    const std::uint32_t vector = frame.at(0x1Cu), vector_end = frame.at(0x20u), vector_capacity = frame.at(0x24u);
    put(rt, vector, 0u);
    put(rt, vector_end, 0u);
    put(rt, vector_capacity, 0u);  // the delay slot of the bnez
    const auto object = [&]() {
        const std::uint32_t o = word(rt, holder);
        if (o == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA50BCu});
        return o;
    };
    const auto resize = [&](std::uint32_t wanted, std::uint32_t zero) {
        const std::uint32_t end = word(rt, vector_end), begin = word(rt, vector);
        const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 2);
        put(rt, zero, 0u);
        if (wanted < size) {
            (void)call_set(rt, ctx, 0x08BF9B6Cu, {vector, begin + (wanted << 2), end});
        } else {
            (void)call_set(rt, ctx, 0x08BFB68Cu, {vector, end, wanted - size, zero});
        }
    };
    const std::uint32_t first = object();
    const std::uint32_t kind = call_set(rt, ctx, slot_of(rt, first, 0x78u), {first});
    std::uint32_t cell = frame.at(0xCu);
    if (kind != 0u) {
        const std::uint32_t second = object();
        const std::uint32_t wanted = call_set(rt, ctx, slot_of(rt, second, 0x7Cu), {second});
        resize(wanted, frame.at(8u));
        for (std::uint32_t i = 0u; i != wanted; ++i) {
            const std::uint32_t begin = word(rt, vector);
            const std::uint32_t o = object();
            (void)call_set(rt, ctx, slot_of(rt, o, 0x84u), {frame.at(0x14u), o, i});
            (void)call_set(rt, ctx, 0x089A354Cu, {frame.at(0x18u), frame.at(0x14u)});
            put(rt, begin + (i << 2), word(rt, frame.at(0x18u)));  // the delay slot of the jal
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x18u)});
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x14u)});
        }
    } else {
        resize(count, frame.at(4u));
        std::uint32_t source = holder;
        for (std::uint32_t i = 0u; i != count; ++i) {
            const std::uint32_t slot = word(rt, vector) + (i << 2);
            (void)call_set(rt, ctx, 0x089A354Cu, {frame.at(0x10u), source});
            put(rt, slot, word(rt, frame.at(0x10u)));  // the delay slot of the jal
            (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(0x10u)});
            source += 4u;
        }
    }
    (void)call_set(rt, ctx, 0x089AB370u, {cell, handle});
    const std::uint32_t target = word(rt, cell);
    if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA50C4u});
    (void)call_set(rt, ctx, Callee, {target, vector});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {cell});
    const std::uint32_t begin = word(rt, vector);
    (void)call_set(rt, ctx, 0x08BF8B48u, {begin, word(rt, vector_end), frame.at(0u)});
    const std::uint32_t block = word(rt, vector);
    const std::uint32_t words = static_cast<std::uint32_t>(signed_of(word(rt, vector_capacity) - block) >> 2);
    ctx.gpr[2] = words;
    if (block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {block, words << 2, 4u});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// copy_0x92(source, dest): the unrolled copy of 0x92 bytes the original makes (0x90 bytes in blocks of 8 halfword-wise when either address is not word aligned, in blocks of 16 word-wise otherwise, then one more halfword). Each block is read whole before it is written.
inline void copy_0x92(psprecomp::Runtime &rt, std::uint32_t source, std::uint32_t dest) {
    const std::uint32_t end = source + 0x90u;
    if (((source | dest) & 3u) != 0u) {
        while (source != end) {
            const std::uint32_t h0 = half_u(rt, source), h1 = half_u(rt, source + 2u), h2 = half_u(rt, source + 4u), h3 = half_u(rt, source + 6u);
            put16(rt, dest, h0);
            put16(rt, dest + 2u, h1);
            put16(rt, dest + 4u, h2);
            put16(rt, dest + 6u, h3);
            source += 8u;
            dest += 8u;
        }
    } else {
        while (source != end) {
            const std::uint32_t w0 = word(rt, source), w1 = word(rt, source + 4u), w2 = word(rt, source + 8u), w3 = word(rt, source + 0xCu);
            put(rt, dest, w0);
            put(rt, dest + 4u, w1);
            put(rt, dest + 8u, w2);
            put(rt, dest + 0xCu, w3);
            source += 0x10u;
            dest += 0x10u;
        }
    }
    put16(rt, dest, half_u(rt, source));
}

// func_088EFA1C(this, a1, source): this[0xC8] = 8, this[0xC9..0xCB] = 0; the 0x92 bytes at `source` (the table at D_08CDD650 when it is null) are copied to this + 0x24; func_088EF8B0(this + 0xB6); a non-null this[0x20] also calls func_088EF814(this + 0xB6); this[0xC9] = this[0xB7]. With the pair p = this[0xCC] = {begin, count} two
// function objects are built on the stack: {D_088F12E0, 0} at sp + 0x10 and func_08BB8784(begin, begin + 84 * count, sp + 0x10) gives r; with q = this[0xCC] again ({.., .., b, n}) the object at sp is {D_088F0F08, 0, ., ., ., ., r, 12 * count, r, 12 * count} (r and 12 * count at sp + 0x18, 0x1C, 0x20, 0x24) and func_08BB8838(b, b + 8 * n, sp) runs; v0 = its result.
// Branches the routes do not take: not registered, see its HOT93 line (read against the asm only).
[[maybe_unused]] void func_088EFA1C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    put8(rt, self + 0xC8u, 8u);
    put8(rt, self + 0xC9u, 0u);
    put8(rt, self + 0xCAu, 0u);
    put8(rt, self + 0xCBu, 0u);
    copy_0x92(rt, source != 0u ? source : 0x08CDD650u, self + 0x24u);
    const std::uint32_t inner = self + 0xB6u;
    (void)call_set(rt, ctx, 0x088EF8B0u, {inner});
    const std::uint32_t flag = word(rt, self + 0x20u);
    ctx.gpr[5] = flag;
    if (flag != 0u) (void)call_set(rt, ctx, 0x088EF814u, {inner});
    put8(rt, self + 0xC9u, byte_u(rt, self + 0xB7u));
    const std::uint32_t pair = word(rt, self + 0xCCu);
    const std::uint32_t count = word(rt, pair + 4u), begin = word(rt, pair);
    const std::uint32_t scaled = (count << 4) - (count << 2);  // 12 * count
    put(rt, frame.at(0x10u), 0x088F12E0u);
    put(rt, frame.at(0x14u), 0u);  // the delay slot of the jal
    const std::uint32_t r = call_set(rt, ctx, 0x08BB8784u, {begin, begin + ((scaled << 3) - scaled), frame.at(0x10u)});
    ctx.gpr[3] = scaled;
    put(rt, frame.at(0x18u), r);
    put(rt, frame.at(0x20u), r);
    const std::uint32_t pair2 = word(rt, self + 0xCCu);
    put(rt, frame.at(0x1Cu), scaled);
    put(rt, frame.at(0x24u), scaled);
    put(rt, frame.at(0u), 0x088F0F08u);
    const std::uint32_t first = word(rt, pair2 + 8u), n = word(rt, pair2 + 0xCu);
    put(rt, frame.at(4u), 0u);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08BB8838u, {first, first + (n << 3), frame.at(0u)});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// take_vector(vector, destroy_at): the vector {begin, end, capacity} at `vector` is cleared (the three words zero) and its old contents handed on: destroy(begin, end, sp-slot), then a non-null block is freed with func_08A5BC54(begin, ((capacity - begin) >> 2) * 4, 4). The old words are kept at frame[`copy`..+8] like the original does (the destroy call reads the slot address).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {block, words << 2, 4u});`
inline void clear_vector_words(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, std::uint32_t vector, std::uint32_t copy, std::uint32_t slot) {
    const std::uint32_t begin = word(rt, vector), end = word(rt, vector + 4u), capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put(rt, frame.at(copy), begin);
    put(rt, frame.at(copy + 8u), capacity);
    put(rt, frame.at(copy + 4u), end);  // the delay slot of the jal
    (void)call_set(rt, ctx, 0x08C02614u, {begin, end, slot});
    const std::uint32_t block = word(rt, frame.at(copy));
    const std::uint32_t words = static_cast<std::uint32_t>(signed_of(word(rt, frame.at(copy + 8u)) - block) >> 2);
    ctx.gpr[2] = words;
    if (block != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {block, words << 2, 4u});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08A17818(): under the lock D_08CF6250 (func_08B344E0 / func_08B3457C), when the list head h = func_08A17698() has a first node other than itself and the slot D_08CF6240 is empty: the node n = h[0] hands its string n[8] and its pointer n[0xC] to the slots D_08CF6244 / D_08CF6248 (func_08B855E0 assigns the string unless the same cell; a different n[0xC] frees the old one
// with func_08A5BA08 / func_08A5B930 and is stored in D_08CF6244[4]); the first node of func_08A17698() is unlinked (func_08B5C094), its pointer is freed (func_08A5B930), its string released (release_cell) and the node freed with func_08A5BC54(node, 0x10, 4). A new object o = func_08B0DBF8(func_08B62344(0x130)) with o[0] = D_08CD05C0 is initialised with func_08B0EA48(o, the string): on success o[0x30] = D_08A17A0C,
// o[0x34] = 0, o[0x68] = 1, o[0x10C] = 1, o[0x120] = o[0x124] = 0, o[0x128] = 0, D_08CF6240 = o, o[0x7C] = 0, o[0x74] = D_08A17428, o[0x78] = 0 and its virtual slot 8 runs; otherwise its virtual slot 4 runs. v0 = the unlock's result.
// Branches the routes do not take: not registered, see its HOT93 line (read against the asm only).
[[maybe_unused]] void func_08A17818(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    constexpr std::uint32_t lock = 0x08CF6250u, singleton = 0x08CF6240u, string_slot = 0x08CF6244u, pointer_slot = 0x08CF6248u;
    (void)call_set(rt, ctx, 0x08B344E0u, {lock});
    const std::uint32_t head = call_set(rt, ctx, 0x08A17698u, {});
    if (word(rt, head) != head && word(rt, singleton) == 0u) {
        const std::uint32_t first = word(rt, call_set(rt, ctx, 0x08A17698u, {}));  // s0
        if (first + 8u != string_slot) {
            (void)call_set(rt, ctx, 0x08B855E0u, {string_slot, first + 8u});
            if (first + 0xCu != pointer_slot) {
                const std::uint32_t old = word(rt, first + 0xCu);
                if (old != 0u) (void)call_set(rt, ctx, 0x08A5BA08u, {old});
                const std::uint32_t kept = word(rt, string_slot + 4u);
                if (kept != 0u) (void)call_set(rt, ctx, 0x08A5B930u, {kept});
                put(rt, string_slot + 4u, word(rt, first + 0xCu));
            }
        }
        const std::uint32_t node = word(rt, call_set(rt, ctx, 0x08A17698u, {}));  // s0
        (void)call_set(rt, ctx, 0x08B5C094u, {node});
        const std::uint32_t pointer = word(rt, node + 0xCu);
        if (pointer != 0u) (void)call_set(rt, ctx, 0x08A5B930u, {pointer});
        release_cell(rt, ctx, word(rt, node + 8u), frame.at(0u));
        ctx.gpr[5] = 0x10u;
        (void)call_set(rt, ctx, 0x08A5BC54u, {node, 0x10u, 4u});
        const std::uint32_t name = word(rt, string_slot);  // s0, the delay slot of the jal
        const std::uint32_t raw = call_set(rt, ctx, 0x08B62344u, {0x130u});
        (void)call_set(rt, ctx, 0x08B0DBF8u, {raw});
        put(rt, raw, 0x08CD05C0u);
        const std::uint32_t ready = call_set(rt, ctx, 0x08B0EA48u, {raw, name});
        if (ready != 0u) {
            put(rt, raw + 0x30u, 0x08A17A0Cu);
            put(rt, raw + 0x34u, 0u);
            put8(rt, raw + 0x68u, 1u);
            put(rt, singleton, raw);
            put8(rt, raw + 0xF8u + 0x14u, 1u);
            put8(rt, raw + 0xF8u + 0x30u, 0u);
            put(rt, raw + 0xF8u + 0x2Cu, 0u);
            put(rt, raw + 0xF8u + 0x28u, 0u);
            put(rt, word(rt, singleton) + 0x7Cu, 0u);
            put(rt, word(rt, singleton) + 0x74u, 0x08A17428u);
            put(rt, word(rt, singleton) + 0x78u, 0u);
            const std::uint32_t owner = word(rt, singleton);
            (void)call_set_v0(rt, ctx, slot_of(rt, owner, 8u), {owner});
        } else {
            (void)call_set_v0(rt, ctx, slot_of(rt, raw, 4u), {raw});
        }
    }
    (void)call_set(rt, ctx, 0x08B3457Cu, {lock});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// ---------------------------------------------------------------------------------------------------------------------------------------------------

// func_08A6F4D8(this, source, separator): func_08A98A70(this); the text t = func_08A6BFFC(source) is split at every occurrence of the string *separator (func_08B7CA4C(text, separator) finds the next one): each piece [start, found) is made into a string (func_08C2486C(&piece, start, found, sp + 3)), copied (func_08A6D2D4) and appended to the vector of strings at container + 0x14 with container = this[0]
// (a null container calls func_08A5BB7C(D_08CB0774) first; a full vector goes through func_08B8A03C(vector, end, value), otherwise func_08A76ABC(end, value) constructs it in place), and the piece is released (release_cell); the rest after the last separator is appended the same way (func_08B85EB8 makes it). v0 = this on every path.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (container == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0774u});`; `if (end != 0u) (void)call_set(rt, ctx, 0x08A76ABCu, {end, copy_cell});`; `if (found != 0u)`
void func_08A6F4D8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], source = ctx.gpr[5], separator_slot = ctx.gpr[6];
    GuestFrame frame(ctx, 0x50u);
    (void)call_set(rt, ctx, 0x08A98A70u, {self});
    const std::uint32_t separator = word(rt, separator_slot);  // s5, the delay slot of the jal
    const std::uint32_t text = call_set(rt, ctx, 0x08A6BFFCu, {source});
    std::uint32_t start = text;  // s2
    std::uint32_t found = call_set(rt, ctx, 0x08B7CA4Cu, {text, separator});  // s3
    const auto append = [&](std::uint32_t copy_cell, std::uint32_t source_cell) {
        const std::uint32_t container = word(rt, self);  // s0 / s1
        if (container == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB0774u});
        const std::uint32_t vector = container + 0x14u;
        (void)call_set(rt, ctx, 0x08A6D2D4u, {copy_cell, source_cell});
        const std::uint32_t end = word(rt, vector + 4u), capacity = word(rt, vector + 8u);
        if (end == capacity) {
            (void)call_set(rt, ctx, 0x08B8A03Cu, {vector, word(rt, container + 0x18u), copy_cell});
        } else {
            ctx.gpr[2] = end + 4u;  // the delay slot of the beqz
            if (end != 0u) (void)call_set(rt, ctx, 0x08A76ABCu, {end, copy_cell});
            ctx.gpr[2] = word(rt, vector + 4u) + 4u;
            put(rt, vector + 4u, ctx.gpr[2]);
        }
    };
    if (found != 0u) {
        const std::uint32_t separator_length = word(rt, separator - 0xCu);  // s7
        const std::uint32_t piece = frame.at(0x10u), copy = frame.at(8u);
        for (;;) {
            (void)call_set(rt, ctx, 0x08C2486Cu, {piece, start, found, frame.at(3u)});
            append(copy, piece);
            start = found + separator_length;
            (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
            found = call_set(rt, ctx, 0x08B7CA4Cu, {start, separator});
            release_cell(rt, ctx, word(rt, piece), frame.at(1u));
            if (found == 0u) break;
        }
    }
    const std::uint32_t rest = frame.at(0xCu), copy = frame.at(4u);
    (void)call_set(rt, ctx, 0x08B85EB8u, {rest, start, frame.at(2u)});
    append(copy, rest);
    (void)call_set(rt, ctx, 0x08A5B9ECu, {copy});
    release_cell(rt, ctx, word(rt, rest), frame.at(0u));
    ctx.gpr[2] = self;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The registered instances (one function per address, the row of each member in its call).

void func_08975314(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scan_block<0x08CA2CE0u, 0x08CA2D58u>(rt, ctx); }
void func_089A16CC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scan_block<0x08CA4A7Cu, 0x08CA4AF4u>(rt, ctx); }
void func_089F8B2C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scan_block<0x08CA84ECu, 0x08CA856Cu>(rt, ctx); }
void func_08A05D3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { scan_block<0x08CA8E4Cu, 0x08CA8EC4u>(rt, ctx); }
void func_0896ED94(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { flag_dispatch_a<0x40000000u, 0x08CA2AE4u>(rt, ctx); }
void func_0896EFAC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { flag_dispatch_a<0x80000000u, 0x08CA2AF0u>(rt, ctx); }
void func_0896F7C4(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { flag_dispatch_b<0x08000000u, 0x08CA2B28u>(rt, ctx); }
void func_089702C8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { notify_then_gate_b<0x20000000u, 0x08CA2B64u, 1u>(rt, ctx); }
void func_0896F9DC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { object_call_c<0x08CA2B30u>(rt, ctx); }
void func_0896FE3C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { object_call_c<0x08CA2B48u>(rt, ctx); }
void func_088D8F8C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { assign_holder<0x65Cu, false>(rt, ctx); }
void func_08B9A958(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { assign_holder<0u, true>(rt, ctx); }
void func_08B85F30(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_fill_insert<FillInsertRow{0x08A76ABCu, 0x08B856F4u, 0x08B85B5Cu, 0x08B85AF4u, 0x08B85A90u, 0x08B859C4u, 0x08B85A28u, 0x08B856B0u, 0x08C97BD8u, 0x08A5B9ECu, 0u, 2u, 0u}>(rt, ctx);
}
void func_08C02A4C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_fill_insert<FillInsertRow{0x08A1A718u, 0x08C02658u, 0x08C02894u, 0x08C0282Cu, 0x08C027C8u, 0x08C026FCu, 0x08C02760u, 0x08C02614u, 0x08CA69C4u, 0x08A5B9ECu, 0u, 2u, 0u}>(rt, ctx);
}
void func_08C254A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_fill_insert<FillInsertRow{0x08A6972Cu, 0x08C25238u, 0x08C24F48u, 0x08C251D0u, 0x08C2516Cu, 0x08C25298u, 0x08C25104u, 0x08C24F04u, 0x08CB0DD4u, 0x08A69D68u, 0x08A6A23Cu, 2u, 0u}>(rt, ctx);
}
void func_08C0729C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_fill_insert<FillInsertRow{0x0896418Cu, 0x08C06694u, 0x08C06634u, 0x08C068C0u, 0x08C0685Cu, 0x08C06790u, 0x08C067F4u, 0x08C06684u, 0x08CA75D0u, 0u, 0x089641C4u, 4u, 0x10u, 0x50u, 0x20u, 0x10u}>(rt, ctx);
}
void func_08C12BDC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    vector_fill_insert<FillInsertRow{0x089FA280u, 0x08C124BCu, 0x08C1222Cu, 0x08C1251Cu, 0x08C12458u, 0x08C1238Cu, 0x08C123F0u, 0x08C12060u, 0x08CA9108u, 0x089F9B74u, 0x089FB570u, 4u, 0x10u, 0x50u, 0x20u, 0xCu}>(rt, ctx);
}
void func_08BDDD68(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_bytes<FillInsertBytesRow{0x08BDD978u, 0x08BDDA10u, 0x08BDD948u, 0x08BDDA3Cu, 0x08BDDB70u, 0x08B8CFA8u, 0x08BDD7B8u, 0x08CA1ABCu}>(rt, ctx);
}
void func_08BDE864(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_bytes<FillInsertBytesRow{0x08BDD9DCu, 0x08BDDA74u, 0x08BDD9ACu, 0x08BDDAA0u, 0x08BDDC38u, 0x08B8CFF0u, 0x08BDD7C8u, 0x08CA1ABCu}>(rt, ctx);
}
void func_08B8AB38(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_scalar<FillInsertScalarRow{0x08B8A6ACu, 0x08B8A6D8u, 0x08B8A684u, 0x08B8A6FCu, 0x08B8A7F8u, 0x08B8A7D0u, 0x08B8A644u, 0x08C99680u, 0u, false}>(rt, ctx);
}
void func_08BFB68C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_scalar<FillInsertScalarRow{0x08BF8DBCu, 0x08BF8E18u, 0x08BF8D94u, 0x08BF8E3Cu, 0x08BF91E8u, 0x08BF9218u, 0x08BF8B48u, 0x08CA5158u, 1u, false}>(rt, ctx);
}
void func_08BEF324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_scalar<FillInsertScalarRow{0x08BEF114u, 0x08BEF068u, 0x08BEF0ECu, 0x08BEF0BCu, 0x08BEF178u, 0x08BEF150u, 0x08BEEA84u, 0x08CA3870u, 2u, false}>(rt, ctx);
}
void func_08C01FB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_scalar<FillInsertScalarRow{0x08C01F20u, 0x08C01EDCu, 0x08C01F54u, 0x08C01F80u, 0x08C01EA4u, 0x08C01E78u, 0x08C01F00u, 0x08CA6734u, 3u, false}>(rt, ctx);
}
void func_08C4B8C0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    fill_insert_scalar<FillInsertScalarRow{0x08C499C0u, 0x08C4AF08u, 0x08C4AE20u, 0x08C4AF2Cu, 0x08C46FA4u, 0x08C4B13Cu, 0x08C499B0u, 0x08CB4AFCu, 0u, true}>(rt, ctx);
}
[[maybe_unused]] void func_089B2014(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { args_to_vector<0x089B1FCCu>(rt, ctx); }
[[maybe_unused]] void func_089B2324(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { args_to_vector<0x089B22A4u>(rt, ctx); }

}  // namespace
}  // namespace hot_batch_93
}  // namespace gt::game

#define HOT93(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_93::name, gt::ReturnKind::kind)
#define HOT93N(address, name, kind) GT_DECOMP_NESTED(address, gt::game::hot_batch_93::name, gt::ReturnKind::kind)
// Not registered (its only compared case, equal, changed no memory): HOT93(0x088EFA1Cu, func_088EFA1C, Word);
// Not registered (its 8 compared cases, equal, changed no memory (the singleton already existed in all of them)): HOT93(0x08A17818u, func_08A17818, Word);
HOT93(0x08A6F4D8u, func_08A6F4D8, Word);
HOT93(0x08975314u, func_08975314, Word);
HOT93(0x089A16CCu, func_089A16CC, Word);
HOT93(0x089F8B2Cu, func_089F8B2C, Word);
HOT93(0x08A05D3Cu, func_08A05D3C, Word);
HOT93(0x0896ED94u, func_0896ED94, Word);
HOT93(0x0896EFACu, func_0896EFAC, Word);
HOT93(0x0896F7C4u, func_0896F7C4, Word);
HOT93(0x089702C8u, func_089702C8, Word);
HOT93(0x0896F9DCu, func_0896F9DC, Word);
HOT93(0x0896FE3Cu, func_0896FE3C, Word);
HOT93(0x088D8F8Cu, func_088D8F8C, Word);
HOT93(0x08B9A958u, func_08B9A958, Word);
HOT93(0x08B85F30u, func_08B85F30, Word);
HOT93(0x08C02A4Cu, func_08C02A4C, Word);
HOT93(0x08C254A8u, func_08C254A8, Word);
HOT93(0x08C0729Cu, func_08C0729C, Word);
HOT93(0x08C12BDCu, func_08C12BDC, Word);
HOT93(0x08BDDD68u, func_08BDDD68, Word);
HOT93(0x08BDE864u, func_08BDE864, Word);
HOT93(0x08B8AB38u, func_08B8AB38, Word);
HOT93(0x08BFB68Cu, func_08BFB68C, Word);
HOT93(0x08BEF324u, func_08BEF324, Word);
HOT93(0x08C01FB8u, func_08C01FB8, Word);
HOT93(0x08C4B8C0u, func_08C4B8C0, Word);
// Not registered (every case stops on 'kernel isolation (sleep would block)' (not comparable), compared 0): HOT93(0x089B2014u, func_089B2014, Word);
// Not registered (every case stops on the import stub sceDisplay::0x46F186C3 (not comparable), compared 0): HOT93(0x089B2324u, func_089B2324, Word);
