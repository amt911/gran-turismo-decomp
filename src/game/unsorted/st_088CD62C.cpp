// Structured rewrites of functions from 088CD62C on, in address order (each was a register-style body before; same address, same behaviour).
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

// Refreshes an object (argument 0) whose +0x2C is not negative: handles the pending flag at +0x635, latches three values
// into +0xB50..+0xB58 under the lock and runs 0x088CB9B0 for the indices 0..0x23.
void func_088CD62C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const s32 state = s32_at(rt, object + 0x2Cu);
    give(ctx, static_cast<u32>(state));
    if (state < 0) return;
    const u32 pending = u8_at(rt, object + 0x635u);
    give(ctx, pending);
    if (pending != 0u) {
        call(rt, ctx, guest::heap_lock, {object});
        call(rt, ctx, 0x088CD5DCu, {object});
        put8(rt, object + 0x635u, 0u);
        call(rt, ctx, guest::heap_unlock, {object});
    }
    call(rt, ctx, guest::heap_lock, {object});
    const float first = float_at(rt, object + 0x610u);
    const u32 latched = word(rt, object + 0x5DCu);
    put_float(rt, object + 0xB54u, first);
    const float second = float_at(rt, object + 0x614u);
    put(rt, object + 0xB50u, latched);
    put_float(rt, object + 0xB58u, second);
    give(ctx, latched);
    call(rt, ctx, guest::heap_unlock, {object});
    for (u32 index = 0u; index != 0x24u; ++index) {
        call(rt, ctx, 0x088CB9B0u, {object, index});
    }
}

// Records float argument 0 as a whole percentage at +0xBC, adds a step chosen by that level to the counter at +0xC0 (while
// below 30000) and accumulates at +0xC4 a term from 0x08B499B8(float argument 1), scaled by float argument 2.
void func_088CF5F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float phase = float_argument(ctx, 1);
    const float scale = float_argument(ctx, 2);
    const s32 level = gt::trunc_word(float_argument(ctx, 0) * 100.0f);
    GuestFrame frame(ctx, 0x20u);
    const u32 counter = word(rt, object + 0xC0u);
    const bool below_limit = signed_of(counter) < 0x7530;
    put(rt, object + 0xBCu, static_cast<u32>(level));
    if (!below_limit) {
        give(ctx, 0u);
    } else if (level >= static_cast<s32>(u8_at(rt, object + 0x48u))) {
        const u32 next = counter + u8_at(rt, object + 0x49u);
        put(rt, object + 0xC0u, next);
        give(ctx, next);
    } else if (level >= static_cast<s32>(u8_at(rt, object + 0x46u))) {
        const u32 next = counter + u8_at(rt, object + 0x47u);
        put(rt, object + 0xC0u, next);
        give(ctx, next);
    } else if (level < static_cast<s32>(u8_at(rt, object + 0x44u))) {
        put(rt, object + 0xC0u, counter + 0xAu);
        give(ctx, 1u);
    } else {
        const u32 next = counter + u8_at(rt, object + 0x45u);
        put(rt, object + 0xC0u, next);
        give(ctx, next);
    }
    const float total = float_at(rt, object + 0xC4u);
    const float wave = call_float(rt, ctx, 0x08B499B8u, {counter}, {phase});
    put_float(rt, object + 0xC4u, total + psp_mul(wave, scale) * float_of(0x3C88AB7Cu));
}

