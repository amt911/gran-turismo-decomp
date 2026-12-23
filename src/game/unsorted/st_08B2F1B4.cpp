// Structured rewrites of functions from 08B2F1B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B2F1B4 {

using namespace gt::game::structured;

// Passes the value at +0 of the object to 0x08C7A938 when it is positive, then clears it.
void func_08B2F1B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, object);
    give(ctx, count);
    if (signed_of(count) > 0) {
        call(rt, ctx, 0x08C7A938u, {count});
        put(rt, object, 0u);
    }
}

// Constructor of the object in a0: vtable, cleared fields and tables, a 0x4C00 block at +0x964C. It becomes the global at 0x08D69160.
void func_08B2F31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 high_fields = self + 0x10000u;
    put(rt, self, 0x08CDA720u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xACu, 0u);
    put8(rt, self + 6u, 1u);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    put8(rt, self + 4u, 0u);
    put8(rt, self + 5u, 0u);
    put8(rt, self + 7u, 0u);
    put8(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x14u, 0u);
    put(rt, self + 0x18u, 0u);
    put(rt, self + 0x8F8u, 0u);
    give(ctx, 1u);
    call(rt, ctx, 0x08B28DCCu, {self + 0x8FCu});
    put(rt, self + 0x12B0u, 0u);
    put(rt, self + 0x12B4u, 0u);
    put(rt, high_fields - 0x69C0u, 0u);
    put(rt, high_fields - 0x69BCu, 0u);
    put(rt, high_fields - 0x69C4u, 0xFFFFFFFFu);
    put(rt, self + 0x12A8u, 0xFFFFFFFFu);
    put(rt, high_fields - 0x69C8u, 0xFFFFFFFFu);
    put8(rt, high_fields - 0x69B8u, 0u);
    give(ctx, 0xFFFFFFFFu);
    const u32 block = call(rt, ctx, 0x08B2F17Cu, {0x4C00u, 0u});
    put(rt, high_fields - 0x69B4u, block);
    call(rt, ctx, guest::memset, {self + 0x1Cu, 0u, 0x80u});
    call(rt, ctx, guest::memset, {self + 0xB0u, 0u, 0x848u});
    call(rt, ctx, guest::memset, {self + 0x928u, 0u, 0x980u});
    call(rt, ctx, guest::memset, {self + 0x12B8u, 0u, 0x8300u});
    call(rt, ctx, guest::memset, {self + 0x95B8u, 0u, 0x80u});
    put(rt, 0x08D69160u, self);
}

// Resets the fields and tables of the object in a0, then calls 0x08B2F44C on it. Returns 0.
void func_08B2F468(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put8(rt, self + 6u, 1u);
    put(rt, self + 0x12A8u, 0xFFFFFFFFu);
    put(rt, self + 0xCu, 0xFFFFFFFFu);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0xA4u, 0u);
    put(rt, self + 0xA8u, 0u);
    put(rt, self + 0xACu, 0u);
    put(rt, self + 0x12B0u, 0u);
    put(rt, self + 0x12B4u, 0u);
    put8(rt, self + 5u, 0u);
    put8(rt, self + 7u, 0u);
    put8(rt, self + 8u, 0u);
    put(rt, self + 0x10u, 0u);
    put(rt, self + 0x8F8u, 0u);
    call(rt, ctx, guest::memset, {self + 0x1Cu, 0u, 0x80u});
    call(rt, ctx, guest::memset, {self + 0xB0u, 0u, 0x848u});
    call(rt, ctx, guest::memset, {self + 0x928u, 0u, 0x980u});
    call(rt, ctx, guest::memset, {self + 0x12B8u, 0u, 0x8300u});
    call(rt, ctx, guest::memset, {self + 0x95B8u, 0u, 0x80u});
    call(rt, ctx, 0x08B2F44Cu, {self});
    const u32 high_fields = self + 0x10000u;
    put8(rt, high_fields - 0x69B8u, 0u);
    put(rt, high_fields - 0x69C0u, 0u);
    put(rt, high_fields - 0x69BCu, 0u);
    give(ctx, 0u);
}

// Sets the entry count (a1) of the object in a0: 1 to 5 clears the table at +0xB0 and stores it. Returns 0 for 6 or more, else 1.
void func_08B2F550(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (signed_of(count) <= 0) {
        give(ctx, 1u);
        return;
    }
    if (signed_of(count) >= 6) {
        give(ctx, 0u);
        return;
    }
    give(ctx, 0u);
    call(rt, ctx, guest::memset, {self + 0xB0u, 0u, 0x848u});
    put(rt, self + 0x8F8u, count);
    give(ctx, 1u);
}

