// Structured rewrites of functions from 0881A208 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0881A208 {

using namespace gt::game::structured;

// Fills the string holder `destination`: with `flag` set from the fixed text at 0x08CF6ED8, otherwise from three numbers of the
// reader's object, each passed as an integer object to virtual +0xA0 of a new target object.
void func_0881A208(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 flag = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    if (flag != 0u) {
        const u32 text = frame.at(0x8u);
        call(rt, ctx, 0x08A76AACu, {text, 0x08CF6ED8u});
        if (destination != text) call(rt, ctx, guest::holder_reset, {destination, word(rt, text)});
        call(rt, ctx, guest::holder_destroy, {text});
        return;
    }
    const u32 reader = frame.at(0x30u);
    call(rt, ctx, 0x08817FCCu, {reader});
    const u32 held = word(rt, reader);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C98D6Cu});
    const u32 source = call(rt, ctx, 0x08817A54u, {held});
    call(rt, ctx, guest::holder_destroy, {reader});

    const u32 target = frame.at(0x40u);
    put(rt, frame.at(0x34u), 0u);
    put(rt, frame.at(0x38u), 0u);
    put(rt, frame.at(0x3Cu), 0u);
    call(rt, ctx, 0x0881799Cu, {source, frame.at(0x34u), frame.at(0x38u), frame.at(0x3Cu)});
    call(rt, ctx, 0x08A813F4u, {target});

    // Frame offsets of each entry's temporaries, the format of its name and the number it carries.
    struct Entry {
        u32 text, name, text_pad, format, number, integer, free_pad;
    };
    const Entry entries[3] = {
        {0x28u, 0x2Cu, 0x5u, 0x08C98E94u, 0x34u, 0x24u, 0x2u},
        {0x1Cu, 0x20u, 0x4u, 0x08C98E9Cu, 0x38u, 0x18u, 0x1u},
        {0x10u, 0x14u, 0x3u, 0x08C98EA4u, 0x3Cu, 0x0Cu, 0x0u},
    };
    const u32 empty_string_header = 0x08D74FD0u;
    for (const Entry &entry : entries) {
        const u32 object = word(rt, target);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98E8Cu});
        const u32 text = frame.at(entry.text);
        const u32 name = frame.at(entry.name);
        const u32 integer = frame.at(entry.integer);
        const u32 setter = word(rt, word(rt, object) + 0xA0u);
        call(rt, ctx, 0x08B85EB8u, {text, entry.format, frame.at(entry.text_pad)});
        call(rt, ctx, 0x08A6D2D4u, {name, text});
        call(rt, ctx, guest::new_integer_object, {integer, word(rt, frame.at(entry.number))});
        call(rt, ctx, setter, {object, name, integer});
        call(rt, ctx, guest::holder_destroy, {integer});
        call(rt, ctx, guest::holder_destroy, {name});

        const u32 characters = word(rt, text);
        const u32 header = characters - 0xCu;
        if (header != empty_string_header) {
            const s32 uses_left = signed_of(call(rt, ctx, 0x08B60804u, {characters - 4u, 0xFFFFFFFFu}));
            if (uses_left <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(entry.free_pad)});
        }
    }
    if (destination != target) call(rt, ctx, guest::holder_reset, {destination, word(rt, target)});
    call(rt, ctx, guest::holder_destroy, {target});
}

// Allocates 0x1C bytes, constructs an object there with 0x0881A5B4(memory, source) and hands the pointer to 0x08A76AB4 for `holder`.
void func_0881A664(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 memory = call(rt, ctx, 0x08A5BC20u, {0x1Cu, 4u});
    call(rt, ctx, 0x0881A5B4u, {memory, source});
    put(rt, frame.at(0u), memory);
    call(rt, ctx, 0x08A76AB4u, {holder, frame.at(0u)});
}

