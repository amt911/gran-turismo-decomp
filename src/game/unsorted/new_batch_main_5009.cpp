
// ===== merged from draft batch 205 (mergedrafts.sh) =====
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
#define NEW205(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_205::name, gt::ReturnKind::kind)

} // namespace new_batch_main_205
} // namespace gt::game

// ===== merged from draft batch 206 (mergedrafts.sh) =====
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
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline u32 bswap32(u32 value) { return __builtin_bswap32(value); }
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

// --- func_08C2B54C ---
// 0x08C2B54C (a0 = a vector, a1 = another vector): the libstdc++ vector<12-byte element>::operator=(const vector&) —
// returns a0. An element is {refcounted word +0, word +4, refcounted word +8}; the copy assignment of an element is
// func_08A6A23C for the first member and func_08A5BAD8 for the second (skipped when it is the same member). With room
// the first min(n, size) elements are assigned and the surplus destroyed (func_08C2B500), or the size elements are
// assigned and the rest copy-constructed from the source's tail (func_08C2AED8); without room a block of the source's
// size is made (func_08A5BC20(bytes, 4)), the source copy-constructed into it, the old range destroyed
// (func_08C2AE8C) and freed (func_08A5BC54), and begin / capacity become the block and its end. self->+4 = self->+0 +
// n * 12.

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

// --- func_089E0B3C ---
// 0x089E0B3C (a0 = an object, a1 = a value object, a2 = a mode): with a zero mode nothing happens. The object's state
// (func_08A06EC8) picks the shape. State 1: the value's slot 0x108 is called with func_08A06E94(a0, 0)'s answer, then
// with flag 0x20 set, flag 0x40 clear, or |a0->+0x11C| at least 1.1920929e-07 the detail call func_089E0768 runs with
// no matrix (a3 = 0) and mode = (a0->+0x1A0 >> 6) & 3; otherwise func_089A8B20(a1, a1) gives a vector whose |+4| and
// |+0xC| are compared the same way, the last case being func_089E02C4(a0, a1, a2, mode). State 4: a frame 4x4 identity
// (func_089641C4 from func_08A06E94(a0, 0..3)) is passed to func_089E0768 as a3, with mode as t0. (On the one path
// where the asm jumps into the detail call past `a0 = a0`, a0 is the virtual callee's leftover — modelled as ctx.gpr[4].)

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

// --- func_0890265C ---
// 0x0890265C (a0 = an animation record, a1 = a key, a2 = a cursor struct {index +0, +4}): the cursor's +4 index, when
// it is positive, selects the frame range: through the table at +0x90 and its pairs of signed halfwords at +8 / +0xA
// when a0 + 0x8C and a0 + 0x90 are set, else the packed word at a0 + index + 4 (start = >> 16, end = start + low half).
// A cursor at 0 asks func_08902554(a0, frame, a1) for it instead (returning 0.0f when that fails) and writes it back.
// Over the range, each pair of frames (40-byte records from a0 + 0x58, index halves from a0 + 0x60) is measured by
// func_08905594 twice (word 0..0xC and 0xC..0x18 of both): the answer's |frame + 8| is compared with the best so far
// (1.4e38 first), and the better one blends the frames' words +0x24 across the wrap at a0 + 0x14 by frame + 0
// (subtracting the wrap when it exceeds it). f0 = the best blend (0.0 when no pair qualifies).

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

} // namespace
} // namespace new_batch_206
} // namespace gt::game

#define NEW206(address, name, kind) GT_DECOMP(address, gt::game::new_batch_206::name, gt::ReturnKind::kind)

// ===== merged from draft batch 207 (mergedrafts.sh) =====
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
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address (hot_common's rule).
GuestResult call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset, std::initializer_list<u32> arguments,
                         std::initializer_list<float> float_arguments) {
    return call_indirect(rt, ctx, word(rt, word(rt, object) + offset), arguments, float_arguments);
}

inline u32 half_u(Runtime &rt, u32 address) { return rt.memory().load16(address); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<s32>(value); }
inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }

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

