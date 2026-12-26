// Structured rewrites of functions from 088A2074 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Selects the object at self+0x44: with x != 0 one built by 0x088AFAF0 (flag self+0x40 = 1) that receives x, else a bare one
// with vtable 0x08CC2F00. It is then handed to the sinks at self+0x54 and self+0x50; y goes to 0x0894D094.
GT_FUNCTION(0x088A2074u, func_088A2074, Word, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x20u);
    // The object being replaced is told to go (virtual slot 4).
    const auto drop_old = [&]() {
        const u32 old = word(game, self + 0x44u);
        if (old != 0u) call_virtual(game, old, 4u, {old});
    };
    if (x != 0u) {
        const u32 has_built = u8_at(game, self + 0x40u);
        put(game, self + 0x48u, x);
        if (has_built == 0u) {
            drop_old();
            const u32 created = static_cast<u32>(func_08B62344(game, 8u));
            func_088AFAF0(game, created);
            put(game, self + 0x44u, created);
            put8(game, self + 0x40u, 1u);
        }
        put(game, word(game, self + 0x44u) + 4u, x);
    } else if (u8_at(game, self + 0x40u) != 0u) {
        drop_old();
        const u32 created = static_cast<u32>(func_08B62344(game, 4u));
        put(game, created, 0x08CC2F00u);
        put(game, self + 0x44u, created);
        put8(game, self + 0x40u, 0u);
    }
    put(game, word(game, self + 0x54u) + 0x14u, word(game, self + 0x44u));
    const u32 link = word(game, self + 0x50u);
    put(game, word(game, self + 0x54u) + 0x18u, link);
    func_0894D094(game, word(game, self + 0x54u), u8_at(game, self + 0x18u), y, 1u);
    const u32 target = word(game, self + 0x50u);
    if (target == 0u) return target;
    put(game, target + 0x14u, x);
    put8(game, word(game, self + 0x50u) + 0x20u, 1u);
    return 1u;
}

