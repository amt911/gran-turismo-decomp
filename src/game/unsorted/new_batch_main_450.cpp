// New batch, main session 450: eight functions whose earlier drafts mismatched the original, rewritten from
// `tools.disasm` (fresh reads, no emitter). Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// The four differences the gate reported, and what the asm says instead:
//  - 0x08C3D12C faulted at 0x00000004: its in-place path copied from the caller's s1 and re-read the end word at
//    `end + 4`; the original memmoves `(((end - 4) - position) & ~3)` bytes from `position` to `end - that` and only
//    advances the container's end (the `lw a3, 4(a0)` reload reads the container, a0, which the `beql` delay slot left
//    alone when end is not zero).
//  - 0x08890554 faulted at 0x8082A910: the three table loops compare their counts with `slt` (signed), so a count whose
//    swapped word has the top bit set is skipped by the original and was run by an unsigned loop.
//  - 0x088800F4 returned 0x089B8884 where the original returned 0x414E494D: the closing 0x08AC26DC writes no v0, so the
//    tag constant the compare chain left in v0 is the result; the body must write each tag constant into v0 as the `lui`
//    / `ori` pairs do, and the "MINA" path leaves the word at sp+0x1C there when its object is null.
//  - 0x088BD6BC returned f0 = 0xFFFFFFFF (never written): a float function, v0 unused, f0 = the pipeline's f22 with
//    the PSP's NaN multiply.
// The other four (0x0892CF9C, 0x0892D1C0, 0x088D57A0, 0x089CA118) were re-read word by word; their bodies match the asm
// and are written here with the callee-saved registers set where the original sets them.
//
// Conventions: a `jal`'s delay slot runs BEFORE the call; a `bnel` / `beql` delay slot only runs when the branch is
// taken and a plain branch's runs on both paths. The argument registers the original sets are passed explicitly, the
// callee-saved registers it keeps values in are set where it sets them (a callee may read them) and restored at the
// end, and v0 (or f0) ends as the asm leaves it on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_450 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;
using u8 = std::uint8_t;
using s8 = std::int8_t;

// A guest call; afterwards v0 / v1 / a1 hold the callee's, as after the original's `jal` (a callee that writes no v0 hands
// the caller's on).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}
GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                       std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call_indirect(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.gpr[5] = result.a1;
    return result.v0;
}

inline s8 signed_byte_at(Runtime &rt, u32 address) { return static_cast<s8>(rt.memory().load8(address)); }
inline u16 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put_half(Runtime &rt, u32 address, u16 value) { rt.memory().store16(address, value); }
inline void put_byte(Runtime &rt, u32 address, u8 value) { rt.memory().store8(address, value); }
inline float float_bits(u32 bits) { return std::bit_cast<float>(bits); }

// 0x088800F4's four decoder tags, as its `lui` / `ori` pairs build them. 0x534C4F44 is assembled by two `ori`s with a
// `lui` of the other tag in between, so it is a named constant instead of a literal of the body.
constexpr u32 kTagMVar = 0x4D564152u;
constexpr u32 kTagMina = 0x414E494Du;
constexpr u32 kTagSlod = 0x534C4F44u;
constexpr u32 kTagTwlm = 0x54574C4Du;
// `ins v0, 1, 5, 3`: bits 5..7 of the word at sp+0x1C become 1.
constexpr u32 kInsertMask = ~(0x7u << 5);
constexpr u32 kInsertValue = 1u << 5;

// The module format's big-endian words: Allegrex `wsbw` swaps the four bytes.
inline u32 swapped(u32 value) {
    return (value >> 24) | ((value >> 8) & 0xFF00u) | ((value << 8) & 0xFF0000u) | (value << 24);
}

// s0-s7 and fp are callee-saved: the body sets them where the original does (a callee may read them) and the caller's
// values come back at the end.
class SavedRegisters {
public:
    explicit SavedRegisters(AllegrexContext &ctx) : ctx_(ctx), fp_(ctx.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved_[i] = ctx.gpr[16u + i];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx_.gpr[16u + i] = saved_[i];
        ctx_.gpr[30] = fp_;
    }
    SavedRegisters(const SavedRegisters &) = delete;
    SavedRegisters &operator=(const SavedRegisters &) = delete;

private:
    AllegrexContext &ctx_;
    u32 fp_;
    u32 saved_[8];
};

