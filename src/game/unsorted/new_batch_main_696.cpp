// New batch main 696 (main session): functions the extra seeds made emittable, hand-written as structured C from
// `tools.disasm`. Draft only — not yet through the differential gate. No names: none has evidence.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_696 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;
using u16 = std::uint16_t;

// A guest call; afterwards `v0` holds its result, as after the original's `jal`.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// The same, keeping v0 / v1 / f0 as the callee left them (a caller that reads v1 or $f0 after the call).
GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                      std::initializer_list<float> floats = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// A call with float arguments ($f12-$f15); its float result ($f0).
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats = {}) {
    return call_keep(rt, ctx, target, arguments, floats).f0;
}

// The two-word result of a function returning a small struct in v0 / v1.
struct Words {
    u32 first;
    u32 second;
};
Words call_words(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_keep(rt, ctx, target, arguments);
    return Words{result.v0, result.v1};
}

// The callee-saved registers a body keeps state in (s0 onwards): the original puts the caller's back on every exit.
template <unsigned Count>
struct SavedS {
    AllegrexContext &ctx;
    u32 saved[Count];
    explicit SavedS(AllegrexContext &c) : ctx(c) {
        for (unsigned i = 0u; i < Count; ++i) saved[i] = c.gpr[16u + i];
    }
    ~SavedS() {
        for (unsigned i = 0u; i < Count; ++i) ctx.gpr[16u + i] = saved[i];
    }
    SavedS(const SavedS &) = delete;
    SavedS &operator=(const SavedS &) = delete;
};
// $fp, which some prologues save too.
struct SavedFp {
    AllegrexContext &ctx;
    u32 saved;
    explicit SavedFp(AllegrexContext &c) : ctx(c), saved(c.gpr[30]) {}
    ~SavedFp() { ctx.gpr[30] = saved; }
    SavedFp(const SavedFp &) = delete;
    SavedFp &operator=(const SavedFp &) = delete;
};

// ---------------------------------------------------------------------------------------------------------------
// 0x089164E8 (a0 = object, a1 = a 4-row matrix to fill, f12 = a scale): builds two anchors through 0x088D32E0 (the
// second at scale + 1), a basis from their cross product (0x08B4A8D4), the up vector, the normalised anchor
// (0x08B4A744 reads the length, 0x08B4A6A0 scales), a second cross (0x08B4A82C), then a matrix whose rows are the
// cross product, the up vector, the normalised anchor and the first anchor (w = 1). Finally the four corner rows
// (0.5 / 0.2 / -0.5 / 1.2, w = 1) at a1 are transformed in place by that matrix through 0x08B4A774.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B62A04 (a0 = a container header, a1 = argument passed to every virtual, a2 = an offset table or null,
// a3 = a small state record at +0 / +4 / +8 / +0xC): walks the container's entries backwards. Each entry is a word
// of flags at +0xC of the entry and an object at +0x10; the flags' bit 1 (or the container flag's bit 0) decides
// whether the object's virtual at +0x18 is asked, the callee fills the four words at sp, and the state record's
// fields are updated from them. Audio-like update: the exits are 1 (busy) or whether +4 of the record is set.

// ---------------------------------------------------------------------------------------------------------------
// 0x08B6D284 (a0:a1 = a double, a2:a3 = another, t0 = a flag): a chain of 64-bit operations. A magnitude at or below
// 0x3E3FFFFF asks 0x08B71DC8 first; a non-zero answer (and the > case always) runs the 0x08B71394 / 0x08B712B0 /
// 0x08B71328 chain with the 64-bit constants at 0x08CB68A0..0x08CB68D4; t0 == 0 takes a shorter chain. v0:v1 is the
// 64-bit result (the inputs themselves on the early exit).

// ---------------------------------------------------------------------------------------------------------------
// 0x088C0DCC (a0 = object, a1/a2/a3 = flags, f12/f13 = angles): classifies by the mode byte at *(a0+0x24)+0xF. Mode 1
// and 2 compare the angles with the float at *(a0+8)+0x6C4; any other mode compares f13 <= f12 and the flags, and the
// long path asks the virtual at *(*(a0+0x1C))+0x18, computes an angle through 0x088DF13C / 0x088BC0C4 / 0x0893C60C
// and tests its magnitude against 0.2778 and 1.0472. v0 = the mode, or 0 / 1 / 2 as the tests decide.

} // namespace
} // namespace new_batch_main_696
} // namespace gt::game

#define NEW696(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_696::name, gt::ReturnKind::kind)
