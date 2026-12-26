// Structured rewrites of functions from 088AC5AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Float of the object a0: 0.0 unless its settings block (+0x24) is enabled (+0x13) and the float at +0x6C4 of the object
// at +8 is above the block's limit (+0x1C); then the result of 0x088BD288 passed through 0x088BD23C.
GT_FUNCTION(0x088BD574u, func_088BD574, Float, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 links = self + 4u;
    const u32 block = word(game, self + 0x24u);
    const u32 enabled = u8_at(game, block + 0x13u);
    const float limit = float_at(game, block + 0x1Cu);
    if (enabled == 0u) return 0.0f;
    if (float_at(game, word(game, links + 4u) + 0x6C4u) <= limit) return 0.0f;
    const u32 flag = u8_at(game, block + 0x10u);
    const u32 field_1C = word(game, self + 0x1Cu);
    const u32 field_18 = word(game, self + 0x18u);
    func_088C50B8(game, frame.at(0u), field_1C, flag);
    const u32 state = func_088BBDB8(game, self);
    const u32 head = word(game, self);
    const u32 linked = word(game, links + 4u);
    const u32 field_14 = word(game, self + 0x14u);
    const float current = float_at(game, linked + 0x6C4u);
    const u32 answer = func_088B1A0C(game, head);
    const u32 mode = answer == 2u ? 1u : answer == 3u ? 2u : 0u;
    const float computed = func_088BD288(game, state, links, field_18, field_14, mode, current, limit);
    return func_088BD23C(game, state, computed);
}

} // namespace gt::game

namespace gt::game {

using namespace structured;

// Builds the object at self from a1 through 0x08B93CD8 (with a stack dummy as third argument) and returns self.
GT_FUNCTION(0x088B04F4u, func_088B04F4, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    func_08B93CD8(game, self, a1, frame.at(0u));
}

// Returns the index 0x088B16A4 gives for the key a1. When out (a2) and the entry at self[index] + 0x2CC exist, copies
// the entry's settings bytes to out (the byte at +0x18 becomes 100 when it is zero).
GT_FUNCTION(0x088B16E0u, func_088B16E0, Word, (Game &game, u32 self, u32 key, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 index = func_088B16A4(game, key);
    if (out != 0u) {
        const u32 entry = word(game, self + index * 4u + 0x2CCu);
        if (entry != 0u) {
            put8(game, out, u8_at(game, entry + 0xBu));
            put8(game, out + 1u, u8_at(game, entry + 0xCu));
            put8(game, out + 2u, u8_at(game, entry + 0xDu));
            put8(game, out + 3u, u8_at(game, entry + 0x18u));
            if (u8_at(game, entry + 0x18u) == 0u) put8(game, out + 3u, 100u);
            put8(game, out + 5u, u8_at(game, entry + 0x13u));
            put8(game, out + 8u, u8_at(game, entry + 9u));
            put8(game, out + 9u, u8_at(game, entry + 0xAu));
            put8(game, out + 0xAu, u8_at(game, entry + 0x14u));
            put8(game, out + 0xCu, u8_at(game, entry + 0x15u));
            put8(game, out + 0xDu, u8_at(game, entry + 0x16u));
            put8(game, out + 0xEu, u8_at(game, entry + 0x17u));
        }
    }
    return index;
}

// Resets the two buffer records at self (+0: data, +4: count; +8: data, +0xC: count) and the flags at +0x10..+0x13,
// then allocates them for `count` elements: `count` bytes for the first, one bit per element in words for the second.
GT_FUNCTION(0x088B3FC4u, func_088B3FC4, Void, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 bits = self + 8u;
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, bits + 4u, 0u);
    const u32 old_data = word(game, self);
    put(game, bits, 0u);
    put16(game, self + 0x10u, 0u);
    put8(game, self + 0x12u, 0u);
    put8(game, self + 0x13u, 0u);
    if (old_data != 0u) func_08B61FC0(game, old_data);
    put(game, self + 4u, 0u);
    put(game, self, 0u);
    if (count != 0u) {
        put(game, self + 4u, count);
        const u32 data = static_cast<u32>(func_08B6461C(game, count));
        put(game, self, data);
    }
    const u32 old_bits = word(game, self + 8u);
    if (old_bits != 0u) func_08B61FC0(game, old_bits);
    const u32 size = ((count + 0x1Fu) >> 5) * 4u;
    put(game, bits + 4u, 0u);
    put(game, self + 8u, 0u);
    if (count != 0u) {
        put(game, bits + 4u, count);
        const u32 data = static_cast<u32>(func_08B6461C(game, size));
        put(game, self + 8u, data);
    }
}

// Loads the object from the stream a1: a count, then one signed byte per element (stored in the array at +0, the last
// non-negative position in +0x10), a bit set of that many bits copied into the one at +8, and the bytes at +0x12 and +0x13.
GT_FUNCTION(0x088B4178u, func_088B4178, Void, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x20u);
    func_088B4080(game, self, 1u);
    func_08BB1668(game, stream, frame.at(4u));
    if (word(game, frame.at(4u)) != 0u) {
        u32 index = 0u;
        u32 total;
        do {
            func_08BB1694(game, stream, frame.at(0u));
            if (index < word(game, self + 4u)) {
                const u32 data = word(game, self);
                put8(game, data + index, u8_at(game, frame.at(0u)));
                if (s8_at(game, frame.at(0u)) >= 0) put16(game, self + 0x10u, index + 1u);
            }
            total = word(game, frame.at(4u));
            ++index;
        } while (index < total);
        if (total != 0u) {
            put(game, frame.at(0xCu), total);
            put(game, frame.at(8u), 0u);
            const u32 buffer = static_cast<u32>(func_08B6461C(game, ((total + 0x1Fu) >> 5) * 4u));
            const u32 bit_count = word(game, frame.at(0xCu));
            put(game, frame.at(8u), buffer);
            const u32 size = ((bit_count + 0x1Fu) >> 5) * 4u;
            func_088BA534(game, stream, buffer, size);
            if (self + 8u != frame.at(8u)) {
                const u32 loaded_count = word(game, frame.at(0xCu));
                const u32 own_size = ((word(game, self + 0xCu) + 0x1Fu) >> 5) * 4u;
                const u32 own_data = word(game, self + 8u);
                const u32 loaded_size = ((loaded_count + 0x1Fu) >> 5) * 4u;
                const u32 copy_size = own_size < loaded_size ? own_size : loaded_size;
                gt_libc_memcpy(game, own_data, word(game, frame.at(8u)), copy_size);
            }
            const u32 loaded = word(game, frame.at(8u));
            if (loaded != 0u) func_08B61FC0(game, loaded);
            put(game, frame.at(8u), 0u);
            put(game, frame.at(0xCu), 0u);
        }
    }
    const u32 reader = func_08BB1694(game, stream, self + 0x12u);
    func_08BB16C0(game, reader, self + 0x13u);
}

