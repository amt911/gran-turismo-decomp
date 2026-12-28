// Structured rewrites of functions from 08B2DC98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08B2.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Calls 0x08C7A888 then 0x08C7A8A8 (a0 = first result); stores the mask a1 at 0x08D68D5C and bumps 0x08D68D60 when bits
// 16..19 are set. Calls the callback (+8) of every list entry at 0x08D773F8 with (a0 = mask, a1 = object+0xC). Returns 0.
GT_FUNCTION(0x08B2DC98u, func_08B2DC98, Word, (Game &game, u32 a0, u32 mask)) {
    Frame frame(game, 0x10u);
    const u32 answer = call_address(game, 0x08C7A888u, {a0, mask}).v0;
    const u32 result = answer;
    put(game, 0x08D68D5Cu, mask);
    if ((mask & 0xF0000u) != 0u) put(game, 0x08D68D60u, word(game, 0x08D68D60u) + 1u);
    call_address(game, 0x08C7A8A8u, {result});
    for (Ptr<Object_08B2DC98_entry> entry = word(game, 0x08D773F8u); entry != 0u; entry = entry->f0) {
        const Ptr<Object_08B2DC98_object> object = entry->f4;
        const u32 callback = object->f8;
        if (callback != 0u) call_pointer(game, callback, {mask, object->fC});
    }
    return 0u;
}

// Packs the six halfwords of the record at a0 into an 8-byte stack buffer (a halfword, five bytes, a zero byte) and
// calls 0x08B1B668(buffer, ...), whose result it returns.
GT_FUNCTION(0x08B2DE94u, func_08B2DE94, DoubleWord, (Game &game, Ptr<Object_08B2DE94> record)) {
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 last = record->fA;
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
    return func_08B1B668(game, buffer);
}

// Sends a 0x2400-byte buffer over the socket at [packet]: builds a header, asks 0x08C7AE30 to send, skips on
// would-block/error/flag, else fills the buffer and dispatches complete messages through vtable +0xB0.
GT_FUNCTION(0x08B4665Cu, func_08B4665C, Void, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B4665C_1> packet, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 header = frame.at(8u);
    const u32 size_word = frame.at(4u);
    const Ptr<Object_0880D054_2> buffer = self + 0x8Du;
    func_08B3FA98(game, header);
    const u32 socket = packet->f0;
    put(game, size_word, 0x2400u);
    const u32 answer = call_address(game, 0x08C7AE30u, {socket, buffer, size_word, 0u, 1u, 0x2400u}).v0;
    if (answer == 0x80410709u || signed_of(answer) < 0 || flag != 0u) {
        return;
    }
    func_08B3F7CC(game, header, address_of(packet->f1A));
    const u32 listening = self->f4;
    if (listening == 0u) return;

    const u32 carried = word(game, packet + 0x34u);
    if (carried != 0u) {
        gt_libc_memmove(game, address_of(buffer->f0[carried]), address_of(buffer->f0[0u]), word(game, size_word));
        const Ptr<Object_0880D054_2> kept = word(game, packet + 0x40u);
        gt_libc_memcpy(game, buffer, address_of(kept->f0[0u]), word(game, packet + 0x34u));
        const u32 added = word(game, packet + 0x34u);
        const u32 kept_size = word(game, size_word);
        put(game, packet + 0x34u, 0u);
        put(game, size_word, kept_size + added);
    }

    u32 length = word(game, size_word);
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
        const Ptr<Object_08B400F0_table> vtable = self->f0;
        const u32 handler = vtable->fB0;
        low_word_before(game, vtable);
        call_address(game, handler, {self, header, message, size, message, remaining});
        length = word(game, size_word);
    } while (signed_of(position) < signed_of(length));
}

// Stores value (a1) in the halfword at self (a0), limited to at most 0x514 (unsigned).
GT_FUNCTION(0x08B47AD4u, func_08B47AD4, Void, (Game &game, Ptr<u16> self, u32 value)) {
    if (value >= 0x515u) value = 0x514u;
    *self = value;
}

} // namespace gt::game
