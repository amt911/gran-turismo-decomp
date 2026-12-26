// Structured rewrites of functions from 088CD62C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088CD62C {

using namespace gt::game::structured;

namespace {

// Stores the result of a flag getter into the bit field [position, position + size) of the word at +0x34.
static void set_setting_bits_037(Runtime &rt, u32 settings, u32 value, unsigned position, unsigned size) {
    put(rt, settings + 0x34u, with_bit_field(word(rt, settings + 0x34u), value, position, size));
}

} // namespace

} // namespace st_088CD62C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088CD62C;

// Refreshes an object (argument 0) whose +0x2C is not negative: handles the pending flag at +0x635, latches three values
// into +0xB50..+0xB58 under the lock and runs 0x088CB9B0 for the indices 0..0x23.
GT_FUNCTION(0x088CD62Cu, func_088CD62C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const s32 state = s32_at(game, object + 0x2Cu);
    if (state < 0) return;
    const u32 pending = u8_at(game, object + 0x635u);
    if (pending != 0u) {
        gt_libc_page_heap_heap_lock(game, object);
        func_088CD5DC(game, object);
        put8(game, object + 0x635u, 0u);
        gt_libc_page_heap_heap_unlock(game, object);
    }
    gt_libc_page_heap_heap_lock(game, object);
    const float first = float_at(game, object + 0x610u);
    const u32 latched = word(game, object + 0x5DCu);
    put_float(game, object + 0xB54u, first);
    const float second = float_at(game, object + 0x614u);
    put(game, object + 0xB50u, latched);
    put_float(game, object + 0xB58u, second);
    gt_libc_page_heap_heap_unlock(game, object);
    for (u32 index = 0u; index != 0x24u; ++index) {
        func_088CB9B0(game, object, index);
    }
}

// Updates the current entry (+0x70 / +0x74) of a record (argument 0) from a source (argument 1) and its race data
// (argument 2), then copies the words at +0xC0 into +0x80 for indices 0..limit (argument 4).
GT_FUNCTION(0x088D10E4u, func_088D10E4, Void, (Game &game, u32 record, u32 source, u32 race, u32 key, s32 limit)) {
    Frame frame(game, 0x20u);
    const u32 position = func_088D201C(game, source);
    if (RaceParameter_race_type(game, race + 4u) == 1u && s32_at(game, record + 0x14u) <= 0) {
        put(game, record + 0x70u, position);
    }
    const u32 entry = func_088D0974(game, record, position, word(game, record + 0x70u));
    put(game, record + 0x74u, entry);
    const s32 interval = signed_of(func_088D6218(game, race + 4u, 0u));
    const u32 mode = u8_at(game, record + 0x24u);
    if (mode != 1u) {
        return;
    }
    const s32 field_10 = s32_at(game, record + 0x10u);
    if (field_10 <= 0 || !(static_cast<float>(interval) < 0.0f)) return;
    const u32 next = func_088D0C80(game, record, source, float_at(game, record + 0x28u));
    if (u8_at(game, source) != 0u) {
        const u32 found = func_088D0974(game, record, next, word(game, record + 0x70u));
        const u32 previous_total = word(game, record + 0x194u);
        put(game, record + 0x78u, found);
        put(game, record + 0x194u, found + previous_total);
    }
    if (u8_at(game, record + 0x34u) == mode && word(game, record + 0x2Cu) == 0u) {
        func_088D0934(game, record, static_cast<u32>(limit), next);
        put(game, record + 0x140u, func_088D201C(game, source));
    }
    put(game, record + 0x70u, next);
    if (func_088D1F88(game, source, key) == 0u) return;
    if (func_088DD0E4(game, race, key) != 0u) return;
    const u32 count = word(game, record + 0x78u);
    if (!(count < word(game, record + 0x7Cu))) {
        return;
    }
    const u32 blocked = u8_at(game, record + 0x198u);
    if (blocked != 0u) return;
    put(game, record + 0x7Cu, count);
    if (limit < 0) return;
    s32 index = 0;
    do {
        const u32 value = word(game, record + 0xC0u + index * 4u);
        put(game, record + 0x80u + index * 4u, value);
        ++index;
    } while (!(limit < index));
}

