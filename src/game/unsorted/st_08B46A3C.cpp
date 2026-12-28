// Structured rewrites of functions from 08B46A3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDA.hpp"
#include "gt/types/08B4.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/network.hpp"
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
GT_FUNCTION(0x08B46A3Cu, func_08B46A3C, Void, (Game &game, Ptr<Object_08B46270> object)) {
    {
        GT_FRAME(0x10u);
        object->f0 = pointer_cast<Object_08B400F0_table>(methods_08CDAAB8);
        func_08B46880(game, object);
        // An empty countdown over the array at +0x489C leaves -1 behind.
        func_08B28DC4(game, object + 0x48u);
        func_08B486A8(game, pointer_cast<Object_08B47C50>(object));
    }
    func_08B64654(game, object);
}

// Receives a message on the socket of a1 and offers it to the handler of the object a0; unless the handler takes it, queues it
// and matches the sender against the eight names at +0x489C.
GT_FUNCTION(0x08B46AA0u, func_08B46AA0, Void, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B4665C_1> source)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u16, port, 0u);
    GT_LOCAL(Object_08B3F7CC, address, 2u);
    func_08B3FA98(game, &address);
    const u32 socket = source->f0;
    const u32 raw = func_08B3F8A0(game, address_of(address));
    const u32 received = platform::net_adhoc_ptp_accept(game, socket, raw, address_of(port), 0, 1);
    if (signed_of(received) < 0) return;

    if (self->f18 != 0u) {
        GT_LOCAL(u32, packet, 0x18u);
        GT_LOCAL(Object_08B3F7CC, packet_name, 0x1Cu);
        const u32 name = frame.at(0x32u);
        func_08B3FA98(game, &packet_name);
        func_08B3FA98(game, name);
        packet = 0u;
        func_08B3F838(game, pointer_cast<u8>(&packet_name));
        func_08B3F838(game, name);
        put8(game, frame.at(0x48u), 0u);
        put8(game, frame.at(0x49u), 0u);
        put8(game, frame.at(0x4Au), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), 0u);
        put(game, frame.at(0x54u), 0u);
        put(game, frame.at(0x58u), 0u);
        packet = received;
        func_08B3F8C0(game, &packet_name, self + 0x70u);
        func_08B3F7CC(game, name, &address);
        func_08B3FA3C(game, name, port);
        const u32 handler = self->f18;
        const u32 cookie = self->f1C;
        put8(game, frame.at(0x4Au), 0u);
        if (call_pointer(game, handler, {address_of(packet), cookie}).v0 == 0u) {
            call_virtual(game, self, 0xACu, {self, address_of(packet)});
            return;
        }
    }

    const Ptr<Object_08B46AA0_entry> entry = call_virtual(game, self, 0xA0u, {self, 0x2400u}).v0;
    entry->f0 = received;
    const Ptr<Object_08B3F7CC> entry_name = address_of(entry->f1A);
    func_08B3F8C0(game, address_of(entry->f4), self + 0x70u);
    func_08B3F7CC(game, entry_name, &address);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(entry_name), port);
    put8(game, entry + 0x30u, 1u);
    put8(game, entry + 0x32u, 0u);
    func_08B46904(game, self, entry);
    for (u32 index = 0u; index != 8u; ++index) {
        const Ptr<u8> slot = self + 0x489Cu + index * 0x16u;
        if (func_08B3F964(game, pointer_cast<Object_08B3F7CC>(slot), pointer_cast<Object_08B3F964_1>(entry_name)) != 0u) func_08B3F838(game, slot);
    }
}

// If the object a0 is open (byte +0x8C), sends to id a1 from its socket and queues a record for it, copying the block into a2.
// Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x08B46C78u, func_08B46C78, Word, (Game &game, Ptr<Object_08B46270> object, u32 a1, Ptr<Object_08B3F7CC> output)) {
    const u32 id = a1 & 0xFFFFu;
    GT_FRAME(0x20u);
    if (u8_at(game, object + 0x8Cu) == 0u) {
        return 0u;
    }
    const u32 status = platform::net_adhoc_ptp_listen(game, object + 0x70u, id, 0x2000, 0x7A120, 0x1E, 5, 0);
    if (signed_of(status) < 0) {
        if (status == 0x8041070Au) platform::net_adhoc_ptp_close(game, id, 0);
        return 0u;
    }
    const Ptr<Object_08B46C78_record> record = call_virtual(game, object, 0xA0u, {object, 0x2400u}).v0;
    const Ptr<Object_08B3F7CC> block = address_of(record->f4);
    record->f0 = status;
    func_08B3F8C0(game, block, object + 0x70u);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(block), id);
    record->f30 = 1u;
    record->f31 = 1u;
    func_08B46904(game, object, record);
    func_08B3F7CC(game, output, block);
    return 1u;
}

