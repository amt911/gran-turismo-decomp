// Functions that share the helpers of this file.
#include "gt/globals/08CC2.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool own_count_down(Game &game, u32 address) {
    const u32 old = word(game, address);
    put(game, address, old - 1u);
    return old == 1u;
}

void release_counted(Game &game, u32 object) {
    if (object == 0u) return;
    if (!own_count_down(game, object + 4u)) return;
    call_pointer(game, word(game, word(game, object) + 8u), {object});
    if (!own_count_down(game, object + 8u)) return;
    call_pointer(game, word(game, word(game, object) + 0xCu), {object});
}

} // namespace

// 0x0890F1C0 (out, owner, key): 0x08B0EC60(frame +0x60, owner) fills a record that is copied to frame +0x18; a non-zero first word
// returns at once. 0x089624EC(key) answers its argument, a pair {object +0, counted block +4} (an empty one zeroes frame +0x10 /
// +0x14). Otherwise, under the lock at object +0x6C (0x08B34888 / 0x08B34B24), 0x08B2CB18(object + 8, record word +0x10, 0x80) gives
// a handle, stored at frame +0x10; the block's use count rises four times and falls three (releases), a 0x18-byte control block
// {vtable 0x08CC2F90, counts 1 / 1, handle, object, block} is allocated (0x08B62344) at frame +0x14 and
// 0x08B8E380(frame +0x14, handle, handle) links it. `out` is assigned {frame +0x10, frame +0x14} like a shared pointer (a changed
// block counts up, the old one is released); frame +0x14 is released again. When out's first word is non-zero a closure
// {0x0890EF6C, out, pointer, record word +0x10} is registered with 0x08AC0C38(owner, closure pointer, closure, 1) and
// 0x08AC0B50() runs.
GT_FUNCTION(0x0890F1C0u, read_file_into_shared_buffer, Void, (Game &game, Ptr<Object_0890F1C0> out, u32 owner, u32 key)) {
    GT_FRAME(0xD0u);
    GT_LOCAL(Object_08AC0C38_2, local_0, 0u);
    GT_LOCAL(u32[3], local_8, 8u);
    GT_LOCAL(u32, local_14, 0x14u);
    get_file_status(game, frame.at(0x60u), owner);
    u32 from = frame.at(0x60u);
    u32 to = frame.at(0x18u);
    for (; from != frame.at(0x90u); from += 0x10u, to += 0x10u) {  // the callee's record, four words at a time
        put(game, to, word(game, from));
        put(game, to + 4u, word(game, from + 4u));
        put(game, to + 8u, word(game, from + 8u));
        put(game, to + 0xCu, word(game, from + 0xCu));
    }
    put(game, to + 8u, word(game, from + 8u));
    put(game, to, word(game, from));
    put(game, to + 4u, word(game, from + 4u));
    const u32 size = word(game, frame.at(0x28u));  // record word +0x10
    if (word(game, frame.at(0x18u)) != 0u) {         // the record's first word says "already done"
        return;
    }
    const Ptr<Object_0890F1C0_pair_value> pair_value = func_089624EC(game, key);  // answers its a0: the pair_value is the key itself
    const Ptr<Object_08BBD3B4> shared = pair_value->shared;
    if (shared == 0u) {
        local_8[2] = 0u;
        local_14 = 0u;
    } else {
        const Ptr<Object_08ACD404_1> lock = address_of(shared->lock);
        RecursiveLock_acquire(game, lock);
        const u32 handle = allocate_aligned_block_3(game, address_of(shared->allocator), size, 0x80u);
        RecursiveLock_release(game, lock);
        const Ptr<Object_088AFBA4_owner_v2> block = pair_value->block;
        const Ptr<Object_08BBD3B4> object = pair_value->shared;
        if (block != 0u) {
                             Ptr<Object_0890F1C0_address> use_count = address_of(block->use_count);
                             use_count->f0 += 1u;
                         }
        local_8[2] = handle;
        if (block != 0u) {
            {
                Ptr<Object_0890F1C0_address> use_count = address_of(block->use_count);
                use_count->f0 += 1u;
            }
            {
                Ptr<Object_0890F1C0_address> use_count = address_of(block->use_count);
                use_count->f0 += 1u;
            }
        }
        const Ptr<Object_08BAEEBC> control = static_cast<u32>(operator_new(game, 0x18u));
        control->f4 = 1u;
        control->method_table = methods_08CC2F90;
        control->f8 = 1u;
        control->fC = handle;
        control->f10 = object;
        control->f14 = block;
        if (block != 0u) {
                             Ptr<Object_0890F1C0_address> use_count = address_of(block->use_count);
                             use_count->f0 += 1u;
                         }
        local_14 = control;
        if (block != 0u) release_counted(game, block);
        if (local_14 == 0u) {
            // the allocation failed: the object gives the handle back
            const Ptr<Object_08ACD404_1> inner_lock = address_of(object->lock);
            RecursiveLock_acquire(game, inner_lock);
            free_block_3(game, address_of(object->allocator), handle);
            const u32 count = get_largest_free_block_size(game, address_of(object->allocator));
            if (count == object->capacity) (void)move_pending_nodes_to_list(game, inner_lock);
            RecursiveLock_release(game, inner_lock);
        }
        if (block != 0u) release_counted(game, block);
        ignore_variadic_arguments(game, address_of(local_14), handle, handle);
        if (block != 0u) release_counted(game, block);
    }
    // out = {frame +0x10, frame +0x14}, a shared-pointer assignment
    Ptr<Object_088AFBA4_owner_v2> held = local_14;
    const Ptr<Object_088AFBA4_owner_v2> previous = out->previous;
    out->f0 = local_8[2];
    if (held != previous) {
        if (held != 0u) {
                               Ptr<Object_0890F1C0_address> use_count = address_of(held->use_count);
                               use_count->f0 += 1u;
                           }
        const Ptr<Object_088AFBA4_owner_v2> old = out->previous;
        if (old != 0u) release_counted(game, old);
        out->previous = held;
        held = local_14;
    }
    if (held != 0u) release_counted(game, held);
    const u32 pointer = out->f0;
    if (pointer == 0u) {
        return;
    }
    local_8[0] = pointer;
    local_0.f0 = 0x0890EF6Cu;
    local_8[1] = size;
    local_0.f4 = out;
    call_with_pair_in_high_half(game, owner, address_of(local_8[0]), &local_0, 1u);
    func_08AC0B50(game);
}

} // namespace gt::game
