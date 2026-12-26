// ---- from main-session batch 205 (draft 2adb2f975af401020d34fd47bbbb1479549efb1c) ----
// New batch, main session 205: functions the recompiler emitted that no file had decompiled (08C54E74, 08C5F1C8,
// 08B4235C) or that only had a register-level body somewhere else (08C52070 in hot_batch_336, 0899FAB0 / 08B144F0
// as the drafts of main session 22), written by hand as structured C from `tools.disasm`. Draft only: the
// differential gate (fast, sabotage, synthetic) is run by the verifier, not here.
//
// Conventions, as in new_batch_main_22: every call writes the argument registers the original sets before the `jal`
// (a0-a3, t0-t3, f12-f15); the ones it leaves alone keep the caller's value, so a value the asm leaves in a register
// (or a callee then leaves there) is read from `ctx.gpr[]`. The delay slot of a `jal` runs BEFORE the call; a
// `bnel` / `beql` / `bc1fl` delay slot only runs when the branch is taken; a plain branch's delay slot runs on both
// paths. `v0` (and `v1` where a caller reads it) is left as the original leaves it on every exit path. The dead stack
// is not reproduced; the frames callees read or write are (`GuestFrame`, size = the original's `addiu sp, sp, -N`).
//
// Not drafted, because a draft would have to guess at their internals rather than read them off the asm:
// - 0x08AA553C: path joining over two 0x400-byte stack buffers rewritten in place by nine byte loops whose
//   `movn`/`movz` restore paths decide what stays in the output; one transposed store would only show up in the gate,
//   and the '/'/'.' handling needs the callers' string semantics first.
// - 0x08B6E52C: 64-bit sign/exponent surgery (`ext`, `ins`, `negu`, the table of ±176 at 0x08C966A0) feeding two
//   bit-twiddling helpers; the return is the (v0, v1) pair of a double, so DoubleWord, and the helper semantics
//   (0x08B71328 / 0x08B712B0) would have to be established first.
// - 0x08B8B9E8: merge-sort internals over 0x18-byte temporary objects whose fields are only ever seen through
//   0x08B8A654 / 0x08B8AD88 / 0x08B8B7B4, with the counts derived by `mult` with 0xAAAAAAAB (a division by 0x18).
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_205 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The argument registers set as the original sets them: a0-a3, t0-t3 in order.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments);
}
// `lw v1, 0(object); lw v0, off(v1); jalr v0`: the callee address goes in v0 and the vtable stays in v1 (the shape a
// virtual that never writes v0 answers its own address out of).
inline GuestResult call_virtual_full(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                                     std::initializer_list<u32> arguments) {
    const u32 table = word(rt, object);
    const u32 function = word(rt, table + offset);
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {});
}
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset,
                        std::initializer_list<u32> arguments) {
    return call_virtual_full(rt, ctx, object, offset, arguments).v0;
}
// The same two loads with the vtable in v1 handed in (a cold path that continues with a register a helper left).
inline u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 table, u32 function,
                     std::initializer_list<u32> arguments) {
    ctx.gpr[3] = table;
    ctx.gpr[2] = function;
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, function, arguments, {}).v0;
}

inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put16(Runtime &rt, u32 address, u32 value) {
    rt.memory().store16(address, static_cast<std::uint16_t>(value));
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) {
    rt.memory().store8(address, static_cast<std::uint8_t>(value));
}
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
// `trunc.w.s`, exactly as the recompiled original converts (saturating, NaN -> INT_MAX).
inline u32 trunc_word(AllegrexContext &ctx, float value) { return ctx.fpu_float_to_word_ct<1u>(value); }

// ---- functions ----

// 0x08B144F0 (a0 = the object, a1 = an argument handed on to 0x08B136A8): checks the 0x40-byte block its virtual at
// vtable + 0x24 identifies. That virtual's two words seed 0x08B136A8 (which fills sp + 8); the name from 0x08B1262C is
// looked up by 0x08B23A70 and 0x08C7A848 returns a status and a length; 0x08B33F44 then reads the block into a 64-byte
// aligned frame buffer. The block's 0x40 bytes are folded with 0xCC, 0x08B13DC8 runs, and a CRC-32 with the table at
// 0x08CD7EC8 must come out zero; the first 16 bytes must equal 0x08B136A8's output, the next 16 its second half, the
// two words at + 0x20 / + 0x24 must match sp + 0x28 / sp + 0x2C, and the virtual's two words must equal the block's
// + 0x28 / + 0x2C. Returns 1 when every check holds, 0 otherwise (v0 = a0 = the answer).

// 0x08C52070 (a0 = this list's sentinel node, a1 = the other list's sentinel): list copy-assignment. While both lists
// still have nodes it copies each source value over the matching destination one (a value is the byte at +8, the words
// at +0xC / +0x10 and a string: its buffer at +0x14 and its length at +0x18; the assignment frees the old buffer with
// 0x08B61FC0, then 0x08B6461C allocates the new one when the length is positive). When the source ends first the
// remaining destination nodes are erased one at a time with 0x08C5201C; when the destination ends first every
// remaining source value goes into a fresh 0x1C-byte node from 0x08B35DA0, linked by 0x08B5C078 at the end. The
// assignment is skipped where destination and source hold the same value address (0xC520B4 vs 0xC5215C).
// v0 = a0 (return *this).

// 0x08C54E74 (a0 = this, a1 = the source): copy-assigns a container that keeps up to 8 8-byte entries inline at
// + 0x24 (more go into a buffer 0x08B6461C allocates for count<<3 bytes and zero-fills) through the data pointer at
// + 0x68 and the count at + 0x64, with the reference-counted holder at + 0x18 (0x08B6085C) and the two-step
// 0x08B6534C / 0x08B653DC reset around the old buffer (released with 0x08B61FC0 unless it is the inline one). The
// entries are copied, the words at + 4 / + 8 / + 0xC / + 0x70 follow, the lazy flag at + 0x75 on both sides is set
// through 0x08C5477C with 0x20, the byte at + 0x74 of the source is copied over, and the 0x6C sub-object is assigned
// through a frame temporary (0x08B5C450 / 0x08B5D1E0 / 0x08B5D34C) before 0x08C548C4, 0x08B6534C with 2, the word at
// + 0x10 and 0x08C54CFC with the word at + 0x14 finish. v0 = this.