// Applies the message a1 (kind at +4, value at +8) to the state block at object +0x28, once all the object's pointers
// are set. Returns 1 when the kind stored something that counts as handled, else 0.
GT_FUNCTION(0x088B4F3Cu, func_088B4F3C, Word, (Game &game, u32 object, u32 message)) {
    Frame frame(game, 0x10u);
    if (word(game, object + 4u) == 0u || word(game, object + 8u) == 0u || word(game, object + 0xCu) == 0u ||
        word(game, object + 0x10u) == 0u || word(game, object + 0x18u) == 0u || word(game, object + 0x1Cu) == 0u ||
        word(game, object + 0x20u) == 0u) {
        return 0u;
    }
    const u32 state = word(game, object + 0x28u);
    if (state == 0u || word(game, object + 0x2Cu) == 0u || word(game, object + 0x30u) == 0u) {
        return 0u;
    }
    const u32 kind = word(game, message + 4u);
    u32 handled = 0u;
    switch (kind) {
    case 1u:
        put8(game, state + 0x94u, u8_at(game, message + 8u));
        handled = 1u;
        break;
    case 2u: {
        const u32 enable = u8_at(game, message + 8u);
        u32 flags = u16_at(game, state + 2u);
        if (enable != 0u) {
            flags |= 4u;
        } else {
            flags = with_bit_field(flags, 0u, 2u, 1u);
        }
        put16(game, state + 2u, flags);
        if (s8_at(game, word(game, object + 0xCu) + 3u) != 2) break;
        if (enable == 0u) {
            put16(game, state + 2u, with_bit_field(flags, 0u, 0u, 1u));
            break;
        }
        const u32 key = word(game, object + 0x14u);
        const u32 found = func_088DF13C(game, word(game, object + 0x10u), key);
        if (word(game, found + 0x18u) == 0u) put16(game, state + 2u, u16_at(game, state + 2u) | 1u);
        break;
    }
    case 3u: {
        const u32 mode_block = word(game, object + 0xCu);
        const u32 low = word(game, message + 8u);
        const u32 high = word(game, message + 0xCu);
        handled = 1u;
        if (s8_at(game, mode_block + 3u) != 2) break;
        u32 amount = 0u;
        if (high == 0u && low <= 0x36EE80u) amount = low * 3u;
        put(game, state + 8u, 0u - amount);
        break;
    }
    case 4u: {
        const u32 added = u8_at(game, message + 8u);
        put8(game, state + 0x97u, added | u8_at(game, state + 0x97u));
        handled = 1u;
        break;
    }
    case 5u: {
        const u32 flags = u16_at(game, state + 2u) | 0x10u;
        const s32 amount = s32_at(game, message + 8u);
        put16(game, state + 2u, flags);
        if (amount >= 0) {
            put16(game, state + 2u, flags | 0x20u);
            put8(game, state + 0xA6u, static_cast<u32>(amount));
        } else {
            put16(game, state + 2u, with_bit_field(flags, 0u, 5u, 1u));
        }
        handled = 1u;
        break;
    }
    case 6u: {
        const s32 amount = s32_at(game, message + 8u);
        if (amount >= 0) {
            put8(game, state + 0xA7u, static_cast<u32>(amount < 0x50 ? amount : 0x50));
        } else {
            put8(game, state + 0xA7u, 0xFFFFFFFFu);
        }
        handled = 1u;
        break;
    }
    case 7u: {
        const u32 flags = u16_at(game, state + 2u) | 0x40u;
        const u32 enable = u8_at(game, message + 8u);
        put16(game, state + 2u, flags);
        if (enable != 0u) {
            put16(game, state + 2u, flags | 0x80u);
        } else {
            put16(game, state + 2u, with_bit_field(flags, 0u, 7u, 1u));
        }
        handled = 1u;
        break;
    }
    default:
        break;
    }
    return handled;
}

