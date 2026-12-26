// Functions that share the helpers of this file.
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
GT_FUNCTION(0x08911FACu, func_08911FAC, Void, (Game &game, u32 self, u32 context, u32 source)) {
    Frame frame(game, 0xB0u);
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
    put_float(game, self + 0x198u, float_at(game, frame.at(0x28u)));
    put_float(game, self + 0x19Cu, float_at(game, frame.at(0x2Cu)));
    put_float(game, self + 0x1A0u, static_cast<float>(u16_at(game, frame.at(0x30u))));
    put_float(game, self + 0x1A4u, static_cast<float>(u16_at(game, frame.at(0x32u))));
    put_float(game, self + 0x1A8u, 1.0f);

    // 0x08912074: kind 2 or 3 takes the second table and +1.25, anything else the first and -1.25.
    const u32 kind = call_virtual(game, source, 0x88u, {source}).v0;
    u32 table = 0x08CF1BF0u;
    float first = -1.25f;
    if (kind - 2u < 2u) {
        table = 0x08CF1BFCu;
        first = 1.25f;
    }
    put(game, self + 0x7B4u, 0u);
    put_float(game, self + 0x7B8u, 0.5f);
    put_float(game, self + 0x7BCu, first);
    put_float(game, self + 0x7C0u, float_at(game, table));
    put_float(game, self + 0x7C4u, float_at(game, table + 4u));
    put_float(game, self + 0x7C8u, float_at(game, table + 8u));
    put8(game, self + 0x30u, 1u);
    put(game, self + 0x7CCu, 0u);
    put_float(game, self + 0x7D0u, 0.25f);
    put_float(game, self + 0x7D4u, 2.25f);
    put(game, self + 0x7D8u, 0u);
    put(game, self + 0x7DCu, 0u);
    put_float(game, self + 0x7E0u, 1.0f);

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
        put_float(game, self + 0x7CCu, (min0 + max0) * 0.5f);
        put_float(game, self + 0x7D0u, max1);
        put_float(game, self + 0x7D4u, max2);
        put_float(game, frame.at(0x00u), (min3 + max3) * 0.5f);
        put_float(game, frame.at(0x04u), max4);
        put_float(game, frame.at(0x08u), max5);
        put8(game, self + 0x30u, 1u);  // 0x08912240: sb v0 (1) at +0x30
        const float dot = func_08B4A720(game, frame.at(0x00u));
        const float inverse_length = 1.0f / std::sqrt(dot);
        func_08B4A5E8(game, frame.at(0x00u), inverse_length);
        put_float(game, self + 0x7D8u, float_at(game, frame.at(0x00u)));
        put_float(game, self + 0x7DCu, float_at(game, frame.at(0x04u)));
        put_float(game, self + 0x7E0u, float_at(game, frame.at(0x08u)));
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
        put_float(game, self + 0x120u, high_factor);
    }
    put_float(game, self + 0x190u, 0.7f);
    put_float(game, self + 0x130u, 0.7f);
    put_float(game, self + 0x148u, 0.7f);
    put_float(game, self + 0x160u, 0.7f);
    put_float(game, self + 0x178u, 0.7f);
    func_08911ED8(game, context, self + 0xD4u, self + 0x44u);
    tune(game, self + 0xD4u, 0.5f, 180.0f, 270.0f);
    if (word(game, self + 0xD4u) != 0u) call_virtual(game, word(game, self + 0xD4u), 0x2Cu, {word(game, self + 0xD4u)}, {2.0f});

    // 0x08912370: per-level sub-objects at self + 0xD0 + 8i, tuned with 0.31/135/225 and 2.0.
    const s32 levels = s8_at(game, self + 0x30u);
    if (levels > 0) {
        u32 slot = self + 0xD0u;
        for (u32 i = 0u; i < static_cast<u32>(levels); ++i, slot += 8u) {
            func_08911ED8(game, context, slot + 0xCu, self + 0x68u);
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
    const u32 scale_entry = 0x08CF1B10u + 8u * static_cast<u32>(scale_index);
    put_float(game, self + 0x114u, float_at(game, scale_entry));
    put_float(game, self + 0x118u, float_at(game, scale_entry + 4u));
    func_08911ED8(game, context, self + 0xE4u, self + 0x8Cu);
    if (word(game, self + 0xE4u) != 0u)
        call_virtual(game, word(game, self + 0xE4u), 0x2Cu, {word(game, self + 0xE4u)}, {0.5f});

    // 0x08912480: a curve factor from the source's 0xF0 answer.
    const float curve_source = call_virtual(game, source, 0xF0u, {source}).f0;
    const float scaled = curve_source * 0.02f;
    const float curve = func_08B847A8(game, scaled);
    const float squared = scaled * scaled;  // the jal's delay slot
    const float shaped = func_08B84954(game, (curve * 0.3f) * 2.3025851f);
    put_float(game, self + 0x7B0u, shaped / hot::psp_mul(squared, float_at(game, frame.at(0x34u))));  // mul.s: inf * 0 is the PSP's 0x7FC00000

    // 0x089124F0 / 0x08912550 / 0x089125C0 / 0x08912630: four sub-objects and their slot tuning.
    {
        u32 field = self + 0xECu;
        func_08911F48(game, context, field, 0x08CA19E8u);
    }
    tune(game, self + 0xECu, 0.5f, 90.0f, 270.0f);
    {
        u32 field = self + 0xF4u;
        func_08911F48(game, context, field, 0x08CA19F0u);
    }
    tune(game, self + 0xF4u, 0.5f, 90.0f, 270.0f);
    {
        u32 field = self + 0xFCu;
        func_08911F48(game, context, field, 0x08CA19FCu);
    }
    tune(game, self + 0xFCu, 0.5f, 90.0f, 270.0f);
    {
        u32 field = self + 0x104u;
        func_08911F48(game, context, field, 0x08CA1A04u);
    }
    tune(game, self + 0x104u, 0.31f, 135.0f, 225.0f);
    // 0x089126A4: one more sub-object (self + 0x10C), created and not tuned (the draft missed this call).
    func_08911D88(game, context, self + 0x10Cu);

    // 0x089126AC: four passes over the 0x40-byte groups at self + 0x800, each with three sub-objects
    // created by 0x08911D88 and tuned (the middle one without a null check, as in the asm).
    {
        u32 owner = self;
        u32 pass = 0u;
        u32 group = self + 0x820u;
        u32 middle = self + 0x810u;
        u32 low = self + 0x800u;
        u32 high = self + 0x830u;
        do {
            put(game, owner + 0x838u, 0u);
            func_08911D88(game, context, high);
            func_08911D88(game, context, low + 8u);
            const u32 first = word(game, group - 0x18u);
            ++pass;
            high += 0x40u;
            low += 0x40u;
            owner += 0x40u;
            if (first != 0u) {
                call_virtual(game, first, 0x18u, {first}, {0.31f});
                call_virtual(game, word(game, group - 0x18u), 0x1Cu, {word(game, group - 0x18u)}, {45.0f});
                call_virtual(game, word(game, group - 0x18u), 0x20u, {word(game, group - 0x18u)}, {180.0f});
                call_virtual(game, word(game, group - 0x18u), 0x2Cu, {word(game, group - 0x18u)}, {0.25f});
            }
            func_08911D88(game, context, middle + 8u);
            call_virtual(game, word(game, group - 8u), 0x18u, {word(game, group - 8u)}, {0.31f});
            call_virtual(game, word(game, group - 8u), 0x1Cu, {word(game, group - 8u)}, {45.0f});
            call_virtual(game, word(game, group - 8u), 0x20u, {word(game, group - 8u)}, {180.0f});
            call_virtual(game, word(game, group - 8u), 0x2Cu, {word(game, group - 8u)}, {1.0f});
            middle += 0x40u;
            func_08911D88(game, context, group + 8u);
            call_virtual(game, word(game, group + 8u), 0x18u, {word(game, group + 8u)}, {0.31f});
            call_virtual(game, word(game, group + 8u), 0x1Cu, {word(game, group + 8u)}, {90.0f});
            call_virtual(game, word(game, group + 8u), 0x20u, {word(game, group + 8u)}, {180.0f});
            call_virtual(game, word(game, group + 8u), 0x2Cu, {word(game, group + 8u)}, {2.0f});
            group += 0x40u;
        } while (pass != 4u);
    }

    put8(game, self + 0x28u, 1u);
    put8(game, self + 0x1ACu, 0u);
    gt_libc_page_heap_heap_unlock(game, self);
}

} // namespace gt::game
