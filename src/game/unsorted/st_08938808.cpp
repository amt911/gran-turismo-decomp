// Structured rewrites of functions from 08938808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08938808 {

using namespace gt::game::structured;

// Writes the text a2 into entry a1 of the table at owner (a0): the entry's word +0x10 (or -1 when out of range) is tried
// under the owner's lock (0x08B344E0) with 0x0893A61C; a zero answer copies the text and commits with 0x0893A4AC.
// Returns the table's writer handle at +0xC, or 0 when the index is past the count.
void func_08938984(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 text = argument(ctx, 2);
    const u32 table = word(rt, owner + 4u);
    const u32 count = word(rt, table + 8u);
    if (index >= count) {
        give_pair(ctx, 0u, table);
        return;
    }
    const u32 writer = word(rt, table + 0xCu);
    u32 record = 0xFFFFFFFFu;
    if (signed_of(index) >= 0 && signed_of(index) < signed_of(count)) record = word(rt, table + index * 8u + 0x10u);
    const u32 lock = owner + 0x3Cu;
    const u32 slot = owner + 0x28u;
    call(rt, ctx, 0x08B344E0u, {lock});
    if (call(rt, ctx, 0x0893A61Cu, {slot, record, index, text}) == 0u) {
        const u32 table_now = word(rt, owner + 4u);
        const u32 entry = table_now + index * 8u;
        const u32 target = word(rt, owner + 0x24u) + word(rt, entry + 0x14u);
        if ((u16_at(rt, table_now + 4u) & 1u) != 0u) {
            call(rt, ctx, 0x08938940u, {owner, target, text});
        } else {
            call(rt, ctx, 0x08B79A88u, {text, target, writer});
        }
        call(rt, ctx, 0x0893A4ACu, {slot, record, index, text});
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    give(ctx, writer);
}

// Prepares the object a0 for a1 bytes with parameter a2: 0x08939F4C runs first; when word(a0 + 0x10) is zero the offset
// (a1 - a1 % 8 + 0x18) is stored at +0xC and a buffer of offset * a2 bytes is allocated (0x08B35DA0) into +0x10, with
// a1 at +4 and a2 at +8. Then 0x08939F54 and the tail call to 0x0893A2AC.
void func_0893A31C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 length = signed_of(argument(ctx, 1));
    const u32 param = argument(ctx, 2);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08939F4Cu, {object});
        const u32 offset = static_cast<u32>(length - (length < 0 ? length + 7 : length) / 8 * 8 + 0x18);
        if (word(rt, object + 0x10u) == 0u) {
            put(rt, object + 0xCu, offset);
            const u32 buffer = call(rt, ctx, 0x08B35DA0u, {offset * param});
            put(rt, object + 0x10u, buffer);
            put(rt, object + 4u, argument(ctx, 1));
            put(rt, object + 8u, param);
        }
        call(rt, ctx, 0x08939F54u, {object});
    }
    tail_call(ctx, 0x0893A2ACu, {object});
}

// Sets the value a2 for key a1 in the object a0: 0x08939F4C locks, 0x0893A174 looks the key up; a found index runs
// 0x0893A3DC, copies the value with 0x08B79A88 and commits with 0x0893A13C; 0x08939F54 unlocks. Returns 1 if it ran.
void func_0893A414(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08939F4Cu, {object});
    const u32 index = call(rt, ctx, 0x0893A174u, {object, key});
    u32 ran = 0u;
    if (index != 0xFFFFFFFFu) {
        ran = 1u;
        const u32 destination = call(rt, ctx, 0x0893A3DCu, {object, index});
        call(rt, ctx, 0x08B79A88u, {value, destination, word(rt, object + 4u)});
        call(rt, ctx, 0x0893A13Cu, {object, index});
    }
    call(rt, ctx, 0x08939F54u, {object});
    give(ctx, ran);
}

// Converts four byte channels arg4..arg7 (a0..a3 point at the outputs): a0 = arg4 * 0.01, a1 = arg5 * 5 * 9.8,
// a2 = arg6 * 0.01, a3 = arg7 * 5 * 9.8.
void func_089416D4(Runtime &rt, AllegrexContext &ctx) {
    const float arg4 = static_cast<float>(static_cast<s32>(argument(ctx, 4) & 0xFFu));
    const float arg5 = static_cast<float>(static_cast<s32>(argument(ctx, 5) & 0xFFu));
    const float arg6 = static_cast<float>(static_cast<s32>(argument(ctx, 6) & 0xFFu));
    const float arg7 = static_cast<float>(static_cast<s32>(argument(ctx, 7) & 0xFFu));
    put_float(rt, argument(ctx, 0), arg4 * 0.01f);
    put_float(rt, argument(ctx, 1), arg5 * 5.0f * 9.8f);
    put_float(rt, argument(ctx, 2), arg6 * 0.01f);
    put_float(rt, argument(ctx, 3), arg7 * 5.0f * 9.8f);
}

