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

inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }

inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }

inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
// %hi of an address as the lui / addiu pair builds it (the addiu has the signed %lo).
inline std::uint32_t high_half(std::uint32_t address) { return (address + ((address & 0x8000u) != 0u ? 0x10000u : 0u)) & 0xFFFF0000u; }
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }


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

// func_089CB164(this): this[0] = D_08CC9FD8 and this[0x38] = D_08CCA230; then the four vectors {begin, end, capacity} at this[0x150], this[0x144], this[0x138] and this[0x12C] are each let go: the first two call func_08C01F00(begin, end, sp + 3) (sp + 2 for the second), the other two
// func_08BEEA84(begin, end, sp + 1) (sp + 0 for the last); then a non-null begin is freed with func_08A5BC54(begin, capacity - begin, 4) (the last two sizes are (capacity - begin) with the low two bits cleared). func_08A0DD40(this) and func_08A5BC54(this, 0x170, 4) end the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): none: every branch and region ran.
void func_089CB164(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[2] = 0x08CCA230u;
    ctx.gpr[20] = self + 0x12Cu;
    ctx.gpr[19] = self + 0x138u;
    ctx.gpr[18] = self + 0x144u;
    ctx.gpr[17] = self;
    ctx.gpr[16] = self + 0x150u;
    ctx.gpr[6] = frame.at(3u);
    put(rt, self, 0x08CC9FD8u);
    put(rt, self + 0x38u, 0x08CCA230u);
    const struct Vector {
        std::uint32_t offset, scan, flag;
        bool rounded;
    } vectors[] = {{0x150u, 0x08C01F00u, 3u, false}, {0x144u, 0x08C01F00u, 2u, false}, {0x138u, 0x08BEEA84u, 1u, true}, {0x12Cu, 0x08BEEA84u, 0u, true}};
    for (const Vector &vector : vectors) {
        ctx.gpr[5] = word(rt, self + vector.offset + 4u);
        (void)call_set(rt, ctx, vector.scan, {word(rt, self + vector.offset), word(rt, self + vector.offset + 4u), frame.at(vector.flag)});
        const std::uint32_t begin = word(rt, self + vector.offset);
        std::uint32_t size = word(rt, self + vector.offset + 8u) - begin;
        if (vector.rounded) size = static_cast<std::uint32_t>(signed_of(size) >> 2) << 2;
        ctx.gpr[2] = begin;
        ctx.gpr[6] = 4u;
        ctx.gpr[4] = begin;
        ctx.gpr[5] = size;
        if (begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {begin, size, 4u});
    }
    (void)call_set(rt, ctx, 0x08A0DD40u, {self});
    (void)call_set(rt, ctx, 0x08A5BC54u, {self, 0x170u, 4u});
}

// func_08AD6AB8(this, count, half): this[0] = 1.0f, the halfwords this[4] = count and this[6] = half (the low halves of a1 and a2); func_08AD6854(this + 8, 0x38, count); this[0x34] = this[0x38] = this[0x3C] = 0; a count above 0x1FFFFFFF calls func_08B5A9C8() first. b = func_08B62344(count * 8) is the
// block (this[0x34] = this[0x38] = b, this[0x3C] = b + count * 8; after the next call this[0x38] = b + count * 8 too), sp[8] = sp[0xC] = 0 and func_08C3E1CC(b, count, sp + 8, sp); func_08B2AE10(this + 0x40 / 0x50 / 0x60 / 0x70 / 0x80 / 0x90, count) six times.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): a count above 0x1FFFFFFF (0x08AD6B14 bnez to 0x08AD6B1C func_08B5A9C8) never occurred.
void func_08AD6AB8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], count = ctx.gpr[5], half = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[1] = 0x3F800000u;
    ctx.fpr[0] = 1.0f;
    ctx.gpr[18] = count;
    ctx.gpr[17] = self;
    ctx.gpr[19] = self + 0x34u;
    put16(rt, self + 6u, half);
    put_float(rt, self, 1.0f);
    put16(rt, self + 4u, count);  // the delay slot of the jal below
    (void)call_set(rt, ctx, 0x08AD6854u, {self + 8u, 0x38u, count});
    const bool too_many = 0x1FFFFFFFu < count;
    ctx.gpr[2] = too_many ? 1u : 0u;
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    put(rt, self + 0x3Cu, 0u);  // the delay slot of the beqz
    if (too_many) (void)call_set(rt, ctx, 0x08B5A9C8u, {});
    const std::uint32_t bytes = count << 3;
    ctx.gpr[16] = bytes;
    const std::uint32_t block = call_set(rt, ctx, 0x08B62344u, {bytes});
    ctx.gpr[3] = 0u;
    put(rt, self + 0x3Cu, block + bytes);
    put(rt, self + 0x34u, block);
    put(rt, self + 0x38u, block);
    ctx.gpr[2] = 0u;
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(8u), 0u);  // the delay slot of the jal below
    (void)call_set(rt, ctx, 0x08C3E1CCu, {block, count, frame.at(8u), frame.at(0u)});
    const std::uint32_t begin = word(rt, self + 0x34u);
    ctx.gpr[2] = begin;
    ctx.gpr[16] = bytes + begin;
    put(rt, self + 0x38u, bytes + begin);  // the delay slot of the jal below
    (void)call_set(rt, ctx, 0x08B2AE10u, {self + 0x40u, count});
    for (std::uint32_t offset = 0x50u; offset <= 0x90u; offset += 0x10u) (void)call_set(rt, ctx, 0x08B2AE10u, {self + offset, count});
}

