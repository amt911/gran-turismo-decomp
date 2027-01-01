// Functions from 088EC000 on, in address order.
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08CE9.hpp"
#include "gt/globals/08D47.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x088EC09C (a0 = object): read the count through 0x08B0979C / 0x08B099A4 and return 4 when the
// +0xAC virtual reports, 3 when neither +0xB8 nor the 0x560 limit trips, and 0 with a 0x08B0A998
// tick (0x2E or 0x2D) otherwise.
GT_FUNCTION(0x088EC09Cu, check_status_with_timeout, Word, (Game &game, Ptr<Object_088EC09C> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B099A4> block = func_08B0979C(game);
    const u32 count = get_timeout(game, block, 0u);
    const u32 total = (count << 6) - (count << 2);
    const Ptr<Object_088EC09C_object> object = self->f538;
    const u32 first = call_pointer(game, object->method_table->fAC, {object}).v0;
    if (first != 0u) { low_word_before(game, 4u); return 4u;  }
    const Ptr<Object_088EC09C_object> object2 = self->f538;
    const u32 second = call_pointer(game, object2->method_table->fB8, {object2}).v0;
    if (second != 0u) {
        func_08B0A998(game, 0x2Eu);
        return 0u;
    }
    if (total < self->timeout) {
        func_08B0A998(game, 0x2Du);
        return 0u;
    }
    return 3u;
}

// 0x088EC328 (a0 = index, a1 = value, a2 = object): call the +0x74 virtual, store a1 and the result in the a0*4-selected
// slot at +0x598/+0x5A8, then tail-call 0x08B0A338 with the +0xB and +0x38 fields of the stored result.
GT_FUNCTION(0x088EC328u, assign_slot_entry, Void, (Game &game, u32 index, u32 value, Ptr<Object_088EC328_2> self)) {
    GT_FRAME(0x20u);
    const u32 block = self + 0xECu;
    const Ptr<Object_088EC328_object> object = self->f538;
    const u32 result = call_pointer(game, object->method_table->f74, {object}).v0;
    gt_libc_page_heap_heap_lock(game, block);
    self->f598[index] = value;
    self->f5A8[index] = result;  // the sw sits in the 0x08B3457C call's delay slot: written before it runs
    gt_libc_page_heap_heap_unlock(game, block);
    func_08B0979C(game);
    frame.close();
    func_08B0A338(game);
}

GT_FUNCTION(0x088EC61Cu, release_entry_2, Word, (Game &game, u32, u32 argument_value, Ptr<Object_088EC61C_2> state)) {
    constexpr u32 kGuardOffset = 0x4E8u;
    GT_FRAME(0x20u);
    const Ptr<Object_088EC61C_guard> guard = address_of(state->guard);
    for (;;) {
        const u32 current = guard->f0;
        if (current == 0u) {
            guard->f0 = 2u;
            break;
        }
        if (current == 4u) break;
        sleep_microseconds(game, 0x1F4u);
    }
    const Ptr<Object_088EC61C_holder> holder = state->holder;
    const Ptr<s8> answer = call_pointer(game, holder->f0->f74, {holder, argument_value}).v0;
    u32 index = state->f4EC;
    if (index != state->f4F0) {
        for (;;) {
            const Ptr<u32> entry = state + index * 40u + 4u;
            if (*entry == answer) {
                *entry = 0u;
                break;
            }
            index = static_cast<u32>((static_cast<s32>(index) + 1) % 4);
            if (index == state->f4F0) break;
        }
    }
    if (answer != 0u) {
        const s32 which = *answer;
        if (which >= 0 && which < 4) {
            const u32 lock = state + 0xC4u;
            const u32 callback = state->callback;
            if (callback != 0u) call_pointer(game, callback, {static_cast<u32>(which), state->fBC});
            gt_libc_page_heap_heap_lock(game, lock);
            const Ptr<Object_088EC61C_table> table = state->table;
            table->entries[*answer] = 0xFFFFu;
            state->table->f1A = 0u;
            gt_libc_page_heap_heap_unlock(game, lock);
            const Ptr<u32> slot = func_088EEE98(game, state->f118, static_cast<u32>(*answer));
            *slot = 0u;
        }
    }
    if (guard->f0 == 2u) guard->f0 = 0u;
    return 1u;
}

// The object's +0x538 holder runs virtual 0xD4, registers the record's text (when there is one) and a second name (ids to *first_out / *second_out
// through virtual 0x74), then submits a 0x40-byte request record built in the frame. Returns the 0x74 result for that last id.
// record: {text, length, .., byte +9, word +0x1C}.
GT_FUNCTION(0x088EC7D8u, submit_text_request, Word, (Game &game, Ptr<Object_088EC7D8> self, Ptr<Object_088EC7D8_1> record, Ptr<u32> first_out, Ptr<u32> second_out)) {
    GT_FRAME(0x70u);
    const u32 request = frame.at(0u);
    // The prologue's saves: callees see them, and the epilogue reloads the registers from the frame.
    const SavedAndReloaded saved(game, frame, {{16u, 0x50u}, {17u, 0x54u}, {18u, 0x58u}, {19u, 0x5Cu}, {20u, 0x60u}, {21u, 0x64u}, {30u, 0x68u}, {31u, 0x6Cu}});
    VariableFrame stack(game, 0u);  // for the alloca below
    const u32 holder = self->holder;
    call_virtual(game, holder, 0xD4u, {holder, record, first_out, second_out});
    s32 first_id = -1;
    if (record->f0 != 0u && record->f4 != 0u) {
        const u32 length = record->f4;
        const Ptr<Object_0880D054_2> buffer = stack.alloca_bytes(g_text_request_buffer, 0x1Eu, 4u);
        const Ptr<Object_088EC7D8_tail> tail = buffer + length;
        buffer->buffer[0u] = 0u;
        buffer->buffer[1u] = 0u;
        buffer->buffer[2u] = 0u;
        buffer->buffer[3u] = 0u;
        tail->f0 = 3u;
        tail->f5 = 0u;
        tail->f4 = 0u;
        gt_libc_memcpy(game, buffer, record->f0, length);
        const u32 writer = self->holder;
        const u32 kind = static_cast<u32>(s16_at(game, &g_text_request_kind));
        first_id = static_cast<s32>(call_virtual(game, writer, 0x68u, {writer, kind, text_08CA0B44, 0u, buffer, 0u}).v0);
        const u32 answerer = self->holder;
        *first_out = call_virtual(game, answerer, 0x74u, {answerer, static_cast<u32>(first_id)}).v0;
    }
    const u32 id_writer = self->holder;
    const u32 second_kind = static_cast<u32>(self->second_kind);
    const u32 second_id = call_virtual(game, id_writer, 0x68u, {id_writer, second_kind, text_08CA0B34, 0u, 0u, 0u}).v0;
    const u32 id_answerer = self->holder;
    *second_out = call_virtual(game, id_answerer, 0x74u, {id_answerer, second_id}).v0;

    gt_libc_memset(game, request, 0u, 0x40u);
    put8(game, request + 0x00u, 0xFFFFFFFFu);
    const u32 source = self->holder;
    // a1 still holds the holder; a2 = 0x40 and a3 = 0 are left over.
    const u32 flag = call_virtual(game, source, 0x90u, {source, source, 0x40u, 0u}).v0;
    put8(game, request + 0x02u, flag);
    put(game, request + 0x18u, 0u);
    put(game, request + 0x1Cu, 0u);
    put(game, request + 0x08u, second_id);
    put(game, request + 0x0Cu, static_cast<u32>(first_id));
    put(game, request + 0x10u, record->f4);
    put(game, request + 0x38u, 9u);
    put8(game, request + 0x3Du, 0xFFFFFFFFu);
    put8(game, request + 0x3Fu, 1u);
    put8(game, request + 0x03u, 0u);
    put(game, request + 0x14u, 0u);
    put8(game, request + 0x35u, 1u);
    put8(game, request + 0x34u, 0u);
    put(game, request + 0x30u, 0u);
    put8(game, request + 0x3Cu, 0xFFFFFFFFu);
    put8(game, request + 0x3Eu, 0u);
    if (record->f9 != 0u) put(game, request + 0x30u, record->f1C);

    const u32 final_writer = self->holder;
    const u32 final_kind = static_cast<u32>(self->final_kind);
    const u32 final_id = call_virtual(game, final_writer, 0x68u, {final_writer, final_kind, text_08CA0B5C, 0u, request, 0u}).v0;
    const u32 final_answerer = self->holder;
    const Ptr<Object_088EC7D8_result> answer = call_virtual(game, final_answerer, 0x74u, {final_answerer, final_id}).v0;
    if (answer != 0u) answer->final_id = final_id;
    const u32 last = self->holder;
    call_virtual(game, last, 0xD8u, {last, final_id, text_08CA0B5C, 0u, request, 0u});  // a1..t1 left from the 0x68 call
    return answer;
}

GT_FUNCTION(0x088ECA38u, is_ring_closed, Word, (Game &game, Ptr<Object_088EC56C_2> self)) {
    const Ptr<Object_088ECA38_kept_v1> inner = self->ring;
    if (inner != 0u) return u8_at(game, inner + 0x1Au) != 0u ? 1u : 0u;
    return 1u;
}

// 0x088ECA54: when the table at self + 0x11C exists, mark its entry at index a1 (a halfword) as 0xFFFF and clear
// the byte at the table's +0x1A; always clear the byte at self + a1 + 0x4B8.
GT_FUNCTION(0x088ECA54u, clear_table_entry, Void, (Game &game, Ptr<Object_088EC56C_2> self, u32 index)) {
    const Ptr<Object_088ECA38_kept_v1> table = self->ring;
    u32 result = index << 1;
    if (table != 0u) {
        result = 0xFFFFFFFFu;
        table->f0[index] = result;
        self->ring->closed = 0u;
    }
    self->slot_flags[index] = 0u;
}

GT_FUNCTION(0x088ECAC8u, func_088ECAC8, Void, (Game &)) {
}

// 0x088ECAD0: value = a1; r = 0x08B0979C(self), then 0x08B0980C(r), then 0x08B08AC0(r); tail-calls 0x088D5028(value, last result).
GT_FUNCTION(0x088ECAD0u, write_current_header, Void, (Game &game, Ptr<Object_088EB410> self, Ptr<Object_08861CB0_1> value)) {
    u32 last;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B0980C> first = func_08B0979C(game);
        const Ptr<Object_08B089DC> second = func_08B0980C(game, first);
        last = func_08B08AC0(game, second);
    }
    write_header_to_buffer(game, value, last);
}