// Fills the section a0 from the packed record a1, the percentage byte a2, the mode a3 and the config object arg4 (f12 is
// a scale): the height at +0x14, the scale from 0x089416B8, two vector pairs through 0x089416D4 or 0x0895EE04 and
// 0x08941750 stored directly or through 0x08941784, then the three scalar parameters at +0x38, +0x3C, +0x48.
void func_089419D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 percentage = argument(ctx, 2) & 0xFFu;
    const s32 mode = signed_of(argument(ctx, 3));
    const u32 config = argument(ctx, 4);
    const float scale_in = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x70u);
    const float factor = psp_mul(static_cast<float>(static_cast<s32>(percentage)), 0.01f);
    const s32 first_angle = s16_at(rt, record + 0x12u);
    if ((mode == 1 || mode == 3) && first_angle > 0) {
        call_full(rt, ctx, 0x0895EDD8u, {frame.at(0x28u), frame.at(0x2Cu)},
                  {scale_in, factor, static_cast<float>(first_angle) / 100.0f});
        put_float(rt, output + 0x14u, float_at(rt, frame.at(0x2Cu)));
    } else {
        const float other = static_cast<float>(s16_at(rt, record + 0x10u));
        put_float(rt, output + 0x14u, psp_mul(factor, psp_mul(factor, other * 980.0f)));
    }
    const float scale = call_float(rt, ctx, 0x089416B8u, {percentage});
    const bool spline = mode == 1 || mode == 2;
    bool vectors_from_floats = false;
    if (spline) {
        const s32 high = s16_at(rt, record + 0x14u);
        if (high > 0) {
            const s32 second_angle = s16_at(rt, record + 0x16u);
            if (second_angle > 0) {
                call_full(rt, ctx, 0x0895EE04u,
                          {frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u),
                           frame.at(0x24u)},
                          {scale_in, float_at(rt, output + 0x14u), factor, static_cast<float>(high) / 100.0f,
                           static_cast<float>(second_angle) / 100.0f});
                put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
                put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
                put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x10u)));
                put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x18u)));
                vectors_from_floats = true;
            }
        }
    }
    if (!vectors_from_floats) {
        call(rt, ctx, 0x089416D4u,
             {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(rt, record + 4u),
              u8_at(rt, record + 5u), u8_at(rt, record + 6u), u8_at(rt, record + 7u)});
    }
    call_full(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)}, {factor, scale});
    if (u8_at(rt, 0x08CDE655u) != 0u) {
        put_float(rt, output + 0x18u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x1Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x20u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x24u, float_at(rt, frame.at(0xCu)));
    } else {
        call_full(rt, ctx, 0x08941784u, {output + 0x18u, output + 0x1Cu, output + 0x20u, config, 0x08CA2288u},
                  {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                   float_at(rt, frame.at(0xCu))});
    }
    if (vectors_from_floats) {
        put_float(rt, frame.at(0x0u), float_at(rt, frame.at(0x20u)));
        put_float(rt, frame.at(0x4u), float_at(rt, frame.at(0x24u)));
        put_float(rt, frame.at(0x8u), float_at(rt, frame.at(0x14u)));
        put_float(rt, frame.at(0xCu), float_at(rt, frame.at(0x1Cu)));
    } else {
        call(rt, ctx, 0x089416D4u,
             {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu), u8_at(rt, record + 8u),
              u8_at(rt, record + 9u), u8_at(rt, record + 0xAu), u8_at(rt, record + 0xBu)});
    }
    call_full(rt, ctx, 0x08941750u, {frame.at(0x0u), frame.at(0x8u), frame.at(0x4u), frame.at(0xCu)}, {factor, scale});
    if (u8_at(rt, 0x08CDE655u) != 0u) {
        put_float(rt, output + 0x28u, float_at(rt, frame.at(0x0u)));
        put_float(rt, output + 0x2Cu, float_at(rt, frame.at(0x8u)));
        put_float(rt, output + 0x30u, float_at(rt, frame.at(0x4u)));
        put_float(rt, output + 0x34u, float_at(rt, frame.at(0xCu)));
    } else {
        call_full(rt, ctx, 0x08941784u, {output + 0x28u, output + 0x2Cu, output + 0x30u, config, 0x08CA2290u},
                  {float_at(rt, frame.at(0x0u)), float_at(rt, frame.at(0x8u)), float_at(rt, frame.at(0x4u)),
                   float_at(rt, frame.at(0xCu))});
    }
    put(rt, output + 0x38u, 0u);
    put(rt, output + 0x50u, 0u);
    put8(rt, output + 0x5Cu, 0u);
    put_float(rt, output + 0x38u, psp_mul(psp_mul(static_cast<float>(u8_at(rt, record + 1u)), 10.0f), 9.8f));
    const u32 second_byte = u8_at(rt, record + 2u);
    put_float(rt, output + 0x3Cu, psp_mul(psp_mul(static_cast<float>(second_byte), 10000.0f), 9.8f));
    put_float(rt, output + 0x48u, psp_mul(psp_mul(static_cast<float>(u8_at(rt, record + 0xDu)), 10.0f), 9.8f));
    give(ctx, second_byte);
}

} // namespace st_08938808
} // namespace gt::game

GT_DECOMP(0x08938984u, gt::game::st_08938808::func_08938984, gt::ReturnKind::Word);
GT_DECOMP(0x0893A31Cu, gt::game::st_08938808::func_0893A31C, gt::ReturnKind::Word);
GT_DECOMP(0x0893A414u, gt::game::st_08938808::func_0893A414, gt::ReturnKind::Word);
GT_DECOMP(0x089416D4u, gt::game::st_08938808::func_089416D4, gt::ReturnKind::Word);
GT_DECOMP(0x089419D8u, gt::game::st_08938808::func_089419D8, gt::ReturnKind::Word);
