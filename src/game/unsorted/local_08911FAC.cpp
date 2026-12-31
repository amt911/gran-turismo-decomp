// Functions that share the helpers of this file.
#include "gt/globals/08CA1.hpp"
#include "gt/globals/08CF1.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

void tune(Game &game, u32 field, float first, float second, float third) {
    if (word(game, field) == 0u) return;
    call_virtual(game, word(game, field), 0x18u, {word(game, field)}, {first});
    call_virtual(game, word(game, field), 0x1Cu, {word(game, field)}, {second});
    call_virtual(game, word(game, field), 0x20u, {word(game, field)}, {third});
}

} // namespace

// 0x08911FAC (a0 = state object, a1 = owner/context, a2 = source object with a vtable).
// v0 is 0x08B3457C's answer on both exits.
GT_FUNCTION(0x08911FACu, initialize_from_source_object, Void, (Game &game, Ptr<Object_08911594_1> self, Ptr<Object_08911D88> context, u32 source)) {
    GT_FRAME(0xB0u);
    GT_LOCAL(Vector3, local_0, 0u);
    gt_libc_page_heap_heap_lock(game, self);
    if (u8_at(game, self + 0x28u) != 0u) {
        // 0x08912894: already initialized.
        gt_libc_page_heap_heap_unlock(game, self);
        return;
    }

    // The source's kind and its transform block.
    const u32 answer = call_virtual(game, source, 0x38u, {source}).v0;
    put8(game, self + 0x2Bu, static_cast<u8>(answer));
    call_virtual(game, source, 0x110u, {source, frame.at(0x24u)});
    self->rate_factor = float_at(game, frame.at(0x28u));
    self->f19C = float_at(game, frame.at(0x2Cu));
    self->depth = static_cast<float>(u16_at(game, frame.at(0x30u)));
    self->f1A4 = static_cast<float>(u16_at(game, frame.at(0x32u)));
    self->f1A8 = 1.0f;

    // 0x08912074: kind 2 or 3 takes the second table and +1.25, anything else the first and -1.25.
    const u32 kind = call_virtual(game, source, 0x88u, {source}).v0;
    Ptr<Vector3> table = &g_source_vector_table;
    float first = -1.25f;
    if (kind - 2u < 2u) {
        table = &g_direction_vector_table;
        first = 1.25f;
    }
    self->f7B4 = 0u;
    self->f7B8 = 0.5f;
    self->f7BC = first;
    self->x = table->x;
    self->y = table->y;
    self->z = table->z;
    put8(game, self + 0x30u, 1u);
    self->f7CC = 0.0f;
    self->f7D0 = 0.25f;
    self->f7D4 = 2.25f;
    self->f7D8 = 0.0f;
    self->f7DC = 0.0f;
    self->f7E0 = 1.0f;

    // 0x08912128: the source's element table (six floats each) gives two centres and four maxima.
    const s32 elements = static_cast<s32>(call_virtual(game, source, 0xACu, {source}).v0);
    if (elements > 0) {
        float min0 = 0.0f, max0 = 0.0f;
        float max1 = 0.0f, max2 = 0.0f;
        float min3 = 0.0f, max3 = 0.0f;
        float max4 = 0.0f, max5 = 0.0f;
        for (u32 i = 0u; i < static_cast<u32>(elements); ++i) {
            call_virtual(game, source, 0xB0u, {source, frame.at(0x0Cu), i});
            const float value0 = float_at(game, frame.at(0x0Cu));
            if (!(min0 < value0)) min0 = value0;  // bc1fl: min
            if (max0 < value0) max0 = value0;     // bc1tl: max
            const float value1 = float_at(game, frame.at(0x10u));
            if (max1 < value1) max1 = value1;
            const float value2 = float_at(game, frame.at(0x14u));
            if (max2 < value2) max2 = value2;
            const float value3 = float_at(game, frame.at(0x18u));
            if (!(min3 < value3)) min3 = value3;
            if (max3 < value3) max3 = value3;
            const float value4 = float_at(game, frame.at(0x1Cu));
            if (max4 < value4) max4 = value4;
            const float value5 = float_at(game, frame.at(0x20u));
            if (max5 < value5) max5 = value5;
        }
        self->f7CC = (min0 + max0) * 0.5f;
        self->f7D0 = max1;
        self->f7D4 = max2;
        local_0.x = (min3 + max3) * 0.5f;
        local_0.y = max4;
        local_0.z = max5;
        put8(game, self + 0x30u, 1u);  // 0x08912240: sb v0 (1) at +0x30
        const float dot = get_squared_length_vector3(game, &local_0);
        const float inverse_length = 1.0f / std::sqrt(dot);
        scale_vector3(game, &local_0.x, inverse_length);
        self->f7D8 = local_0.x;
        self->f7DC = local_0.y;
        self->f7E0 = local_0.z;
    }

    // 0x08912294: the level-dependent pair, the five 0.7 factors and the state's main sub-object.
    {
        const s32 level = s8_at(game, self + 0x30u);
        float low_factor = 1.0f;   // f2
        float high_factor = 0.0f;  // f1
        if (level != 1) {
            high_factor = std::bit_cast<float>(0x3F3504F3u);  // 0.70710677f
            low_factor = high_factor;
        }
        put_float(game, self + 0x11Cu, low_factor);
        self->high_smoother.f0 = high_factor;
    }
    self->wave_b.factor = 0.7f;
    self->high_smoother.factor = 0.7f;
    self->f138.factor = 0.7f;
    self->f150.factor = 0.7f;
    self->wave_a.factor = 0.7f;
    fill_pointer_and_call_slot_three(game, context, self + 0xD4u, self + 0x44u);
    tune(game, self + 0xD4u, 0.5f, 180.0f, 270.0f);
    if (self->mutex.channel.list != 0u) call_virtual(game, self->mutex.channel.list, 0x2Cu, {self->mutex.channel.list}, {2.0f});

    // 0x08912370: per-level sub-objects at self + 0xD0 + 8i, tuned with 0.31/135/225 and 2.0.
    const s32 levels = s8_at(game, self + 0x30u);
    if (levels > 0) {
        u32 slot = self + 0xD0u;
        for (u32 i = 0u; i < static_cast<u32>(levels); ++i, slot += 8u) {
            fill_pointer_and_call_slot_three(game, context, slot + 0xCu, self + 0x68u);
            const u32 object = word(game, slot + 0xCu);
            if (object != 0u) {
                call_virtual(game, object, 0x18u, {object}, {0.31f});
                call_virtual(game, word(game, slot + 0xCu), 0x1Cu, {word(game, slot + 0xCu)}, {135.0f});
                call_virtual(game, word(game, slot + 0xCu), 0x20u, {word(game, slot + 0xCu)}, {225.0f});
                call_virtual(game, word(game, slot + 0xCu), 0x2Cu, {word(game, slot + 0xCu)}, {2.0f});
            }
        }
    }

    // 0x08912428: the state's scale from the source's second byte and its 0x08CF1B10 table entry.
    const s32 scale_index = s8_at(game, self + 0x31u);
    const Ptr<Object_08911FAC_scale_entry> scale_entry = data_scale_entries + 8u * static_cast<u32>(scale_index);
    put_float(game, self + 0x114u, scale_entry->f0);
    put_float(game, self + 0x118u, scale_entry->f4);
    fill_pointer_and_call_slot_three(game, context, self + 0xE4u, self + 0x8Cu);
    if (self->mutex.channel.fBC != 0u)
        call_virtual(game, self->mutex.channel.fBC, 0x2Cu, {self->mutex.channel.fBC}, {0.5f});

    // 0x08912480: a curve factor from the source's 0xF0 answer.
    const float curve_source = call_virtual(game, source, 0xF0u, {source}).f0;
    const float scaled = curve_source * 0.02f;
    const float curve = compute_log2(game, scaled);
    const float squared = scaled * scaled;  // the jal's delay slot
    const float shaped = compute_exponential(game, (curve * 0.3f) * 2.3025851f);
    self->blend_factor = shaped / hot::psp_mul(squared, float_at(game, frame.at(0x34u)));  // mul.s: inf * 0 is the PSP's 0x7FC00000

    // 0x089124F0 / 0x08912550 / 0x089125C0 / 0x08912630: four sub-objects and their slot tuning.
    {
        Ptr<Object_08911D88_1> field = self + 0xECu;
        fill_pointer_and_call_slot_two(game, context, field, text_08CA19E8);
    }
    tune(game, self + 0xECu, 0.5f, 90.0f, 270.0f);
    {
        Ptr<Object_08911D88_1> field = self + 0xF4u;
        fill_pointer_and_call_slot_two(game, context, field, text_08CA19F0);
    }
    tune(game, self + 0xF4u, 0.5f, 90.0f, 270.0f);
    {
        Ptr<Object_08911D88_1> field = self + 0xFCu;
        fill_pointer_and_call_slot_two(game, context, field, text_08CA19FC);
    }
    tune(game, self + 0xFCu, 0.5f, 90.0f, 270.0f);
    {
        Ptr<Object_08911D88_1> field = self + 0x104u;
        fill_pointer_and_call_slot_two(game, context, field, text_08CA1A04);
    }
    tune(game, self + 0x104u, 0.31f, 135.0f, 225.0f);
    // 0x089126A4: one more sub-object (self + 0x10C), created and not tuned (the draft missed this call).
    fill_empty_shared_pointer(game, context, self + 0x10Cu);

    // 0x089126AC: four passes over the 0x40-byte groups at self + 0x800, each with three sub-objects
    // created by 0x08911D88 and tuned (the middle one without a null check, as in the asm).
    {
        u32 owner = self;
        u32 pass = 0u;
        u32 group = self + 0x820u;
        u32 middle = self + 0x810u;
        u32 low = self + 0x800u;
        Ptr<Object_08911D88_1> high = self + 0x830u;
        do {
            put(game, owner + 0x838u, 0u);
            fill_empty_shared_pointer(game, context, high);
            fill_empty_shared_pointer(game, context, low + 8u);
            const u32 first = word(game, group - 0x18u);
            ++pass;
            ++high;
            low += 0x40u;
            owner += 0x40u;
            if (first != 0u) {
                call_virtual(game, first, 0x18u, {first}, {0.31f});
                call_virtual(game, word(game, group - 0x18u), 0x1Cu, {word(game, group - 0x18u)}, {45.0f});
                call_virtual(game, word(game, group - 0x18u), 0x20u, {word(game, group - 0x18u)}, {180.0f});
                call_virtual(game, word(game, group - 0x18u), 0x2Cu, {word(game, group - 0x18u)}, {0.25f});
            }
            fill_empty_shared_pointer(game, context, middle + 8u);
            call_virtual(game, word(game, group - 8u), 0x18u, {word(game, group - 8u)}, {0.31f});
            call_virtual(game, word(game, group - 8u), 0x1Cu, {word(game, group - 8u)}, {45.0f});
            call_virtual(game, word(game, group - 8u), 0x20u, {word(game, group - 8u)}, {180.0f});
            call_virtual(game, word(game, group - 8u), 0x2Cu, {word(game, group - 8u)}, {1.0f});
            middle += 0x40u;
            fill_empty_shared_pointer(game, context, group + 8u);
            call_virtual(game, word(game, group + 8u), 0x18u, {word(game, group + 8u)}, {0.31f});
            call_virtual(game, word(game, group + 8u), 0x1Cu, {word(game, group + 8u)}, {90.0f});
            call_virtual(game, word(game, group + 8u), 0x20u, {word(game, group + 8u)}, {180.0f});
            call_virtual(game, word(game, group + 8u), 0x2Cu, {word(game, group + 8u)}, {2.0f});
            group += 0x40u;
        } while (pass != 4u);
    }

    put8(game, self + 0x28u, 1u);
    self->sample_count = 0u;
    gt_libc_page_heap_heap_unlock(game, self);
}

} // namespace gt::game
