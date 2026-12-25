// Structured rewrites of functions from 088EC56C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Constructor: clears the fields, builds the member at +0xBC, the 16-byte block at +0xCC with its two objects, the shared
// static at +0xD0 (built once) and the 1- and 2-byte buffers at +0xD4 / +0xDC (the second filled with 0xFFFF).
static void construct_041(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC3A50u);
    put(rt, self + 0x1Cu, 0u);
    for (u32 offset = 8u; offset <= 0x18u; offset += 4u) put(rt, self + offset, 0u);
    put(rt, self + 4u, 0u);
    put(rt, self + 0x20u, 0u);
    give(ctx, 0xFFFFFFFEu);  // what the empty count-down loop leaves
    call(rt, ctx, 0x088AFAF0u, {self + 0xBCu});
    put8(rt, self + 0xC8u, 8u);
    put(rt, self + 0xC4u, 0u);
    put8(rt, self + 0xCBu, 0u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, block, 0u);
    put(rt, block + 4u, 1u);
    const u32 first = call(rt, ctx, 0x08B6461Cu, {0x54u});
    call(rt, ctx, 0x088F1310u, {first});
    put(rt, block, first);
    put(rt, block + 0xCu, 1u);
    put(rt, block + 8u, 0u);
    const u32 second = call(rt, ctx, 0x08B6461Cu, {8u});
    call(rt, ctx, 0x088F0EF4u, {second});
    put(rt, block + 8u, second);

    constexpr u32 guard = 0x08D75FF8u;
    constexpr u32 shared = 0x08D76000u;
    put(rt, self + 0xCCu, block);
    const s32 built = s8_at(rt, guard);
    give(ctx, static_cast<u32>(built));
    if (built == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        put(rt, shared, 0x08CC3B00u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    put(rt, self + 0xD0u, shared);
    put(rt, self + 0xD8u, 1u);
    put(rt, self + 0xD4u, 0u);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {1u});
    put(rt, self + 0xD4u, bytes);
    put(rt, self + 0xDCu, 0u);
    put(rt, self + 0xE0u, 1u);
    const u32 halves = call(rt, ctx, 0x08B6461Cu, {2u});
    put(rt, self + 0xE8u, 0u);
    put8(rt, self + 0xC9u, 0u);
    put8(rt, self + 0xCAu, 0u);
    const u32 length = word(rt, self + 0xE0u);
    put(rt, self + 0xDCu, halves);
    put(rt, frame.at(0u), 0xFFFFFFFFu);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x08BB8760u, {halves, halves + length * 2u, frame.at(0u)});
    const u32 begin = word(rt, self + 0xDCu);
    put(rt, self + 0xE4u, begin);
    give(ctx, begin);
}

} // namespace

// When the object (a2) has a word at +0xB4, hands 0x088EDD5C a request built on the stack and, if the object's source
// (+0x538, virtual +0xA0) then answers non-zero, calls 0x088EE154(object, a0).
void func_088EC56C(Runtime &rt, AllegrexContext &ctx) {
    const u32 caller = argument(ctx, 0);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 source = word(rt, object + 0x538u);
    const u32 found = call_virtual(rt, ctx, source, 0x74u, {source});
    const u32 enabled = word(rt, object + 0xB4u);
    if (enabled == 0u) {
        give(ctx, enabled);
        return;
    }
    const u32 field_C0 = word(rt, object + 0xC0u);
    put(rt, frame.at(0u), 1u);
    put(rt, frame.at(4u), field_C0);
    put(rt, frame.at(8u), 0u);
    const u32 field_10 = word(rt, found + 0x10u);
    put(rt, frame.at(0x10u), 0xFFFFFFFFu);
    put(rt, frame.at(0xCu), field_10);
    put(rt, frame.at(0x14u), 0u);
    put8(rt, frame.at(0x18u), 0u);
    give(ctx, 0xFFFFFFFFu);
    call(rt, ctx, 0x088EDD5Cu, {object, found, frame.at(0u), found});
    const u32 current = word(rt, object + 0x538u);
    if (call_virtual(rt, ctx, current, 0xA0u, {current}) == 0u) return;
    call(rt, ctx, 0x088EE154u, {object, caller});
}

