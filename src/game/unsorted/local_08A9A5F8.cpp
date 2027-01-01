// Functions that share the helpers of this file.
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Initialises an object from a source range: base constructor, vtable, buffer sized from the source range, then copies the
// range through 0x08C2DC4C and stores its end, clearing the byte at +0x20.
GT_FUNCTION(0x08A9A5F8u, hArray_construct_7, Word, (Game &game, Ptr<hArray> self, Ptr<Object_08A5D7F0_1> source)) {
    GT_FRAME(0x30u);
    hObject_construct_2(game, pointer_cast<Object_0881C378>(self), source);
    self->method_table = pointer_cast<Object_08A9997C_inner>(methods_of_hArray);
    const u32 size = (source->f18 - source->begin) & ~3u;
    self->elements.f0[0u] = 0u;
    self->elements.f0[1u] = 0u;
    self->elements.capacity[0u] = 0u;
    const Ptr<u32> buffer = allocate_memory(game, size, 4u);
    const u32 end = buffer + size;
    self->elements.f0[0u] = buffer;
    self->elements.f0[1u] = buffer;
    const Ptr<u8> begin = source->begin;
    const Ptr<u32> finish = source->f18;
    self->elements.capacity[0u] = end;
    const Ptr<u32> result = copy_holder_range_into_h(game, begin, finish, buffer);
    self->elements.f0[1u] = result;
    self->f20 = 0u;
    return result;
}

// Drains queue number `index` (+0 entries of 0x10 bytes, +4 count, +0xC head): sends each entry's four words through 0x08AD98F0,
// then, under the lock, drops it and advances the head modulo the capacity; returns the last head (or the count if empty).
GT_FUNCTION(0x08AD9958u, drain_queue, Word, (Game &game, u32 index)) {
    constexpr Ptr<Object_08AD9958_manager> manager = pointer_cast<Object_08AD9958_manager>(&g_sound_system_state);
    GT_FRAME(0x10u);
    const Ptr<Object_08AD9958_queue> queue = manager->queue_array + index * 16u;
    s32 count = signed_of(queue->count);
    u32 result = static_cast<u32>(count);
    while (count > 0) {
        const u32 head = queue->head;
        const Ptr<Object_08AD9958_entry> entry = queue->entries + head * 16u;
        call_if_entry_enabled(game, entry->f0, entry->f4, entry->f8, entry->fC);
        call_enter_hook(game);
        const s32 next = signed_of(queue->head + 1u);
        const s32 capacity = manager->capacity;
        if (capacity == 0) {
            game.rt.unsupported(0x08AD99C8u, 0x000001CDu, "break 0, 7: queue capacity is zero");
            return static_cast<u32>(next);
        }
        queue->count -= 1u;
        const u32 new_head = static_cast<u32>(remainder(next, capacity));
        queue->head = new_head;
        result = new_head;
        call_leave_hook(game);
        count = signed_of(queue->count);
    }
    return result;
}

// (pool, ...description arguments incl. three on the stack): builds the description at frame+0x10 with 0x08B0029C, adds an
// item for it to the pool's list with 0x08B02938 (taking the list's first entry with 0x08AFD748 when non-empty), and returns
// the item's index among the 240-byte items, or -1 when none was added.
GT_FUNCTION(0x08B03BD0u, add_item_and_get_index, Word, (Game &game, Ptr<Object_088A386C_1> pool, Ptr<Object_088A82F8_2> rec, Ptr<Vector3> pair, Ptr<Vector4> quad, Ptr<Vector3> trip, Ptr<Vector3> trip_b, u32 six, u32 seven)) {
    Frame frame(game, 0x110u);
    const Ptr<Object_08AFD994_1> list = pool->list;
    const u32 extra0 = u8_at(game, frame.at(0x110u));
    const u32 extra1 = word(game, frame.at(0x114u));
    const u32 extra2 = u8_at(game, frame.at(0x118u));
    put(game, frame.at(0u), extra0);
    put(game, frame.at(4u), extra1);
    put(game, frame.at(8u), extra2);
    initialize_state(game, frame.at(0x10u), rec, pair, quad, trip, trip_b, six & 0xFFu, seven & 0xFFu);
    const Ptr<Object_08AFD67C> item = add_record(game, list, frame.at(0x10u));
    if (item == 0u) return 0xFFFFFFFFu;
    Ptr<Object_08AFD994_1> owner = pool->list;
    const Ptr<Object_08B03BD0_first> first = owner->record_array.row_count;
    if (first != owner->record_array.constraint_count) {
        update_downward_query(game, item, first->f0);
        owner = pool->list;
    }
    const Ptr<Object_08AFD524> base = pointer_cast<Object_08AFD524>(owner->record_array.begin);
    return static_cast<u32>(signed_of(item - base) >> 4) * 0xEEEEEEEFu;
}

} // namespace gt::game
