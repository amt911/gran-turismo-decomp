// Functions that share the helpers of this file.
#include "gt/functions/0886.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void copy4(Runtime &rt, u32 to, u32 from) {
    for (u32 i = 0u; i < 4u; ++i) put(rt, to + 4u * i, word(rt, from + 4u * i));
}

u32 insert_bits(u32 target, u32 value, unsigned position, unsigned size) {
    const u32 mask = ((1u << size) - 1u) << position;
    return (target & ~mask) | ((value << position) & mask);
}

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

u32 row_of(Game &game, u32 object, u32 index) {
    return call_virtual(game, object, 0xC4u, {object, 0u, index}).v0;
}

void fill_halfwords(Game &game, u32 object, u32 fields, u32 table, u32 slot) {
    for (u32 i = 0u; i < 18u; ++i) {
        const u32 entry = word(game, table + 4u * i);
        if (entry == 0u) return;
        if (s8_at(game, entry) == 0) return;
        put16(game, fields + 2u + 2u * i, call_virtual(game, object, slot, {object, entry}).v0);
    }
}

bool key_less(Runtime &rt, u32 left, u32 right) {
    const u32 left_flag = u8_at(rt, left);
    const u32 right_flag = u8_at(rt, right);
    if (left_flag == 0u && right_flag != 0u) return true;
    if (left_flag != 0u && right_flag == 0u) return false;
    const s32 left_length = static_cast<s32>(word(rt, left + 8u));
    const s32 right_length = static_cast<s32>(word(rt, right + 8u));
    if (left_length != right_length) return left_length < right_length;
    if (left_length <= 0) return false;
    const u32 left_data = word(rt, left + 4u);
    const u32 right_data = word(rt, right + 4u);
    for (s32 i = 0; i < left_length; ++i) {
        const u32 a = u8_at(rt, left_data + static_cast<u32>(i));
        const u32 b = u8_at(rt, right_data + static_cast<u32>(i));
        if (a < b) return true;
        if (b < a) return false;
    }
    return false;
}

