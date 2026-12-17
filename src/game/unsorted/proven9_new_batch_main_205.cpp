// New batch, main session 205: functions the recompiler emitted that no file had decompiled (08C54E74, 08C5F1C8,
// 08B4235C) or that only had a register-level body somewhere else (08C52070 in hot_batch_336, 0899FAB0 / 08B144F0
// as the drafts of main session 22), written by hand as structured C from `tools.disasm`. Draft only: the
// differential gate (fast, sabotage, synthetic) is run by the verifier, not here.
//
// Conventions, as in new_batch_main_22_p9: every call writes the argument registers the original sets before the `jal`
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
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_205_p9 {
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
inline u32 call_setf(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments,
                     std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments).v0;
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
inline s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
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

// 0x0899FAB0 (a0 = the owner, a1 = an argument): rebuilds the owner's list through 0x08A36C3C when 0x0899D044 and
// 0x0899D3CC both accept it (two orders of the three 0x0896A9C4 / 0x0896A35C list steps, chosen by 0x0899D3CC), then
// walks the list: a missing head logs through 0x08A5BB7C, 0x08A34DA8 and 0x08A5B9EC close it, the flags at + 0x13C
// get bit 3 set and bit 4 cleared, and when the object at + 0x160 exists the argument goes through 0x08A76AAC and that
// object's virtual at + 0xCC receives the two temporary holders. Then 0x089AA910's result sets flag bit 2, and
// 0x089AF5E8 / 0x089AB114 finish with the word at + 0x154; the float at + 0x120 is copied to + 0x150, which is also
// what f0 holds at the exit.

// 0x08B144F0 (a0 = the object, a1 = an argument handed on to 0x08B136A8): checks the 0x40-byte block its virtual at
// vtable + 0x24 identifies. That virtual's two words seed 0x08B136A8 (which fills sp + 8); the name from 0x08B1262C is
// looked up by 0x08B23A70 and 0x08C7A848 returns a status and a length; 0x08B33F44 then reads the block into a 64-byte
// aligned frame buffer. The block's 0x40 bytes are folded with 0xCC, 0x08B13DC8 runs, and a CRC-32 with the table at
// 0x08CD7EC8 must come out zero; the first 16 bytes must equal 0x08B136A8's output, the next 16 its second half, the
// two words at + 0x20 / + 0x24 must match sp + 0x28 / sp + 0x2C, and the virtual's two words must equal the block's
// + 0x28 / + 0x2C. Returns 1 when every check holds, 0 otherwise (v0 = a0 = the answer).
void func_08B144F0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 argument = ctx.gpr[5];
    GuestFrame frame(ctx, 0x1D0u);
    const u32 sp = frame.at(0u);
    const GuestResult identity = call_virtual_full(rt, ctx, object, 0x24u, {object});
    const auto failed = [&] {
        ctx.gpr[4] = 0u;
        ctx.gpr[2] = 0u;
    };
    if (call_set(rt, ctx, 0x08B136A8u, {sp + 8u, argument, identity.v0, identity.v1}) == 0u) {
        failed();
        return;
    }
    const u32 name_block = sp + 0x120u;
    put(rt, sp + 0x124u, 0x80u);
    put(rt, sp + 0x120u, sp + 0x12Cu);
    put(rt, sp + 0x128u, 0u);
    put8(rt, sp + 0x12Cu, 0u);
    const u32 name = call_set(rt, ctx, 0x08B1262Cu, {name_block});
    call_set(rt, ctx, 0x08B23A70u, {name, 0x08CB4BF4u});
    const u32 status = call_set(rt, ctx, 0x08C7A848u, {word(rt, sp + 0x120u), sp + 0x48u});
    put(rt, sp, status);
    if (status != 0u) {
        failed();
        return;
    }
    const u32 length = word(rt, sp + 0x54u);
    if (static_cast<s32>(length) <= 0) {
        if (length != 0u || word(rt, sp + 0x50u) < 0x40u) {
            failed();
            return;
        }
    }
    const u32 again = call_set(rt, ctx, 0x08B1262Cu, {name_block});
    call_set(rt, ctx, 0x08B23A70u, {again, 0x08CB4BE4u});
    const u32 block = (sp + 0xDFu) & ~((1u << 6u) - 1u);
    // a1 is not set here: it keeps what 0x08B23A70 left in it, as in the original.
    const u32 read = call_set(rt, ctx, 0x08B33F44u,
                              {word(rt, sp + 0x120u), ctx.gpr[5], 0u, 0u, block, 0x40u, sp});
    if (static_cast<s32>(word(rt, sp)) < 0 || read != 0x40u) {
        failed();
        return;
    }
    u32 key = 0xCCu;
    for (u32 i = 0; i < 0x40u; ++i) {
        key ^= byte_u(rt, block + i);
        put8(rt, block + i, key);
    }
    call_set(rt, ctx, 0x08B13DC8u, {0u, block, 0x40u});
    u32 crc = 0u;
    for (u32 i = 0; i < 0x40u; ++i) {
        crc = (crc << 8) ^ word(rt, 0x08CD7EC8u + ((byte_u(rt, block + i) ^ (crc >> 24)) << 2));
    }
    if (crc != 0u) {
        failed();
        return;
    }
    if (call_set(rt, ctx, 0x08B36170u, {sp + 8u, block, 0x10u}) != 0u) {
        failed();
        return;
    }
    if (call_set(rt, ctx, 0x08B36170u, {sp + 0x18u, block + 0x10u, 0x10u}) != 0u) {
        failed();
        return;
    }
    if (word(rt, sp + 0x28u) != word(rt, block + 0x20u) || word(rt, sp + 0x2Cu) != word(rt, block + 0x24u)) {
        failed();
        return;
    }
    const u32 expected_v0 = word(rt, block + 0x28u);
    const u32 expected_v1 = word(rt, block + 0x2Cu);
    const GuestResult now = call_virtual_full(rt, ctx, object, 0x24u, {object});
    const bool same = now.v0 == expected_v0 && now.v1 == expected_v1;
    ctx.gpr[4] = same ? 1u : 0u;
    ctx.gpr[2] = ctx.gpr[4];
}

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