// 0x0895A0D8 (a0 = the object, a1 = the record to fill, a2 = a word stored at its + 0): reads the object's state at
// + 8 and the animation at 0x08959180, and fills the record: the word from a2, a flag byte at + 4 (bits from the
// state's + 0x5F8 / + 0x5F9, the low nibble signed, bit 4 from 0x08955990), three angle bytes at + 5 / + 6 (the
// floats at + 0x534 / + 0x538 are truncated as half-degrees with 0x3C0EFA35, + 0x520 divided by it), the halfword at
// + 0x30, two float pairs at + 8 / + 0x14 (from + 0x10 and + 0x6CC), the three floats at + 0x10 / + 0x1C from the
// state and the three at + 0x20 from the animation object, then two halves at + 0x2C from the summed pairs of three
// floats 0x08955300 returns, each scaled by 0x3DD0FAC6 and clamped to ±16000. v0 = the last halfword written.
void func_0895A0D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 initial = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 state = word(rt, object + 8u);
    put(rt, out, initial);
    const u32 animation = call_set(rt, ctx, 0x08959180u, {word(rt, object), byte_u(rt, state)});
    put8(rt, out + 4u, 0u);
    put8(rt, out + 7u, byte_u(rt, animation + 0x76u));
    const u32 raw = byte_u(rt, state + 0x5F8u);
    put8(rt, out + 4u, static_cast<s32>(raw) < 0x10 ? sext8(raw) : 0xFu);
    const u32 extra = call_set(rt, ctx, 0x08955990u, {object});
    u32 flags = byte_u(rt, out + 4u);
    if (extra != 0u) {
        flags |= 0x10u;
        put8(rt, out + 4u, flags);
    }
    flags = (byte_u(rt, state + 0x5F9u) << 5) | flags;
    put8(rt, out + 4u, flags);
    put16(rt, out + 0x30u, half_u(rt, state + 0x58Eu));
    const float fifteen = 15.0f;
    const float half_degrees = std::bit_cast<float>(0x3C0EFA35u);  // one half-degree in radians
    const u32 first_angle = trunc_word(ctx, psp_mul(float_at(rt, state + 0x534u), fifteen));
    const u32 second_angle = trunc_word(ctx, psp_mul(float_at(rt, state + 0x538u), fifteen));
    put8(rt, out + 5u, (first_angle << 4) | second_angle);
    const float divided = float_at(rt, state + 0x520u) / half_degrees;
    put8(rt, out + 6u, trunc_word(ctx, divided));
    for (u32 i = 0; i != 2u; ++i) {
        put_float(rt, out + 8u + i * 4u, float_at(rt, state + 0x10u + i * 4u));
        put_float(rt, out + 0x14u + i * 4u, float_at(rt, state + 0x6CCu + i * 4u));
    }
    put_float(rt, out + 0x10u, float_at(rt, state + 0x704u));
    put_float(rt, out + 0x1Cu, float_at(rt, state + 0x6F8u));
    put_float(rt, out + 0x20u, float_at(rt, animation + 0x7Cu));
    put_float(rt, out + 0x24u, float_at(rt, animation + 0x80u));
    put_float(rt, out + 0x28u, float_at(rt, animation + 0x84u));
    put(rt, sp, 0u);
    put(rt, sp + 4u, 0u);
    for (u32 i = 0; i != 4u; ++i) {
        const u32 values = call_set(rt, ctx, 0x08955300u, {object, i});
        const float sum = float_at(rt, values + 0x88u) + float_at(rt, values + 0x8Cu);
        const u32 slot = sp + (static_cast<u32>(static_cast<s32>(i) >> 1) * 4u);
        put_float(rt, slot, float_at(rt, slot) + sum);
    }
    const float scale = std::bit_cast<float>(0x3DD0FAC6u);
    for (u32 i = 0; i != 2u; ++i) {
        const float scaled = psp_mul(float_at(rt, sp + i * 4u), scale);
        u32 value = 0u;
        if (16000.0f < scaled) {
            value = 0x3E80u;
        } else if (scaled < -16000.0f) {
            value = static_cast<u32>(-0x3E80);
        } else {
            value = trunc_word(ctx, scaled);
        }
        put16(rt, out + 0x2Cu + i * 2u, value);
        ctx.gpr[2] = value;
    }
}

// 0x08B4235C (a0 = the object, a1 = a 0x18-byte setup block): starts the object's job. Already started (byte + 0xAD
// set) answers 0 at once; otherwise it locks + 0x12C, runs 0x08B084A8 / 0x08B3FF98, stores the block's halfword + 2
// (0x20 when zero) at + 0x934, releases the old + 0xB0 through its first virtual and 0x08B2CE7C, runs
// 0x08B404C8, stores the address of the block at + 0xCE0 at + 0xC8, sets the buffer at + 0xCC from that block (0x20000) with 0x08B2C8A0, takes
// the two 0x10-byte records 0x08B2CB18 finds for 0x648 / 0x4950 (0x08B3E900 / 0x08B47588 initialise them) and asks
// the second one through its virtuals + 8 (with + 0xCC), + 0x28 / + 0x30 (the block's bytes + 0x10 / + 0x11) and + 0x5C
// (0x4E9D), then 0x08B40080, the halfword + 0xB4 (the block's, or 0x4E20), 0x08B3FA98 and the + 0x40 virtual (the block
// and the frame). A positive answer sets byte + 0xAD, runs 0x08B36018 on + 0x990 and 0x08B3F7CC on + 0xBB8 and
// answers 1; any refusal answers 0 after the object's + 0x14 virtual. Both exits unlock + 0x12C. v0 = 1 or 0.
void func_08B4235C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 setup = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    const u32 sp = frame.at(0u);
    u32 result = 0u;
    if (byte_u(rt, object + 0xADu) == 0u) {
        const u32 lock = object + 0x12Cu;
        call_set(rt, ctx, 0x08B344E0u, {lock});
        call_set(rt, ctx, 0x08B084A8u, {object});
        call_set(rt, ctx, 0x08B3FF98u, {object});
        const u32 limit = half_u(rt, setup + 2u);
        put16(rt, object + 0x934u, limit != 0u ? limit : 0x20u);
        if (word(rt, object + 0xB0u) != 0u) {
            call_virtual(rt, ctx, word(rt, object + 0xB0u), 0u, {word(rt, object + 0xB0u)});
            call_set(rt, ctx, 0x08B2CE7Cu, {object + 0xCCu, word(rt, object + 0xB0u)});
            put(rt, object + 0xB0u, 0u);
        }
        call_set(rt, ctx, 0x08B404C8u, {object});
        put(rt, object + 0xC8u, object + 0xCE0u);
        call_set(rt, ctx, 0x08B2C8A0u, {object + 0xCCu, object + 0xCE0u, 0x20000u});
        const u32 first = call_set(rt, ctx, 0x08B2CB18u, {object + 0xCCu, 0x648u, 0x10u});
        if (first != 0u) call_set(rt, ctx, 0x08B3E900u, {first});
        put(rt, object + 0x930u, first);
        const u32 second = call_set(rt, ctx, 0x08B2CB18u, {object + 0xCCu, 0x4950u, 0x10u});
        if (second != 0u) call_set(rt, ctx, 0x08B47588u, {second});
        put(rt, object + 0xB0u, second);
        bool ready = call_virtual(rt, ctx, second, 8u, {second, object + 0xCCu}) != 0u;
        if (ready) {
            call_virtual(rt, ctx, word(rt, object + 0xB0u), 0x28u, {word(rt, object + 0xB0u), byte_u(rt, setup + 0x10u)});
            call_virtual(rt, ctx, word(rt, object + 0xB0u), 0x30u, {word(rt, object + 0xB0u), byte_u(rt, setup + 0x11u)});
            put(rt, object + 0x98Cu, word(rt, setup + 8u));
            put(rt, object + 0x988u, word(rt, setup + 0x14u));
            call_set(rt, ctx, 0x08B40080u, {object});
            ready = call_virtual(rt, ctx, word(rt, object + 0xB0u), 0x5Cu, {word(rt, object + 0xB0u), 0x4E9Du}) != 0u &&
                    half_u(rt, object + 0xB4u) == 0u;
        }
        if (ready) {
            const u32 timeout = half_u(rt, setup);
            put16(rt, object + 0xB4u, timeout != 0u ? timeout : 0x4E20u);
            call_set(rt, ctx, 0x08B3FA98u, {sp});
            const bool started = call_virtual(
                rt, ctx, word(rt, object + 0xB0u), 0x40u,
                {word(rt, object + 0xB0u), half_u(rt, object + 0xB4u), sp}) != 0u;
            if (started) {
                call_set(rt, ctx, 0x08B36018u, {object + 0x990u, 0u, 0x348u});
                call_set(rt, ctx, 0x08B3F7CCu, {object + 0xBB8u, sp});
                put8(rt, object + 0xADu, 1u);
                result = 1u;
            }
        }
        if (result == 0u) call_virtual(rt, ctx, object, 0x14u, {object});
        call_set(rt, ctx, 0x08B3457Cu, {lock});
    }
    ctx.gpr[2] = result;
}

// 0x08AE8FAC (a0 = the node, f12 = a level): walks the sibling chain at node + 0x1C (only while the next node's + 8
// word is not negative) and, for every node 0x08AE8EAC reports with (flags & 0x11) == 1, ORs (flags & 0x160) into the
// caller's word at + 0xC and pushes two transforms with 0x08AE86F8 / 0x08AE87F8 — the level as f12, or the level
// times the node's halfword at + 0x70 quantised by 1/4096 when its halfword + 0x5E has bit 10 set. It then builds the
// key in the frame through 0x08AD8E24 / 0x08AD8E84 / 0x08AE8874 and runs 0x08AE8A1C when the key or one of the two
// masks at + 0x98 / + 0x9C (shifted by the node's signed byte + 0xB) asks for it, plus 0x08AE8D50 for the key's second
// bit set or the second mask, then clears the node's + 0x5C halfword. A node whose key needs neither goes through
// 0x08AE87C4 first and only then builds it. Every other node is handed to 0x08AE740C.

} // namespace

