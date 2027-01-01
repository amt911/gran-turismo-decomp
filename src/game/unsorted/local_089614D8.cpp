// Functions that share the helpers of this file.
#include "gt/types/0896.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 own_call_virtual(Game &game, u32 target, u32 object, u32 &carried_value) {
    const GuestResult result = call_pointer(game, target, {object, carried_value, 0u});
    carried_value = result.a1;
    return result.v0;
}

void release_object(Game &game, u32 object, u32 &carried_value) {
    if (object == 0u) return;
    const u32 strong = word(game, object + 4u) - 1u;
    put(game, object + 4u, strong);
    if (strong != 0u) return;
    (void)own_call_virtual(game, word(game, word(game, object) + 8u), object, carried_value);
    const u32 weak = word(game, object + 8u) - 1u;
    put(game, object + 8u, weak);
    if (weak != 0u) return;
    (void)own_call_virtual(game, word(game, word(game, object) + 0xCu), object, carried_value);
}

} // namespace

// 0x089614D8: nothing to do when the dirty byte at +0x14 is 0 (v0 keeps the lbu, i.e. 0). Under the mutex at +0x18 the
// pending pointer at +0xC becomes current at +4, the +0x10 pointer is published over the +0x8 one (a reference for the
// new, a release for the old), the dirty byte clears and the object's vtable slot +8 runs; when that answers 0 the
// pending pointers are dropped, and the mutex is released as a tail call.
GT_FUNCTION(0x089614D8u, commit_pending_reference, Word, (Game &game, Ptr<Object_089614D8> self)) {
    if (self->f14 == 0u) {
        return 0u;
    }
    GT_FRAME(0x20u);
    const u32 mutex = self + 0x18u;
    gt_libc_page_heap_heap_lock(game, mutex);
    u32 carried_value = 1u;  // gt_libc_page_heap_heap_lock sets $carried_value = 1 / $a2 = 0 itself before the jump to the lock import
    const u32 current = self->current;
    const Ptr<Object_089614D8_dropped> next = self->next;
    const Ptr<Object_089614D8_dropped> published = self->published;
    self->committed_value = current;
    if (next != published) {
        if (next != 0u) next->f4 += 1u;
        release_object(game, published, carried_value);
        self->published = next;
    }
    const u32 target = self->f0->f8;
    self->f14 = 0u;
    if (own_call_virtual(game, target, self, carried_value) == 0u) {
        const Ptr<Object_089614D8_dropped> dropped = self->next;
        self->current = 0u;
        self->next = 0u;
        release_object(game, dropped, carried_value);
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

} // namespace gt::game