// func_089BDD18(this, out, key): with e = the word D_08CF6F10 and key[0] == e: r = func_089BAB0C(this, out, key) is stored at sp[0], func_08A7C0E0(sp + 4, sp), func_08A7B544(sp + 8, key, sp + 4); out != sp + 8 copies the holder with func_08A5BAD8(out, sp[8]); func_08A5B9EC(sp + 8) and func_08A5B9EC(sp + 4) end it.
// Otherwise, when this[0x5C] is non-zero func_089BD8EC(this, out, key) runs first and a non-zero word at out ends the function (v0 = that word); then func_08A7D708(this, out, key), again a non-zero out[0] ends it; p = this[0x3C] (null: end, v0 = 0), p[4] == 0 ends it (v0 = 0), otherwise the virtual slot 0x10C of p is
// called with (p, out, key) and func_08A7BEBC(this, key, out) ends the function.
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the first part (key[0] equal to the word D_08CF6F10, 0x089BDD44 falling into 0x089BDD4C-0x089BDD9C) never ran; neither did this[0x5C] != 0 (func_089BD8EC at 0x089BDDAC, the early return at 0x089BDDB8 and 0x089BDDD4 with v0 = the word at out) nor out[0] != 0 after func_08A7D708 and nor this[0x3C] == 0 / p[4] == 0 (0x089BDDE0, 0x089BDDEC): every case reached the virtual call of slot 0x10C. Read from the asm only: those paths.
void func_089BDD18(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4], out = ctx.gpr[5], key = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    ctx.gpr[18] = key;
    ctx.gpr[17] = self;
    const std::uint32_t expected = word(rt, 0x08CF6F10u), found = word(rt, key);
    ctx.gpr[2] = high_half(0x08CF6F10u);
    ctx.gpr[7] = expected;
    ctx.gpr[3] = found;
    ctx.gpr[16] = out;  // the delay slot of the bne
    if (found == expected) {
        ctx.gpr[19] = frame.at(4u);  // the delay slot of the next jal
        const std::uint32_t built = call_set(rt, ctx, 0x089BAB0Cu, {self, out, key});
        ctx.gpr[17] = frame.at(8u);
        put(rt, frame.at(0u), built);  // the delay slot of the jal below
        (void)call_set(rt, ctx, 0x08A7C0E0u, {frame.at(4u), frame.at(0u)});
        (void)call_set(rt, ctx, 0x08A7B544u, {frame.at(8u), key, frame.at(4u)});
        const std::uint32_t copied = word(rt, frame.at(8u));
        ctx.gpr[5] = copied;  // the delay slot of the beq
        if (out != frame.at(8u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, copied});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
        (void)call_set(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
        return;
    }
    const std::uint32_t hook = word(rt, self + 0x5Cu);
    ctx.gpr[2] = hook;
    if (hook != 0u) {
        (void)call_set(rt, ctx, 0x089BD8ECu, {self, out, key});
        const std::uint32_t first = word(rt, out);
        ctx.gpr[2] = first;
        if (first != 0u) return;
    }
    (void)call_set(rt, ctx, 0x08A7D708u, {self, out, key});
    const std::uint32_t second = word(rt, out);
    ctx.gpr[2] = second;
    if (second != 0u) return;
    const std::uint32_t target = word(rt, self + 0x3Cu);
    ctx.gpr[4] = target;
    if (target == 0u) return;
    const std::uint32_t armed = word(rt, target + 4u);
    ctx.gpr[2] = armed;
    if (armed == 0u) return;
    const std::uint32_t vtable = word(rt, target);
    const std::uint32_t slot = word(rt, vtable + 0x10Cu);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = slot;
    (void)call_set(rt, ctx, slot, {target, out, key});
    (void)call_set(rt, ctx, 0x08A7BEBCu, {self, key, out});
}

