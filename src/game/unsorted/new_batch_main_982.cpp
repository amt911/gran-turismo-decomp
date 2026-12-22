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

// 0x0886D3AC (a0 = writer, a1 = key, a2 = value): 0x08B93AB0(tree at word(a0+4)+0x1C4, &key) gives a candidate; it is
// used as a hint for the insertion (0x08B9432C(&pair+0x10, &pair+4), 0x08B94ED0(tree, candidate, &pair+0x10)) when it
// is the container's end marker at +0x1C8 or the key sorts below its +0x10; the two temporaries whose -0xC is not the
// shared empty cell 0x08D75298 go through 0x08B60804(-4, -1) and, when it is not positive, 0x08B93554(-0xC, flag).
// 0x08B35F60(value) then 0x08B945C4(element+0x14, value, count) run on the element; a non-zero key returns that
// result, otherwise 0x08930170 / 0x08930EBC convert the value and the failure code picks a message: 0x08C9F764 with
// 0x08C8913C when both codes are negative, 0x08C9F764 with 0x0892C880's answer otherwise, and the buffer 0x089311EC
// fills gets 0x08C9F774. Builder's word at +0xC and second word at +4.
void func_0886D3AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x150u);
    SavedRegs saved(ctx);
    const u32 writer = ctx.gpr[4];        // s5
    const u32 key = ctx.gpr[5];
    const u32 value = ctx.gpr[6];         // s2
    const u32 base = word(rt, writer + 4u);      // s0
    put(rt, frame.at(0x120u), key);
    const u32 tree = base + 0x1C4u;               // s3
    const u32 candidate = call(rt, ctx, 0x08B93AB0u, {tree, frame.at(0x120u)});   // s1
    u32 element = candidate;                      // s0
    const bool insert = base + 0x1C8u == candidate ||
                        static_cast<s32>(key) < static_cast<s32>(word(rt, candidate + 0x10u));
    if (insert) {
        const u32 empty = 0x08D75298u;            // s4, the shared empty cell
        put(rt, frame.at(0x4u), empty + 0xCu);
        put(rt, frame.at(0x10u), key);
        call(rt, ctx, 0x08B9432Cu, {frame.at(0x14u), frame.at(0x4u)});
        const u32 inserted = call(rt, ctx, 0x08B94ED0u, {tree, candidate, frame.at(0x10u)});
        element = inserted;
        const u32 first_cell = word(rt, frame.at(0x14u));
        if (first_cell - 0xCu != empty) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {first_cell - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B93554u, {first_cell - 0xCu, frame.at(1u)});
        }
        const u32 second_cell = word(rt, frame.at(0x4u));
        if (second_cell - 0xCu != empty) {
            if (signed_of(call(rt, ctx, 0x08B60804u, {second_cell - 4u, 0xFFFFFFFFu})) <= 0)
                call(rt, ctx, 0x08B93554u, {second_cell - 0xCu, frame.at(0u)});
        }
    }
    const u32 count = call(rt, ctx, 0x08B35F60u, {value});
    const u32 result = call(rt, ctx, 0x08B945C4u, {element + 0x14u, value, count});
    if (word(rt, frame.at(0x120u)) != 0u) {
        ctx.gpr[3] = word(rt, frame.at(0x120u));   // v1 = the key word, as the `lw` before the test leaves it
        ctx.gpr[2] = result;
        return;
    }
    const u32 made = call(rt, ctx, 0x08930170u, {value});
    const u32 made_high = ctx.gpr[3];     // v1: the second word of 0x08930170's answer, kept in s3
    call(rt, ctx, 0x08930EBCu, {made, made_high, frame.at(8u), frame.at(0xCu)});
    if (signed_of(word(rt, frame.at(0xCu))) < 0) {
        const u32 second_code = word(rt, frame.at(8u));   // the `bltzl` delay slot
        if (signed_of(second_code) < 0) {
            call(rt, ctx, 0x0886C44Cu, {writer, 0x08C9F764u, 0x08C8913Cu});
        } else {
            const u32 answer = call(rt, ctx, 0x0892C880u, {second_code});
            call(rt, ctx, 0x0886C44Cu, {writer, 0x08C9F764u, answer});
        }
    } else {
        const u32 answer = call(rt, ctx, 0x0892C8B8u, {word(rt, frame.at(0xCu))});
        call(rt, ctx, 0x0886C44Cu, {writer, 0x08C9F764u, answer});
    }
    call(rt, ctx, 0x089311ECu, {made, made_high, frame.at(0x18u), 0x100u});
    ctx.gpr[2] = call(rt, ctx, 0x0886C44Cu, {writer, 0x08C9F774u, frame.at(0x18u)});
}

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
NEW982(0x0886D3ACu, func_0886D3AC, Word);
