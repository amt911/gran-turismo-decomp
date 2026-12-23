// Structured rewrites of functions from 08B07FB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B07FB4_r66 {

using namespace gt::game::structured;

// Debug dump of `count` (a1) records of 0x70 bytes at `records` (a0): header lines, pairwise sums of matching id fields
// (low 10 bits at +0x6C for rows, top 10 bits for columns, each compared with the opposite field) formatted by
// 0x08B70F28, then the float at each record+0x64; strings come from 0x08CB4B14..0x08CB4B34.
void func_08B07FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 records = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B376B4u, {0x08CB4B14u});
    if (count > 0) {
        u32 row = records;
        for (s32 rows = 0; rows != count; ++rows) {
            call(rt, ctx, 0x08B376B4u, {0x08CB4B1Cu});
            u32 column = records;
            for (s32 columns = 0; columns != count; ++columns) {
                u32 own = word(rt, row + 0x6Cu);
                u32 other = word(rt, column + 0x6Cu);
                float total = 0.0f;
                if ((own & 0x003FF000u) == (other & 0x003FF000u)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0xCu});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = part + total;
                }
                if ((own >> 12) == (other >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x30u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x3Cu, column + 0x24u});
                    own = word(rt, row + 0x6Cu);
                    other = word(rt, column + 0x6Cu);
                    total = total + part;
                }
                if ((own >> 22) == (other >> 12)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0xCu});
                    total = total + part;
                }
                if ((word(rt, row + 0x6Cu) >> 22) == (word(rt, column + 0x6Cu) >> 22)) {
                    float part = call_float(rt, ctx, 0x08BBBEC4u, {row + 0x48u, column + 0x18u});
                    part = part + call_float(rt, ctx, 0x08BBBEC4u, {row + 0x54u, column + 0x24u});
                    total = total + part;
                }
                const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {total});
                column += 0x70u;
                call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
            }
            call(rt, ctx, 0x08B376B4u, {0x08CB4B28u});
            row += 0x70u;
        }
    }
    call(rt, ctx, 0x08B376B4u, {0x08CB4B2Cu});
    if (count > 0) {
        u32 record = records;
        for (s32 index = 0; index != count; ++index) {
            const float value = float_at(rt, record + 0x64u);
            const GuestResult formatted = call_full(rt, ctx, 0x08B70F28u, {}, {value});
            record += 0x70u;
            call(rt, ctx, 0x08B376B4u, {0x08CB4B20u, formatted.a1, formatted.v0, formatted.v1});
        }
    }
    tail_call(ctx, 0x08B376B4u, {0x08CB4B34u});
}

// Looks up the slot of the object at self+0x1E0 under 0x08B344E0 / 0x08B3457C. With 0xB0000 set in 0x08B2DDF4's answer
// the record at self+0x258..0x260 is reset to -1; otherwise 0x08B3412C gives the slot and, when it differs from the stored
// one, the record is rewritten through 0x08B11E3C and (for a positive slot) 0x08B144F0. Returns the slot.
void func_08B14724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = self + 0x1E0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {object});
    const u32 flags = call(rt, ctx, 0x08B2DDF4u, {object});
    u32 slot = 0xFFFFFFFFu;
    if ((flags & 0xB0000u) != 0u) {
        put(rt, self + 0x260u, 0xFFFFFFFFu);
        put8(rt, self + 0x258u, 0u);
        put(rt, self + 0x25Cu, 0xFFFFFFFFu);
    } else {
        slot = call(rt, ctx, 0x08B3412Cu, {object});
        if (slot != word(rt, self + 0x25Cu)) {
            put(rt, self + 0x260u, 0xFFFFFFFFu);
            put(rt, self + 0x25Cu, slot);
            put8(rt, self + 0x258u, 0u);
            call(rt, ctx, 0x08B11E3Cu, {self});
            if (signed_of(slot) > 0) {
                const u32 ok = call(rt, ctx, 0x08B144F0u, {self});
                if (ok != 0u) {
                    put8(rt, self + 0x258u, ok);
                    put(rt, self + 0x260u, slot);
                }
            }
        }
        slot = word(rt, self + 0x260u);
    }
    call(rt, ctx, 0x08B3457Cu, {object});
    give(ctx, slot);
}

