// Structured rewrites of functions from 08B18C78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD9.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B18C78 {

using namespace gt::game::structured;

} // namespace st_08B18C78
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B18C78;

// Forwards to the virtual at +0x18 of `other` with the word at object+4; a null `other` answers 0. Arguments: object, other.
GT_FUNCTION(0x08B18C78u, pass_value_to_other, Word, (Game &game, Ptr<Object_08B18C78> object, Ptr<Object_08B18C78_1> other)) {
    if (other == 0u) {
        return 0u;
    }
    const Ptr<Object_08B18C78_table> table = other->f0;
    const u32 field_4 = object->f4;
    const u32 method = table->method;
    return call_pointer(game, method, {other, field_4}).v0;
}

// Fills the record at `out` through the virtual at +0x14 of `object` (a3), or zeroes it (two words and a byte) without one. Returns out.
GT_FUNCTION(0x08B194E0u, fill_record_or_clear, Void, (Game &game, Ptr<Object_08B194E0> out, u32, u32 third, Ptr<Object_08B194E0_3> object, u32 fifth)) {
    GT_FRAME(0x10u);
    if (object != 0u) {
        const Ptr<Object_08B194E0_table> table = object->table;
        call_address(game, table->handler, {out, object, third, fifth});
    } else {
        out->f0 = 0u;
        out->f4 = 0u;
        out->f8 = 0u;
    }
}

// When the byte at object+0x60 is set: clears it, runs 0x08B28C74 on the object, then 0x08B1B99C on the pointer at +0x5C and clears that.
GT_FUNCTION(0x08B19F60u, deactivate_and_release, Void, (Game &game, Ptr<Object_08B19F60> object)) {
    GT_FRAME(0x10u);
    const u32 active = u8_at(game, object + 0x60u);
    if (active != 0u) {
        put8(game, object + 0x60u, 0u);
        signal_waiter_locked(game, address_of(object->f0));
        destroy_and_delete_global_thread(game, word(game, object + 0x5Cu));
        put(game, object + 0x5Cu, 0u);
    }
}

// Runs 0x08B34888 on the object, sets its byte at +0x2C, then runs 0x08B34CA0 and 0x08B34B24 on it.
GT_FUNCTION(0x08B19FB0u, set_flag_and_wake_waiters, Void, (Game &game, Ptr<Object_08B19FB0> object)) {
    {
        GT_FRAME(0x10u);
        RecursiveLock_acquire(game, address_of(object->lock));
        put8(game, object + 0x2Cu, 1u);
        move_pending_nodes_to_list(game, address_of(object->lock));
    }
    RecursiveLock_release(game, address_of(object->lock));
}

// Runs the handler at object+0x18, when set, with the word at +0x1C; then 0x08B19FEC on object+0x10.
GT_FUNCTION(0x08B19FF4u, release_queued_reference, Void, (Game &game, Ptr<Object_08B19FF4> object)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B19FF4_slot> slot = address_of(object->slot);
        const u32 handler = slot->handler;
        low_word_before(game, slot);
        if (handler != 0u) call_address(game, handler, {slot->f4});
    }
    func_08B19FEC(game, address_of(object->f10));
}

// Under the lock at 0x08D689E4: sets the flag byte at 0x08D68A2D and, when the byte at 0x08D68A2E is clear, runs 0x08B1A9E4.
GT_FUNCTION(0x08B1AB08u, request_shutdown, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, &g_shutdown_lock);
        const u32 flag = g_shutdown_hold_flag;
        g_shutdown_requested = 1u;
        if (flag == 0u) run_shutdown_callbacks(game);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, &g_shutdown_lock));
}

// Resets the object's members and the words at +0x84..+0x90, then tail-calls 0x08B1AFF4(object+0x98, a1 as left, 0x411A, 0).
GT_FUNCTION(0x08B1BC98u, func_08B1BC98, Void, (Game &game, Ptr<Object_08B1BC98> object)) {
    const Ptr<Object_08ACD7F4_1> member = object + 0x98u;
    {
        GT_FRAME(0x10u);
        LightMutex_create(game, address_of(object->mutex));
        reset_ring_state_2(game, object + 0x28u);
        func_08B1BC10(game, object + 0x78u);
        put(game, object + 0x84u, 0u);
        put(game, object + 0x88u, 0u);
        put(game, object + 0x8Cu, 0u);
        put(game, object + 0x90u, 0u);
        func_08B1AFB8(game, member);
    }
    func_08B1AFF4(game, member, 0u, 0x411Au, 0u);
}

// Under the object's own lock: updates three members and adds 1 to the float counter at +0x90.
GT_FUNCTION(0x08B1BCFCu, record_timed_sample, Word, (Game &game, Ptr<Object_08B1BCFC> object)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, object);
        record_interval(game, address_of(object->interval));
        advance_three_slot_index(game, address_of(object->three_slot_index));
        advance_five_slot_cursor(game, address_of(object->five_slot_cursor));
        object->sample_counter += 1.0f;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

// Bit writer: appends the low `count` (t0) bits of the 64-bit value in value_low:value_high, most significant first. The stream has the output
// pointer at +4, the byte being filled at +8 and the bits already in it at +0xC. Returns that byte.
GT_FUNCTION(0x08B1CA60u, write_bits, Void, (Game &game, Ptr<Object_08B1C920> stream, u32, u32 value_low, u32 value_high, u32 count)) {
    u64 value = (static_cast<u64>(value_high) << 32 | value_low) << ((0x40u - count) & 63u);
    u32 pending = stream->current_byte;
    u32 cursor = stream->cursor;
    u32 bits = stream->bit_count;
    s32 left = signed_of(count);
    while (left != 0) {
        const s32 room = signed_of(8u - bits);
        s32 take = left;
        if (room < left) take = room;
        left -= take;
        pending |= static_cast<u32>(value >> ((bits + 0x38u) & 63u));
        bits += static_cast<u32>(take);
        if (bits == 8u) {
            *Ptr<u8>{cursor} = pending;
            bits = 0u;
            ++cursor;
            pending = 0u;
        }
        value <<= static_cast<u32>(take) & 63u;
    }
    const u32 last = pending & 0xFFu;
    if (bits != 0u) *Ptr<u8>{cursor} = last;
    stream->bit_count = bits;
    stream->cursor = cursor;
    stream->current_byte = last;
}

// Constructor: vtable 0x08CD9350, 0x08B28DCC(object+4, first, second), then first at +0x2C, second at +0x30 and 0 at +0x34.
GT_FUNCTION(0x08B1CF70u, Class_08CD9350_construct, Word, (Game &game, Ptr<Object_08B1CEF0> object, Ptr<Object_08B1CF70_1> first, u32 second)) {
    GT_FRAME(0x10u);
    object->method_table = pointer_cast<Object_08AD3638_vtable>(methods_08CD9350);
    const u32 result = LightMutex_create(game, address_of(object->mutex));
    object->mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(first);
    object->mutex.channel.f4 = second;
    object->mutex.channel.head = 0u;
    return result;
}

} // namespace gt::game

