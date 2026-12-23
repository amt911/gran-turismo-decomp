// Structured rewrites of functions from 088A2A64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088A2A64 {

using namespace gt::game::structured;

namespace {

// The constructor body 0x088A7310 and 0x088A73E4 share: vtable, the member at +0xC, three 0x180-byte records from +0x38.
static void construct_car_parameter_319(Runtime &rt, AllegrexContext &ctx, u32 self) {
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC2BD0u);
    call(rt, ctx, 0x08958324u, {self + 0xCu});
    u32 record = self + 0x38u;
    for (s32 i = 0; i < 3; ++i) {
        call(rt, ctx, 0x0893600Cu, {record});
        record += 0x180u;
    }
    put(rt, self + 4u, 0x65000000u);  // 0x65 byte-swapped
    call(rt, ctx, 0x088A70CCu, {self});
    put(rt, self + 0x4D0u, 0u);
    put(rt, self + 0x4C0u, 0u);
    put(rt, self + 0x4C4u, 0u);
    put(rt, self + 0x4C8u, 0u);
    put8(rt, self + 0x4CCu, 0u);
}

// The bytes of each halfword exchanged (`wsbh`).
static u32 swap_bytes_in_halves_319(u32 value) {
    return (value & 0x00FF00FFu) << 8 | (value >> 8 & 0x00FF00FFu);
}

} // namespace

// Under the lock at self->4 + 4, copies the 0x34 bytes at `source` into self + 0x44 and sets the flag byte at self + 0x78.
void func_088A2A64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {word(rt, self + 4u) + 4u});
        for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
            u32 block[4];
            for (u32 i = 0u; i < 4u; ++i) block[i] = word(rt, source + offset + i * 4u);
            for (u32 i = 0u; i < 4u; ++i) put(rt, self + 0x44u + offset + i * 4u, block[i]);
        }
        put(rt, self + 0x74u, word(rt, source + 0x30u));
        give(ctx, 1u);
    }
    const u32 mutex = word(rt, self + 4u) + 4u;
    put8(rt, self + 0x78u, 1u);
    tail_call(ctx, guest::heap_unlock, {mutex});
}

// -1.0, or when the member at self + 0x18 is set, what 0x08945EF8 gives for it (and argument 1) divided by 1000.
void func_088A3B24(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    give_float(ctx, -1.0f);
    const u32 member = word(rt, argument(ctx, 0) + 0x18u);
    give(ctx, member);
    if (member == 0u) return;
    const float value = call_float(rt, ctx, 0x08945EF8u, {member, argument(ctx, 1)});
    give_float(ctx, value / 1000.0f);
}

// Stores the color of the object at self + 8 in self + 0x2FC, fills the 0x80-byte buffer at self + 0x1E8 and points self + 0x30 at that object.
void func_088A3FF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 inner = self + 8u;
    const u32 color = call(rt, ctx, guest::color, {inner});
    put(rt, self + 0x2FCu, color);
    call(rt, ctx, 0x088A60E8u, {inner, self + 0x1E8u, 0x80u});
    put(rt, self + 0x30u, inner);
}

// Converts the table at (*holder)->0x4C8 + 0x1C30 (a count, then per-entry data) into floats at `out`: a header of 2 * count,
// then 16 bytes per entry: two values over 100 and two halfwords over the largest halfword of the list at +0x1A (at least 1).
void func_088A5B3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = word(rt, word(rt, argument(ctx, 0)) + 0x4C8u) + 0x1C30u;
    u32 out = argument(ctx, 1);
    const s32 count = s32_at(rt, table);
    float largest = 1.0f;
    for (s32 i = 0; i < count; ++i) {
        const float value = static_cast<float>(u16_at(rt, table + 0x1Au + i * 2u));
        if (largest < value) largest = value;
    }
    const u32 doubled = static_cast<u32>(count) * 2u;
    put(rt, out, doubled);
    give(ctx, doubled);
    if (s32_at(rt, table) <= 0) return;
    s32 index = 0;
    do {
        const u32 wide = table + index * 4u;
        const u32 narrow = table + index * 2u;
        put_float(rt, out + 4u, float_at(rt, wide + 0x30u) / 100.0f);
        put_float(rt, out + 8u, static_cast<float>(u16_at(rt, narrow + 6u)) / largest);
        put_float(rt, out + 0xCu, float_at(rt, wide + 0x58u) / 100.0f);
        put_float(rt, out + 0x10u, static_cast<float>(u16_at(rt, narrow + 0x1Au)) / largest);
        out += 0x10u;
        ++index;
    } while (index < s32_at(rt, table));
    give(ctx, 0u);
}

