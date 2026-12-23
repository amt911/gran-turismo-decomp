// Structured rewrites of functions from 088AC5AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088AC5AC {

using namespace gt::game::structured;

// Advances the object's position (+4) to `value` (f12): the velocity at +0x34, scaled by the fraction of the way from the old
// position to the end at +0x18, is added to the point at +0x10. Ends in 0x088AB798(self, self + 4, 1).
void func_088AC5AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 member = self + 0x2Cu;
        const float start = float_at(rt, self + 4u);
        const float span = float_at(rt, self + 0x18u) - start;
        float fraction = 0.0f;
        if (span != 0.0f) fraction = (value - start) / span;
        put_float(rt, self + 4u, value);
        call(rt, ctx, 0x08B4A560u, {member}, {fraction});
        const float x = psp_mul(fraction, float_at(rt, self + 0x34u));
        const float y = psp_mul(fraction, float_at(rt, self + 0x38u));
        put_float(rt, self + 0x34u, x);
        put_float(rt, self + 0x38u, y);
        call(rt, ctx, 0x08B4AC0Cu, {self + 8u, self + 8u, member});
        const float moved_x = float_at(rt, self + 0x10u) + float_at(rt, self + 0x34u);
        const float moved_y = float_at(rt, self + 0x14u) + float_at(rt, self + 0x38u);
        put_float(rt, self + 0x10u, moved_x);
        put_float(rt, self + 0x14u, moved_y);
    }
    tail_call(ctx, 0x088AB798u, {self, self + 4u, 1u});
}

// Builds the object at self from a1 through 0x08B93CD8 (with a stack dummy as third argument) and returns self.
void func_088B04F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B93CD8u, {self, argument(ctx, 1), frame.at(0u)});
    give(ctx, self);
}

// Returns the index 0x088B16A4 gives for the key a1. When out (a2) and the entry at self[index] + 0x2CC exist, copies
// the entry's settings bytes to out (the byte at +0x18 becomes 100 when it is zero).
void func_088B16E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 index = call(rt, ctx, 0x088B16A4u, {key});
    if (out != 0u) {
        const u32 entry = word(rt, self + index * 4u + 0x2CCu);
        if (entry != 0u) {
            put8(rt, out, u8_at(rt, entry + 0xBu));
            put8(rt, out + 1u, u8_at(rt, entry + 0xCu));
            put8(rt, out + 2u, u8_at(rt, entry + 0xDu));
            put8(rt, out + 3u, u8_at(rt, entry + 0x18u));
            if (u8_at(rt, entry + 0x18u) == 0u) put8(rt, out + 3u, 100u);
            put8(rt, out + 5u, u8_at(rt, entry + 0x13u));
            put8(rt, out + 8u, u8_at(rt, entry + 9u));
            put8(rt, out + 9u, u8_at(rt, entry + 0xAu));
            put8(rt, out + 0xAu, u8_at(rt, entry + 0x14u));
            put8(rt, out + 0xCu, u8_at(rt, entry + 0x15u));
            put8(rt, out + 0xDu, u8_at(rt, entry + 0x16u));
            put8(rt, out + 0xEu, u8_at(rt, entry + 0x17u));
        }
    }
    give(ctx, index);
}

// Resets the two buffer records at self (+0: data, +4: count; +8: data, +0xC: count) and the flags at +0x10..+0x13,
// then allocates them for `count` elements: `count` bytes for the first, one bit per element in words for the second.
void func_088B3FC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 bits = self + 8u;
    put(rt, self, 0u);
    put(rt, self + 4u, 0u);
    put(rt, bits + 4u, 0u);
    const u32 old_data = word(rt, self);
    put(rt, bits, 0u);
    put16(rt, self + 0x10u, 0u);
    put8(rt, self + 0x12u, 0u);
    put8(rt, self + 0x13u, 0u);
    give(ctx, old_data);
    if (old_data != 0u) call(rt, ctx, 0x08B61FC0u, {old_data});
    put(rt, self + 4u, 0u);
    put(rt, self, 0u);
    if (count != 0u) {
        put(rt, self + 4u, count);
        const u32 data = call(rt, ctx, 0x08B6461Cu, {count});
        put(rt, self, data);
    }
    const u32 old_bits = word(rt, self + 8u);
    give(ctx, old_bits);
    if (old_bits != 0u) call(rt, ctx, 0x08B61FC0u, {old_bits});
    const u32 size = ((count + 0x1Fu) >> 5) * 4u;
    put(rt, bits + 4u, 0u);
    put(rt, self + 8u, 0u);
    if (count != 0u) {
        put(rt, bits + 4u, count);
        const u32 data = call(rt, ctx, 0x08B6461Cu, {size});
        put(rt, self + 8u, data);
    }
}

