// Structured rewrites of functions from 08B21B10 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (mode, arg): mode 1 with arg 0xFFFF calls 0x08B21CA4(0) and tail-calls 0x08B21928(0x08D68B74); mode 0 with arg 0xFFFF tail-calls
// 0x08B219D0(0x08D68B74); otherwise returns 0xFFFF for modes 0/1 and 1 for the rest.
GT_FUNCTION(0x08B21B10u, construct_or_destroy_default_packet, Word, (Game &game, u32 mode, u32 arg)) {
    if (mode == 1u) {
        if (arg != 0xFFFFu) return 0xFFFFu;
        {
            GT_FRAME(0x10u);
            reset_default_packet(game);
        }
        return func_08B21928(game, table_destroy_methods);
    }
    if (mode != 0u) {
        return 1u;
    }
    if (arg != 0xFFFFu) return 0xFFFFu;
    {
        GT_FRAME(0x10u);
    }
    return Class_08CD9518_destroy(game, table_destroy_methods);
}

// (self): stores self+4 at self+0xF0, calls 0x08B21C64 with self, then stores the result at self+0xF4.
GT_FUNCTION(0x08B21C74u, cache_data_pointers, Void, (Game &game, Ptr<Object_08B21C74> self)) {
    GT_FRAME(0x10u);
    self->fF0 = self + 4u;
    const u32 answer = func_08B21C64(game, pointer_cast<Object_08B21C64>(self));
    self->fF4 = answer;
}

// (): zero-fills the 0x08D68B7C record via 0x08B215B8(rec, 0, 0, 0, 0) and tail-calls 0x08B21C74(rec).
GT_FUNCTION(0x08B21CA4u, reset_default_packet, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        build_packet(game, pointer_cast<Object_08B215B8>(&g_default_packet), 0u, 0u, 0u, 0u);
    }
    cache_data_pointers(game, &g_default_packet);
}

// (self): sets the vtable 0x08CD9538, calls 0x08B2235C(child) when word(self+0x30) is set (a1 = self), then 0x08C4FB20(self+0x40),
// 0x08B28DC4(self+4), and tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B22414u, Class_08CD9538_destroy_and_free, Void, (Game &game, Ptr<Object_0892B9DC> self)) {
    const Ptr<Object_0892B9DC_1> child = pointer_cast<Object_0892B9DC_1>(self->mutex.channel.f4);
    self->method_table = methods_08CD9538;
    {
        GT_FRAME(0x10u);
        if (child != 0u) remove_object_node_locked(game, child, self);
        Class_08CD95B0_destroy(game, self + 0x40u);
        LightMutex_delete_mutex(game, self + 4u);
    }
    operator_delete(game, self);
}

// (self): sets the vtable 0x08CD9538, calls 0x08B2235C(child) when word(self+0x30) is set (a1 = self), then 0x08C4FB20(self+0x40),
// and tail-calls 0x08B28DC4(self+4).
GT_FUNCTION(0x08B2246Cu, Class_08CD9538_destroy, Word, (Game &game, Ptr<Object_0892B9DC> self)) {
    const Ptr<Object_0892B9DC_1> child = pointer_cast<Object_0892B9DC_1>(self->mutex.channel.f4);
    self->method_table = methods_08CD9538;
    {
        GT_FRAME(0x10u);
        if (child != 0u) remove_object_node_locked(game, child, self);
        Class_08CD95B0_destroy(game, self + 0x40u);
    }
    return LightMutex_delete_mutex(game, self + 4u);
}

// (self): sets the vtable 0x08CD9538, calls 0x08B2235C(child) when word(self+0x30) is set (a1 = self), then 0x08C4FB20(self+0x40),
// and tail-calls 0x08B28DC4(self+4).
GT_FUNCTION(0x08B224BCu, func_08B224BC, Word, (Game &game, Ptr<Object_0892B9DC> self)) {
    const Ptr<Object_0892B9DC_1> child = pointer_cast<Object_0892B9DC_1>(self->mutex.channel.f4);
    self->method_table = methods_08CD9538;
    {
        GT_FRAME(0x10u);
        if (child != 0u) remove_object_node_locked(game, child, self);
        Class_08CD95B0_destroy(game, self + 0x40u);
    }
    return LightMutex_delete_mutex(game, self + 4u);
}

// (value): locks the heap, calls 0x08B2E05C() and walks the list at word(0x08D68C90) calling 0x08B23DA8(node->obj, value, v0, v1)
// until one answers non-zero (1), otherwise 0; unlocks the heap and returns that answer.
GT_FUNCTION(0x08B23E50u, has_newer_path_match, Word, (Game &game, u32 value)) {
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, data_path_match_heap_lock);
        const u64 both = func_08B2E05C(game);
        const u32 answer_v0 = static_cast<u32>(both);
        const u32 answer_v1 = static_cast<u32>(both >> 32);
        u32 answer = 0u;
        for (Ptr<Object_08B23E50_node> node = g_path_match_node_head; node != 0u; node = node->next) {
            const u32 answer_2 = is_newer_path_match(game, node->container, value, answer_v0, answer_v1);
            if (answer_2 != 0u) {
                answer = 1u;
                break;
            }
        }
        gt_libc_page_heap_heap_unlock(game, data_path_match_heap_lock);
        return answer;
    }
}

// (self): sets the vtable 0x08CD9600, calls 0x08B28BE0(self+0x70), 0x08B28BE0(self+0x44), 0x08B28DC4(self+0x1C), 0x08B24A0C(self),
// then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08B241E8u, Class_08CD9600_destroy_and_free, Void, (Game &game, Ptr<Object_08B240C0> self)) {
    self->method_table = methods_08CD9600;
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
        func_08B28BE0(game);
        LightMutex_delete_mutex(game, self + 0x1Cu);
        func_08B24A0C(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

// (self, amount): locks self+0x1C, calls 0x08B24A60(self, amount) when amount is non-zero, unlocks, computes
// remaining = word(self+0x18) - word(self+0xC) and tail-calls 0x08B28C74(self+0x70) when remaining is non-zero.
GT_FUNCTION(0x08B246F4u, advance_read_and_signal, Word, (Game &game, Ptr<Object_08B242AC> self, u32 amount)) {
    u32 result = 0u;
    const u32 lock = self + 0x1Cu;
    u32 remaining;
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, lock);
        if (amount != 0u) advance_read_position(game, self, amount);
        const u32 total = self->capacity;
        const u32 used = self->count;
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
        remaining = total - used;
    }
    if (remaining != 0u) return signal_waiter_locked(game, self + 0x70u);
    return result;
}

} // namespace gt::game