// v0 is compared for the Word ones, both halves for the pair 0x08C5F1C8 returns.
#define NEW205(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_205::name, gt::ReturnKind::kind)
NEW205(0x0895A0D8u, func_0895A0D8, Word);
NEW205(0x08B4235Cu, func_08B4235C, Word);

} // namespace new_batch_main_205
} // namespace gt::game

// ---- from main-session batch 206 (draft ab844539790f85f7a56921a7346f379f762478f9) ----
// New batch 206 (main session): functions of 136-139 instructions the gate could not run with useful inputs before.
// Structured C written by hand from `tools.disasm` (Ghidra pseudocode read as an aid only); role words describe
// access shapes, none is a game name. Each body declares its GuestFrame on the signature line so that
// `tools.frame_audit` sees it (it reads the frame from the first line of a body).
// Input shapes for the synthetic generator were written for these addresses in the session's batch report (the format
// and examples are in config/synth_shapes.txt and host/synth_case.cpp).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_206 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The callee's v0 / v1 / f0 become the caller's, as after a `jal` (the next instruction reads them).
inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A `jal` whose arguments are a0-a3, t0-t3 in order: what the callee does not take stays as the caller had it.
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments).v0;
}
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
inline u32 call_virtual_at(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
// The `sra n; mult magic` count of 12-byte elements from a byte distance.
inline u32 elements12(u32 distance) { return static_cast<u32>(signed_of(distance) >> 2) * 0xAAAAAAABu; }

// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr u32 kAssign = 0x08A5BAD8u;
constexpr u32 kDestroy = 0x08A5B9ECu;
// Its refcounted-string empty holder and the release helper next to it.
constexpr u32 kEmptyHolder = 0x08D74FD0u;
constexpr u32 kFreeString = 0x08B8542Cu;
// The library's failed-assert helper; 0x08CB30B8 is its "HObject" text, 0x08CB39CC its "MDeclValue" one.
constexpr u32 kAssert = 0x08A5BB7Cu;
constexpr u32 kObjectText = 0x08CB30B8u;
constexpr u32 kValueText = 0x08CB39CCu;

// --- func_08C32AFC ---
// 0x08C32AFC (a0 = a list owner, a1 = a descriptor, a2 = a handle): the descriptor's count (func_08C319D8 into a
// frame value) drives one of three shapes. With a null handle the frame value is replaced by func_08A98C1C's answer and
// the whole list is stored from it, then for each index a frame temporary (func_08A76AA0) goes through
// func_08C32AD4 and into the handle's virtual slot 0x88 (asserting "HObject" when the handle is null). With a handle,
// its virtual slot 0x78 decides: non-zero walks the indices through slot 0x8C (an element into the temporary), assigns
// it (func_08C32AD4), and when the temporary's first word is clear also inserts it through slot 0x88; zero only assigns
// each index (func_08C32AD4) without touching the handle. Every temporary is destroyed (func_08A5B9EC).

// --- func_08C35A60 ---
// 0x08C35A60 (a0 = a container, a1 = the end of its element range): the libstdc++ insert that walks the 12-byte
// elements from a0 + 0xC to a1 and puts each one in place. Per element the key word (frame +0xC), a copy of the
// element's second member (func_08AAE214) and its byte gate (frame +0x14) are made; against the container's object at
// a0 + 4 (through the rank at +0x14 of both, and then func_08B35FD8(key, a0->+0)) one of two things happens: the
// elements before the position move up by one (word, member through func_08A5BAD8 unless it is the same member, byte)
// and the copy becomes the container's first element, or a second copy (frame +0) is built and handed to
// func_08C35920(element, copy, container). Each turn destroys the temporary. v0 is the last callee's.
// Its caller 0x08C35C80 divides (a1 - a0) by 12 before calling it, which is where the 12-byte stride and the
// [a0 + 0xC, a1) range come from.

// --- func_08A3E02C ---
// 0x08A3E02C (a0 = the out value): GT names this adhoc native MGpb::getKeyList (config/symbol_addrs.txt, registrar
// 0x383108). A value object from func_08A3D8B0 is unwrapped (its word +0x14, asserting when
// null), destroyed, and its record read: the count is the word at +0xC of the first record word, or, when that word is
// clear, of the block at +4 with the bytes reversed. The out value becomes a container of that many slots
// (func_08A98C1C) and for each slot a two-slot container (func_08A98C1C(_, 2)) is filled: slot 0 a string from the
// record's key (word +0x10, or the reversed word +0x20 of the block), slot 1 the int64 from the record's value (word
// +0x18, or the reversed word +0x28), both through func_08B85EB8 / func_08A6D2D4 / func_08A83160 with the value-object
// assign and destroy of each temporary and the string release (empty holder 0x08D74FD0, free func_08B8542C); then the
// container is assigned into the out value's slot and destroyed. Finally the out value gets the container and it is
// destroyed.

// --- func_08C60DE8 / func_08C61010 ---
// 0x08C60DE8 and 0x08C61010 (a0-a3, t0, t1): the libstdc++ locale pair step — byte-identical bodies except the
// `lw t2` offset (0x8 / 0x10 that tell which of the facet's two lookups answers). The facet found by func_08B5C2B0 in
// the table at a3 + 0x6C (func_08B5A9FC when out of range or empty) gives t2; func_08C5FBAC(a0, {a1 pair}, {a2 pair},
// a3, t0, t1, t2) answers a pair (v0, v1). When v0 is set and v1 is -1 the left side is asked for a character: the
// byte at its current position (+8 below +0xC) or the object's virtual slot 0x24; -1 turns it into the end state
// (v0 = 0, v1 = -1). Then, with the right side's first word clear or its state -1, the same read for the right side
// (slot 0x24 through +0). Finally, when both sides are at their end or both are not, the flag word t0 points to gets
// bit 2, and (v0, v1) is returned.
void read_pair(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, const GuestFrame &frame, u32 facet_offset) {
    const u32 a = ctx.gpr[4];
    const u32 c = ctx.gpr[7];
    const u32 d = ctx.gpr[8];
    const u32 e = ctx.gpr[9];
    put(rt, frame.at(0x30u), d);
    const u32 left_first = word(rt, ctx.gpr[5]);
    const u32 left_second = word(rt, ctx.gpr[5] + 4u);
    const u32 right_first = word(rt, ctx.gpr[6]);
    const u32 right_second = word(rt, ctx.gpr[6] + 4u);
    const u32 index = call_set(rt, ctx, 0x08B5C2B0u, {0x08D77478u});
    const u32 table = word(rt, c + 0x6Cu);
    u32 extra = 0u;
    if (!(index < word(rt, table + 8u))) {
        call_set(rt, ctx, 0x08B5A9FCu, {});
    } else {
        const u32 entry = word(rt, word(rt, table + 4u) + index * 4u);
        if (entry == 0u) {
            call_set(rt, ctx, 0x08B5A9FCu, {});
        } else {
            extra = word(rt, word(rt, entry + 8u) + facet_offset);
        }
    }
    put(rt, frame.at(0x14u), left_second);
    put(rt, frame.at(0x10u), left_first);
    put(rt, frame.at(0xCu), right_second);
    put(rt, frame.at(8u), right_first);
    const GuestResult result = call_keep(rt, ctx, 0x08C5FBACu, {a, frame.at(0x10u), frame.at(8u), c, d, e, extra});
    u32 ret_first = result.v0;
    u32 ret_second = result.v1;
    put(rt, frame.at(0x20u), result.v0);
    put(rt, frame.at(0x24u), result.v1);
    put(rt, frame.at(0x10u), result.v0);
    put(rt, frame.at(0x14u), result.v1);
    const auto read = [&](u32 state) -> u32 {
        // `sgetc` of the streambuf at `state`: the current byte, else its slot 0x24.
        if (word(rt, state + 8u) < word(rt, state + 0xCu)) return byte_u(rt, word(rt, state + 8u));
        return call_indirect(rt, ctx, word(rt, word(rt, state) + 0x24u), {state});
    };
    u32 left_char = 0xFFFFFFFFu;
    if (result.v0 != 0u) {
        left_char = result.v1;
        if (result.v1 == 0xFFFFFFFFu) {
            left_char = read(result.v0);
            ret_second = left_char;
            if (left_char == 0xFFFFFFFFu) {
                ret_first = 0u;
                ret_second = 0xFFFFFFFFu;
            }
        }
    }
    u32 right_state = right_second;
    if (right_first == 0u) {
        right_state = 0xFFFFFFFFu;
    } else if (right_state == 0xFFFFFFFFu) {
        right_state = read(right_first);
    }
    const bool right_at_end = right_state == 0xFFFFFFFFu;
    const bool left_at_end = left_char == 0xFFFFFFFFu;
    if (left_at_end == right_at_end) put(rt, word(rt, frame.at(0x30u)), word(rt, word(rt, frame.at(0x30u))) | 2u);
    ctx.gpr[2] = ret_first;
    ctx.gpr[3] = ret_second;
}
void func_08C60DE8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x70u);
    read_pair(rt, ctx, frame, 8u);
}

