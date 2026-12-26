// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 target, u32 object, u32 &a1) {
    const GuestResult result = call_pointer(game, target, {object, a1, 0u});
    a1 = result.a1;
    return result.v0;
}

void release_object(Game &game, u32 object, u32 &a1) {
    if (object == 0u) return;
    const u32 strong = word(game, object + 4u) - 1u;
    put(game, object + 4u, strong);
    if (strong != 0u) return;
    (void)own_call_virtual(game, word(game, word(game, object) + 8u), object, a1);
    const u32 weak = word(game, object + 8u) - 1u;
    put(game, object + 8u, weak);
    if (weak != 0u) return;
    (void)own_call_virtual(game, word(game, word(game, object) + 0xCu), object, a1);
}

} // namespace

// 0x089614D8: nothing to do when the dirty byte at +0x14 is 0 (v0 keeps the lbu, i.e. 0). Under the mutex at +0x18 the
// pending pointer at +0xC becomes current at +4, the +0x10 pointer is published over the +0x8 one (a reference for the
// new, a release for the old), the dirty byte clears and the object's vtable slot +8 runs; when that answers 0 the
// pending pointers are dropped, and the mutex is released as a tail call.
GT_FUNCTION(0x089614D8u, func_089614D8, Word, (Game &game, u32 self)) {
    if (u8_at(game, self + 0x14u) == 0u) {
        return 0u;
    }
    Frame frame(game, 0x20u);
    const u32 mutex = self + 0x18u;
    gt_libc_page_heap_heap_lock(game, mutex);
    u32 a1 = 1u;  // func_08B344E0 sets $a1 = 1 / $a2 = 0 itself before the jump to the lock import
    const u32 current = word(game, self + 0xCu);
    const u32 next = word(game, self + 0x10u);
    const u32 published = word(game, self + 8u);
    put(game, self + 4u, current);
    if (next != published) {
        if (next != 0u) put(game, next + 4u, word(game, next + 4u) + 1u);
        release_object(game, published, a1);
        put(game, self + 8u, next);
    }
    const u32 target = word(game, word(game, self) + 8u);
    put8(game, self + 0x14u, 0u);
    if (own_call_virtual(game, target, self, a1) == 0u) {
        const u32 dropped = word(game, self + 0x10u);
        put(game, self + 0xCu, 0u);
        put(game, self + 0x10u, 0u);
        release_object(game, dropped, a1);
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

} // namespace gt::game
