// Functions that share the helpers of this file.
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"


namespace gt::game {

using namespace structured;

// Gives the holder's object (self+4) the pair at source: a value into +0xF0 and a shared-pointer control block into +0xF4,
// retaining the new block and releasing the old one.
GT_FUNCTION(0x0886BB40u, set_held_shared_pair, Word, (Game &game, Ptr<Object_0886BB40> self, Ptr<Object_0886BB40_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0886BB40_object> object = self->f4;
    const u32 value = source->f0;
    const u32 current = object->current_value;
    object->fF0 = value;
    const u32 incoming = source->control;
    if (incoming == current) return object;
    Ptr<Object_0886BB40_object> result = object;
    if (incoming != 0u) {
        count_up(game, incoming + 4u);
        result = 1u;
    }
    const u32 old = object->current_value;
    if (old != 0u) {
        result = 1u;
        if (count_down(game, old + 4u)) {
            call_virtual(game, old, 8u, {old});
            if (count_down(game, old + 8u)) result = call_virtual(game, old, 0xCu, {old}).v0;
        }
    }
    object->current_value = incoming;
    return result;
}

// Passes the time base in seconds to the current object's virtual slot 0x11C (unless the flag byte is set), then to slot 0x120.
GT_FUNCTION(0x08A1AAB8u, Class_08CD0698_update_current_with_time, Word, (Game &game, Ptr<Object_08A1A8C0> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A1AAB8_object> object = get_value_locked(game, self);
    if (object == 0u) return 0u;
    if (query_exit_game_flag(game) != 0u) return 0x08D00000u;
    const Ptr<Object_08A1AAB8_block> block = g_global_manager;
    const u32 skip = g_notify_disabled;
    const float ticks = static_cast<float>(block->ticks);
    const float seconds = psp_mul(ticks, float_of(0x358637BDu));
    if (skip == 0u) call_virtual(game, object, 0x11Cu, {object}, {seconds});
    const Ptr<Object_08A1AAB8_table> table = object->table;
    const u32 target = table->target;
    frame.close();
    low_word_before(game, table);
    return call_address(game, target, {object}, {seconds}).v0;
}

// Static constructor (construct = 1) or destructor (0) of the globals around 0x08D474C0-0x08D477F0, only when priority is 0xFFFF.
GT_FUNCTION(0x08B12490u, init_or_destroy_globals_3, Word, (Game &game, u32 construct, u32 priority)) {
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        LightMutex_create(game, &g_file_request_mutex);
        Class_08CD7EB0_construct(game, pointer_cast<Object_08C4C920>(&g_08D477D4), data_08D47554, 0x280u, 0x14u);
        Class_08CB6AC8_construct(game, &g_save_key_block_object, text_08CB4B60, table_save_key_block);
        frame.close();
        return Class_08CB6AF8_construct(game, &g_08D474C0, text_08CB4B74, 0x40u);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    Class_08CB6AF8_destroy(game, &g_08D474C0);
    Class_08CB6AC8_destroy(game, &g_save_key_block_object);
    Class_08CD7EB0_destroy(game, pointer_cast<Object_08C4C920>(&g_08D477D4));
    frame.close();
    return LightMutex_delete_mutex(game, &g_file_request_mutex);
}

// Closes the thread handle at self+0xC (nothing when negative) under the heap lock, allocating the 0x4C00 block at self+0x964C
// if it is still missing; the handle becomes -1.
GT_FUNCTION(0x08B30110u, stop_adhoc_matching, Void, (Game &game, Ptr<Object_08B2F44C> self)) {
    const u32 handle = self->matching_id;
    if (static_cast<s32>(handle) < 0) return;
    GT_FRAME(0x20u);
    platform::net_adhoc_matching_stop(game, handle);
    const u32 first = raise_thread_priority(game);
    const u32 thread = func_08B35214(game);
    gt_libc_page_heap_heap_lock(game, thread);
    platform::net_adhoc_matching_delete(game, self->matching_id);
    if (self->block_slot.block == 0u) {
        self->block_slot.block = allocate_memory_block(game, 0x4C00u, 0u);
        clear_reserved_region(game, 0u);
    }
    gt_libc_page_heap_heap_unlock(game, thread);
    func_08B2E0A4(game, first);
    self->matching_id = 0xFFFFFFFFu;
}

} // namespace gt::game
