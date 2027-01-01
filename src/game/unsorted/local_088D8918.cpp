// Functions that share the helpers of this file.
#include "gt/globals/08CD0.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08C1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Starts an object once its 64-bit deadline (+0x700) has been reached by its clock (+0x90). With none armed, one is armed and,
// if `flag` is set, waited for frame by frame. Returns 1 when started (now or before), 0 when the deadline is not waited out.
GT_FUNCTION(0x088D8918u, start_when_deadline_reached, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 flag)) {
    GT_FRAME(0x10u);
    if (self->race_session.channel.fE8 != 0u) return 1u;
    if (func_088D9E58(game, self) != 0u) set_flag_if_state_holds(game, self);

    const u32 stored_low = word(game, self + 0x700u);
    const u32 stored_high = word(game, self + 0x704u);
    bool fire = true;
    if ((stored_low | stored_high) != 0u) {
        const u32 now_high = self->timestamp_high;
        if (static_cast<s32>(now_high) < static_cast<s32>(stored_high)) return 0u;
        if (now_high == stored_high && self->timestamp_low < stored_low) return 0u;
    } else {
        const u64 deadline = func_088D9C24(game, self, stored_high, self->timestamp_low, self->timestamp_high);
        const u32 low = static_cast<u32>(deadline);
        const u32 high = static_cast<u32>(deadline >> 32);
        put(game, self + 0x700u, low);
        put(game, self + 0x704u, high);
        if ((flag & 0xFFu) == 0u) return 0u;
        const u32 now_high = self->timestamp_high;
        if (static_cast<s32>(now_high) < static_cast<s32>(high)) {
            fire = false;
        } else if (now_high == high) {
            fire = self->timestamp_low >= low;
        }
    }
    if (!fire) {
        // Wait one frame at a time; 08B1A844 answering non-zero ends the wait early.
        while (query_exit_game_flag(game) == 0u) {
            sleep_microseconds(game, 0x2710u);
            const u32 deadline_high = word(game, self + 0x704u);
            const u32 now_high = self->timestamp_high;
            const u32 deadline_low = word(game, self + 0x700u);
            const u32 now_low = self->timestamp_low;
            if (static_cast<s32>(now_high) < static_cast<s32>(deadline_high)) continue;
            if (now_high == deadline_high && now_low < deadline_low) continue;
            break;
        }
    }

    release_shared_slots(game, word(game, self + 0x14u));
    const u32 started = self->race_session.channel.fE8;
    put(game, self + 0x6C0u, 0xFFFFFFFFu);
    put(game, self + 0x6C4u, 0xFFFFFFFFu);
    if (started == 0u) {
        const Ptr<Object_088CEF14_4> stream = word(game, self + 0x14u);
        self->race_session.channel.fE8 = 1u;
        func_088FE2EC(game, stream);
        signal_waiter_locked(game, self + 0x6CCu);
        destroy_and_delete_global_thread(game, word(game, self + 0x6C8u));
        put(game, self + 0x6C8u, 0u);
    }
    reset_contents_under_lock(game, word(game, self + 0x14u));
    destroy_two_shared_pointer_members(game, self + 0x6A4u);
    const Ptr<Object_088D8918_holder> holder = self->race_session.channel.fA8;
    put(game, self + 0x6B4u, 0u);
    self->race_session.channel.fA8 = 0u;
    release_block(game, holder);
    put(game, self + 0x700u, 0u);
    put(game, self + 0x704u, 0u);
    put(game, self + 0x64Cu, 0u);
    put(game, self + 0x650u, 0u);
    return 1u;
}

// Under the lock 0x08CF6250: when the singleton 0x08CF6240 is null and the list of 08A17698 is not empty, copies the first node's
// holder to 0x08CF6244, then creates the 0x130-byte object, initialises it, stores it in the singleton and runs its vtable +8.
GT_FUNCTION(0x08A17818u, create_pending_singleton, Void, (Game &game)) {
    GT_FRAME(0x30u);
    gt_libc_page_heap_heap_lock(game, &g_pending_request_mutex);
    Ptr<Object_08A17818_list> list = get_static_ring(game);
    if (list->f0 != list && g_pending_singleton == 0u) {
        list = get_static_ring(game);
        const Ptr<Object_08A17818_holder> node = list->f0;
        if (node + 8u != &g_pending_singleton_string) {
            String_assign(game, &g_pending_singleton_string, address_of(node->text));
            if (node + 0xCu != &g_pending_listener) {
                const u32 incoming = node->incoming_value;
                if (incoming != 0u) gt_core_object_retain_weak(game, incoming);
                const u32 outgoing = g_pending_listener;
                if (outgoing != 0u) gt_core_object_release_weak(game, outgoing);
                g_pending_listener = node->incoming_value;
            }
        }
        list = get_static_ring(game);
        const Ptr<Object_08A17818_holder> holder = list->f0;
        func_08B5C094(game, pointer_cast<Object_08B5C094>(holder));
        const u32 stored = holder->incoming_value;
        if (stored != 0u) gt_core_object_release_weak(game, stored);
        const u32 value = holder->text;
        if (value - 0xCu != &g_empty_string_sentinel && static_cast<s32>(exchange_and_add(game, value - 0x4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, value - 0xCu);
        }
        free_memory(game, holder);
        const u32 previous = g_pending_singleton_string;
        const Ptr<Object_08C18CE4> allocated = static_cast<u32>(operator_new(game, 0x130u));
        Class_08CD7C08_construct(game, pointer_cast<Object_08B0DBF8>(allocated));
        allocated->method_table = methods_08CD05C0;
        if (func_08B0EA48(game, allocated, previous) != 0u) {
            allocated->f30 = 0x08A17A0Cu;
            allocated->f34 = 0u;
            allocated->f68 = 1u;
            g_pending_singleton = allocated;
            allocated->f10C = 1u;
            allocated->f128 = 0u;
            allocated->f124 = 0u;
            allocated->f120 = 0u;
            put(game, g_pending_singleton + 0x7Cu, 0u);
            put(game, g_pending_singleton + 0x74u, 0x08A17428u);
            put(game, g_pending_singleton + 0x78u, 0u);
            const u32 object = g_pending_singleton;
            call_virtual(game, object, 8u, {object});
        } else {
            call_virtual(game, allocated, 4u, {allocated});
        }
    }
    gt_libc_page_heap_heap_unlock(game, &g_pending_request_mutex);
}

} // namespace gt::game
