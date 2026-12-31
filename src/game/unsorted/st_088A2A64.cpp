// Structured rewrites of functions from 088A2A64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC2.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0883.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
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
    put(rt, self, methods_08CC2BD0);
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
GT_FUNCTION(0x088A2A64u, set_alternate_block, Word, (Game &game, Ptr<Object_088A0EB4> self, Ptr<Object_088A2A64_1> source)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self->heap + 4u);
        for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
            u32 block[4];
            for (u32 i = 0u; i < 4u; ++i) block[i] = word(game, source + offset + i * 4u);
            for (u32 i = 0u; i < 4u; ++i) put(game, self + 0x44u + offset + i * 4u, block[i]);
        }
        self->f74 = source->f30;
    }
    const Ptr<Object_08ACD7F4_1> mutex = address_of(self->heap->mutex);
    self->alternate_block_active = 1u;
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, mutex));
}

// -1.0, or when the member at self + 0x18 is set, what 0x08945EF8 gives for it (and argument 1) divided by 1000.
GT_FUNCTION(0x088A3B24u, Class_08CC29A8_get_scaled_value_or_difference, Float, (Game &game, Ptr<Object_088A3654> self, u32 query)) {
    GT_FRAME(0x10u);
    const Ptr<Car> member = self->car;
    if (member == 0u) return -1.0f;
    const float value = get_value_or_difference(game, member, query);
    return value / 1000.0f;
}

// Converts the table at (*holder)->0x4C8 + 0x1C30 (a count, then per-entry data) into floats at `out`: a header of 2 * count,
// then 16 bytes per entry: two values over 100 and two halfwords over the largest halfword of the list at +0x1A (at least 1).
GT_FUNCTION(0x088A5B3Cu, build_gear_ratio_data, Void, (Game &game, Ptr<Object_088A5B3C> converted, u32 out)) {
    const Ptr<Object_088A5B3C_table> table = address_of(converted->f0->f4C8->f1C30);
    const s32 count = table->count;
    float largest = 1.0f;
    for (s32 i = 0; i < count; ++i) {
        const float value = static_cast<float>(table->gear_ratios[i]);
        if (largest < value) largest = value;
    }
    const u32 doubled = static_cast<u32>(count) * 2u;
    put(game, out, doubled);
    if (table->count <= 0) return;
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
    } while (index < table->count);
}

// Writes the car parameter `*self` into `writer`: a list of 9 entries, one per slot (ids 100..108), then 0x088A5748 on it.
GT_FUNCTION(0x088A5E5Cu, write_parameter_slot_entries, Void, (Game &game, Ptr<Object_0881AFA0_1> self, Ptr<Object_088A3710_1> writer)) {
    u32 parameter;
    {
        GT_FRAME(0x20u);
        create_level_record_data(game, self->car_parameter[0u].f0);
        allocate_counted_buffers(game, writer, 9u);
        for (u32 slot = 0u; slot != 9u; ++slot) {
            const Ptr<Object_0892C4B8_1> record = word(game, self->car_parameter[0u].f0 + 0x4C0u);
            load_converted_table_entries(game, writer, record, slot, slot + 100u);
        }
        parameter = self->car_parameter[0u].f0;
    }
    release_and_clear_held_object(game, parameter);
}

// True when the two objects have the same 64-bit car code.
GT_FUNCTION(0x088A5F00u, has_same_car_code, Word, (Game &game, Ptr<Object_0881AFA0_1> handle, u32 other)) {
    GT_FRAME(0x10u);
    const u64 first = CarParameter_car_code(game, handle);
    const u64 second = CarParameter_car_code(game, other);
    return first == second ? 1u : 0u;
}

