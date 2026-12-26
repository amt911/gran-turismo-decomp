// Structured rewrites of functions from 08B46A3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B46A3C {

using namespace gt::game::structured;

namespace {

// Copies a 0x3C byte record (fifteen words).
static void copy_record_129(Runtime &rt, u32 target, u32 source) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(rt, target + offset, word(rt, source + offset));
}

} // namespace

} // namespace st_08B46A3C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B46A3C;

// Destructor of the object at a0: sets its vtable, tears down its members and tail-calls 0x08B64654 on it.
GT_FUNCTION(0x08B46A3Cu, func_08B46A3C, Void, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object, 0x08CDAAB8u);
        func_08B46880(game, object);
        // An empty countdown over the array at +0x489C leaves -1 behind.
        func_08B28DC4(game, object + 0x48u);
        func_08B486A8(game, object);
    }
    func_08B64654(game, object);
}

// Receives a message on the socket of a1 and offers it to the handler of the object a0; unless the handler takes it, queues it
// and matches the sender against the eight names at +0x489C.
GT_FUNCTION(0x08B46AA0u, func_08B46AA0, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x80u);
    const u32 port = frame.at(0u);
    const u32 address = frame.at(2u);
    func_08B3FA98(game, address);
    const u32 socket = word(game, source);
    const u32 raw = func_08B3F8A0(game, address);
    const u32 received = call_address(game, 0x08C7AE38u, {socket, raw, port, 0u, 1u}).v0;
    if (signed_of(received) < 0) return;

    if (word(game, self + 0x18u) != 0u) {
        const u32 packet = frame.at(0x18u);
        const u32 packet_name = frame.at(0x1Cu);
        const u32 name = frame.at(0x32u);
        func_08B3FA98(game, packet_name);
        func_08B3FA98(game, name);
        put(game, packet, 0u);
        func_08B3F838(game, packet_name);
        func_08B3F838(game, name);
        put8(game, frame.at(0x48u), 0u);
        put8(game, frame.at(0x49u), 0u);
        put8(game, frame.at(0x4Au), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), 0u);
        put(game, frame.at(0x54u), 0u);
        put(game, frame.at(0x58u), 0u);
        put(game, packet, received);
        func_08B3F8C0(game, packet_name, self + 0x70u);
        func_08B3F7CC(game, name, address);
        func_08B3FA3C(game, name, u16_at(game, port));
        const u32 handler = word(game, self + 0x18u);
        const u32 cookie = word(game, self + 0x1Cu);
        put8(game, frame.at(0x4Au), 0u);
        if (call_pointer(game, handler, {packet, cookie}).v0 == 0u) {
            call_virtual(game, self, 0xACu, {self, packet});
            return;
        }
    }

    const u32 entry = call_virtual(game, self, 0xA0u, {self, 0x2400u}).v0;
    put(game, entry, received);
    const u32 entry_name = entry + 0x1Au;
    func_08B3F8C0(game, entry + 4u, self + 0x70u);
    func_08B3F7CC(game, entry_name, address);
    func_08B3FA3C(game, entry_name, u16_at(game, port));
    put8(game, entry + 0x30u, 1u);
    put8(game, entry + 0x32u, 0u);
    func_08B46904(game, self, entry);
    for (u32 index = 0u; index != 8u; ++index) {
        const u32 slot = self + 0x489Cu + index * 0x16u;
        if (func_08B3F964(game, slot, entry_name) != 0u) func_08B3F838(game, slot);
    }
}

// If the object a0 is open (byte +0x8C), sends to id a1 from its socket and queues a record for it, copying the block into a2.
// Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x08B46C78u, func_08B46C78, Word, (Game &game, u32 object, u32 a1, u32 output)) {
    const u32 id = a1 & 0xFFFFu;
    Frame frame(game, 0x20u);
    if (u8_at(game, object + 0x8Cu) == 0u) {
        return 0u;
    }
    const u32 status = call_address(game, 0x08C7AE58u, {object + 0x70u, id, 0x2000u, 0x7A120u, 0x1Eu, 5u, 0u}).v0;
    if (signed_of(status) < 0) {
        if (status == 0x8041070Au) call_address(game, 0x08C7AE00u, {id, 0u});
        return 0u;
    }
    const u32 record = call_virtual(game, object, 0xA0u, {object, 0x2400u}).v0;
    const u32 block = record + 4u;
    put(game, record, status);
    func_08B3F8C0(game, block, object + 0x70u);
    func_08B3FA3C(game, block, id);
    put8(game, record + 0x30u, 1u);
    put8(game, record + 0x31u, 1u);
    func_08B46904(game, object, record);
    func_08B3F7CC(game, output, block);
    return 1u;
}

