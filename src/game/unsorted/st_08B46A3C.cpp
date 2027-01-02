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
static void copy_record_129(Game &game, u32 target, u32 source) {
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, target + offset, word(game, source + offset));
}

} // namespace

} // namespace st_08B46A3C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B46A3C;

// Destructor of the object at a0: sets its vtable, tears down its members and tail-calls 0x08B64654 on it.
GT_FUNCTION(0x08B46A3Cu, Class_08CDAAB8_destroy_and_free, Void, (Game &game, Ptr<Object_08B46270> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = pointer_cast<Object_08B400F0_table>(methods_08CDAAB8);
        remove_adhocctl_handler(game, object);
        // An empty countdown over the array at +0x489C leaves -1 behind.
        LightMutex_delete_mutex(game, object + 0x48u);
        teardown_embedded_members(game, pointer_cast<Object_08B47C50>(object));
    }
    operator_delete(game, object);
}

// Receives a message on the socket of a1 and offers it to the handler of the object a0; unless the handler takes it, queues it
// and matches the sender against the eight names at +0x489C.
GT_FUNCTION(0x08B46AA0u, accept_connection, Void, (Game &game, Ptr<Object_08B46270> self, Ptr<Object_08B4665C_1> source)) {
    GT_FRAME(0x80u);
    GT_LOCAL(u16, port, 0u);
    GT_LOCAL(Object_08B3F7CC, address, 2u);
    reset_record_2(game, &address);
    const u32 socket = source->socket;
    const u32 raw = func_08B3F8A0(game, address_of(address));
    const s32 received = platform::net_adhoc_ptp_accept(game, socket, raw, address_of(port), 0, 1);
    if (received < 0) return;

    if (self->f18 != 0u) {
        GT_LOCAL(u32, packet, 0x18u);
        GT_LOCAL(Object_08B3F7CC, packet_name, 0x1Cu);
        const u32 name = frame.at(0x32u);
        reset_record_2(game, &packet_name);
        reset_record_2(game, name);
        packet = 0u;
        clear_record_words_and_bytes(game, pointer_cast<u8>(&packet_name));
        clear_record_words_and_bytes(game, name);
        put8(game, frame.at(0x48u), 0u);
        put8(game, frame.at(0x49u), 0u);
        put8(game, frame.at(0x4Au), 0u);
        put(game, frame.at(0x4Cu), 0u);
        put(game, frame.at(0x50u), 0u);
        put(game, frame.at(0x54u), 0u);
        put(game, frame.at(0x58u), 0u);
        packet = received;
        set_six_byte_key(game, &packet_name, self + 0x70u);
        copy_record_4(game, name, &address);
        func_08B3FA3C(game, name, port);
        const u32 handler = self->f18;
        const u32 cookie = self->cookie;
        put8(game, frame.at(0x4Au), 0u);
        if (call_pointer(game, handler, {address_of(packet), cookie}).v0 == 0u) {
            call_virtual(game, self, 0xACu, {self, address_of(packet)});
            return;
        }
    }

    const Ptr<Object_08B46AA0_entry> entry = call_virtual(game, self, 0xA0u, {self, 0x2400u}).v0;
    entry->received = received;
    const Ptr<Object_08B3F7CC> entry_name = address_of(entry->name);
    set_six_byte_key(game, address_of(entry->key), self + 0x70u);
    copy_record_4(game, entry_name, &address);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(entry_name), port);
    put8(game, entry + 0x30u, 1u);
    put8(game, entry + 0x32u, 0u);
    append_new_record(game, self, entry);
    for (u32 index = 0u; index != 8u; ++index) {
        const Ptr<u8> slot = self + 0x489Cu + index * 0x16u;
        if (has_matching_key(game, pointer_cast<Object_08B3F7CC>(slot), pointer_cast<Object_08B3F964_1>(entry_name)) != 0u) clear_record_words_and_bytes(game, slot);
    }
}

// If the object a0 is open (byte +0x8C), sends to id id_word from its socket and queues a record for it, copying the block into a2.
// Returns 1 on success, 0 otherwise.
GT_FUNCTION(0x08B46C78u, Class_08CDAAB8_listen_for_connection, Word, (Game &game, Ptr<Object_08B46270> object, u32 id_word, Ptr<Object_08B3F7CC> output)) {
    const u32 id = id_word & 0xFFFFu;
    GT_FRAME(0x20u);
    if (u8_at(game, object + 0x8Cu) == 0u) {
        return 0u;
    }
    const s32 status = platform::net_adhoc_ptp_listen(game, object + 0x70u, id, 0x2000, 0x7A120, 0x1E, 5, 0);
    if (status < 0) {
        if (status == 0x8041070Au) platform::net_adhoc_ptp_close(game, id, 0);
        return 0u;
    }
    const Ptr<Object_08B46C78_record> record = call_virtual(game, object, 0xA0u, {object, 0x2400u}).v0;
    const Ptr<Object_08B3F7CC> block = address_of(record->f4);
    record->f0 = status;
    set_six_byte_key(game, block, object + 0x70u);
    func_08B3FA3C(game, pointer_cast<Object_08B3FA3C>(block), id);
    record->f30 = 1u;
    record->f31 = 1u;
    append_new_record(game, object, record);
    copy_record_4(game, output, block);
    return 1u;
}