// Static constructor/destructor hook (a0 = 1 construct, 0 destroy; a1 = priority, only 0xFFFF acts): sets the vtable word
// at 0x08CE3034, counts constructions and on the first one builds the object at 0x08D75F5C and registers its destructor.
GT_FUNCTION(0x088B5414u, func_088B5414, Word, (Game &game, u32 construct, u32 priority)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        if (construct != 1u) {
            if (construct == 0u && priority == 0xFFFFu) {
                put(game, 0x08CE3034u, 0x08CC3200u);
                return 0x08CC3200u;
            }
            return 0xFFFFu;
        }
        if (priority != 0xFFFFu) return 0xFFFFu;
        const u32 low = word(game, 0x08D75F48u);
        const u32 high = word(game, 0x08D75F4Cu);
        const u32 next_low = low + 1u;
        const u32 next_high = high + (next_low < low ? 1u : 0u);
        put(game, 0x08CE3034u, 0x08CC3288u);
        put(game, 0x08D75F48u, next_low);
        put(game, 0x08D75F4Cu, next_high);
        if (next_low != construct || next_high != 0u) return 0x08CC3288u;
        const u32 guard = 0x08D75F50u;
        if (s8_at(game, guard) != 0) return 0x08D70000u;
        if ((result = static_cast<u32>(func_08B6441C(game, guard))) == 0u) return result;
        const u32 object = 0x08D75F5Cu;
        const u32 list = 0x08D75F68u;
        put(game, object + 0x18u, 0x1001u);
        put(game, object + 0xCu, list);
        put(game, object + 0x10u, 0u);
        put(game, object + 4u, 0u);
        put(game, object + 8u, 0u);
        put(game, object + 0x14u, list);
        put(game, object + 0x1Cu, 0u);
        put(game, object + 0x20u, 0u);
        put(game, object + 0x24u, 0u);
        put(game, object, 0u);
        func_08B64494(game, guard);
    }
    return func_08B77B1C(game, 0x088B4E94u);
}

