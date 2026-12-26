// New batch main-1000 (main session draft, unverified): functions the gate compared and mismatched (or skipped).
// Hand-written structured C from `tools.disasm`; shapes in gt-ops/shapes/shapes_main1000.txt.
// Delay slots run before the branch/call they belong to; v0 is the original's on every exit path.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1000 {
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
// A guest call with float arguments (f12 upwards) and a float answer (f0); v0 / v1 / f0 end as the callee left them.
float call_f(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put16(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline float fbits(u32 bits) { return std::bit_cast<float>(bits); }
inline u32 bits_of(float value) { return std::bit_cast<u32>(value); }

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08B5FB4C (a0 = stream, a1 = buffer, a2 = size, a3 = delimiter, sign-extended): istream::getline. The sentry at
// 0x08C55FDC(sp, stream, 1) decides; without it the buffer is only terminated and the flags merged. With it the
// streambuf at word(stream + word(word(stream)-0xC) + 0x78) is drained: runs of 2+ go through 0x08B79998 (find the
// delimiter) + 0x08B79A88 (copy), single chars one at a time, the vtable's 0x24 underflow / 0x28 advance slots when
// the buffer is empty. The delimiter is consumed and counted, end of file sets bit 2, a full buffer without the
// delimiter bit 4; 0x08C54CFC(stream + offset, state | flags) merges them. v0 = the stream on every exit.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x088C686C (a1 = sampled object, a2 = state): keyframe lookup. a0 is not read. The object's vtable slot 0x14 answers the
// cycle length (f0); the state's +0x10 / +0x14 are the time inside it, wrapped into [0, length). 0x088C50B8 fills a range
// at sp+8 with 0x40-byte records read through 0x088C50C4, each with its key at +0x14; the segment holding the time is
// bisected and its fraction f20 set. Bit 0 of the state word interpolates +0x28 (+4) / +0x2C (+8) / +0x30 (+0xC), bit 2
// runs 0x08B4A430 (angle of the +4 / +8 delta) through 0x08B498AC into +0x34 = -sin, +0x38 = cos, +0x3C = 0, bit 1 copies
// the +0x38 / +0x3C pairs into +0x18..+0x24. v0 = the segment's start index, or -1 out of range.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08C23B9C (a0 = holder, a1 = destination container): builds a 0x34-byte helper over word(a0+8), its ranges at +0x24 and
// +0x18 walked as 12-byte records (element+8 handed to 0x08A5BAD8 with the destination's current element), then wraps
// the result through 0x08A61624 / 0x08A90BF4 and the string/word pair at sp+4 / sp+0x10 into a 0x1C-byte block that
// 0x08A76AB4 takes. The count each loop compares against is the low word of the record count times 0xAAAAAAAB, exactly
// as the two `mult` / `mflo` pairs compute it. v0 = the last release call's answer.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x08AC1B48 (a0 = self, a1 = flag byte): rebuilds self's record table. Bit 0 of a1 is written into bit 16 of the word at
// self+0x3C; when that bit is set the single record at word(self+0x34)[0] + word(self+0x30) goes through 0x08AC1934 and
// the four setters on self+4, then the half at self+0x3C becomes 1. Otherwise every entry of the table at word(self+0x34)
// (count = half at word(self+0x30)+0x10) is turned into a record at sp+0x10 and inserted, sorted by its first two words,
// into the vector at sp+4 (0x08C3C898 on a full vector); the vector's record count (low word of the count times
// 0xAAAAAAAB, masked to 16 bits) becomes self+0x3C, a 0x2C-byte block per record is built with 0x08AC263C and filled from
// the vector, and the vector is released with 0x08C3C840 / 0x08B35254. v0 = 1 on the first path, else the last release's.

// ---------------------------------------------------------------------------------------------------------------------------
// 0x089164E8 (a0 = source, a1 = matrix out, f12 = angle): builds a 4x4 road/banking frame. 0x088D32E0 fills two 3-float
// positions at sp+0xC and sp (the second with f12 = angle + 1); their cross product goes to sp+0x78, the two normalized
// vectors and the position form the 4x4 matrix at sp+0x90 (cross, vector at sp+0x58, vector at sp+0x48, position with
// w = 1), the matrix's four rows are set to (0.5, 0.2, 0, 1) / (-0.5, 0.2, 0, 1) / (-0.5, 1.2, 0, 1) / (0.5, 1.2, 0, 1)
// and each is transformed by that matrix with 0x08B4A774 in place. v0 = the last transform's answer.
} // namespace
} // namespace new_batch_main_1000
} // namespace gt::game

#define NEW1000(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1000::name, gt::ReturnKind::kind)
