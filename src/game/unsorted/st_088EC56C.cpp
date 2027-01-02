// Structured rewrites of functions from 088EC56C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C89.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/globals/08D76.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088EC56C {

using namespace gt::game::structured;

namespace {

// Copies `bytes` (a multiple of 16) from one word-aligned block to another, four words read and then four written.
static void copy_quads_041(Game &game, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 16u) {
        const u32 first = word(game, source + offset);
        const u32 second = word(game, source + offset + 4u);
        const u32 third = word(game, source + offset + 8u);
        const u32 fourth = word(game, source + offset + 12u);
        put(game, destination + offset, first);
        put(game, destination + offset + 4u, second);
        put(game, destination + offset + 8u, third);
        put(game, destination + offset + 12u, fourth);
    }
}

} // namespace

} // namespace st_088EC56C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088EC56C;

// Constructor: clears the fields, builds the member at +0xBC, the 16-byte block at +0xCC with its two objects, the shared
// static at +0xD0 (built once) and the 1- and 2-byte buffers at +0xD4 / +0xDC (the second filled with 0xFFFF).
static u32 construct_041(Game &game, u32 self) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB8760_2, local_0, 0u);
    put(game, self, methods_08CC3A50);
    put(game, self + 0x1Cu, 0u);
    for (u32 offset = 8u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 0x20u, 0u);
      // what the empty count-down loop leaves
    func_088AFAF0(game, self + 0xBCu);
    put8(game, self + 0xC8u, 8u);
    put(game, self + 0xC4u, 0u);
    put8(game, self + 0xCBu, 0u);
    const u32 block = static_cast<u32>(operator_new(game, 0x10u));
    put(game, block, 0u);
    put(game, block + 4u, 1u);
    const u32 first = static_cast<u32>(operator_new_array(game, 0x54u));
    reset_reader_scratch_record(game, first);
    put(game, block, first);
    put(game, block + 0xCu, 1u);
    put(game, block + 8u, 0u);
    const u32 second = static_cast<u32>(operator_new_array(game, 8u));
    func_088F0EF4(game, second);
    put(game, block + 8u, second);

    constexpr u32 guard = &g_08D75FF8;
    constexpr u32 shared = &g_08D76000;
    put(game, self + 0xCCu, block);
    const s32 built = s8_at(game, guard);
    if (built == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        put(game, shared, methods_08CC3B00);
        cxa_guard_release(game, guard);
    }
    put(game, self + 0xD0u, shared);
    put(game, self + 0xD8u, 1u);
    put(game, self + 0xD4u, 0u);
    const u32 bytes = static_cast<u32>(operator_new_array(game, 1u));
    put(game, self + 0xD4u, bytes);
    put(game, self + 0xDCu, 0u);
    put(game, self + 0xE0u, 1u);
    const u32 halves = static_cast<u32>(operator_new_array(game, 2u));
    put(game, self + 0xE8u, 0u);
    put8(game, self + 0xC9u, 0u);
    put8(game, self + 0xCAu, 0u);
    const u32 length = word(game, self + 0xE0u);
    put(game, self + 0xDCu, halves);
    local_0.f0 = 0xFFFFFFFFu;
    fill_halfword_range_2(game, halves, halves + length * 2u, &local_0);
    const u32 begin = word(game, self + 0xDCu);
    put(game, self + 0xE4u, begin);
    return begin;
}

