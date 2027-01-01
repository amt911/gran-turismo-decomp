// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Shared helpers of the task step: reference-counted pointer assignment and the value left in v0 by a release.
static u32 release_block_value(Game &game, u32 block, u32 value) {
    if (block == 0u) return value;
    if (!count_down(game, block + 4u)) return 1u;
    call_virtual(game, block, 8u, {block});
    if (!count_down(game, block + 8u)) return 1u;
    return call_virtual(game, block, 0xCu, {block}).v0;
}

static u32 assign_block_881(Game &game, u32 slot, u32 block, u32 value) {
    if (block == word(game, slot)) return value;
    retain_block(game, block);
    const u32 retained = block != 0u ? 1u : value;
    const u32 left = release_block_value(game, word(game, slot), retained);
    put(game, slot, block);
    return left;
}

} // namespace

// One step of the task object in `object`, chosen by the state at +4: 0 starts it, 0xFA builds the shared holder at
// +0x80 / +0x84 once the worker at +8 is idle, 0x107 hands that pair to the owner at +0x38. A scoped reference built
// in the frame is released at the end.
GT_FUNCTION(0x08BD4A8Cu, step_track_load_task, Word, (Game &game, Ptr<Object_08AC032C> object)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 reference = frame.at(8u);
    lock_task_shared_pointer(game, reference, object);
    call_virtual(game, object, 0xCu, {object, 0u});

    const u32 state = object->state;
    u32 result;
    if (state == 0xFAu) {
        const Ptr<Object_08B159BC> worker = pointer_cast<Object_08B159BC>(object->request);
        const u32 busy = worker->busy_flag;
        result = worker + 0xA8u;
        if (busy == 0u) {
            const u32 request = worker->request;
            const Ptr<Object_08BD4A8C_manager> manager = object->manager;
            put(game, object + 0x7Cu, request);
            const Ptr<Object_08BD4A8C_found> found = func_089624EC(game, manager + 4u);
            const Ptr<Object_08BBD3B4> record = found->record;
            u32 data = word(game, object + 0x7Cu);
            if (record != 0u) {
                const Ptr<Object_08ACD404_1> lock = address_of(record->lock);
                RecursiveLock_acquire(game, lock);
                data = allocate_aligned_block_3(game, address_of(record->allocator), data, 0x80u);
                RecursiveLock_release(game, lock);

                const Ptr<Object_088AFBA4_owner_v2> member = found->member;
                const Ptr<Object_08BBD3B4> source = found->record;
                retain_block(game, member);
                local_0 = data;
                retain_block(game, member);
                retain_block(game, member);

                const Ptr<Object_08BAEEBC> created = static_cast<u32>(operator_new(game, 0x18u));
                created->f4 = 1u;
                created->method_table = methods_08CC2F90;
                created->f8 = 1u;
                created->fC = data;
                created->f10 = source;
                created->f14 = member;
                retain_block(game, member);
                local_4 = created;
                release_block(game, member);

                const u32 allocated = local_4;
                if (allocated == 0u) {
                    const Ptr<Object_08ACD404_1> source_lock = address_of(source->lock);
                    const Ptr<Object_08B2C2E0> queue = address_of(source->allocator);
                    RecursiveLock_acquire(game, source_lock);
                    free_block_3(game, queue, data);
                    const u32 amount = get_largest_free_block_size(game, queue);
                    if (amount == source->capacity) move_pending_nodes_to_list(game, source_lock);
                    RecursiveLock_release(game, source_lock);
                }
                release_block(game, member);
                ignore_variadic_arguments(game, address_of(local_4), data, data);
                release_block(game, member);
            } else {
                local_0 = 0u;
                local_4 = 0u;
            }

            const u32 holder = local_4;
            const Ptr<Object_0890153C> value = local_0;
            retain_block(game, holder);
            object->f80 = value;
            assign_block_881(game, object + 0x84u, holder, 0u);
            release_block(game, holder);
            release_block(game, local_4);
            object->state = 0x107u;
            result = start_request_2(game, object, object->f80, word(game, object + 0x7Cu), reference);
        }
    } else if (state == 0x107u) {
        const Ptr<Object_08B159BC> worker = pointer_cast<Object_08B159BC>(object->request);
        const u32 busy = worker->busy_flag;
        result = worker;
        if (busy == 0u) {
            relocate_track_block(game, object->f80, 0u);
            place_all_textures(game, object->f80, 0xFFFFFFFFu);
            const Ptr<Object_08BD4A8C_manager> owner = object->manager;
            owner->f13C = object->f80;
            result = assign_block_881(game, owner + 0x140u, object->f84.f0, owner);
        }
    } else if (state == 0u) {
        start_keyed_request(game, object, 0u, object + 0x3Cu, 1u, 0u);
        object->state = 0xFAu;
        call_virtual(game, object, 0xCu, {object, reference});
        const Ptr<Object_08B159BC> worker = pointer_cast<Object_08B159BC>(object->request);
        result = call_virtual(game, worker, 8u, {worker}).v0;
    } else {
        result = 0x107u;
    }
    return release_block_value(game, word(game, frame.at(0xCu)), result);
}

} // namespace gt::game