// Lists the keys of the source of object a0 into the 0x98-byte records at a1 (at most a2); a3 asks for names, t0 drops keys
// missing from the object's 16-entry table. Returns the number of records, or -1 on failure or when the limit is reached.
void func_08B2FC48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 records = argument(ctx, 1);
    const u32 limit = argument(ctx, 2);
    const u32 wants_names = argument(ctx, 3) & 0xFFu;
    const u32 only_known = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x180u);
    const u32 source = word(rt, self + 0xCu);
    if (signed_of(source) < 0) {
        give(ctx, 0u);
        return;
    }
    const u32 list = frame.at(0x84u);
    put(rt, frame.at(0u), 0xC0u);
    if (signed_of(call(rt, ctx, 0x08C7AEA0u, {source, frame.at(0u), list})) < 0 || limit == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    u32 index = 0u;
    for (u32 node = list; node != 0u; node = word(rt, node)) {
        if (index == limit) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
        const u32 record = records + index * 0x98u;
        const u32 key = node + 4u;
        call(rt, ctx, guest::memset, {record, 0u, 0x98u});
        put(rt, record, unaligned_word(rt, key));
        put8(rt, record + 4u, u8_at(rt, key + 4u));
        const u32 last_key_byte = u8_at(rt, key + 5u);
        put(rt, record + 8u, 0xFFFFFFFFu);
        put8(rt, record + 5u, last_key_byte);
        const u32 key_high = word(rt, record + 4u);
        const u32 key_low = word(rt, record);
        for (u32 slot = 0u; slot != 16u; ++slot) {
            const u32 row = self + slot * 0x98u;
            if (word(rt, row + 0x928u) == key_low && word(rt, row + 0x92Cu) == key_high) {
                put(rt, record + 8u, word(rt, row + 0x930u));
                break;
            }
        }
        if (only_known != 0u && word(rt, record + 8u) == 0xFFFFFFFFu) continue;
        if (call(rt, ctx, guest::memcmp, {key, self + 0xA0u, 6u}) == 0u) put8(rt, record + 0x90u, 1u);
        if (wants_names != 0u) {
            if (u8_at(rt, record + 0x90u) != 0u) {
                call(rt, ctx, 0x08B7C830u, {record + 0x10u, self + 0x1Cu, 0x80u});
            } else if (signed_of(call(rt, ctx, 0x08C7AF00u, {key, frame.at(4u)})) >= 0) {
                call(rt, ctx, 0x08B7C830u, {record + 0x10u, frame.at(4u), 0x80u});
            }
        }
        ++index;
    }
    give(ctx, index);
}

// Destructor of the object in a0: clears the global at 0x08D69160, releases the block at +0x964C under the heap lock and
// ends in 0x08B28DC4 on the member at +0x8FC.
void func_08B2FEB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CDA720u);
        put(rt, 0x08D69160u, 0u);
        const u32 heap = call(rt, ctx, 0x08B35214u, {self});
        call(rt, ctx, guest::heap_lock, {heap});
        call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
        call(rt, ctx, 0x08B35238u, {0u});
        call(rt, ctx, guest::heap_unlock, {heap});
    }
    tail_call(ctx, 0x08B28DC4u, {self + 0x8FCu});
}

