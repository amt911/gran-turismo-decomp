// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// release_block that also gives what the original leaves in v0: `left` for a null block, 1 after a decrement, or the last method's result.
u32 release_leaving(Game &game, u32 block, u32 left) {
    if (block == 0u) return left;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

} // namespace

// State machine step of the object `self`: makes a shared copy at sp+8 (0x08BE13DC), calls virtual +0xC(self, 0), then by
// the state at +4: 0x4A builds a counted block (0x089624EC, 0x08B62344) and swaps the pair at +0x64, 0x5C calls the
// pointer at +0x54, 0 runs 0x08AC04B4 and the vtable +0xC; the copy is released last. v0 depends on the path taken.
GT_FUNCTION(0x08BE27C4u, step_load_task, Word, (Game &game, Ptr<Object_08AC032C> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 shared = frame.at(8u);
    lock_weak_pointer(game, shared, self);
    call_virtual(game, self, 0xCu, {self, 0u});
    const u32 state = self->state;
    Ptr<Object_08B159BC> left = 0x5Cu;
    if (state == 0x4Au) {
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->request);
        if (owner->busy_flag != 0u) {
            left = owner + 0xA8u;
        } else {
            self->f54.fC = owner->request;
            const Ptr<Object_08BE27C4_found> found = func_089624EC(game, self + 0x40u);
            const Ptr<Object_08BBD3B4> object = found->f0;
            u32 value = self->f54.fC;
            const u32 extra = self->f54.capacity;
            if (object == 0u) {
                local_0 = 0u;
                local_4 = 0u;
            } else {
                const Ptr<Object_08ACD404_1> lock = address_of(object->lock);
                RecursiveLock_acquire(game, lock);
                value = allocate_aligned_block_3(game, address_of(object->allocator), value, extra);
                RecursiveLock_release(game, lock);
                const Ptr<Object_088AFBA4_owner_v2> counter = found->counter;
                const Ptr<Object_08BBD3B4> object_now = found->f0;
                if (counter != 0u) count_up(game, counter + 4u);
                local_0 = value;
                if (counter != 0u) {
                    count_up(game, counter + 4u);
                    count_up(game, counter + 4u);
                }
                const Ptr<Object_08BAEEBC> block = static_cast<u32>(operator_new(game, 0x18u));
                block->f4 = 1u;
                block->method_table = methods_08CC2F90;
                block->f8 = 1u;
                block->fC = value;
                block->f10 = object_now;
                block->f14 = counter;
                if (counter != 0u) count_up(game, counter + 4u);
                local_4 = block;
                release_block(game, counter);
                if (local_4 == 0u) {
                    const Ptr<Object_08ACD404_1> sync = address_of(object_now->lock);
                    const Ptr<Object_08B2C2E0> inner = address_of(object_now->allocator);
                    RecursiveLock_acquire(game, sync);
                    free_block_3(game, inner, value);
                    const u32 measured = get_largest_free_block_size(game, inner);
                    if (measured == object_now->capacity) move_pending_nodes_to_list(game, sync);
                    RecursiveLock_release(game, sync);
                }
                release_block(game, counter);
                ignore_variadic_arguments(game, address_of(local_4), value, value);
                release_block(game, counter);
            }
            const u32 current = self->f54.f14;
            u32 block_now = local_4;
            self->f54.f10 = local_0;
            if (block_now != current) {
                if (block_now != 0u) count_up(game, block_now + 4u);
                release_block(game, self->f54.f14);
                self->f54.f14 = block_now;
                block_now = local_4;
            }
            release_block(game, block_now);
            self->state = 0x5Cu;
            left = start_request_2(game, self, self->f54.f10, self->f54.fC, shared);
        }
    } else if (state == 0x5Cu) {
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->request);
        left = owner;
        if (owner->busy_flag == 0u) {
            const u32 value = self->f54.end;
            left = call_pointer(game, self->f54.f0, {self + 0x64u, value}).v0;
        }
    } else if (state == 0u) {
        start_keyed_request(game, self, 0u, self->key, 1u, 0u);
        const Ptr<Object_08AC0448_vtable> table = self->method_table;
        self->state = 0x4Au;
        call_pointer(game, table->method, {self, shared});
        const Ptr<Object_08B159BC> owner = pointer_cast<Object_08B159BC>(self->request);
        left = call_virtual(game, owner, 8u, {owner}).v0;
    }
    return release_leaving(game, word(game, frame.at(0xCu)), left);
}

} // namespace gt::game
