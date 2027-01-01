// Structured rewrites of functions from 08BD4118 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BD.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BD4118 {

using namespace gt::game::structured;

} // namespace st_08BD4118
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BD4118;

// Destroys a counted object (a0 = this): installs vtables 0x08CC5530 / 0x08CC5550 releasing the counted members at +0x84 and +0x2C,
// drops the weak reference on the object at +0x24 (virtual +0xC on last), installs 0x08CC3000 and tail-calls 0x08B64654(this).
GT_FUNCTION(0x08BD4118u, Class_08CC5530_destroy_and_free, Void, (Game &game, Ptr<Object_08BD3FC4> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC5530;
    release_block(game, self->second_block);
    self->method_table = methods_08CC5550;
    release_block(game, self->block);
    const u32 third = self->f24;
    if (third != 0u && count_down(game, third + 8u)) {
        call_virtual(game, third, 0xCu, {third});
    }
    self->method_table = methods_08CC3000;
    frame.close();
    operator_delete(game, self);
}

// Sifts a heap push (a0 = base of 8-byte (low, signed high) entries, a1 = hole, a2 = top, t0/t1 = value): entries smaller than the
// value move down while the hole stays above the top, the value is stored in the hole and its address returned in v0.
GT_FUNCTION(0x08BDB598u, push_heap_int64, Void, (Game &game, Ptr<Object_08BDB598> base, u32 hole, s32 top, u32, u32 low, s32 high)) {
    const auto parent_of = [](u32 index) {
        const s32 distance = signed_of(index - 1u);
        return static_cast<u32>((distance + static_cast<s32>(static_cast<u32>(distance) >> 31)) >> 1);
    };
    const auto smaller = [&](u32 entry_low, s32 entry_high) {
        return entry_high < high || (entry_high == high && entry_low < low);
    };
    if (top < signed_of(hole)) {
        u32 candidate = parent_of(hole);
        u32 entry_low = base[candidate].f0;
        s32 entry_high = signed_of(base[candidate].second_key);
        while (smaller(entry_low, entry_high)) {
            base[hole].f0 = entry_low;
            base[hole].second_key = static_cast<u32>(entry_high);
            hole = candidate;
            candidate = parent_of(candidate);
            if (!(top < signed_of(hole))) break;
            entry_low = base[candidate].f0;
            entry_high = signed_of(base[candidate].second_key);
        }
    }
    base[hole].f0 = low;
    base[hole].second_key = static_cast<u32>(high);
}

// Destroys an object (a0 = this): installs the vtable 0x08CC5EE0, calls the first virtual of three runs of three 0x2C-byte
// entries at this + 0x1A0, +0x11C and +0x98 (downward), then tail-calls 0x08925F98(this).
GT_FUNCTION(0x08BDD028u, Class_08CC5EE0_destroy, Word, (Game &game, Ptr<Object_08920C68> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC5EE0;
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
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(self));
}

} // namespace gt::game

