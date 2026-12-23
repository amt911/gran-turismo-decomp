// Structured rewrites of functions from 08AE9CD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AE9CD8 {

using namespace gt::game::structured;

// (group, index, column, key, sub, t1, t2, flag): finds (0x08AE991C when sub and flag == 0 and key >= 0, else 0x08AE9798) and fills
// the 56-byte table entry (pointer at 0x08D40A3C) for the header at 0x08D40AC4 + (group*32 + column)*16; -1 when the index is negative.
void func_08AE9CD8(Runtime &rt, AllegrexContext &ctx) {
    const u32 group = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    const u32 sub_id = argument(ctx, 4);
    const u32 extra5 = argument(ctx, 5);
    const u32 extra6 = argument(ctx, 6);
    const u32 flag = argument(ctx, 7);
    GuestFrame frame(ctx, 0x30u);
    const u32 header = ((group * 32u) + column) * 16u + 0x08D40AC4u;
    u32 sub = sub_id;
    if (flag != 0u || signed_of(key) < 0) sub = 0u;
    u32 found;
    if (sub != 0u) {
        found = call(rt, ctx, 0x08AE991Cu, {header, key, sub, extra5, extra6});
    } else {
        found = call(rt, ctx, 0x08AE9798u, {header, key, column, extra5, extra6});
    }
    if (signed_of(found) < 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 table = word(rt, 0x08D40A3Cu);
    u32 entry = table + (found * 8u - found) * 8u;
    const u32 id = word(rt, entry);
    if (signed_of(word(rt, header + 4u)) < signed_of(id + 1u)) put(rt, header + 0xCu, word(rt, header));
    else put(rt, header + 0xCu, id + 1u);
    u32 flags = u8_at(rt, entry + 4u);
    u32 merged = flags | 1u;
    if ((flags & 1u) != 0u) {
        const u32 function = word(rt, entry + 0x10u);
        if (function != 0u) {
            s32 replacement = -1;
            if (sub != 0u) replacement = signed_of(call(rt, ctx, 0x08AE9798u, {header, key}));
            call_pointer(rt, ctx, function, {word(rt, entry), word(rt, entry + 0x14u), replacement >= 0 ? 1u : 0u});
            if (replacement >= 0) entry = word(rt, 0x08D40A3Cu) + (static_cast<u32>(replacement) * 8u - static_cast<u32>(replacement)) * 8u;
            flags = u8_at(rt, entry + 4u);
            merged = flags | 1u;
        }
    }
    put8(rt, entry + 4u, merged);
    put(rt, entry + 0x28u, 0u);
    put(rt, entry + 0x2Cu, 0u);
    put(rt, entry + 0x30u, 0u);
    put(rt, entry + 0x34u, 0u);
    put16(rt, entry + 6u, key);
    put(rt, entry + 8u, sub);
    put(rt, entry + 0x18u, group);
    put16(rt, entry + 0x20u, index);
    put16(rt, entry + 0x22u, flag);
    put(rt, entry + 0xCu, 0u);
    put(rt, entry + 0x10u, 0u);
    put(rt, entry + 0x14u, 0u);
    give(ctx, word(rt, entry));
}

// (self, object): lets the object's virtual +0xC fill a 0x20-byte buffer and run 0x08B507B8 on it, calls its virtual +0x10 for a float,
// copies eight floats from frame +0x40 to frame +0, runs 0x08B4A6A0 and 0x08B4A8D4, and stores frame +0x10..+0x18 into self. v0 = self.
void func_08AF4CEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x70u);
    const u32 buffer = frame.at(0x20u);
    call_virtual(rt, ctx, object, 0xCu, {buffer});
    call(rt, ctx, 0x08B507B8u, {buffer});
    const u32 method = word(rt, word(rt, object) + 0x10u);
    const float amount = call_float(rt, ctx, method, {object});
    for (u32 pair = 0u; pair < 4u; ++pair) {
        const float second = float_at(rt, frame.at(0x44u + 8u * pair));
        const float first = float_at(rt, frame.at(0x40u + 8u * pair));
        put_float(rt, frame.at(4u + 8u * pair), second);
        put_float(rt, frame.at(8u * pair), first);
    }
    call(rt, ctx, 0x08B4A6A0u, {frame.at(0u)}, {amount});
    call(rt, ctx, 0x08B4A8D4u, {frame.at(0x10u), frame.at(0x10u), frame.at(0u)});
    const float z = float_at(rt, frame.at(0x18u));
    const float x = float_at(rt, frame.at(0x10u));
    const float y = float_at(rt, frame.at(0x14u));
    put_float(rt, self + 8u, z);
    give(ctx, self);
    put_float(rt, self + 4u, y);
    put_float(rt, self, x);
}

// (owner, object, flag): calls 0x08B5240C(object, row->word1C, entry->word8, row) with the row picked by the signed halfword at
// object+0x8E and the entry by the one at object+0x8A; then tail-calls 0x08B52560(object, 8, flag) when flag is non-negative.
void func_08AF6D2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 row_offset = static_cast<u32>(s16_at(rt, object + 0x8Eu)) * 32u;
        const u32 rows = word(rt, owner + 0x1Cu);
        const s32 index = s16_at(rt, object + 0x8Au);
        const u32 row = rows + row_offset;
        u32 entry_value = 0u;
        u32 leftover = row_offset;
        if (index >= 0) {
            leftover = static_cast<u32>(index) * 16u;
            if (u16_at(rt, owner + 0x26u) != 0u) {
                const u32 entry = static_cast<u32>(index) * 12u + word(rt, owner + 0x2Cu);
                leftover = entry;
                entry_value = word(rt, entry + 8u);
            }
        }
        give(ctx, leftover);
        call(rt, ctx, 0x08B5240Cu, {object, word(rt, row + 0x1Cu), entry_value, row});
    }
    if (signed_of(flag) >= 0) tail_call(ctx, 0x08B52560u, {object, 8u, flag});
}