// Sets the capacity of self to `count` and allocates each of its arrays and helper objects that is still missing.
// Returns the object at self+0x54.
GT_FUNCTION(0x088A2CD4u, func_088A2CD4, Void, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 records = word(game, self + 0x4Cu);
    put(game, self + 0x14u, count);
    put(game, self + 0x1Cu, 0u);
    if (records == 0u) put(game, self + 0x4Cu, static_cast<u32>(func_08B6461C(game, count * 1680u)));
    // Pool: a 16-byte header (capacity at +0xC) followed by the 0x430-byte entries.
    if (word(game, self + 8u) == 0u) {
        const u32 capacity = word(game, self + 0x14u);
        const u32 header = static_cast<u32>(func_08B6461C(game, capacity * 1072u + 0x10u));
        put(game, header + 0xCu, capacity);
        const u32 entries = header + 0x10u;
        for (u32 i = 0u; i != capacity; ++i) func_088A4D18(game, entries + i * 0x430u);
        put(game, self + 8u, entries);
    }
    // A capacity word followed by the 0x14-byte entries.
    if (word(game, self + 0x60u) == 0u) {
        const u32 capacity = word(game, self + 0x14u);
        const u32 header = static_cast<u32>(func_08B6461C(game, capacity * 20u + 4u));
        put(game, header, capacity);
        const u32 entries = header + 4u;
        for (u32 i = 0u; i != capacity; ++i) func_0892BF64(game, entries + i * 0x14u);
        put(game, self + 0x60u, entries);
    }
    if (word(game, self + 0x20u) == 0u) {
        put(game, self + 0x20u, static_cast<u32>(func_08B6461C(game, word(game, self + 0x14u) * 4u)));
        for (s32 i = 0; i < s32_at(game, self + 0x14u); ++i) put(game, word(game, self + 0x20u) + static_cast<u32>(i) * 4u, 0u);
    }
    // Slot-in-use flags.
    if (word(game, self + 0xCu) == 0u) {
        put(game, self + 0xCu, static_cast<u32>(func_08B6461C(game, word(game, self + 0x14u))));
        for (s32 i = 0; i < s32_at(game, self + 0x14u); ++i) put8(game, word(game, self + 0xCu) + static_cast<u32>(i), 0u);
    }
    // Key to slot table, -1 = none.
    if (word(game, self + 0x10u) == 0u) {
        put(game, self + 0x10u, static_cast<u32>(func_08B6461C(game, word(game, self + 0x14u) * 2u)));
        for (s32 i = 0; i < s32_at(game, self + 0x14u); ++i) {
            put16(game, word(game, self + 0x10u) + static_cast<u32>(i) * 2u, 0xFFFFu);
        }
    }
    if (word(game, self + 0x44u) == 0u) {
        const u32 created = static_cast<u32>(func_08B62344(game, 8u));
        func_088AFAF0(game, created);
        put(game, self + 0x44u, created);
        put8(game, self + 0x40u, 1u);
    }
    if (word(game, self + 0x50u) == 0u) {
        const u32 created = static_cast<u32>(func_08B62344(game, 0x24u));
        func_088AFA88(game, created);
        put(game, self + 0x50u, created);
        call_virtual(game, created, 8u, {created, word(game, self + 0x14u)});
        func_088AF2A4(game, word(game, self + 0x50u), 0x088A1444u, self);
    }
    if (word(game, self + 0x3Cu) == 0u) {
        const u32 created = static_cast<u32>(func_08B62344(game, 0x10u));
        func_088A2BF8(game, created, word(game, self + 0x14u));
        put(game, self + 0x3Cu, created);
    }
    if (word(game, self + 0x54u) == 0u) {
        const u32 created = static_cast<u32>(func_08B62344(game, 0x3ECu));
        func_0894CCC4(game, created);
        const u32 capacity = word(game, self + 0x14u);
        put(game, self + 0x54u, created);
        func_0894CD28(game, created, capacity);
        const u32 field_3C = word(game, self + 0x3Cu);
        put(game, word(game, self + 0x54u) + 0x1Cu, field_3C);
    }
}

// When `flag` is set, reads four floats from the sub-object at object+0x18 and updates the parts at +0x270 and +0x318
// with them; `value` is passed on to 0x088A82F8 when 0x088A3844 says no.
GT_FUNCTION(0x088A386Cu, func_088A386C, Void, (Game &game, u32 object, u32 flag, u32 value)) {
    Frame frame(game, 0x40u);
    if (flag == 0u) return;
    const u32 part = object + 0x270u;
    const u32 other_part = object + 0x318u;
    func_08955290(game, word(game, object + 0x18u), frame.at(0u));
    const float x = func_08955260(game, word(game, object + 0x18u));
    const float y = func_08955284(game, word(game, object + 0x18u));
    const float z = func_0895526C(game, word(game, object + 0x18u));
    const float w = func_08955284(game, word(game, object + 0x18u));
    func_088AAAE0(game, part, frame.at(0u), x, y, z, w);
    func_088A8420(game, other_part);
    const u32 state = func_088AA758(game, part);
    func_088A7C14(game, other_part, flag, state);
    if (func_088A3844(game, object) == 0u) {
        const u32 result = func_088AA744(game, part);
        func_088A82F8(game, other_part, object + 0x20u, result, value);
    }
}