// Checks the saved data `buffer` (size must be 0x184: version 0x65, then 0x180 bytes) against the car parameter `*holder`:
// true when both versions are 0x65 and 0x08932558 gives the same pair for the loaded copy and for the selected block.
GT_FUNCTION(0x088A6ABCu, is_saved_data_applicable, Word, (Game &game, Ptr<Object_088A6ABC> holder, Ptr<u32> buffer, u32 size)) {
    GT_FRAME(0x1A0u);
    if (size != 0x184u) {
        return 0u;
    }
    const u32 copy = frame.at(0u);
    func_0893600C(game, copy);
    bool matches = false;
    if (*buffer == 0x65u) {
        for (u32 offset = 0u; offset < 0x180u; offset += 0x10u) {
            u32 block[4];
            for (u32 i = 0u; i < 4u; ++i) block[i] = unaligned_word(game, buffer + 4u + offset + i * 4u);
            for (u32 i = 0u; i < 4u; ++i) put(game, copy + offset + i * 4u, block[i]);
        }
        // The record's version is stored byte-swapped.
        if (holder->f0->f4 == 0x65000000u) {
            const u64 loaded = func_08932558(game, copy);
            const Ptr<Object_088A6ABC_parameter> parameter = holder->f0;
            const s32 selected = parameter->selected;
            const u64 current = func_08932558(game, parameter + selected * 384u + 0x38u);
            matches = loaded == current;
        }
    }
    func_08932448(game);
    return matches ? 1u : 0u;
}

// Refreshes the cached figures of the car parameter `*self`: power * 10 at +0x4BA, PP * 10000 at +0x4BC and, at +0x4BE,
// the word 0x08930EBC leaves beside the power (0xFFFF when it answers 0); all with the bytes swapped.
GT_FUNCTION(0x088A6FB4u, refresh_cached_performance_figures, Void, (Game &game, Ptr<Object_088A61A4> self)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_0883B6D4_2, half, 0u);
    GT_LOCAL(Object_0883B6D4_3, power, 4u);
    const Ptr<Object_088A61A4_base> parameter = self->f0;
    const s32 selected = parameter->selected_index;
    const u64 code = func_08932558(game, address_of(parameter->parameters[selected]));
    CarParameter_begin_info(game, self);
    CarParameter_power(game, self, &power.f0, &half.f0);
    const s32 tenths = gt::trunc_word(float_of(power.f0) * 10.0f);
    self->f0->f4BA = swap_bytes_in_halves_319(static_cast<u32>(tenths) & 0xFFFFu);
    const float pp = CarParameter_pp(game, self);
    const s32 scaled_pp = gt::trunc_word(pp * 10000.0f);
    self->f0->f4BC = swap_bytes_in_halves_319(static_cast<u32>(scaled_pp) & 0xFFFFu);
    CarParameter_end_info(game, self);
    const u32 answer = get_car_record_byte_pair(game, static_cast<u32>(code), static_cast<u32>(code >> 32), &half, &power);
    if (answer == 0u) {
        const Ptr<Object_088A61A4_base> target = self->f0;
        target->f4BE = 0xFFFFu;
        return;
    }
    const u32 swapped = swap_bytes_in_halves_319(power.f0);
    self->f0->f4BE = swapped;
}

// Constructs the car parameter object at `self`: vtable, its three records, version 0x65, and clears the fields from +0x4C0.
GT_FUNCTION(0x088A7310u, construct_car_parameter, Void, (Game &game, Ptr<Object_088A5450> self)) {
    construct_car_parameter_319(game.rt, game.ctx, self);
}

// The same construction as 0x088A7310 (the other copy of the constructor).
GT_FUNCTION(0x088A73E4u, func_088A73E4, Void, (Game &game, Ptr<Object_088A5450> self)) {
    construct_car_parameter_319(game.rt, game.ctx, self);
}

// Makes a new 0x4D8-byte car parameter (`kind` != 0 picks the other allocator and vtable 0x08CC2BE8), stores it in out[0]
// and a static object, built on first use, in out[1]; then clears it.
GT_FUNCTION(0x088A79ACu, create_car_parameter, Void, (Game &game, Ptr<Object_0881AFA0_1> out, u32 kind_word)) {
    constexpr Ptr<s8> guard = pointer_cast<s8>(&g_08D75F28);
    constexpr Ptr<Object_08BAE120> shared = pointer_cast<Object_08BAE120>(&g_car_parameter);
    const u32 kind = kind_word & 0xFFu;
    {
        GT_FRAME(0x10u);
        u32 parameter;
        if (kind != 0u) {
            parameter = func_08B2B3EC(game, 0x4D8u);
            func_088A73E4(game, parameter);
            Ptr<Object_088A5450>(parameter)->method_table = methods_08CC2BE8;
        } else {
            parameter = static_cast<u32>(operator_new(game, 0x4D8u));
            construct_car_parameter(game, parameter);
        }
        out->car_parameter[0u].f0 = parameter;
        if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
            shared->method_table = methods_08CC2C00;
            cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
        }
        out->info_object = shared;
    }
    CarParameter_clear(game, out);
}

} // namespace gt::game
