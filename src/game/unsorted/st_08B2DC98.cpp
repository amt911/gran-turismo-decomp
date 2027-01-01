// Structured rewrites of functions from 08B2DC98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B2.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls platform::cpu_suspend_intr then platform::cpu_resume_intr (a0 = first result); stores the mask a1 at 0x08D68D5C and bumps 0x08D68D60 when bits
// 16..19 are set. Calls the callback (+8) of every list entry at 0x08D773F8 with (a0 = mask, a1 = object+0xC). Returns 0.
GT_FUNCTION(0x08B2DC98u, handle_power_event, Word, (Game &game, u32 a0, u32 mask)) {
    GT_FRAME(0x10u);
    const u32 answer = platform::cpu_suspend_intr(game);
    g_power_event_mask = mask;
    if ((mask & 0xF0000u) != 0u) g_08D68D60 = g_08D68D60 + 1u;
    platform::cpu_resume_intr(game, answer);
    for (Ptr<Object_08B2DC98_entry> entry = g_power_listeners; entry != 0u; entry = entry->next) {
        const Ptr<Object_08B2DC98_object> object = entry->f4;
        const u32 callback = object->callback;
        if (callback != 0u) call_pointer(game, callback, {mask, object->fC});
    }
    return 0u;
}

// Packs the six halfwords of the record at a0 into an 8-byte stack buffer (a halfword, five bytes, a zero byte) and
// calls 0x08B1B668(buffer, ...), whose result it returns.
GT_FUNCTION(0x08B2DE94u, get_record_total_seconds, DoubleWord, (Game &game, Ptr<Object_08B2DE94> record)) {
    GT_FRAME(0x20u);
    const u32 buffer = frame.at(0u);
    const u32 last = record->last;
    const u32 first = record->f0;
    const u32 second = record->f2;
    const u32 third = record->f4;
    const u32 fourth = record->f6;
    const u32 fifth = record->f8;
    put16(game, buffer, first);
    put8(game, buffer + 2u, second);
    put8(game, buffer + 3u, third);
    put8(game, buffer + 4u, fourth);
    put8(game, buffer + 5u, fifth);
    put8(game, buffer + 6u, last);
    put8(game, buffer + 7u, 0u);
    return get_total_seconds(game, buffer);
}

// Sends a 0x2400-byte buffer over the socket at [packet]: builds a header, asks platform::net_adhoc_ptp_recv to send, skips on
// would-block/error/flag, else fills the buffer and dispatches complete messages through vtable +0xB0.
GT_FUNCTION(0x08B4665Cu, receive_stream_messages, Void, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B4665C_1> packet, u32 mark)) {
    const u32 flag = mark & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08B3F7CC, header, 8u);
    GT_LOCAL(u32, size_word, 4u);
    const Ptr<Object_0880D054_2> buffer = self + 0x8Du;
    reset_record_2(game, &header);
    const u32 socket = packet->socket;
    size_word = 0x2400u;
    const s32 answer = platform::net_adhoc_ptp_recv(game, socket, buffer, address_of(size_word), 0, 1);
    if (answer == 0x80410709u || answer < 0 || flag != 0u) {
        return;
    }
    copy_record_4(game, &header, address_of(packet->name));
    const u32 listening = self->listening;
    if (listening == 0u) return;

    const u32 carried = word(game, packet + 0x34u);
    if (carried != 0u) {
        gt_libc_memmove(game, address_of(buffer->buffer[carried]), address_of(buffer->buffer[0u]), size_word);
        const Ptr<Object_0880D054_2> kept = word(game, packet + 0x40u);
        gt_libc_memcpy(game, buffer, address_of(kept->buffer[0u]), word(game, packet + 0x34u));
        const u32 added = word(game, packet + 0x34u);
        const u32 kept_size = size_word;
        put(game, packet + 0x34u, 0u);
        size_word = kept_size + added;
    }

    u32 length = size_word;
    u32 position = 0u;
    do {
        const Ptr<Object_08B4665C_message> message = buffer + position;
        put8(game, frame.at(0u), message->f0);
        put8(game, frame.at(1u), message->f1);
        const u32 size = (u16_at(game, frame.at(0u)) + 0x1Cu) & 0xFFFFu;
        const u32 remaining = length - position;
        position += size;
        if (signed_of(remaining) < signed_of(size)) {
            const u32 pending = word(game, packet + 0x34u);
            if (pending != 0u) return;
            const Ptr<Object_0880D054_2> kept = word(game, packet + 0x40u);
            put(game, packet + 0x34u, remaining);
            gt_libc_memcpy(game, kept, address_of(message->f0), remaining);
            return;
        }
        const Ptr<Object_08B400F0_table> vtable = self->method_table;
        const u32 handler = vtable->stream_message_handler;
        low_word_before(game, vtable);
        call_address(game, handler, {self, address_of(header), message, size, message, remaining});
        length = size_word;
    } while (signed_of(position) < signed_of(length));
}

// Stores value (a1) in the halfword at self (a0), limited to at most 0x514 (unsigned).
GT_FUNCTION(0x08B47AD4u, func_08B47AD4, Void, (Game &game, Ptr<u16> self, u32 value)) {
    if (value >= 0x515u) value = 0x514u;
    *self = value;
}

} // namespace gt::game