// --- func_08A7F3D0 ---
// 0x08A7F3D0 (a0 = a map, a1, a2 = the caller's, a3 = a doubly-linked list head): func_08A76E94(a0..a3) runs first.
// When the list is empty (*a3 == a3) the work goes to func_08A7D1F8(a0, a2). Otherwise the head node's name (its word
// +8) is copied into the frame by func_08B88F44, a value object (func_08A5D438, frame +0xC) is filled from it
// (func_08A69654 copy, func_08A7D5FC(a0, object, copy), func_08A69D68 destroy of the copy) and, when the object is set,
// an empty temporary (func_08A76AA0, frame +0x10) goes through the object's virtual slot 0x1C(a1). If the temporary
// came back set, the head node is unlinked (func_08B5C094), its name released (empty holder 0x08D74FD0, func_08B60804 /
// 0x08B8542C) and the node freed (func_08A5BC54, 0xC, 4); the temporary's virtual slot 0x100(a1, a2, a3) is called, then
// a 12-byte node is made (func_08A5BC20(0xC, 4)) whose +8 is the copied name (func_08B88F44) and which is linked in
// front of the head's next (func_08B5C078). Both the temporary and the object are destroyed (func_08A5B9EC) and the
// copied name released. The assert texts are "HValue" 0x08CB1358 and "HObject" 0x08CB1350.
void func_08A7F3D0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) { GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 list = ctx.gpr[7];
    call_set(rt, ctx, 0x08A76E94u, {self, first, second, list});
    const u32 name = frame.at(8u);
    const u32 object = frame.at(0xCu);
    const u32 copied = frame.at(4u);
    const u32 temporary = frame.at(0x10u);
    const auto release_name = [&](u32 text, u32 scratch) {
        if (text - 0xCu != kEmptyHolder &&
            !(signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0)) {
            call_set(rt, ctx, kFreeString, {text - 0xCu, scratch});
        }
    };
    if (word(rt, list) == list) {
        call_set(rt, ctx, 0x08A7D1F8u, {self, second});
        return;
    }
    call_set(rt, ctx, 0x08B88F44u, {name, word(rt, list) + 8u});
    call_set(rt, ctx, 0x08A5D438u, {object});
    call_set(rt, ctx, 0x08A69654u, {copied, name});
    call_set(rt, ctx, 0x08A7D5FCu, {self, object, copied});
    call_set(rt, ctx, 0x08A69D68u, {copied});
    if (word(rt, object) != 0u) {
        call_set(rt, ctx, 0x08A76AA0u, {temporary});
        const u32 handle = word(rt, object);
        if (handle == 0u) call_set(rt, ctx, kAssert, {0x08CB1358u});
        call_virtual_at(rt, ctx, handle, 0x1Cu, {handle, temporary, first});
        if (word(rt, temporary) != 0u) {
            const u32 node = word(rt, list);
            call_set(rt, ctx, 0x08B5C094u, {node});
            release_name(word(rt, node + 8u), frame.at(1u));
            call_set(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
            const u32 handle2 = word(rt, temporary);
            if (handle2 == 0u) call_set(rt, ctx, kAssert, {0x08CB1350u});
            call_virtual_at(rt, ctx, handle2, 0x100u, {handle2, first, second, list});
            const u32 next = word(rt, list);  // the asm reads *list in the allocator call's delay slot
            const u32 fresh = call_set(rt, ctx, 0x08A5BC20u, {0xCu, 4u});
            if (fresh + 8u != 0u) call_set(rt, ctx, 0x08B88F44u, {fresh + 8u, name});
            call_set(rt, ctx, 0x08B5C078u, {fresh, next});
        }
        call_set(rt, ctx, kDestroy, {temporary});
    }
    call_set(rt, ctx, kDestroy, {object});
    release_name(word(rt, name), frame.at(0u));
}

} // namespace
} // namespace new_batch_206
} // namespace gt::game

#define NEW206(address, name, kind) GT_DECOMP(address, gt::game::new_batch_206::name, gt::ReturnKind::kind)
NEW206(0x08A7F3D0u, func_08A7F3D0, Word);
NEW206(0x08C60DE8u, func_08C60DE8, DoubleWord);

// ---- from main-session batch 207 (draft 61783045b0b2c5d6498c9506d63aceb49c3989ec) ----
// New batch main 207: functions the earlier batches wrote only as register-level bodies (or not at all), rewritten as
// structured C from `tools/disasm`. Draft batch: nothing here is verified yet; the differential gate and the synthetic
// cases decide. The input shapes the synthetic generator needs are in config/synth_shapes.txt (or the batch's shape
// file) so a pointer argument gets a valid struct instead of an arena word.
//
// Left out of this batch, with the reason:
//  - 0x08B57F2C: a 4x4 matrix inverse written entirely in VFPU (lv.q/vmul.q/vtfm4.q/vrcp.s, `bvt 0`), including the
//    vpfx/vpft swizzles per column; it needs a VFPU model (include/gt/vfpu.hpp) before a body can be read at all.
//  - 0x08B044C0: reads words of its own frame that nothing writes (`lw v0, 0x20(sp)`, `0x10(sp)`, `0x0(sp)` before any
//    store to them) and copies them into the record it passes on; the original's behaviour comes from the caller's dead
//    stack, which the harness excludes.
//  - 0x08C773A4: allocates with `subu sp, sp, v0` (a variable-length array) and passes pointers into that area as
//    arguments (t1/t2) to a virtual method; the frame is not a fixed GuestFrame.
//  - 0x08C16480: a heap sift-down whose blocks are entered from the middle (a jump lands between the float moves), so a
//    structured body would need a state machine to keep the exact store order.
//
// Conventions as in the other batch files: a call passes the argument registers the original sets before the jal (the
// rest keep the caller's value, as the original's caller-saved registers do), the delay slot of a call is modelled
// before the call, v0 is what the asm leaves on every exit, and the frame stores the callees read are reproduced.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_207 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 holds its result (the batch files' convention).
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A guest call that leaves v0/v1/f0 as the callee left them: the shapes below read the callee's v1 (the high word of a
// 64-bit result) and f0 (a float result), and a callee that never sets v0 hands the previous one on.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order).
u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// The same with float arguments (f12-f15).
GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, target, arguments, float_arguments);
}

inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }

// ---- 0x088BCE94 (a0 = state object, f12 = a speed): a 0..1 factor from the record and the block the object points at.
// v1 = 0x088C50B8(sp, word(a0+0x1C), byte(*(a0+0x24)+0x10)) fills sp[0]; 0x088C5324(sp, byte(+0x11) or 0 when
// sp[0] ^ byte(+0x11) is 0) keys it and 0x088C50C4(sp, key) answers the record. The distance is the length of
// (record+4, record+8) - (block+0x10, block+0x14) through 0x08B49D7C; it is divided by (1 + record[1] * 0.01)^2 when
// that is above 1. Then (factor = 0x088C4A30(a0)) * byte(*(a0+0x24)+0x50) is taken off, and when what is left is not
// positive the answer is 1.0f. Otherwise: the answer is `f4` clamped to 0..1 (a = 2 * the remainder, n = f12^2 -
// (*(a0+8)+0x6C4)^2, v = (2 * (*(a0+4)+0x13AC)) * -(n / a), clamped) when |f4 - clamped(base + (2 * v * (0x6B4 - n) +
// 0.05) * 0.4)| is above 0.35, and that clamped sum otherwise.

