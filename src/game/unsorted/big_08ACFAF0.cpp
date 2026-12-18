// 0x08ACFAF0 (a0 = the object): a destructor body. Stores the class vtable 0x08CD6B38, destroys the lwmutex-holding
// members at +0x5F8, +0x528 (0x08B1BFAC) and +0x44C (0x08AFB0F8), then the two runs of 0xD4-byte elements (+0x378 down to
// +0x2A4 and +0x1D0 down to +0xFC) through their vtable's first slot, the lock at +0xB8 (0x08B28DC4) and the two
// 0x18-byte containers at +0xAC and +0x94: each steps its cursor (+4) back, releasing the reference-counted element
// the cursor names (the count at +4 and the one at +8 drop through ll/sc; reaching 1 calls the element's vtable slots
// +8 and +0xC), then frees the lists behind its -8 node's +0x80 and +0x84 links. It ends with a tail call to
// 0x08ABCF2C (the base destructor, a0 = the object).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08ACFAF0 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
// `lw v1, 0(object); lw v0, slot(v1); jalr v0` with a0 = object: v1 holds the vtable and v0 the target in the callee.
void call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    const u32 vtable = word(rt, object);
    const u32 target = word(rt, vtable + slot);
    ctx.gpr[3] = vtable;
    ctx.gpr[2] = target;
    ctx.gpr[2] = call_guest(rt, ctx, target, {object});
}
// One reference taken off the counter at `address` (ll/sc: the old value is answered).
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}
void release_element(Runtime &rt, AllegrexContext &ctx, u32 element) {
    if (decrement(rt, element + 4u) != 1u) return;
    call_virtual(rt, ctx, element, 8u);
    if (decrement(rt, element + 8u) == 1u) call_virtual(rt, ctx, element, 0xCu);
}
// A 0x18-byte container whose cursor pair {+0 block, +4 position} walks back to the end marker at -4.
void destroy_container(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 end = word(rt, address - 4u);
    while (word(rt, address + 4u) != end) {
        const u32 current = word(rt, address + 4u);
        if (current == word(rt, address)) {
            const u32 block = word(rt, current + 0x80u);
            put(rt, address + 4u, block + 0x78u);
            put(rt, address, block);
        } else {
            put(rt, address + 4u, current - 8u);
        }
        const u32 element = word(rt, word(rt, address + 4u) + 4u);
        if (element != 0u) release_element(rt, ctx, element);
    }
    put(rt, address + 8u, 0u);
    u32 node = word(rt, address - 8u);
    if (node == 0u) return;
    for (u32 link = word(rt, node + 0x80u); link != 0u;) {
        const u32 next = word(rt, link + 0x80u);
        call(rt, ctx, 0x08B35254u, {link});
        link = next;
    }
    for (node = word(rt, address - 8u); node != 0u;) {
        const u32 next = word(rt, node + 0x84u);
        call(rt, ctx, 0x08B35254u, {node});
        node = next;
    }
}

void func_08ACFAF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, self, 0x08CD6B38u);
        call(rt, ctx, 0x08B1BFACu, {self + 0x5F8u});
        call(rt, ctx, 0x08B1BFACu, {self + 0x528u});
        call(rt, ctx, 0x08AFB0F8u, {self + 0x44Cu});
        for (u32 element = self + 0x44Cu - 0xD4u;; element -= 0xD4u) {
            call_virtual(rt, ctx, element, 0u);
            if (element == self + 0x2A4u) break;
        }
        for (u32 element = self + 0x2A4u - 0xD4u;; element -= 0xD4u) {
            call_virtual(rt, ctx, element, 0u);
            if (element == self + 0xFCu) break;
        }
        call(rt, ctx, 0x08B28DC4u, {self + 0xB8u});
        destroy_container(rt, ctx, self + 0xACu);
        destroy_container(rt, ctx, self + 0x94u);
    }
    tail_call(ctx, 0x08ABCF2Cu, {self});
}

} // namespace
} // namespace big_08ACFAF0
} // namespace gt::game

GT_DECOMP(0x08ACFAF0u, gt::game::big_08ACFAF0::func_08ACFAF0, gt::ReturnKind::Word);
