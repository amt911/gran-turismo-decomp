// Structured rewrites of functions from 0889F3A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889F3A8_r476 {

using namespace gt::game::structured;

namespace {

// The original keeps values in s0-s6 while it calls; its callees save them on their frames. hold(n, value) puts `value` in s<n>
// until the end of the scope.
struct HeldRegisters_r476 {
    AllegrexContext &context;
    u32 before[7];
    explicit HeldRegisters_r476(AllegrexContext &ctx) : context(ctx) {
        for (unsigned n = 0u; n < 7u; ++n) before[n] = context.gpr[16u + n];
    }
    ~HeldRegisters_r476() {
        for (unsigned n = 0u; n < 7u; ++n) context.gpr[16u + n] = before[n];
    }
    void hold(unsigned n, u32 value) { context.gpr[16u + n] = value; }
};

} // namespace

// Fills `self` (a0) from the virtual getters of `source` (a1): ids, floats, packed flag and count words and the entry
// arrays. `extended` (a2, low byte) also copies the 24-bit field, a byte and the 16-character name.
void func_0889F3A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 extended = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x70u);
    HeldRegisters_r476 held(ctx);
    held.hold(1u, source);
    held.hold(2u, self);
    held.hold(6u, extended);
    call(rt, ctx, 0x088CDC48u, {self, source});

    // The stack slot the last minimum picked stays in a1, so a getter called right after it receives it.
    u32 picked = 0u;
    const auto get = [&](u32 slot) {
        const u32 slot_address = picked;
        picked = 0u;
        if (slot_address != 0u) return call_virtual(rt, ctx, source, slot, {source, slot_address});
        return call_virtual(rt, ctx, source, slot, {source});
    };
    // The getters that are reached with the vtable in a1.
    const auto get_with_table = [&](u32 slot) { return call_virtual(rt, ctx, source, slot, {source, word(rt, source)}); };
    const auto insert = [&](u32 address, u32 value, unsigned position, unsigned size) {
        put(rt, address, with_bit_field(word(rt, address), value, position, size));
    };
    // min(getter, limit) through two stack slots: the limit is read back after the getter, which may have changed it.
    const auto capped = [&](u32 slot, s32 limit, u32 limit_offset) {
        put(rt, frame.at(limit_offset), static_cast<u32>(limit));
        const u32 value = get(slot);
        const s32 bound = s32_at(rt, frame.at(limit_offset));
        put(rt, frame.at(limit_offset - 4u), value);
        picked = frame.at(signed_of(value) < bound ? limit_offset - 4u : limit_offset);
        return word(rt, picked);
    };

    const u32 id_low = get(0x54u);
    put(rt, self + 0x50u, id_low);
    put(rt, self + 0x54u, given_high(ctx));

    struct Field {
        u32 slot, offset;
    };
    constexpr Field floats[] = {{0x58u, 0x58u}, {0x5Cu, 0x5Cu}, {0x60u, 0x60u}, {0x64u, 0x64u}, {0x68u, 0x68u},
                                {0x6Cu, 0x6Cu}, {0x70u, 0x70u}, {0x7Cu, 0x74u}, {0x90u, 0x78u}, {0xE0u, 0x7Cu},
                                {0xE4u, 0x80u}, {0xE8u, 0x84u}, {0xECu, 0x88u}};
    for (const Field &field : floats) {
        const float value = call_float(rt, ctx, word(rt, word(rt, source) + field.slot), {source});
        put_float(rt, self + field.offset, value);
    }
    put16(rt, self + 0xAB4u, get(0x80u));
    put16(rt, self + 0xAB6u, get(0x84u));

    const u32 flags = self + 0xAB8u;
    const u32 counts = self + 0xABCu;
    insert(flags, get(0x98u), 0u, 10u);
    insert(flags, get_with_table(0x94u), 25u, 1u);
    insert(flags, get_with_table(0xB4u), 10u, 4u);
    insert(flags, get_with_table(0xB8u), 14u, 7u);
    insert(flags, get_with_table(0xBCu), 21u, 4u);
    insert(flags, get_with_table(0xC0u), 26u, 1u);
    insert(flags, get_with_table(0xC4u), 27u, 1u);
    insert(flags, get_with_table(0xC8u), 28u, 1u);
    insert(flags, get_with_table(0xCCu), 29u, 1u);
    insert(flags, get_with_table(0xD0u), 30u, 1u);
    insert(flags, get_with_table(0xD4u), 31u, 1u);
    insert(counts, get_with_table(0xD8u), 0u, 1u);
    insert(counts, get_with_table(0xDCu), 1u, 1u);
    insert(counts, get_with_table(0xFCu), 2u, 1u);
    put_float(rt, self + 0x8Cu, call_float(rt, ctx, word(rt, word(rt, source) + 0xF0u), {source}));

    const u32 first_vector = frame.at(0x30u);
    const u32 second_vector = frame.at(0x3Cu);
    call_virtual(rt, ctx, source, 0x2Cu, {source, first_vector, second_vector});
    const float first_z = float_at(rt, first_vector + 8u);
    const float second_x = float_at(rt, second_vector);
    const float second_y = float_at(rt, second_vector + 4u);
    const float second_z = float_at(rt, second_vector + 8u);
    give_float(ctx, second_z);  // f0 stays on it: a float getter that leaves f0 alone stores this
    put_float(rt, self + 0x98u, second_x);
    put_float(rt, self + 0x94u, second_z);
    put_float(rt, self + 0x90u, -first_z);
    put_float(rt, self + 0x9Cu, second_y);

    insert(counts, capped(0x78u, 4, 0x2Cu), 3u, 3u);
    for (u32 i = 0u; i < bit_field(word(rt, counts), 3u, 3u); ++i) {
        picked = 0u;
        held.hold(0u, self + i * 4u);
        held.hold(3u, i + 1u);
        put_float(rt, self + 0xB8u + i * 4u, call_float(rt, ctx, word(rt, word(rt, source) + 0x74u), {source, i}));
        held.hold(0u, self + (i + 1u) * 4u);
    }
    insert(counts, capped(0xA0u, 4, 0x24u), 6u, 3u);
    for (u32 i = 0u; i < bit_field(word(rt, counts), 6u, 3u); ++i) {
        picked = 0u;
        held.hold(0u, self + i * 4u);
        held.hold(3u, i + 1u);
        put_float(rt, self + 0xC8u + i * 4u, call_float(rt, ctx, word(rt, word(rt, source) + 0x9Cu), {source, i}));
        held.hold(0u, self + (i + 1u) * 4u);
    }
    insert(counts, capped(0xACu, 4, 0x1Cu), 9u, 4u);
    for (u32 i = 0u; i < bit_field(word(rt, counts), 9u, 4u); ++i) {
        picked = 0u;
        const u32 out = self + 0x138u + i * 0x10u;
        held.hold(0u, out);
        held.hold(3u, i + 1u);
        call_virtual(rt, ctx, source, 0xA8u, {source, out, i});
        held.hold(0u, out + 0x10u);
    }
    insert(counts, capped(0x3Cu, 4, 0x14u), 13u, 3u);
    for (u32 i = 0u; i < bit_field(word(rt, counts), 13u, 3u); ++i) {
        picked = 0u;
        const u32 part_slot = self + 0x178u + i * 0xB8u;
        const u32 shape_slot = self + 0x458u + i * 0x24u;
        held.hold(0u, part_slot);
        held.hold(3u, shape_slot);
        held.hold(4u, i);
        held.hold(5u, self + i * 4u);
        const u32 part = call_virtual(rt, ctx, source, 0x40u, {source, i});
        held.hold(0u, part_slot + 0xB8u);
        if (part != 0u) call(rt, ctx, 0x088A84B0u, {part_slot, part});
        const u32 shape = call_virtual(rt, ctx, source, 0x44u, {source, i});
        held.hold(3u, shape_slot + 0x24u);
        if (shape != 0u) call(rt, ctx, 0x088CDD7Cu, {shape_slot, shape});
        held.hold(4u, i + 1u);
        put_float(rt, self + 0x4E8u + i * 4u, call_float(rt, ctx, word(rt, word(rt, source) + 0xA4u), {source, i}));
        held.hold(5u, self + (i + 1u) * 4u);
    }
    insert(counts, capped(0xF4u, 0x20, 0xCu), 16u, 6u);
    for (u32 i = 0u; i < bit_field(word(rt, counts), 16u, 6u); ++i) {
        picked = 0u;
        const u32 entry = self + 0x4F0u + i * 0x20u;
        held.hold(0u, entry);
        held.hold(3u, i);
        put8(rt, entry + 0x24u, call_virtual(rt, ctx, source, 0xF8u, {source, i, entry + 8u, entry + 0x18u}));
        held.hold(3u, i + 1u);
        held.hold(0u, entry + 0x20u);
    }

    const u32 sub = source + 4u;
    put(rt, frame.at(4u), 8u);
    held.hold(4u, sub);
    const u32 sub_count = picked != 0u ? call_virtual(rt, ctx, sub, 8u, {sub, picked}) : call_virtual(rt, ctx, sub, 8u, {sub});
    picked = 0u;
    const s32 sub_limit = s32_at(rt, frame.at(4u));
    put(rt, frame.at(0u), sub_count);
    insert(counts, word(rt, frame.at(signed_of(sub_count) < sub_limit ? 0u : 4u)), 22u, 4u);
    u32 last_word = 0u, from_end = 0u, to_end = 0u;
    for (u32 i = 0u; i < bit_field(word(rt, counts), 22u, 4u); ++i) {
        held.hold(0u, self + i * 0x30u);
        held.hold(3u, i);
        const u32 from = call_virtual(rt, ctx, sub, 0xCu, {sub, i});
        const u32 to = self + 0x8F8u + i * 0x30u;
        const bool aligned = ((from | to) & 3u) == 0u;
        for (u32 chunk = 0u; chunk < 0x30u; chunk += 0x10u) {
            u32 words[4];
            for (u32 k = 0u; k < 4u; ++k) words[k] = word(rt, from + chunk + k * 4u);
            for (u32 k = 0u; k < 4u; ++k) {
                if (aligned) put(rt, to + chunk + k * 4u, words[k]);
                else put_unaligned(rt, to + chunk + k * 4u, words[k]);
            }
            last_word = words[3];
        }
        from_end = from + 0x30u;
        to_end = to + 0x30u;
        held.hold(3u, i + 1u);
        held.hold(0u, self + (i + 1u) * 0x30u);
    }

    // After a copy, the last word and the two end pointers are still in the argument registers.
    const u32 last_flag = from_end != 0u ? call_virtual(rt, ctx, source, 0x100u, {source, last_word, to_end, from_end, from_end})
                                         : get(0x100u);
    put8(rt, self + 0xAC0u, last_flag);
    call_virtual(rt, ctx, source, 0x8Cu, {source, self + 0xA0u});
    call_virtual(rt, ctx, source, 0x110u, {source, self + 0xA78u, word(rt, source)});
    if (extended == 0u) return;
    insert(self + 0xAC0u, get(0x108u), 8u, 24u);
    put8(rt, self + 0xAC4u, get_with_table(0x10Cu));
    const u32 name = get(0x104u);
    call(rt, ctx, 0x08B7C830u, {self + 0xAC5u, name, 0x10u});
}