// Under the lock at +0x8FC, opens on the object (a0) the resource described by the configuration block in a1 (its kind at +0
// is 0, 1 or 2) and starts it. Returns 1 when 0x08B2F550 accepted the count at config+8, else 0.
void func_08B30284(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 config = argument(ctx, 1);
    GuestFrame frame(ctx, 0x50u);
    const u32 lock = self + 0x8FCu;
    call(rt, ctx, guest::heap_lock, {lock});
    const u32 loaded = [&]() -> u32 {
        if (s32_at(rt, self + 0xCu) >= 0) {
            call(rt, ctx, 0x08B301C4u, {self});
            if (s32_at(rt, self + 0xCu) >= 0) return 0u;
        }
        if (u8_at(rt, self + 4u) == 0u) {
            const u32 size = word(rt, config + 0x24u) + word(rt, config + 0x10u);
            if (call(rt, ctx, 0x08B30000u, {self, size}) == 0u) return 0u;
        }
        call(rt, ctx, 0x08B2F44Cu, {self});
        const u32 kind = word(rt, config);
        u32 mode = 0u;
        u32 handler = 0u;
        if (kind == 1u) {
            mode = 1u;
            handler = 0x08B315F4u;
            put8(rt, self + 5u, 1u);
        } else if (kind == 2u) {
            put8(rt, self + 5u, 1u);
            handler = 0x08B30DA0u;
            mode = 3u;
        } else if (kind == 0u) {
            handler = 0x08B30F78u;
            mode = 2u;
            put8(rt, self + 5u, 0u);
        } else {
            return 0u;
        }
        put(rt, frame.at(0u), handler);
        const u32 handle = call(rt, ctx, 0x08C7AEA8u,
                                {mode, word(rt, config + 4u), u16_at(rt, config + 0xCu), word(rt, config + 0x10u),
                                 word(rt, config + 0x14u), word(rt, config + 0x18u), word(rt, config + 0x1Cu),
                                 word(rt, config + 0x20u)});
        if (signed_of(handle) < 0) return 0u;
        s32 first = s32_at(rt, config + 0x2Cu);
        s32 second = s32_at(rt, config + 0x34u);
        const u32 first_was_low = first < 0xC00 ? 1u : 0u;
        if (first_was_low != 0u) first = signed_of(static_cast<u32>(first) + 0xC00u);
        if (second == 0) second = 0xC00;
        const u64 base = call_wide(rt, ctx, 0x08B2E05Cu, {first_was_low});
        const u32 bytes = word(rt, config + 0x44u) * 1000u;
        put(rt, self + 0xCu, handle);
        const u32 base_low = static_cast<u32>(base);
        const u32 end_low = base_low + bytes;
        const u32 bytes_sign = static_cast<u32>(signed_of(bytes) >> 31);
        const u32 carry = end_low < base_low ? 1u : 0u;
        const u32 end_high = static_cast<u32>(base >> 32) + bytes_sign + carry;
        put(rt, self + 0x12B0u, end_low);
        put(rt, self + 0x12B4u, end_high);
        const u32 previous = call(rt, ctx, 0x08B2E0B0u, {bytes, bytes_sign, end_low, end_high, carry});
        const u32 heap = call(rt, ctx, 0x08B35214u);
        call(rt, ctx, guest::heap_lock, {heap});
        const u32 high_fields = self + 0x10000u;
        const u32 old_block = word(rt, high_fields - 0x69B4u);
        put(rt, frame.at(0x10u), 0u);
        call(rt, ctx, 0x08C7A950u, {old_block, frame.at(0x10u)});
        call(rt, ctx, 0x08B2F1B4u, {self + 0x964Cu});
        const u32 started = call(rt, ctx, 0x08C7AE98u,
                                 {word(rt, self + 0xCu), word(rt, config + 0x28u), static_cast<u32>(first),
                                  word(rt, config + 0x30u), static_cast<u32>(second), word(rt, config + 0x38u),
                                  word(rt, config + 0x3Cu)});
        if (signed_of(started) < 0) {
            const u32 block = call(rt, ctx, 0x08B2F17Cu, {0x4C00u, 0u});
            put(rt, high_fields - 0x69B4u, block);
        } else {
            call(rt, ctx, 0x08B35220u, {word(rt, frame.at(0x10u)), 0x4C00u});
        }
        call(rt, ctx, guest::heap_unlock, {heap});
        call(rt, ctx, 0x08B2E0A4u, {previous});
        if (signed_of(started) >= 0) {
            if (word(rt, config) == 1u) {
                const u32 key_low = word(rt, self + 0xA0u);
                const u32 key_high = word(rt, self + 0xA4u);
                put(rt, self + 0x12A8u, 0u);
                put(rt, self + 0x928u, key_low);
                put(rt, self + 0x92Cu, key_high);
                put(rt, self + 0x930u, 0u);
            } else {
                put(rt, self + 0x12A8u, 0xFFFFFFFFu);
            }
            if (call(rt, ctx, 0x08B2F550u, {self, word(rt, config + 8u)}) != 0u) {
                put8(rt, self + 7u, u8_at(rt, config + 0x40u));
                put(rt, self + 0x10u, word(rt, config + 4u));
                give(ctx, 1u);
                if (word(rt, config) == 1u) call(rt, ctx, 0x08B2F690u, {self});
                return 1u;
            }
        }
        call(rt, ctx, 0x08B30110u, {self});
        return 0u;
    }();
    call(rt, ctx, guest::heap_unlock, {lock});
    give(ctx, loaded);
}

// Passes the value at +0 of the object to 0x08C7A938 when it is positive, then clears it.
void func_08B31918(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 count = word(rt, object);
    give(ctx, count);
    if (signed_of(count) > 0) {
        call(rt, ctx, 0x08C7A938u, {count});
        put(rt, object, 0u);
    }
}