// For the object 0x088DA588 finds (owner argument 0, argument 1), applies the 24-byte table entry of kind argument 2:
// runs its virtual slots for modes 0 and 2, raises the owner's byte flag when the entry asks, and clears object+0x10.
GT_FUNCTION(0x088D2E78u, func_088D2E78, Void, (Game &game, u32 self, u32 a1, u32 kind)) {
    Frame frame(game, 0x20u);
    const u32 object = func_088DA588(game, word(game, self), a1);
    const u32 race = word(game, self) + 4u;
    const u32 entry = 0x08CDD244u + kind * 24u;
    if (object == 0u) return;
    const u32 mode = word(game, entry + 8u);
    if (mode == 0u || mode == 2u) {
        call_virtual(game, object, 0x10u, {object, 0u});
        if (RaceParameter_race_type(game, race) != 3u) {
            call_virtual(game, object, 0x1Cu, {object, 0u});
        }
    }
    if (word(game, entry + 0x10u) == 0u) {
        const u32 owner = word(game, self);
        put8(game, word(game, owner + 0x618u), 1u);
    }
    put(game, object + 0x10u, 0u);
}

// Constructor-like setup of argument 0 (owner pointer argument 1, flag argument 2, argument 3): sets the byte at +0x20 and,
// when it is set, moves the float at +4 on by 3 and calls 0x088D2D10 with a stack record. Returns the object.
GT_FUNCTION(0x088D3424u, func_088D3424, Void, (Game &game, u32 self, u32 owner, u32 flag, u32 value)) {
    Frame frame(game, 0x60u);
    func_088D2F9C(game, self);
    const u32 head = word(game, owner);
    const u32 manager = word(game, head + 0x14u);
    const u32 listener = word(game, head + 0x61Cu);
    if (flag != 0u) {
        put8(game, self + 0x20u, func_088FE470(game, manager, value, self, self + 0xCu));
    } else {
        const s32 first = signed_of(func_088FE388(game, manager));
        const s32 limit = signed_of(func_088DA160(game, word(game, owner)));
        if (!(first < limit)) {
            put8(game, self + 0x20u, func_088FE3C0(game, manager, value, self, self + 0xCu));
        }
    }
    if (u8_at(game, self + 0x20u) != 0u) {
        const float moved = float_at(game, self + 4u) + 3.0f;
        put(game, frame.at(0x34u), 0xFFFFFFFFu);
        put(game, frame.at(0x30u), 0u);
        put_float(game, self + 4u, moved);
        func_088D2D10(game, listener, frame.at(0u), self);
    }
}

// Sets up argument 0 from the record in argument 1: when 0x088DA4B0 finds its item, stores the item's float at +0x18, its
// value at +0x1C and the byte 1 at +0x20. Returns the object.
GT_FUNCTION(0x088D3D10u, func_088D3D10, Void, (Game &game, u32 object, u32 record)) {
    Frame frame(game, 0x10u);
    func_088D2F9C(game, object);
    const u32 item = func_088DA4B0(game, word(game, record));
    if (item != 0u) {
        const float value = func_088FDD68(game, item);
        put_float(game, object + 0x18u, value);
        const u32 head = word(game, record);
        func_088D390C(game, word(game, head + 0x61Cu), object, object + 0xCu, 6u, value, 0.0f);
        const u32 result = func_088FD9D0(game, item);
        put8(game, object + 0x20u, 1u);
        put(game, object + 0x1Cu, result);
    }
}

// Stores the 64-bit value (arguments 2 and 3) byte-swapped into the block of argument 0. With the flag (argument 4) it only
// stores; otherwise, when the value changes, it also updates the halfword at +0x1A (course max entry, or 8 for -1).
GT_FUNCTION(0x088D5ED0u, func_088D5ED0, Void, (Game &game, u32 object, u32, u32 low, u32 high, u32 a4)) {
    const u32 flag = a4 & 0xFFu;
    Frame frame(game, 0x10u);
    if (flag != 0u) {
        const u32 block = word(game, object);
        put(game, block + 0x2Cu, __builtin_bswap32(low));
        put(game, block + 0x28u, __builtin_bswap32(high));
        return;
    }
    const u32 block = word(game, object);
    const u32 old_high = __builtin_bswap32(word(game, block + 0x28u));
    const u32 old_low = __builtin_bswap32(word(game, block + 0x2Cu));
    if (old_low == low && old_high == high) {
        return;
    }
    put(game, block + 0x28u, __builtin_bswap32(high));
    put(game, block + 0x2Cu, __builtin_bswap32(low));
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 current = word(game, object);
        put16(game, current + 0x1Au, 0x0800u);
        return;
    }
    const u64 course = func_088D5E80(game, object);
    const u32 current = word(game, object);
    const u32 entries = SpecDB_get_course_max_entry(game, static_cast<u32>(course), static_cast<u32>(course >> 32)) &
                        0xFFu;
    const u32 swapped = entries << 8;
    put16(game, current + 0x1Au, swapped);
}

