// Structured rewrites of functions from 088EC56C on, in address order (each was a register-style body before; same address, same behaviour).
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
static void copy_quads_041(Runtime &rt, u32 destination, u32 source, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 16u) {
        const u32 first = word(rt, source + offset), second = word(rt, source + offset + 4u);
        const u32 third = word(rt, source + offset + 8u), fourth = word(rt, source + offset + 12u);
        put(rt, destination + offset, first);
        put(rt, destination + offset + 4u, second);
        put(rt, destination + offset + 8u, third);
        put(rt, destination + offset + 12u, fourth);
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
    Frame frame(game, 0x30u);
    put(game, self, 0x08CC3A50u);
    put(game, self + 0x1Cu, 0u);
    for (u32 offset = 8u; offset <= 0x18u; offset += 4u) put(game, self + offset, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 0x20u, 0u);
      // what the empty count-down loop leaves
    func_088AFAF0(game, self + 0xBCu);
    put8(game, self + 0xC8u, 8u);
    put(game, self + 0xC4u, 0u);
    put8(game, self + 0xCBu, 0u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, block, 0u);
    put(game, block + 4u, 1u);
    const u32 first = static_cast<u32>(func_08B6461C(game, 0x54u));
    func_088F1310(game, first);
    put(game, block, first);
    put(game, block + 0xCu, 1u);
    put(game, block + 8u, 0u);
    const u32 second = static_cast<u32>(func_08B6461C(game, 8u));
    func_088F0EF4(game, second);
    put(game, block + 8u, second);

    constexpr u32 guard = 0x08D75FF8u;
    constexpr u32 shared = 0x08D76000u;
    put(game, self + 0xCCu, block);
    const s32 built = s8_at(game, guard);
    if (built == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, shared, 0x08CC3B00u);
        func_08B64494(game, guard);
    }
    put(game, self + 0xD0u, shared);
    put(game, self + 0xD8u, 1u);
    put(game, self + 0xD4u, 0u);
    const u32 bytes = static_cast<u32>(func_08B6461C(game, 1u));
    put(game, self + 0xD4u, bytes);
    put(game, self + 0xDCu, 0u);
    put(game, self + 0xE0u, 1u);
    const u32 halves = static_cast<u32>(func_08B6461C(game, 2u));
    put(game, self + 0xE8u, 0u);
    put8(game, self + 0xC9u, 0u);
    put8(game, self + 0xCAu, 0u);
    const u32 length = word(game, self + 0xE0u);
    put(game, self + 0xDCu, halves);
    put(game, frame.at(0u), 0xFFFFFFFFu);
    func_08BB8760(game, halves, halves + length * 2u, frame.at(0u));
    const u32 begin = word(game, self + 0xDCu);
    put(game, self + 0xE4u, begin);
    return begin;
}

// When the object (a2) has a word at +0xB4, hands 0x088EDD5C a request built on the stack and, if the object's source
// (+0x538, virtual +0xA0) then answers non-zero, calls 0x088EE154(object, a0).
GT_FUNCTION(0x088EC56Cu, func_088EC56C, Word, (Game &game, u32 caller, u32 a1, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 source = word(game, object + 0x538u);
    const u32 found = call_virtual(game, source, 0x74u, {source, a1}).v0;
    const u32 enabled = word(game, object + 0xB4u);
    if (enabled == 0u) {
        return enabled;
    }
    const u32 field_C0 = word(game, object + 0xC0u);
    put(game, frame.at(0u), 1u);
    put(game, frame.at(4u), field_C0);
    put(game, frame.at(8u), 0u);
    const u32 field_10 = word(game, found + 0x10u);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), field_10);
    put(game, frame.at(0x14u), 0u);
    put8(game, frame.at(0x18u), 0u);
    func_088EDD5C(game, object, found, frame.at(0u));
    const u32 current = word(game, object + 0x538u);
    if ((result = call_virtual(game, current, 0xA0u, {current}).v0) == 0u) return result;
    return func_088EE154(game, object, caller);
}