// If the object a0 is open (byte +0x8C), connects to port a1 and queues a record for it. Returns the record's first word
// (the handle), or -1.
GT_FUNCTION(0x08B46ED8u, func_08B46ED8, Word, (Game &game, u32 object, u32 a1)) {
    const u32 port = a1 & 0xFFFFu;
    Frame frame(game, 0x20u);
    if (u8_at(game, object + 0x8Cu) == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 handle = call_address(game, 0x08C7AE10u, {object + 0x70u, port, 0x2000u, 0u}).v0;
    if (signed_of(handle) < 0) {
        return 0xFFFFFFFFu;
    }
    const u32 record = call_virtual(game, object, 0xA0u, {object, 0u}).v0;
    const u32 block = record + 4u;
    put(game, record, handle);
    func_08B3F8C0(game, block, object + 0x70u);
    func_08B3FA3C(game, block, port);
    put8(game, record + 0x30u, 1u);
    put8(game, record + 0x32u, 1u);
    func_08B46904(game, object, record);
    return word(game, record);
}

// Builds a request on the stack from a1-a3 and the object's virtual +0x3C, then passes it to the virtual +0x64 with t0 and
// the low byte of t1. Returns what that virtual returned.
GT_FUNCTION(0x08B47D10u, func_08B47D10, Word, (Game &game, u32 self, u32 value, u32 second, u32 third, u32 extra, u32 a5)) {
    const u32 flag = a5 & 0xFFu;
    Frame frame(game, 0x550u);
    const u32 request = frame.at(0u);
    func_08B47AB8(game, request);
    const GuestResult both = call_virtual(game, self, 0x3Cu, {self});
    const u32 low = both.v0;
    const u32 high = both.v1;
    put(game, frame.at(8u), low);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(0x14u), value);
    func_08B47AE8(game, request, second, third);
    const u32 result = call_virtual(game, self, 0x64u, {self, request, extra, flag}).v0;
    func_08B47ACC(game);
    return result;
}

// Relocates the "RT03" block at a0 to the base a1: stores the change of base at +4 and, if it moved, relocates each of its
// 0x10 byte entries.
GT_FUNCTION(0x08B489D0u, func_08B489D0, Void, (Game &game, u32 block, u32 base)) {
    Frame frame(game, 0x20u);
    if (word(game, block) != 0x33305452u) {
        return;
    }
    const u32 old_base = word(game, block + 4u);
    const u32 delta = base - old_base;
    put(game, block + 4u, delta);
    if (delta == 0u) {
        return;
    }
    const s32 count = s32_at(game, block + 0xCu);
    if (count <= 0) return;
    s32 index = 0;
    do {
        func_08B48944(game, block + 0x10u + static_cast<u32>(index) * 0x10u, delta);
        ++index;
    } while (index < s32_at(game, block + 0xCu));
}

// Loads the object a0 from the source a1 into the buffer a2 of a3 bytes (allocated if a2 is null). Returns 1 if it is
// loaded, 0 if the buffer is too small or the read fails.
GT_FUNCTION(0x08B48A74u, func_08B48A74, Void, (Game &game, u32 self, u32 source, u32 buffer, s32 capacity)) {
    Frame frame(game, 0x120u);
    if (word(game, self) != 0u) {
        return;
    }
    func_08B0EC60(game, frame.at(0x80u), source);
    copy_record_129(game, frame.at(0u), frame.at(0x80u));
    const u32 size = word(game, frame.at(0x10u));
    if (buffer == 0u) {
        buffer = static_cast<u32>(gt_libc_malloc(game, size));
        put8(game, self + 4u, 1u);
    } else if (capacity < signed_of(size)) {
        return;
    }
    put(game, frame.at(4u), size);
    put(game, frame.at(0u), buffer);
    func_08B100D0(game, frame.at(0xC0u), source, frame.at(0u), 1u);
    copy_record_129(game, frame.at(0x40u), frame.at(0xC0u));
    if (word(game, frame.at(0x40u)) != 0u) {
        return;
    }
    func_08B48A68(game, self, buffer);
}

// Adds f12 times column a2 to column a1 of the 4x4 float matrix at a0. Returns the address of the target column.
GT_FUNCTION(0x08B4E24Cu, func_08B4E24C, Void, (Game &game, u32 matrix, u32 a1, u32 a2, float scale)) {
    const u32 target = matrix + a1 * 4u;
    const u32 source = matrix + a2 * 4u;
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        const float added = float_at(game, source + offset) * scale;
        put_float(game, target + offset, float_at(game, target + offset) + added);
    }
}

// Calls 0x08B52308 with the number of items of size 0x08B52320(a2) that fit in t3 bytes (t3 * 8 bits), then tail-calls
// 0x08B54730(a0, a3, t0, t1).
GT_FUNCTION(0x08B5236Cu, func_08B5236C, Void,
            (Game &game, u32 object, u32 second, u32 format, u32 buffer, u32 third, u32 fourth, u32, u32 a7)) {
    const u32 bits = a7 * 8u;
    {
        Frame frame(game, 0x20u);
        const u32 item_bits = func_08B52320(game, format);
        const u32 count = item_bits == 0u ? 0xFFFFFFFFu : bits / item_bits;
        func_08B52308(game, object, buffer, second, format, count);
    }
    func_08B54730(game, object, buffer, third, fourth);
}

} // namespace gt::game
