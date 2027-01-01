// Functions from 08B44000 on, in address order.
#include "gt/globals/08CDA.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"

namespace gt::game {

using namespace structured;

// add_or_refresh_record_2 with other constants:
GT_FUNCTION(0x08B447B0u, remove_entry_for_request, Word, (Game &game, Ptr<Object_08B44698_1> first, Ptr<Object_08B08450> second)) {
    GT_FRAME(0x10u);
    return remove_requested_entry(game, second, first);
}

// Destructor: vtable at 0, releases the member at 0, the one at +0x12C and the one at +0xCC, then tail-calls the base.
GT_FUNCTION(0x08B44818u, Class_08CDA9A0_destroy, Word, (Game &game, Ptr<Object_08B08450> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_088EAB7C_vtable>(methods_08CDA9A0);
        release_held_members_3(game, self);
        LightMutex_delete_mutex(game, self + 0x12Cu);
        Class_08CDA710_destroy(game, address_of(self->allocator));
    }
    return func_08B08420(game, pointer_cast<Object_08B08420>(self));
}

// 0x08B45054 (constructor): 0x08B08840(a0), vtable 0x08CDA9A0 at a0+0, +0xC0 = -1, the 0xAD..0xC8 bytes/words cleared,
// 0x08B2C350(a0+0xCC), 0x08B28DCC(a0+0x12C), 0x08B3EB80(a0+0x154), a0+0x454 / a0+0x654 zeroed (0x200 bytes each),
// a0+0x854 (0x80 bytes), block+0x480 = 0x80, block+0x484 = 0, 0x08B3F75C(a0+0x8DC, a0+0xCC), the 0x910..0x98C words cleared,
// 0x08B3FA98(a0+0xBB8), the globals 0x08D69500 / 0x08D694FC zeroed and the tail 0x08B3FF98(a0).
GT_FUNCTION(0x08B45054u, Class_08CDA9A0_construct, Word, (Game &game, Ptr<Object_08B08450> self)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08B41560_table> block = self + 0x454u;  // s1: the 0x480 / 0x484 words below are offsets of it
    Class_08CD79F8_construct_2(game, pointer_cast<Object_08B08420>(self));
    self->method_table = pointer_cast<Object_088EAB7C_vtable>(methods_08CDA9A0);
    self->request_id = 0xFFFFFFFFu;
    self->busy_flag = 0u;
    self->owner = 0u;
    self->fB4 = 0u;
    self->flags[0u] = 0u;
    self->flags[1u] = 0u;
    self->flags[2u] = 0u;
    self->flags[3u] = 0u;
    self->flags[4u] = 0u;
    self->fBC = 0u;
    self->pass_count = 0u;
    self->held_members = 0u;  // the delay slot of the jal
    init_manager_member(game, address_of(self->allocator));
    LightMutex_create(game, address_of(self->mutex));
    reset_all_slots_2(game, self + 0x154u);
    gt_libc_memset(game, self + 0x454u, 0u, 0x200u);
    gt_libc_memset(game, self + 0x654u, 0u, 0x200u);
    gt_libc_memset(game, address_of(self->table.used_flags[0u]), 0u, 0x80u);
    block->capacity = 0x80u;
    block->used_count = 0u;  // the delay slot of the jal
    reset_record_and_slot_map_2(game, address_of(self->slot_map), self + 0xCCu);
    self->timestamps[0u] = 0u;
    self->timestamps[1u] = 0u;
    self->record_id = 0xFFFFFFFFu;
    self->timestamps[2u] = 0u;
    self->timestamps[3u] = 0u;
    self->timestamps[4u] = 0u;
    self->timestamps[5u] = 0u;
    self->timestamps[6u] = 0u;
    self->timestamps[7u] = 0u;
    self->throttle_state = 0u;
    self->group_limit = 0u;
    self->slot_kind = 0u;
    self->scale = 0u;
    self->current_value = 0u;
    self->search_flag = 0u;
    self->f988 = 0u;
    self->f98C = 0u;  // the delay slot of the jal
    reset_record_2(game, address_of(self->list_entry));
    g_global_thread_object = 0u;
    g_global_thread_buffer = 0u;
    frame.close();
    return reset_state_record(game, self);
}

// Thunk: calls 0x08B456D0 with the two arguments exchanged.
GT_FUNCTION(0x08B45EB8u, dispatch_message_2, Word, (Game &game, Ptr<Object_08B456D0_1> first, Ptr<Object_08B08450> second)) {
    return dispatch_message(game, second, first);
}

// Maps the result of the call on a1: busy -> 0, 0 -> 1, errors stay negative.
GT_FUNCTION(0x08B46374u, Class_08CDAAB8_try_connect_ptp, Word, (Game &game, Ptr<Object_08B46270>, u32 handle)) {
    GT_FRAME(0x10u);
    const u32 status = platform::net_adhoc_ptp_connect(game, handle, 0, 1);
    u32 result = 0u;
    if (status != 0x80410709u) {
        if (status == 0u) {
            result = 1u;
        } else {
            result = static_cast<s32>(status) < -1 ? status : 0xFFFFFFFFu;
        }
    }
    return result;
}

GT_FUNCTION(0x08B463CCu, func_08B463CC, Void, (Game &)) {
}

GT_FUNCTION(0x08B464D0u, func_08B464D0, Word, (Game &game, Ptr<Object_08B46270> self)) {
    return gt_libc_page_heap_heap_lock(game, self + 0x48u);
}

GT_FUNCTION(0x08B464D8u, func_08B464D8, Word, (Game &game, Ptr<Object_08B46270> self)) {
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x48u));
}