// Updates the current entry (+0x70 / +0x74) of a record (argument 0) from a source (argument 1) and its race data
// (argument 2), then copies the words at +0xC0 into +0x80 for indices 0..limit (argument 4).
void func_088D10E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 race = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const s32 limit = signed_of(argument(ctx, 4));
    GuestFrame frame(ctx, 0x20u);
    const u32 position = call(rt, ctx, 0x088D201Cu, {source});
    if (call(rt, ctx, guest::race_type, {race + 4u}) == 1u && s32_at(rt, record + 0x14u) <= 0) {
        put(rt, record + 0x70u, position);
    }
    const u32 entry = call(rt, ctx, 0x088D0974u, {record, position, word(rt, record + 0x70u)});
    put(rt, record + 0x74u, entry);
    const s32 interval = signed_of(call(rt, ctx, 0x088D6218u, {race + 4u, 0u}));
    const u32 mode = u8_at(rt, record + 0x24u);
    if (mode != 1u) {
        give(ctx, 1u);
        return;
    }
    const s32 field_10 = s32_at(rt, record + 0x10u);
    give(ctx, static_cast<u32>(field_10));
    if (field_10 <= 0 || !(static_cast<float>(interval) < 0.0f)) return;
    const u32 next = call(rt, ctx, 0x088D0C80u, {record, source}, {float_at(rt, record + 0x28u)});
    if (u8_at(rt, source) != 0u) {
        const u32 found = call(rt, ctx, 0x088D0974u, {record, next, word(rt, record + 0x70u)});
        const u32 previous_total = word(rt, record + 0x194u);
        put(rt, record + 0x78u, found);
        put(rt, record + 0x194u, found + previous_total);
    }
    if (u8_at(rt, record + 0x34u) == mode && word(rt, record + 0x2Cu) == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x088D0934u, {record, static_cast<u32>(limit), next});
        put(rt, record + 0x140u, call(rt, ctx, 0x088D201Cu, {source}));
    }
    put(rt, record + 0x70u, next);
    if (call(rt, ctx, 0x088D1F88u, {source, key}) == 0u) return;
    if (call(rt, ctx, 0x088DD0E4u, {race, key}) != 0u) return;
    const u32 count = word(rt, record + 0x78u);
    if (!(count < word(rt, record + 0x7Cu))) {
        give(ctx, 0u);
        return;
    }
    const u32 blocked = u8_at(rt, record + 0x198u);
    give(ctx, blocked);
    if (blocked != 0u) return;
    put(rt, record + 0x7Cu, count);
    if (limit < 0) return;
    s32 index = 0;
    do {
        const u32 value = word(rt, record + 0xC0u + index * 4u);
        put(rt, record + 0x80u + index * 4u, value);
        give(ctx, value);
        ++index;
    } while (!(limit < index));
}

// For the object 0x088DA588 finds (owner argument 0, argument 1), applies the 24-byte table entry of kind argument 2:
// runs its virtual slots for modes 0 and 2, raises the owner's byte flag when the entry asks, and clears object+0x10.
void func_088D2E78(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self), argument(ctx, 1)});
    const u32 race = word(rt, self) + 4u;
    const u32 entry = 0x08CDD244u + kind * 24u;
    give(ctx, entry);
    if (object == 0u) return;
    const u32 mode = word(rt, entry + 8u);
    if (mode == 0u || mode == 2u) {
        call_virtual(rt, ctx, object, 0x10u, {object, 0u});
        if (call(rt, ctx, guest::race_type, {race}) != 3u) {
            call_virtual(rt, ctx, object, 0x1Cu, {object, 0u});
        }
    }
    give(ctx, entry);
    if (word(rt, entry + 0x10u) == 0u) {
        const u32 owner = word(rt, self);
        give(ctx, owner);
        put8(rt, word(rt, owner + 0x618u), 1u);
    }
    put(rt, object + 0x10u, 0u);
}

// Constructor-like setup of argument 0 (owner pointer argument 1, flag argument 2, argument 3): sets the byte at +0x20 and,
// when it is set, moves the float at +4 on by 3 and calls 0x088D2D10 with a stack record. Returns the object.
void func_088D3424(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 owner = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x088D2F9Cu, {self, owner, flag, value});
    const u32 head = word(rt, owner);
    const u32 manager = word(rt, head + 0x14u);
    const u32 listener = word(rt, head + 0x61Cu);
    if (flag != 0u) {
        put8(rt, self + 0x20u, call(rt, ctx, 0x088FE470u, {manager, value, self, self + 0xCu}));
    } else {
        const s32 first = signed_of(call(rt, ctx, 0x088FE388u, {manager, value, self, self + 0xCu}));
        const s32 limit = signed_of(call(rt, ctx, 0x088DA160u, {word(rt, owner)}));
        if (!(first < limit)) {
            put8(rt, self + 0x20u, call(rt, ctx, 0x088FE3C0u, {manager, value, self, self + 0xCu}));
        }
    }
    if (u8_at(rt, self + 0x20u) != 0u) {
        const float moved = float_at(rt, self + 4u) + 3.0f;
        put(rt, frame.at(0x34u), 0xFFFFFFFFu);
        put(rt, frame.at(0x30u), 0u);
        put_float(rt, self + 4u, moved);
        call(rt, ctx, 0x088D2D10u, {listener, frame.at(0u), self});
    }
    give(ctx, self);
}