// Message handler (a0 = sender id, a1 = message 0..14, a2 = data, a3 = length, t0 = object): stores the records the
// messages carry, calls the object's callbacks (+0x4E0, +0x4F4). The object's own id only passes the messages in 0x3128.
void func_088ED758(Runtime &rt, AllegrexContext &ctx) {
    const u32 id = argument(ctx, 0);
    const u32 message = argument(ctx, 1);
    const u32 data = argument(ctx, 2);
    const u32 length = argument(ctx, 3);
    const u32 self = argument(ctx, 4);
    GuestFrame frame(ctx, 0x70u);
    const u32 owner = word(rt, self + 0x538u);
    const u32 owner_id = call_virtual(rt, ctx, owner, 0x90u, {owner});
    if (owner_id == id) {
        if (message >= 0xEu || ((1u << message) & 0x3128u) == 0u) {
            give(ctx, 0u);
            return;
        }
    } else if (message >= 0xFu) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 0x08C89F30u + message * 4u);  // the jump table slot, which message 4 returns
    const u32 section = self + 0x1C8u;
    switch (message) {
    case 0:
        call(rt, ctx, guest::memcpy, {word(rt, self + 0x120u), data, length});
        put(rt, self + 0x124u, length >> 1);
        break;
    case 1: {
        const u32 record = frame.at(0u);
        if ((data & 3u) != 0u) {
            for (u32 offset = 0u; offset < 0x50u; offset += 4u) put(rt, record + offset, unaligned_word(rt, data + offset));
        } else {
            copy_quads_041(rt, record, data, 0x50u);
        }
        call(rt, ctx, guest::heap_lock, {section});
        const u32 held = self + 0x178u;
        bool replace = true;
        if (s16_at(rt, held) != -1) {
            const u32 low = word(rt, record + 8u), held_low = word(rt, held + 8u);
            const u32 high = word(rt, record + 0xCu), held_high = word(rt, held + 0xCu);
            if (held_low == low && held_high == high) {
                replace = false;
            } else {
                const u32 flag = u8_at(rt, self + 0x52Au);
                const bool older = high < held_high || (high == held_high && low < held_low);
                replace = flag != (older ? 1u : 0u);
            }
        }
        if (replace) {
            copy_quads_041(rt, held, record, 0x50u);
            put8(rt, self + 0x529u, 1u);
            put8(rt, self + 0x528u, 0u);
        }
        call(rt, ctx, guest::heap_unlock, {section});
        break;
    }
    case 2: {
        const u32 entry = self + static_cast<u32>(s16_at(rt, data)) * 0x90u + 0x218u;
        copy_quads_041(rt, entry, data, 0x90u);
        put8(rt, entry + 0x89u, 1u);
        give(ctx, 1u);
        break;
    }
    case 3: {
        const u32 low = word(rt, data), high = word(rt, data + 4u);
        put8(rt, self + 0x527u, 1u);
        put(rt, self + 0x208u, low);
        put(rt, self + 0x20Cu, high);
        put8(rt, self + 0x52Cu, 0u);
        put(rt, self + 0x200u, static_cast<u32>(s16_at(rt, data + 8u)));
        if (s16_at(rt, data + 0xAu) != 0) {
            for (u32 i = 0u; i < 4u; ++i) put16(rt, self + 0x458u + i * 2u, u16_at(rt, data + 0xCu + i * 2u));
        } else {
            put16(rt, self + 0x458u, 0xFFFFu);
        }
        for (u32 i = 0u; i < 4u; ++i) put8(rt, self + 0x4ACu + i, u8_at(rt, data + 0x14u + i));
        put8(rt, self + 0x52Bu, 1u);
        give(ctx, 1u);
        break;
    }
    case 5: {
        u32 state = 3u;
        if ((word(rt, data) | word(rt, data + 4u)) == 0u) state = s8_at(rt, data + 0xAu) == 0 ? 2u : 1u;
        call(rt, ctx, guest::heap_lock, {section});
        if (state == 1u) {
            const u32 expected = word(rt, self + 0x548u);
            if (expected == 0xFFFFFFFFu || expected != word(rt, self + 0x54Cu)) state = 0u;
        }
        put8(rt, self + static_cast<u32>(s16_at(rt, data + 8u)) + 0x460u, state);
        const u32 row = self + static_cast<u32>(s16_at(rt, data + 8u)) * 8u;
        const u32 low = word(rt, data), high = word(rt, data + 4u);
        put(rt, row + 0x468u, low);
        put(rt, row + 0x46Cu, high);
        const u32 index = static_cast<u32>(s16_at(rt, data + 8u));
        put8(rt, self + index + 0x4A8u, u8_at(rt, data + 0xBu));
        call(rt, ctx, guest::heap_unlock, {section});
        break;
    }
    case 6: {
        call(rt, ctx, guest::heap_lock, {section});
        const u32 table = word(rt, self);
        put8(rt, self + id + 0x210u, 1u);
        call_pointer(rt, ctx, word(rt, table + 0x18u), {self, 0u, table});
        const u32 low = given(ctx), high = given_high(ctx);
        const u32 group = self + 0x4C0u;
        const u32 total = word(rt, group + 0x10u);
        put(rt, group + 0x18u, low);
        put(rt, group + 0x1Cu, high);
        put8(rt, group + id, total / 1020u + 1u);
        put(rt, self + 0x4C8u, 2u);
        call(rt, ctx, guest::heap_unlock, {section});
        break;
    }
    case 7: {
        const u32 offset = u8_at(rt, data + 2u) * 32u + 0x4C0u;
        const u32 transfer = self + offset;
        const u32 buffer = word(rt, transfer + 0xCu);
        if (buffer == 0u) {
            give(ctx, offset);
            break;
        }
        const u32 chunk = u8_at(rt, data + 1u);
        const u32 count = u8_at(rt, data);
        call(rt, ctx, guest::memcpy, {buffer + chunk * 1020u, data + 4u, count});
        const u32 added = u8_at(rt, data);
        const u32 received = word(rt, transfer + 4u) + added;
        const u32 expected = word(rt, transfer + 0x10u);
        put(rt, transfer + 4u, received);
        give(ctx, received);
        if (received < expected) break;
        // ll / sc: the state goes from 3 to 4.
        if (word(rt, transfer + 8u) != 3u) {
            give(ctx, 4u);
            break;
        }
        put(rt, transfer + 8u, 4u);
        give(ctx, 1u);
        break;
    }
    case 8: {
        call(rt, ctx, guest::heap_lock, {section});
        const u32 row = self + static_cast<u32>(s16_at(rt, data + 0xAu)) * 8u;
        const u32 low = word(rt, data), high = word(rt, data + 4u);
        put(rt, row + 0x488u, low);
        put(rt, row + 0x48Cu, high);
        const u32 index = static_cast<u32>(s16_at(rt, data + 0xAu));
        put8(rt, self + index + 0x4B0u, u8_at(rt, data + 0xCu));
        call(rt, ctx, guest::heap_unlock, {section});
        break;
    }
    case 9: {
        const u32 flag = u8_at(rt, data + 3u);
        const u32 callback = word(rt, self + 0x4E0u);
        give(ctx, flag);
        if (callback == 0u) break;
        const u32 payload = flag != 0u ? 0u : data + 4u;
        const u32 kind = u8_at(rt, data + 2u);
        const u32 user = word(rt, self + 0x4E4u);
        const u32 first = static_cast<u32>(s8_at(rt, data));
        const u32 second = static_cast<u32>(s8_at(rt, data + 1u));
        call(rt, ctx, callback, {first, second, payload, kind, user});
        break;
    }
    case 10: {
        const u32 callback = word(rt, self + 0x4E0u);
        give(ctx, callback);
        if (callback == 0u) break;
        const u32 first = static_cast<u32>(s8_at(rt, data));
        call(rt, ctx, callback, {first, 0xFFFFFFFFu, 0u, 0u, word(rt, self + 0x4E4u)});
        break;
    }
    case 11: {
        const u32 callback = word(rt, self + 0x4F4u);
        give(ctx, callback);
        if (callback == 0u) break;
        const u32 user = word(rt, self + 0x4F8u);
        call(rt, ctx, callback, {static_cast<u32>(s8_at(rt, data + 8u)), data, user});
        break;
    }
    case 12: {
        put8(rt, self + 0x527u, 1u);
        put8(rt, self + 0x52Cu, 1u);
        const u32 low = word(rt, data), high = word(rt, data + 4u);
        put(rt, self + 0x500u, low);
        put(rt, self + 0x504u, high);
        for (u32 i = 0u; i < 4u; ++i) put8(rt, self + 0x4ACu + i, u8_at(rt, data + 8u + i));
        put8(rt, self + 0x52Bu, 1u);
        give(ctx, 1u);
        break;
    }
    case 13: {
        const u32 request = frame.at(0u);
        put(rt, request, 0x21u);
        put(rt, request + 0x14u, data);
        put(rt, request + 0x18u, length);
        put(rt, request + 0x10u, id);
        put(rt, request + 4u, 0u);
        put(rt, request + 8u, 0u);
        put(rt, request + 0x1Cu, 0u);
        put(rt, request + 0xCu, id);
        give(ctx, 0x21u);
        call(rt, ctx, 0x08B09538u, {request});
        break;
    }
    case 14: {
        const s32 value = s16_at(rt, data);
        give(ctx, 0xFFFFFFFFu);
        if (value != -1) put(rt, self + 0x510u, static_cast<u32>(value));
        break;
    }
    default:
        break;
    }
}