// When the object (a2) has a word at +0xB4, hands 0x088EDD5C a request built on the stack and, if the object's source
// (+0x538, virtual +0xA0) then answers non-zero, calls 0x088EE154(object, a0).
GT_FUNCTION(0x088EC56Cu, queue_found_entry_request, Word, (Game &game, u32 caller, u32 lookup_key, Ptr<Object_088EC56C_2> object)) {
    u32 result = 0u;
    GT_FRAME(0x30u);
    const u32 source = object->source;
    const Ptr<Object_088EC56C_found> found = call_virtual(game, source, 0x74u, {source, lookup_key}).v0;
    const u32 enabled = object->callback;
    if (enabled == 0u) {
        return enabled;
    }
    const u32 field_C0 = object->fC0;
    put(game, frame.at(0u), 1u);
    put(game, frame.at(4u), field_C0);
    put(game, frame.at(8u), 0u);
    const u32 field_10 = found->f10;
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), field_10);
    put(game, frame.at(0x14u), 0u);
    put8(game, frame.at(0x18u), 0u);
    queue_ring_request_2(game, object, found, frame.at(0u));
    const u32 current = object->source;
    if ((result = call_virtual(game, current, 0xA0u, {current}).v0) == 0u) return result;
    return push_ring_value(game, object, caller);
}

