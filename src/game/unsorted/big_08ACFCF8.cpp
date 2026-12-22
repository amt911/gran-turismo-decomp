// 0x08ACFCF8 (a0 = this): an object's destructor body. Stores its vtable 0x08CD6B38, destroys the members at +0x5F8,
// +0x528 (0x08B1BFAC) and +0x44C (0x08AFB0F8), the two runs of 0xD4-byte elements (+0x2A4..+0x44C and +0xFC..+0x2A4,
// from the top down) through their vtable slot 0, calls 0x08B28DC4 on +0xB8, then walks the two 0x18-byte containers
// below +0xB8 (+0xAC and +0x94): each steps its +4 cursor back (to the previous 8-byte cell, or into the previous
// block through +0x80), releases the reference-counted element in the cell (use count at +4 -> slot 8, weak count
// at +8 -> slot 0xC), and then frees the two chains hanging off its -8 block (+0x80 links, then +0x84 links) with
// 0x08B35254. Ends with a tail call of 0x08ABCF2C(this). Written by hand from tools.disasm (draft fz-08ACFCF8-1).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_08ACFCF8 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;  // a1 as the callee left it: a later call the original makes without setting a1 reads it
    return result.v0;
}
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    ctx.gpr[5] = result.a1;
    return result;
}
// A `lw v0, slot(vtable); jalr v0` call: the callee starts with v0 = its own address and v1 = the vtable.
u32 call_slot(Runtime &rt, AllegrexContext &ctx, u32 vtable, u32 target, std::initializer_list<u32> arguments) {
    ctx.gpr[2] = target;
    ctx.gpr[3] = vtable;
    return call(rt, ctx, target, arguments);
}

constexpr u32 kFree = 0x08B35254u;

// ll/sc decrement: returns the value before.
u32 decrement(Runtime &rt, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    return old;
}

// The shared-pointer release of the element in a container cell.
void release_element(Runtime &rt, AllegrexContext &ctx, u32 element) {
    const u32 vtable = word(rt, element);
    if (decrement(rt, element + 4u) != 1u) return;
    call_slot(rt, ctx, vtable, word(rt, vtable + 8u), {element});
    const u32 second_vtable = word(rt, element);
    if (decrement(rt, element + 8u) != 1u) return;
    call_slot(rt, ctx, second_vtable, word(rt, second_vtable + 0xCu), {element});
}

void destroy_container(Runtime &rt, AllegrexContext &ctx, u32 container) {
    const u32 end = word(rt, container - 4u);
    if (word(rt, container + 4u) != end) {
        do {
            u32 cursor = word(rt, container + 4u);
            if (cursor == word(rt, container)) {
                const u32 block = word(rt, cursor + 0x80u);
                put(rt, container + 4u, block + 0x78u);
                put(rt, container, block);
            } else {
                put(rt, container + 4u, cursor - 8u);
            }
            const u32 element = word(rt, word(rt, container + 4u) + 4u);
            if (element != 0u) release_element(rt, ctx, element);
        } while (word(rt, container + 4u) != end);
    }
    u32 block = word(rt, container - 8u);
    put(rt, container + 8u, 0u);
    if (block == 0u) return;
    u32 link = word(rt, block + 0x80u);
    if (link != 0u) {
        do {
            const u32 next = word(rt, link + 0x80u);
            call(rt, ctx, kFree, {link});
            link = next;
        } while (link != 0u);
        block = word(rt, container - 8u);
    }
    while (block != 0u) {
        const u32 next = word(rt, block + 0x84u);
        call(rt, ctx, kFree, {block});
        block = next;
    }
}

// Destroys the 0xD4-byte elements in [first, end) from the top down through vtable slot 0.
void destroy_elements(Runtime &rt, AllegrexContext &ctx, u32 first, u32 end) {
    u32 element = end;
    bool more = true;
    while (more) {
        element -= 0xD4u;
        const u32 vtable = word(rt, element);
        call_slot(rt, ctx, vtable, word(rt, vtable), {element});
        more = element != first;
    }
}

void func_08ACFCF8(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x20u);
    const u32 self = ctx.gpr[4];
    put(rt, self, 0x08CD6B38u);
    call(rt, ctx, 0x08B1BFACu, {self + 0x5F8u});
    call(rt, ctx, 0x08B1BFACu, {self + 0x528u});
    call(rt, ctx, 0x08AFB0F8u, {self + 0x44Cu});
    const u32 high = self + 0x2A4u;
    if (high != 0u && high != self + 0x44Cu) destroy_elements(rt, ctx, high, self + 0x44Cu);
    const u32 low = self + 0xFCu;
    if (low != 0u && self + 0x2A4u != low) destroy_elements(rt, ctx, low, self + 0x2A4u);
    const u32 containers_begin = self + 0xB8u;
    const u32 containers_end = self + 0x88u;
    call(rt, ctx, 0x08B28DC4u, {containers_begin});
    if (containers_end != 0u && containers_end != containers_begin) {
        u32 marker = containers_begin;
        u32 container = self + 0xACu;
        do {
            marker -= 0x18u;
            destroy_container(rt, ctx, container);
            container -= 0x18u;
        } while (marker != containers_end);
    }
    tail_call(ctx, 0x08ABCF2Cu, {self});
}

} // namespace
} // namespace big_08ACFCF8
} // namespace gt::game

GT_DECOMP(0x08ACFCF8u, gt::game::big_08ACFCF8::func_08ACFCF8, gt::ReturnKind::Word);
