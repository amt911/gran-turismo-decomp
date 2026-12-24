// Structured rewrites of functions from 08BD4118 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD4118 {

using namespace gt::game::structured;

// Destroys a counted object (a0 = this): installs vtables 0x08CC5530 / 0x08CC5550 releasing the counted members at +0x84 and +0x2C,
// drops the weak reference on the object at +0x24 (virtual +0xC on last), installs 0x08CC3000 and tail-calls 0x08B64654(this).
void func_08BD4118(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC5530u);
    release_block(rt, ctx, word(rt, self + 0x84u));
    put(rt, self, 0x08CC5550u);
    release_block(rt, ctx, word(rt, self + 0x2Cu));
    const u32 third = word(rt, self + 0x24u);
    if (third != 0u && count_down(rt, ctx, third + 8u)) {
        (void)call_virtual(rt, ctx, third, 0xCu, {third});
    }
    put(rt, self, 0x08CC3000u);
    tail_call(ctx, 0x08B64654u, {self});
}

// Destroys a counted object (a0 = this): installs the vtable 0x08CC55E0, releases the shared pointer at +0x14,
// then calls 0x08BAEF88(this) and tail-calls 0x08B64654(this).
void func_08BD67B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC55E0u);
    release_block(rt, ctx, word(rt, self + 0x14u));
    (void)call(rt, ctx, 0x08BAEF88u, {self});
    tail_call(ctx, 0x08B64654u, {self});
}

// Sifts a heap push (a0 = base of 8-byte (low, signed high) entries, a1 = hole, a2 = top, t0/t1 = value): entries smaller than the
// value move down while the hole stays above the top, the value is stored in the hole and its address returned in v0.
void func_08BDB598(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    u32 hole = argument(ctx, 1);
    const s32 top = signed_of(argument(ctx, 2));
    const u32 low = argument(ctx, 4);
    const s32 high = signed_of(argument(ctx, 5));
    const auto parent_of = [](u32 index) {
        const s32 distance = signed_of(index - 1u);
        return static_cast<u32>((distance + static_cast<s32>(static_cast<u32>(distance) >> 31)) >> 1);
    };
    const auto smaller = [&](u32 entry_low, s32 entry_high) {
        return entry_high < high || (entry_high == high && entry_low < low);
    };
    if (top < signed_of(hole)) {
        u32 candidate = parent_of(hole);
        u32 entry_low = word(rt, base + candidate * 8u);
        s32 entry_high = signed_of(word(rt, base + candidate * 8u + 4u));
        while (smaller(entry_low, entry_high)) {
            put(rt, base + hole * 8u, entry_low);
            put(rt, base + hole * 8u + 4u, static_cast<u32>(entry_high));
            hole = candidate;
            candidate = parent_of(candidate);
            if (!(top < signed_of(hole))) break;
            entry_low = word(rt, base + candidate * 8u);
            entry_high = signed_of(word(rt, base + candidate * 8u + 4u));
        }
    }
    put(rt, base + hole * 8u, low);
    put(rt, base + hole * 8u + 4u, static_cast<u32>(high));
    give(ctx, base + hole * 8u);
}

// Destroys an object (a0 = this): installs the vtable 0x08CC5EE0, calls the first virtual of three runs of three 0x2C-byte
// entries at this + 0x1A0, +0x11C and +0x98 (downward), then tail-calls 0x08925F98(this).
void func_08BDD028(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    put(rt, self, 0x08CC5EE0u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x1A0u - index * 0x2Cu;
        (void)call_virtual(rt, ctx, entry, 0u, {entry});
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x11Cu - index * 0x2Cu;
        (void)call_virtual(rt, ctx, entry, 0u, {entry});
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x98u - index * 0x2Cu;
        (void)call_virtual(rt, ctx, entry, 0u, {entry});
    }
    tail_call(ctx, 0x08925F98u, {self});
}

} // namespace st_08BD4118
} // namespace gt::game

GT_DECOMP(0x08BD4118u, gt::game::st_08BD4118::func_08BD4118, gt::ReturnKind::Word);
GT_DECOMP_NESTED(0x08BD67B8u, gt::game::st_08BD4118::func_08BD67B8, gt::ReturnKind::Word);
GT_DECOMP(0x08BDB598u, gt::game::st_08BD4118::func_08BDB598, gt::ReturnKind::Word);
GT_DECOMP(0x08BDD028u, gt::game::st_08BD4118::func_08BDD028, gt::ReturnKind::Word);