// func_08A46DCC(this): func_08A69B3C(sp, D_08CAEAA4); o = func_08A5BC20(0x38, 4); func_08A7E914(o, sp); the word o is stored at sp + 4 and func_08A76AB4(sp + 8, sp + 4) fills the holder at sp + 8; func_08A69D68(sp). With h = sp[8] (re-read, null: func_08A5BB7C(D_08CAEAB4) first, five times) func_08B86FB0(h, name, callback) registers
// five pairs: (D_08CAEABC, 0x08A47294), (D_08CAEAC4, 0x08A471A0), (D_08CAEAD0, 0x08A470A8), (D_08CAEADC, 0x08A46F64), (D_08CAEAEC, 0x08A46F64). Then g = this[0] (null: func_08A5BB7C(D_08CAEAB4) first), func_08A7CE50(g, sp + 8) and func_08A5B9EC(sp + 8) (v0 is its result).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): the five null checks of h = sp[8] (0x08A46E34, 0x08A46E64, 0x08A46E94, 0x08A46EC4, 0x08A46EF4; null-case call D_08CAEAB4) and the null check of this[0] (0x08A46F20) never fired.
void func_08A46DCC(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p4 = frame.at(4u), p8 = frame.at(8u);
    ctx.gpr[19] = self;
    ctx.gpr[18] = p8;
    (void)call_set(rt, ctx, 0x08A69B3Cu, {p0, 0x08CAEAA4u});
    const std::uint32_t object = call_set(rt, ctx, 0x08A5BC20u, {0x38u, 4u});
    ctx.gpr[16] = object;  // the delay slot of the next jal
    (void)call_set(rt, ctx, 0x08A7E914u, {object, p0});
    put(rt, p4, object);  // the delay slot of the jal below
    (void)call_set(rt, ctx, 0x08A76AB4u, {p8, p4});
    (void)call_set(rt, ctx, 0x08A69D68u, {p0});
    const struct Pair {
        std::uint32_t name, callback;
    } pairs[] = {{0x08CAEABCu, 0x08A47294u}, {0x08CAEAC4u, 0x08A471A0u}, {0x08CAEAD0u, 0x08A470A8u}, {0x08CAEADCu, 0x08A46F64u}, {0x08CAEAECu, 0x08A46F64u}};
    for (unsigned index = 0u; index < 5u; ++index) {
        const std::uint32_t holder = word(rt, p8);
        ctx.gpr[16] = holder;
        if (index == 3u) ctx.gpr[17] = high_half(0x08A46F64u);  // the delay slot of the bnez
        if (holder == 0u) {
            (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAEAB4u});
            if (index == 3u) ctx.gpr[17] = high_half(0x08A46F64u);
        }
        (void)call_set(rt, ctx, 0x08B86FB0u, {holder, pairs[index].name, pairs[index].callback});
    }
    const std::uint32_t target = word(rt, self);
    ctx.gpr[16] = target;
    if (target == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAEAB4u});
    (void)call_set(rt, ctx, 0x08A7CE50u, {target, p8});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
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