// Reads the state of the object at self+0x18 into `floats_out` (12 floats) and `words_out` (11 words), either may be null.
// Returns 1 (also in v1) when there is an object, else 0.
GT_FUNCTION(0x088A3BD0u, func_088A3BD0, Void, (Game &game, u32 self, u32 floats_out, u32 words_out)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, self + 0x18u);
    if (source == 0u) {
        return;
    }
    func_0893C320(game, source, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu));
    if (floats_out != 0u) {
        const s32 head = signed_of(func_08949E8C(game, word(game, self + 0x18u)));
        const s32 third = s32_at(game, frame.at(0xCu));
        const s32 second = s32_at(game, frame.at(8u));
        put_float(game, floats_out, static_cast<float>(head));
        put_float(game, floats_out + 4u, static_cast<float>(second));
        put_float(game, floats_out + 8u, static_cast<float>(third));
        const float field_0C = func_08955334(game, word(game, self + 0x18u));
        const s32 first = s32_at(game, frame.at(4u));
        put_float(game, floats_out + 0xCu, field_0C);
        put_float(game, floats_out + 0x10u, static_cast<float>(first));
        put_float(game, floats_out + 0x14u, func_0895596C(game, word(game, self + 0x18u)));
        put_float(game, floats_out + 0x18u, func_08955960(game, word(game, self + 0x18u)));
        put_float(game, floats_out + 0x1Cu, func_08955978(game, word(game, self + 0x18u)));
        put_float(game, floats_out + 0x20u, func_089558C8(game, word(game, self + 0x18u), 0u));
        put_float(game, floats_out + 0x24u, func_089559D0(game, word(game, self + 0x18u), 0.0f));
        put_float(game, floats_out + 0x28u, func_089564FC(game, word(game, self + 0x18u)));
        put_float(game, floats_out + 0x2Cu, func_08955984(game, word(game, self + 0x18u)));
    }
    if (words_out != 0u) {
        const u32 head = word(game, frame.at(0u));
        put(game, words_out + 0x28u, head);
        // The getter of each word, in the order of the words.
        static constexpr u32 getters[] = {0x0895534Cu, 0x08955540u, 0x089554C8u, 0x08955760u, 0x0895541Cu,
                                          0x0895589Cu, 0x0895587Cu, 0x08955888u, 0x08955894u, 0x08955208u};
        u32 slot = words_out;
        for (const u32 getter : getters) {
            put(game, slot, call_address(game, getter, {word(game, self + 0x18u)}).v0);
            slot += 4u;
        }
    }
}

// Destructor of self: frees the two buffers at +0x338 and +0x32C, releases the listener at +0x274, destroys the two arrays
// of four members and leaves the base vtables behind.
GT_FUNCTION(0x088A5160u, func_088A5160, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0x08CC29A8u);
    func_088A3750(game, self);
    put(game, self + 0x318u, 0x08CC2C30u);
    put(game, self + 0x31Cu, 0x08CC2C4Cu);
    func_088A8420(game, self + 0x318u);
    func_08BAE078(game, word(game, self + 0x338u), word(game, self + 0x33Cu));
    const u32 buffer = word(game, self + 0x338u);
    if (buffer != 0u) gt_libc_free(game, buffer);
    func_08BAC238(game, word(game, self + 0x32Cu), word(game, self + 0x330u));
    const u32 other_buffer = word(game, self + 0x32Cu);
    if (other_buffer != 0u) gt_libc_free(game, other_buffer);
    put(game, self + 0x31Cu, 0x08CC2A98u);
    put(game, self + 0x318u, 0x08CC2AB0u);
    const u32 listener = word(game, self + 0x274u);
    if (listener != 0u) {
        call_virtual(game, listener, 0u, {listener, word(game, self + 0x270u)});
        put(game, self + 0x274u, 0u);
        put(game, self + 0x270u, 0u);
    }
    put(game, self + 0x20u, 0x08CC2CB8u);
    put(game, self + 0x24u, 0x08CC2DDCu);
    // Members of 12 bytes at +0x134 and of 28 bytes at +0xC4, last first.
    for (u32 i = 4u; i != 0u; --i) {
        const u32 member = self + 0x134u + (i - 1u) * 0xCu;
        call_virtual(game, member, 0u, {member});
    }
    for (u32 i = 4u; i != 0u; --i) {
        const u32 member = self + 0xC4u + (i - 1u) * 0x1Cu;
        call_virtual(game, member, 0u, {member});
    }
    put(game, self + 0x20u, 0x08CBF428u);
    put(game, self + 0x24u, 0x08CC16A0u);
    put(game, self + 0x10u, 0x08CC2AD8u);
    func_088A7548(game, self + 8u);
    put(game, self, 0x08CC2AE8u);
    return 0x08CC2AE8u;
}

