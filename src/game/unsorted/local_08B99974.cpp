// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Releases the handles and strings of an object at `self`, switching its vtable along the way.
// When `base` is true it also calls the base destructor. Returns the last vtable written to the object.
u32 destroy_handles(Game &game, u32 self, bool base) {
    GT_FRAME(0x30u);
    const u32 empty = data_shared_empty_cell;
    auto release = [&](u32 data) {
        const u32 header = data - 0xCu;
        if (header == empty) return;
        const u32 left = exchange_and_add(game, data - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(left) > 0) return;
        free_memory_3(game, header);
    };
    put(game, self + 0x0u, methods_08CBFCF8);
    release(word(game, self + 0x30u));
    put(game, self + 0x0u, methods_08CBFD38);
    const u32 handles = self + 0x14u;
    u32 pair = self + 0x24u;
    for (;;) {
        const bool done = pair == handles;
        pair -= 8u;
        if (done) break;
        const u32 held = word(game, pair + 0x4u);
        if (held == 0u) continue;
        if (!count_down(game, held + 0x4u)) continue;
        call_virtual(game, held, 8u, {held});
        if (!count_down(game, held + 0x8u)) continue;
        call_virtual(game, held, 0xCu, {held});
    }
    const u32 strings = self + 0xCu;
    for (u32 at = handles; at != strings;) {
        const u32 slot = at - 0x4u;
        release(word(game, slot));
        at = slot;
    }
    put(game, self + 0x0u, methods_08CBFB70);
    if (base) operator_delete(game, self);
    return methods_08CBFB70;
}

} // namespace

// Destroys the object at `self` and calls the base destructor.
GT_FUNCTION(0x08B99974u, Class_08CBFCF8_destroy_and_free, Void, (Game &game, Ptr<Object_088756C8> self)) {
    destroy_handles(game, self, true);
}

// Destroys the object at `self` without calling the base destructor; returns the last vtable written.
GT_FUNCTION(0x08B9A0C0u, Class_08CBFCF8_destroy, Word, (Game &game, Ptr<Object_088756C8> self)) {
    return destroy_handles(game, self, false);
}

} // namespace gt::game