// Tells the object 0x088A2364 of `first` and `second`, then, for each that is not -1, stores the other's low byte in the
// byte table at *(this + 0xC).
void func_088A24D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088A2364u, {self, first});
    call(rt, ctx, 0x088A2364u, {self, second});
    // v0 is the second call's result unless a store below leaves its address there.
    if (first != 0xFFFFFFFFu) {
        const u32 address = word(rt, self + 0xCu) + first;
        give(ctx, address);
        put8(rt, address, second);
    }
    if (second != 0xFFFFFFFFu) {
        const u32 address = word(rt, self + 0xCu) + second;
        give(ctx, address);
        put8(rt, address, first);
    }
}

// Initializes the object at a0 for a1 items: vtable 0x08CC27E8, a block holding the count at +0 and a1 0x7C-byte items
// each set up by 0x088A0F44 (stored at +4), a 0x40-byte table from 0x08B62344 filled by 0x088A10B4 (stored at +8), and
// an a1-byte array at +0xC set to 0xFF. v0 ends as the address of the last filled byte.
void func_088A2B1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object, 0x08CC27E8u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x7Cu + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) call(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    }
    put(rt, object + 4u, items);
    const u32 table = call(rt, ctx, 0x08B62344u, {0x40u});
    call(rt, ctx, 0x088A10B4u, {table, count, word(rt, object + 4u)});
    put(rt, object + 8u, table);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (signed_of(count) > 0) {
        u32 end = bytes;
        for (u32 i = 0u; i != count; ++i) {
            end = word(rt, object + 0xCu) + i;
            put8(rt, end, 0xFFu);
        }
        give(ctx, end);
    }
}

} // namespace st_0889F3A8_r476
} // namespace gt::game

GT_DECOMP(0x0889F3A8u, gt::game::st_0889F3A8_r476::func_0889F3A8, gt::ReturnKind::Word);
GT_DECOMP(0x088A24D0u, gt::game::st_0889F3A8_r476::func_088A24D0, gt::ReturnKind::Word);
GT_DECOMP(0x088A2B1Cu, gt::game::st_0889F3A8_r476::func_088A2B1C, gt::ReturnKind::Word);