// Copies a record from `source` to `destination`: three 16-byte blocks, then word(source) entries of 34 bytes from the pointer at
// +0x30. Returns the end of the copied entries.
void func_0881B324(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const bool aligned = ((source | destination) & 3u) == 0u;
    for (u32 block = 0u; block < 0x30u; block += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = word(rt, source + block + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) {
            const u32 to = destination + block + i * 4u;
            if (aligned) {
                put(rt, to, words[i]);
            } else {
                put_unaligned(rt, to, words[i]);
            }
        }
    }
    const u32 entries = destination + 0x30u;
    call(rt, ctx, guest::memcpy, {entries, word(rt, source + 0x30u), word(rt, source) * 34u});
    give(ctx, entries + word(rt, source) * 34u);
}

// Records `key` in `self` if 0x0881A8C0 counts fewer than 10: writes the key to the slot 0x0881A880 gives, increments the slot's byte
// at base + 2 and the totals at self + 4 (only if 0x0881A8F0 answered zero) and self + 8. Returns 1 if recorded, else 0.
void func_0881B758(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 2);
    const u32 tag = argument(ctx, 3);
    const u32 base = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const s32 count = signed_of(call(rt, ctx, 0x0881A8C0u, {self, argument(ctx, 1), key, tag}));
    // a1 is not set again here: the callee receives what the previous call left in it.
    const u32 duplicates = call(rt, ctx, 0x0881A8F0u, {self, argument(ctx, 1), key, tag});
    if (count >= 10) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = call(rt, ctx, 0x0881A880u, {self, 0u, key, tag});
    const u32 slot = entry + base;
    const u32 amount = u8_at(rt, slot + 2u);
    put16(rt, entry, key);
    put8(rt, slot + 2u, amount + 1u);
    if (duplicates == 0u) put(rt, self + 4u, word(rt, self + 4u) + 1u);
    put(rt, self + 8u, word(rt, self + 8u) + 1u);
    give(ctx, 1u);
}

// For every row (0x22 bytes, pointer at table + 0x30, row count at table + 0) and each of its 32 entries with a flag nibble set, counts
// those that 0x0881A8C0 does not know yet and, when `limit` is zero, records them with 0x0881B758. Returns the count.
void func_0881B820(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 limit = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const s32 rows = s32_at(rt, table);
    u32 count = 0u;
    for (s32 row = 0; row < rows; ++row) {
        const u32 offset = static_cast<u32>(row) * 0x22u;
        for (u32 entry = 0u; entry < 0x20u; ++entry) {
            const u32 record = word(rt, table + 0x30u) + offset;
            if ((u8_at(rt, record + entry + 2u) & 0xFu) == 0u) continue;
            const u32 key = u16_at(rt, record);
            // A nonzero answer ends the row.
            if (call(rt, ctx, 0x0892C810u, {0x08C98F20u, record, key, 0u}) != 0u) break;
            // a1 is left as the previous call left it.
            const s32 known = signed_of(call(rt, ctx, 0x0881A8C0u, {self, argument(ctx, 1), key, 0u, entry}));
            if (known > 0) continue;
            ++count;
            if (limit == 0u) call(rt, ctx, 0x0881B758u, {self, argument(ctx, 1), key, 0u, entry});
        }
    }
    give(ctx, count);
}

// Removes one of `key` from `self`: decrements the slot's byte at extra + 2 and the totals, and on the last one removes the favorite
// and runs 0x0881AC4C and 0x0881AC30. Returns 1 if there was one to remove, else 0.
void func_0881B9B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 2);
    const u32 tag = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    // Where a1 is not set, the callee receives what the previous call left in it.
    const s32 count = signed_of(call(rt, ctx, 0x0881A8C0u, {self, argument(ctx, 1), key, tag}));
    const u32 second = call(rt, ctx, 0x0881A8F0u, {self, argument(ctx, 1), key, tag});
    if (count <= 0) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = call(rt, ctx, 0x0881A880u, {self, argument(ctx, 1), key, tag}) + extra;
    put8(rt, slot + 2u, u8_at(rt, slot + 2u) - 1u);
    if (second == 1u) put(rt, self + 4u, word(rt, self + 4u) - 1u);
    put(rt, self + 8u, word(rt, self + 8u) - 1u);
    if (count == 1) {
        call(rt, ctx, guest::remove_favorite, {self, 1u, key, tag, extra});
        call(rt, ctx, 0x0881AC4Cu, {self, argument(ctx, 1), key, tag, extra});
        call(rt, ctx, 0x0881AC30u, {self, argument(ctx, 1), key, tag, extra});
    }
    give(ctx, 1u);
}

