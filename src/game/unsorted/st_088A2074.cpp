// Structured rewrites of functions from 088A2074 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A2074 {

using namespace gt::game::structured;

// Selects the object at self+0x44: with x != 0 one built by 0x088AFAF0 (flag self+0x40 = 1) that receives x, else a bare one
// with vtable 0x08CC2F00. It is then handed to the sinks at self+0x54 and self+0x50; y goes to 0x0894D094.
void func_088A2074(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 x = argument(ctx, 1);
    const u32 y = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    // The object being replaced is told to go (virtual slot 4).
    const auto drop_old = [&]() {
        const u32 old = word(rt, self + 0x44u);
        if (old != 0u) call_virtual(rt, ctx, old, 4u, {old});
    };
    if (x != 0u) {
        const u32 has_built = u8_at(rt, self + 0x40u);
        put(rt, self + 0x48u, x);
        if (has_built == 0u) {
            drop_old();
            const u32 created = call(rt, ctx, 0x08B62344u, {8u});
            call(rt, ctx, 0x088AFAF0u, {created});
            put(rt, self + 0x44u, created);
            put8(rt, self + 0x40u, 1u);
        }
        put(rt, word(rt, self + 0x44u) + 4u, x);
    } else if (u8_at(rt, self + 0x40u) != 0u) {
        drop_old();
        const u32 created = call(rt, ctx, 0x08B62344u, {4u});
        put(rt, created, 0x08CC2F00u);
        put(rt, self + 0x44u, created);
        put8(rt, self + 0x40u, 0u);
    }
    put(rt, word(rt, self + 0x54u) + 0x14u, word(rt, self + 0x44u));
    const u32 link = word(rt, self + 0x50u);
    put(rt, word(rt, self + 0x54u) + 0x18u, link);
    give(ctx, link);
    call(rt, ctx, 0x0894D094u, {word(rt, self + 0x54u), u8_at(rt, self + 0x18u), y, 1u});
    const u32 target = word(rt, self + 0x50u);
    give(ctx, target);
    if (target == 0u) return;
    put(rt, target + 0x14u, x);
    give(ctx, 1u);
    put8(rt, word(rt, self + 0x50u) + 0x20u, 1u);
}

// Sets the capacity of self to `count` and allocates each of its arrays and helper objects that is still missing.
// Returns the object at self+0x54.
void func_088A2CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 records = word(rt, self + 0x4Cu);
    put(rt, self + 0x14u, count);
    put(rt, self + 0x1Cu, 0u);
    if (records == 0u) put(rt, self + 0x4Cu, call(rt, ctx, 0x08B6461Cu, {count * 1680u}));
    // Pool: a 16-byte header (capacity at +0xC) followed by the 0x430-byte entries.
    if (word(rt, self + 8u) == 0u) {
        const u32 capacity = word(rt, self + 0x14u);
        const u32 header = call(rt, ctx, 0x08B6461Cu, {capacity * 1072u + 0x10u});
        put(rt, header + 0xCu, capacity);
        const u32 entries = header + 0x10u;
        for (u32 i = 0u; i != capacity; ++i) call(rt, ctx, 0x088A4D18u, {entries + i * 0x430u});
        put(rt, self + 8u, entries);
    }
    // A capacity word followed by the 0x14-byte entries.
    if (word(rt, self + 0x60u) == 0u) {
        const u32 capacity = word(rt, self + 0x14u);
        const u32 header = call(rt, ctx, 0x08B6461Cu, {capacity * 20u + 4u});
        put(rt, header, capacity);
        const u32 entries = header + 4u;
        for (u32 i = 0u; i != capacity; ++i) call(rt, ctx, 0x0892BF64u, {entries + i * 0x14u});
        put(rt, self + 0x60u, entries);
    }
    if (word(rt, self + 0x20u) == 0u) {
        put(rt, self + 0x20u, call(rt, ctx, 0x08B6461Cu, {word(rt, self + 0x14u) * 4u}));
        for (s32 i = 0; i < s32_at(rt, self + 0x14u); ++i) put(rt, word(rt, self + 0x20u) + static_cast<u32>(i) * 4u, 0u);
    }
    // Slot-in-use flags.
    if (word(rt, self + 0xCu) == 0u) {
        put(rt, self + 0xCu, call(rt, ctx, 0x08B6461Cu, {word(rt, self + 0x14u)}));
        for (s32 i = 0; i < s32_at(rt, self + 0x14u); ++i) put8(rt, word(rt, self + 0xCu) + static_cast<u32>(i), 0u);
    }
    // Key to slot table, -1 = none.
    if (word(rt, self + 0x10u) == 0u) {
        put(rt, self + 0x10u, call(rt, ctx, 0x08B6461Cu, {word(rt, self + 0x14u) * 2u}));
        for (s32 i = 0; i < s32_at(rt, self + 0x14u); ++i) {
            put16(rt, word(rt, self + 0x10u) + static_cast<u32>(i) * 2u, 0xFFFFu);
        }
    }
    if (word(rt, self + 0x44u) == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {8u});
        call(rt, ctx, 0x088AFAF0u, {created});
        put(rt, self + 0x44u, created);
        put8(rt, self + 0x40u, 1u);
    }
    if (word(rt, self + 0x50u) == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x24u});
        call(rt, ctx, 0x088AFA88u, {created});
        put(rt, self + 0x50u, created);
        call_virtual(rt, ctx, created, 8u, {created, word(rt, self + 0x14u)});
        call(rt, ctx, 0x088AF2A4u, {word(rt, self + 0x50u), 0x088A1444u, self});
    }
    if (word(rt, self + 0x3Cu) == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x10u});
        call(rt, ctx, 0x088A2BF8u, {created, word(rt, self + 0x14u)});
        put(rt, self + 0x3Cu, created);
    }
    if (word(rt, self + 0x54u) == 0u) {
        const u32 created = call(rt, ctx, 0x08B62344u, {0x3ECu});
        call(rt, ctx, 0x0894CCC4u, {created});
        const u32 capacity = word(rt, self + 0x14u);
        put(rt, self + 0x54u, created);
        call(rt, ctx, 0x0894CD28u, {created, capacity});
        const u32 field_3C = word(rt, self + 0x3Cu);
        put(rt, word(rt, self + 0x54u) + 0x1Cu, field_3C);
    }
    give(ctx, word(rt, self + 0x54u));
}

