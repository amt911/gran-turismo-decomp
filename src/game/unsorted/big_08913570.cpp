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

} // namespace
} // namespace big_08913570
} // namespace gt::game