// Message handler (a0 = sender id, a1 = message 0..14, a2 = data, a3 = length, t0 = object): stores the records the
// messages carry, calls the object's callbacks (+0x4E0, +0x4F4). The object's own id only passes the messages in 0x3128.
GT_FUNCTION(0x088ED758u, handle_message, Word, (Game &game, u32 id, u32 message, Ptr<Object_088ED758_2> data, u32 length, Ptr<Object_088ED758_4> self)) {
    GT_FRAME(0x70u);
    const u32 owner = self->owner;
    const u32 owner_id = call_virtual(game, owner, 0x90u, {owner}).v0;
    if (owner_id == id) {
        if (message >= 0xEu || ((1u << message) & 0x3128u) == 0u) {
            return 0u;
        }
    } else if (message >= 0xFu) {
        return 0u;
    }
    u32 result = methods_08C89F30 + message * 4u;  // the jump table slot, which message 4 returns
    const u32 section = self + 0x1C8u;
    switch (message) {
    case 0:
        result = gt_libc_memcpy(game, self->buffer, pointer_cast<u8>(data), length);
        self->half_length = length >> 1;
        break;
    case 1: {
            const u32 record = frame.at(0u);
            if ((data & 3u) != 0u) {
                for (u32 offset = 0u; offset < 0x50u; offset += 4u) put(game, record + offset, unaligned_word(game, data + offset));
            } else {
                copy_quads_041(game, record, data, 0x50u);
            }
            gt_libc_page_heap_heap_lock(game, section);
            const Ptr<Object_088ED758_held> held = address_of(self->held);
            bool replace = true;
            if (held->f0 != -1) {
                const u32 low = word(game, record + 8u);
                const u32 held_low = held->f8;
                const u32 high = word(game, record + 0xCu);
                const u32 held_high = held->fC;
                if (held_low == low && held_high == high) {
                    replace = false;
                } else {
                    const u32 flag = self->f52A;
                    const bool older = high < held_high || (high == held_high && low < held_low);
                    replace = flag != (older ? 1u : 0u);
                }
            }
            if (replace) {
                copy_quads_041(game, held, record, 0x50u);
                self->f529 = 1u;
                self->f528 = 0u;
            }
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
            break;
        }
    case 2: {
            const Ptr<Object_088ED758_entry> entry = address_of(self->entries[s16_at(game, data)]);
            copy_quads_041(game, entry, data, 0x90u);
            entry->f89 = 1u;
            result = 1u;
            break;
        }
    case 3: {
            const u32 low = data->low;
            const u32 high = data->high;
            self->f527 = 1u;
            self->f208 = low;
            self->f20C = high;
            self->f52C = 0u;
            self->f200 = static_cast<u32>(data->f8);
            if (data->fA != 0) {
                for (u32 i = 0u; i < 4u; ++i) self->f458[i] = data->fC[i];
            } else {
                self->f458[0u] = 0xFFFFu;
            }
            for (u32 i = 0u; i < 4u; ++i) self->f4AC[i] = data->f14[i];
            self->f52B = 1u;
            result = 1u;
            break;
        }
    case 5: {
            u32 state = 3u;
            if ((data->low | data->high) == 0u) state = s8_at(game, data + 0xAu) == 0 ? 2u : 1u;
            gt_libc_page_heap_heap_lock(game, section);
            if (state == 1u) {
                const u32 expected = self->f548;
                if (expected == 0xFFFFFFFFu || expected != self->f54C) state = 0u;
            }
            put8(game, self + static_cast<u32>(data->f8) + 0x460u, state);
            const u32 row = self + static_cast<u32>(data->f8) * 8u;
            const u32 low = data->low;
            const u32 high = data->high;
            put(game, row + 0x468u, low);
            put(game, row + 0x46Cu, high);
            const u32 index = static_cast<u32>(data->f8);
            self->f4A8[index] = u8_at(game, data + 0xBu);
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
            break;
        }
    case 6: {
            gt_libc_page_heap_heap_lock(game, section);
            const Ptr<Object_088ED758_table> table = self->method_table;
            self->flags[id] = 1u;
            const GuestResult both = call_pointer(game, table->callback, {self, 0u, table});
            const u32 low = both.v0;
            const u32 high = both.v1;
            const Ptr<Object_088ED758_group> group = address_of(self->f4C0);
            const u32 total = group->total;
            group->f18 = low;
            group->f1C = high;
            group->f0[id] = total / 1020u + 1u;
            self->f4C0.f8 = 2u;
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
            break;
        }
    case 7: {
            const u32 offset = u8_at(game, data + 2u) * 32u + 0x4C0u;
            const Ptr<Object_088ED758_transfer> transfer = self + offset;
            const Ptr<Object_0880D054_2> buffer = transfer->buffer;
            if (buffer == 0u) {
                result = offset;
                break;
            }
            const u32 chunk = u8_at(game, data + 1u);
            const u32 count = u8_at(game, data);
            gt_libc_memcpy(game, buffer + chunk * 1020u, data + 4u, count);
            const u32 added = u8_at(game, data);
            const u32 received = transfer->received + added;
            const u32 expected = transfer->expected;
            transfer->received = received;
            result = received;
            if (received < expected) break;
            // ll / sc: the state goes from 3 to 4.
            if (transfer->f8 != 3u) {
                result = 4u;
                break;
            }
            transfer->f8 = 4u;
            result = 1u;
            break;
        }
    case 8: {
            gt_libc_page_heap_heap_lock(game, section);
            const u32 row = self + static_cast<u32>(data->fA) * 8u;
            const u32 low = data->low;
            const u32 high = data->high;
            put(game, row + 0x488u, low);
            put(game, row + 0x48Cu, high);
            const u32 index = static_cast<u32>(data->fA);
            self->f4B0[index] = u8_at(game, data + 0xCu);
            result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
            break;
        }
    case 9: {
            const u32 flag = u8_at(game, data + 3u);
            const u32 callback = self->callback;
            result = flag;
            if (callback == 0u) break;
            const u32 payload = flag != 0u ? 0u : data + 4u;
            const u32 kind = u8_at(game, data + 2u);
            const u32 user = self->user;
            const u32 first = static_cast<u32>(s8_at(game, data));
            const u32 second = static_cast<u32>(s8_at(game, data + 1u));
            result = call_address(game, callback, {first, second, payload, kind, user}).v0;
            break;
        }
    case 10: {
            const u32 callback = self->callback;
            result = callback;
            if (callback == 0u) break;
            const u32 first = static_cast<u32>(s8_at(game, data));
            result = call_address(game, callback, {first, 0xFFFFFFFFu, 0u, 0u, self->user}).v0;
            break;
        }
    case 11: {
            const u32 callback = self->f4F4;
            result = callback;
            if (callback == 0u) break;
            const u32 user = self->user_2;
            result = call_address(game, callback, {static_cast<u32>(s8_at(game, data + 8u)), data, user}).v0;
            break;
        }
    case 12: {
            self->f527 = 1u;
            self->f52C = 1u;
            const u32 low = data->low;
            const u32 high = data->high;
            self->f500 = low;
            self->f504 = high;
            for (u32 i = 0u; i < 4u; ++i) self->f4AC[i] = u8_at(game, data + 8u + i);
            self->f52B = 1u;
            result = 1u;
            break;
        }
    case 13: {
            const u32 request = frame.at(0u);
            put(game, request, 0x21u);
            put(game, request + 0x14u, data);
            put(game, request + 0x18u, length);
            put(game, request + 0x10u, id);
            put(game, request + 4u, 0u);
            put(game, request + 8u, 0u);
            put(game, request + 0x1Cu, 0u);
            put(game, request + 0xCu, id);
            result = invoke_global_handler(game, request);
            break;
        }
    case 14: {
            const s32 value = s16_at(game, data);
            result = 0xFFFFFFFFu;
            if (value != -1) self->f510 = static_cast<u32>(value);
            break;
        }
    default:
        break;
    }
    return result;
}