// When `flag` is set, reads four floats from the sub-object at object+0x18 and updates the parts at +0x270 and +0x318
// with them; `value` is passed on to 0x088A82F8 when 0x088A3844 says no.
void func_088A386C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x40u);
    if (flag == 0u) return;
    const u32 part = object + 0x270u;
    const u32 other_part = object + 0x318u;
    call(rt, ctx, 0x08955290u, {word(rt, object + 0x18u), frame.at(0u)});
    const float x = call_float(rt, ctx, 0x08955260u, {word(rt, object + 0x18u)});
    const float y = call_float(rt, ctx, 0x08955284u, {word(rt, object + 0x18u)});
    const float z = call_float(rt, ctx, 0x0895526Cu, {word(rt, object + 0x18u)});
    const float w = call_float(rt, ctx, 0x08955284u, {word(rt, object + 0x18u)});
    call(rt, ctx, 0x088AAAE0u, {part, frame.at(0u)}, {x, y, z, w});
    call(rt, ctx, 0x088A8420u, {other_part});
    const u32 state = call(rt, ctx, 0x088AA758u, {part});
    call(rt, ctx, 0x088A7C14u, {other_part, flag, state});
    if (call(rt, ctx, 0x088A3844u, {object}) == 0u) {
        const u32 result = call(rt, ctx, 0x088AA744u, {part});
        call(rt, ctx, 0x088A82F8u, {other_part, object + 0x20u, result, value});
    }
}

