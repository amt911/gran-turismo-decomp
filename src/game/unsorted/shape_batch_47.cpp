// shape_batch_47: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/hot_v2.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_47 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
} // namespace

// Refills the vector of {word, shared holder} elements at object + 8 of the slot the container picks (object = a0): it
// is resized to the source's count, then every element is assigned from the source's element.
void func_08887F14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 request = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);
    call(rt, ctx, 0x08887F0Cu, {self, request});
    const u32 key = word(rt, request + 0x10u);
    if (key == 0u) return;

    const u32 container = self + 0x4Cu;
    call(rt, ctx, 0x08B1BEECu, {container, key});
    const u32 slot_index = word(rt, container + 4u);
    const u32 slot = self + slot_index * 12u + 0x20u;
    call(rt, ctx, 0x08B1C324u, {container, slot_index});
    const u32 count = call(rt, ctx, 0x088870A4u, {self});
    const u32 elements = slot + 8u;
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    const u32 end = word(rt, elements + 4u);
    const u32 begin = word(rt, slot + 8u);
    const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 3);
    if (count < size) {
        call(rt, ctx, 0x08BA7D2Cu, {elements, begin + count * 8u, word(rt, slot + 0xCu)});
    } else {
        call(rt, ctx, 0x08BA86F4u, {elements, word(rt, slot + 0xCu), count - size, frame.at(0u)});
    }
    const u32 value_holder = word(rt, frame.at(4u));
    if (value_holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, value_holder, false);

    const auto add_use = [&rt, &ctx](u32 holder) {
        const u32 uses = word(rt, holder + 4u);
        put(rt, holder + 4u, uses + 1u);
        ctx.gpr[2] = 1u;
    };
    if (static_cast<s32>(count) <= 0) return;
    u32 index = 0u;
    do {
        const u32 source = call(rt, ctx, 0x08887094u, {self, index});
        const u32 holder = word(rt, source + 4u);
        const u32 payload = word(rt, source);
        if (holder != 0u) add_use(holder);
        const u32 element = word(rt, elements) + index * 8u;
        const u32 current = word(rt, element + 4u);
        put(rt, element, payload);
        if (holder != current) {
            if (holder != 0u) add_use(holder);
            const u32 previous = word(rt, element + 4u);
            if (previous != 0u) gt::game::hot_v2::release_holder(rt, ctx, previous, false);
            put(rt, element + 4u, holder);
        }
        if (holder != 0u) gt::game::hot_v2::release_holder(rt, ctx, holder, false);
        ++index;
    } while (count != index);
}

} // namespace shape_batch_47
} // namespace gt::game

#define SHAPE47(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_47::name, gt::ReturnKind::kind)

SHAPE47(0x08887F14u, func_08887F14, Void);