// True when 0x088B67DC(a, b, record) hits any of the table's 0x48-byte records (from +0xA4, count at +0x188) other than
// the one at index `skip` (a3).
GT_FUNCTION(0x088B6908u, func_088B6908, Word, (Game &game, u32 table, u32 first, u32 second, u32 skip)) {
    Frame frame(game, 0x20u);
    u32 count = word(game, table + 0x188u);
    if (count != 0u) {
        u32 index = 0u;
        u32 record = table + 0xA4u;
        do {
            if (index != skip) {
                if (func_088B67DC(game, first, second, record) != 0u) {
                    return 1u;
                }
                count = word(game, table + 0x188u);
            }
            ++index;
            record += 0x48u;
        } while (index < count);
    }
    return 0u;
}

// True when 0x088B67DC(a, b, record) hits any of the table's 0x48-byte records (from +0xA4, count at +0x188).
GT_FUNCTION(0x088B69ACu, func_088B69AC, Word, (Game &game, u32 table, u32 first, u32 second)) {
    Frame frame(game, 0x20u);
    if (word(game, table + 0x188u) != 0u) {
        u32 index = 0u;
        u32 record = table + 0xA4u;
        do {
            if (func_088B67DC(game, first, second, record) != 0u) {
                return 1u;
            }
            ++index;
            record += 0x48u;
        } while (index < word(game, table + 0x188u));
    }
    return 0u;
}

// Index of the first of the table's 0x48-byte records (from +0xA4, count at +0x188) that 0x088B6A3C(point, record)
// accepts, or -1.
GT_FUNCTION(0x088B6AC8u, func_088B6AC8, Word, (Game &game, u32 table, u32 point)) {
    Frame frame(game, 0x20u);
    if (word(game, table + 0x188u) != 0u) {
        u32 index = 0u;
        u32 record = table + 0xA4u;
        do {
            if (func_088B6A3C(game, point, record) != 0u) {
                return index;
            }
            record += 0x48u;
            ++index;
        } while (index < word(game, table + 0x188u));
    }
    return 0xFFFFFFFFu;
}

// Probes (once if the radius f12 is zero, else up to ten times with a radius of at least 5, growing by 1) the object at
// self + 0x1C for a position at least 5 away from the reference point (a3). Writes the x/y offset to t0, returns the radius.
GT_FUNCTION(0x088BF1FCu, func_088BF1FC, Float, (Game &game, u32 self, u32 mode, u32 extra, u32 reference, u32 output, float radius)) {
    Frame frame(game, 0x90u);
    s32 probes = 1;
    if (radius != 0.0f) {
        probes = 10;
        if (radius < 5.0f) radius = 5.0f;
    }
    const u32 links = self + 4u;
    const u32 key = word(game, links + 0xCu);
    const u32 holder = word(game, links + 8u);
    put(game, frame.at(0u), 1u);
    put(game, frame.at(0xCu), extra);
    put(game, frame.at(8u), mode);
    const u32 settings = word(game, self + 0x18u);
    const u32 object = word(game, self + 0x1Cu);
    const u32 found = func_088DF13C(game, holder, key);
    const float found_value = float_at(game, found);
    const float start_x = float_at(game, reference);
    const float start_y = float_at(game, reference + 4u);
    const float start_z = float_at(game, reference + 8u);
    put_float(game, frame.at(0x10u), found_value);
    put_float(game, frame.at(0x28u), start_x);
    put_float(game, frame.at(0x2Cu), start_y);
    put_float(game, frame.at(0x30u), start_z);
    put_float(game, frame.at(0x14u), radius);
    if (mode != 4u) {
        put(game, frame.at(4u), s8_at(game, settings + 0x94u) == 1 ? 1u : 0u);
    } else {
        put(game, frame.at(4u), 2u);
    }
    float dx = 0.0f;
    float dy = 0.0f;
    for (s32 probe = 0; probe < probes; ++probe) {
        const u32 source = call_virtual(game, object, 0x1Cu, {object}).v0;
        call_virtual(game, source, 8u, {source, object, frame.at(0u)});
        dx = float_at(game, frame.at(0x28u)) - float_at(game, reference);
        dy = float_at(game, frame.at(0x2Cu)) - float_at(game, reference + 4u);
        if (25.0f <= psp_mul(dx, dx) + psp_mul(dy, dy)) break;
        if (probe < probes - 1) {
            radius = radius + 1.0f;
            put_float(game, frame.at(0x14u), radius);
        }
    }
    put_float(game, output + 4u, dy);
    put_float(game, output, dx);
    return radius;
}

} // namespace gt::game
