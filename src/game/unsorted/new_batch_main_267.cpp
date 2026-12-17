// Main-session batch 267, drafted from `tools.disasm` (no gate run by the writer: these are unverified drafts).
//
// 0x08B24DF8 builds a code table from an array of code lengths (one byte per position, 0..16): the 17 entries at fp+0
// group the positions by length and `out` receives 4-byte entries {u16 value; u8 extra; u8 bits}. 0x08ACDEF0 opens
// a PSMF movie (a player object, its file and its Sony decoder/ring buffer), 0x0890A188 is the constructor of a
// reference-counted holder around a frame and a stream, and 0x08C6500C renders a table entry (the four code bytes at
// entry+0x30 or +0x34 select appends) into two temporary strings and the output object.
//
// Input shapes for the synthetic generator live in /tmp/claude-1000/shapes_main267.txt (config/synth_shapes.txt is the
// pinned copy a verdict run would use).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_267 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call_set(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    // The argument registers the original sets before the `jal` (a0-a3, t0-t3 in order) also stay in the context, so a
    // later call that leaves one alone hands the callee the same leftover the original does.
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// A `lw v1, 0(object); lw v0, slot(v1); jalr v0` call: v1 holds the vtable and v0 the target, as the original leaves
// them for the callee (a callee that never writes v0 answers its own address).
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline s32 signed_of(u32 value) { return static_cast<std::int32_t>(value); }
inline u32 sign_byte(u32 value) { return static_cast<u32>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }

// The bit-reversal step of the code tables: the block at 0x08B25130 and the one at 0x08B25288 differ only in the
// registers they use. `code ^= bit` first, then shift `bit` right, xoring it into `code` again while the new bit is set.
inline u32 reverse_code(u32 code, u32 &bit) {
    code ^= bit;
    for (;;) {
        bit >>= 1;
        if ((code & bit) == 0u) break;
        code ^= bit;
    }
    return code;
}

// 0x08B24DF8 (a0 = the table it fills, a1 = a size limit, a2 = the code lengths, a3 = how many, t0 = a bit ceiling,
// t1 = an optional u32 per position, t2 = the index of position 0 in that array) -> the code count, -1 when the
// limit is too small.
//
// The 17 entries at fp+0 group the positions by code length: [0] A = head, [2] B = tail, [4] C = previous position,
// [6] D = base index, [8] E = level bit, [A] F = next index, [C] G = count left, [E] H = first position of the run.
// A length above 16 indexes past the 17 entries into the frame's own words (0x110..0x12C), as the original does: those
// words are read and written through guest memory here, so the aliasing is reproduced rather than modelled.

// 0x08ACDEF0 (player = a0, path = a1, mode = a2) -> 1 when the PSMF movie was opened (also when its file does not
// open), else the result of 0x08ACDD14(player) after the teardown. Opens player+0x40, reads the 0x800-byte PSMF header
// and hands it to the Sony PSMF decoder stubs; the decoder memory (0x310 / 0x314), the ring buffer (0x240 / 0x244 /
// 0x308 / 0x30C) and the parsed stream table (0x2C8, sizes at 0x320 / 0x324) are set up, then one video stream (type 0,
// at most one) and one audio stream (type 1 or 2, at most one) get their 0x40-byte slot at 0x248 + 0x40 n and their
// record (video at 0x3E4, 0xEC bytes; audio at 0x4CC, 0xF0 bytes). 0x328 / 0x32C = the stream counts, 0x161 / 0x162
// the "opened" flags.

// 0x0890A188 builds a reference-counted holder: a new 0x16C-byte object (vtable 0x08CC5588 at +0, a state object at
// +4 with vtable 0x08BD8780 at +0x30), the frame pointer t1's object at +0x38, t2's refcounted object at +0x3C, a0 at
// +0x40, the four words of a1 (two of them refcounted, at +0x44..0x50), 0x08B93CD8(dest = +0x54, a2, sp) and a3 at
// +0x58; with t0 & 0xFF set, 0x0890AD68(+0x5C, +0x6C, +0x54) fills +0x68. Then it makes a 0x14-byte reference object
// {vtable 0x08CC55C8, 1, 1, holder, frame} and ties it into the frame's smart pointers (0x08BD6600 / 0x08BD8780) before
// releasing the two temporary counts it took.

// 0x08C6500C (a0 unused, a1 = {u32 string; u8 flag}, a2 = the output object, a3 = a separator byte, t0 = a read
// cursor object) -> the string at fp+8 or the table entry, per the flag. Looks the entry for 0x08B5C2B0(0x08D77490) up
// in the table of word(a2+0x6C), creates it (0x44 bytes, vtable 0x08CDBAC8, 0x08C6304C / 0x08B5C2F8) when missing,
// then renders it: the four code bytes at entry+0x30 or entry+0x34 select appends through the table at 0x08CDBCB0, the
// temporary strings at fp+8 / fp+0xC are filled and released, and the result is padded to word(a2+8).

} // namespace
} // namespace new_batch_main_267
} // namespace gt::game

#define NEW267(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_267::name, gt::ReturnKind::kind)