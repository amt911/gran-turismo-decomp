// 0x08ABAA00 (a0 = object): under the recursive lock at +0x14 (0x08B34888 / 0x08B34B24), copies the flags of the
// global list at 0x08CFFA54 (sizes at +0x14 and +0x18) into a freshly allocated byte buffer and calls the object's
// virtual +0x28 with the list item (0x08C3C3C8) of every zero flag; then clears the pointer at +0x40 and, when it
// was set, resets the byte at +0x4C, unlocks and tail-calls 0x08B1B99C with that pointer.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08ABAA00 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

void func_08ABAA00(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    constexpr u32 kList = 0x08CFFA54u;
    const u32 lock = self + 0x14u;
    u32 pending = 0u;
    u32 tail_a1 = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B34888u, {lock});
        const u32 high = word(rt, kList + 0x18u);
        const u32 low = word(rt, kList + 0x14u);
        const u32 buffer = call(rt, ctx, 0x08B6461Cu, {high + low});
        u32 a1 = buffer;
        call(rt, ctx, 0x08B2B828u, {kList, buffer});
        if (word(rt, kList + 0x14u) + word(rt, kList + 0x18u) != 0u) {
            u32 index = 0u;
            u32 length = 0u;
            do {
                const u32 flag = rt.memory().load8(buffer + index);
                const u32 position = index;
                a1 = position;
                ++index;
                if (flag == 0u) {
                    const u32 method = word(rt, word(rt, self) + 0x28u);
                    const u32 item = call(rt, ctx, 0x08C3C3C8u, {kList, position});
                    a1 = item;
                    call(rt, ctx, method, {self, item});
                }
                length = word(rt, kList + 0x14u) + word(rt, kList + 0x18u);
            } while (index < length);
        }
        if (buffer != 0u) call(rt, ctx, 0x08B61FC0u, {buffer, a1});
        call(rt, ctx, 0x08B34B24u, {lock, a1});
        pending = word(rt, self + 0x40u);
        put(rt, self + 0x40u, 0u);
        if (pending == 0u) return;
        rt.memory().store8(self + 0x4Cu, 0u);
        call(rt, ctx, 0x08B28C74u, {lock, a1});
        tail_a1 = a1;
    }
    tail_call(ctx, 0x08B1B99Cu, {pending, tail_a1});
}

} // namespace
} // namespace big_08ABAA00
} // namespace gt::game

GT_DECOMP(0x08ABAA00u, gt::game::big_08ABAA00::func_08ABAA00, gt::ReturnKind::Word);