// ---- 0x08AC3BA8 (a0 = state object): the state-machine step. 0x08AC2EDC(sp) builds the 0x180-byte block at sp; every
// round 0x08B2DE00() reports whether to wait (0x08B2E2B8(1000000) and round again), and a nonzero byte at a0+5 ends the
// step through 0x08AC2F54(sp). Otherwise the command word at a0+8 is cleared to -1 and dispatched (0..5:
// 0 = 0x08AC2EEC(sp) + state 0; 1 = keep state 1, else state = sp+0xC, call 0x08AC391C(a0) unless state was 2, then the
// shared block; 2 = 0x08AC2F5C(sp) + state 2; 3 = 0x08AC2EEC(sp), 0x08AC391C(a0), state = sp+0xC, shared block;
// 4 = nothing; 5 = 0x08AC2F90(sp; f12 = float(a0+0x10)), state 3). The shared block: 0x08AC3A98(a0, state, 0x180) is 0
// -> state 1, else 0x08AC338C(sp, state, 0; f12 = 0, f13 = float(a0+0xC)) and state 1. Then 0x08AC2FE0(sp): when 0,
// state 1 does 0x08AC2EEC(sp), 0x08AC391C(a0) and either 0x08B2E2B8(1000000) or the shared 0x08AC3A98 / 0x08AC338C
// pair, and state 3 does 0x08AC2EEC(sp) + state 0; when not 0 and float(a0+0xC) changed, 0x08AC2FB8(sp; f12 = the new
// value). Every round ends with 0x08B2E2B8(50000).

// ---- 0x08BB2B00 (a0 = holder with the slot array end at +4, a1 = the slot array to store, a2 = the source array): the
// assign-and-release pair for `count = (word(a0+4) - a2) / 4` entries. For each entry: the new node's use count (+0x10)
// goes up, the slot takes it, and when the old node's count reaches 0 it is destroyed - its word at +0xC unlinked from
// the list at +0xC (count +0x1C going down), the word at +0xC cleared, 0x08BB1FF0(node), then the two holder objects of
// the block 0x08BB1F48() (+0x34 rebuilt through 0x08BB1D0C(object, +0x28, sp+4, 0x08BB1B40) with the wanted type 4 and
// then 0x14) are unlinked and the node released. Then 0x08BB24B0(a1, word(a0+4), sp) and word(a0+4) -= (a2 - a1) & ~3;
// v0 = a1.

// ---- 0x08C496A4 (a0 = first, a1 = last, a2 = depth, a3 = comparator words): the introsort loop over a range of halfword
// indices [first, last) ordered by a float key. comp points at two words copied to sp[0] / sp[4] (the callees get sp);
// the key of the index h (a signed halfword) is the float at (*word(comp+4)) + 240 * h + 4 * word(comp) + 0x98. A range
// of fewer than 17 elements returns v0 = last - first. Otherwise, with remaining = depth and round = 0: when round
// reaches depth the heap fallback 0x08C49524(first, last, last, sp) ends it (v0 = its result); else remaining -= 1, the
// pivot is the median of the keys of first, mid = first + ((n + (n >> 31)) & ~1) and last - 2, p = 0x08C491E4(first,
// last, pivot, sp) partitions, 0x08C496A4(p, last, remaining, sp) sorts the upper part, last = p, round += 1 and the
// loop goes on while the lower part has 17 or more elements (v0 = 1 at that exit).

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