// ---- 0x088E9838 (a0 = state object, a1 = from, a2 = to): the ratio the object stores for the pair (from, to).
// The two records are fetched through 0x088DA788(a0, entry): sp[8] = record[0x14] (the word), sp[0xC] = float(record)
// for `from`, sp[0x10] / sp[0x14] the same for `to`; when 0x088D4C9C(a0+4) is not 0 the word at +0x18 replaces those of
// sp[8] / sp[0x10]. 0x088D0F98(sp+8, sp+0x10; f12 = 0x088FB028(0x088DB5C4(a0))) gives (v0, v1) - the count and a float in
// v1 - stored at sp[0] / sp[0x20] / sp[0x24] and sp[4]. The magnitude is |float(sp[4])| with sign = (v0 < 0 or that float
// < 0): when the count is positive, or when 0x088D4F64(a0+4, sign) <= the magnitude, the value is
// 0x088D4E84(a0+4, sign) + 1.0f; when 0x088D4F00(a0+4, sign) (second read) is not below the magnitude it is 1.0f;
// otherwise (magnitude - A) / (B - C) * D + 1.0f, A/C = 0x088D4F00, B = 0x088D4F64, D = 0x088D4E84, all of (a0+4, sign).
// The value goes to float(a0, to)+0x50 and to the virtual at slot 0x74 of word(a0+0x148) (a1 = to, f12 = the value).

// ---- 0x08BB2B00 (a0 = holder with the slot array end at +4, a1 = the slot array to store, a2 = the source array): the
// assign-and-release pair for `count = (word(a0+4) - a2) / 4` entries. For each entry: the new node's use count (+0x10)
// goes up, the slot takes it, and when the old node's count reaches 0 it is destroyed - its word at +0xC unlinked from
// the list at +0xC (count +0x1C going down), the word at +0xC cleared, 0x08BB1FF0(node), then the two holder objects of
// the block 0x08BB1F48() (+0x34 rebuilt through 0x08BB1D0C(object, +0x28, sp+4, 0x08BB1B40) with the wanted type 4 and
// then 0x14) are unlinked and the node released. Then 0x08BB24B0(a1, word(a0+4), sp) and word(a0+4) -= (a2 - a1) & ~3;
// v0 = a1.

// ---- 0x08C47728 (a0 = vector, a1 = position, a2 = source): insert the 6-byte element at `position` (3 halfwords).
// A full vector grows: n = ((end - begin) >> 1) * 0xAAAAAAAB (the low half of the signed product, the compiler's
// division by 6 of a pointer difference that is a multiple of 6), a length of 0x2AAAAAAA throws 0x08CB4AD4, the new
// byte count is 6 * max(2n, 1) (0xFFFFFFFC when 2n wraps), 0x08B35DA0 allocates it, 0x08C470B4(begin, position, new;
// sp+2) copies the head, the element is written after it (skipped when that copy answered 0, and then the tail copy
// starts at 6 as the original does), 0x08C470B4(position, end, after; sp+1) copies the tail, 0x08C470A4(begin, end, sp)
// fills the old range and 0x08B35254 frees the old block; begin / end / capacity become new / last / new + bytes.
// Otherwise the last element moves up to `end` (3 halfwords) and the elements [position, end - 6] move up by 6, then the
// element is stored at `position` (a 4-byte word and a halfword, both unaligned).

} // namespace
} // namespace new_batch_main_207
} // namespace gt::game

#define NEW207(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_207::name, gt::ReturnKind::kind)
// ((end - 6 - position) >> 1) * 0xAAAAAAAB (the low word of the product), which is the element count only when the
// pointer difference is a multiple of 6 - true in the game, never true for a synthetic pointer pair, so the loop bound
// is garbage and the case hangs instead of comparing.

// ---- from main-session batch 208 (draft 7ba094e3bcb2d388414ae6052c634317c6fdac1c) ----
// Main-session batch 208: ten functions of 141-144 instructions that no earlier batch wrote (`grep -rn "void func_X(" src/`
// found none of the addresses; the hits in src/ are callers or registration tables that name them as callbacks). Each one was
// read with `tools.disasm` (relocations applied, every branch printed as `-> ADDRESS`), in structured C: named locals typed as
// the asm shows them, guest memory through the helpers, a call set through `call_set` / `call_setf` (the argument registers the
// original sets before the jal: a0-a3, t0-t3, f12-f15) and its result kept in v0 / v1 / f0 by `call_keep`, so a callee that
// writes no v0 hands the previous one on exactly as the recompiled original does.
//
// The `jal` delay slots are read as "before the call": where the asm stores a call's result in the delay slot of that same call
// (`addu s0, v0, zero` after `jal 0x08A5BC20`), the C++ keeps the value first; where a value only survives because the delay slot
// of a branch sets it, the code below says so.
//
// What the functions are (the words describe the shape of the accesses; none is a name from the game, except the two
// 0x0897A588 / 0x089C9238, which config/symbol_addrs.txt names from the Adhoc registration chain):
//  - func_0897A588 (MUpdateContext::unloadGpb) and func_089C9238 (MManager::unloadGpb), the same body twice with four different
//    constants: they build a pair and a key holder out of the argument array at a3, make one smart pointer per object through
//    its virtual slot 0xC, merge them (0x089C9024) and release the temporaries. Mode 2 takes both entries of a3, mode 1 only the
//    first; any other mode answers v0 = 2.
//  - func_089B06B0: under the library lock (0x08CF4A04) two lookups of the object (0x089AA5A0 / 0x089AA5FC) are read, and when
//    the two "valid" ones differ, a 0x24-byte record per side is allocated (vtable 0x08CC99B8 / 0x08CC76D8), constructed with
//    (object, side), published through 0x089FF120 into a handle built on the frame and announced with 0x0897783C; both lookups
//    are then released (0x08A5B930) and the lock left.
//  - func_08A7ED20: inserts one record into the map whose header lives at dest[0x10] from the tree node at word(a3): the node's
//    payload (+8, copied with 0x08B88F44) becomes a holder (0x08A5D438), a pair (0x08A69654) and the insert at slot 0x1C
//    (0x08A7D5FC); then the node's string and 0xC-byte block go, a record is allocated, filled through the virtual slot 0x100 and
//    0x08B5C078, and a key copy (0x08B88F44) is pushed as the new node.
//  - func_08B8B7B4: the sift-down of a heap of 24-byte records ([+0] [+4] two words, [+8] a three-word vector): while the child
//    index is below count the smaller child (0x08B8A72C) is moved into the hole ([+0] [+4] copied, the vector with 0x08B8AD88),
//    a lone left child is moved up, and the value a3 points at is copied to a temporary record, pushed (0x08B8B630) and freed.
//  - func_0897C460: a distance-driven trigger. The record is s2 = a1 + a0 and starts at the object a2 (0x089AAC8C); the length is
//    sqrt((float)a3 * a3 + (float)t0 * t0), 0 carried into an angle by 0x08B66FBC, and the direction index is
//    trunc((angle / pi + 180 + k * 22.5) / (k * 45)) with k = 1 or 2 (bit 0x20 of the object's +0x138). The byte counter at
//    +0x148 advances by trunc(length / 10) + 1 (reset to 5 when the index changed); at 10 an object is built (0x08A5BC20, 0x40
//    bytes, constructor 0x089D6378 with the table entry 0x08CDE768 + 4 * index and the angle pair of 0x089AA95C) and handed to a
//    caller-supplied callback (0x0897783C).
//  - func_088BD6BC: a float weight. (f21 + 0.5) * 0.5 when the byte at word(a2[4]) + 0x578 or the byte at word(a2[0]) + 0x13E2 is
//    set; two 0x0894268C lookups over the direction byte a0[0x12] blend a * (mode0) + (1 - a) * (mode1), all times the record's
//    +0x1350 and 0.9 when the flag was set; the pair (a2[0x18], a2[0x20]) tilts it by +/-9.8 through 0x08B498AC before the object's
//    +0x1AC scales it (0x08B49D7C = the square root, 0x088BB4B8 the angle term) and the result is floored at 0.1.
//  - func_088616A8: the table update of a record of 0x1C38 bytes (see its comment).
//  - func_089C9CE4: an erase-by-key over the container at a0 with an out-parameter at a1 (see its comment).
//  - func_08A7A3D4: the copy of a map tree (see its comment).
//
// Every exit sets v0 / f0 as the asm leaves it, including the constants a test leaves in v0. Registers the original restores
// (s0-s7, fp) are never written here, so no SavedRegisters; f20-f22 are C++ locals, not context registers. The dead stack
// (spilled arguments nothing reads) is not reproduced; the frames callees read are.
//
// Static audits on this file (no differential gate ran: this is a main-session draft, so the registration lines are live but
// unproven): `tools.frame_audit` 0 wrong; `tools.literal_check` 0 literals missing; `tools.sp_loads` lists 10 loads of
// s-registers from a frame slot they were not saved to, and each one is a value the asm keeps on the frame and the C++ reads
// back with `word(rt, frame.at(off))` (the pair at sp + 0x1C / 0x10 of the two Adhoc natives, the iterator and key of
// 0x089C9CE4, the temporary and the hint holder of 0x08A7ED20, the saved a1 of 0x08B8B7B4); `tools.arg_reads` lists one call
// (0x089AAC8C reads a1) that is harmless: the original never writes a1 before that jal either, so the callee sees the function's
// own a1 (the record offset), and the C++ leaves ctx.gpr[5] untouched.
// The synthetic input shapes this batch needs are written per address; the two Adhoc natives need a3 pointing at two objects,
// the rest are named at the top of each function's comment.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_208 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;

