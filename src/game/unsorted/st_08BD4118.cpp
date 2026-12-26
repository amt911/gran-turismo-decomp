// Structured rewrites of functions from 08BD4118 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD4118 {

using namespace gt::game::structured;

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

} // namespace st_08BD4118
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BD4118;

// Destroys a counted object (a0 = this): installs vtables 0x08CC5530 / 0x08CC5550 releasing the counted members at +0x84 and +0x2C,
// drops the weak reference on the object at +0x24 (virtual +0xC on last), installs 0x08CC3000 and tail-calls 0x08B64654(this).
GT_FUNCTION(0x08BD4118u, func_08BD4118, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC5530u);
    release_block(game, word(game, self + 0x84u));
    put(game, self, 0x08CC5550u);
    release_block(game, word(game, self + 0x2Cu));
    const u32 third = word(game, self + 0x24u);
    if (third != 0u && count_down(game, third + 8u)) {
        call_virtual(game, third, 0xCu, {third});
    }
    put(game, self, 0x08CC3000u);
    frame.close();
    func_08B64654(game, self);
}

// Sifts a heap push (a0 = base of 8-byte (low, signed high) entries, a1 = hole, a2 = top, t0/t1 = value): entries smaller than the
// value move down while the hole stays above the top, the value is stored in the hole and its address returned in v0.
GT_FUNCTION(0x08BDB598u, func_08BDB598, Void, (Game &game, u32 base, u32 hole, s32 top, u32, u32 low, s32 high)) {
    const auto parent_of = [](u32 index) {
        const s32 distance = signed_of(index - 1u);
        return static_cast<u32>((distance + static_cast<s32>(static_cast<u32>(distance) >> 31)) >> 1);
    };
    const auto smaller = [&](u32 entry_low, s32 entry_high) {
        return entry_high < high || (entry_high == high && entry_low < low);
    };
    if (top < signed_of(hole)) {
        u32 candidate = parent_of(hole);
        u32 entry_low = word(game, base + candidate * 8u);
        s32 entry_high = signed_of(word(game, base + candidate * 8u + 4u));
        while (smaller(entry_low, entry_high)) {
            put(game, base + hole * 8u, entry_low);
            put(game, base + hole * 8u + 4u, static_cast<u32>(entry_high));
            hole = candidate;
            candidate = parent_of(candidate);
            if (!(top < signed_of(hole))) break;
            entry_low = word(game, base + candidate * 8u);
            entry_high = signed_of(word(game, base + candidate * 8u + 4u));
        }
    }
    put(game, base + hole * 8u, low);
    put(game, base + hole * 8u + 4u, static_cast<u32>(high));
}

// Destroys an object (a0 = this): installs the vtable 0x08CC5EE0, calls the first virtual of three runs of three 0x2C-byte
// entries at this + 0x1A0, +0x11C and +0x98 (downward), then tail-calls 0x08925F98(this).
GT_FUNCTION(0x08BDD028u, func_08BDD028, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CC5EE0u);
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x1A0u - index * 0x2Cu;
        call_virtual(game, entry, 0u, {entry});
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x11Cu - index * 0x2Cu;
        call_virtual(game, entry, 0u, {entry});
    }
    for (u32 index = 0u; index < 3u; ++index) {
        const u32 entry = self + 0x98u - index * 0x2Cu;
        call_virtual(game, entry, 0u, {entry});
    }
    frame.close();
    return func_08925F98(game, self);
}

} // namespace gt::game

GT_DECOMP_NESTED(0x08BD67B8u, gt::game::st_08BD4118::func_08BD67B8, gt::ReturnKind::Word);