// Message handler (a0 = sender id, a1 = message 0..14, a2 = data, a3 = length, t0 = object): stores the records the
// messages carry, calls the object's callbacks (+0x4E0, +0x4F4). The object's own id only passes the messages in 0x3128.
GT_FUNCTION(0x088ED758u, func_088ED758, Word, (Game &game, u32 id, u32 message, u32 data, u32 length, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x70u);
    const u32 owner = word(game, self + 0x538u);
    const u32 owner_id = call_virtual(game, owner, 0x90u, {owner}).v0;
    if (owner_id == id) {
        if (message >= 0xEu || ((1u << message) & 0x3128u) == 0u) {
            return 0u;
        }
    } else if (message >= 0xFu) {
        return 0u;
    }
    result = 0x08C89F30u + message * 4u;  // the jump table slot, which message 4 returns
    const u32 section = self + 0x1C8u;
    switch (message) {
    case 0:
        result = gt_libc_memcpy(game, word(game, self + 0x120u), data, length);
        put(game, self + 0x124u, length >> 1);
        break;
    case 1: {
        const u32 record = frame.at(0u);
        if ((data & 3u) != 0u) {
            for (u32 offset = 0u; offset < 0x50u; offset += 4u) put(game, record + offset, unaligned_word(game, data + offset));
        } else {
            copy_quads_041(game, record, data, 0x50u);
        }
        gt_libc_page_heap_heap_lock(game, section);
        const u32 held = self + 0x178u;
        bool replace = true;
        if (s16_at(game, held) != -1) {
            const u32 low = word(game, record + 8u), held_low = word(game, held + 8u);
            const u32 high = word(game, record + 0xCu), held_high = word(game, held + 0xCu);
            if (held_low == low && held_high == high) {
                replace = false;
            } else {
                const u32 flag = u8_at(game, self + 0x52Au);
                const bool older = high < held_high || (high == held_high && low < held_low);
                replace = flag != (older ? 1u : 0u);
            }
        }
        if (replace) {
            copy_quads_041(game, held, record, 0x50u);
            put8(game, self + 0x529u, 1u);
            put8(game, self + 0x528u, 0u);
        }
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
        break;
    }
    case 2: {
        const u32 entry = self + static_cast<u32>(s16_at(game, data)) * 0x90u + 0x218u;
        copy_quads_041(game, entry, data, 0x90u);
        put8(game, entry + 0x89u, 1u);
        result = 1u;
        break;
    }
    case 3: {
        const u32 low = word(game, data), high = word(game, data + 4u);
        put8(game, self + 0x527u, 1u);
        put(game, self + 0x208u, low);
        put(game, self + 0x20Cu, high);
        put8(game, self + 0x52Cu, 0u);
        put(game, self + 0x200u, static_cast<u32>(s16_at(game, data + 8u)));
        if (s16_at(game, data + 0xAu) != 0) {
            for (u32 i = 0u; i < 4u; ++i) put16(game, self + 0x458u + i * 2u, u16_at(game, data + 0xCu + i * 2u));
        } else {
            put16(game, self + 0x458u, 0xFFFFu);
        }
        for (u32 i = 0u; i < 4u; ++i) put8(game, self + 0x4ACu + i, u8_at(game, data + 0x14u + i));
        put8(game, self + 0x52Bu, 1u);
        result = 1u;
        break;
    }
    case 5: {
        u32 state = 3u;
        if ((word(game, data) | word(game, data + 4u)) == 0u) state = s8_at(game, data + 0xAu) == 0 ? 2u : 1u;
        gt_libc_page_heap_heap_lock(game, section);
        if (state == 1u) {
            const u32 expected = word(game, self + 0x548u);
            if (expected == 0xFFFFFFFFu || expected != word(game, self + 0x54Cu)) state = 0u;
        }
        put8(game, self + static_cast<u32>(s16_at(game, data + 8u)) + 0x460u, state);
        const u32 row = self + static_cast<u32>(s16_at(game, data + 8u)) * 8u;
        const u32 low = word(game, data), high = word(game, data + 4u);
        put(game, row + 0x468u, low);
        put(game, row + 0x46Cu, high);
        const u32 index = static_cast<u32>(s16_at(game, data + 8u));
        put8(game, self + index + 0x4A8u, u8_at(game, data + 0xBu));
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
        break;
    }
    case 6: {
        gt_libc_page_heap_heap_lock(game, section);
        const u32 table = word(game, self);
        put8(game, self + id + 0x210u, 1u);
        const GuestResult both = call_pointer(game, word(game, table + 0x18u), {self, 0u, table});
        const u32 low = both.v0, high = both.v1;
        const u32 group = self + 0x4C0u;
        const u32 total = word(game, group + 0x10u);
        put(game, group + 0x18u, low);
        put(game, group + 0x1Cu, high);
        put8(game, group + id, total / 1020u + 1u);
        put(game, self + 0x4C8u, 2u);
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
        break;
    }
    case 7: {
        const u32 offset = u8_at(game, data + 2u) * 32u + 0x4C0u;
        const u32 transfer = self + offset;
        const u32 buffer = word(game, transfer + 0xCu);
        if (buffer == 0u) {
            result = offset;
            break;
        }
        const u32 chunk = u8_at(game, data + 1u);
        const u32 count = u8_at(game, data);
        gt_libc_memcpy(game, buffer + chunk * 1020u, data + 4u, count);
        const u32 added = u8_at(game, data);
        const u32 received = word(game, transfer + 4u) + added;
        const u32 expected = word(game, transfer + 0x10u);
        put(game, transfer + 4u, received);
        result = received;
        if (received < expected) break;
        // ll / sc: the state goes from 3 to 4.
        if (word(game, transfer + 8u) != 3u) {
            result = 4u;
            break;
        }
        put(game, transfer + 8u, 4u);
        result = 1u;
        break;
    }
    case 8: {
        gt_libc_page_heap_heap_lock(game, section);
        const u32 row = self + static_cast<u32>(s16_at(game, data + 0xAu)) * 8u;
        const u32 low = word(game, data), high = word(game, data + 4u);
        put(game, row + 0x488u, low);
        put(game, row + 0x48Cu, high);
        const u32 index = static_cast<u32>(s16_at(game, data + 0xAu));
        put8(game, self + index + 0x4B0u, u8_at(game, data + 0xCu));
        result = static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
        break;
    }
    case 9: {
        const u32 flag = u8_at(game, data + 3u);
        const u32 callback = word(game, self + 0x4E0u);
        result = flag;
        if (callback == 0u) break;
        const u32 payload = flag != 0u ? 0u : data + 4u;
        const u32 kind = u8_at(game, data + 2u);
        const u32 user = word(game, self + 0x4E4u);
        const u32 first = static_cast<u32>(s8_at(game, data));
        const u32 second = static_cast<u32>(s8_at(game, data + 1u));
        result = call_address(game, callback, {first, second, payload, kind, user}).v0;
        break;
    }
    case 10: {
        const u32 callback = word(game, self + 0x4E0u);
        result = callback;
        if (callback == 0u) break;
        const u32 first = static_cast<u32>(s8_at(game, data));
        result = call_address(game, callback, {first, 0xFFFFFFFFu, 0u, 0u, word(game, self + 0x4E4u)}).v0;
        break;
    }
    case 11: {
        const u32 callback = word(game, self + 0x4F4u);
        result = callback;
        if (callback == 0u) break;
        const u32 user = word(game, self + 0x4F8u);
        result = call_address(game, callback, {static_cast<u32>(s8_at(game, data + 8u)), data, user}).v0;
        break;
    }
    case 12: {
        put8(game, self + 0x527u, 1u);
        put8(game, self + 0x52Cu, 1u);
        const u32 low = word(game, data), high = word(game, data + 4u);
        put(game, self + 0x500u, low);
        put(game, self + 0x504u, high);
        for (u32 i = 0u; i < 4u; ++i) put8(game, self + 0x4ACu + i, u8_at(game, data + 8u + i));
        put8(game, self + 0x52Bu, 1u);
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
        result = func_08B09538(game, request);
        break;
    }
    case 14: {
        const s32 value = s16_at(game, data);
        result = 0xFFFFFFFFu;
        if (value != -1) put(game, self + 0x510u, static_cast<u32>(value));
        break;
    }
    default:
        break;
    }
    return result;
}