// func_08A206E8(out): a = func_08AC32A4(); b = func_08AC329C(); func_08C193EC(sp + 0xC, b, 0, sp + 1) fills the string cell at sp + 0xC; when its reference word (data - 4) is not negative func_08B88FF8(sp + 0xC) runs first, then the data pointer and its length (the word at data - 0xC) are read again;
// func_08AC3554(a, data, length) decides: a non-zero answer repeats that read and calls func_08A950D0(sp + 8, data, length, 0x10) and copies the holder sp + 8 to `out` with func_08A5BAD8(out, sp[8]) unless it is `out`; zero calls func_08A94CC4(sp + 4, D_08CF6ED8) and copies sp + 4 the same way.
// func_08A5B9EC(that holder) and the string data d = sp[0xC] is released when it is not D_08D74FD0 + 0xC (func_08B60804(d - 4, -1), then func_08B8542C(d - 0xC, sp) when that is not positive).
// Branches the routes do not take (from `tools.decomp_gate coverage` of the fast gate, then checked against the asm by hand, reading the branch TARGETS): a zero answer of func_08AC3554 (0x08A2074C beqz to 0x08A20798: func_08A94CC4(sp + 4, D_08CF6ED8) and the copy of sp + 4), `out` equal to the holder (0x08A20780, 0x08A207AC), a shared empty cell (0x08A207D4) and a positive reference count (0x08A207E8) never occurred. Read from the asm only: the zero-answer path and the constant D_08CF6ED8.
void func_08A206E8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    SavedRegs saved(ctx);
    const std::uint32_t pC = frame.at(0xCu);
    ctx.gpr[17] = out;
    const std::uint32_t first = call_set(rt, ctx, 0x08AC32A4u, {});
    ctx.gpr[18] = first;
    ctx.gpr[16] = pC;  // the delay slot of the next jal
    const std::uint32_t second = call_set(rt, ctx, 0x08AC329Cu, {});
    (void)call_set(rt, ctx, 0x08C193ECu, {pC, second, 0u, frame.at(1u)});
    // The data pointer and length of the string cell, after func_08B88FF8 when the reference word is not negative (the delay slot of the bltzl reads the length only when the branch is taken).
    const auto read_string = [&](std::uint32_t &data, std::uint32_t &length) {
        data = word(rt, pC);
        const std::uint32_t references = word(rt, data - 4u);
        ctx.gpr[2] = references;
        if (signed_of(references) >= 0) {
            (void)call_set(rt, ctx, 0x08B88FF8u, {pC});
            data = word(rt, pC);
        }
        length = word(rt, data - 0xCu);
        ctx.gpr[5] = data;
        ctx.gpr[6] = length;
    };
    std::uint32_t data = 0u, length = 0u;
    read_string(data, length);
    const std::uint32_t decided = call_set(rt, ctx, 0x08AC3554u, {first, data, length});
    if (decided != 0u) {
        ctx.gpr[5] = word(rt, pC);  // the delay slot of the beqz
        read_string(data, length);
        ctx.gpr[16] = frame.at(8u);
        ctx.gpr[7] = 0x10u;  // the delay slot of the jal
        (void)call_set(rt, ctx, 0x08A950D0u, {frame.at(8u), data, length, 0x10u});
        if (out != frame.at(8u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    } else {
        ctx.gpr[5] = word(rt, pC);  // the delay slot of the beqz
        ctx.gpr[16] = frame.at(4u);
        (void)call_set(rt, ctx, 0x08A94CC4u, {frame.at(4u), 0x08CF6ED8u});
        if (out != frame.at(4u)) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(4u))});
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {ctx.gpr[16]});
    const std::uint32_t text = word(rt, pC);
    ctx.gpr[4] = text;
    ctx.gpr[2] = 0x08D74FD0u;
    ctx.gpr[16] = text - 0xCu;
    if (text - 0xCu != 0x08D74FD0u) {
        ctx.gpr[4] = text - 4u;
        const std::uint32_t count = call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        ctx.gpr[4] = text - 0xCu;
        if (signed_of(count) <= 0) (void)call_set(rt, ctx, 0x08B8542Cu, {text - 0xCu, frame.at(0u)});
    }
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

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// vector_insert_grow(message, construct, copy, destroy): the reallocating half of two insertions into a vector of 4-byte elements {begin, end, capacity} (func_08C1ABE0, func_08C25730; each row holds the four values of its own function: the argument of the call of func_08B5ADDC, the element construct, the
// range copy and the range destroy). With the entry registers s0 = vector, s5 = position, s2 = value and a0 = end: size = (end - begin) >> 2; size 0x3FFFFFFF calls func_08B5ADDC(message) first; the new size is 1 for an empty vector and size * 2 otherwise, in bytes 4 * that (-4 when the doubling overflowed);
// block = func_08A5BC20(bytes, 4); e = copy(begin, position, block, sp + 2); a non-null e gets construct(e, value); n = copy(position, end, e + 4, sp + 1); destroy(begin, end, sp); a non-null begin is freed with func_08A5BC54(begin, ((capacity - begin) >> 2) << 2, 4); the vector becomes {block, n, block + bytes}; v0 = block + bytes.
inline void vector_insert_grow(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, GuestFrame &frame, std::uint32_t message, std::uint32_t construct, std::uint32_t copy, std::uint32_t destroy) {
    const std::uint32_t vector = ctx.gpr[16], position = ctx.gpr[21], value = ctx.gpr[18], end = ctx.gpr[4];
    std::uint32_t begin = word(rt, vector);
    ctx.gpr[2] = begin;
    ctx.gpr[3] = 0x3FFFFFFFu;
    const std::uint32_t size = static_cast<std::uint32_t>(signed_of(end - begin) >> 2);
    ctx.gpr[2] = size;
    ctx.gpr[4] = high_half(message);  // the delay slot of the bne
    if (size == 0x3FFFFFFFu) (void)call_set(rt, ctx, 0x08B5ADDCu, {message});
    std::uint32_t doubled = 1u;
    ctx.gpr[3] = 1u;  // the delay slot of the beqz
    std::uint32_t bytes = 0u;
    if (size == 0u) {
        bytes = doubled << 2;
    } else {
        doubled = size << 1;
        ctx.gpr[3] = doubled;
        ctx.gpr[2] = doubled < size ? 1u : 0u;
        bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2;
    }
    ctx.gpr[20] = bytes;
    const std::uint32_t block = call_set(rt, ctx, 0x08A5BC20u, {bytes, 4u});
    ctx.gpr[19] = block;  // the delay slot of the next jal
    const std::uint32_t first = call_set(rt, ctx, copy, {word(rt, vector), position, block, frame.at(2u)});
    ctx.gpr[17] = first;  // the delay slot of the beqz
    if (first != 0u) (void)call_set(rt, ctx, construct, {first, value});
    const std::uint32_t last = call_set(rt, ctx, copy, {position, word(rt, vector + 4u), first + 4u, frame.at(1u)});
    ctx.gpr[17] = last;  // the delay slot of the next jal
    (void)call_set(rt, ctx, destroy, {word(rt, vector), word(rt, vector + 4u), frame.at(0u)});
    begin = word(rt, vector);
    const std::uint32_t capacity = word(rt, vector + 8u);
    ctx.gpr[4] = begin;
    ctx.gpr[2] = static_cast<std::uint32_t>(signed_of(capacity - begin) >> 2);
    if (begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {begin, static_cast<std::uint32_t>(signed_of(capacity - begin) >> 2) << 2, 4u});
    ctx.gpr[2] = block + bytes;
    put(rt, vector + 8u, block + bytes);
    put(rt, vector + 4u, last);
    put(rt, vector, block);
}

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