void copy_words(Runtime &rt, u32 to, u32 from, u32 bytes) {
    for (u32 offset = 0u; offset < bytes; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

u32 copy_comparator(Game &game, u32 to, u32 from, u32 tag) {
    u32 result = 0u;
    put(game, to, word(game, from));
    for (u32 offset = 0x04u; offset <= 0x0Cu; offset += 4u) put(game, to + offset, word(game, from + offset));
    put8(game, to + 0x10u, u8_at(game, from + 0x10u));
    put8(game, to + 0x11u, u8_at(game, from + 0x11u));
    for (u32 offset = 0x14u; offset <= 0x38u; offset += 4u) put(game, to + offset, word(game, from + offset));
    const u32 begin = word(game, from + 0x3Cu);
    const u32 end = word(game, from + 0x40u);
    const u32 bytes = (end - begin) & 0xFFFFFFF0u;  // `ins game.rt, zero, 0, 4`
    put(game, to + 0x3Cu, 0u);
    put(game, to + 0x40u, 0u);
    put(game, to + 0x44u, 0u);
    const u32 storage = func_08A5BC20(game, bytes, 4u);
    put(game, to + 0x44u, storage + bytes);
    put(game, to + 0x3Cu, storage);
    put(game, to + 0x40u, storage);
    put(game, to + 0x40u, (result = func_08C15F9C(game, begin, end, storage)));
    put(game, to + 0x48u, word(game, from + 0x48u));
    return result;
}

void destroy_comparator(Game &game, u32 object, u32 tag) {
    func_08BF5B28(game, word(game, object + 0x3Cu), word(game, object + 0x40u));
    const u32 begin = word(game, object + 0x3Cu);
    if (begin == 0u) return;
    func_08A5BC54(game, begin);
}

u32 pool_row(Game &game, u32 key_slot, u32 size) {
    const u32 registry = func_08BB1F48(game);
    put(game, key_slot, size);
    u32 row = word(game, registry + 0x34u);
    if (row == 0u || word(game, row + 0x10u) != size) {
        row = word(game, func_08BB1D0C(game, word(game, registry + 0x24u), word(game, registry + 0x28u), key_slot, 0x08BB1B40u));
        put(game, registry + 0x34u, row);
    }
    return row;
}

u32 pool_push(Runtime &rt, u32 row, u32 item) {
    const u32 count = word(rt, row + 0x1Cu);
    const u32 head = word(rt, row + 0xCu);
    put(rt, row + 0x1Cu, count - 1u);
    put(rt, item, head);
    put(rt, row + 0xCu, item);
    return count - 1u;
}

u32 release_counted(Game &game, u32 key_slot, u32 node) {
    const u32 count = word(game, node + 0x10u) - 1u;
    put(game, node + 0x10u, count);
    if (count != 0u) return count;
    const u32 payload = word(game, node + 0xCu);
    const u32 payload_row = pool_row(game, key_slot, 4u);
    if (payload != 0u) (void)pool_push(game, payload_row, payload);
    put(game, node + 0xCu, 0u);
    func_08BB1FF0(game, node);
    const u32 node_row = pool_row(game, key_slot, 0x14u);
    return pool_push(game, node_row, node);
}

void pool_setup(Game &game) {
    constexpr u32 state = 0x08D75F5Cu;
    constexpr u32 guard = 0x08D75F50u;
    if (s8_at(game, guard) != 0) return;
    if (static_cast<u32>(func_08B6441C(game, guard)) == 0u) return;
    put(game, state + 0x18u, 0x1001u);
    put(game, state, 0u);
    put(game, state + 4u, 0u);
    put(game, state + 8u, 0u);
    put(game, state + 0x14u, 0x08D75F68u);
    put(game, state + 0x1Cu, 0u);
    put(game, state + 0x20u, 0u);
    put(game, state + 0x24u, 0u);
    put(game, state + 0xCu, 0x08D75F68u);
    put(game, state + 0x10u, 0u);
    func_08B64494(game, guard);
    func_08B77B1C(game, 0x088B8234u);
}

void pool_release(Runtime &rt, u32 block) {
    constexpr u32 state = 0x08D75F5Cu;
    u32 at = word(rt, state + 0x14u);
    for (;;) {
        const bool below = at < block;
        const u32 next = word(rt, at);
        if (below && block < next) break;
        if (at < next) {
            at = next;
            continue;
        }
        if (below || block < next) break;
        at = next;
    }
    put(rt, state + 0x20u, word(rt, state + 0x20u) - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 after = word(rt, at);
    if (block + (size << 3u) != after) {
        put(rt, block, after);
    } else {
        put(rt, block + 4u, size + word(rt, after + 4u));
        put(rt, block, word(rt, after));
    }
    const u32 at_size = word(rt, at + 4u);
    if (block != at + (at_size << 3u)) {
        put(rt, at, block);
    } else {
        put(rt, at + 4u, at_size + word(rt, block + 4u));
        put(rt, at, word(rt, block));
    }
    put(rt, state + 0x14u, at);
}

} // namespace

// 0x0888329C (self = a0, resource = a1). A null a1 returns at once (v0 untouched). Otherwise func_0886F8D4(resource) answers
// an object, and a null answer returns too (v0 = 0). In this build both func_0886F8D4 and func_0886F8DC are `jr ra; move v0,
// zero` stubs, so the body below never runs; it is still the original's, and a mod that fills the stubs would exercise it.
// The 19 words at 0x08C899B4 (four quads, then three words) go to the frame; the index picks a 0x26-byte record at
// self + 0x1710 whose byte +0xC gates the one-time halfword fill above (the object's slot 0x40 > 0 selects slot 0x54, else
// slot 0x44 > 0 selects slot 0x60). The record's halfword indices are then read through slot 0xC4 (four floats each):
// +0xE / +0x10 / +0x12 are three axes (the second and third normalised, then crossed), +0x1A / +0x1C / +0x1E a position
// (the cross of the second and third goes to self + 0xC3C, the position's w into self + 0xC90), +0x20 the minimum and
// maximum of the second and third components at self + 0xC6C..0xC80, +0x22 a count in bits 10-13 of self + 0x16C0,
// +0x24 a four-float block at self + 0xCD0, and +0xA / +0x12 (stepping two bytes per wheel) four wheel bases that fill
// self + 0x1060 / 0x1074 and 0xDA8. v0 = self's flag word +0x16E0 with bits 0x1C set.
GT_FUNCTION(0x0888329Cu, func_0888329C, Void, (Game &game, u32 self, u32 resource)) {
    Frame frame(game, 0x160u);
    if (resource == 0u) return;
    const u32 object = func_0886F8D4(game);
    if (object == 0u) return;
    for (u32 i = 0u; i < 0x40u; i += 4u) put(game, frame.at(0xD0u + i), word(game, 0x08C899B4u + i));
    for (u32 i = 0u; i < 3u; ++i) {
        put(game, frame.at(0xD0u + 0x40u + 4u * i), word(game, 0x08C899B4u + 0x40u + 4u * i));
    }
    u32 index = func_0886F8DC(game);
    const u32 record = self + index * 38u + 0x1710u;
    if (u8_at(game, record + 0xCu) == 0u) {
        index = func_0886F8DC(game);
        const u32 again = self + index * 38u + 0x1710u;
        if (u8_at(game, again + 0xCu) == 0u) {
            put8(game, again + 0xCu, 1u);
            // a1 is still the table's word +0x44 (the copy loop's last load): the stub func_0886F8DC does not write it.
            const u32 leftover = word(game, 0x08C899B4u + 0x44u);
            if (static_cast<s32>(call_virtual(game, object, 0x40u, {object, leftover}).v0) > 0) {
                fill_halfwords(game, object, again + 0xCu, frame.at(0xD0u), 0x54u);
            } else if (static_cast<s32>(call_virtual(game, object, 0x44u, {object, leftover}).v0) > 0) {
                fill_halfwords(game, object, again + 0xCu, frame.at(0xD0u), 0x60u);
            }
        }
    }
    // s2 = the record's field pointer, which the wheels loop later steps by two bytes.
    u32 fields = record + 0xCu;
    copy4(game, frame.at(0x40u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 2u)))));
    copy4(game, frame.at(0x30u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 4u)))));
    copy4(game, frame.at(0x20u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 6u)))));
    put_float(game, frame.at(0x4Cu), 1.0f);   // the first row's w
    put_float(game, frame.at(0x3Cu), 0.0f);   // the second row's w, out of its length
    const float first_length = std::sqrt(func_08B4A744(game, frame.at(0x30u)));
    func_08B4A6A0(game, frame.at(0x30u), 1.0f / first_length);
    put_float(game, frame.at(0x2Cu), 0.0f);   // the third row's w, out of its length
    const float second_length = std::sqrt(func_08B4A744(game, frame.at(0x20u)));
    func_08B4A6A0(game, frame.at(0x20u), 1.0f / second_length);
    func_08B4A82C(game, frame.at(0u), frame.at(0x20u), frame.at(0x30u));
    // The 4x4 at +0x50: the cross, then the second, third and first axes as rows.
    put_float(game, frame.at(0x50u), float_at(game, frame.at(0u)));
    put_float(game, frame.at(0x54u), float_at(game, frame.at(4u)));
    put_float(game, frame.at(0x58u), float_at(game, frame.at(8u)));
    put_float(game, frame.at(0x5Cu), 0.0f);
    copy4(game, frame.at(0x60u), frame.at(0x20u));
    copy4(game, frame.at(0x70u), frame.at(0x30u));
    copy4(game, frame.at(0x80u), frame.at(0x40u));
    copy4(game, frame.at(0x10u), frame.at(0u));
    put_float(game, frame.at(0x1Cu), 0.0f);
    func_08BA53CC(game, self + 0xC18u, frame.at(0x50u));
    func_08B4F5E0(game, self + 0xC08u, frame.at(0x50u));
    put(game, self + 0x16E0u, word(game, self + 0x16E0u) | 3u);
    // The position: three rows of slot 0xC4, the first axis' w forced to 1 and the second's to 0 for the lengths.
    if (s16_at(game, (fields + 0x1Au)) >= 0) {
        copy4(game, frame.at(0u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x1Au)))));
        copy4(game, frame.at(0x10u), row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x1Cu)))));
        const u32 third = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x1Eu))));
        put_float(game, frame.at(0x20u), float_at(game, third));
        put_float(game, frame.at(0x24u), float_at(game, third + 4u));
        put_float(game, frame.at(0x28u), float_at(game, third + 8u));
        put_float(game, frame.at(0x2Cu), float_at(game, third + 0xCu));
        put_float(game, self + 0xC90u, float_at(game, frame.at(0xCu)) + 1.0f);
        put_float(game, frame.at(0xCu), 1.0f);
        put_float(game, frame.at(0x1Cu), 0.0f);
        const float third_length = std::sqrt(func_08B4A744(game, frame.at(0x10u)));
        func_08B4A6A0(game, frame.at(0x10u), 1.0f / third_length);
        put_float(game, frame.at(0x2Cu), 0.0f);
        const float fourth_length = std::sqrt(func_08B4A744(game, frame.at(0x20u)));
        func_08B4A6A0(game, frame.at(0x20u), 1.0f / fourth_length);
        func_08B4A82C(game, frame.at(0x50u), frame.at(0x20u), frame.at(0x10u));
        // The 4x4 at +0x90: that cross, then the second axis, the first and the position row.
        put_float(game, frame.at(0xA0u), float_at(game, frame.at(0x20u)));
        put_float(game, frame.at(0xA4u), float_at(game, frame.at(0x24u)));
        put_float(game, frame.at(0xA8u), float_at(game, frame.at(0x28u)));
        put_float(game, frame.at(0xB0u), float_at(game, frame.at(0x10u)));
        put_float(game, frame.at(0xACu), float_at(game, frame.at(0x2Cu)));
        put_float(game, frame.at(0xB8u), float_at(game, frame.at(0x18u)));
        put_float(game, frame.at(0xB4u), float_at(game, frame.at(0x14u)));
        put_float(game, frame.at(0xC0u), float_at(game, frame.at(0u)));
        put_float(game, frame.at(0x90u), float_at(game, frame.at(0x50u)));
        put_float(game, frame.at(0xBCu), float_at(game, frame.at(0x1Cu)));
        put_float(game, frame.at(0xC8u), float_at(game, frame.at(8u)));
        put_float(game, frame.at(0x94u), float_at(game, frame.at(0x54u)));
        put_float(game, frame.at(0xC4u), float_at(game, frame.at(4u)));
        put_float(game, frame.at(0x40u), float_at(game, frame.at(0x50u)));
        put_float(game, frame.at(0x44u), float_at(game, frame.at(0x54u)));
        put_float(game, frame.at(0x98u), float_at(game, frame.at(0x58u)));
        put_float(game, frame.at(0x48u), float_at(game, frame.at(0x58u)));
        put_float(game, frame.at(0x4Cu), 0.0f);
        put_float(game, frame.at(0x9Cu), 0.0f);
        put_float(game, frame.at(0xCCu), float_at(game, frame.at(0xCu)));
        func_088822CC(game, frame.at(0x30u), frame.at(0x90u));
        const u32 tag_block = self + 0xC3Cu;
        put_float(game, tag_block, float_at(game, frame.at(0x30u)));
        put_float(game, tag_block + 0xCu, float_at(game, frame.at(0x3Cu)));
        put_float(game, tag_block + 4u, float_at(game, frame.at(0x34u)));
        put_float(game, tag_block + 8u, float_at(game, frame.at(0x38u)));
        put(game, self + 0x16E0u, word(game, self + 0x16E0u) | 0x40u);
    }
    // +8: the first two components scaled by pi/180 into self + 0xC60 / 0xC68 (the raw ones stay on the frame).
    if (s16_at(game, (fields + 8u)) >= 0) {
        const u32 row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 8u))));
        const float degrees = std::bit_cast<float>(0x3C8EFA35u);
        put_float(game, frame.at(0x50u), float_at(game, row));
        put_float(game, self + 0xC60u, float_at(game, row) * degrees);
        put_float(game, frame.at(0x54u), float_at(game, row + 4u));
        put_float(game, self + 0xC68u, float_at(game, row + 4u) * degrees);
        put_float(game, frame.at(0x58u), float_at(game, row + 8u));
        put_float(game, frame.at(0x5Cu), float_at(game, row + 0xCu));
        put(game, self + 0x16E0u, word(game, self + 0x16E0u) | 0x2000u);
    }
    // +0x20: the second and third components clamped below at zero into self + 0xC7C / 0xC80, the first into +0xC6C/0xC70.
    if (s16_at(game, (fields + 0x20u)) >= 0) {
        const u32 row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x20u))));
        const float x = float_at(game, row);
        put_float(game, frame.at(0x50u), x);
        const float y = float_at(game, row + 4u);
        put_float(game, frame.at(0x54u), y);
        const float z = float_at(game, row + 8u);
        put_float(game, frame.at(0x58u), z);
        const float w = float_at(game, row + 0xCu);
        put_float(game, self + 0xC70u, x);
        put_float(game, frame.at(0x5Cu), w);
        put_float(game, self + 0xC6Cu, x);
        put_float(game, self + 0xC7Cu, 0.0f < y ? y : 0.0f);
        put_float(game, self + 0xC80u, 0.0f < z ? z : 0.0f);
        put_float(game, self + 0xC88u, w);
        put(game, self + 0x16E0u, word(game, self + 0x16E0u) | 0x780u);
    }
    // +0x22: the second component rounded into bits 10-13 of self + 0x16C0, the first into self + 0xC8C.
    if (s16_at(game, (fields + 0x22u)) >= 0) {
        const u32 row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x22u))));
        const float x = float_at(game, row);
        const float y = float_at(game, row + 4u);
        put_float(game, frame.at(0x50u), x);
        put_float(game, frame.at(0x54u), y);
        put_float(game, frame.at(0x58u), float_at(game, row + 8u));
        const s32 rounded = trunc_w_s(y + 0.5f);
        put_float(game, self + 0xC8Cu, x);
        put(game, self + 0x16C0u, insert_bits(word(game, self + 0x16C0u), static_cast<u32>(rounded), 10u, 4u));
        put_float(game, frame.at(0x5Cu), float_at(game, row + 0xCu));
        put(game, self + 0x16E0u, word(game, self + 0x16E0u) | 0x1800u);
    }
    // +0x24: four floats into self + 0xCD0.
    if (s16_at(game, (fields + 0x24u)) >= 0) {
        const u32 row = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x24u))));
        const u32 block = self + 0xCD0u;
        put_float(game, block, float_at(game, row));
        put_float(game, block + 4u, float_at(game, row + 4u));
        put_float(game, block + 8u, float_at(game, row + 8u));
        put_float(game, block + 0xCu, float_at(game, row + 0xCu));
        put(game, self + 0x16E0u, word(game, self + 0x16E0u) | 0x4000u);
    }
    // Four wheels: indices +0xA and +0x12 of the record (two bytes further every wheel) are the wheel basis and its
    // reference point; func_08BA5174 stores the basis at self + 0x1074 + 0x24i, the reference row stays on the frame.
    const float degrees = std::bit_cast<float>(0x3C8EFA35u);
    for (u32 wheel = 0u; wheel < 4u; ++wheel) {
        const u32 basis = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0xAu))));
        copy4(game, frame.at(0x50u), basis);
        const u32 reference = row_of(game, object, static_cast<u32>(s16_at(game, (fields + 0x12u))));
        fields += 2u;
        copy4(game, frame.at(0x40u), reference);
        put_float(game, frame.at(0x4Cu), float_at(game, reference + 0xCu));
        func_08BA5174(game, self + 0x1074u + 0x24u * wheel, frame.at(0x50u));
        const float x = float_at(game, frame.at(0x40u));
        const float y = float_at(game, frame.at(0x44u));
        const float z = float_at(game, frame.at(0x48u));
        const float angle = func_08B6728C(game, float_at(game, self + 0x16FCu + 4u * wheel) +
                                           ((x + float_at(game, self + 0x170Cu + 4u * wheel)) * 0.5f) *
                                               float_at(game, self + 0x16F8u), 360.0f);
        put_float(game, self + 0x16FCu + 4u * wheel, angle);
        put_float(game, self + 0x170Cu + 4u * wheel, x);
        put_float(game, self + 0x1060u + 0x24u * wheel, angle * degrees);
        put_float(game, self + 0x1068u + 0x24u * wheel, y * degrees);
        put_float(game, self + 0x1064u + 0x24u * wheel, z * degrees);
        put_float(game, self + 0x106Cu + 0x24u * wheel, x * degrees);
        put_float(game, self + 0xDA8u + 0xB8u * wheel, x * degrees);
        put_float(game, frame.at(0x40u), angle);
    }
    const u32 flags = word(game, self + 0x16E0u) | 0x1Cu;
    put(game, self + 0x16E0u, flags);
}