// The counted block a `word + 8` record carries: the block at `pointer` (its base is pointer - 0xC) is skipped when it is
// the shared empty block 0x08D74FD0, or when 0x08B60804(pointer - 4, -1) answers a positive count; otherwise
// 0x08B8542C(pointer - 0xC, marker) frees it.
void release_counted(Runtime &rt, AllegrexContext &ctx, u32 pointer, u32 marker) {
    if (pointer - 0xCu == 0x08D74FD0u) return;
    if (static_cast<s32>(call(rt, ctx, 0x08B60804u, {pointer - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {pointer - 0xCu, marker});
}

// `mult` + the 0x51EB851F magic: the signed 32-bit product the source halfwords make, divided by 100 and truncated toward
// zero (`sra 31` correction).
u32 hundredth_of(u16 value, u16 factor) {
    const s32 product = std::bit_cast<s32>(static_cast<u32>(value) * static_cast<u32>(factor));
    return static_cast<u32>(product / 100);
}

// ---- 0x0892CF9C / 0x0892D1C0 ----
// a1 = the running sums, a2 = the section: every byte 0xC0..0xCF is raised by a fresh load of the section's byte
// `first_byte`, the byte +0xBD by its byte `second_byte`, and the u16 limits at +0x10A / +0x10C become the low halves of
// (their value times the section's halfword) / 100. v0 = the first quotient (the asm leaves it there; the second one goes
// to t3 and is only stored).
void raise_levels(Runtime &rt, AllegrexContext &ctx, u32 first_byte, u32 second_byte, u32 first_half, u32 second_half) {
    const u32 sums = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    for (u32 offset = 0xC0u; offset < 0xD0u; ++offset) {
        const u32 current = rt.memory().load8(sums + offset);
        const u32 delta = rt.memory().load8(source + first_byte);
        rt.memory().store8(sums + offset, static_cast<u8>(current + delta));
    }
    const u32 flags = rt.memory().load8(sums + 0xBDu);
    rt.memory().store8(sums + 0xBDu, static_cast<u8>(flags + rt.memory().load8(source + second_byte)));
    const u32 first = hundredth_of(half_at(rt, sums + 0x10Au), half_at(rt, source + first_half));
    const u32 second = hundredth_of(half_at(rt, sums + 0x10Cu), half_at(rt, source + second_half));
    put_half(rt, sums + 0x10Au, static_cast<u16>(first));
    put_half(rt, sums + 0x10Cu, static_cast<u16>(second));
    ctx.gpr[2] = first;
}

// ---- 0x08C3D12C ----
// libstdc++ vector<word>::_M_insert_aux with operator new (a0 = begin/end/capacity words at +0/+4/+8, a1 = the insertion
// position, a2 = a pointer to the value).
//   * With the end short of the capacity: the last word moves one slot up (the end's word -4 into the end), the container's
//     end advances, `(((end - 4) - position) & ~3)` bytes are memmoved from `position` to `end - that` and the value is
//     stored at the position. When the end is zero the asm still takes this path, with base = 0 (so the end becomes 4 and
//     the memmove starts at 0 - bytes). v0 = the memmove's answer.
//   * Full: 0x08B5ADDC(0x08CB4918) when the length is already 0x3FFFFFFF, the new word count is twice the old (capped at
//     0x3FFFFFFF when doubling wraps, 0x08B5A9C8 beyond), 0x08B62344 allocates it, the head and the tail are memmoved
//     around the new word, the old block is released (0x08B64654) and begin / end / capacity are updated. When the block is
//     null and the position is the beginning (the slot word is 0) the value is not stored. v0 = the new capacity end.

// ---- 0x088D57A0 ----
// a0 = a pointer to the destination pointer, a1 = the source: 0x60 bytes are copied from the source to the block the
// pointer holds (the asm's lwl/lwr + swl/swr is its unaligned copy, word by word), then 0x20 bytes from source + 0x60 to
// block + 0x60, then the two bytes at source + 0x80; 0x088EF51C(block + 0x82) and 0x088D4800() finish. v0 = the source
// plus 0x088D4800's answer (its length).

// ---- 0x089CA118 ----
// a0 = a destination object, a1 = a key, a2 = a kind, a3 = a holder. 0x089B395C(&first, 0x08CF6ED8) opens the first local;
// a kind of 2 or less takes 0x089C5850(&second, key) and nothing else (a kind below 1 closes both locals), otherwise the
// count is 1 except for kind 2, whose holder word +4 answers it through its vtable slot 0x30; the holder's word +0 (the
// source) is assigned through its slot 0xC into a third local, 0x089C9F24(second, &first, &third, count) runs, the
// assigned block is released (0x08B60804 / 0x08B8542C unless it is the shared empty block), the destination is released
// against the first local unless it is that local, and both locals are closed. v0 = the last close's answer.

// ---- 0x08890554 ----
// a0 = the address of the module header word: undoes the load relocation. The byte-swapped link address at the header's
// +4 is the amount to subtract (0, and v0 = 0, when it is clean); the field is cleared and every pointer field of the
// three section tables and of the header gets it added to its unswapped value and is swapped back. Table one: swapped
// count at +0xF0, records of 0x10 bytes at the swapped base +0xF4, the pointer at +8 of each. Table two: count +0xE8,
// records of 0x20 at +0xEC, pointer +8. Table three: count +0xD8, records of 0x20 at +0xDC — the entry table at +0x14
// holds 0x10-byte records whose +0 and +4 are pointers, and the record's own +4 / +8 / +0xC / +0x14 follow. Then the three
// table bases and the header's +0xA0 / +0xA4 / +0xAC / +0xB4 / +0xBC / +0xCC. The `slt` counts are signed: a swapped count
// whose top bit is set runs no iteration. v0 = 1 (relocated) or 0.
void unswap_subtract(Runtime &rt, u32 address, u32 delta) {
    put(rt, address, swapped(swapped(word(rt, address)) + delta));
}

// ---- 0x088800F4 ----
// a0 = the object (its word +0x74 is the state block), a1 / a2 = the two arguments. Two guarded setup calls first
// (0x08870A38(state + 0x3C), 0x08884788(state + 0x28, a1, a2)) — a non-zero answer is returned and ends it. Otherwise
// 0x08AC26D4(&cursor, 0) opens the cursor, 0x0886A9A0(object, 5) and 0x08BA4A78 answer an object (0x08AC2690(a2) is the tag)
// and the tag picks the decoder: "MVAR" (0x4D564152), "MINA" (0x414E494D), "SLOD" (0x534C4F44) or "TWLM" (0x54574C4D).
// Anything else only closes the cursor. The closing 0x08AC26DC writes no v0, so the tag constant left in v0 is the answer
// (and in the "MINA" case the cursor's word +8, loaded before its object is tested).

// ---- 0x088BD6BC ----
// a0 = an object (the signed byte +0x12 is an index, the floats +0x18 and +0x20 a lerp range), a1 = a record whose float
// +0x2C is read, a2 = a holder (its word +4 answers a signed byte +0x578, its word +0 the object 0x0894268C reads), a3 = a
// record whose float +0x1AC is the fade, t0 = a third argument handed on.
// 0x0894268C(object, 0, index) and 0x0894268C(object, 2, index) answer two arrays indexed by the byte: the pipeline is
// ((1 - f) * (table2[8 + 4i] * table2[0]) + f * f * (table1[8 + 4i] * table1[0])) * object+0x1350, scaled by 0.9 when the
// holder's related object has a non-zero byte +0x578 or the object's +0x13E2 is set (the record's +0x2C is then
// (f + 0.5) * 0.5). A f of +0x18 outside [0, 1) bends the angle (0x08B498AC twice, 9.8 radians), a positive +0x1AC fades
// through 0x08B49D7C and 0x088BB4B8. f0 = the result (v0 is not compared: the last call's).

} // namespace
} // namespace new_batch_main_450
} // namespace gt::game

#define MAIN450(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_450::name, gt::ReturnKind::kind)