GT_FUNCTION(0x088ECB0Cu, func_088ECB0C, Word, (Game &game, Ptr<Object_088EB410>, Ptr<Object_088E49C8_1> a1)) {
    return append_node_if_present(game, a1);
}

GT_FUNCTION(0x088ECB14u, func_088ECB14, Word, (Game &game, Ptr<Object_088EB410>, u32 a1)) {
    return remove_from_global_list_2(game, a1);
}

// Virtual +0xF4 of the object at +0x538, with the two arguments moved to t0 and t1.
GT_FUNCTION(0x088ECB84u, send_doubled_pair_to_host, Word, (Game &game, Ptr<Object_088ECB84> self, u32 first, u32 a2)) {
    const Ptr<Object_088ECB84_object> object = self->f538;
    const u32 doubled = a2 << 1;
    const Ptr<Object_088ECB84_table> table = object->table;
    const u32 target = table->target;
    low_word_before(game, target);
    return call_pointer(game, target, {object, 0u, 0xFFFFFFFFu, 0u, first, doubled}).v0;
}

// 0x088ECCD4 (a0 = a source object, byte_word = a byte, a2 = a four-halfword source): the virtual at +0x18 of a0 (byte_word = 0) answers the
// first two words of a stack record; +8 is the byte, +0xA is (a2 != 0), +0xC..+0x12 are a2's four halfwords (when a2 exists) and
// +0x14..+0x17 are the four bytes at a0+0x4AC. The virtual at +0xF4 of a0[0x538] takes the record with
// (device, 0, -1, 3, &record, 0x18).
GT_FUNCTION(0x088ECCD4u, send_timed_halfwords_message, Word, (Game &game, Ptr<Object_088ECCD4> self, u32 byte_word, u32 source)) {
    GT_FRAME(0x30u);
    const u32 byte = byte_word & 0xFFu;
    const GuestResult first = call_virtual(game, self, 0x18u, {self, 0u});
    put(game, frame.at(0u), first.v0);
    put(game, frame.at(4u), first.v1);
    put16(game, frame.at(8u), byte);
    put16(game, frame.at(0xAu), source != 0u ? 1u : 0u);
    if (source != 0u) {
        for (u32 index = 0; index != 8u; index += 2u) put16(game, frame.at(0xCu + index), u16_at(game, source + index));
    }
    for (u32 index = 0; index != 4u; ++index) put8(game, frame.at(0x14u + index), self->f4AC[index]);
    const u32 device = self->f538;
    return call_virtual(game, device, 0xF4u, {device, 0u, 0xFFFFFFFFu, 3u, frame.at(0u), 0x18u}).v0;
}

