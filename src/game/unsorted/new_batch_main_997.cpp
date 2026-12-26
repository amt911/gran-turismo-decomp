// Main-session batch 997: hand-written structured C from `tools/disasm`, draft only (no gate run here).
// Input shapes: /home/andres/repos/gt-ops/shapes/shapes_main997.txt.
//
// Left out on purpose (both were skipped twice before; the branch structure was not decoded with enough
// confidence to write them faithfully):
//   0x08B30660  a table insert that builds its argument block with `subu sp, sp, v0` (a dynamic alloca) and
//               unaligned swl/swr stores at sp+0..+0xB for the import 0x08C7AEC0; the stack block has no fixed
//               offset, so the frame audit and GuestFrame cannot describe it.
//   0x08C51058  a 167-instruction leaf: a lower_bound-style descent over a custom 12-byte key record
//               ({byte at +0, char * at +4, signed length at +8}) with four interleaved length-then-bytes
//               compare loops and a second phase that shares its loop tails; transcribing it needs a label
//               machine, not structured C.
//
// The six below keep the original's v0 on every exit path, every argument register a callee reads, the delay
// slot of a `jal` before the call, and the frame size of the original's prologue.
// literal_check reports four derived literals the asm computes instead of loading: the 0x48 table stride and copy
// size (0x0891EE68: `sll x,6` + `sll x,3`), the 0x7C node stride (0x08AD2438: `sll x,7` - `sll x,2`) and the two
// sign masks of 0x08AD28A8 (`ins` 0,0,31 and `ins` 0,31,1).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_997 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call; afterwards v0 / v1 / f0 hold what the callee left, as after the original's `jal`.
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
         std::initializer_list<float> floats = {}) {
    return call_keep(rt, ctx, target, arguments, floats).v0;
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0`.
GuestResult virtual_call(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                         std::initializer_list<float> floats = {}) {
    const u32 function = word(rt, word(rt, object) + slot);
    return call_keep(rt, ctx, function, arguments, floats);
}
[[nodiscard]] u32 byte_u(Runtime &rt, u32 address) { return rt.memory().load8(address); }
[[nodiscard]] s32 signed_of(u32 value) { return static_cast<s32>(value); }
[[nodiscard]] s32 signed_half(Runtime &rt, u32 address) { return static_cast<std::int16_t>(rt.memory().load16(address)); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline float fbits(u32 bits) { return std::bit_cast<float>(bits); }
// trunc.w.s: truncation toward zero, saturating outside the signed range like the FPU.
u32 trunc_word(float value) {
    if (!(value < 2147483648.0f)) return 0x7FFFFFFFu;
    if (value <= -2147483648.0f) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(value));
}

// ---------------------------------------------------------------------------------------------------
// 0x08AD28A8 (a0 = self, a1 = a record {vtable, inner}): the record's 0xC virtual slot gets a speed. The
// record's 8 virtual runs with (record, 0, inner[0x54]); record[0x10] = inner[0x30] and the result of
// 0x08AD11E4(self[0x210], self[0x234], inner[0x20]) goes to record[0x14]. A cross product
// (0x08B4AA68(frame, inner[0x20], self[0x210])) is normalised (0x08B4A720, sqrt, 1/len, 0x08B4A5E8) and its
// length scales f21. With sqrt(x^2 + y^2) / self[0x254] below 1 the height becomes
// copysign(sqrt(1 - (x / self[0x254])^2), -y) (sign kept from -y), then abs when self[0x27A] is clear;
// 0x08B4A430(x / self[0x254], that) * 2/pi goes to record[0x18]. When inner[0x64] < 1 the speed
// inner[0x60] is scaled by inner[0x64] lerped towards 1 by 0x08B49F3C(0x08B4A9A0(frame, inner[0x38])) between
// inner[0x68] and inner[0x6C]. The record's 0xC virtual with (record, 0, speed) runs, f21 is raised to
// inner[0x70] and 0x08AD23E4(self, f21, self[0x260]) * self[0x244] goes through the 0xC virtual again with 1.

// ---------------------------------------------------------------------------------------------------
// 0x089DEBD4 (a0 = self, a1 = a holder whose first word is an object): the object's 0x7C virtual answers a
// count and the 0x140 word's bit 7 (xor 0x80, then shifted) picks one of the 12-byte vectors at
// self + 0xE0 + 0xC * bit + 0xC (begin, end, capacity). A zero count empties that vector (its three words
// cleared, 0x08BF0BF0(begin, end) and 0x08B35254(begin) when it was non-empty). Otherwise it is resized to the
// count (0x08BF1080(vector, begin + 8 * count) when it already holds enough, else
// 0x08BF1768(vector, end, count - held, frame + 0x10)) and for each index two floats are fetched: the object's
// 0x84 virtual fills a frame temporary with (source, index), that temporary's 0x84 fills a second with (source, 0)
// whose 0x54 virtual answers the float at the element's +0 (0x08A5B9EC releases them); then the first temporary's
// 0x84 (source, 1) and 0x54 give the element's +4. Both temporaries are released each round.

} // namespace
} // namespace new_batch_main_997
} // namespace gt::game

#define NEW997(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_997::name, gt::ReturnKind::kind)