// Adds a car (64-bit code a2:a3, color t0) to the 30 records of 8 bytes at self + 0x354: returns 0 if it is already there, else stores
// it at the first empty record (or the last one, after 0x0881ACC0, when full) and returns 1.
void func_0881BAC0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 code_low = argument(ctx, 2);
    const u32 code_high = argument(ctx, 3);
    const u32 color = argument(ctx, 4);
    GuestFrame frame(ctx, 0x50u);
    const u32 car = frame.at(0u);
    const u32 saved_color = frame.at(0x10u);  // read back from the stack, as the original does
    put(rt, saved_color, color);
    u32 index = 0x1Du;
    s32 used = 0;
    u32 record = self + 0x354u;
    for (;;) {
        const u64 code = call_wide(rt, ctx, guest::car_code, {record});
        const u32 record_color = call(rt, ctx, guest::color, {record});
        record += 8u;
        const u32 low = static_cast<u32>(code);
        const u32 high = static_cast<u32>(code >> 32);
        if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
            if (used >= 0) {
                index = static_cast<u32>(used);
            } else {
                call(rt, ctx, 0x0881ACC0u, {self, 1u, 1u});
            }
            break;
        }
        ++used;
        if (low == code_low && high == code_high && word(rt, saved_color) == record_color) {
            give(ctx, 0u);
            return;
        }
        if (used == 30) {
            call(rt, ctx, 0x0881ACC0u, {self, 1u, 1u});
            break;
        }
    }
    call(rt, ctx, 0x088A79ACu, {car, 0u});
    call(rt, ctx, 0x088A58A4u, {car, argument(ctx, 1), code_low, code_high});
    call(rt, ctx, guest::set_color, {car, word(rt, saved_color)});
    call(rt, ctx, guest::deep_copy, {self + 0x354u + index * 8u, car});
    call(rt, ctx, 0x088A7548u, {car});
    give(ctx, 1u);
}

// When `count` is positive: gets a handle from the object 0x0881BD98 returns, asks the object at *object_slot through virtual +0xDC
// and passes both to 0x0881B660.
void func_0881BDD8(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = signed_of(argument(ctx, 2));
    const u32 object_slot = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x0881BD98u, {holder});
    const u32 held = word(rt, holder);
    if (held == 0u) call(rt, ctx, guest::null_object_check, {0x08C98F48u});
    const u32 handle = call(rt, ctx, 0x0881B068u, {held});
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 object = word(rt, object_slot);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C98EFCu});
    const u32 answer = call_virtual(rt, ctx, object, 0xDCu, {object, 0u});
    call(rt, ctx, 0x0881B660u, {handle, answer});
}

} // namespace st_0881A208
} // namespace gt::game

GT_DECOMP(0x0881A208u, gt::game::st_0881A208::func_0881A208, gt::ReturnKind::Word);
GT_DECOMP(0x0881A664u, gt::game::st_0881A208::func_0881A664, gt::ReturnKind::Word);
GT_DECOMP(0x0881B324u, gt::game::st_0881A208::func_0881B324, gt::ReturnKind::Word);
GT_DECOMP(0x0881B758u, gt::game::st_0881A208::func_0881B758, gt::ReturnKind::Word);
GT_DECOMP(0x0881B820u, gt::game::st_0881A208::func_0881B820, gt::ReturnKind::Word);
GT_DECOMP(0x0881B9B4u, gt::game::st_0881A208::func_0881B9B4, gt::ReturnKind::Word);
GT_DECOMP(0x0881BAC0u, gt::game::st_0881A208::func_0881BAC0, gt::ReturnKind::Word);
GT_DECOMP(0x0881BDD8u, gt::game::st_0881A208::func_0881BDD8, gt::ReturnKind::Word);