// ===== merged from draft batch 208 (mergedrafts.sh) =====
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
// 0x089B06B0: rebuild the two records of an object under the library lock
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// If the lock 0x08CF4A04 cannot be taken (0x08B3453C answers 0) nothing happens and v0 = 0. Otherwise the two lookups of the
// object (0x089AA5A0 and 0x089AA5FC) are made, each released again through 0x08A5BA08 when it answered non-zero. A lookup counts
// as valid when it is non-zero and its word at +4 is non-zero. Only when the two valid ones DIFFER does the function publish: for
// each valid side a 0x24-byte record is allocated (0x08A5BC20), constructed with (object, side) (0x08965984), given the vtable
// (0x08CC99B8 for the first lookup, 0x08CC76D8 for the second) and published through 0x089FF120 (a handle built on the frame at
// sp + 4 / sp whose first word holds the record) whose address then goes to 0x0897783C together with word(self + 0x14) - the
// announcement, re-read before the second record because the first construction may have changed it. Then both lookups are
// released (0x08A5B930) and the lock is left (0x08B3457C); v0 is that last call's.
// The asm's second copy of the "valid" test (0x089B0884: s1 = 0, then a 0x24-byte record constructed with a null side) is
// unreachable - it retests the condition that just brought control there - so it is not reproduced.

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08A7ED20: insert one record into the map at dest[0x10] from the tree node at word(a3)
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// a0 = the container, a1 = the value handed to the virtual insert, a2 = an argument of the slot-0x100 call, a3 = a pointer whose
// word is the source tree node. When that word is the pointer itself (the empty map's end node) the work is 0x08A7D1F8(container,
// a2) and the function returns its v0.
// Otherwise the node's payload at +8 becomes the key holder at sp + 8 (0x08B88F44), a temporary (0x08A5D438), a pair
// (0x08A69654(pair, key)) inserted with 0x08A7D5FC(container, temporary, pair) and the pair destroyed (0x08A69D68). When
// word(temporary) is zero the rest is skipped. Otherwise a hint holder at sp + 0x10 is made (0x08A76AA0), the temporary is
// dereferenced (its vtable slot 0x1C runs with (temporary, holder, a1)) and, when that holder is non-zero, the destination
// value is assigned (0x08A5BAD8(a1, word(holder)) unless a1 IS the holder), the source node's string is released
// (0x08B60804 / 0x08B8542C) and its 0xC-byte block freed (0x08A5BC54), then the node the slot-0x100 call returns is filled: a
// 0xC-byte block (0x08A5BC20) whose +8 is a copy of the key (0x08B88F44) and whose head goes to 0x08B5C078(block, word(a3)). The
// hint holder is destroyed and the temporary too, and the key holder at sp + 8 is released at the end.
// v0 is the last callee's on every path (call_keep keeps it), which is why the registration below asks for Word.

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
// a0 = the offset added to a1 to reach the record (s2 = a1 + a0), a2 = the object asked for its record (0x089AAC8C; a zero
// answer leaves v0 = 0 and nothing else happens), a3 and t0 = the two signed integers of the distance. The record's +0x138 bit
// 0x20 picks k = 1 (bit set: s0 = 1, the divisor s1 = 8) or k = 2 (s0 = 2, s1 = 4).
// The length is sqrt(x * x + y * y) of the two integers as floats; 0 gives v0 = 0 at once. The angle is
// 0x08B66FBC(a2, f12 = t0 / length, f13 = a3 / length) (f13 takes a3, f12 takes t0) and the index
//     trunc((angle * 180 / pi + 180 + k * 22.5) / (k * 45))
// is kept in s5 (times k) only when it differs from s1 (8 for k = 1, 4 for k = 2): the `mult` in the branch's delay slot runs
// either way, `mflo` is only read on the path that keeps it. When the signed byte at +0x149 differs from s5 the counter byte at
// +0x148 is reset to 5; then it advances by trunc(length / 10) + 1 and, if the sign-extended byte is still below 10, the function
// answers 0 after storing s5 at +0x149.
// Otherwise 0x089AA95C(a2, sp + 8, sp + 0xC) gives two floats, a 0x40-byte block is allocated (0x08A5BC20), constructed by
// 0x089D6378(block, a2, record, 0x08CDE768 + 4 * s5, a1, 0, the two floats), given the vtable 0x08CC9758 and a zero byte at +0x3C,
// held in a smart pointer at sp + 4 (0x089D5E8C(sp + 4, sp)) and handed to the callback 0x0897783C(a0, sp + 4) - a0 is the
// function's own a0, which the epilogue never overwrites. The smart pointer is destroyed, the counter byte reset and v0 = 1.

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
void func_088BD6BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    const u32 scaling = ctx.gpr[7];
    const u32 term_argument = ctx.gpr[8];
    GuestFrame frame(ctx, 0x40u);
    const u32 inner = word(rt, holder + 4u);
    float weight = float_at(rt, record + 0x2Cu);  // f21, loaded in the delay slot of the first test
    const bool halve = inner != 0u && byte_s(rt, inner + 0x578u) != 0;
    const u32 table_object = word(rt, holder);
    if (byte_s(rt, table_object + 0x13E2u) != 0 || halve) weight = psp_mul(weight + 0.5f, 0.5f);
    const u32 direction = static_cast<u32>(byte_s(rt, object + 0x12u));  // s3
    const u32 mode0 = call_set(rt, ctx, 0x0894268Cu, {table_object, 0u, direction});
    const float mode0_head = float_at(rt, mode0);
    const float mode0_element = float_at(rt, mode0 + 4u * direction + 8u);
    const u32 mode2 = call_set(rt, ctx, 0x0894268Cu, {table_object, 2u, direction});
    const float mode2_head = float_at(rt, mode2);
    const float mode2_element = float_at(rt, mode2 + 4u * direction + 8u);
    const float first = psp_mul(mode0_element, mode0_head);                 // f20 = *(v1 + 8) * *(v0)
    const float second = psp_mul(mode2_element, mode2_head);                // f2 = *(s0 + 8) * *(v0)
    const float inverse = 1.0f - weight;
    const float blended = psp_mul(weight, first);
    const float other = psp_mul(inverse, second);
    const float scale = float_at(rt, word(rt, holder) + 0x1350u);
    float result = psp_mul(blended, scale) + psp_mul(other, scale);         // f20 = f20 * f1 + f0 * f1
    if (halve) result = psp_mul(result, 0.89999997615814209f);              // 0x3F666666
    const float tilt = float_at(rt, object + 0x18u);                        // f21
    // The bound at object + 0x20 is loaded into f12 in the delay slot of the first test, on both paths, and BOTH 0x08B498AC
    // calls get it in f12 (the asm never reloads f12), not the weight.
    const float bound = float_at(rt, object + 0x20u);                       // f12
    if (0.0f <= tilt) {
        if (bound < 0.0f) {
            (void)call_setf(rt, ctx, 0x08B498ACu, {frame.at(4u), frame.at(0u)}, {bound});
            const float low = fbits(word(rt, frame.at(0u)));
            const float high = fbits(word(rt, frame.at(4u)));
            result = psp_mul(result, low) + psp_mul(high, -9.8000001907348633f);  // 0xC11CCCCD
        }
        result = psp_mul(result, tilt);
    } else {
        if (0.0f < bound) {
            (void)call_setf(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {bound});
            const float low = fbits(word(rt, frame.at(4u)));
            const float high = fbits(word(rt, frame.at(0u)));
            result = psp_mul(result, low) + psp_mul(high, 9.8000001907348633f);   // 0x411CCCCD
        }
        result = psp_mul(result, -tilt);
    }
    const float object_scale = float_at(rt, scaling + 0x1ACu);   // f21
    if (0.0f < object_scale) {
        // 0x08B49D7C(f12 = the weight): sqrt of a non-negative argument, 0 otherwise (its `bc1fl` keeps f0 = 0).
        const float root = result < 0.0f ? 0.0f : std::sqrt(result);
        const float term = call_setf(rt, ctx, 0x088BB4B8u, {direction, scaling, term_argument}, {root}).f0;
        float factor = (1.0f - object_scale) + psp_mul(object_scale, term);
        if (factor < 0.10000000149011612f) factor = 0.10000000149011612f;  // 0x3DCCCCCD, the `bc1tl` delay slot
        result = psp_mul(result, factor);
    }
    ctx.fpr[0] = result;
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088616A8: the table update
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// self (a0). Nothing happens when 0x088DAA84(self[0x5AC]) answers zero. R = self + 0x608 + 7224 * self[0x3E78] (56 * 129) is a
// record of 0x1C38 bytes; u = 0x088D9C50(self[0x5AC], 0, R), and a non-zero u runs 0x08861538(self, R, u). Nothing more happens
// when the byte R[0x1C34] is zero. c = the signed halfword 0x088DA160(self[0x5AC]) is stored at R[0x1C32] and, when positive,
// R[0x1C2A + 2 * k] = 0x088DA170(self[0x5AC], k) for k below the re-read R[0x1C32].
// R[0x1C28] = 0, then for the n = 0x088D9F80(self[0x5AC]) slots j (entry j of 0xA8 bytes from R): when
// 0x088DC90C(self[0x5AC], j) is below 2 and the byte at R + 0xA8 * j + 0x102A is set, j is appended as a halfword at
// R[0x1C20 + 2 * R[0x1C28]] and R[0x1C28] += 1.
// The halfword list R[0x1C20, 0x1C20 + 2 * n) is then selection-sorted by the 64-bit key (high word at +0x24, low at +0x20) of the
// record R + 0x1018 + 168 * index: for i, with the pivot the entry i, every later entry whose key is below the pivot's is swapped
// in unless the byte R[0x1C35] equals that "below" answer (an equal key is never swapped).
// v0 = 0 on every exit (the `lbu` of the guard, and the sort's own `slt` on the way out).

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x089C9CE4: erase by key over the container at a0, with the out-parameter at a1
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// a0 = the container, a1 = the out-parameter (a smart pointer). 0x08A894C8(sp + 0xC, sp + 0x58) makes the iterator at sp + 0xC
// (a null one reports 0x08CA6674) and 0x08A8917C(it, a0, 1) asks whether the key is present: zero jumps straight to the fallback.
// Otherwise 0x08985F2C(sp + 0x20, sp + 0xC) fills the search record; a four-word iterator is built at sp + 0x10
// (0x08CCED90, 0x08D74FDC, -1, a1) and the record's virtual slot 8 runs with (sp + 0x20, sp + 0x10); the string at sp + 0x14 is
// released and 0x08CCD990 stored at sp + 0x10 instead.
//   - word(a1) == 0: nothing is erased and the fallback runs (the result stays 0);
//   - else when the byte at sp + 0x4C is zero: the result is 1 and nothing is erased;
//   - else 0x08AA46C4(sp + 0x10, a0), a key is made at sp + 8 (0x089C9C34; a null one reports 0x08CA63A0) and
//     0x089C8680(key, word(a1), sp + 0x10) erases; the key and the string at sp + 0x10 are released and the result is 1.
// Then the container's virtual slot 0x11C runs (a null container reports 0x08CA6674) and 0x08985FE4(sp + 0x20).
// The fallback: a default is made at sp + 4 (0x089BAC3C(sp + 4, 0x08CF6ED8)), assigned to the out-parameter
// (0x08A5BAD8(a1, word(sp + 4)) unless a1 IS sp + 4) and destroyed, and the result becomes 0. At the end the iterator at sp + 0xC
// is destroyed (the delay slot of the jump to the epilogue sets s0 = sp + 4, unused afterwards) and v0 is the result.

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x08A7A3D4: the copy of a map tree
// ---------------------------------------------------------------------------------------------------------------------------------------------------
// dest (a0), source (a1): copies the map `source` (its tree object at source[0x10]: a header whose end node is header + 4 and whose
// first node is header[0xC]; a node: key at +0x10, value cell at +0x14) into a new tree object 0x08A5BC20(0x240, 4) = dest[0x10]
// ({[4], [8] = 0, [0xC] = [0x10] = header + 4, [0x14] = 0}). Nothing happens (v0 as it was) when source is null or
// source[0x10] is 0.
// For each source node n in order (0x08B5F100 steps): k = n + 0x10; h = 0x08C25AF4(dest tree, k) is the insertion hint; the node is
// inserted with 0x08C25E64(tree, h, key holder) when h is the end node or n[0x10] < h[0x10] (unsigned), the key holder being
// sp + 0x18 (0x08A6972C(sp + 0x18, k), a pair 0x08A76AA0(sp + 4) / 0x08A76ABC(sp + 0x1C, sp + 4) around it) when k[4] is non-zero
// and sp + 0x10 (pair sp + 0 / sp + 0x14) when it is zero; the value cell of the node found or inserted (+0x14) is assigned
// n[0x14] (a copy 0x08A77444(sp + 0xC, n[0x14]); null reports 0x08CB0E38 first) in the first case and an empty holder
// (0x08A76AA0(sp + 8)) in the second, with 0x08A5BAD8 unless it is the source itself. v0 = source header + 4 (the loop test's) when
// it ends.
} // namespace
} // namespace new_batch_main_208
} // namespace gt::game

// The return kinds: the two Adhoc natives leave the last callee's v0 (the `addiu v0, 1` at their top never survives the pair
// constructor), so they ask for Void; every other function's v0 / f0 is modelled exactly as the asm leaves it.
#define NEW208(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_208::name, gt::ReturnKind::kind)
NEW208(0x088BD6BCu, func_088BD6BC, Float);  // f0 = the weight