// Loads the object from the stream a1: a count, then one signed byte per element (stored in the array at +0, the last
// non-negative position in +0x10), a bit set of that many bits copied into the one at +8, and the bytes at +0x12 and +0x13.
void func_088B4178(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 stream = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x088B4080u, {self, 1u});
    call(rt, ctx, 0x08BB1668u, {stream, frame.at(4u)});
    if (word(rt, frame.at(4u)) != 0u) {
        u32 index = 0u;
        u32 total;
        do {
            call(rt, ctx, 0x08BB1694u, {stream, frame.at(0u)});
            if (index < word(rt, self + 4u)) {
                const u32 data = word(rt, self);
                put8(rt, data + index, u8_at(rt, frame.at(0u)));
                if (s8_at(rt, frame.at(0u)) >= 0) put16(rt, self + 0x10u, index + 1u);
            }
            total = word(rt, frame.at(4u));
            ++index;
        } while (index < total);
        if (total != 0u) {
            put(rt, frame.at(0xCu), total);
            put(rt, frame.at(8u), 0u);
            const u32 buffer = call(rt, ctx, 0x08B6461Cu, {((total + 0x1Fu) >> 5) * 4u, index});
            const u32 bit_count = word(rt, frame.at(0xCu));
            put(rt, frame.at(8u), buffer);
            const u32 size = ((bit_count + 0x1Fu) >> 5) * 4u;
            call(rt, ctx, 0x088BA534u, {stream, buffer, size});
            if (self + 8u != frame.at(8u)) {
                const u32 loaded_count = word(rt, frame.at(0xCu));
                const u32 own_size = ((word(rt, self + 0xCu) + 0x1Fu) >> 5) * 4u;
                const u32 own_data = word(rt, self + 8u);
                const u32 loaded_size = ((loaded_count + 0x1Fu) >> 5) * 4u;
                const u32 copy_size = own_size < loaded_size ? own_size : loaded_size;
                call(rt, ctx, guest::memcpy, {own_data, word(rt, frame.at(8u)), copy_size});
            }
            const u32 loaded = word(rt, frame.at(8u));
            if (loaded != 0u) call(rt, ctx, 0x08B61FC0u, {loaded});
            put(rt, frame.at(8u), 0u);
            put(rt, frame.at(0xCu), 0u);
        }
    }
    const u32 reader = call(rt, ctx, 0x08BB1694u, {stream, self + 0x12u});
    call(rt, ctx, 0x08BB16C0u, {reader, self + 0x13u});
}