// Writes the car parameter `*self` into `writer`: a list of 9 entries, one per slot (ids 100..108), then 0x088A5748 on it.
void func_088A5E5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 writer = argument(ctx, 1);
    u32 parameter;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x088A5D50u, {word(rt, self)});
        call(rt, ctx, 0x0892BF7Cu, {writer, 9u});
        for (u32 slot = 0u; slot != 9u; ++slot) {
            const u32 record = word(rt, word(rt, self) + 0x4C0u);
            call(rt, ctx, 0x0892C4B8u, {writer, record, slot, slot + 100u, 0xFFFFFFFFu});
        }
        parameter = word(rt, self);
    }
    tail_call(ctx, 0x088A5748u, {parameter});
}

// True when the two objects have the same 64-bit car code.
void func_088A5F00(Runtime &rt, AllegrexContext &ctx) {
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u64 first = call_wide(rt, ctx, guest::car_code, {argument(ctx, 0)});
    const u64 second = call_wide(rt, ctx, guest::car_code, {other});
    give(ctx, first == second ? 1u : 0u);
}

// Checks the saved data `buffer` (size must be 0x184: version 0x65, then 0x180 bytes) against the car parameter `*holder`:
// true when both versions are 0x65 and 0x08932558 gives the same pair for the loaded copy and for the selected block.
void func_088A6ABC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 buffer = argument(ctx, 1);
    const u32 size = argument(ctx, 2);
    GuestFrame frame(ctx, 0x1A0u);
    if (size != 0x184u) {
        give(ctx, 0u);
        return;
    }
    const u32 copy = frame.at(0u);
    call(rt, ctx, 0x0893600Cu, {copy});
    bool matches = false;
    if (word(rt, buffer) == 0x65u) {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            u32 block[4];
            for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(rt, buffer + 4u + offset + i * 4u);
            for (u32 i = 0u; i < 4u; ++i) put(rt, copy + offset + i * 4u, block[i]);
        }
        // The record's version is stored byte-swapped.
        if (word(rt, word(rt, holder) + 4u) == 0x65000000u) {
            const u64 loaded = call_wide(rt, ctx, 0x08932558u, {copy});
            const u32 parameter = word(rt, holder);
            const s32 selected = s8_at(rt, parameter + 8u);
            const u64 current = call_wide(rt, ctx, 0x08932558u, {parameter + selected * 384u + 0x38u});
            matches = loaded == current;
        }
    }
    call(rt, ctx, 0x08932448u, {copy});
    give(ctx, matches ? 1u : 0u);
}

// Refreshes the cached figures of the car parameter `*self`: power * 10 at +0x4BA, PP * 10000 at +0x4BC and, at +0x4BE,
// the word 0x08930EBC leaves beside the power (0xFFFF when it answers 0); all with the bytes swapped.
void func_088A6FB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 half = frame.at(0u);
    const u32 power = frame.at(4u);
    const u32 parameter = word(rt, self);
    const s32 selected = s8_at(rt, parameter + 8u);
    const u64 code = call_wide(rt, ctx, 0x08932558u, {parameter + selected * 384u + 0x38u});
    call(rt, ctx, guest::begin_info, {self});
    call(rt, ctx, guest::power, {self, power, half});
    const s32 tenths = gt::trunc_word(float_at(rt, power) * 10.0f);
    put16(rt, word(rt, self) + 0x4BAu, swap_bytes_in_halves_319(static_cast<u32>(tenths) & 0xFFFFu));
    const float pp = call_float(rt, ctx, guest::pp, {self, static_cast<u32>(tenths)});
    const s32 scaled_pp = gt::trunc_word(pp * 10000.0f);
    put16(rt, word(rt, self) + 0x4BCu, swap_bytes_in_halves_319(static_cast<u32>(scaled_pp) & 0xFFFFu));
    call(rt, ctx, guest::end_info, {self, static_cast<u32>(scaled_pp)});
    const u32 answer = call(rt, ctx, 0x08930EBCu,
                            {static_cast<u32>(code), static_cast<u32>(code >> 32), half, power});
    if (answer == 0u) {
        const u32 target = word(rt, self);
        put16(rt, target + 0x4BEu, 0xFFFFu);
        give(ctx, target);
        return;
    }
    const u32 swapped = swap_bytes_in_halves_319(word(rt, power));
    put16(rt, word(rt, self) + 0x4BEu, swapped);
    give(ctx, swapped);
}

// Constructs the car parameter object at `self`: vtable, its three records, version 0x65, and clears the fields from +0x4C0.
void func_088A7310(Runtime &rt, AllegrexContext &ctx) {
    construct_car_parameter_319(rt, ctx, argument(ctx, 0));
}

// The same construction as 0x088A7310 (the other copy of the constructor).
void func_088A73E4(Runtime &rt, AllegrexContext &ctx) {
    construct_car_parameter_319(rt, ctx, argument(ctx, 0));
}