// If the object a0 is open (byte +0x8C), connects to port port_word and queues a record for it. Returns the record's first word
// (the handle), or -1.
GT_FUNCTION(0x08B46ED8u, Class_08CDAAB8_open_pdp_socket, Word, (Game &game, Ptr<Object_08B46270> object, u32 port_word)) {
    const u32 port = port_word & 0xFFFFu;
    GT_FRAME(0x20u);
    if (u8_at(game, object + 0x8Cu) == 0u) {
        return 0xFFFFFFFFu;
    }
    const s32 handle = platform::net_adhoc_pdp_create(game, object + 0x70u, port, 0x2000, 0u);
    if (handle < 0) {
        return 0xFFFFFFFFu;
    }
    const Ptr<Object_08B46ED8_record> record = call_virtual(game, object, 0xA0u, {object, 0u}).v0;
    const u32 block = record + 4u;
    record->handle = handle;
    set_six_byte_key(game, block, object + 0x70u);
    func_08B3FA3C(game, block, port);
    record->f30 = 1u;
    record->f32 = 1u;
    append_new_record(game, object, record);
    return record->handle;
}

// Builds a request on the stack from a1-a3 and the object's virtual +0x3C, then passes it to the virtual +0x64 with t0 and
// the low byte of t1. Returns what that virtual returned.
GT_FUNCTION(0x08B47D10u, build_and_send_request, Word, (Game &game, u32 self, u32 value, Ptr<u8> second, u32 third, u32 extra, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x550u);
    const u32 request = frame.at(0u);
    func_08B47AB8(game, request);
    const GuestResult both = call_virtual(game, self, 0x3Cu, {self});
    const u32 low = both.v0;
    const u32 high = both.v1;
    put(game, frame.at(8u), low);
    put(game, frame.at(0xCu), high);
    put(game, frame.at(0x14u), value);
    set_payload(game, request, second, third);
    const u32 result = call_virtual(game, self, 0x64u, {self, request, extra, flag}).v0;
    func_08B47ACC(game);
    return result;
}

// Relocates the "RT03" block at a0 to the base a1: stores the change of base at +4 and, if it moved, relocates each of its
// 0x10 byte entries.
GT_FUNCTION(0x08B489D0u, relocate_block_2, Void, (Game &game, Ptr<Object_08B489D0> block, Ptr<Object_08B489D0> base)) {
    GT_FRAME(0x20u);
    if (block->magic != 0x33305452u) {
        return;
    }
    const u32 old_base = block->old_base;
    const u32 delta = base - old_base;
    block->old_base = delta;
    if (delta == 0u) {
        return;
    }
    const s32 count = signed_of(block->count);
    if (count <= 0) return;
    s32 index = 0;
    do {
        relocate_record_list(game, address_of(block->records[index]), delta);
        ++index;
    } while (index < signed_of(block->count));
}

// Loads the object a0 from the source a1 into the buffer a2 of a3 bytes (allocated if a2 is null). Returns 1 if it is
// loaded, 0 if the buffer is too small or the read fails.
GT_FUNCTION(0x08B48A74u, load_file_into_buffer_2, Void, (Game &game, Ptr<Object_08B487AC> self, u32 source, Ptr<Object_08B489D0> buffer, s32 capacity)) {
    GT_FRAME(0x120u);
    if (self->owned_buffer != 0u) {
        return;
    }
    get_file_status(game, frame.at(0x80u), source);
    copy_record_129(game, frame.at(0u), frame.at(0x80u));
    const u32 size = word(game, frame.at(0x10u));
    if (buffer == 0u) {
        buffer = static_cast<u32>(gt_libc_malloc(game, size));
        self->is_loaded = 1u;
    } else if (capacity < signed_of(size)) {
        return;
    }
    put(game, frame.at(4u), size);
    put(game, frame.at(0u), buffer);
    request_file_with_empty_ranges_2(game, frame.at(0xC0u), source, frame.at(0u), 1u);
    copy_record_129(game, frame.at(0x40u), frame.at(0xC0u));
    if (word(game, frame.at(0x40u)) != 0u) {
        return;
    }
    func_08B48A68(game, self, buffer);
}

// Adds f12 times column source_column to column index of the 4x4 float matrix at a0. Returns the address of the target column.
GT_FUNCTION(0x08B4E24Cu, add_scaled_matrix4_column, Void, (Game &game, u32 matrix, u32 index, u32 source_column, float scale)) {
    const u32 target = matrix + index * 4u;
    const u32 source = matrix + source_column * 4u;
    for (u32 offset = 0u; offset < 0x40u; offset += 0x10u) {
        const float added = float_at(game, source + offset) * scale;
        put_float(game, target + offset, float_at(game, target + offset) + added);
    }
}

} // namespace gt::game
