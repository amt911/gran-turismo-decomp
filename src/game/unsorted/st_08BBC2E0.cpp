// Structured rewrites of functions from 08BBC2E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Releases one reference held at object+4; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC2E0u, Class_08CC4F68_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC2E0_1> object)) {
    const u32 count = object->f4 - 1u;
    object->f4 = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+0x4AC; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC384u, Class_08CC43B8_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC384_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC584u, Class_08CC4CD0_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC584_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+0x10; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC610u, Class_08CC4428_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC610_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+0x14; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC684u, Class_08CC4940_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC684_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Releases one reference held at object+0x28; if it was the last, tail-calls 0x08B64654 with the object. Returns the new count.
GT_FUNCTION(0x08BBC6E8u, Class_08CC4560_release_reference, Void, (Game &game, u32, Ptr<Object_08BBC6E8_1> object)) {
    const u32 count = object->reference_count - 1u;
    object->reference_count = count;
    if (count == 0xFFFFFFFFu) {
        operator_delete(game, object);
        return;
    }
}

// Forwards to 0x08C75EFC with a0 = a1 and a1 = a2 (a2 stays as it is).
GT_FUNCTION(0x08BBC794u, func_08BBC794, Word, (Game &game, u32, u32 a1, u32 a2)) {
    return assign_string_object_2(game, a1, a2);
}

// Under the lock at this+0x6C: 0x08B34888 locks, 0x08B2CE7C(this+8, value) updates the state, and when 0x08B2D1A8(this+8)
// equals the word at this+0x68 the wake-up 0x08B34CA0(lock) runs; the tail call 0x08B34B24(lock) unlocks (v0 is its).
GT_FUNCTION(0x08BBD3B4u, free_block_under_lock, Word, (Game &game, Ptr<Object_08BBD3B4> self, u32 value)) {
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, lock);
        free_block_3(game, address_of(self->allocator), value);
        const u32 answer = get_largest_free_block_size(game, address_of(self->allocator));
        if (answer == self->capacity) move_pending_nodes_to_list(game, lock);
    }
    return static_cast<u32>(RecursiveLock_release(game, lock));
}

// Forwards to 0x08B957D8 with a0 = a1 and a1 = a2 (a2 stays as it is).
GT_FUNCTION(0x08BBD948u, func_08BBD948, Word, (Game &game, u32, Ptr<Object_088B0AA0> a1, Ptr<Object_088B0AA0> a2)) {
    return assign_shared_string(game, a1, a2);
}

// Reassigns the shared reference at self+0x28 (object) / self+0x2C (block) from the 8-byte source {object, block}, releasing
// the previous block. A null source clears the reference and releases the current block (0x08BC0F34 is the last release,
// which tail-jumps through the block's vtable +0xC). v0 keeps the source object word unless a release/count changed it.
GT_FUNCTION(0x08BC0DFCu, assign_shared_reference, Void, (Game &game, Ptr<Object_08BC0DFC> self, Ptr<Object_08BC0DFC_1> source)) {
    {
        GT_FRAME(0x10u);
        if (source == 0u) {
            const Ptr<Object_08BC0DFC_current> current = self->current;
            self->f28 = 0u;
            self->current = 0u;
            if (current != 0u) {
                if (count_down(game, current + 4u)) {
                    call_virtual(game, current, 8u, {current});
                    if (count_down(game, current + 8u)) {
                        frame.close();
                        call_address(game, current->method_table->fC, {current});
                    }
                }
            }
            return;
        }
        const u32 object = source->f0;
        const Ptr<Object_08BC0DFC_current> previous = self->current;
        self->f28 = object;
        const Ptr<Object_08BC0DFC_current> incoming = source->f4;
        if (incoming == previous) {
            return;
        }
        retain_block(game, incoming);
        if (previous != 0u) release_block(game, previous);
        self->current = incoming;
    }
}

} // namespace gt::game