// Makes a new 0x4D8-byte car parameter (`kind` != 0 picks the other allocator and vtable 0x08CC2BE8), stores it in out[0]
// and a static object, built on first use, in out[1]; then clears it.
void func_088A79AC(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 guard = 0x08D75F28u, shared = 0x08D75F30u;
    const u32 out = argument(ctx, 0);
    const u32 kind = argument(ctx, 1) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 parameter;
        if (kind != 0u) {
            parameter = call(rt, ctx, 0x08B2B3ECu, {0x4D8u, kind});
            call(rt, ctx, 0x088A73E4u, {parameter});
            put(rt, parameter, 0x08CC2BE8u);
        } else {
            parameter = call(rt, ctx, 0x08B62344u, {0x4D8u, kind});
            call(rt, ctx, 0x088A7310u, {parameter});
        }
        put(rt, out, parameter);
        if (s8_at(rt, guard) == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
            put(rt, shared, 0x08CC2C00u);
            give(ctx, 0x08CC2C00u);
            call(rt, ctx, 0x08B64494u, {guard});
        } else {
            give(ctx, 0x08D70000u);
        }
        put(rt, out + 4u, shared);
    }
    tail_call(ctx, guest::CarParameter_clear, {out});
}

// Calls 0x088FACE8 on the object at self->0x1C with the rectangle at self + 0 and the pair at self + 0x10 / 0x14; when
// that second word is negative, 0x088FAB84 first computes the pair from the centre of the rectangle.
void func_088AB5D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), first = argument(ctx, 1), second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x70u);
    u32 flags = word(rt, self + 0x10u);
    u32 count = word(rt, self + 0x14u);
    const u32 object = word(rt, self + 0x1Cu);
    if (signed_of(count) < 0) {
        const float sum_x = float_at(rt, self) + float_at(rt, self + 8u);
        const float sum_y = float_at(rt, self + 4u) + float_at(rt, self + 0xCu);
        const float raised = float_at(rt, self + 0x18u) + 1.0f;
        put(rt, frame.at(0x48u), 0xFFFFFFFFu);
        put_float(rt, frame.at(8u), sum_x * 0.5f);
        put_float(rt, frame.at(0xCu), raised);
        put_float(rt, frame.at(0x10u), sum_y * 0.5f);
        put(rt, frame.at(0x44u), 0u);
        const u32 found = call(rt, ctx, 0x088FAB84u,
                               {object, frame.at(0x14u), frame.at(8u), argument(ctx, 3), flags, count});
        if (found == 0u) return;
        count = word(rt, frame.at(0x48u));
        flags = word(rt, frame.at(0x44u));
        give(ctx, 0u);
    }
    const float height = float_at(rt, self + 0xCu);
    const float x = float_at(rt, self);
    const float y = float_at(rt, self + 4u);
    const float width = float_at(rt, self + 8u);
    put(rt, frame.at(4u), count);
    put(rt, frame.at(0u), flags);
    call(rt, ctx, 0x088FACE8u, {object, frame.at(0u), first, second, flags, count}, {x, y, width, height});
}

} // namespace st_088A2A64
} // namespace gt::game

GT_DECOMP(0x088A2A64u, gt::game::st_088A2A64::func_088A2A64, gt::ReturnKind::Word);
GT_DECOMP(0x088A3B24u, gt::game::st_088A2A64::func_088A3B24, gt::ReturnKind::Float);
GT_DECOMP(0x088A3FF0u, gt::game::st_088A2A64::func_088A3FF0, gt::ReturnKind::Word);
GT_DECOMP(0x088A5B3Cu, gt::game::st_088A2A64::func_088A5B3C, gt::ReturnKind::Word);
GT_DECOMP(0x088A5E5Cu, gt::game::st_088A2A64::func_088A5E5C, gt::ReturnKind::Word);
GT_DECOMP(0x088A5F00u, gt::game::st_088A2A64::func_088A5F00, gt::ReturnKind::Word);
GT_DECOMP(0x088A6ABCu, gt::game::st_088A2A64::func_088A6ABC, gt::ReturnKind::Word);
GT_DECOMP(0x088A6FB4u, gt::game::st_088A2A64::func_088A6FB4, gt::ReturnKind::Word);
GT_DECOMP(0x088A7310u, gt::game::st_088A2A64::func_088A7310, gt::ReturnKind::Word);
GT_DECOMP(0x088A73E4u, gt::game::st_088A2A64::func_088A73E4, gt::ReturnKind::Word);
GT_DECOMP(0x088A79ACu, gt::game::st_088A2A64::func_088A79AC, gt::ReturnKind::Word);
GT_DECOMP(0x088AB5D0u, gt::game::st_088A2A64::func_088AB5D0, gt::ReturnKind::Word);