// Applies the message a1 (kind at +4, value at +8) to the state block at object +0x28, once all the object's pointers
// are set. Returns 1 when the kind stored something that counts as handled, else 0.
void func_088B4F3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 message = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, object + 4u) == 0u || word(rt, object + 8u) == 0u || word(rt, object + 0xCu) == 0u ||
        word(rt, object + 0x10u) == 0u || word(rt, object + 0x18u) == 0u || word(rt, object + 0x1Cu) == 0u ||
        word(rt, object + 0x20u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 state = word(rt, object + 0x28u);
    if (state == 0u || word(rt, object + 0x2Cu) == 0u || word(rt, object + 0x30u) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 kind = word(rt, message + 4u);
    u32 handled = 0u;
    switch (kind) {
    case 1u:
        put8(rt, state + 0x94u, u8_at(rt, message + 8u));
        handled = 1u;
        break;
    case 2u: {
        const u32 enable = u8_at(rt, message + 8u);
        u32 flags = u16_at(rt, state + 2u);
        if (enable != 0u) {
            flags |= 4u;
        } else {
            flags = with_bit_field(flags, 0u, 2u, 1u);
        }
        put16(rt, state + 2u, flags);
        if (s8_at(rt, word(rt, object + 0xCu) + 3u) != 2) break;
        if (enable == 0u) {
            put16(rt, state + 2u, with_bit_field(flags, 0u, 0u, 1u));
            break;
        }
        const u32 key = word(rt, object + 0x14u);
        const u32 found = call(rt, ctx, 0x088DF13Cu, {word(rt, object + 0x10u), key, object + 4u, flags});
        if (word(rt, found + 0x18u) == 0u) put16(rt, state + 2u, u16_at(rt, state + 2u) | 1u);
        break;
    }
    case 3u: {
        const u32 mode_block = word(rt, object + 0xCu);
        const u32 low = word(rt, message + 8u);
        const u32 high = word(rt, message + 0xCu);
        handled = 1u;
        if (s8_at(rt, mode_block + 3u) != 2) break;
        u32 amount = 0u;
        if (high == 0u && low <= 0x36EE80u) amount = low * 3u;
        put(rt, state + 8u, 0u - amount);
        break;
    }
    case 4u: {
        const u32 added = u8_at(rt, message + 8u);
        put8(rt, state + 0x97u, added | u8_at(rt, state + 0x97u));
        handled = 1u;
        break;
    }
    case 5u: {
        const u32 flags = u16_at(rt, state + 2u) | 0x10u;
        const s32 amount = s32_at(rt, message + 8u);
        put16(rt, state + 2u, flags);
        if (amount >= 0) {
            put16(rt, state + 2u, flags | 0x20u);
            put8(rt, state + 0xA6u, static_cast<u32>(amount));
        } else {
            put16(rt, state + 2u, with_bit_field(flags, 0u, 5u, 1u));
        }
        handled = 1u;
        break;
    }
    case 6u: {
        const s32 amount = s32_at(rt, message + 8u);
        if (amount >= 0) {
            put8(rt, state + 0xA7u, static_cast<u32>(amount < 0x50 ? amount : 0x50));
        } else {
            put8(rt, state + 0xA7u, 0xFFFFFFFFu);
        }
        handled = 1u;
        break;
    }
    case 7u: {
        const u32 flags = u16_at(rt, state + 2u) | 0x40u;
        const u32 enable = u8_at(rt, message + 8u);
        put16(rt, state + 2u, flags);
        if (enable != 0u) {
            put16(rt, state + 2u, flags | 0x80u);
        } else {
            put16(rt, state + 2u, with_bit_field(flags, 0u, 7u, 1u));
        }
        handled = 1u;
        break;
    }
    default:
        break;
    }
    give(ctx, handled);
}

// Static constructor/destructor hook (a0 = 1 construct, 0 destroy; a1 = priority, only 0xFFFF acts): sets the vtable word
// at 0x08CE3034, counts constructions and on the first one builds the object at 0x08D75F5C and registers its destructor.
void func_088B5414(Runtime &rt, AllegrexContext &ctx) {
    const u32 construct = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        if (construct != 1u) {
            give(ctx, 0xFFFFu);
            if (construct == 0u && priority == 0xFFFFu) {
                put(rt, 0x08CE3034u, 0x08CC3200u);
                give(ctx, 0x08CC3200u);
            }
            return;
        }
        give(ctx, 0xFFFFu);
        if (priority != 0xFFFFu) return;
        const u32 low = word(rt, 0x08D75F48u);
        const u32 high = word(rt, 0x08D75F4Cu);
        const u32 next_low = low + 1u;
        const u32 next_high = high + (next_low < low ? 1u : 0u);
        put(rt, 0x08CE3034u, 0x08CC3288u);
        put(rt, 0x08D75F48u, next_low);
        put(rt, 0x08D75F4Cu, next_high);
        give(ctx, 0x08CC3288u);
        if (next_low != construct || next_high != 0u) return;
        const u32 guard = 0x08D75F50u;
        give(ctx, 0x08D70000u);
        if (s8_at(rt, guard) != 0) return;
        if (call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
        const u32 object = 0x08D75F5Cu;
        const u32 list = 0x08D75F68u;
        give(ctx, object);
        put(rt, object + 0x18u, 0x1001u);
        put(rt, object + 0xCu, list);
        put(rt, object + 0x10u, 0u);
        put(rt, object + 4u, 0u);
        put(rt, object + 8u, 0u);
        put(rt, object + 0x14u, list);
        put(rt, object + 0x1Cu, 0u);
        put(rt, object + 0x20u, 0u);
        put(rt, object + 0x24u, 0u);
        put(rt, object, 0u);
        call(rt, ctx, 0x08B64494u, {guard});
    }
    tail_call(ctx, 0x08B77B1Cu, {0x088B4E94u});
}

// True when 0x088B67DC(a, b, record) hits any of the table's 0x48-byte records (from +0xA4, count at +0x188) other than
// the one at index `skip` (a3).
void func_088B6908(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 skip = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    u32 count = word(rt, table + 0x188u);
    if (count != 0u) {
        u32 index = 0u;
        u32 record = table + 0xA4u;
        do {
            if (index != skip) {
                if (call(rt, ctx, 0x088B67DCu, {first, second, record}) != 0u) {
                    give(ctx, 1u);
                    return;
                }
                count = word(rt, table + 0x188u);
            }
            ++index;
            record += 0x48u;
        } while (index < count);
    }
    give(ctx, 0u);
}

// True when 0x088B67DC(a, b, record) hits any of the table's 0x48-byte records (from +0xA4, count at +0x188).
void func_088B69AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, table + 0x188u) != 0u) {
        u32 index = 0u;
        u32 record = table + 0xA4u;
        do {
            if (call(rt, ctx, 0x088B67DCu, {first, second, record}) != 0u) {
                give(ctx, 1u);
                return;
            }
            ++index;
            record += 0x48u;
        } while (index < word(rt, table + 0x188u));
    }
    give(ctx, 0u);
}