// Under the lock at object +8, runs 0x088EEDD8 on each of the four 0x90-byte entries of the table at object +4.
void func_088EF0A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 section = object + 8u;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, guest::heap_lock, {section});
        for (u32 offset = 0u; offset != 0x240u; offset += 0x90u) {
            call(rt, ctx, 0x088EEDD8u, {word(rt, object + 4u) + offset});
        }
    }
    tail_call(ctx, guest::heap_unlock, {section});
}

// Reads a record from a stream into dest (a1), cleared to the size the object (a0) reports: header bytes, a count, then
// `count` 0x54-byte entries, `count` 8-byte entries and `count` single bytes.
void func_088F03E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 dest = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 count_slot = frame.at(0u);
    const u32 stream = frame.at(4u);
    const u32 size = call_virtual(rt, ctx, self, 0x40u, {self});
    call(rt, ctx, guest::memset, {dest, 0u, size});
    const u32 head = word(rt, word(rt, self + 0xCCu) + 4u);
    put(rt, stream, dest);
    put(rt, count_slot, head);
    call(rt, ctx, 0x08BB8ABCu, {stream, self + 0xC8u});
    const u32 next = call(rt, ctx, 0x08BB8ABCu, {stream, self + 0xC9u});
    call(rt, ctx, 0x08BB8ABCu, {next, self + 0xCAu});
    call(rt, ctx, 0x08BB8B14u, {stream, self + 0xCBu});
    call(rt, ctx, 0x08BB8AE8u, {stream, count_slot});
    u32 count = word(rt, count_slot);
    if (count == 0u) return;

    u32 index = 0u;
    do {
        const u32 entries = word(rt, word(rt, self + 0xCCu));
        call(rt, ctx, 0x088F1268u, {entries + index * 0x54u, stream});
        ++index;
        count = word(rt, count_slot);
    } while (index < count);
    if (count != 0u) {
        index = 0u;
        do {
            const u32 pairs = word(rt, word(rt, self + 0xCCu) + 8u);
            call(rt, ctx, 0x088F0F9Cu, {pairs + index * 8u, stream});
            ++index;
            count = word(rt, count_slot);
        } while (index < count);
    }
    if (count != 0u) {
        index = 0u;
        do {
            call(rt, ctx, 0x08BB8B14u, {stream, word(rt, self + 0xD4u) + index});
            ++index;
        } while (index < word(rt, count_slot));
    }
    give(ctx, 0u);
}

// Constructor of the object at a0 (see construct_041).
void func_088F0B90(Runtime &rt, AllegrexContext &ctx) {
    construct_041(rt, ctx);
}

// Constructor of the object at a0, the same code as 0x088F0B90 (see construct_041).
void func_088F0D34(Runtime &rt, AllegrexContext &ctx) {
    construct_041(rt, ctx);
}

} // namespace st_088EC56C
} // namespace gt::game

GT_DECOMP(0x088EC56Cu, gt::game::st_088EC56C::func_088EC56C, gt::ReturnKind::Word);
GT_DECOMP(0x088ED758u, gt::game::st_088EC56C::func_088ED758, gt::ReturnKind::Word);
GT_DECOMP(0x088EF0A8u, gt::game::st_088EC56C::func_088EF0A8, gt::ReturnKind::Word);
GT_DECOMP(0x088F03E4u, gt::game::st_088EC56C::func_088F03E4, gt::ReturnKind::Word);
GT_DECOMP(0x088F0B90u, gt::game::st_088EC56C::func_088F0B90, gt::ReturnKind::Word);
GT_DECOMP(0x088F0D34u, gt::game::st_088EC56C::func_088F0D34, gt::ReturnKind::Word);
