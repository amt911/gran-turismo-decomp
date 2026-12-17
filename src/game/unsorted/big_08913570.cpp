// 0x08913570(self): the destructor of the 0x900-byte object func_08928E24 builds at self + 0. func_0891352C(self) first, then
// four 0x40-byte elements (self + 0x8C0 down to self + 0x800) released field by field (+0x34, +0x2C, +0x1C, +0xC), then the
// pointers +0x110, +0x108, +0x100, +0xF8, +0xF0, the two records' pointers +0xE8 and +0xE0, +0xD8, the four members at +0xB0,
// +0x8C, +0x68, +0x44 through 0x08AB9194, and +0x40 / +0x38; it ends in a tail call to 0x08B28DC4(self). A release is the
// asm's ll / sc decrement of the count at object + 4 (nothing else runs here, so the store always succeeds): when it was 1 the
// object's virtual +8 runs, its count at + 8 is decremented, and when that was 1 virtual +0xC runs. Null pointers are skipped.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08913570 {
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
// ---------------------------------------------------------------------------------------------
// 0x08913570

// The asm's ll / sc pair decrementing the count at `address`: nothing else runs here, so the store always succeeds; true
// when the count was 1 (the object is gone and its virtual runs).
bool drop_count(Runtime &rt, u32 address) {
    const u32 previous = word(rt, address);
    put(rt, address, previous - 1u);
    return previous == 1u;
}
void release(Runtime &rt, AllegrexContext &ctx, u32 object) {
    if (object == 0u) return;
    if (!drop_count(rt, object + 4u)) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 8u), {object});
    if (!drop_count(rt, object + 8u)) return;
    (void)call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object});
}

void func_08913570(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call(rt, ctx, 0x0891352Cu, {self});
    // Four 0x40-byte elements, each with the four members at +0x34, +0x2C, +0x1C, +0xC.
    const u32 last = self + 0x800u;
    for (u32 element = self + 0x900u;;) {
        if (element == last) break;
        element -= 0x40u;
        release(rt, ctx, word(rt, element + 0x34u));
        release(rt, ctx, word(rt, element + 0x2Cu));
        release(rt, ctx, word(rt, element + 0x1Cu));
        release(rt, ctx, word(rt, element + 0x0Cu));
    }
    release(rt, ctx, word(rt, self + 0x110u));
    release(rt, ctx, word(rt, self + 0x108u));
    release(rt, ctx, word(rt, self + 0x100u));
    release(rt, ctx, word(rt, self + 0xF8u));
    release(rt, ctx, word(rt, self + 0xF0u));
    // The two 8-byte records at self + 0xE4 and self + 0xDC: their pointer at +4.
    release(rt, ctx, word(rt, self + 0xE4u + 4u));
    release(rt, ctx, word(rt, self + 0xDCu + 4u));
    release(rt, ctx, word(rt, self + 0xD8u));
    (void)call(rt, ctx, 0x08AB9194u, {self + 0xB0u});
    (void)call(rt, ctx, 0x08AB9194u, {self + 0x8Cu});
    (void)call(rt, ctx, 0x08AB9194u, {self + 0x68u});
    (void)call(rt, ctx, 0x08AB9194u, {self + 0x44u});
    release(rt, ctx, word(rt, self + 0x40u));
    release(rt, ctx, word(rt, self + 0x38u));
    tail_call(ctx, 0x08B28DC4u, {self});
}

} // namespace
} // namespace big_08913570
} // namespace gt::game

GT_DECOMP(0x08913570u, gt::game::big_08913570::func_08913570, gt::ReturnKind::Word);