// Forwards the handle of a1 to one of two routines by the flag at +0x32.
GT_FUNCTION(0x08B467DCu, Class_08CDAAB8_close_socket, Word, (Game &game, Ptr<Object_08B46270>, Ptr<Object_08B467DC_1> object)) {
    const u32 flag = object->f32;
    if (flag != 0u) {
        return platform::net_adhoc_pdp_delete(game, object->f0, 0);
    } else {
        return platform::net_adhoc_ptp_close(game, object->f0, 0);
    }
}

// Handles event 0x80410B03: calls virtuals +0x14, +0x4C and tail-calls +0x18.
GT_FUNCTION(0x08B46800u, handle_adhoc_error_event, Word, (Game &game, Ptr<Object_08B46800> self, u32 a1, u32 event)) {
    u32 method;
    {
        GT_FRAME(0x10u);
        if (event != 0x80410B03u) return 0x80410B03u;
        call_pointer(game, self->f0->f14, {self, a1});
        const Ptr<Object_08B46800_again> table = self->f0;
        call_pointer(game, table->callback, {self, table});
        const Ptr<Object_08B46800_again> again = self->f0;
        method = again->f18;
    }
    return call_address(game, method, {self}).v0;
}

GT_FUNCTION(0x08B46868u, func_08B46868, Word, (Game &game, u32 first, u32 second, Ptr<Object_08B46800> object)) {
    return handle_adhoc_error_event(game, object, first, second);
}