// Sets up argument 0 from the record in argument 1: when 0x088DA4B0 finds its item, stores the item's float at +0x18, its
// value at +0x1C and the byte 1 at +0x20. Returns the object.
void func_088D3D10(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088D2F9Cu, {object, record});
    const u32 item = call(rt, ctx, 0x088DA4B0u, {word(rt, record)});
    if (item != 0u) {
        const float value = call_float(rt, ctx, 0x088FDD68u, {item});
        put_float(rt, object + 0x18u, value);
        const u32 head = word(rt, record);
        give(ctx, head);
        call(rt, ctx, 0x088D390Cu, {word(rt, head + 0x61Cu), object, object + 0xCu, 6u}, {value, 0.0f});
        const u32 result = call(rt, ctx, 0x088FD9D0u, {item});
        put8(rt, object + 0x20u, 1u);
        put(rt, object + 0x1Cu, result);
    }
    give(ctx, object);
}

// Stores the 64-bit value (arguments 2 and 3) byte-swapped into the block of argument 0. With the flag (argument 4) it only
// stores; otherwise, when the value changes, it also updates the halfword at +0x1A (course max entry, or 8 for -1).
void func_088D5ED0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 low = argument(ctx, 2);
    const u32 high = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    if (flag != 0u) {
        const u32 block = word(rt, object);
        put(rt, block + 0x2Cu, __builtin_bswap32(low));
        put(rt, block + 0x28u, __builtin_bswap32(high));
        give(ctx, block);
        return;
    }
    const u32 block = word(rt, object);
    const u32 old_high = __builtin_bswap32(word(rt, block + 0x28u));
    const u32 old_low = __builtin_bswap32(word(rt, block + 0x2Cu));
    if (old_low == low && old_high == high) {
        give(ctx, 0u);
        return;
    }
    put(rt, block + 0x28u, __builtin_bswap32(high));
    put(rt, block + 0x2Cu, __builtin_bswap32(low));
    if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
        const u32 current = word(rt, object);
        give(ctx, current);
        put16(rt, current + 0x1Au, 0x0800u);
        return;
    }
    const u64 course = call_wide(rt, ctx, 0x088D5E80u);
    const u32 current = word(rt, object);
    const u32 entries = call(rt, ctx, guest::get_course_max_entry,
                             {static_cast<u32>(course), static_cast<u32>(course >> 32)}) &
                        0xFFu;
    const u32 swapped = entries << 8;
    give(ctx, swapped);
    put16(rt, current + 0x1Au, swapped);
}