using u32 = std::uint32_t;
using s32 = std::int32_t;

// The shared empty representation of the one-byte-character string; its characters follow at +0xC.
constexpr u32 kStringEmpty = 0x08D74FD0u;

inline void take(AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3, f12-f15).
inline GuestResult call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
inline u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    return call_setf(rt, ctx, address, arguments, {}).v0;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (the recompiler's rule).
inline u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = address;
    return call_set(rt, ctx, address, arguments);
}
inline u32 slot_of(Runtime &rt, u32 object, u32 offset) { return word(rt, word(rt, object) + offset); }

inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline s32 byte_s(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline s32 half_s(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline u32 sext8(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int8_t>(value))); }
inline u32 sext16(u32 value) { return static_cast<u32>(static_cast<s32>(static_cast<std::int16_t>(value))); }
// cvt.s.w of a word read as a signed integer.
inline float cvt_sw(u32 bits) { return static_cast<float>(signed_of(bits)); }
inline float fbits(u32 bits) { return std::bit_cast<float>(bits); }

// The release of a one-byte-character string holder at `address`: the shared empty representation is left alone, otherwise the
// reference count at -4 of the representation drops (0x08B60804) and, when it reaches zero, the block at -0xC is freed
// (0x08B8542C, whose a1 is a byte of the caller's frame: the asm passes sp + N, given here as `pad`).
// v0 / v1 stay as the last callee left them, like the original's.
inline void release_string(Runtime &rt, AllegrexContext &ctx, u32 address, u32 pad) {
    const u32 representation = word(rt, address);
    const u32 block = representation - 0xCu;
    if (block == kStringEmpty) return;
    const u32 left = call_keep(rt, ctx, 0x08B60804u, {representation - 4u, 0xFFFFFFFFu});
    if (signed_of(left) > 0) return;
    (void)call_keep(rt, ctx, 0x08B8542Cu, {block, pad});
}
// The null test the original writes as `bnez x; jal 0x08A5BB7C(string)`: the guard reports and the code goes on.
inline void check_present(Runtime &rt, AllegrexContext &ctx, u32 value, u32 message) {
    if (value == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {message});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0897A588 / 0x089C9238: the same body with four different constants
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// Both are Adhoc natives (config/symbol_addrs.txt: MUpdateContext::unloadGpb and MManager::unloadGpb, registrar 0x08B87108), and
// the two listings differ only in the addresses passed here (a diff of the two `tools.disasm` outputs with the immediates
// masked leaves eight lines, all of them the pair constructor and three constants).
//
// a2 is the mode: 1 takes the first object of the array at a3 (word(a3)), 2 takes both (word(a3) and word(a3 + 4)), anything else
// answers v0 = 2 and touches nothing. Each mode makes a pair (the constructor), a key holder (0x08B85EB8(holder, name, sp + 4)) and
// one smart pointer per object through the object's virtual slot 0xC, merges them with 0x089C9024(pair, first, second), releases
// both strings and destroys the pair (0x08A5B9EC). A null object or pair reports through 0x08A5BB7C and the code goes on.
// v0: the mode that does nothing answers 2, any other mode answers the last callee's v0 (the `addiu v0, zero, 1` at the top is
// overwritten by the pair constructor), so the return contract here is Void, as the commented registration line says.
void unload_gpb(Runtime &rt, AllegrexContext &ctx, u32 pair_ctor, u32 empty_pair_message, u32 null_object_message, u32 name) {
    const u32 mode = ctx.gpr[6];
    const u32 objects = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    u32 pair;
    if (mode == 1u) {
        pair = frame.at(0x1Cu);
        const u32 holder = frame.at(0x18u);
        const u32 result = frame.at(0x14u);
        (void)call_set(rt, ctx, pair_ctor, {pair});
        const u32 first = word(rt, pair);
        check_present(rt, ctx, first, empty_pair_message);
        (void)call_set(rt, ctx, 0x08B85EB8u, {holder, name, frame.at(4u)});
        const u32 object = word(rt, objects);
        check_present(rt, ctx, object, null_object_message);
        (void)call_virtual(rt, ctx, slot_of(rt, object, 0xCu), {result, object});
        (void)call_set(rt, ctx, 0x089C9024u, {first, holder, result});
        release_string(rt, ctx, result, frame.at(3u));
        release_string(rt, ctx, holder, frame.at(2u));
    } else if (mode == 2u) {
        pair = frame.at(0x10u);
        const u32 first_holder = frame.at(0xCu);
        const u32 second_holder = frame.at(8u);
        (void)call_set(rt, ctx, pair_ctor, {pair});
        const u32 pair_word = word(rt, pair);
        const u32 first = word(rt, objects);
        check_present(rt, ctx, pair_word, empty_pair_message);
        check_present(rt, ctx, first, null_object_message);
        (void)call_virtual(rt, ctx, slot_of(rt, first, 0xCu), {first_holder, first});
        const u32 second = word(rt, objects + 4u);
        check_present(rt, ctx, second, null_object_message);
        (void)call_virtual(rt, ctx, slot_of(rt, second, 0xCu), {second_holder, second});
        (void)call_set(rt, ctx, 0x089C9024u, {pair_word, first_holder, second_holder});
        release_string(rt, ctx, second_holder, frame.at(1u));
        release_string(rt, ctx, first_holder, frame.at(0u));
    } else {
        ctx.gpr[2] = 2u;
        return;
    }
    (void)call_set(rt, ctx, 0x08A5B9ECu, {pair});
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08B8B7B4: the sift-down of a heap of 24-byte records
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// The records are 24 bytes: two words at +0 / +4 and a three-word vector at +8 (begin, end, capacity end); the comparator
// 0x08B8A72C reads the [begin, end) words of two of them. a1 is the hole the value must reach, a2 the count (the end index), a3
// the value (a record: its two words and its vector). The caller (0x08B8BC08) copies the value to a temporary and passes its
// address.
//
// The loop: while 2 * hole + 2 < count (signed `slt`), the two children are 2 * hole + 1 (left) and 2 * hole + 2 (right); when
// 0x08B8A72C(right, left) answers 0 the right child goes into the hole, else the left one: the chosen record's two words are
// copied and its vector move-assigned (0x08B8AD88) unless the destination tail is the source tail; the hole becomes that child.
// When the loop stops because the child index equals count, a lone left child (count - 1) is moved up the same way.
// Then the value a3 becomes a temporary record on the frame (its words copied, its vector copied with 0x08A5BC20 +
// 0x08B8A654 into sp + 0x10..0x18), pushed by 0x08B8B630(first, hole, a1, &temporary, capacity end), destroyed (0x08B8A644) and
// its storage freed (0x08A5BC54(begin, bytes, 4)).
// v0: the last call's, or - when nothing was allocated - the `sra` of (capacity end - begin) by one that the asm leaves in v0.

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x0897C460: the distance-driven trigger of a record
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088BD6BC: the float weight of a record
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// a0 = the object (its byte +0x12 is the direction), a1 = a record whose float at +0x2C is the blend, a2 = the holder whose word
// is the table object, a3 = the object whose float at +0x1AC scales the result, t0 = an argument of 0x088BB4B8.
// The blended factor a is the record's +0x2C, halved as (a + 0.5) * 0.5 when the byte at word(a2[4]) + 0x578 is set OR the byte
// at word(a2[0]) + 0x13E2 is set (the `beql` skips the halving only when both are clear).
// Two lookups 0x0894268C(word(a2[0]), 0 or 2, direction) give two records; the value is
//     (a * v0[0] * v0[direction].f8 + (1 - a) * v2[0] * v2[direction].f8) * f(word(a2[0]) + 0x1350)
// and times 0.9 (0x3F666666) more when the halving flag was set.
//
// The pair (a2[0x18], a2[0x20]) tilts it: with 0 <= a2[0x18] and a2[0x20] < 0 the weight becomes a * sp[0] + sp[4] * (-9.8)
// (0x08B498AC(sp + 4, sp)); with a2[0x18] < 0 and a2[0x20] > 0, a * sp[4] + sp[0] * 9.8 (0x08B498AC(sp, sp + 4)); the result is
// then scaled by a2[0x18] with the sign of that first test. Then the object's +0x1AC: when it is above 0,
// 0x08B49D7C(f12 = the weight) is the square root, 0x088BB4B8(a0 = direction, a1 = the object, a2 = t0, f12 = that root) the
// angle term, and the factor becomes (1 - +0x1AC) + +0x1AC * term, floored at 0.1 (0x3DCCCCCD). f0 = the weight.
//
// The float operations keep the asm's order and the PSP's multiply (psp_mul). 0x08B49D7C reads no a0 (it is a square root with
// a sign test); the a0 the asm leaves in that register is whatever the previous call set, so nothing is passed here.

} // namespace
} // namespace new_batch_main_208
} // namespace gt::game