// 0x08B46D9C
GT_FUNCTION(0x08B46D9Cu, Class_08CDAAB8_open_ptp_connection, Word, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B3F7CC> source, u32 flag_word)) {
    Frame frame(game, 0x40u);
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_08838DA8_1> object_base = self + 0x70u;
    const u32 record = frame.at(0x0u);
    if (u8_at(game, self + 0x8Cu) == 0u) return 0xFFFFFFFFu;
    func_08B3FF90(game, record, source);
    const u32 first = func_08B3F8A0(game, record);
    const u32 second = func_08B3FA54(game, record);
    const s32 handle = platform::net_adhoc_ptp_open(game, object_base, 0, first, second & 0xFFFFu, 0x2000, 0x0007A120, 0x1E, 0);
    if (handle < 0) {
        return 0xFFFFFFFFu;
    }
    const s32 status = platform::net_adhoc_ptp_connect(game, handle, 0, flag);
    if (status != 0x80410709u && status < 0) {
        platform::net_adhoc_ptp_close(game, handle, 0);
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08B46D9C_object> object = call_pointer(game, self->method_table->fA0, {self, 0x2400u}).v0;
    object->handle = handle;
    set_six_byte_key(game, address_of(object->key), object_base);
    copy_record_4(game, address_of(object->record), record);
    put8(game, object + 0x30u, 1u);
    append_new_record(game, self, object);
    return object->handle;
}

// When the byte at self + 0x8C is set, sends `message` to `destination` with platform::net_adhoc_pdp_send: the socket is the word
// held by the object at self + 0x38, the address comes from func_08B3F8A8, the port from func_08B3FA54 (its low half), the data
// from get_data_with_optional_size, the length from func_08B47BB4, the timeout is 1000000 and the flag is the low byte of `options`.
// Returns 1 when that call's result is non-negative and 0 otherwise (also when the byte is clear).
GT_FUNCTION(0x08B47134u, Class_08CDAAB8_send_datagram, Word, (Game &game, Ptr<Object_08B46270> self, Ptr<u16> message, u32 destination, u32 options)) {
    const u32 nonblocking = options & 0xFFu;
    GT_FRAME(0x20u);
    u32 sent = 0u;
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 socket = self->socket_holder->f0;
        const u32 address = func_08B3F8A8(game, destination);
        const u32 port = func_08B3FA54(game, pointer_cast<Object_08B3FA54>(Ptr<Object_08B3F8A8>(destination)));
        const u32 data = get_data_with_optional_size(game, message, 0u);
        const u32 length = func_08B47BB4(game, message);
        const s32 status = platform::net_adhoc_pdp_send(game, socket, address, port & 0xFFFFu, data, length, 1000000, nonblocking);
        sent = status >= 0 ? 1u : 0u;
    }
    return sent;
}

// 0x08B471FC (a0 = object, a1 = holder pointer, mark = a flag byte): reset_record_2(sp + 8, a1) then
// func_08B3F8A0(sp + 8) names the record func_08C7AE50(holder's object, name, sp, a0 + 0x8D, sp + 4, 0, 1)
// reads (sp + 4 = 0x2400). A non-negative answer with a clear flag calls the object's virtual +0xB0 with
// (object, sp + 8, a0 + 0x8D, sp + 4); otherwise v0 stays the call's answer.
GT_FUNCTION(0x08B471FCu, receive_datagram, Void, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B4665C_1> holder, u32 mark)) {
    const u32 flag = mark & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(Object_08B3F7CC, local_8, 8u);
    reset_record_2(game, &local_8);
    const u32 object = holder->socket;
    local_4 = 0x2400u;
    const u32 name = func_08B3F8A0(game, address_of(local_8));
    const s32 answer = platform::net_adhoc_pdp_recv(game, object, name, frame.at(0u), self + 0x8Du, address_of(local_4), 0u, 1);
    if (answer >= 0 && flag == 0u) {
        call_pointer(game, self->method_table->stream_message_handler, {self, address_of(local_8), self + 0x8Du, local_4});
        return;
    }
}

