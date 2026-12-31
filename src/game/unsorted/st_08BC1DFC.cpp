// Structured rewrites of functions from 08BC1DFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC4.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CD7.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/shared.hpp"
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
namespace st_08BC1DFC {

using namespace gt::game::structured;

} // namespace st_08BC1DFC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC1DFC;

// Drops the shared pointer held at +4 of this (a0). When that is set, the slot in the frame is filled through 0x08B93CD8 and 0x08BC1CB4,
// the pointer the slot then holds is released through 0x08B60804 (and 0x08B93554 when that count runs out), unless it is the empty string
// 0x08D75298, and +4 is cleared.
GT_FUNCTION(0x08BC1DFCu, Class_08CC5270_clear_named_handlers, Void, (Game &game, Ptr<Object_08BC1DFC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B93CD8, slot, 4u);
    const Ptr<Object_08BBCFA0> value = self->f4;
    if (value == 0u) return;
    String_construct_characters(game, &slot, pointer_cast<u8>(self->string_data), frame.at(1u));
    clear_handlers_by_name(game, value, pointer_cast<Object_08BC1CB4_1>(&slot));
    const u32 handle = slot.string_data;
    const u32 body = handle - 0xCu;
    if (body != data_shared_empty_cell) {
        const u32 remaining = exchange_and_add(game, handle - 4u, 0xFFFFFFFFu);
        if (signed_of(remaining) <= 0) free_memory_3(game, body);
    }
    self->f4 = 0u;
}

// Destroys the holder at a0: its vtable becomes 0x08CC5270, and an object held at +4 is moved into a temporary in the frame (through
// 0x08B93CD8 and 0x08BC1CB4) and released the same way as in 0x08BC1DFC. The vtable ends as 0x08CC5288, which is the answer.
GT_FUNCTION(0x08BC1F40u, Class_08CC5270_destroy, Word, (Game &game, Ptr<Object_08BC1DFC> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08B93CD8, moved, 4u);
    const Ptr<Object_08BBCFA0> held = self->f4;
    self->method_table = pointer_cast<Object_08BBD540_table>(methods_08CC5270);
    if (held != 0u) {
        String_construct_characters(game, &moved, pointer_cast<u8>(self->string_data), frame.at(1u));
        clear_handlers_by_name(game, held, pointer_cast<Object_08BC1CB4_1>(&moved));
        const u32 object = moved.string_data;
        const u32 inner = object - 0xCu;
        if (inner != data_shared_empty_cell) {
            const u32 remaining = exchange_and_add(game, object - 4u, 0xFFFFFFFFu);
            if (signed_of(remaining) <= 0) free_memory_3(game, inner);
        }
    }
    self->method_table = pointer_cast<Object_08BBD540_table>(methods_08CC5288);
    return methods_08CC5288;
}

// Tears down the object at a0 and sets its vtable to 0x08CC4310 and then to its own. It releases the shared members at +0x53C, +0x38,
// +0x2C, +0x1C, +0x14 and +0xC and the pair at +0x528, and takes one use from the owner at +4. When that was the last use, the
// held block at owner+0x38 is handed on: its table's first entry is tail-called with the block and the released pointer, else
// the owner is passed to 0x08B64654.
GT_FUNCTION(0x08BC26B0u, Class_08CC4310_destroy, Void, (Game &game, Ptr<Object_088FC794> self)) {
    Ptr<Object_088FC794_object> owner = pointer_cast<Object_088FC794_object>(self->owner.user);
    Ptr<Object_08BC26B0_block> block = 0u;
    u32 released = 0u;
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CC4310;
        RecursiveLock_acquire(game, address_of(owner->lock));
        if (owner->lock.node.f0 != 0u && u8_at(game, owner + 0x30u) == 0u) {
            put8(game, owner + 0x30u, 1u);
            wait_releasing_lock(game, address_of(owner->lock));
            put8(game, owner + 0x30u, 0u);
        }
        RecursiveLock_release(game, address_of(owner->lock));
        free_ring_nodes(game, address_of(self->ring_list));
        release_block(game, self->f53C);
        const u32 pair = self->f528.f4;
        if (pair != 0u) {
            call_virtual(game, pair, 0u, {pair, self->f528.created_object});
            self->f528.f4 = 0u;
            self->f528.created_object = 0u;
        }
        self->f6C.third_method_table = methods_08CC5454;
        self->f6C.second_method_table = methods_08CC5438;
        self->f6C.third_method_table = methods_08CC4320;
        self->f6C.second_method_table = methods_08CD7118;
        self->f6C.method_table = methods_08CC4338;
        self->f3C = methods_08CC4358;
        release_block(game, self->f38);
        release_block(game, self->f2C);
        release_block(game, self->f1C);
        release_block(game, self->second_block);
        release_block(game, self->first_block);
        owner = pointer_cast<Object_088FC794_object>(self->owner.user);
        RecursiveLock_acquire(game, address_of(owner->lock));
        if (owner->lock.node.f0 != 0u) {
            const u32 uses = owner->lock.node.f0 - 1u;
            owner->lock.node.f0 = uses;
            if (uses == 0u) {
                const u32 held = owner->lock.node.f8.count;
                if (held != 0u) {
                    block = owner->lock.node.f8.interrupt_state;
                    released = held;
                    owner->lock.node.f8.count = 0u;
                    owner->lock.node.f8.interrupt_state = 0u;
                }
                if (u8_at(game, owner + 0x30u) != 0u) pulse_first_waiter(game, address_of(owner->lock));
            }
            RecursiveLock_release(game, address_of(owner->lock));
            if (released != 0u) call_virtual(game, released, 8u, {released});
            if (block == 0u) return;
        } else {
            RecursiveLock_release(game, address_of(owner->lock));
            const Ptr<Object_08BC26B0_block> held = owner->lock.node.f8.interrupt_state;
            if (held != 0u) {
                call_virtual(game, held, 0u, {held, owner->lock.node.f8.count});
                owner->lock.node.f8.interrupt_state = 0u;
                owner->lock.node.f8.count = 0u;
            }
            func_08B28BE0(game);
        }
    }
    if (block != 0u) {
        const Ptr<u32> table = block->f0;
        call_address(game, *table, {block, released});
        return;
    }
    operator_delete(game, owner);
}

