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
void func_08BDF848(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 self = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    if (other == self) {
        ctx.gpr[2] = self;
        return;
    }
    const s32 magic = static_cast<s32>((0xB6DBu << 16) | 0x6DB7u);  // `lui` and `ori` into different registers
    const u32 capacity_count = mult_low(sar(static_cast<s32>(word(rt, self + 8u) - word(rt, self)), 2), magic);
    const u32 other_count = mult_low(sar(static_cast<s32>(word(rt, other + 4u) - word(rt, other)), 2), magic);
    if (capacity_count < other_count) {
        // Not enough room: construct the whole source in a fresh buffer and destroy the old one.
        const u32 other_begin = word(rt, other);
        const u32 other_end = word(rt, other + 4u);
        u32 bytes = 0u;
        u32 buffer = 0u;
        if (other_count != 0u) {
            bytes = (other_end - other_begin) & ~3u;
            buffer = call(rt, ctx, 0x08B35DA0u, {bytes});
        }
        call(rt, ctx, 0x08BDEAD8u, {other_begin, other_end, buffer, frame.at(0x00u)});
        call(rt, ctx, 0x08BDD7D8u, {word(rt, self), word(rt, self + 4u), frame.at(0x03u)});
        const u32 old = word(rt, self);  // read again: the destroy call may have written it
        if (old != 0u) call(rt, ctx, 0x08B35254u, {old});
        put(rt, self + 8u, buffer + bytes);
        put(rt, self, buffer);
        put(rt, self + 4u, word(rt, self) + bytes);
        ctx.gpr[2] = self;
        return;
    }
    // In place: the elements the two vectors share are copy-assigned from the source's start.
    const u32 in_use = mult_low(sar(static_cast<s32>(word(rt, self + 4u) - word(rt, self)), 2), magic);
    u32 target = word(rt, self);
    const u32 shared = in_use < other_count ? in_use : other_count;
    u32 source = word(rt, other);
    for (s32 copied = 0; copied < static_cast<s32>(shared); ++copied) {
        copy_element(rt, ctx, target, source);
        source += 0x1Cu;
        target += 0x1Cu;
    }
    if (in_use < other_count) {
        // The source has more elements: construct its remainder after the ones just assigned.
        const u32 destination = word(rt, other) + ((word(rt, self + 4u) - word(rt, self)) & ~3u);
        call(rt, ctx, 0x08BDEAD8u, {destination, word(rt, other + 4u), word(rt, self + 4u), frame.at(0x01u)});
    } else {
        // The source is not longer: destroy whatever the destination held beyond it.
        call(rt, ctx, 0x08BDDCC8u, {target, word(rt, self + 4u), frame.at(0x02u)});
    }
    put(rt, self + 4u, word(rt, self) + 0x1Cu * other_count);
    ctx.gpr[2] = self;
}

} // namespace
} // namespace big_08BDF848
} // namespace gt::game

GT_DECOMP(0x08BDF848u, gt::game::big_08BDF848::func_08BDF848, gt::ReturnKind::Word);