// Reads the state of the object at self+0x18 into `floats_out` (12 floats) and `words_out` (11 words), either may be null.
// Returns 1 (also in v1) when there is an object, else 0.
void func_088A3BD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 floats_out = argument(ctx, 1);
    const u32 words_out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = word(rt, self + 0x18u);
    if (source == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    call(rt, ctx, 0x0893C320u, {source, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)});
    if (floats_out != 0u) {
        const s32 head = signed_of(call(rt, ctx, 0x08949E8Cu, {word(rt, self + 0x18u)}));
        const s32 third = s32_at(rt, frame.at(0xCu));
        const s32 second = s32_at(rt, frame.at(8u));
        put_float(rt, floats_out, static_cast<float>(head));
        put_float(rt, floats_out + 4u, static_cast<float>(second));
        put_float(rt, floats_out + 8u, static_cast<float>(third));
        const float field_0C = call_float(rt, ctx, 0x08955334u, {word(rt, self + 0x18u)});
        const s32 first = s32_at(rt, frame.at(4u));
        put_float(rt, floats_out + 0xCu, field_0C);
        put_float(rt, floats_out + 0x10u, static_cast<float>(first));
        put_float(rt, floats_out + 0x14u, call_float(rt, ctx, 0x0895596Cu, {word(rt, self + 0x18u)}));
        put_float(rt, floats_out + 0x18u, call_float(rt, ctx, 0x08955960u, {word(rt, self + 0x18u)}));
        put_float(rt, floats_out + 0x1Cu, call_float(rt, ctx, 0x08955978u, {word(rt, self + 0x18u)}));
        put_float(rt, floats_out + 0x20u, call_float(rt, ctx, 0x089558C8u, {word(rt, self + 0x18u), 0u}));
        put_float(rt, floats_out + 0x24u, call_float(rt, ctx, 0x089559D0u, {word(rt, self + 0x18u)}, {0.0f}));
        put_float(rt, floats_out + 0x28u, call_float(rt, ctx, 0x089564FCu, {word(rt, self + 0x18u)}));
        put_float(rt, floats_out + 0x2Cu, call_float(rt, ctx, 0x08955984u, {word(rt, self + 0x18u)}));
    }
    if (words_out != 0u) {
        const u32 head = word(rt, frame.at(0u));
        put(rt, words_out + 0x28u, head);
        give(ctx, head);
        // The getter of each word, in the order of the words.
        static constexpr u32 getters[] = {0x0895534Cu, 0x08955540u, 0x089554C8u, 0x08955760u, 0x0895541Cu,
                                          0x0895589Cu, 0x0895587Cu, 0x08955888u, 0x08955894u, 0x08955208u};
        u32 slot = words_out;
        for (const u32 getter : getters) {
            put(rt, slot, call(rt, ctx, getter, {word(rt, self + 0x18u)}));
            slot += 4u;
        }
    }
    give_pair(ctx, 1u, 1u);
}

// Destructor of self: frees the two buffers at +0x338 and +0x32C, releases the listener at +0x274, destroys the two arrays
// of four members and leaves the base vtables behind.
void func_088A5160(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    put(rt, self, 0x08CC29A8u);
    call(rt, ctx, 0x088A3750u, {self});
    put(rt, self + 0x318u, 0x08CC2C30u);
    put(rt, self + 0x31Cu, 0x08CC2C4Cu);
    call(rt, ctx, 0x088A8420u, {self + 0x318u});
    call(rt, ctx, 0x08BAE078u, {word(rt, self + 0x338u), word(rt, self + 0x33Cu), frame.at(1u)});
    const u32 buffer = word(rt, self + 0x338u);
    if (buffer != 0u) call(rt, ctx, guest::free, {buffer});
    call(rt, ctx, 0x08BAC238u, {word(rt, self + 0x32Cu), word(rt, self + 0x330u), frame.at(0u)});
    const u32 other_buffer = word(rt, self + 0x32Cu);
    if (other_buffer != 0u) call(rt, ctx, guest::free, {other_buffer});
    put(rt, self + 0x31Cu, 0x08CC2A98u);
    put(rt, self + 0x318u, 0x08CC2AB0u);
    const u32 listener = word(rt, self + 0x274u);
    if (listener != 0u) {
        call_virtual(rt, ctx, listener, 0u, {listener, word(rt, self + 0x270u)});
        put(rt, self + 0x274u, 0u);
        put(rt, self + 0x270u, 0u);
    }
    put(rt, self + 0x20u, 0x08CC2CB8u);
    put(rt, self + 0x24u, 0x08CC2DDCu);
    // Members of 12 bytes at +0x134 and of 28 bytes at +0xC4, last first.
    for (u32 i = 4u; i != 0u; --i) {
        const u32 member = self + 0x134u + (i - 1u) * 0xCu;
        call_virtual(rt, ctx, member, 0u, {member});
    }
    for (u32 i = 4u; i != 0u; --i) {
        const u32 member = self + 0xC4u + (i - 1u) * 0x1Cu;
        call_virtual(rt, ctx, member, 0u, {member});
    }
    put(rt, self + 0x20u, 0x08CBF428u);
    put(rt, self + 0x24u, 0x08CC16A0u);
    put(rt, self + 0x10u, 0x08CC2AD8u);
    call(rt, ctx, 0x088A7548u, {self + 8u});
    put(rt, self, 0x08CC2AE8u);
    give(ctx, 0x08CC2AE8u);
}