// Index of the first of the table's 0x48-byte records (from +0xA4, count at +0x188) that 0x088B6A3C(point, record)
// accepts, or -1.
void func_088B6AC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 point = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, table + 0x188u) != 0u) {
        u32 index = 0u;
        u32 record = table + 0xA4u;
        do {
            if (call(rt, ctx, 0x088B6A3Cu, {point, record}) != 0u) {
                give(ctx, index);
                return;
            }
            record += 0x48u;
            ++index;
        } while (index < word(rt, table + 0x188u));
    }
    give(ctx, 0xFFFFFFFFu);
}

// Float of the object a0: 0.0 unless its settings block (+0x24) is enabled (+0x13) and the float at +0x6C4 of the object
// at +8 is above the block's limit (+0x1C); then the result of 0x088BD288 passed through 0x088BD23C.
void func_088BD574(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 links = self + 4u;
    const u32 block = word(rt, self + 0x24u);
    const u32 enabled = u8_at(rt, block + 0x13u);
    const float limit = float_at(rt, block + 0x1Cu);
    if (enabled == 0u) {
        give_float(ctx, 0.0f);
        return;
    }
    if (float_at(rt, word(rt, links + 4u) + 0x6C4u) <= limit) {
        give_float(ctx, 0.0f);
        return;
    }
    const u32 flag = u8_at(rt, block + 0x10u);
    const u32 field_1C = word(rt, self + 0x1Cu);
    const u32 field_18 = word(rt, self + 0x18u);
    call(rt, ctx, 0x088C50B8u, {frame.at(0u), field_1C, flag});
    const u32 state = call(rt, ctx, 0x088BBDB8u, {self});
    const u32 head = word(rt, self);
    const u32 linked = word(rt, links + 4u);
    const u32 field_14 = word(rt, self + 0x14u);
    const float current = float_at(rt, linked + 0x6C4u);
    const u32 answer = call(rt, ctx, 0x088B1A0Cu, {head});
    u32 mode = 0u;
    if (answer == 2u) {
        mode = 1u;
    } else if (answer == 3u) {
        mode = 2u;
    }
    const float computed = call_float(rt, ctx, 0x088BD288u, {state, links, field_18, field_14, mode}, {current, limit});
    call(rt, ctx, 0x088BD23Cu, {state}, {computed});
}

