// Structured rewrites of functions from 088A2A64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088A.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088A2A64
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088A2A64;

// Under the lock at self->4 + 4, copies the 0x34 bytes at `source` into self + 0x44 and sets the flag byte at self + 0x78.
GT_FUNCTION(0x088A2A64u, func_088A2A64, Word, (Game &game, u32 self, u32 source)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, word(game, self + 4u) + 4u);
        for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
            u32 block[4];
            for (u32 i = 0u; i < 4u; ++i) block[i] = word(game, source + offset + i * 4u);
            for (u32 i = 0u; i < 4u; ++i) put(game, self + 0x44u + offset + i * 4u, block[i]);
        }
        put(game, self + 0x74u, word(game, source + 0x30u));
    }
    const u32 mutex = word(game, self + 4u) + 4u;
    put8(game, self + 0x78u, 1u);
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// -1.0, or when the member at self + 0x18 is set, what 0x08945EF8 gives for it (and argument 1) divided by 1000.
GT_FUNCTION(0x088A3B24u, func_088A3B24, Float, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 member = word(game, a0 + 0x18u);
    if (member == 0u) return -1.0f;
    const float value = func_08945EF8(game, member, a1);
    return value / 1000.0f;
}

// Converts the table at (*holder)->0x4C8 + 0x1C30 (a count, then per-entry data) into floats at `out`: a header of 2 * count,
// then 16 bytes per entry: two values over 100 and two halfwords over the largest halfword of the list at +0x1A (at least 1).
GT_FUNCTION(0x088A5B3Cu, func_088A5B3C, Void, (Game &game, u32 a0, u32 out)) {
    const u32 table = word(game, word(game, a0) + 0x4C8u) + 0x1C30u;
    const s32 count = s32_at(game, table);
    float largest = 1.0f;
    for (s32 i = 0; i < count; ++i) {
        const float value = static_cast<float>(u16_at(game, table + 0x1Au + i * 2u));
        if (largest < value) largest = value;
    }
    const u32 doubled = static_cast<u32>(count) * 2u;
    put(game, out, doubled);
    if (s32_at(game, table) <= 0) return;
    s32 index = 0;
    do {
        const u32 wide = table + index * 4u;
        const u32 narrow = table + index * 2u;
        put_float(game, out + 4u, float_at(game, wide + 0x30u) / 100.0f);
        put_float(game, out + 8u, static_cast<float>(u16_at(game, narrow + 6u)) / largest);
        put_float(game, out + 0xCu, float_at(game, wide + 0x58u) / 100.0f);
        put_float(game, out + 0x10u, static_cast<float>(u16_at(game, narrow + 0x1Au)) / largest);
        out += 0x10u;
        ++index;
    } while (index < s32_at(game, table));
}

// Writes the car parameter `*self` into `writer`: a list of 9 entries, one per slot (ids 100..108), then 0x088A5748 on it.
GT_FUNCTION(0x088A5E5Cu, func_088A5E5C, Void, (Game &game, u32 self, u32 writer)) {
    u32 parameter;
    {
        Frame frame(game, 0x20u);
        func_088A5D50(game, word(game, self));
        func_0892BF7C(game, writer, 9u);
        for (u32 slot = 0u; slot != 9u; ++slot) {
            const u32 record = word(game, word(game, self) + 0x4C0u);
            func_0892C4B8(game, writer, record, slot, slot + 100u);
        }
        parameter = word(game, self);
    }
    func_088A5748(game, parameter);
}

// True when the two objects have the same 64-bit car code.
GT_FUNCTION(0x088A5F00u, func_088A5F00, Word, (Game &game, u32 a0, u32 other)) {
    Frame frame(game, 0x10u);
    const u64 first = CarParameter_car_code(game, a0);
    const u64 second = CarParameter_car_code(game, other);
    return first == second ? 1u : 0u;
}