// Copies the record at `source` into `destination` (the three 0x180-byte rows at +0x38 through 0x08932450).
// Returns the word at +0x4D0.
GT_FUNCTION(0x088A5450u, func_088A5450, Word, (Game &game, u32 destination, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 field_04 = word(game, source + 4u);
    u32 head[4];
    for (u32 i = 0u; i < 4u; ++i) head[i] = u8_at(game, source + 8u + i);
    put(game, destination + 4u, field_04);
    for (u32 i = 0u; i < 4u; ++i) put8(game, destination + 8u + i, head[i]);
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = 0x38u + row * 0x180u;
        func_08932450(game, destination + offset, source + offset);
    }
    u32 words[8];
    for (u32 i = 0u; i < 8u; ++i) words[i] = word(game, source + 0xCu + i * 4u);
    const u32 half_4BA = u16_at(game, source + 0x4BAu);
    const u32 half_4BC = u16_at(game, source + 0x4BCu);
    u32 flags[4];
    for (u32 i = 0u; i < 4u; ++i) flags[i] = u8_at(game, source + 0x2Cu + i);
    const u32 field_30 = word(game, source + 0x30u);
    const u32 half_4B8 = u16_at(game, source + 0x4B8u);
    const u32 half_4BE = u16_at(game, source + 0x4BEu);
    put(game, destination + 0xCu, words[0]);
    put16(game, destination + 0x4BAu, half_4BA);
    put16(game, destination + 0x4BCu, half_4BC);
    for (u32 i = 1u; i < 8u; ++i) put(game, destination + 0xCu + i * 4u, words[i]);
    for (u32 i = 0u; i < 4u; ++i) put8(game, destination + 0x2Cu + i, flags[i]);
    put(game, destination + 0x30u, field_30);
    put16(game, destination + 0x4B8u, half_4B8);
    put16(game, destination + 0x4BEu, half_4BE);
    const u32 field_4D0 = word(game, source + 0x4D0u);
    put(game, destination + 0x4D0u, field_4D0);
    return field_4D0;
}

// Clears the 12 entries of three halfword columns at `table`, then fills it from the data of `object`: the count, a float
// column scaled by 3.6 and two halfword columns. Returns count + 1 when that is not positive, else 0.
GT_FUNCTION(0x088A5C18u, func_088A5C18, Void, (Game &game, u32 object, u32 table)) {
    const u32 data = word(game, word(game, object) + 0x4C8u) + 0x1C30u;
    for (u32 i = 0u; i < 12u; ++i) {
        const u32 entry = table + i * 2u;
        put16(game, entry + 4u, 0u);
        put16(game, entry + 0x1Cu, 0u);
        put16(game, entry + 0x34u, 0u);
    }
    put(game, table, word(game, data));
    s32 end = signed_of(word(game, data) + 1u);
    if (end <= 0) {
        return;
    }
    s32 index = 0;
    do {
        const u32 step = static_cast<u32>(index);
        const float speed = float_at(game, data + 0x54u + step * 4u);
        put16(game, table + 4u + step * 2u, static_cast<u32>(gt::trunc_word(speed * 3.6f)));
        put16(game, table + 0x1Cu + step * 2u, u16_at(game, data + 4u + step * 2u));
        put16(game, table + 0x34u + step * 2u, u16_at(game, data + 0x18u + step * 2u));
        end = signed_of(word(game, data) + 1u);
        ++index;
    } while (index < end);
}

} // namespace gt::game
