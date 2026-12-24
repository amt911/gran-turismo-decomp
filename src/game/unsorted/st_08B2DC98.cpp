// Structured rewrites of functions from 08B2DC98 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2DC98 {

using namespace gt::game::structured;

// Calls 0x08C7A888 then 0x08C7A8A8 (a0 = first result); stores the mask a1 at 0x08D68D5C and bumps 0x08D68D60 when bits
// 16..19 are set. Calls the callback (+8) of every list entry at 0x08D773F8 with (a0 = mask, a1 = object+0xC). Returns 0.
void func_08B2DC98(Runtime &rt, AllegrexContext &ctx) {
    const u32 mask = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08C7A888u);
    const u32 result = given(ctx);
    put(rt, 0x08D68D5Cu, mask);
    if ((mask & 0xF0000u) != 0u) put(rt, 0x08D68D60u, word(rt, 0x08D68D60u) + 1u);
    call(rt, ctx, 0x08C7A8A8u, {result});
    for (u32 entry = word(rt, 0x08D773F8u); entry != 0u; entry = word(rt, entry)) {
        const u32 object = word(rt, entry + 4u);
        const u32 callback = word(rt, object + 8u);
        if (callback != 0u) call_pointer(rt, ctx, callback, {mask, word(rt, object + 0xCu)});
    }
    give(ctx, 0u);
}

// Packs the six halfwords of the record at a0 into an 8-byte stack buffer (a halfword, five bytes, a zero byte) and
// calls 0x08B1B668(buffer, ...), whose result it returns.
void func_08B2DE94(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 last = u16_at(rt, record + 0xAu);
    const u32 first = u16_at(rt, record);
    const u32 second = u16_at(rt, record + 2u);
    const u32 third = u16_at(rt, record + 4u);
    const u32 fourth = u16_at(rt, record + 6u);
    const u32 fifth = u16_at(rt, record + 8u);
    put16(rt, buffer, first);
    put8(rt, buffer + 2u, second);
    put8(rt, buffer + 3u, third);
    put8(rt, buffer + 4u, fourth);
    put8(rt, buffer + 5u, fifth);
    put8(rt, buffer + 6u, last);
    put8(rt, buffer + 7u, 0u);
    give(ctx, first);
    call(rt, ctx, 0x08B1B668u, {buffer, third, fourth, fifth, last});
}

// Sends a 0x2400-byte buffer over the socket at [packet]: builds a header, asks 0x08C7AE30 to send, skips on
// would-block/error/flag, else fills the buffer and dispatches complete messages through vtable +0xB0.
void func_08B4665C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 packet = argument(ctx, 1);
    const u32 flag = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 header = frame.at(8u);
    const u32 size_word = frame.at(4u);
    const u32 buffer = self + 0x8Du;
    call(rt, ctx, 0x08B3FA98u, {header, packet});
    const u32 socket = word(rt, packet);
    put(rt, size_word, 0x2400u);
    const u32 answer = call(rt, ctx, 0x08C7AE30u, {socket, buffer, size_word, 0u, 1u, 0x2400u});
    if (answer == 0x80410709u || signed_of(answer) < 0 || flag != 0u) {
        give_pair(ctx, 0x80410709u, answer);
        return;
    }
    call(rt, ctx, 0x08B3F7CCu, {header, packet + 0x1Au});
    const u32 listening = word(rt, self + 4u);
    give(ctx, listening);
    if (listening == 0u) return;

    const u32 carried = word(rt, packet + 0x34u);
    if (carried != 0u) {
        give(ctx, carried);
        call(rt, ctx, 0x08B79BACu, {buffer + carried, buffer, word(rt, size_word)});
        const u32 kept = word(rt, packet + 0x40u);
        call(rt, ctx, 0x08B79A88u, {buffer, kept, word(rt, packet + 0x34u)});
        const u32 added = word(rt, packet + 0x34u);
        const u32 kept_size = word(rt, size_word);
        put(rt, packet + 0x34u, 0u);
        put(rt, size_word, kept_size + added);
    }

    u32 length = word(rt, size_word);
    u32 position = 0u;
    do {
        const u32 message = buffer + position;
        put8(rt, frame.at(0u), u8_at(rt, message));
        put8(rt, frame.at(1u), u8_at(rt, message + 1u));
        const u32 size = (u16_at(rt, frame.at(0u)) + 0x1Cu) & 0xFFFFu;
        const u32 remaining = length - position;
        position += size;
        if (signed_of(remaining) < signed_of(size)) {
            const u32 pending = word(rt, packet + 0x34u);
            give(ctx, pending);
            if (pending != 0u) return;
            const u32 kept = word(rt, packet + 0x40u);
            put(rt, packet + 0x34u, remaining);
            call(rt, ctx, 0x08B79A88u, {kept, message, remaining, size, message, remaining});
            return;
        }
        const u32 vtable = word(rt, self);
        const u32 handler = word(rt, vtable + 0xB0u);
        give(ctx, vtable);
        call(rt, ctx, handler, {self, header, message, size, message, remaining});
        length = word(rt, size_word);
    } while (signed_of(position) < signed_of(length));
    give(ctx, 0u);
}

// Stores value (a1) in the halfword at self (a0), limited to at most 0x514 (unsigned).
void func_08B47AD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 value = argument(ctx, 1);
    give(ctx, 0x514u);
    if (value >= 0x515u) value = 0x514u;
    put16(rt, self, value);
}

} // namespace st_08B2DC98
} // namespace gt::game

GT_DECOMP(0x08B2DC98u, gt::game::st_08B2DC98::func_08B2DC98, gt::ReturnKind::Word);
GT_DECOMP(0x08B2DE94u, gt::game::st_08B2DC98::func_08B2DE94, gt::ReturnKind::Word);
GT_DECOMP(0x08B4665Cu, gt::game::st_08B2DC98::func_08B4665C, gt::ReturnKind::Word);
GT_DECOMP(0x08B47AD4u, gt::game::st_08B2DC98::func_08B47AD4, gt::ReturnKind::Word);