// Checks the saved data `buffer` (size must be 0x184: version 0x65, then 0x180 bytes) against the car parameter `*holder`:
// true when both versions are 0x65 and 0x08932558 gives the same pair for the loaded copy and for the selected block.
GT_FUNCTION(0x088A6ABCu, func_088A6ABC, Word, (Game &game, u32 holder, u32 buffer, u32 size)) {
    Frame frame(game, 0x1A0u);
    if (size != 0x184u) {
        return 0u;
    }
    const u32 copy = frame.at(0u);
    func_0893600C(game, copy);
    bool matches = false;
    if (word(game, buffer) == 0x65u) {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            u32 block[4];
            for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(game, buffer + 4u + offset + i * 4u);
            for (u32 i = 0u; i < 4u; ++i) put(game, copy + offset + i * 4u, block[i]);
        }
        // The record's version is stored byte-swapped.
        if (word(game, word(game, holder) + 4u) == 0x65000000u) {
            const u64 loaded = func_08932558(game, copy);
            const u32 parameter = word(game, holder);
            const s32 selected = s8_at(game, parameter + 8u);
            const u64 current = func_08932558(game, parameter + selected * 384u + 0x38u);
            matches = loaded == current;
        }
    }
    func_08932448(game);
    return matches ? 1u : 0u;
}

// Refreshes the cached figures of the car parameter `*self`: power * 10 at +0x4BA, PP * 10000 at +0x4BC and, at +0x4BE,
// the word 0x08930EBC leaves beside the power (0xFFFF when it answers 0); all with the bytes swapped.
GT_FUNCTION(0x088A6FB4u, func_088A6FB4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 half = frame.at(0u);
    const u32 power = frame.at(4u);
    const u32 parameter = word(game, self);
    const s32 selected = s8_at(game, parameter + 8u);
    const u64 code = func_08932558(game, parameter + selected * 384u + 0x38u);
    CarParameter_begin_info(game, self);
    CarParameter_power(game, self, power, half);
    const s32 tenths = gt::trunc_word(float_at(game, power) * 10.0f);
    put16(game, word(game, self) + 0x4BAu, swap_bytes_in_halves_319(static_cast<u32>(tenths) & 0xFFFFu));
    const float pp = CarParameter_pp(game, self);
    const s32 scaled_pp = gt::trunc_word(pp * 10000.0f);
    put16(game, word(game, self) + 0x4BCu, swap_bytes_in_halves_319(static_cast<u32>(scaled_pp) & 0xFFFFu));
    CarParameter_end_info(game, self);
    const u32 answer = func_08930EBC(game, static_cast<u32>(code), static_cast<u32>(code >> 32), half, power);
    if (answer == 0u) {
        const u32 target = word(game, self);
        put16(game, target + 0x4BEu, 0xFFFFu);
        return;
    }
    const u32 swapped = swap_bytes_in_halves_319(word(game, power));
    put16(game, word(game, self) + 0x4BEu, swapped);
}

// Constructs the car parameter object at `self`: vtable, its three records, version 0x65, and clears the fields from +0x4C0.
GT_FUNCTION(0x088A7310u, func_088A7310, Void, (Game &game, u32 a0)) {
    construct_car_parameter_319(game.rt, game.ctx, a0);
}

// The same construction as 0x088A7310 (the other copy of the constructor).
GT_FUNCTION(0x088A73E4u, func_088A73E4, Void, (Game &game, u32 a0)) {
    construct_car_parameter_319(game.rt, game.ctx, a0);
}

// Makes a new 0x4D8-byte car parameter (`kind` != 0 picks the other allocator and vtable 0x08CC2BE8), stores it in out[0]
// and a static object, built on first use, in out[1]; then clears it.
GT_FUNCTION(0x088A79ACu, func_088A79AC, Void, (Game &game, u32 out, u32 a1)) {
    constexpr u32 guard = 0x08D75F28u, shared = 0x08D75F30u;
    const u32 kind = a1 & 0xFFu;
    {
        Frame frame(game, 0x10u);
        u32 parameter;
        if (kind != 0u) {
            parameter = func_08B2B3EC(game, 0x4D8u);
            func_088A73E4(game, parameter);
            put(game, parameter, 0x08CC2BE8u);
        } else {
            parameter = static_cast<u32>(func_08B62344(game, 0x4D8u));
            func_088A7310(game, parameter);
        }
        put(game, out, parameter);
        if (s8_at(game, guard) == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, shared, 0x08CC2C00u);
            func_08B64494(game, guard);
        }
        put(game, out + 4u, shared);
    }
    CarParameter_clear(game, out);
}

} // namespace gt::game