// Copies the record at `source` into `destination` (the three 0x180-byte rows at +0x38 through 0x08932450).
// Returns the word at +0x4D0.
void func_088A5450(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 field_04 = word(rt, source + 4u);
    u32 head[4];
    for (u32 i = 0u; i < 4u; ++i) head[i] = u8_at(rt, source + 8u + i);
    put(rt, destination + 4u, field_04);
    for (u32 i = 0u; i < 4u; ++i) put8(rt, destination + 8u + i, head[i]);
    for (u32 row = 0u; row < 3u; ++row) {
        const u32 offset = 0x38u + row * 0x180u;
        call(rt, ctx, 0x08932450u, {destination + offset, source + offset});
    }
    u32 words[8];
    for (u32 i = 0u; i < 8u; ++i) words[i] = word(rt, source + 0xCu + i * 4u);
    const u32 half_4BA = u16_at(rt, source + 0x4BAu);
    const u32 half_4BC = u16_at(rt, source + 0x4BCu);
    u32 flags[4];
    for (u32 i = 0u; i < 4u; ++i) flags[i] = u8_at(rt, source + 0x2Cu + i);
    const u32 field_30 = word(rt, source + 0x30u);
    const u32 half_4B8 = u16_at(rt, source + 0x4B8u);
    const u32 half_4BE = u16_at(rt, source + 0x4BEu);
    put(rt, destination + 0xCu, words[0]);
    put16(rt, destination + 0x4BAu, half_4BA);
    put16(rt, destination + 0x4BCu, half_4BC);
    for (u32 i = 1u; i < 8u; ++i) put(rt, destination + 0xCu + i * 4u, words[i]);
    for (u32 i = 0u; i < 4u; ++i) put8(rt, destination + 0x2Cu + i, flags[i]);
    put(rt, destination + 0x30u, field_30);
    put16(rt, destination + 0x4B8u, half_4B8);
    put16(rt, destination + 0x4BEu, half_4BE);
    const u32 field_4D0 = word(rt, source + 0x4D0u);
    put(rt, destination + 0x4D0u, field_4D0);
    give(ctx, field_4D0);
}

// Clears the 12 entries of three halfword columns at `table`, then fills it from the data of `object`: the count, a float
// column scaled by 3.6 and two halfword columns. Returns count + 1 when that is not positive, else 0.
void func_088A5C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 table = argument(ctx, 1);
    const u32 data = word(rt, word(rt, object) + 0x4C8u) + 0x1C30u;
    for (u32 i = 0u; i < 12u; ++i) {
        const u32 entry = table + i * 2u;
        put16(rt, entry + 4u, 0u);
        put16(rt, entry + 0x1Cu, 0u);
        put16(rt, entry + 0x34u, 0u);
    }
    put(rt, table, word(rt, data));
    s32 end = signed_of(word(rt, data) + 1u);
    if (end <= 0) {
        give(ctx, static_cast<u32>(end));
        return;
    }
    s32 index = 0;
    do {
        const u32 step = static_cast<u32>(index);
        const float speed = float_at(rt, data + 0x54u + step * 4u);
        put16(rt, table + 4u + step * 2u, static_cast<u32>(gt::trunc_word(speed * 3.6f)));
        put16(rt, table + 0x1Cu + step * 2u, u16_at(rt, data + 4u + step * 2u));
        put16(rt, table + 0x34u + step * 2u, u16_at(rt, data + 0x18u + step * 2u));
        end = signed_of(word(rt, data) + 1u);
        ++index;
    } while (index < end);
    give(ctx, 0u);
}

} // namespace st_088A2074
} // namespace gt::game

GT_DECOMP(0x088A2074u, gt::game::st_088A2074::func_088A2074, gt::ReturnKind::Word);
GT_DECOMP(0x088A2CD4u, gt::game::st_088A2074::func_088A2CD4, gt::ReturnKind::Word);
GT_DECOMP(0x088A386Cu, gt::game::st_088A2074::func_088A386C, gt::ReturnKind::Word);
GT_DECOMP(0x088A3BD0u, gt::game::st_088A2074::func_088A3BD0, gt::ReturnKind::Word);
GT_DECOMP(0x088A5160u, gt::game::st_088A2074::func_088A5160, gt::ReturnKind::Word);
GT_DECOMP(0x088A5450u, gt::game::st_088A2074::func_088A5450, gt::ReturnKind::Word);
GT_DECOMP(0x088A5C18u, gt::game::st_088A2074::func_088A5C18, gt::ReturnKind::Word);