// Message dispatcher: under the lock at self+0x8FC builds a 0x18-byte message block on the stack
// (id 0x08B2F774(self, selector), payload words, optional first record bytes) and handles the id 11 short-message
// special case (pair at third+4/+8, 0x08B30660 / 0x08B308FC), then switches on the command word at +4:
// 3 builds a request block and calls 0x08B2F950, 4 calls 0x08B2FAD0, 5 copies the pair to self+0x9638, 6..13
// clear a matching entry of the 16-entry table at self+0x95B8, others fall through to the callback at self+0x14.
// Every path ends by unlocking; the callback gets (message, self+0x18).
void func_08B30A6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 third = argument(ctx, 4);
    GuestFrame frame(ctx, 0x200u);
    const u32 lock = self + 0x8FCu;
    const u32 message = frame.at(0x20u);
    const u32 request = frame.at(0x38u);
    call(rt, ctx, guest::heap_lock, {lock});
    if (word(rt, self + 0x14u) == 0u) {
        call(rt, ctx, guest::heap_unlock, {lock});
        return;
    }
    for (u32 at = 0u; at <= 0x14u; at += 4u) put(rt, message + at, 0u);
    if (first != 0u) {
        put(rt, message + 8u, unaligned_word(rt, first));
        put8(rt, message + 0xCu, u8_at(rt, first + 4u));
        put8(rt, message + 0xDu, u8_at(rt, first + 5u));
    }
    const u32 id = call(rt, ctx, 0x08B2F774u, {self, selector});
    put(rt, message, id);
    put(rt, message + 0x10u, second);
    put(rt, message + 0x14u, third);
    u32 command = 0u;
    bool special = false;
    if (id == 11u && third != 0u && signed_of(second) > 0) {
        const u32 low = unaligned_word(rt, third + 4u);
        const u32 high = unaligned_word(rt, third + 8u);
        command = unaligned_word(rt, third);
        put(rt, message + 4u, command);
        put(rt, message + 0x14u, third + 0xCu);
        put(rt, message + 0x10u, second - 0xCu);
        if ((low | high) != 0u && u8_at(rt, self + 5u) != 0u) {
            if (!(word(rt, self + 0xA0u) == low && word(rt, self + 0xA4u) == high)) {
                if (low == 0xFFFFFFFFu && high == 0xFFFFFFFFu) {
                    call(rt, ctx, 0x08B308FCu, {self, third + 0xCu, second - 0xCu, third + 0xCu, 1u, 1u});
                } else {
                    put(rt, frame.at(0u), 1u);
                    put(rt, frame.at(4u), 0u);
                    call(rt, ctx, 0x08B30660u,
                         {self, third + 0xCu, low, high, third + 0xCu, second - 0xCu, command, 1u});
                }
            }
        }
        if (command - 3u < 11u) special = true;
    }
    bool handled = false;
    if (special) {
        switch (command - 3u) {
        case 0u: {
            const u32 record = word(rt, message + 0x14u);
            put(rt, request, word(rt, record));
            put(rt, request + 4u, word(rt, record + 4u));
            put(rt, request + 0xA0u, word(rt, record + 8u));
            put(rt, request + 0xA4u, word(rt, record + 0xCu));
            call(rt, ctx, 0x08B79A88u, {frame.at(0xE0u), record + 0x10u, word(rt, record + 4u)});
            put(rt, request + 8u, word(rt, message + 8u));
            put(rt, request + 0xCu, word(rt, message + 0xCu));
            call(rt, ctx, 0x08B2F950u, {self, request});
            handled = true;
            break;
        }
        case 1u:
            call(rt, ctx, 0x08B2FAD0u, {self, word(rt, message + 0x14u), word(rt, message + 0x10u)});
            handled = true;
            break;
        case 2u:
            if (u8_at(rt, self + 5u) == 0u) {
                const u32 pair = word(rt, message + 0x14u);
                put(rt, self + 0x9638u, word(rt, pair));
                put(rt, self + 0x963Cu, word(rt, pair + 4u));
            }
            handled = true;
            break;
        case 9u:
        case 10u: {
            const u32 key_low = word(rt, message + 8u);
            const u32 key_high = word(rt, message + 0xCu);
            for (u32 index = 0u; index != 16u; ++index) {
                const u32 entry = self + 0x95B8u + index * 8u;
                if (word(rt, entry) != key_low) continue;
                if (word(rt, entry + 4u) == key_high) {
                    put(rt, entry, 0u);
                    put(rt, entry + 4u, 0u);
                    break;
                }
            }
            call(rt, ctx, guest::heap_unlock, {lock});
            return;
        }
        default:
            break;
        }
    }
    if (!handled) call(rt, ctx, word(rt, self + 0x14u), {message, word(rt, self + 0x18u)});
    call(rt, ctx, guest::heap_unlock, {lock});
}