// Sends one queue record {table[0], 0xB0E, state} per flagged node of the list at self + 0x2C (func_08C7AE18; both arrays are on the stack),
// then handles each answered record by its state bits: virtuals 0x94 / 0xA4 of self, or accept_connection / 08B471FC / 08B4665C.
GT_FUNCTION(0x08B472ACu, poll_and_service_connections, Void, (Game &game, Ptr<Object_08B46270> self)) {
    GT_FRAME(0x40u);
    const SavedAndReloaded saved(game, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                  {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    VariableFrame arrays(game, 0u);
    VisibleRegisters visible(game);
    const Ptr<Object_08B1F928> list = address_of(self->record_map);
    visible.set(0u, list);
    visible.set(1u, self);
    visible.set(7u, frame.at(0u));
    visible.set(8u, frame.at(0u));
    const u32 count = count_linked_list_nodes_unlocked(game, pointer_cast<Object_08B1FDB0>(list));
    if (count == 0u) return;
    const Ptr<Object_08B472AC_record> records = arrays.alloca_bytes(count * 0xCu, 0x1Eu, 4u);
    const Ptr<u32> pointers = arrays.alloca_bytes(count * 4u, 0x1Eu, 4u);

    u32 filled = 0u;
    for (Ptr<Object_0886B5A4> node = list->head; node != 0u; node = node->next) {
        const Ptr<Object_08B1FD24_1> table = node->f0;
        if (table->f30 == 0u) continue;
        const Ptr<Object_08B472AC_record> record = records + 0xCu * filled;
        pointers[filled] = table;
        ++filled;
        record->f4 = 0xB0Eu;
        record->f0 = table->f0;
        record->f8 = 0u;
        if (filled == count) break;
    }

    visible.set(0u, pointers);
    visible.set(2u, records);
    visible.set(5u, filled);
    const s32 answer = platform::net_adhoc_poll_socket(game, records, filled, 0, 1);
    if (answer == 0) return;
    if (answer != 0x80410717u && answer < 0) return;

    for (u32 index = 0u; index != filled; ++index) {
        const Ptr<Object_08B472AC_record> record = records + 0xCu * index;
        visible.set(2u, index);
        visible.set(3u, record);
        visible.set(4u, pointers + 4u * index);
        const u32 state = record->f8;
        if (state == 0u) continue;
        if ((state & 0xB0Eu) == 0u) continue;
        const Ptr<Object_08B4665C_1> object = pointers[index];
        visible.set(0u, object);
        if ((state & 0xB00u) != 0u) {
            visible.set(2u, index + 1u);
            call_virtual(game, self, 0x94u, {self, object});
            call_virtual(game, self, 0xA4u, {self, object->socket});
            continue;
        }
        const Ptr<Object_08B3F7CC> name = address_of(object->name);
        visible.set(6u, name);
        if (u8_at(game, object + 0x31u) != 0u) {
            accept_connection(game, self, object);
            continue;
        }
        u32 mark = 0u;
        if (has_nonzero_key(game, name) != 0u) mark = has_matching_entry(game, self, name) != 0u ? 1u : 0u;
        visible.set(6u, mark);
        if (u8_at(game, object + 0x32u) != 0u) receive_datagram(game, self, object, mark);
        else receive_stream_messages(game, self, object, mark);
        if (mark == 0u) continue;
        visible.set(2u, index + 1u);
        call_virtual(game, self, 0x94u, {self, object, mark});
        call_virtual(game, self, 0xA4u, {self, object->socket});
    }
}

// Runs the object's two virtuals around a setup call and counts it.
GT_FUNCTION(0x08B47530u, Class_08CDAAB8_service_connections_and_count, Word, (Game &game, Ptr<Object_08B46270> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B400F0_table> table = self->method_table;
    const u32 begin = table->begin;
    low_word_before(game, table); call_address(game, begin, {self});
    poll_and_service_connections(game, self);
    const Ptr<Object_08B400F0_table> again = self->method_table;
    call_pointer(game, again->service_callback, {self});
    const u32 count = g_connection_count + 1u;
    g_connection_count = count;
    return count;
}

// 0x08B47648: constructor of a 0x4800-byte block: vtable, three sub-objects, eight 0x16-byte records, clears a flag run and
// ends in a tail call with the block at +0x8D.
GT_FUNCTION(0x08B47648u, Class_08CDAAB8_construct_2, Word, (Game &game, Ptr<Object_08B46270> self)) {
    {
        GT_FRAME(0x20u);
        Class_08CDAB78_construct(game, pointer_cast<Object_08B47C50>(self));
        self->method_table = pointer_cast<Object_08B400F0_table>(methods_08CDAAB8);
        LightMutex_create(game, address_of(self->mutex));
        reset_record_2(game, self + 0x76u);
        put8(game, self + 0x8Cu, 0u);
        const u64 both = func_08B2E05C(game);
        self->base_time_low = static_cast<u32>(both);
        self->base_time_high = static_cast<u32>(both >> 32);
        self->handler_handle = 0xFFFFFFFFu;
        Ptr<Object_08B3F7CC> record = self + 0x489Cu;
        for (u32 i = 0u; i != 8u; ++i) {
            reset_record_2(game, record);
            ++record;
        }
        func_08B1FDA4(game, address_of(self->record_map));
        put8(game, self + 0x70u, 0u);
        for (u32 k = 1u; k <= 5u; ++k) put8(game, self + 0x70u + k, 0u);
    }
    return gt_libc_memset(game, self + 0x8Du, 0u, 0x4800u);
}

GT_FUNCTION(0x08B47AACu, func_08B47AAC, Word, (Game &game, Ptr<u8> dest)) {
    return gt_libc_memset(game, dest, 0u, 1328u);
}

GT_FUNCTION(0x08B47AB8u, func_08B47AB8, Void, (Game &game, Ptr<u8> dest)) {
    gt_libc_memset(game, dest, 0u, 0x530u);
}

GT_FUNCTION(0x08B47AC4u, func_08B47AC4, Void, (Game &)) {
}

GT_FUNCTION(0x08B47ACCu, func_08B47ACC, Void, (Game &)) {
}

GT_FUNCTION(0x08B47B28u, func_08B47B28, Word, (Game &game, Ptr<Object_08B47B28> record, Ptr<Object_08B47B28_1> object)) {
    if (object != 0u) {
        const u32 answer = record->answer;
        object->f0 = answer; }
    return record + 0x18u;
}

GT_FUNCTION(0x08B47B40u, func_08B47B40, Word, (Game &game, Ptr<Object_08B47B28> record, Ptr<Object_08B47B28_1> object)) {
    return func_08B47B28(game, record, object);
}

GT_FUNCTION(0x08B47B48u, func_08B47B48, Word, (Game &, u32 base, u32 offset)) {
    return base + 0x18u + offset;
}

GT_FUNCTION(0x08B47B54u, func_08B47B54, Word, (Game &game, u32 base, u32 offset)) {
    return func_08B47B48(game, base, offset);
}

// Calls on with the smaller of the halfword count and a2.
GT_FUNCTION(0x08B47B5Cu, copy_payload, Word, (Game &game, Ptr<Object_08B47B5C> self, Ptr<Object_0880D054_2> source, u32 wanted)) {
    u32 count = self->payload_size;
    const u32 smaller = wanted < count ? 1u : 0u;
    if (smaller != 0u) count = wanted;
    return gt_libc_memcpy(game, source, address_of(self->payload_buffer), count);
}

GT_FUNCTION(0x08B47BB4u, func_08B47BB4, Word, (Game &game, Ptr<u16> message)) {
    return *message + 0x1Cu;
}

GT_FUNCTION(0x08B47BC0u, get_data_with_optional_size, Word, (Game &game, Ptr<u16> self, Ptr<Object_08B47BC0_1> out)) {
    GT_FRAME(0x10u);
    if (out != 0u) out->size = func_08B47BB4(game, self);
    return self;
}

GT_FUNCTION(0x08B47C00u, load_from_bytes, Word, (Game &game, Ptr<Object_0880D054_2> self, Ptr<u8> from, u32 length)) {
    GT_FRAME(0x10u);
    u32 ok = 0u;
    if (length >= 0x1Cu) {
        gt_libc_memcpy(game, self, from, length);
        put16(game, self, length - 0x1Cu);
        ok = 1u;
    }
    return ok;
}

GT_FUNCTION(0x08B47CBCu, func_08B47CBC, Void, (Game &game, Ptr<Object_08B47CBC> self, u32 second, u32 first)) {
    self->f8 = first;
    self->f4 = second;
}

GT_FUNCTION(0x08B47CC8u, func_08B47CC8, Void, (Game &game, Ptr<Object_08B47CC8> self, u32 second, u32 first)) {
    self->f1C = first;
    self->f18 = second;
}

GT_FUNCTION(0x08B47CD4u, func_08B47CD4, Void, (Game &game, Ptr<Object_08B47CD4> self, u32 second, u32 first)) {
    self->f24 = first;
    self->f20 = second;
}

GT_FUNCTION(0x08B47DCCu, func_08B47DCC, DoubleWord, (Game &game, Ptr<Object_08B47DCC> self)) {
    return pair(self->f40, self->f44);
}

// Finds in the list at +0x30 the item whose first word is a1; 0 without one.
GT_FUNCTION(0x08B47DD8u, find_item_by_key, Word, (Game &game, Ptr<Object_08B47DD8> self, u32 key)) {
    Ptr<Object_08B47DD8_node> node = self->head;
    Ptr<Object_08B47DD8_result> found = 0u;
    while (node != 0u) {
        const Ptr<Object_08B47DD8_result> item = node->item;
        const u32 first = item->f0;
        if (first == key) {
            found = item;
            break;
        }
        node = node->next;
    }
    return found;
}

GT_FUNCTION(0x08B47E20u, func_08B47E20, Word, (Game &game, Ptr<Object_08B47E20> self)) {
    const Ptr<Object_08B47E20_vtable> vtable = self->method_table;
    const u32 method = vtable->f7C;
    low_word_before(game, method);
    return call_pointer(game, method, {self}).v0;
}

// Asks a1 (virtual +0x9C) for a handler and tail-calls it on self.
GT_FUNCTION(0x08B47E34u, dispatch_to_handler, Word, (Game &game, Ptr<Object_08B47E34> self, Ptr<Object_08B47E34_1> object)) {
    u32 handler = 0u;
    u32 argument_value = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B47E34_table> table = object->f0;
        const Ptr<Object_08B47E34_owner> owner = self->owner;
        const u32 method = table->method;
        const u32 key = owner->f14;
        const Ptr<Object_08B47E34_result> found = call_pointer(game, method, {object, key, owner}).v0;
        if (found == 0u) return found;
        handler = found->f4;
        if (handler == 0u) return found;
        argument_value = found->f8;
    }
    return call_address(game, handler, {self, argument_value}).v0;
}

// func_08A5D8D4 with other constants:
GT_FUNCTION(0x08B47E90u, func_08B47E90, Void, (Game &game, Ptr<Object_08B47E90> self, u32, u32 value_40, u32 value_44)) {
    self->f40 = value_40;
    self->f44 = value_44;
}

// ---- 0x08B47FD8 (a0 = object, a1/a2/a3 = record words): allocate two 0x10-byte blocks, fill the
// first with the record, hand both to 0x08C524C4, then tail-call 0x08B1FBEC with the second. ----
GT_FUNCTION(0x08B47FD8u, append_three_word_record, Word, (Game &game, Ptr<Object_08B47FD8> self, u32 word1, u32 word2, u32 word3)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C524C4_1> first = allocate_aligned_block_3(game, self->f28, 0xCu, 0x10u);
    if (first != 0u) {
        first->word1 = word1;
        first->word2 = word2;
        first->word3 = word3;
    }
    const Ptr<Object_0886B5A4> second = allocate_aligned_block_3(game, self->f28, 0xCu, 0x10u);
    if (second != 0u) func_08C524C4(game, second, first);
    frame.close();
    return append_node_to_doubly_linked_list(game, address_of(self->list_node), second);
}

} // namespace gt::game