// 0x08BB43C8 (vector = a0, position = a1, value = a2): inserts *value (a counted pointer, `value` points at the slot holding
// it) into the vector of counted pointers before `position`.
// With room (end != capacity) the last element is copied to [end] and end grows by one word (a null end sets it to 4), the
// bits are shifted right from the last element down to position + 1 — each step increments the moved node's count and
// releases the overwritten one (the loop runs ((end - 8) - position) / 4 times) — then the node's count is taken for the new
// slot, the old element at `position` released and the later reference of the inserted value dropped again.
// Without room: the capacity is 0x3FFFFFFF-reported (func_08B5ADDC(0x08CA0A48)) first, otherwise 1 element for an empty
// vector, twice the size when that did not overflow, the maximum when it did; the buffer comes from the block pool
// (func_08BB6964, the allocate body the original inlines), the head [begin, position) is copied with counts taken, the new
// element stored, the tail [position, end) copied behind it, the old range released (func_08BB24B0) and the old buffer given
// back to the pool (set up on first use). v0 = the new end of storage, or the leftover the original's last step leaves.
GT_FUNCTION(0x08BB43C8u, func_08BB43C8, Void, (Game &game, u32 vector, u32 position, u32 value)) {
    Frame frame(game, 0x50u);
    const u32 key_slot = frame.at(4u);
    const u32 bytes_slot = frame.at(0x10u);
    const u32 end = word(game, vector + 4u);
    u32 result = word(game, vector + 8u);
    if (end == result) {
        u32 size = static_cast<u32>(static_cast<s32>(end - word(game, vector)) >> 2);
        if (size == 0x3FFFFFFFu) size = static_cast<u32>(func_08B5ADDC(game, 0x08CA0A48u));
        u32 bytes;
        if (size == 0u) {
            bytes = 4u;
        } else {
            const u32 doubled = size << 1u;
            bytes = doubled < size ? 0xFFFFFFFCu : doubled << 2u;
        }
        put(game, bytes_slot, bytes);
        const u32 fresh = func_08BB6964(game, bytes);
        const u32 cursor = func_08BB2620(game, word(game, vector), position, fresh);
        if (cursor != 0u) {
            const u32 item = word(game, value);
            put(game, cursor, item);
            if (item != 0u) put(game, item + 0x10u, word(game, item + 0x10u) + 1u);
        }
        const u32 new_end = func_08BB2620(game, position, end, cursor + 4u);
        func_08BB24B0(game, word(game, vector), end);
        const u32 old = word(game, vector);
        if (old != 0u) {
            pool_setup(game);
            pool_release(game, old - 8u);
        }
        put(game, vector + 4u, new_end);
        result = fresh + bytes;
        put(game, vector + 8u, result);
        put(game, vector, fresh);
        return;
    }
    if (end == 0u) {
        put(game, vector + 4u, 4u);
    } else {
        const u32 last = word(game, end - 4u);
        put(game, end, last);
        if (last != 0u) {
            result = word(game, last + 0x10u) + 1u;
            put(game, last + 0x10u, result);
        }
        put(game, vector + 4u, end + 4u);
    }
    const u32 item = word(game, value);
    if (item != 0u) {
        result = word(game, item + 0x10u) + 1u;
        put(game, item + 0x10u, result);
    }
    const u32 new_end = word(game, vector + 4u);
    const u32 shifted = (new_end - 8u) - position;
    result = new_end - 4u;  // the blez's delay slot
    const s32 steps = static_cast<s32>(shifted) >> 2;
    if (steps > 0) {
        u32 source = new_end - 0xCu;
        u32 target = new_end - 8u;
        for (s32 left = steps; left > 0; --left) {
            const u32 moved = word(game, source);
            if (moved != 0u) {
                result = word(game, moved + 0x10u) + 1u;
                put(game, moved + 0x10u, result);
            }
            const u32 overwritten = word(game, target);
            put(game, target, moved);
            if (overwritten != 0u) result = release_counted(game, key_slot, overwritten);
            source -= 4u;
            target -= 4u;
        }
    }
    if (item != 0u) {
        result = word(game, item + 0x10u) + 1u;
        put(game, item + 0x10u, result);
    }
    const u32 previous = word(game, position);
    put(game, position, item);
    if (previous != 0u) result = release_counted(game, key_slot, previous);
    if (item != 0u) result = release_counted(game, key_slot, item);
}