// When the object of argument 0 (from 0x088D9B9C) is idle (+0x1C is 0) and in state 5, moves it to state 3 under the lock
// at +0xC8. Returns 1 when it did, else 0.
GT_FUNCTION(0x088D75E0u, func_088D75E0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 object = func_088D9B9C(game, self, a1);
    if (word(game, object + 0x1Cu) == 0u && func_088E85C4(game, object) == 5u) {
        gt_libc_page_heap_heap_lock(game, self + 0xC8u);
        func_088E8A44(game, object, 3u);
        gt_libc_page_heap_heap_unlock(game, self + 0xC8u);
        return 1u;
    }
    return 0u;
}

// Sets the deadline of argument 0 to now plus the time in argument 1 (negative: the course's time_to_start), and restarts
// it. Returns 0 when blocked or not ready, 1 otherwise.
GT_FUNCTION(0x088D7794u, func_088D7794, Word, (Game &game, u32 self, s32 delay)) {
    Frame frame(game, 0x20u);
    if (delay < 0) delay = signed_of(RaceParameter_time_to_start(game, self + 4u));
    if (func_088DAA84(game, self) != 0u) {
        return 0u;
    }
    if (func_088DAAC4(game, self) != 0u) {
        return 1u;
    }
    const u32 network = word(game, self + 0x640u);
    if (network != 0u && func_088E5300(game, network) == 0u) {
        return 0u;
    }
    const u32 manager = word(game, self + 0x620u);
    const u32 race = self + 4u;
    const u32 type = RaceParameter_start_type(game, race);
    const u32 known = func_088D2A74(game, manager, type);
    const u32 online = word(game, self + 0x640u);
    if (known != 0u) delay = 0;
    if (online != 0u && !(u16_at(game, word(game, self + 0x130u) + 0xAu) < 2u)) {
        delay = signed_of(static_cast<u32>(delay) + 60000u);
    } else if (RaceParameter_start_type(game, race) != 2u) {
        func_088DC7C0(game, self, 1u);
    }
    const u32 timer = word(game, self + 0x130u);
    const u64 now = func_088D9C70(game, self);
    const u64 deadline = now + static_cast<u64>(static_cast<s64>(delay));
    put(game, timer + 0x38u, static_cast<u32>(deadline));
    put(game, timer + 0x3Cu, static_cast<u32>(deadline >> 32));
    const u32 current = word(game, self + 0x130u);
    put(game, current + 0x40u, 0u);
    put(game, current + 0x44u, 0u);
    put8(game, self + 0x1Du, 0u);
    func_088D776C(game, self, 0u);
    return 1u;
}

// Attaches the device in argument 1 to argument 0 (+0x148): registers two callbacks on it, starts it (slot 0x84) and, when
// +0x154 is set, ends in its virtual slot 0x88 with the value 0x088F4AA0 gives for it.
GT_FUNCTION(0x088DAEB0u, func_088DAEB0, Void, (Game &game, u32 self, u32 device)) {
    u32 method = 0u, target = 0u, value = 0u;
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x148u, device);
        if (device == 0u) return;
        call_virtual(game, device, 0x1Cu, {device, 0x088E97B0u, self});
        const u32 second = word(game, self + 0x148u);
        call_virtual(game, second, 0x20u, {second, 0x088E9804u, self});
        const u32 third = word(game, self + 0x148u);
        call_virtual(game, third, 0x84u, {third});
        const u32 pending = word(game, self + 0x154u);
        if (pending == 0u) return;
        target = word(game, self + 0x148u);
        method = word(game, word(game, target) + 0x88u);
        value = func_088F4AA0(game, pending);
    }
    call_address(game, method, {target, value});
}

} // namespace gt::game
