// Main-session batch 25: functions the extra seeds made emittable, written by hand as structured C from `tools.disasm`.
// Draft only (no gate run here): each body keeps the original's v0 on every exit path, every argument register a callee reads,
// the delay slot of a `jal` before the call, and the frame size of the original's prologue.
// No names: none has evidence.
#include "gt/fpu.hpp"
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_25 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u64 = std::uint64_t;

s32 signed_of(u32 value) { return static_cast<s32>(value); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// The callee-saved registers a body keeps state in: the original restores them before it returns or tail-calls.
struct SavedRegs {
    AllegrexContext &ctx;
    u32 saved[8];
    u32 saved_fp;
    explicit SavedRegs(AllegrexContext &c) : ctx(c), saved_fp(c.gpr[30]) {
        for (unsigned i = 0u; i < 8u; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedRegs() {
        for (unsigned i = 0u; i < 8u; ++i) ctx.gpr[16u + i] = saved[i];
        ctx.gpr[30] = saved_fp;
    }
};

// 0x08B7E564: a strtol-shaped parser (a0 = where a bad input is reported, a1 = text, a2 = end-pointer out, a3 = base).
// Skips the table's whitespace class at 0x08C96BD9, takes one sign, resolves base 0 / 0x, then accumulates into a 64-bit
// result while it fits the 2^64-1 / base limit the two divide helpers return (quotient in v1:v0, remainder in v0), and
// returns the result in v1:v0 (negated for a leading '-'); a text with no digit returns -1 and stores '"' at *a0.

// MIPS `ins`: the `size` bits at `pos` of `base` replaced by the low bits of `value`.
u32 ins(u32 base, u32 value, unsigned pos, unsigned size) {
    const u32 mask = ((size >= 32u) ? 0xFFFFFFFFu : ((1u << size) - 1u)) << pos;
    return (base & ~mask) | ((value << pos) & mask);
}

// 0x088CD2FC (a0 = object, a1 = index): builds the normal/tangent frame of element `index` (stride 40 at +0x30) from its own
// floats and the next element's (index+1, or index-35 when that reaches 0x24), normalises both, and writes three vectors at
// +0x640, +0x64C and +0x658 of the 36-byte slot. The 0x46 element takes the other operand order. v0 = object + index * 40.

// 0x08C481C8 (a0 = first record, a1 = end, a2 = destination): copies the 0xF0-byte records from a0 up to (not including) a1
// into a2, stepping both by 0xF0; a null destination still walks the records. v0 = the destination after the last record.

// 0x088DF790 (a0 = object): resets the object's state — clears the byte and word flags, calls 088D5DF8(self+4) and stores its
// result at +0x59C, fills the 4-entry table at +0x77C (+0x20 each) and +0x780 (+0 each) with -1, calls 088DC1B8(self, 3), then
// per entry of 088D9F80(self): 088E8184 and 088E8CC0 on *(self+0xC0)+0x2F8*i, clears +0x2D0/+0x2D4 and stamps the index. Finally
// 088F89AC(*(self+0x14C)) when set, 088D9BBC(self, 0, 0), and a memset of *(self+0x644) with 0x340 zeros as a tail call.

// 0x088C7948 (a0 ignored, a1 = four vertices, a2 = flag): asks 08B5A668 for the two projection blocks in the frame, packs the
// alpha of the frame's 0x18 value (raw/8, 255 when it does not fit), takes 0x60 bytes from 08B550E0, spins, sets each vertex's
// w and calls 08B5A7F0 per vertex, fills the four 0x18-byte vertices (the second variant when the low byte of a2 is set), and
// submits them through 08B569A0 / 08B56510 / 08B555F8 / 08B556A0 / 08B55588 / 08B56940.

// 0x088C9918 (a0 ignored, a1 = four vertices, a2 = flag): the same sprite submission as 0x088C7948, with the alpha of the
// frame's 0x18 value scaled by 1/12 and the second vertex variant chosen when a2 is zero.

} // namespace
} // namespace new_batch_main_25
} // namespace gt::game

#define MAIN25(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_25::name, gt::ReturnKind::kind)