// 0x08C17E04 (a0 = first, a1 = middle, a2 = last, a3 = compare): libstdc++'s heap selection for std::partial_sort over
// 0x2C-byte elements whose comparator is passed by value. The heap [first, middle) is built with
// 0x08C174D4(first, hole, length, &value, &compare) from the last parent down (each call gets its own deep copy of the
// comparator); every element of [middle, last) that 0x08A15D54(compare, element, first) puts before the top replaces it
// (the top moves into the element's place) and sifts down from 0; finally 0x08C178B0(first, middle, &compare) sorts the
// heap. The count is (middle - first) / 0x2C through the compiler's inverse 0xBA2E8BA3 (low half only, as the asm's
// `mult`/`mflo`). v0 = the last call's result, as the original leaves it.
GT_FUNCTION(0x08C17E04u, func_08C17E04, Void, (Game &game, u32 first, u32 middle, u32 last, u32 compare)) {
    Frame frame(game, 0x250u);
    // Between the calls the comparator copies live at sp + 0x194 (the heap's), sp + 0xB0 (per heap step), sp + 0x148
    // (per element of [middle, last)) and sp + 0x64 (its working copy); the elements' values at sp + 0x38 and sp + 0xC.
    // The byte addresses sp + 0..sp + 9 are the allocator tags the original hands to each copy and destroy call.
    const s32 length = static_cast<s32>(static_cast<u32>(static_cast<s32>(middle - first) >> 2) * 0xBA2E8BA3u);
    copy_comparator(game, frame.at(0x194u), compare, frame.at(9u));
    if (length >= 2) {
        const s32 top = (length - 2) / 2;
        for (s32 step = 0; step <= top; ++step) {
            const u32 parent = static_cast<u32>(top - step);
            copy_words(game, frame.at(0x38u), first + parent * 0x2Cu, 0x2Cu);
            copy_comparator(game, frame.at(0xB0u), frame.at(0x194u), frame.at(8u));
            func_08C174D4(game, first, parent, static_cast<u32>(length), frame.at(0x38u), frame.at(0xB0u));
            destroy_comparator(game, frame.at(0xB0u), frame.at(7u));
        }
    }
    destroy_comparator(game, frame.at(0x194u), frame.at(6u));
    for (u32 element = middle; element < last; element += 0x2Cu) {
        if (func_08A15D54(game, compare, element, first) == 0u) continue;
        // The element's old value is saved first: the top moves into its place, then the value sifts down from 0.
        copy_words(game, frame.at(0xCu), element, 0x2Cu);
        copy_comparator(game, frame.at(0x148u), compare, frame.at(5u));
        copy_words(game, element, first, 0x2Cu);
        copy_comparator(game, frame.at(0x64u), frame.at(0x148u), frame.at(4u));
        func_08C174D4(game, first, 0u, static_cast<u32>(length), frame.at(0xCu), frame.at(0x64u));
        destroy_comparator(game, frame.at(0x64u), frame.at(3u));
        destroy_comparator(game, frame.at(0x148u), frame.at(2u));
    }
    copy_comparator(game, frame.at(0xFCu), compare, frame.at(1u));
    func_08C178B0(game, first, middle, frame.at(0xFCu));
    destroy_comparator(game, frame.at(0xFCu), frame.at(0u));
}