// (self, index): walks the count at self+0x14 entries of the table at self+0x18 (stride 0x98) against the halfwords of the list at
// self+0x30 starting after index*count, rewrites each mismatching +0x8A halfword and calls 0x08AF6D2C(self, entry, -1).
void func_08AF6DCC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = word(rt, self + 0x30u);
    if (list == 0u) return;
    if (signed_of(index) >= signed_of(u16_at(rt, list))) {
        give(ctx, 0u);
        return;
    }
    u32 count = u16_at(rt, self + 0x14u);
    const u32 start = list + (index * count) * 2u;
    if (signed_of(count) <= 0) {
        give(ctx, start);
        return;
    }
    u32 cursor = start + 2u;
    u32 offset = 0u;
    for (s32 step = 1;; ++step) {
        const u32 entries = word(rt, self + 0x18u);
        const s32 expected = s16_at(rt, cursor);
        const u32 entry = entries + offset;
        const s32 stored = s16_at(rt, entry + 0x8Au);
        cursor += 2u;
        offset += 0x98u;
        if (stored != expected) {
            put16(rt, entry + 0x8Au, static_cast<u32>(expected));
            give(ctx, entry);
            call(rt, ctx, 0x08AF6D2Cu, {self, entry, 0xFFFFFFFFu, static_cast<u32>(expected), count});
            count = u16_at(rt, self + 0x14u);
        }
        if (step >= signed_of(count)) break;
    }
    give(ctx, 0u);
}

// (self): when word(self + 0x2C) is set, calls 0x08C3FFD4 on its record at u16_at(self + 0x26)*12 and stores the result at frame
// +0x18..+0x24; then calls 0x08C3FF20(base, base + u16_at(self + 0x16)*32, {0x08AF7320, 0}) and stores 0x54585333 at self.
void func_08AF7504(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 object = word(rt, self + 0x2Cu);
    if (object != 0u) {
        const u32 index = u16_at(rt, self + 0x26u);
        put(rt, frame.at(0x10u), 0x08AF7420u);
        put(rt, frame.at(0x14u), 0u);
        give_pair(ctx, index * 4u, 0x08AF7420u);
        const u64 result = call_wide(rt, ctx, 0x08C3FFD4u, {object, object + index * 12u, frame.at(0x10u)});
        const u32 low = static_cast<u32>(result), high = static_cast<u32>(result >> 32);
        put(rt, frame.at(0x18u), low);
        put(rt, frame.at(0x1Cu), high);
        put(rt, frame.at(0x20u), low);
        put(rt, frame.at(0x24u), high);
    }
    const u32 count = u16_at(rt, self + 0x16u);
    const u32 base = word(rt, self + 0x1Cu);
    put(rt, frame.at(0u), 0x08AF7320u);
    put(rt, frame.at(4u), 0u);
    give(ctx, 0x08AF7320u);
    call(rt, ctx, 0x08C3FF20u, {base, base + count * 32u, frame.at(0u)});
    put(rt, self, 0x54585333u);
}

// (object, value, selector, index, extra): checks index < u16_at(object + 0x10) and the state bits 0/1 of the 0x30-byte entry.
// Selector 0 with entry byte +0x13 set calls 0x08AFCC0C; a non-zero selector stores value in the frame and calls 0x08C44434.
void func_08AFA208(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 selector = argument(ctx, 2) & 0xFFu;
    const u32 index = argument(ctx, 3);
    const u32 extra = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    if (index >= u16_at(rt, object + 0x10u)) {
        give(ctx, 0u);
        return;
    }
    const u32 entry = word(rt, object + 0x30u) + index * 0x30u;
    const u32 state = u16_at(rt, entry + 0x2Eu);
    const u32 first_bit = state & 0x1u;
    const u32 second_bit = bit_field(state, 1u, 1u);
    if (first_bit == 0u && second_bit == 0u) {
        give(ctx, first_bit);
        return;
    }
    const u32 byte13 = u8_at(rt, entry + 0x13u);
    give(ctx, first_bit);
    if (selector == 0u) {
        if (byte13 == 0u) return;
        const u32 data = word(rt, entry + 0x14u);
        const u32 limit = first_bit != 0u ? u8_at(rt, entry + 0x10u) : 0xFFFFFFFFu;
        call(rt, ctx, 0x08AFCC0Cu, {value, data, byte13, limit, second_bit, object, extra, value});
        return;
    }
    put(rt, frame.at(0u), value);
    call(rt, ctx, 0x08C44434u, {object, frame.at(0u), index, extra, 5u, object, extra, value});
}

} // namespace st_08AE9CD8
} // namespace gt::game

GT_DECOMP(0x08AE9CD8u, gt::game::st_08AE9CD8::func_08AE9CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08AF4CECu, gt::game::st_08AE9CD8::func_08AF4CEC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF6D2Cu, gt::game::st_08AE9CD8::func_08AF6D2C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF6DCCu, gt::game::st_08AE9CD8::func_08AF6DCC, gt::ReturnKind::Word);
GT_DECOMP(0x08AF7504u, gt::game::st_08AE9CD8::func_08AF7504, gt::ReturnKind::Word);
GT_DECOMP(0x08AFA208u, gt::game::st_08AE9CD8::func_08AFA208, gt::ReturnKind::Word);