// Under the lock at object +8, runs 0x088EEDD8 on each of the four 0x90-byte entries of the table at object +4.
GT_FUNCTION(0x088EF0A8u, func_088EF0A8, Word, (Game &game, u32 object)) {
    const u32 section = object + 8u;
    {
        Frame frame(game, 0x20u);
        gt_libc_page_heap_heap_lock(game, section);
        for (u32 offset = 0u; offset != 0x240u; offset += 0x90u) {
            func_088EEDD8(game, word(game, object + 4u) + offset);
        }
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, section));
}

// Reads a record from a stream into dest (a1), cleared to the size the object (a0) reports: header bytes, a count, then
// `count` 0x54-byte entries, `count` 8-byte entries and `count` single bytes.
GT_FUNCTION(0x088F03E4u, func_088F03E4, Word, (Game &game, u32 self, u32 dest)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 count_slot = frame.at(0u);
    const u32 stream = frame.at(4u);
    const u32 size = call_virtual(game, self, 0x40u, {self}).v0;
    gt_libc_memset(game, dest, 0u, size);
    const u32 head = word(game, word(game, self + 0xCCu) + 4u);
    put(game, stream, dest);
    put(game, count_slot, head);
    func_08BB8ABC(game, stream, self + 0xC8u);
    const u32 next = func_08BB8ABC(game, stream, self + 0xC9u);
    func_08BB8ABC(game, next, self + 0xCAu);
    func_08BB8B14(game, stream, self + 0xCBu);
    result = func_08BB8AE8(game, stream, count_slot);
    u32 count = word(game, count_slot);
    if (count == 0u) return result;

    u32 index = 0u;
    do {
        const u32 entries = word(game, word(game, self + 0xCCu));
        func_088F1268(game, entries + index * 0x54u, stream);
        ++index;
        count = word(game, count_slot);
    } while (index < count);
    if (count != 0u) {
        index = 0u;
        do {
            const u32 pairs = word(game, word(game, self + 0xCCu) + 8u);
            func_088F0F9C(game, pairs + index * 8u, stream);
            ++index;
            count = word(game, count_slot);
        } while (index < count);
    }
    if (count != 0u) {
        index = 0u;
        do {
            func_08BB8B14(game, stream, word(game, self + 0xD4u) + index);
            ++index;
        } while (index < word(game, count_slot));
    }
    return 0u;
}

// Constructor of the object at a0 (see construct_041).
GT_FUNCTION(0x088F0B90u, func_088F0B90, Word, (Game &game, u32 self)) {
    return construct_041(game, self);
}

// Constructor of the object at a0, the same code as 0x088F0B90 (see construct_041).
GT_FUNCTION(0x088F0D34u, func_088F0D34, Void, (Game &game, u32 self)) {
    construct_041(game, self);
}

} // namespace gt::game