// 0x08B4235C (a0 = the object, a1 = a 0x18-byte setup block): starts the object's job. Already started (byte + 0xAD
// set) answers 0 at once; otherwise it locks + 0x12C, runs 0x08B084A8 / 0x08B3FF98, stores the block's halfword + 2
// (0x20 when zero) at + 0x934, releases the old + 0xB0 through its first virtual and 0x08B2CE7C, stores
// 0x08B404C8's answer at + 0xC8, sets the buffer at + 0xCC from the block at + 0xCE0 (0x20000) with 0x08B2C8A0, takes
// the two 0x10-byte records 0x08B2CB18 finds for 0x648 / 0x4950 (0x08B3E900 / 0x08B47588 initialise them) and asks
// the second one through its virtuals + 8 (with + 0xCC), + 0x28 / + 0x30 (the block's bytes + 0x10 / + 0x11) and + 0x5C
// (0x4E9D), then 0x08B40080, the halfword + 0xB4 (the block's, or 0x4E20), 0x08B3FA98 and the + 0x40 virtual (the block
// and the frame). A positive answer sets byte + 0xAD, runs 0x08B36018 on + 0x990 and 0x08B3F7CC on + 0xBB8 and
// answers 1; any refusal answers 0 after the object's + 0x14 virtual. Both exits unlock + 0x12C. v0 = 1 or 0.

// 0x08AE8FAC (a0 = the node, f12 = a level): walks the sibling chain at node + 0x1C (only while the next node's + 8
// word is not negative) and, for every node 0x08AE8EAC reports with (flags & 0x11) == 1, ORs (flags & 0x160) into the
// caller's word at + 0xC and pushes two transforms with 0x08AE86F8 / 0x08AE87F8 — the level as f12, or the level
// times the node's halfword at + 0x70 quantised by 1/4096 when its halfword + 0x5E has bit 10 set. It then builds the
// key in the frame through 0x08AD8E24 / 0x08AD8E84 / 0x08AE8874 and runs 0x08AE8A1C when the key or one of the two
// masks at + 0x98 / + 0x9C (shifted by the node's signed byte + 0xB) asks for it, plus 0x08AE8D50 for the key's second
// bit set or the second mask, then clears the node's + 0x5C halfword. A node whose key needs neither goes through
// 0x08AE87C4 first and only then builds it. Every other node is handed to 0x08AE740C.

// 0x08C5F1C8 (a1 = a {word, byte} pair, a2 = the holder, t0 / t1 / t2 = three more arguments; a0 and a3 are not
// read): looks the type 0x08D77478 up in the holder's container at + 0x6C (0x08B5C2B0 gives the index) and, when it
// is there, builds a four-byte key in the frame for that element with 0x08B61010 (element, 0x90-byte scratch block,
// 0x80, key, t0) and 0x08B35F60, then either answers the pair's byte (+4) or asks the pair's own virtual + 0x30
// whether the answer equals the length. The key's first byte is the state's + 0x42 (or the + 0x18 virtual with 0x25
// when + 0x1C is clear, after the + 0x1C virtual filled it with a 0..0xFF pattern verified by 0x08B36170); the next two
// are t1 / t2, or t2 / t1 with a zero in between, and the last is zero. Returns the pair's word in v0 and the byte the
// frame holds at + 8 in v1 (the pair's byte when it is not zero, else whether the lengths differed).

} // namespace

// v0 is compared for the Word ones, both halves for the pair 0x08C5F1C8 returns.
#define NEW205(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_205_p9::name, gt::ReturnKind::kind)
NEW205(0x08B144F0u, func_08B144F0, Word);

} // namespace new_batch_main_205_p9
} // namespace gt::game