// 0x08C518D4 (a0 = tree, a1 = hint, a2 = value): libstdc++'s _Rb_tree::_M_insert_unique_(hint, value) for the tree whose
// nodes are 0x20 bytes — left +0, right +4, parent +8, colour +0xC, the key at +0x10 — with the node count at tree +0x14 and
// end() the node at tree +4; the code reads the leftmost node at tree +0xC and the rightmost at tree +0x10. The arms are
// libstdc++'s: a hint at end() inserts after the rightmost node when the key is above it, else goes through the plain
// insert_unique; a key below the hint's takes the predecessor (0x08B5F174) — below it too, insert before the predecessor when
// it has no right child, else before the hint; a key above the hint's takes the successor (0x08B5F100) the same way; an equal
// key answers the hint. 0x08C51360(tree, x, y, value) links a new node, bumps the count and returns it (v1 = the new count);
// 0x08C515B4(tree, value) is the plain insert_unique and returns {v0 = iterator, v1 = inserted}.
// v0 = the iterator on every path. v1 is the callee's on the insert_unique paths (the original copies that iterator into it)
// and the predecessor's/successor's leftover otherwise; no caller reads it (0x08B3D8E4 is the one that calls this), so the
// registration compares v0 only.
GT_FUNCTION(0x08C518D4u, func_08C518D4, Word, (Game &game, u32 tree, u32 hint, u32 value)) {
    Frame frame(game, 0x40u);
    const auto insert_at = [&](u32 x, u32 y) { return func_08C51360(game, tree, x, y, value); };
    const auto insert_unique = [&] {
        const u32 node = static_cast<u32>(func_08C515B4(game, tree, value));
        return node;
    };
    u32 result;
    if (hint == tree + 4u) {
        const u32 rightmost = word(game, tree + 0x10u);
        if (word(game, tree + 0x14u) != 0u && key_less(game, rightmost + 0x10u, value)) result = insert_at(0u, rightmost);
        else result = insert_unique();
    } else if (key_less(game, value, hint + 0x10u)) {
        if (hint == word(game, tree + 0xCu)) {
            result = insert_at(hint, hint);
        } else {
            const u32 before = func_08B5F174(game, hint);
            if (!key_less(game, before + 0x10u, value)) result = insert_unique();
            else if (word(game, before + 0xCu) != 0u) result = insert_at(hint, hint);
            else result = insert_at(0u, before);
        }
    } else if (key_less(game, hint + 0x10u, value)) {
        if (hint == word(game, tree + 0x10u)) {
            result = insert_at(0u, hint);
        } else {
            const u32 after = func_08B5F100(game, hint);
            if (!key_less(game, value, after + 0x10u)) result = insert_unique();
            else if (word(game, hint + 0xCu) != 0u) result = insert_at(after, after);
            else result = insert_at(0u, hint);
        }
    } else {
        result = hint;  // equal keys: the hint is what the original answers
    }
    return result;
}

} // namespace gt::game
