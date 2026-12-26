// Main-session batch 982, draft only (the gate is run by Claude, not here): structured C written by hand from
// `tools.disasm`, no name has evidence so the recompiler's func_XXXXXXXX names stay.
// Every exit path leaves v0 as the asm does; a `jal` / `jalr` delay slot runs BEFORE the call, a `bnel` / `beql`
// / `bltzl` delay slot only when the branch is taken, and a plain branch's delay slot on both paths.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_982 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 are the callee's, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
// A `jalr` through a pointer held in another register: v0 already holds `v0` when the callee starts.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 v0, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = v0;
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }
u32 unsigned_half(Runtime &rt, u32 a) { return rt.memory().load16(a); }
void put8(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }
void put16(Runtime &rt, u32 a, u32 v) { rt.memory().store16(a, static_cast<std::uint16_t>(v)); }
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }
s32 signed_of(u32 value) { return static_cast<s32>(value); }
// `mult` + `mflo`: the low 32 bits of the product.
u32 mult_low(s32 a, s32 b) { return static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)); }
// The callee-saved registers the original saves in its prologue and restores before it returns.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegs(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegs() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// 0x088E4EF8 (a0 = manager, a1 = argument, a2 = optional record): 0x088D5DF8(a1) first, then the object behind the
// manager's +0xA8 runs three setup calls with the record's +0x84 / +0x80 / +0x7C; four checks follow, each of which
// returns 0 when it answers zero (0x08B089F8, then the two records at +0 and +4 released with 0x088ED3F4, then the
// vtable slot 0x24 of each of them with 0x088D4808's answer as both arguments, then slot 0x28 with 1 and with 0).
// The path that passes all of them stamps 1 at +0x530 of both records, calls 0x08B08D84(handle, 1) and
// 0x08B089DC(handle) and returns 1.

// 0x08B01D1C (a0 = container, a1 = where the element goes, a2..a3 + t0..t3 + the four stack words at caller sp+0/4/8/C
// describe it): word(a1) is the element when it is already there; otherwise 0x08B01804(a0, a3, t3) looks it up (its
// odd flag word runs 0x08B01154(element, a0)) and, when that fails, 0x08B01934 does (the element's index half at +0xEC
// of the base table entry a3 is stamped on the new element's +6 and the entry's half is restamped from the element).
// 0x08B011F0(element, a0, a2, t0, t1, sp+0x40, sp+0x44, t3) then builds it; 0 when that fails, 0x08B01B2C(a0, a2, t0,
// t1, sp+0x40, sp+0x44) takes its place (the half at +0x52 from the element's +4 and its +4 from the element's +8, the
// scaled 0x3CF3CF3D index). Both paths flag the byte at +0x51 and copy three three-word groups onto it, then return it.

// 0x08AC3DDC (a0 = object, a1 = a name): 0x08B344E0(object+0x18C), then the name copied twice (0x80 bytes) to +0x1B6
// and +0x236 with +0x235 cleared; when 0x08B35F60(name) - 1 is below 0x7E and the byte at the name's last position is
// not '/', 0x08B7B9AC(object+0x236, 0x08CB4704) runs. +0x1B5 = 1 and +0x2B5 = 0. 0x08B2DE00 selects the record source:
// answer 0 fills frame +0xC0 with 0x08B0EC60(+0x1B6), otherwise frame +0x80 gets 5 after 0x08B0CE58; 0x30 bytes plus
// the three words at +0x30/+0x34/+0x38 are copied to frame +0, the whole 0x3C bytes again to frame +0x40, and the byte
// at +0x1B4 is 1 when that record starts with 0 and 3. v0 = the byte after 0x08B3457C(object+0x18C).

// 0x08B2FC48 (a0 = object, a1 = records of 0x98 bytes, a2 = record count, a3 / t0 = byte flags): with the object's
// word +0xC non-negative, 0x08C7AEA0(+0xC, frame+0, frame+0x84) must not fail (0xC0 is put in frame+0) and the count
// must not be 0. While the list at frame+0x84 is not empty and fewer than a2 records are made: 0x08B36018 zeroes the
// record, the node's word +4 and bytes +8/+9 are stamped on its +0, +4 and +5, and its two words are looked up among
// the object's 16 entries of 0x98 bytes at +0x928 (a match takes the word at +0x930 into the record's +8). With t0 set
// and no match the node is skipped; otherwise 0x08B36170(node+4, object+0xA0, 6) sets the byte at +0x90 when it is 0,
// and with a3 set the object's 0x80 bytes at +0x1C (or the name 0x08C7AF00 answers for node+4) are copied over the
// record's +0x10. v0 = the count, or -1 when the listing fails, the count is 0, or the count is reached.

} // namespace
} // namespace new_batch_main_982
} // namespace gt::game

#define NEW982(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_982::name, gt::ReturnKind::kind)