// Virtual call (slot 0xF4) on the device with the mode picked from the argument.
GT_FUNCTION(0x088ECD98u, send_stored_block, Word, (Game &game, Ptr<Object_088ECD98> self, u32 value)) {
    const Ptr<Object_088ECD98_device> device = self->device;
    const Ptr<Object_088ECD98_table> table = device->f0;
    const u32 mode = ~value == 0u ? 0u : 2u;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {device, mode, value, 1u, self + 0x128u, 0x50u}).v0;
}

// Counts the request, then the device's vtable slot 0xF4.
GT_FUNCTION(0x088ECDCCu, send_counted_request, Word, (Game &game, Ptr<Object_088ECDCC> self, Ptr<Object_088ECDCC_1> request)) {
    const u32 count = request->count;
    request->f88 = 0u;
    request->count = count + 1u;
    const Ptr<Object_088ECDCC_device> device = self->device;
    const Ptr<Object_088ECDCC_table> table = device->table;
    const u32 method = table->method;
    low_word_before(game, method);
    return call_pointer(game, method, {device, 0u, 0xFFFFFFFFu, 2u, request, 0x90u}).v0;
}

// Virtual call (slot +0xF4) on the member at +0x538.
GT_FUNCTION(0x088ECE04u, send_data_to_target, Word, (Game &game, Ptr<Object_088ECE04> self, u32 value, u32 second, u32 third)) {
    const Ptr<Object_088ECE04_object> object = self->f538;
    const Ptr<Object_088ECE04_vtable> vtable = object->vtable;
    const u32 method = vtable->method;
    const u32 mode = value == 0xFFFFFFFFu ? 0u : 2u;
    low_word_before(game, method);
    return call_pointer(game, method, {object, mode, value, 0xDu, second, third}).v0;
}

GT_FUNCTION(0x088ECEECu, send_header_message, Word, (Game &game, Ptr<Object_088ECEEC> self, u32 header_byte, Ptr<Object_088ECEEC_2> source, u32 payload_byte)) {
    GT_FRAME(0x110u);
    const u32 message = frame.at(0x0u);
    put8(game, message + 1u, source->f0);
    put8(game, message, header_byte);
    put8(game, message + 2u, payload_byte);
    put8(game, message + 3u, 1u);
    const Ptr<Object_088ECEEC_object> object = self->f538;
    return call_pointer(game, object->method_table->fF4, {object, 2u, source->f2, 9u, message, 0xF4u}).v0;
}

GT_FUNCTION(0x088ED078u, func_088ED078, Void, (Game &)) {
}

GT_FUNCTION(0x088ED080u, func_088ED080, Word, (Game &)) {
    return 0u;
}

// 0x088ED0D4 (a0 = an object, a1 = a byte, a2 = 8 bytes of data): the two words at a2 and the byte go to a 9-byte block on
// the frame, then the object's vtable slot 0xF4 runs with (object, 0, -1, 0xB, block, 0xC).
GT_FUNCTION(0x088ED0D4u, send_byte_and_eight_bytes, Word, (Game &game, Ptr<Object_088ED0D4> self, u32 value, u32 source)) {
    GT_FRAME(0x20u);
    const u32 first = unaligned_word(game, source);  // the eight bytes may start anywhere
    const u32 second = unaligned_word(game, source + 4u);
    put8(game, frame.at(0x08), value);
    put(game, frame.at(0x04), second);
    put(game, frame.at(0x00), first);
    const u32 object = self->f538;
    return call_virtual(game, object, 0xF4u, {object, 0u, 0xFFFFFFFFu, 0x0Bu, frame.at(0), 0x0Cu}).v0;
}

