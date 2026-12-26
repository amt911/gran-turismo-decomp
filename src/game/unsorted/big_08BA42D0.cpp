// Big function 0x08BA42D0 (a0 = a pair {object word, control word}): builds two reference-counted temporaries with the
// allocator 0x08B62344: a 0x2C-byte block (through 0x088B1214) and a 0x68-byte one (through 0x088B0418, with the pair's
// words copied to the frame at sp + 0x10 / 0x14 and the control word's count incremented, and the 0x2C block at sp + 8),
// each with a 0x10-byte record {vtable, 1, 1, the block} handed to 0x08B8E380 / 0x08B97820; then 0x088B0C18 runs on the
// 0x68 block and the three records at sp + 4, sp + 0x14 and sp + 0xC are released. v0 is the last release's.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08BA42D0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// A reference-counted record release: the count at +4 drops by one and, when it was 1, the virtual at +8 runs (a0 = the
// record); then the count at +8 drops and the virtual at +0xC runs when that was 1 too. v0 is 1 when no virtual ran.
void release_record(Runtime &rt, AllegrexContext &ctx, u32 record) {
    if (record == 0u) return;
    const u32 first = word(rt, record + 4u);
    put(rt, record + 4u, first - 1u);
    ctx.gpr[2] = 1u;
    if (first != 1u) return;
    ctx.gpr[2] = word(rt, word(rt, record) + 8u);
    call(rt, ctx, ctx.gpr[2], {record});
    const u32 second = word(rt, record + 8u);
    put(rt, record + 8u, second - 1u);
    ctx.gpr[2] = 1u;
    if (second != 1u) return;
    ctx.gpr[2] = word(rt, word(rt, record) + 0xCu);
    call(rt, ctx, ctx.gpr[2], {record});
}

} // namespace

} // namespace big_08BA42D0
} // namespace gt::game