// When the virtuals +0x64 and +0x10 of the object (a0) both agree, fetches 16 bytes with 0x08C7AF20(8) and copies them to a1
// if the size in a2 is at least 16. Returns 1 when copied, else 0.
void func_08B31B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (call_virtual(rt, ctx, object, 0x64u, {object, destination, size}) == 0u ||
        call_virtual(rt, ctx, object, 0x10u, {object}) == 0u ||
        signed_of(call(rt, ctx, 0x08C7AF20u, {8u, frame.at(0u)})) < 0 || size < 16u) {
        give(ctx, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_unaligned(rt, destination + offset, word(rt, frame.at(offset)));
    }
    give(ctx, 1u);
}

// When the virtuals +0x64 and +0x10 of the object (a0) both agree, selector a1 (1 or 2) fetches block 0xB or 0xC with
// 0x08C7AF20 and copies its 16 bytes to a2. Returns 1 when copied, else 0.
void func_08B31E80(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x90u);
    if (call_virtual(rt, ctx, object, 0x64u, {object, selector, destination}) == 0u ||
        call_virtual(rt, ctx, object, 0x10u, {object, argument(ctx, 1), 0u}) == 0u ||
        (selector != 1u && selector != 2u)) {
        give(ctx, 0u);
        return;
    }
    const u32 block = selector == 1u ? 0xBu : 0xCu;
    if (signed_of(call(rt, ctx, 0x08C7AF20u, {block, frame.at(0u)})) < 0) {
        give(ctx, 0u);
        return;
    }
    for (u32 offset = 0u; offset < 16u; offset += 4u) {
        put_unaligned(rt, destination + offset, word(rt, frame.at(offset)));
    }
    give(ctx, 1u);
}

// Runs 0x08C7ADF8 once, remembered in the byte at 0x08D6916C. Returns 1 when done (now or before), 0 when the call failed.
void func_08B321C8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    if (u8_at(rt, 0x08D6916Cu) == 0u) {
        if (signed_of(call(rt, ctx, 0x08C7ADF8u, {0x40000u, 0x11u, 0u, 0x11u, 0u})) < 0) {
            give(ctx, 0u);
            return;
        }
        put8(rt, 0x08D6916Cu, 1u);
    }
    give(ctx, 1u);
}

// Unless the byte at 0x08D6916C is already set, runs 0x08B321C8(a0) between calls on the globals at 0x08D69124 and
// 0x08D69110. Returns 1 when set or successful, else 0.
void func_08B32228(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 1u);
    if (u8_at(rt, 0x08D6916Cu) != 0u) return;
    call(rt, ctx, 0x08B2EEB8u, {0x08D69124u});
    if (call(rt, ctx, 0x08B321C8u, {value}) != 0u) {
        call(rt, ctx, 0x08B2EEB8u, {0x08D69110u});
        give(ctx, 1u);
        return;
    }
    call(rt, ctx, 0x08B2EE2Cu, {0x08D69124u});
    give(ctx, 0u);
}

} // namespace st_08B2F1B4
} // namespace gt::game

GT_DECOMP(0x08B2F1B4u, gt::game::st_08B2F1B4::func_08B2F1B4, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F31Cu, gt::game::st_08B2F1B4::func_08B2F31C, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F468u, gt::game::st_08B2F1B4::func_08B2F468, gt::ReturnKind::Word);
GT_DECOMP(0x08B2F550u, gt::game::st_08B2F1B4::func_08B2F550, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FC48u, gt::game::st_08B2F1B4::func_08B2FC48, gt::ReturnKind::Word);
GT_DECOMP(0x08B2FEB4u, gt::game::st_08B2F1B4::func_08B2FEB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B30284u, gt::game::st_08B2F1B4::func_08B30284, gt::ReturnKind::Word);
GT_DECOMP(0x08B31918u, gt::game::st_08B2F1B4::func_08B31918, gt::ReturnKind::Word);
GT_DECOMP(0x08B31B3Cu, gt::game::st_08B2F1B4::func_08B31B3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B31E80u, gt::game::st_08B2F1B4::func_08B31E80, gt::ReturnKind::Word);
GT_DECOMP(0x08B321C8u, gt::game::st_08B2F1B4::func_08B321C8, gt::ReturnKind::Word);
GT_DECOMP(0x08B32228u, gt::game::st_08B2F1B4::func_08B32228, gt::ReturnKind::Word);