// Probes (once if the radius f12 is zero, else up to ten times with a radius of at least 5, growing by 1) the object at
// self + 0x1C for a position at least 5 away from the reference point (a3). Writes the x/y offset to t0, returns the radius.
void func_088BF1FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 mode = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    const u32 reference = argument(ctx, 3);
    const u32 output = argument(ctx, 4);
    float radius = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    s32 probes = 1;
    if (radius != 0.0f) {
        probes = 10;
        if (radius < 5.0f) radius = 5.0f;
    }
    const u32 links = self + 4u;
    const u32 key = word(rt, links + 0xCu);
    const u32 holder = word(rt, links + 8u);
    put(rt, frame.at(0u), 1u);
    put(rt, frame.at(0xCu), extra);
    put(rt, frame.at(8u), mode);
    const u32 settings = word(rt, self + 0x18u);
    const u32 object = word(rt, self + 0x1Cu);
    const u32 found = call(rt, ctx, 0x088DF13Cu, {holder, key});
    const float found_value = float_at(rt, found);
    const float start_x = float_at(rt, reference);
    const float start_y = float_at(rt, reference + 4u);
    const float start_z = float_at(rt, reference + 8u);
    put_float(rt, frame.at(0x10u), found_value);
    put_float(rt, frame.at(0x28u), start_x);
    put_float(rt, frame.at(0x2Cu), start_y);
    put_float(rt, frame.at(0x30u), start_z);
    put_float(rt, frame.at(0x14u), radius);
    if (mode != 4u) {
        put(rt, frame.at(4u), s8_at(rt, settings + 0x94u) == 1 ? 1u : 0u);
    } else {
        put(rt, frame.at(4u), 2u);
    }
    float dx = 0.0f;
    float dy = 0.0f;
    for (s32 probe = 0; probe < probes; ++probe) {
        const u32 source = call_virtual(rt, ctx, object, 0x1Cu, {object});
        call_virtual(rt, ctx, source, 8u, {source, object, frame.at(0u)});
        dx = float_at(rt, frame.at(0x28u)) - float_at(rt, reference);
        dy = float_at(rt, frame.at(0x2Cu)) - float_at(rt, reference + 4u);
        if (25.0f <= psp_mul(dx, dx) + psp_mul(dy, dy)) break;
        if (probe < probes - 1) {
            radius = radius + 1.0f;
            put_float(rt, frame.at(0x14u), radius);
        }
    }
    put_float(rt, output + 4u, dy);
    put_float(rt, output, dx);
    give_float(ctx, radius);
}

} // namespace st_088AC5AC
} // namespace gt::game

GT_DECOMP(0x088AC5ACu, gt::game::st_088AC5AC::func_088AC5AC, gt::ReturnKind::Word);
GT_DECOMP(0x088B04F4u, gt::game::st_088AC5AC::func_088B04F4, gt::ReturnKind::Word);
GT_DECOMP(0x088B16E0u, gt::game::st_088AC5AC::func_088B16E0, gt::ReturnKind::Word);
GT_DECOMP(0x088B3FC4u, gt::game::st_088AC5AC::func_088B3FC4, gt::ReturnKind::Word);
GT_DECOMP(0x088B4178u, gt::game::st_088AC5AC::func_088B4178, gt::ReturnKind::Word);
GT_DECOMP(0x088B4F3Cu, gt::game::st_088AC5AC::func_088B4F3C, gt::ReturnKind::Word);
GT_DECOMP(0x088B5414u, gt::game::st_088AC5AC::func_088B5414, gt::ReturnKind::Word);
GT_DECOMP(0x088B6908u, gt::game::st_088AC5AC::func_088B6908, gt::ReturnKind::Word);
GT_DECOMP(0x088B69ACu, gt::game::st_088AC5AC::func_088B69AC, gt::ReturnKind::Word);
GT_DECOMP(0x088B6AC8u, gt::game::st_088AC5AC::func_088B6AC8, gt::ReturnKind::Word);
GT_DECOMP(0x088BD574u, gt::game::st_088AC5AC::func_088BD574, gt::ReturnKind::Float);
GT_DECOMP(0x088BF1FCu, gt::game::st_088AC5AC::func_088BF1FC, gt::ReturnKind::Float);