// Under the lock at object +8, runs 0x088EEDD8 on each of the four 0x90-byte entries of the table at object +4.
GT_FUNCTION(0x088EF0A8u, copy_all_source_buffers, Word, (Game &game, Ptr<Object_088EEF20> object)) {
    const Ptr<Object_08ACD7F4_1> section = address_of(object->mutex);
    {
        GT_FRAME(0x20u);
        gt_libc_page_heap_heap_lock(game, section);
        for (u32 offset = 0u; offset != 0x240u; offset += 0x90u) {
            copy_between_source_and_buffer(game, object->block + offset);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
}

// Reads a record from a stream into dest (a1), cleared to the size the object (a0) reports: header bytes, a count, then
// `count` 0x54-byte entries, `count` 8-byte entries and `count` single bytes.
GT_FUNCTION(0x088F03E4u, Class_08CC3A50_write_description, Word, (Game &game, Ptr<Object_088DB5CC_1> self, Ptr<u8> dest)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, count_slot, 0u);
    const u32 stream = frame.at(4u);
    const u32 size = call_virtual(game, self, 0x40u, {self}).v0;
    gt_libc_memset(game, dest, 0u, size);
    const u32 head = word(game, word(game, self + 0xCCu) + 4u);
    put(game, stream, dest);
    count_slot = head;
    write_description_byte_returning_writer(game, stream, self + 0xC8u);
    const u32 next = write_description_byte_returning_writer(game, stream, self + 0xC9u);
    write_description_byte_returning_writer(game, next, self + 0xCAu);
    write_description_byte_void(game, stream, self + 0xCBu);
    const u32 result = write_four_bytes_2(game, stream, address_of(count_slot));
    u32 count = count_slot;
    if (count == 0u) return result;

    u32 index = 0u;
    do {
        const Ptr<Object_088F1268> entries = word(game, word(game, self + 0xCCu));
        func_088F1268(game, entries + index * 0x54u, stream);
        ++index;
        count = count_slot;
    } while (index < count);
    if (count != 0u) {
        index = 0u;
        do {
            const Ptr<Object_088F0EF4> pairs = word(game, word(game, self + 0xCCu) + 8u);
            func_088F0F9C(game, pairs + index * 8u, stream);
            ++index;
            count = count_slot;
        } while (index < count);
    }
    if (count != 0u) {
        index = 0u;
        do {
            write_description_byte_void(game, stream, word(game, self + 0xD4u) + index);
            ++index;
        } while (index < count_slot);
    }
    return 0u;
}

// Constructor of the object at a0 (see construct_041).
GT_FUNCTION(0x088F0B90u, func_088F0B90, Word, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    return construct_041(game, self);
}

// Constructor of the object at a0, the same code as 0x088F0B90 (see construct_041).
GT_FUNCTION(0x088F0D34u, func_088F0D34, Void, (Game &game, Ptr<Object_088DB5CC_1> self)) {
    construct_041(game, self);
}

} // namespace gt::game
