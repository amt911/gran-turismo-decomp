// 0x08BDF848: decompiled from the asm (tools.disasm); see the comment above the function for what it does.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BDF848 {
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
s32 sar(s32 value, unsigned bits) { return static_cast<s32>(value >> bits); }
// `mult` + `mflo`: the low 32 bits of the signed product (the element count from a byte distance: * 0xB6DB6DB7, i.e. / 28).
u32 mult_low(s32 a, s32 b) { return static_cast<u32>(static_cast<std::int64_t>(a) * static_cast<std::int64_t>(b)); }


// --- 0x08BDF848 ---
// a0 = destination vector (begin/end/capacity at +0/+4/+8, 0x1C-byte elements), a1 = source: copy-assigns the source
// onto the destination, allocating a fresh buffer when the destination's capacity is shorter than the source and
// copy-assigning in place otherwise. A count is the compiler's `sra 2` and 0xB6DB6DB7 multiply's low word. v0 = a0.
void copy_element(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    // The first word is stored before the calls (the asm's `jal` delay slot), then the two sub-objects are copied.
    put(rt, destination, word(rt, source));
    call(rt, ctx, 0x08BDDFDCu, {destination + 4u, source + 4u});
    call(rt, ctx, 0x08BDEC3Cu, {destination + 0x10u, source + 0x10u});
}
} // namespace
} // namespace big_08BDF848
} // namespace gt::game