// func_08A235F8(out, a1, count, args): sp[0x10..0x20] = 0 (five words); t = func_08ABC2B8(D_08CAAAC0) (0 returns 0); func_08ABC608(t, sp + 0x10) (0 returns 0). count > 0: o = args[0] (null: func_08A5BB7C(D_08CAAA48) first) with its virtual slot 0xC called with (sp + 0xC, o); r = func_08B20A54(D_08CF64CC, sp[0xC], -1); a non-negative r is stored at sp[0x10] and
// func_08ABBE30(t, sp + 0x10) runs; the string data sp[0xC] is released (func_08B60804(data - 4, -1), func_08B8542C(data - 0xC, sp + 1) when that is not positive; nothing for the shared empty cell D_08D74FD0 + 0xC); the function ends. count <= 0: n = func_08B20968(D_08CF64CC), func_08B85EB8(sp + 4, n, sp + 2), func_08A6D2D4(sp + 8, sp + 4),
// the holder sp + 8 is copied to `out` with func_08A5BAD8(out, sp[8]) unless it is `out`, func_08A5B9EC(sp + 8), and the data sp[4] is released (flag sp). v0 is the last call's.
// Registered in batch 103: sceSasSetEffectType (0x08C7B040) became recordable, and the cases that reach it (6 in the fast gate, count <= 0) compare equal; the count > 0 arm (the script-object call, the string release after func_08B20A54) never ran in a compared case and is read from the asm only.
void func_08A235F8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t out = ctx.gpr[4], count = ctx.gpr[6], args = ctx.gpr[7];
    GuestFrame frame(ctx, 0x50u);
    SavedRegs saved(ctx);
    const std::uint32_t p0 = frame.at(0u), p4 = frame.at(4u), p8 = frame.at(8u), pC = frame.at(0xCu), p10 = frame.at(0x10u);
    ctx.gpr[20] = out;
    ctx.gpr[4] = 0x08CAAAC0u;
    ctx.gpr[18] = args;
    ctx.gpr[16] = count;
    for (unsigned offset = 0x10u; offset <= 0x1Cu; offset += 4u) put(rt, frame.at(offset), 0u);
    put(rt, frame.at(0x20u), 0u);  // the delay slot of the jal
    const std::uint32_t table = call_set(rt, ctx, 0x08ABC2B8u, {0x08CAAAC0u});
    ctx.gpr[17] = table;
    if (table == 0u) return;
    ctx.gpr[19] = p10;
    const std::uint32_t found = call_set(rt, ctx, 0x08ABC608u, {table, p10});
    if (found == 0u) return;
    if (signed_of(count) > 0) {
        ctx.gpr[16] = word(rt, args);
        std::uint32_t object = ctx.gpr[16];
        if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CAAA48u});
        const std::uint32_t vtable = word(rt, object);
        const std::uint32_t slot = word(rt, vtable + 0xCu);
        ctx.gpr[3] = slot;
        ctx.gpr[2] = vtable;
        ctx.gpr[4] = pC;  // the delay slot of the jalr
        (void)call_set(rt, ctx, slot, {pC, object});
        const std::uint32_t value = call_set(rt, ctx, 0x08B20A54u, {0x08CF64CCu, word(rt, pC), 0xFFFFFFFFu});
        ctx.gpr[4] = table;  // the delay slot of the bltz
        if (signed_of(value) >= 0) {
            put(rt, p10, value);  // the delay slot of the jal
            (void)call_set(rt, ctx, 0x08ABBE30u, {table, p10});
        }
        const std::uint32_t data = word(rt, pC);
        ctx.gpr[4] = data;
        ctx.gpr[2] = 0x08D74FD0u;
        ctx.gpr[16] = data - 0xCu;
        if (data - 0xCu == 0x08D74FD0u) return;
        const std::uint32_t references = call_set(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (signed_of(references) > 0) return;
        ctx.gpr[4] = data - 0xCu;
        (void)call_set(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(1u)});
        return;
    }
    ctx.gpr[5] = word(rt, p10);  // the delay slot of the blez
    ctx.gpr[4] = 0x08CF64CCu;
    const std::uint32_t name = call_set(rt, ctx, 0x08B20968u, {0x08CF64CCu});
    ctx.gpr[16] = p4;
    ctx.gpr[17] = p8;
    (void)call_set(rt, ctx, 0x08B85EB8u, {p4, name, frame.at(2u)});
    (void)call_set(rt, ctx, 0x08A6D2D4u, {p8, p4});
    ctx.gpr[5] = word(rt, p8);  // the delay slot of the beq
    if (out != p8) (void)call_set(rt, ctx, 0x08A5BAD8u, {out, word(rt, p8)});
    (void)call_set(rt, ctx, 0x08A5B9ECu, {p8});
    ctx.gpr[2] = 0x08D74FD0u;  // lui/addiu before the empty-string test
    release_cell(rt, ctx, word(rt, p4), p0, 16u);
}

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
HOT91(0x089CB164u, func_089CB164, Word);
HOT91(0x08AD6AB8u, func_08AD6AB8, Word);
HOT91(0x089BDD18u, func_089BDD18, Word);
HOT91(0x08A46DCCu, func_08A46DCC, Word);
HOT91(0x08991490u, func_08991490, Word);
HOT91(0x08A206E8u, func_08A206E8, Word);
HOT91(0x08B8AD88u, func_08B8AD88, Word);
HOT91(0x08BFBB38u, func_08BFBB38, Word);
HOT91(0x08A235F8u, func_08A235F8, Word);  // re-registered in batch 103: the import that blocked it became recordable (FINDINGS "Batch 103")
// Not registered (all 10 cases stop on 'kernel isolation (sleep would block)', compared 0): HOT91(0x08A243FCu, func_08A243FC, Word);
// Not registered (all 12 cases stop on the import stub sceIoRead (not comparable), compared 0): HOT91(0x089CA118u, func_089CA118, Word);
// Not registered (calls 0 on all five routes of the fast gate although the batch-89 probe counted 12 hits: the original is only called from code the dispatcher does not see, so nothing is compared): HOT91(0x08B666E8u, func_08B666E8, DoubleWord);