// If the object a0 is open (byte +0x8C), connects to port a1 and queues a record for it. Returns the record's first word
// (the handle), or -1.
GT_FUNCTION(0x08B46ED8u, func_08B46ED8, Word, (Game &game, Ptr<Object_08B46270> object, u32 a1)) {
    const u32 port = a1 & 0xFFFFu;
    GT_FRAME(0x20u);
    if (u8_at(game, object + 0x8Cu) == 0u) {
        return 0xFFFFFFFFu;
    }
    const u32 handle = platform::net_adhoc_pdp_create(game, object + 0x70u, port, 0x2000, 0u);
    if (signed_of(handle) < 0) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08B46ED8_record> record = call_virtual(game, object, 0xA0u, {object, 0u}).v0;
    const u32 block = record + 4u;
    record->f0 = handle;
    func_08B3F8C0(game, block, object + 0x70u);
    func_08B3FA3C(game, block, port);
    record->f30 = 1u;
    record->f32 = 1u;
    func_08B46904(game, object, record);
    return record->f0;
}

// Builds a request on the stack from a1-a3 and the object's virtual +0x3C, then passes it to the virtual +0x64 with t0 and
// the low byte of t1. Returns what that virtual returned.
GT_FUNCTION(0x08B47D10u, func_08B47D10, Word, (Game &game, u32 self, u32 value, Ptr<u8> second, u32 third, u32 extra, u32 a5)) {
    const u32 flag = a5 & 0xFFu;
    GT_FRAME(0x550u);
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
GT_FUNCTION(0x08B489D0u, func_08B489D0, Void, (Game &game, Ptr<Object_08B489D0> block, Ptr<Object_08B489D0> base)) {
    GT_FRAME(0x20u);
    if (block->f0 != 0x33305452u) {
        return;
    }
    const u32 old_base = block->f4;
    const u32 delta = base - old_base;
    block->f4 = delta;
    if (delta == 0u) {
        return;
    }
    const s32 count = signed_of(block->fC);
    if (count <= 0) return;
    s32 index = 0;
    do {
        func_08B48944(game, address_of(block->f10[index]), delta);
        ++index;
    } while (index < signed_of(block->fC));
}

// Loads the object a0 from the source a1 into the buffer a2 of a3 bytes (allocated if a2 is null). Returns 1 if it is
// loaded, 0 if the buffer is too small or the read fails.
GT_FUNCTION(0x08B48A74u, func_08B48A74, Void, (Game &game, Ptr<Object_08B487AC> self, u32 source, Ptr<Object_08B489D0> buffer, s32 capacity)) {
    GT_FRAME(0x120u);
    if (self->f0 != 0u) {
        return;
    }
    func_08B0EC60(game, frame.at(0x80u), source);
    copy_record_129(game, frame.at(0u), frame.at(0x80u));
    const u32 size = word(game, frame.at(0x10u));
    if (buffer == 0u) {
        buffer = static_cast<u32>(gt_libc_malloc(game, size));
        self->f4 = 1u;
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
            (Game &game, Ptr<Object_08B52308> object, u32 second, u32 format, u32 buffer, u32 third, u32 fourth, u32, u32 a7)) {
    const u32 bits = a7 * 8u;
    {
        GT_FRAME(0x20u);
        const u32 item_bits = func_08B52320(game, format);
        const u32 count = item_bits == 0u ? 0xFFFFFFFFu : bits / item_bits;
        func_08B52308(game, object, buffer, second, format, count);
    }
    func_08B54730(game, object, buffer, third, fourth);
}

} // namespace gt::game