GT_FUNCTION(0x088ED374u, reserve_ring_element, Word, (Game &game, Ptr<Object_088EB410> self, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    const u32 index = self->ring_index;
    const s32 next = static_cast<s32>(index) + 1;
    const s32 slot = next % 32;
    u32 value = next < 0 ? 31u : 0u;
    u32 result = 0u;
    bool accept = false;
    if (flag == 0u) {
        if (static_cast<u32>(slot) != self->ring_slot) {
            value = self->ring_value;
            accept = true;
        }
    } else {
        const u32 difference = static_cast<u32>(slot) - self->ring_slot;
        const s32 offset = static_cast<s32>(difference) < 0 ? static_cast<s32>(difference + 0x20u) : static_cast<s32>(difference);
        value = static_cast<s32>(difference) < 0 ? 1u : 0u;
        if (offset < 17) {
            if (static_cast<u32>(slot) != self->ring_slot) {
                value = self->ring_value;
                accept = true;
            }
        }
    }
    if (accept) {
        self->ring_index = static_cast<u32>(slot);
        result = value + (index << 5);
    }
    return result;
}

GT_FUNCTION(0x088ED494u, zero_embedded_object_state, Void, (Game &game, Ptr<Object_088ED494> self)) {
    self->f0 = 0u;
    self->f1 = 0u;
    self->f2 = 0u;
    self->f3 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->count = 0u;
    self->record_buffer = 0u;
}

GT_FUNCTION(0x088EE14Cu, func_088EE14C, Word, (Game &game, Ptr<Object_088ECF3C> self)) {
    return tick_countdown_and_send(game, self);
}

// ---------------------------------------------------------------------------------------------------------------------------------------------------
// 0x088EE1EC (value = self): the queue step of the record at self+0x11C. A null record returns -1. When the id word at self+0x548 is
// not -1 and equals the one at self+0x54C, and the record's read index byte +0x18 differs from its write one +0x19, the virtual
// word self+0xB0 (value = word(self+0xBC)) answers an index that is stored into the record (halfword at record + 2*index takes the
// halfword at record + 2*read + 0x10, the read index advances modulo 4) around 0x08B344E0 / 0x08B3457C(self+0xC4). Then, unless
// the index words at self+0x4EC / self+0x4F0 are equal, the word at self+0x4E8 is taken as a try-lock (a busy one releases
// nothing and returns 1 as well) and the current 40-byte entry at self+index*40 is used: when its word +0x28 is not zero and
// 0x08B3453C(0x08D473E8) succeeds, a two-word value is asked of the virtual word 0x70 of word(self+0x538) for the entry's words
// +8 and +0xC. A null entry word at +4 goes on with the id at self+0x54C searched in the record's four halfwords (and the flag
// byte at self+0x4B8 + i), reporting the index into the entry and setting that byte; an entry with data either goes through
// 0x088EEE98 / 0x088EEC88 / 0x088EED18 / 0x088EEDD8 and clears its 0x90-byte area at self + index*144 + 0x210 (a -1 halfword
// first, then 0x80 bytes zeroed), or, when the next index is not the one at self+0x4F0, moves the entry (its 0x20 bytes and the
// 8 at +0x20 through the stack, with 0x3C at stack +0x20) and counts down its +0x20 word. The index at self+0x4EC becomes the
// next one on the paths that finish through the entry, and the lock word is cleared. v0 = 1.
GT_FUNCTION(0x088EE1ECu, process_queued_entry, Void, (Game &game, Ptr<Object_088EC56C_2> value)) {
    const Ptr<Object_088EC56C_2> self = value;  // s3
    GT_FRAME(0x70u);
    const Ptr<Object_088ECA38_kept_v1> record = self->ring;
    if (record == 0u) {
        return;
    }
    const u32 current_id = self->current_id;
    if (current_id != 0xFFFFFFFFu && current_id == self->target_id &&
        u32(record->index) != record->limit) {
        const u32 slot = self + 0xC4u;  // s1
        const u32 index = call_pointer(game, self->index_callback, {self->fBC}).v0;
        gt_libc_page_heap_heap_lock(game, slot);
        const Ptr<Object_088ECA38_kept_v1> live_record = self->ring;  // read again after the two calls
        const u32 read = live_record->limit;
        live_record->f0[index] = live_record->ring_values[read];
        live_record->limit = (read + 1u) & 3u;
        gt_libc_page_heap_heap_unlock(game, slot);
    }
    const Ptr<Object_088EE1EC_lock> lock = address_of(self->lock);  // s4
    if (self->f4EC != self->f4F0 && lock->f0 == 0u) {
        lock->f0 = 1u;
        const u32 entry_base = self + self->f4EC * 40u;
        if (word(game, entry_base + 0x28u) != 0u && try_lock_mutex(game, &g_session_mutex) != 0u) {
            u32 first = 0u;    // fp, from the virtual word 0x70 for the entry's +0xC
            u32 stored = 0u;   // stack +0x30, from the virtual word 0x70 for the entry's +8
            put(game, frame.at(0x30u), 0u);
            const Ptr<Object_088EE1EC_base> base = self + self->f4EC * 40u;
            const Ptr<Object_088EE1EC_entry> entry = address_of(base->entry);  // s5
            const Ptr<Object_088EEC88_1> source = pointer_cast<Object_088EEC88_1>(base->entry.index_pointer);  // s1
            if (source != 0u) {
                const u32 owner = self->source;
                stored = call_virtual(game, owner, 0x70u, {owner, source->f0[0u].f8}).v0;
                put(game, frame.at(0x30u), stored);
                const u32 owner2 = self->source;  // reloaded after the first virtual call
                first = call_virtual(game, owner2, 0x70u, {owner2, source->f0[0u].fC}).v0;
            }
            gt_libc_page_heap_heap_unlock(game, &g_session_mutex);
            const u32 stored_now = word(game, frame.at(0x30u));  // read after the calls, like 088EE3F8
            const u32 second = entry->f4;            // s2
            const u32 next = static_cast<u32>(static_cast<s32>(self->f4EC + 1u) % 4);  // s7
            u32 found = 0u;  // value
            if (second == 0u) {
                const u32 wanted = self->target_id;
                const Ptr<Object_088ECA38_kept_v1> flags = self->ring;
                for (u32 i = 0; i < 4u; ++i) {
                    if (static_cast<u32>(flags->f0[i]) == wanted && self->slot_flags[i] == 0) {
                        if (source != 0u) put8(game, source, i);
                        self->slot_flags[i] = 1u;
                        found = 1u;
                        break;
                    }
                }
            } else if (source != 0u && first != 0u && stored_now != 0u) {
                found = s8_at(game, source) != -1 ? 2u : 0u;
            }
            if (source == 0u) {
                entry->f24 = 0u;
                self->f4EC = next;
            } else if (found == 0u) {
                // 0x088EE4E4: the entry is either moved to the next index or its +0x20 word counted down
                if (next != self->f4F0) {
                    const u32 counter = entry->counter;
                    if (counter != 0u) {
                        entry->counter = counter - 1u;
                    } else {
                        const u32 destination = self + next * 40u + 4u;
                        for (u32 i = 0; i < 0x28u; i += 4u) put(game, frame.at(i), word(game, destination + i));
                        for (u32 i = 0; i < 0x20u; i += 4u) put(game, destination + i, word(game, entry + i));
                        for (u32 i = 0; i < 8u; i += 4u) put(game, destination + 0x20u + i, word(game, entry + 0x20u + i));
                        put(game, frame.at(0x20u), 0x3Cu);
                        const u32 live = self + self->f4EC * 40u + 4u;
                        for (u32 i = 0; i < 0x20u; i += 4u) put(game, live + i, word(game, frame.at(i)));
                        for (u32 i = 0; i < 8u; i += 4u) put(game, live + 0x20u + i, word(game, frame.at(0x20u + i)));
                    }
                }
            } else {
                // 0x088EE430: the entry's data
                const Ptr<Object_088EEEB8> table = self->buffer_table;
                const u32 flag = second != 0u ? 1u : 0u;
                const Ptr<Object_088EEC88> handle = func_088EEE98(game, pointer_cast<Object_088EEE98>(table), static_cast<u32>(*entry->index_pointer));
                const Ptr<Object_088EEC88_1> node = load_buffers_from_source(game, handle, source, flag);
                copy_between_internal_buffers(game, handle);
                copy_between_source_and_buffer(game, handle);
                const Ptr<Object_088EE1EC_area> area = self + static_cast<u32>(s8_at(game, node)) * 144u + 0x210u;
                const Ptr<Object_088EE1EC_data> data = address_of(area->f8);
                gt_libc_memset(game, pointer_cast<u8>(data), 0u, 0x80u);
                area->f8.f0 = 0xFFFFFFFFu;
                data->f84 = 0u;
                data->f88 = 0u;
                data->f89 = 0u;
                data->f80 = 0u;
                if (flag == 0u) node->f37 = 1u;
                entry->fC = first;
                entry->frame_word = word(game, frame.at(0x30u));
                call_pointer(game, self->callback, {node, entry + 4u, self->fBC});
                entry->f24 = 0u;
                self->f4EC = next;
            }
        }
    }
    if (lock->f0 == 1u) lock->f0 = 0u;
}

// Class_08CC3970_construct(self): the constructor of a 0x558-byte object. self[0] = 0x08CC3970, self[0xA4] = self[0xA8] = 0; self[0xAC] = operator_new(1) after func_088EF418 initialises it; self[0xB0 .. 0xC0] = 0; LightMutex_create(self + 0xC4) and (self + 0xEC); self[0x114] = operator_new(0x288) initialised by Class_08CC3A38_construct_2, self[0x118] = operator_new(0x30) initialised by create_listener_and_entries; the zeroed pairs at self + 0x128 and self + 0x178 (halfword -1 first), LightMutex_create(self + 0x1C8); words self[0x1F0 .. 0x20C] = 0; four entries of 0x90 bytes at self + 0x218 (gt_libc_memset(e, 0, 0x80), halfword -1, bytes 0x88 / 0x89 and words 0x80 / 0x84 zero); the flag block self[0x4E0 .. 0x554] set to its defaults (-1 at 0x510, 0x52D .. 0x52F, 0x548, 0x54C; 1 at 0x524), self[0x544] = operator_new_array(0x400), gt_libc_memset(self + 4, 0, 0xA0), gt_libc_memset(self + 0x218, 0, 0x240), self[0xA8] = func_08B0980C(func_08B0979C()), self[0x120] = operator_new_array(8), self[0x4E8] = self[0x4F0] = 0, zero_embedded_object_state(self + 0x4C0) and four slots k = 0..3 of small tables (words self[0x468 + 8k], [0x46C + 8k], [0x488 + 8k], [0x48C + 8k] and [0x28 + 0x28k], halfword [0x458 + 2k], bytes [0x210 + k], [0x460 + k], [0x4A8 + k] = 0xFF, [0x4AC + k], [0x4B0 + k], [0x4B4 + k] = 0xFF, [0x4B8 + k]). v0 = self + 3.
// Branches the compared cases do not take: none (the coverage run of the fast gate ran every branch and region).
GT_FUNCTION(0x088EE6C0u, Class_08CC3970_construct, Void, (Game &game, Ptr<Object_088ED078> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3970;
    self->owned_objects[3u].f4 = 0u;
    self->owned_objects[3u].f8 = 0u;
    Ptr<Object_088EEF20> allocation = static_cast<u32>(operator_new(game, 1u));
    func_088EF418(game);
    self->owned_objects[3u].fC = allocation;
    self->owned_objects[3u].f10 = 0u;
    self->owned_objects[3u].f14 = 0u;
    self->owned_objects[3u].f18 = 0u;
    self->owned_objects[3u].f1C = 0u;
    self->owned_objects[3u].f20 = 0u;
    LightMutex_create(game, self + 0xC4u);
    LightMutex_create(game, address_of(self->mutex));
    allocation = static_cast<u32>(operator_new(game, 0x288u));
    Class_08CC3A38_construct_2(game, allocation);
    self->mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(allocation);
    allocation = static_cast<u32>(operator_new(game, 0x30u));
    create_listener_and_entries(game, allocation);
    self->mutex.channel.f4 = pointer_cast<Object_08B34748_answer>(allocation);
    self->mutex.channel.head = 0u;
    self->mutex.channel.tail = 0u;
    self->mutex.channel.first_node = 0u;
    put16(game, self + 0x178u, 0xFFFFFFFFu);
    self->mutex.channel.id = 0u;
    self->mutex.channel.depth = 0u;
    put16(game, self + 0x128u + 2u, 0u);
    self->mutex.channel.owner_thread = 0u;
    put(game, self + 0x178u + 8u, 0u);
    put(game, self + 0x178u + 0xCu, 0u);
    put16(game, self + 0x128u, 0xFFFFFFFFu);
    put16(game, self + 0x178u + 2u, 0u);
    put(game, self + 0x178u + 4u, 0u);
    LightMutex_create(game, self + 0x1C8u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x1F0u, 0u);
    put(game, self + 0x1F4u, 0u);
    self->mutex.channel.reference = 0u;
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x200u, 0u);
    const Ptr<Object_088EE6C0_entry> list = address_of(self->entries[0u]);
    Ptr<Object_088EE6C0_entry> entry = list;
    for (u32 remaining = 4u; remaining != 0u; --remaining) {
        gt_libc_memset(game, address_of(entry->f0), 0u, 0x80u);
        put16(game, entry, 0xFFFFFFFFu);
        entry->f88 = 0u;
        entry->f89 = 0u;
        entry->f80 = 0u;
        entry->f84 = 0u;
        ++entry;
    }
    self->f524 = 1u;
    self->f504 = 0u;
    self->f500 = 0u;
    self->f52F = 0xFFFFFFFFu;
    self->f4E0 = 0u;
    self->f4E4 = 0u;
    self->f4EC = 0u;
    self->f4F4 = 0u;
    self->f4F8 = 0u;
    self->f510 = 0xFFFFFFFFu;
    self->f514 = 0u;
    self->f518 = 0u;
    self->f51C = 0u;
    for (const u32 at : {0x520u, 0x521u, 0x522u, 0x523u, 0x525u, 0x526u, 0x527u, 0x528u, 0x529u, 0x52Au, 0x52Bu, 0x52Cu}) put8(game, self + at, 0u);
    self->f52D = 0xFFFFFFFFu;
    self->f52E = 0xFFFFFFFFu;
    self->f530 = 0u;
    self->f534 = 0u;
    self->f538 = 0u;
    self->f53C = 0u;
    self->f540 = 0u;
    const Ptr<Object_088EEF20> buffer = static_cast<u32>(operator_new_array(game, 0x400u));
    self->buffer = buffer;
    self->f54C = 0xFFFFFFFFu;
    self->f548 = 0xFFFFFFFFu;
    self->f550 = 0u;
    self->f554 = 0u;
    gt_libc_memset(game, address_of(self->f4), 0u, 0xA0u);
    gt_libc_memset(game, address_of(list->f0), 0u, 0x240u);
    const Ptr<Object_08B0980C> answer = func_08B0979C(game);
    const u32 handle = func_08B0980C(game, answer);
    self->owned_objects[3u].f8 = handle;
    const Ptr<Object_088EEF20> small = static_cast<u32>(operator_new_array(game, 8u));
    self->mutex.channel.tail = pointer_cast<Object_08B34748_answer>(small);
    self->f4E8 = 0u;
    self->f4F0 = 0u;
    zero_embedded_object_state(game, address_of(self->f4C0));
    u32 column = self;
    Ptr<Object_088EE6C0_cell> cell = self + 0x28u;
    Ptr<u16> pair = address_of(self->f458[0u]);
    for (u32 k = 0u; k != 4u; ++k) {
        const Ptr<u8> at = k + self;
        put(game, column + 0x468u, 0u);
        put(game, column + 0x46Cu, 0u);
        put(game, column + 0x488u, 0u);
        put(game, column + 0x48Cu, 0u);
        column += 8u;
        *pair = 0u;
        ++pair;
        at[528u] = 0u;
        at[1120u] = 0u;
        at[1200u] = 0u;
        at[1204u] = 0xFFFFFFFFu;
        at[1196u] = 0u;
        at[1208u] = 0u;
        cell->f0 = 0u;
        ++cell;
        at[1192u] = 0xFFFFFFFFu;
    }
}

// 0x088EE9A4 (a0 = object): constructor. Vtable 0x08CC3970, 1 / 0x288 / 0x30 / 0x400 / 8-byte allocations through
// 0x08B62344, three 0x08B28DCC members, four 0x90-byte records cleared from +0x218 (half 0xFFFF at +0), then a four-pass
// fill of the +0x458 / +0x468 / +0x488 / +0x4A8 blocks; v0 = object + 3.
GT_FUNCTION(0x088EE9A4u, Class_08CC3970_construct_2, Word, (Game &game, Ptr<Object_088ED078> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_08CC3970;
    self->owned_objects[3u].f4 = 0u;
    self->owned_objects[3u].f8 = 0u;
    const Ptr<Object_088EEF20> first = static_cast<u32>(operator_new(game, 1u));
    func_088EF418(game);
    self->owned_objects[3u].fC = first;
    self->owned_objects[3u].f10 = 0u;
    self->owned_objects[3u].f14 = 0u;
    self->owned_objects[3u].f18 = 0u;
    self->owned_objects[3u].f1C = 0u;
    self->owned_objects[3u].f20 = 0u;
    LightMutex_create(game, self + 0xC4u);
    LightMutex_create(game, address_of(self->mutex));
    const Ptr<Object_088EEF20> second = static_cast<u32>(operator_new(game, 0x288u));
    Class_08CC3A38_construct_2(game, second);
    self->mutex.channel.waiters = pointer_cast<Object_08B34748_answer>(second);
    const Ptr<Object_088EEF20> third = static_cast<u32>(operator_new(game, 0x30u));
    create_listener_and_entries(game, third);
    self->mutex.channel.f4 = pointer_cast<Object_08B34748_answer>(third);
    self->mutex.channel.head = 0u;
    self->mutex.channel.tail = 0u;
    self->mutex.channel.first_node = 0u;
    put16(game, self + 0x128u, 0xFFFFu);
    put16(game, self + 0x12Au, 0u);
    self->mutex.channel.owner_thread = 0u;
    self->mutex.channel.id = 0u;
    self->mutex.channel.depth = 0u;
    put16(game, self + 0x178u, 0xFFFFu);
    put16(game, self + 0x17Au, 0u);
    put(game, self + 0x17Cu, 0u);
    put(game, self + 0x180u, 0u);
    put(game, self + 0x184u, 0u);
    LightMutex_create(game, self + 0x1C8u);
    put(game, self + 0x208u, 0u);
    put(game, self + 0x20Cu, 0u);
    put(game, self + 0x1F0u, 0u);
    put(game, self + 0x1F4u, 0u);
    self->mutex.channel.reference = 0u;
    put(game, self + 0x1FCu, 0u);
    put(game, self + 0x200u, 0u);
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088EE6C0_entry> element = address_of(self->entries[i]);
        gt_libc_memset(game, address_of(element->f0), 0u, 0x80u);
        put16(game, element, 0xFFFFu);
        element->f80 = 0u;
        element->f84 = 0u;
        element->f88 = 0u;
        element->f89 = 0u;
    }
    self->f524 = 1u;
    self->f500 = 0u;
    self->f504 = 0u;
    self->f52F = 0xFFu;
    self->f4E0 = 0u;
    self->f4E4 = 0u;
    self->f4EC = 0u;
    self->f4F4 = 0u;
    self->f4F8 = 0u;
    self->f510 = 0xFFFFFFFFu;
    self->f514 = 0u;
    self->f518 = 0u;
    self->f51C = 0u;
    self->f520 = 0u;
    self->f521 = 0u;
    self->f522 = 0u;
    self->f523 = 0u;
    self->f525 = 0u;
    self->f526 = 0u;
    self->f527 = 0u;
    self->f528 = 0u;
    self->f529 = 0u;
    self->f52A = 0u;
    self->f52B = 0u;
    self->f52C = 0u;
    self->f52D = 0xFFu;
    self->f52E = 0xFFu;
    self->f530 = 0u;
    self->f534 = 0u;
    self->f538 = 0u;
    self->f53C = 0u;
    self->f540 = 0u;
    const Ptr<Object_088EEF20> table = static_cast<u32>(operator_new_array(game, 0x400u));
    self->buffer = table;
    self->f54C = 0xFFFFFFFFu;
    self->f548 = 0xFFFFFFFFu;
    self->f550 = 0u;
    self->f554 = 0u;
    gt_libc_memset(game, address_of(self->f4), 0u, 0xA0u);
    gt_libc_memset(game, address_of(self->entries[0u].f0), 0u, 0x240u);
    const Ptr<Object_08B0980C> handle = func_08B0979C(game);
    self->owned_objects[3u].f8 = func_08B0980C(game, handle);
    self->mutex.channel.tail = pointer_cast<Object_08B34748_answer>(Ptr<Object_088EEF20>(operator_new_array(game, 8u)));
    self->f4E8 = 0u;
    self->f4F0 = 0u;
    zero_embedded_object_state(game, address_of(self->f4C0));
    for (u32 i = 0; i < 4u; ++i) {
        const Ptr<Object_088EE9A4_at_> at = self + i;
        self->f468[i].f0 = 0u;
        self->f468[i].f4 = 0u;
        self->f488[i].f0 = 0u;
        self->f488[i].f4 = 0u;
        self->f458[i] = 0u;
        at->f210 = 0u;
        at->f460 = 0u;
        at->f4B0 = 0u;
        at->f4B4 = 0xFFu;
        at->f4AC = 0u;
        at->f4B8 = 0u;
        at->f4A8 = 0xFFu;
        self->owned_objects[i].f0 = 0u;
    }
    return self + 3u;
}

GT_FUNCTION(0x088EEEB0u, func_088EEEB0, Word, (Game &game, Ptr<Object_088EEEB0> self)) {
    return self->f0;
}

// Base constructor: the parent runs first, the two vtable words go in, two 0x120-byte blocks are cleared, the byte at
// +0x40 is set to -1; v0 is the second clear's answer (a memset-like return).
GT_FUNCTION(0x088EF1B0u, Class_08CC3A38_construct, Word, (Game &game, Ptr<Object_088EEF20> self)) {
    GT_FRAME(0x10u);
    Class_08CD79E0_construct(game, pointer_cast<Object_088A10B4>(self));
    self->method_table = pointer_cast<Object_08BB86E4>(methods_08CC3A38);
    self->mutex.channel.head = 0u;
    self->f280 = 0u;
    gt_libc_memset(game, self + 0x40u, 0u, 0x120u);
    const u32 result = gt_libc_memset(game, address_of(self->f160), 0u, 0x120u);
    put8(game, self + 0x40u, 0xFFu);
    return result;
}

GT_FUNCTION(0x088EF270u, func_088EF270, Word, (Game &game, Ptr<Object_088EEF20> self)) {
    self->method_table = pointer_cast<Object_08BB86E4>(methods_08CC3A38);
    return func_08B08340(game, pointer_cast<Object_088A10B4>(self));
}

GT_FUNCTION(0x088EF280u, Class_08CC3A38_destroy, Word, (Game &game, Ptr<Object_088EEF20> self)) {
    self->method_table = pointer_cast<Object_08BB86E4>(methods_08CC3A38);
    return func_08B08340(game, pointer_cast<Object_088A10B4>(self));
}

GT_FUNCTION(0x088EF290u, Class_08CC3A38_destroy_and_free, Void, (Game &game, Ptr<Object_088EEF20> self)) {
    self->method_table = pointer_cast<Object_08BB86E4>(methods_08CC3A38);
    {
        GT_FRAME(0x10u);
        func_08B08340(game, pointer_cast<Object_088A10B4>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x088EF408u, func_088EF408, Void, (Game &)) {
}

GT_FUNCTION(0x088EF410u, func_088EF410, Void, (Game &)) {
}

GT_FUNCTION(0x088EF418u, func_088EF418, Void, (Game &)) {
}

GT_FUNCTION(0x088EF420u, func_088EF420, Void, (Game &)) {
}

GT_FUNCTION(0x088EF428u, func_088EF428, Void, (Game &)) {
}

GT_FUNCTION(0x088EF430u, func_088EF430, Void, (Game &)) {
}

GT_FUNCTION(0x088EF438u, func_088EF438, Void, (Game &)) {
}

GT_FUNCTION(0x088EF440u, func_088EF440, Void, (Game &)) {
}

// 0x088EF470 (a0 = this, a1 = slot 0..6, a2 = a value): the byte at +0x92 is set to 1; a slot below 7 and a value of 0 or
// more (clamped to 250) make the eight records at this + 0x24 + index * 8 take the value in the slot's field (the jump table
// at 0x08C8A104 orders them 1, 2, 3, 4, 0, 5, 6). v0 = 1 for a bad slot, 250 for a negative value, and the last table
// index * 8 = 0x40 after the loop (the delay slot of the loop's exit branch).
GT_FUNCTION(0x088EF470u, set_slot_value_in_records, Void, (Game &game, Ptr<Object_088EF470> self, u32 slot, s32 value)) {
    constexpr u32 kSlotOffsets[] = {1u, 2u, 3u, 4u, 0u, 5u, 6u};
    self->f92 = 1u;
    if (slot < 7u) {
        if (value >= 0) {
            if (value > 0xFAu) value = 0xFAu;
            for (u32 index = 0u; index < 8u; ++index) {
                put8(game, self + index * 8u + 0x24u + kSlotOffsets[slot], static_cast<u32>(value));
            }
        }
    }
}

GT_FUNCTION(0x088EF50Cu, func_088EF50C, Word, (Game &game, Ptr<Object_088EF448> self)) {
    const u32 value = self->f92;
    return value != 0u ? self.address : 0u;
}

GT_FUNCTION(0x088EF51Cu, func_088EF51C, Word, (Game &game, Ptr<Object_088EF448> self)) {
    return load_default_table(game, self);
}

// func_088EF524: a four-step countdown (a short delay), then load_default_table.
GT_FUNCTION(0x088EF524u, func_088EF524, Void, (Game &game, Ptr<Object_088EF448> self)) {
    load_default_table(game, self);
}

// func_088EF524 with other constants:
GT_FUNCTION(0x088EF53Cu, func_088EF53C, Word, (Game &game, Ptr<Object_088EF448> self)) {
    return load_default_table(game, self);
}

// create_236_byte_object() / create_object() -> a new 236 / 8-byte object (operator_new) constructed by func_088F0D34(object, 1) /
// construct_object_with_child_block(object).
GT_FUNCTION(0x088EF7B4u, create_236_byte_object, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088DB5CC_1> object = static_cast<u32>(operator_new(game, 236u));
    (void)func_088F0D34(game, object);
    return object;
}

GT_FUNCTION(0x088EF7ECu, call_virtual_if_present, Void, (Game &game, u32, Ptr<Object_088EF7EC_1> object)) {
    if (object == 0u) return;
    const u32 handler = object->method_table->f4;
    call_address(game, handler, {object});
}

GT_FUNCTION(0x088EF80Cu, func_088EF80C, Word, (Game &game)) {
    return compute_block_size(game);
}

GT_FUNCTION(0x088EF814u, func_088EF814, Void, (Game &game, Ptr<Object_088EF814> state, Ptr<Object_088EF814_1> object)) {
    const u32 value = object->f2C;
    state->f0 = value;
    const u32 answer = object->f2D;
    state->f1 = answer;
}

GT_FUNCTION(0x088EF8B0u, func_088EF8B0, Void, (Game &game, Ptr<u8> self)) {
    for (const u32 offset : {3u, 0u, 1u, 2u}) self[offset] = 0u;
}

// Stores value at +0xC0 and calls slot +0x10 with the address of +0xBC.
GT_FUNCTION(0x088EF8FCu, func_088EF8FC, Word, (Game &game, Ptr<Object_088DB5CC_1> self, u32 value)) {
    const Ptr<Object_088EF8FC_vtable> vtable = self->method_table;
    self->fBC.f4 = value;
    const u32 method = vtable->method;
    return call_address(game, method, {self, self + 0xBCu}).v0;
}

GT_FUNCTION(0x088EF910u, func_088EF910, Word, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    return self->fC8;
}

GT_FUNCTION(0x088EF924u, func_088EF924, Word, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    const u32 answer = self->fC4 - 2u;
    return answer < 2u ? 1u : 0u;
}

// func_0888701C with other constants:
GT_FUNCTION(0x088EF934u, func_088EF934, Float, (Game &)) {
    return 0.0f;
}

// Stores two fields and caches the word at +8 of the object a2 points to.
GT_FUNCTION(0x088EF9F8u, Class_08CC3A50_set_fields_and_cache_value, Word, (Game &game, Ptr<Object_088DB5CC_1> self, u32 a1, Ptr<Object_088EF9F8_2> holder, u32 a3)) {
    Ptr<Object_088EF814_1> value = 0u;
    self->fC4 = a3;
    self->record_list.fC = a1;
    if (holder != 0u) {
        const Ptr<Object_088EF9F8_object> object = holder->f0;
        if (object != 0u) value = object->f8;
    }
    self->f20 = value;
    return value;
}

// Class_08CC3A50_is_entry_marked(this, i) -> is_record_marked_2(&table->entries[i]) for 0 <= i < table->count (table at
// +0xCC: entries at +8, count at +0xC), else 0.
GT_FUNCTION(0x088EFD04u, Class_08CC3A50_is_entry_marked, Word, (Game &game, Ptr<Object_088DB5CC_1> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    u32 value = 0u;
    if (i >= 0) {
        const Ptr<Object_088EFA1C_pairs> table = word(game, self + 0xCCu);
        if (i < static_cast<s32>(table->pair_count)) {
            GT_FRAME(0x10u);
            value = is_record_marked_2(game, table->pairs + (index << 3));
        }
    }
    return value;
}

// Updates element `index` of the list at self for `value`, when its byte in the signed table at self+0xD4 is non-zero.
// 0x088DF13C / 0x088DD0E4 decide whether 0x088F0F24 runs with flag 1 and/or 0; for values 3..5 with byte -1, a fraction built
// from two virtual calls is compared with the threshold of the element.
GT_FUNCTION(0x088EFD54u, update_element_by_threshold, Void, (Game &game, Ptr<Object_088DB5CC_1> self, u32 value, u32, u32 index)) {
    GT_FRAME(0x50u);
    GT_LOCAL(u32, local_0, 0u);
    if (signed_of(index) < 0) return;
    const Ptr<Object_088EFD54_table> table = self + 0xD4u;
    if (!(signed_of(index) < signed_of(table->count))) return;
    if (table->f0[index] == 0) return;
    const Ptr<Object_08865F04_2> source = self->record_list.vehicle;
    const u32 upper = Ptr<Object_088EFD54_given>(get_entry_data(game, source, index))->f14;
    const u32 lower = Ptr<Object_088EFD54_given_v2>(get_entry_data(game, source, index))->f18;
    local_0 = signed_of(upper) < 1 ? 1u : 0u;
    if (is_entry_value_below_minus_one(game, source, index) != 0u) return;
    if (self->list.f0 != 1u) return;
    const Ptr<Object_08865F04_2> object = self->record_list.vehicle;
    if (object == 0u || value - 3u >= 3u) return;
    if (table->f0[index] != -1) return;
    float adjustment = float_of(0x7F7FFFFFu);
    const u32 first = self->record_list.f8;
    const Ptr<Object_088EFD54_second> second = self->record_list.watcher;
    if (first != 0u && second != 0u) {
        const Ptr<Object_088EFD54_described> described = call_virtual(game, first, 0x5Cu, {first, 0u}).v0;
        if (described != 0u) {
            const u32 length = 0u - described->f19 * 10u;
            const float span = static_cast<float>(signed_of(length));
            const Ptr<Object_088EFD54_methods> methods = second->methods;
            high_word_before(game, methods);
            low_word_before(game, length);
            float_before(game, float_of(length));
            const float answer = call_address(game, methods->method, {second}).f0;
            if (answer < span) {
                adjustment = span - psp_mul(answer, static_cast<float>(signed_of(truncated_word(span / answer))));
            } else if (span < 0.0f) {
                const float sum = span + answer;
                adjustment = sum - psp_mul(answer, static_cast<float>(signed_of(truncated_word(span / answer))));
            } else {
                adjustment = span;
            }
        }
    }
    const Ptr<Object_088EFA1C_pairs> array = word(game, self + 0xCCu);
    u32 visible = 0u;
    if (!(signed_of(lower) < signed_of(upper))) {
        const float threshold = float_at(game, array->records + index * 84u + 0x14u);
        visible = threshold < adjustment ? 0u : 1u;
    }
    Ptr<Object_088EFA1C_pairs> entries = array;
    if (local_0 != 0u || visible != 0u) {
        forward_to_listener_3(game, array->pairs + index * 8u, object, index, value, 1u);
        if (local_0 != 0u) return;
        entries = word(game, self + 0xCCu);
    }
    const Ptr<Object_088F0EF4> entry = entries->pairs + index * 8u;
    frame.close();
    forward_to_listener_3(game, entry, object, index, value, 0u);
}

} // namespace gt::game
