// Structured rewrites of functions from 08B2DC98 on, in address order (each was a register-style body before; same address, same behaviour).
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
    for (u32 entry = word(game, 0x08D773F8u); entry != 0u; entry = word(game, entry)) {
        const u32 object = word(game, entry + 4u);
        const u32 callback = word(game, object + 8u);
        if (callback != 0u) call_pointer(game, callback, {mask, word(game, object + 0xCu)});
    }
    return 0u;
}

// Packs the six halfwords of the record at a0 into an 8-byte stack buffer (a halfword, five bytes, a zero byte) and
// calls 0x08B1B668(buffer, ...), whose result it returns.
GT_FUNCTION(0x08B2DE94u, func_08B2DE94, DoubleWord, (Game &game, u32 record)) {
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 last = u16_at(game, record + 0xAu);
    const u32 first = u16_at(game, record);
    const u32 second = u16_at(game, record + 2u);
    const u32 third = u16_at(game, record + 4u);
    const u32 fourth = u16_at(game, record + 6u);
    const u32 fifth = u16_at(game, record + 8u);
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
GT_FUNCTION(0x08B4665Cu, func_08B4665C, Void, (Game &game, u32 self, u32 packet, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    Frame frame(game, 0x40u);
    const u32 header = frame.at(8u);
    const u32 size_word = frame.at(4u);
    const u32 buffer = self + 0x8Du;
    func_08B3FA98(game, header);
    const u32 socket = word(game, packet);
    put(game, size_word, 0x2400u);
    const u32 answer = call_address(game, 0x08C7AE30u, {socket, buffer, size_word, 0u, 1u, 0x2400u}).v0;
    if (answer == 0x80410709u || signed_of(answer) < 0 || flag != 0u) {
        return;
    }
    func_08B3F7CC(game, header, packet + 0x1Au);
    const u32 listening = word(game, self + 4u);
    if (listening == 0u) return;

    const u32 carried = word(game, packet + 0x34u);
    if (carried != 0u) {
        gt_libc_memmove(game, buffer + carried, buffer, word(game, size_word));
        const u32 kept = word(game, packet + 0x40u);
        gt_libc_memcpy(game, buffer, kept, word(game, packet + 0x34u));
        const u32 added = word(game, packet + 0x34u);
        const u32 kept_size = word(game, size_word);
        put(game, packet + 0x34u, 0u);
        put(game, size_word, kept_size + added);
    }

    u32 length = word(game, size_word);
    u32 position = 0u;
    do {
        const u32 message = buffer + position;
        put8(game, frame.at(0u), u8_at(game, message));
        put8(game, frame.at(1u), u8_at(game, message + 1u));
        const u32 size = (u16_at(game, frame.at(0u)) + 0x1Cu) & 0xFFFFu;
        const u32 remaining = length - position;
        position += size;
        if (signed_of(remaining) < signed_of(size)) {
            const u32 pending = word(game, packet + 0x34u);
            if (pending != 0u) return;
            const u32 kept = word(game, packet + 0x40u);
            put(game, packet + 0x34u, remaining);
            gt_libc_memcpy(game, kept, message, remaining);
            return;
        }
        const u32 vtable = word(game, self);
        const u32 handler = word(game, vtable + 0xB0u);
        low_word_before(game, vtable);
        call_address(game, handler, {self, header, message, size, message, remaining});
        length = word(game, size_word);
    } while (signed_of(position) < signed_of(length));
}

// Stores value (a1) in the halfword at self (a0), limited to at most 0x514 (unsigned).
GT_FUNCTION(0x08B47AD4u, func_08B47AD4, Void, (Game &game, u32 self, u32 value)) {
    if (value >= 0x515u) value = 0x514u;
    put16(game, self, value);
}

} // namespace gt::game