// The return kinds: the two Adhoc natives leave the last callee's v0 (the `addiu v0, 1` at their top never survives the pair
// constructor), so they ask for Void; every other function's v0 / f0 is modelled exactly as the asm leaves it.
#define NEW208(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_208::name, gt::ReturnKind::kind)

// ---- from main-session batch 209 (draft 84d165935d205645f1fcc1ebe2408bf2ec6a8194) ----
// New batch, main session 209: functions the recompiler emitted that no file had decompiled yet, written by hand as
// structured C from `tools.disasm`. Draft only: the differential gate (fast, sabotage, synthetic) is run by the
// verifier, not here.
//
// Conventions, as in new_batch_3: a `jal` passes the argument registers the original sets before it (the rest keep the
// caller's value); the delay slot of a `jal` runs BEFORE the call; a `bnel` / `beql` / `bc1fl` delay slot only runs
// when the branch is taken; a plain branch's delay slot runs on both paths. `v0` is set as the original leaves it on
// every exit path. The frames callees read or write are `GuestFrame`s, size = the original's `addiu sp, sp, -N`.
// Callee-saved registers the body uses are saved and restored, because the harness compares them.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_209 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers the batch's bodies use (s0-s7 and fp).
struct SavedRegisters {
    AllegrexContext &ctx;
    u32 saved[9];
    explicit SavedRegisters(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
        saved[8] = c.gpr[30];
    }
    ~SavedRegisters() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved[8];
    }
};

// 0x08A9A704 (a0 = the output object, a1 = a container: word +0x14 = begin and word +0x18 = end of an array of object
// pointers): builds the text of the container in a frame builder (sp + 8: 0x08AAB5DC constructs it, 0x08AABA8C appends
// a literal / an object and 0x08AAB8F0 an integer) — a first literal (0x08CB23D4), the answer of the container's
// virtual at +0x24 through 0x08A7BDB0, the literal again, the element count, 0x08CB23D8 and 0x08CB23DC — then each
// element (separated by 0x08CB23E0; a null element appends 0x08CB23E4, otherwise the element's virtual at +0xC fills
// the frame handle at sp + 4 and it is appended and released) until the text reaches 0x81 bytes (which appends
// 0x08CB23E8 and stops). It closes with 0x08CB23F0 and 0x08CB23F4, hands the text to 0x08B88F44(a0, text) and
// releases the builder. v0 = a0.

// 0x08BA42D0 (a0 = a pair {object word, control word}): builds the two reference-counted temporaries with the allocator
// 0x08B62344 (0x2C bytes through 0x088B1214, and 0x68 bytes through 0x088B0418 with the incremented pair at sp + 0x10
// and the 0x2C block at sp + 8), each with a 0x10-byte record {vtable, 1, 1, the block} handed to 0x08B8E380 /
// 0x08B97820, releases the 0x68 block through 0x088B0C18, then releases the three records from the frame. v0 as the
// last of those leaves it.

// 0x088CC988 (a0 = the scene/object, a1 = a mode (4 or not), a2 = a descriptor word, a3 = an instance index, t0 and t1
// = two words the function answers back in v0 / v1, t2 = an optional object, f12 and f13 = two floats): the state at
// +0x63C answers its virtual at +0x1C, and that answer's virtual at +8 receives the descriptor block the function
// builds in the frame at sp + 0x48 ({3, mode == 4 ? 2 : 0, mode, a2, f12, 0}). The block's floats at +0x28/+0x2C/+0x30
// and 0x089545BC's matrix at sp + 0x10 (with the byte at +0x2C set to 1 first, which the optional t2's virtual at
// +0x18 may clear) fill the instance at a0 + 40 * a3: the position at +0x38/+0x3C/+0x40, the vector at +0x44..+0x4C
// (normalised through 0x08B4A720 / 0x08B4A5E8 unless the byte was cleared), and the two words at +0x50/+0x54. The
// vector is scaled by 0.04 into the frame and added to itself with 0x08B4AA34. v0 / v1 = t0 / t1.

// 0x08B81630 (a0 = the allocator/owner, a1 and a2 = two bignums: word +0x10 = the number of 32-bit words, each holding
// two base-2^16 digits (low half first), the digits at +0x14): the larger of the two is kept as `big`, `total` is the sum
// of the word counts, and 0x08B82260(owner, word(big + 4) + (word(big + 8) < total)) gives the result block, whose
// +0x14 is zeroed for `total` words. Each word of `small` then folds its low and its high digit over `big` with the
// two 16-bit halves of the accumulate (the `mtlo`/`madd`/`mflo` pairs: LO = value + digit * half, mod 2^32, which is
// plain u32 arithmetic), carrying between digits, and each pass stores its final carry in the following word. The tail
// trims the trailing zero words into the size at +0x10 and answers the block.

// 0x08A155B8 (a0 = object, a1 = point, a2 = point, a3 = float out, t0 = float out): returns 0 when the point is behind
// the object's slope (0.5 * (+0x14 + +0x1C) against 0.5 * (a1.x + a1.z), read from +0x10 swapped). Otherwise it picks
// the smaller of |a2.x - low + 1| and |a2.z - low + 1| (high for the swapped layout), compares the pair along +0x18
// or +0x20, and either answers 1 with the larger non-negative component at a3, or asks 0x08B66FBC for the angle of the
// distance (f12) at that component (f13): a3 = the distance, t0 = the angle / pi * 180, and v0 = (that angle < +0xC).