// Stores a new 8-byte object (vtable 0x08CC4F50, its second part set by 0x08C7464C from the value in a2) in the slot at a1. The old
// occupant of the slot, when there was one, is released by tail-calling its vtable's +4 entry with the occupant as a0; otherwise the
// answer is 0.
GT_FUNCTION(0x08BC3AC0u, Class_08CC4F20_replace_with_new_holder, Word, (Game &game, u32, Ptr<Object_08BC3AC0_1> slot, u32 source)) {
    Ptr<Object_08BBE3D0> result = 0u;
    Ptr<Object_08BBE3D0> previous = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08BBE3D0> object = static_cast<u32>(operator_new(game, 0x8u));
        object->method_table = pointer_cast<Object_08BC3AC0_vtable>(methods_08CC4F50);
        share_counted_buffer_3(game, object + 4u, source);
        previous = slot->f0;
        slot->f0 = object;
        result = previous;
    }
    if (previous == 0u) return result;
    const Ptr<Object_08BC3AC0_vtable> vtable = previous->method_table;
    low_word_before(game, vtable);
    return call_address(game, vtable->f4, {previous}).v0;
}

// Fills the record at a0 with a new 0x14-byte block: 100.0 and 1000.0 as floats at +0 and +4 and three parts set up by 0x08BC52E0,
// 0x08BC53B0, 0x08BC5480 and 0x08BC5550. The record is then initialised by 0x08BC5178 and its flag byte at +8 set. Answers the record.
GT_FUNCTION(0x08BC55DCu, Class_08CC4CD0_construct_with_default_block, Word, (Game &game, Ptr<Object_08BC55DC> record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC55DC_object> object = static_cast<u32>(operator_new(game, 0x14u));
    init_static_plain_once(game);
    object->f0 = 100.0f;
    init_static_object_four(game);
    object->f4 = 1000.0f;
    init_static_object_eight(game);
    object->f8 = 0u;
    init_static_object_once(game);
    object->fC = 0u;
    object->f10 = 0u;
    record->f0 = 0u;
    record->f4 = 0u;
    record->f8 = 0u;
    init_block_with_static_pair(game, record, object, 0u);
    record->f8 = 1u;
    return record;
}

// Creates a 0x18-byte block (0x08B62344) for the record at a0, sets it up through 0x08BC5B70 and 0x08BC5C54 and its floats (1.0 at +0xC
// and +0x10), clears the record and wires it with 0x08BC5A08. The record's flag byte at +8 is set. Answers the record.
GT_FUNCTION(0x08BC5CE0u, Class_08CC4940_construct_with_new_object, Word, (Game &game, Ptr<Object_08B9BD70> record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC5CE0_block> block = static_cast<u32>(operator_new(game, 0x18u));
    init_static_sized_once(game);
    init_static_object_once_2(game);
    block->f10 = 1.0f;
    block->f0 = 0u;
    block->f4 = 0u;
    block->f8 = 0u;
    block->fC = 1.0f;
    block->f14 = 0u;
    record->f0 = 0u;
    record->f4 = 0u;
    record->f8 = 0u;
    wrap_handle_with_static_pair(game, record, block, 0u);
    record->f8 = 1u;
    return record;
}

// Creates a 0x14-byte block (0x08B62344) and sets it up through 0x08BC624C, with the floats 1.0 at +0, +4 and +8 and 0.5 at +0xC. The
// record at a0 is cleared and filled by 0x08BC60E4 from the block; its flag byte at +8 is set afterwards. Answers the record.
GT_FUNCTION(0x08BC62ECu, Class_08CC4428_construct_with_default_block, Word, (Game &game, Ptr<Object_08BC62EC> record)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BC62EC_block> block = static_cast<u32>(operator_new(game, 0x14u));
    init_static_sized_once_2(game);
    block->f8 = 1.0f;
    block->fC = 0.5f;
    block->f0 = 1.0f;
    block->f4 = 1.0f;
    block->f10 = 0u;
    record->f0 = 0u;
    record->f4 = 0u;
    record->f8 = 0u;
    init_block_with_static_pair_2(game, record, block, 0u);
    record->f8 = 1u;
    return record;
}

} // namespace gt::game

