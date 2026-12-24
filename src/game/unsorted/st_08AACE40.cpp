// Structured rewrites of functions from 08AACE40 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AACE40 {

using namespace gt::game::structured;

// Builds the chain `dest` (a0) from the source (a1): writes dest's header (0x08D74FD0 + 0xC), then when a temporary of the
// source is not null, takes the next element, recurses on it, adds it to dest (0x08B89054), releases it (0x08B60804 /
// 0x08B8542C unless its block is 0x08D74FD0), releases the temporary and adds the tail (0x08BEED1C); finally takes the last
// element (0x08AAE224), adds and releases it the same way. Returns dest.
void func_08AAECB0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 dest = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 first_slot = frame.at(0x10u);
    const u32 tail_slot = frame.at(0x8u);
    const u32 element_slot = frame.at(0xCu);
    const u32 last_slot = frame.at(0x4u);

    // The shared-pointer release: the block sits at data-0xC; 0x08B60804(data-4, -1) drops the count and
    // 0x08B8542C(block, scratch) frees it at zero.
    auto release_element = [&](u32 data, u32 scratch) {
        const u32 block = data - 0xCu;
        if (block == kEmpty) return;
        if (s32(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) > 0) return;
        call(rt, ctx, 0x08B8542Cu, {block, scratch});
    };

    put(rt, dest, kEmpty + 0xCu);
    call(rt, ctx, 0x08AAE358u, {first_slot, source});
    const u32 first = word(rt, first_slot);
    call(rt, ctx, 0x08A5B9ECu, {first_slot});
    if (first != 0u) {
        call(rt, ctx, 0x08AAE358u, {tail_slot, source});
        const u32 tail = word(rt, tail_slot);
        if (tail == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB39A4u});
        call(rt, ctx, 0x08AAECB0u, {element_slot, tail});
        call(rt, ctx, 0x08B89054u, {dest, element_slot});
        release_element(word(rt, element_slot), frame.at(1u));
        call(rt, ctx, 0x08A5B9ECu, {tail_slot});
        call(rt, ctx, 0x08BEED1Cu, {dest, 0x08CB39C8u, 2u});
    }
    call(rt, ctx, 0x08AAE224u, {last_slot, source});
    call(rt, ctx, 0x08B89054u, {dest, last_slot});
    release_element(word(rt, last_slot), frame.at(0u));
    give(ctx, dest);
}

// Resets the object at self: writes vtable 0x08CD4A58 to *self; unless the sub-object at word(self+0x24) - 0xC is the
// 0x08D74FD0 singleton, drops the count at inner-4 (0x08B60804) and, if that returned <= 0, frees it (0x08B8542C(inner-0xC, sp)).
// Then calls 0x08B1E9F0(self+0x14) and 0x08A780B0(self); returns what 0x08A780B0 returns.
void func_08AB47A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 inner = word(rt, self + 0x24u);
    const u32 sub = inner - 0xCu;
    put(rt, self, 0x08CD4A58u);
    if (sub != 0x08D74FD0u) {
        const s32 result = static_cast<s32>(call(rt, ctx, 0x08B60804u, {inner - 4u, 0xFFFFFFFFu}));
        if (result <= 0) call(rt, ctx, 0x08B8542Cu, {sub, frame.at(0u)});
    }
    call(rt, ctx, 0x08B1E9F0u, {self + 0x14u});
    call(rt, ctx, 0x08A780B0u, {self});
}

// object: if object and *object are set, calls the virtual slot +0x18 of *object with it and returns that call's result;
// returns 0 when either is null.
void func_08ABBAE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 inner = word(rt, object);
    if (inner == 0u) {
        give(ctx, 0u);
        return;
    }
    call_virtual(rt, ctx, inner, 0x18u, {inner});
}

} // namespace st_08AACE40
} // namespace gt::game

GT_DECOMP(0x08AAECB0u, gt::game::st_08AACE40::func_08AAECB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AB47A0u, gt::game::st_08AACE40::func_08AB47A0, gt::ReturnKind::Word);
GT_DECOMP(0x08ABBAE0u, gt::game::st_08AACE40::func_08ABBAE0, gt::ReturnKind::Word);
