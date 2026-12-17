// Big function 0x08BE6CC4 (a0 = begin, a1 = end, a2 = destination): copies the 0x28-byte records [a0, a1) to the
// destination (a null destination slot is skipped but still advanced): the words at +4 / +8 and the floats at +0xC..+0x1C
// first, then the floats at +0x24 / +0x20 (read after those stores, as the original does), the class's vtable
// 0x08CCE6E0 at +0 and the two floats at +0x20 / +0x24. v0 = the destination after the last record (a2 when empty).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BE6CC4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

// A guest `jal` with its argument registers set as the original sets them (a0 in order); afterwards v0 / v1 / f0
// are the callee's.
GuestResult call_set(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    unsigned reg = 4u;
    for (const u32 argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    const GuestResult result = call_guest(rt, ctx, address, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_08BE6CC4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kRecord = 0x28u;
    constexpr u32 kVtable = 0x08CCE6E0u;
    u32 source = ctx.gpr[4];
    const u32 end = ctx.gpr[5];
    u32 out = ctx.gpr[6];
    if (source == end) {
        ctx.gpr[2] = out;
        return;
    }
    for (;;) {
        if (out != 0u) {
            const u32 word_4 = word(rt, source + 0x4u);
            const u32 word_8 = word(rt, source + 0x8u);
            const u32 words_c_to_1c[5] = {word(rt, source + 0xCu), word(rt, source + 0x10u), word(rt, source + 0x14u),
                                          word(rt, source + 0x18u), word(rt, source + 0x1Cu)};
            put(rt, out + 0x4u, word_4);
            put(rt, out + 0x8u, word_8);
            for (u32 i = 0u; i < 5u; ++i) put(rt, out + 0xCu + 4u * i, words_c_to_1c[i]);
            const u32 tail_24 = word(rt, source + 0x24u);
            const u32 tail_20 = word(rt, source + 0x20u);
            put(rt, out, kVtable);
            put(rt, out + 0x20u, tail_20);
            put(rt, out + 0x24u, tail_24);
        }
        source += kRecord;
        out += kRecord;
        if (source == end) break;
    }
    ctx.gpr[2] = out;
}

}  // namespace
}  // namespace big_08BE6CC4
}  // namespace gt::game

GT_DECOMP(0x08BE6CC4u, gt::game::big_08BE6CC4::func_08BE6CC4, gt::ReturnKind::Word);