// Fills the record at a0: a1 kind (half), a2 name (may be null), a3 data to copy (null: zeroed), t0 data size, t1 word,
// t2 / t3 bytes; on the stack a half, a byte, a signed half and the heap the two data blocks come from.
void func_08B3E45C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    const u32 name = argument(ctx, 2);
    const u32 data = argument(ctx, 3);
    const u32 size = argument(ctx, 4);
    const u32 field_10 = argument(ctx, 5);
    const u32 field_14 = argument(ctx, 6) & 0xFFu;
    const u32 field_15 = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 field_28 = static_cast<u32>(s16_at(rt, frame.at(0x48u)));
    const u32 heap = word(rt, frame.at(0x4Cu));
    const u32 field_8 = u8_at(rt, frame.at(0x44u));
    const u32 field_16 = u16_at(rt, frame.at(0x40u));
    call(rt, ctx, 0x08B3E280u, {object});
    put16(rt, object, kind);
    put8(rt, object + 8u, field_8);
    put(rt, object + 0xCu, size);
    const u32 block = call(rt, ctx, 0x08B2CB18u, {heap, size, 0x10u});
    put(rt, object + 4u, block);
    if (data != 0u) {
        call(rt, ctx, guest::memcpy, {block, data, word(rt, object + 0xCu)});
    } else {
        call(rt, ctx, guest::memset, {block, 0u, word(rt, object + 0xCu)});
    }
    put(rt, object + 0x10u, field_10);
    const u32 second_size = word(rt, object + 0xCu);
    put8(rt, object + 0x14u, field_14);
    put16(rt, object + 0x16u, field_16);
    put8(rt, object + 0x15u, field_15);
    put16(rt, object + 0x28u, field_28);
    const u32 second_block = call(rt, ctx, 0x08B2CB18u, {heap, second_size, 0x10u});
    const u32 length = word(rt, object + 0xCu);
    put(rt, object + 0x58u, second_block);
    call(rt, ctx, guest::memset, {second_block, 0u, length});
    if (name != 0u) call(rt, ctx, 0x08B7C830u, {object + 0x34u, name, 0x20u});
    put(rt, object + 0x5Cu, heap);
}

} // namespace st_08B07FB4_r66
} // namespace gt::game

GT_DECOMP(0x08B07FB4u, gt::game::st_08B07FB4_r66::func_08B07FB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B14724u, gt::game::st_08B07FB4_r66::func_08B14724, gt::ReturnKind::Word);
GT_DECOMP(0x08B30A6Cu, gt::game::st_08B07FB4_r66::func_08B30A6C, gt::ReturnKind::Word);
GT_DECOMP(0x08B3E45Cu, gt::game::st_08B07FB4_r66::func_08B3E45C, gt::ReturnKind::Word);