// 0x08AFBFEC (a0 = a vertex array of 12-byte xyz triples, a1..t1 = five indices): builds the four edge vectors from the
// vertex at a1 (to the ones at a2, a3, t0 and t1) in the frame and folds them with 0x08AFBF8C three times (into the
// frame at sp, sp + 0xC and sp + 0x18, against sp + 0x24), which gives three values. The global block at 0x08D47308
// holds a cached tolerance, refreshed from the values' magnitude times -0.0001 through 0x08B6441C / 0x08B64494; the
// point is inside when each value lies between -tolerance and +tolerance. v0 = 1 or 0.

// 0x08B114CC (a0 = the caller's object, a1 = the state object): 0x08B0DD88(a1) first; when it answers 0 nothing else
// runs. The word at +0x7C of the state object picks a virtual (0x4C / 0x50 / 0x64 / 0x54 / 0x58 / 0x5C / 0x60 / 0x70
// with (a0, a1), or 0x48 checked first for states 0 / 1), and everything but the 0 / 1 failure path also calls
// 0x08B114A4 and marks s3. A state 0xE or above stores 2 at +0xA8. Then the state object's own update sequence
// (0x08B0E31C, 0x08B34888 on +4, and one of 0x08B11434 / 0x08B10CC4 picked by the s4 flag when +0xE9 is zero and
// +0xA4 is not 3, a default 1 at +0xA8, 0x08B10A40 when s3 is clear, 0x08B34B24 on +4) and, with s3 set, a tail call
// of the virtual at +0x24 of the state object.

} // namespace
} // namespace new_batch_main_209
} // namespace gt::game

#define MAIN209(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_209::name, gt::ReturnKind::kind)

// ---- from main-session batch 210 (draft 4399f5b3060ba3f2982f7cf6f5eea6eaca68a0df) ----
// New batch 210 (main session): emitted functions that no src/ file defines or registers, written by hand
// from `tools/disasm` as structured C. Draft batch: no gate was run on them here (a separate pass verifies),
// so no name has evidence and every function keeps func_XXXXXXXX. The synthetic-input shapes of the eight
// functions are in /tmp/claude-1000/shapes_main210.txt (one line per address).
//
// 0x08C65F04 is left out on purpose: it moves sp by a size computed from a variadic argument list
// (`addiu $sp, $sp, -0x150` twice, a float block built at sp and a printf-like call at 0x08C6F354), the
// shape that has to be read together with its caller.
// 0x08B649D4 is left out too: its recorded size (604 bytes in recomp/analysis/functions.tsv) ends at
// 0x08B64C30, but the tail blocks at 0x08B64C08-0x08B64C64 jump back into the middle of its byte-refill
// loop, so the code the function really runs reaches past the recorded boundary and which part the
// recompiled original covers is ambiguous.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_210 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what
// the next instruction sees, and a callee that sets no v0 hands the previous one on to the code after it.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The callee-saved registers s0-s7 and fp as at entry (the original saves them in its frame and restores them
// before it returns or tail-calls).
class SavedRegs {
public:
    explicit SavedRegs(AllegrexContext &ctx) : ctx_(ctx) {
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
    AllegrexContext &ctx_;
    u32 saved_[8];
    u32 saved_fp_;
};

// A callee-saved floating-point register as at entry ($f20-$f25 in these functions).
class SavedFloat {
public:
    SavedFloat(AllegrexContext &ctx, unsigned index) : ctx_(ctx), index_(index), saved_(ctx.fpr[index]) {}
    ~SavedFloat() { ctx_.fpr[index_] = saved_; }
    SavedFloat(const SavedFloat &) = delete;
    SavedFloat &operator=(const SavedFloat &) = delete;

private:
    AllegrexContext &ctx_;
    unsigned index_;
    float saved_;
};

u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// ---------------------------------------------------------------------------------------------------
// 0x089CF330 (a0 = self, a1 = key, a2 = value, a3 = holder): when 0x089CE09C(self, key) answers 0 nothing
// happens (v0 = 0). Otherwise 0x08B344E0 locks 0x08CF5134 and 0x089CE1F4(self, key)'s word at +0xC is
// compared with word(a3): equal unlocks and returns, and a zero word(a3) skips to the second half. With a
// non-zero word(a3) a temporary is built at sp + 4 from (a3) through 0x08969178 and a node is filled:
// 0x089BA6CC(node, self + 0xE8), 0x089687D8(node, 0x089CF134(self, key)), 0x08968850(node,
// 0x089CF084(self, key)), node[0x60] |= 8 and, when a2 is not 0, 0x089BAA60(node, a2); the temporary is
// destroyed. The second half builds another temporary at sp from 0x08CF6ED8 through 0x08969188, unlocks,
// copies the element 0x089CE1F4(self, key) + 0xC into it (over the slot when they differ) and, when key
// differs from self[0x198], sets self[0x1C0] = 1; then unlocks, and when the temporary's word is not 0
// (after the assertion 0x08CA6984) releases it with 0x089BA4D8(holder) and 0x089BA6CC(0) and destroys it.
// Every assertion is 0x08A5BB7C(0x08CA6984) followed by the same work with the value a null read gave.
// The seven `lw $s0, 4($sp)` / `lw $s0, 0($sp)` of `tools.sp_loads` are the temporary's word being re-read
// (word(rt, frame.at(4u)) / word(rt, frame.at(0u))) before each use, as the original does.

// ---------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------
// 0x08A01C8C (a0 = owner, a1 = a byte flag, a2 = a step, f12 / f13 = two floats): 0x08A01014(owner, sp,
// sp + 4) answers n; with the flag set s3 = step and s2 = (n - 1) / step, without it s2 = step and
// s3 = (n - 1) / step. sp + 8 = s3 * sp[0] + 2 * f12 + (s3 - 1) * f13 and sp + 0xC = 2 * f12 + s2 * sp[4] +
// (s2 - 1) * f13 go to 0x0896A9C4(owner, 0, 0, sp + 8, sp + 0xC). Then for each node of the list at
// owner[0xF4]: a node whose word +0xE0 does not have bit 0x1000 asks 0x0896A35C(node, 0, 0, sp + 8, sp + 0xC)
// and hands 0x0896A9C4(node, sp + 0x14, sp + 0x10, 0, 0) the two floats (f20 + *sp/2, f21 + *(sp+4)/2) of
// the values it read; with the flag set the walk counts along x (f21 advances by f13 + sp[0] each node,
// re-seeding f21 = f12 + sp[0] / 2 and advancing f20 by f13 + sp[4] every s3 nodes), without it along y (the
// same with f20 / sp[4] / f12 / f13 / s2 swapped). 0x08968A38(node) gives the next node. v0 ends as the
// last 0x08968A38 answer, or as s3 - 1 when the list is empty.

// ---------------------------------------------------------------------------------------------------
// 0x0896108C (a0 = holder, a1 = the 0x30-byte element to place): the holder's word +0 is the array of
// element pointers, +4 its capacity and +8 its count (also stored at +0xC). With count 0 the element is
// copied onto word(array) and both counts become 1. Otherwise the array is walked from the start for the
// first pointer whose float at +0xC is above the element's (elements stay sorted by that float):
//   - found with count < capacity: the array's [position, end) shifts up one slot (the word at end, the
//     free slot's pointer, is saved), position gets it and the element is copied onto it; both counts + 1;
//   - found with count >= capacity: [start, position - 4) shifts down one slot and position - 4 gets the
//     start's old pointer, onto which the element is copied; the counts stay;
//   - not found (position == end): with capacity left the element is copied onto word(end); otherwise
//     [start, end - 4) shifts down, end - 4 gets the start's old pointer and the element is copied onto it.
// v0 = 1 (empty), the new count (copied) or 0 (a full array, nothing copied).

// ---------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------
} // namespace
} // namespace new_batch_main_210
} // namespace gt::game

#define NEW210(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_210::name, gt::ReturnKind::kind)