// When the object of argument 0 (from 0x088D9B9C) is idle (+0x1C is 0) and in state 5, moves it to state 3 under the lock
// at +0xC8. Returns 1 when it did, else 0.
void func_088D75E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x088D9B9Cu, {self});
    if (word(rt, object + 0x1Cu) == 0u && call(rt, ctx, 0x088E85C4u, {object}) == 5u) {
        call(rt, ctx, guest::heap_lock, {self + 0xC8u});
        call(rt, ctx, 0x088E8A44u, {object, 3u});
        call(rt, ctx, guest::heap_unlock, {self + 0xC8u});
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

// Sets the deadline of argument 0 to now plus the time in argument 1 (negative: the course's time_to_start), and restarts
// it. Returns 0 when blocked or not ready, 1 otherwise.
void func_088D7794(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    s32 delay = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x20u);
    if (delay < 0) delay = signed_of(call(rt, ctx, guest::time_to_start, {self + 4u}));
    if (call(rt, ctx, 0x088DAA84u, {self}) != 0u) {
        give(ctx, 0u);
        return;
    }
    if (call(rt, ctx, 0x088DAAC4u, {self}) != 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 network = word(rt, self + 0x640u);
    if (network != 0u && call(rt, ctx, 0x088E5300u, {network}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 manager = word(rt, self + 0x620u);
    const u32 race = self + 4u;
    const u32 type = call(rt, ctx, guest::start_type, {race});
    const u32 known = call(rt, ctx, 0x088D2A74u, {manager, type});
    const u32 online = word(rt, self + 0x640u);
    if (known != 0u) delay = 0;
    if (online != 0u && !(u16_at(rt, word(rt, self + 0x130u) + 0xAu) < 2u)) {
        delay = signed_of(static_cast<u32>(delay) + 60000u);
    } else if (call(rt, ctx, guest::start_type, {race}) != 2u) {
        call(rt, ctx, 0x088DC7C0u, {self, 1u});
    }
    const u32 timer = word(rt, self + 0x130u);
    const u64 now = call_wide(rt, ctx, 0x088D9C70u, {self});
    const u64 deadline = now + static_cast<u64>(static_cast<s64>(delay));
    put(rt, timer + 0x38u, static_cast<u32>(deadline));
    put(rt, timer + 0x3Cu, static_cast<u32>(deadline >> 32));
    const u32 current = word(rt, self + 0x130u);
    put(rt, current + 0x40u, 0u);
    put(rt, current + 0x44u, 0u);
    put8(rt, self + 0x1Du, 0u);
    call(rt, ctx, 0x088D776Cu, {self, 0u, 0u, 0u});
    give(ctx, 1u);
}

// Attaches the device in argument 1 to argument 0 (+0x148): registers two callbacks on it, starts it (slot 0x84) and, when
// +0x154 is set, ends in its virtual slot 0x88 with the value 0x088F4AA0 gives for it.
void func_088DAEB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 device = argument(ctx, 1);
    u32 method = 0u, target = 0u, value = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        give(ctx, device);
        put(rt, self + 0x148u, device);
        if (device == 0u) return;
        call_virtual(rt, ctx, device, 0x1Cu, {device, 0x088E97B0u, self});
        const u32 second = word(rt, self + 0x148u);
        call_virtual(rt, ctx, second, 0x20u, {second, 0x088E9804u, self});
        const u32 third = word(rt, self + 0x148u);
        call_virtual(rt, ctx, third, 0x84u, {third});
        const u32 pending = word(rt, self + 0x154u);
        if (pending == 0u) return;
        target = word(rt, self + 0x148u);
        method = word(rt, word(rt, target) + 0x88u);
        value = call(rt, ctx, 0x088F4AA0u, {pending});
    }
    tail_call(ctx, method, {target, value});
}

} // namespace st_088CD62C
} // namespace gt::game

GT_DECOMP(0x088CD62Cu, gt::game::st_088CD62C::func_088CD62C, gt::ReturnKind::Word);
GT_DECOMP(0x088CF5F4u, gt::game::st_088CD62C::func_088CF5F4, gt::ReturnKind::Word);
GT_DECOMP(0x088D10E4u, gt::game::st_088CD62C::func_088D10E4, gt::ReturnKind::Word);
GT_DECOMP(0x088D2E78u, gt::game::st_088CD62C::func_088D2E78, gt::ReturnKind::Word);
GT_DECOMP(0x088D3424u, gt::game::st_088CD62C::func_088D3424, gt::ReturnKind::Word);
GT_DECOMP(0x088D3D10u, gt::game::st_088CD62C::func_088D3D10, gt::ReturnKind::Word);
GT_DECOMP(0x088D5ED0u, gt::game::st_088CD62C::func_088D5ED0, gt::ReturnKind::Word);
GT_DECOMP(0x088D75E0u, gt::game::st_088CD62C::func_088D75E0, gt::ReturnKind::Word);
GT_DECOMP(0x088D7794u, gt::game::st_088CD62C::func_088D7794, gt::ReturnKind::Word);
GT_DECOMP(0x088DAEB0u, gt::game::st_088CD62C::func_088DAEB0, gt::ReturnKind::Word);
