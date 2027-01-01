// Structured rewrites of functions from 08911544 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CF2.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Initialises the small state record at `self` (a0) from the float (f12): the value at +0, a zero at +4, +8 and +0xC,
// 0.5f at +0x10 and the byte 1 at +0x14; returns 1.
GT_FUNCTION(0x08911544u, init_smoother, Word, (Game &game, Ptr<Object_08911544> self, float value)) {
    self->f0 = value;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0.5f;
    self->f14 = 1u;
    return 1u;
}

// Initialises the small state record at `self` (a0) from the float (f12): the value at +0, a zero at +4, +8 and +0xC,
// 0.5f at +0x10 and the byte 1 at +0x14; returns 1.
GT_FUNCTION(0x0891156Cu, reset_smoother, Void, (Game &game, Ptr<Object_08911044> self, float value)) {
    self->f0 = value;
    self->last_value = 0.0f;
    self->level = 0.0f;
    self->fC = 0u;
    self->factor = 0.5f;
    self->steps = 1u;
}

// Once (the byte at +0x29 clear): sets it, fills the records at +0x44 (from the word at +0x34) and at +0x68 (from the
// word at +0x3C) with 0x08ABB984 and marks them at +0xD, then tail-calls 0x08911130 on the object (a0). When the byte
// is already set, returns it.
GT_FUNCTION(0x089116D0u, initialize_records_once, Word, (Game &game, Ptr<Object_08911130> object)) {
    const Ptr<Object_08AB91D8> first = address_of(object->f44);
    const Ptr<Object_08AB91D8> second = address_of(object->f68);
    {
        GT_FRAME(0x20u);
        const Saved saved(game.rt, game.ctx, frame, {{19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x10u}});
        const u32 flag = object->f29;
        if (flag != 0u) {
            return flag;
        }
        const u32 head = object->head;
        object->f29 = 1u;
        first->f4 = head;
        first->f8 = 0u;
        first->fC = 0u;
        broadcast_to_listeners(game, first, 0u);
        first->fD = 1u;
        const u32 tail = object->tail;
        second->f8 = 0u;
        second->f4 = tail;
        second->fC = 0u;
        broadcast_to_listeners(game, second, 0u);
        second->fD = 1u;
    }
    return copy_listener_answer(game, object);
}

// Returns 5 unless the word at self +0x10 is exactly 2, in which case 8.
GT_FUNCTION(0x08915D9Cu, func_08915D9C, Word, (Game &game, Ptr<Object_08910B8C_1> self)) {
    const u32 other = self->f10 ^ 2u;
    return other != 0u ? 5u : 8u;
}

// Adds `amount` (a1) to each of the `count` (signed word at +0) words at +4, +8, ... of `list` (a0); nothing when the
// count is not positive. Leaves v0 as the last comparison, 1, or the count when it is not positive.
GT_FUNCTION(0x08915DB4u, add_to_each_word, Void, (Game &game, Ptr<u32> list, u32 amount)) {
    const s32 count = signed_of(*list);
    if (count <= 0) return;
    Ptr<u32> cursor = list;
    s32 index = 0;
    u32 more;
    do {
        cursor[1u] += amount;
        ++index;
        ++cursor;
        more = static_cast<u32>(index) < static_cast<u32>(signed_of(*list)) ? 1u : 0u;
    } while (more != 0u);
}

// With `value` (a1) non-null: stores it at self +0 and at self +0xC the result of 0x08AF6EA8(value, 0x08CA1A38). Leaves
// v0 = value (the call's result when it ran).
GT_FUNCTION(0x08916138u, set_value_and_find_index, Void, (Game &game, Ptr<Object_08916138> self, Ptr<Object_088C7844_1> value)) {
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        if (value != 0u) {
            self->f0 = value;
            const u32 answer = find_entry_index_by_name(game, value, text_08CA1A38);
            self->index = answer;
        }
    }
}

// The byte at +8 of the 0x08CF205C table entry indexed by `index` (a2).
GT_FUNCTION(0x089161B4u, func_089161B4, Word, (Game &game, u32, u32, u32 index)) {
    const Ptr<Object_089161B4_entry> entry = &g_08CF205C + index;
    return entry->f8;
}

// Tail-calls 0x089161F0 with (0, 0xFFFF).
GT_FUNCTION(0x089162D8u, func_089162D8, Word, (Game &game)) {
    return init_or_destroy_static_record(game, 0u, 0xFFFFu);
}

// Tail-calls 0x089161F0 with (1, 0xFFFF).
GT_FUNCTION(0x089162E4u, func_089162E4, Word, (Game &game)) {
    return init_or_destroy_static_record(game, 1u, 0xFFFFu);
}

// Under the heap lock of the sub-object at object +0x38 (a0): copies the four floats of `source` (a1) to the vector at
// object +0x28, then tail-calls heap_unlock on +0x38 with v0 = the vector.
GT_FUNCTION(0x0891635Cu, set_four_floats_under_lock, Void, (Game &game, Ptr<Object_0891635C> object, Ptr<float> source)) {
    const Ptr<float> vector = address_of(object->vector);
    const u32 lock = object + 0x38u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        gt_libc_page_heap_heap_lock(game, lock);
        for (u32 i = 0u; i < 4u; ++i) vector[i] = source[i];
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

// Copies the four floats at `source` (a1) to the frame and calls 0x0891635C with the global object 0x08CF205C and the
// copy; returns what that call leaves in v0.
GT_FUNCTION(0x089163C4u, set_global_four_floats, Void, (Game &game, u32, Ptr<Vector4> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float[4], local_0, 0u);
    const Saved saved(game.rt, game.ctx, frame, {{31u, 0x10u}});
    const float x = source->x;
    const float y = source->y;
    const float z = source->z;
    const float w = source->w;
    local_0[0] = x;
    local_0[1] = y;
    local_0[2] = z;
    local_0[3] = w;
    set_four_floats_under_lock(game, pointer_cast<Object_0891635C>(&g_08CF205C), &local_0[0]);
}

// Under the heap lock of the sub-object at object +0x38 (a0): stores the x of `vector` (a1) at object +0x1C, its z at
// +0x24 and its y at +0x20, then tail-calls heap_unlock on +0x38 with v0 = object +0x1C.
GT_FUNCTION(0x08916408u, store_vector_under_lock, Void, (Game &game, Ptr<Object_08916408> object, Ptr<Vector3> vector)) {
    const u32 lock = object + 0x38u;
    {
        GT_FRAME(0x10u);
        const Saved saved(game.rt, game.ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
        gt_libc_page_heap_heap_lock(game, lock);
        const Ptr<Vector3> target = address_of(object->vector);
        const float x = vector->x;
        const float y = vector->y;
        const float z = vector->z;
        target->x = x;
        target->z = z;
        target->y = y;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
