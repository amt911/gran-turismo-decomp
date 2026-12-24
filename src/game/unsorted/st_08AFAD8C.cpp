// Structured rewrites of functions from 08AFAD8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFAD8C {

using namespace gt::game::structured;

namespace {

// The body of the constructors at 0x08AFB8E4 and 0x08AFB9A4, which are the same code.
static void construct_and_init_623(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1), second = argument(ctx, 2), third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4), fifth = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        put(rt, object, 0x08CD7738u);
        put(rt, object + 0x28u, 0x08CD777Cu);
        put_float(rt, object + 0x24u, 1.0f);
        for (u32 offset = 4u; offset <= 0x20u; offset += 4u) put(rt, object + offset, 0u);
        give(ctx, 0x08CD777Cu);
        call(rt, ctx, 0x08B5284Cu, {object + 0x2Cu});
    }
    tail_call(ctx, 0x08AFACCCu, {object, first, second, third, fourth, fifth});
}

// The body of 0x08AFD0EC and 0x08AFD2A4, which are the same code.
static void set_transform_623(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1), second = argument(ctx, 2), third = argument(ctx, 3), fourth = argument(ctx, 4);
    const float x = float_argument(ctx, 0), y = float_argument(ctx, 1);
    const float scale_x = float_argument(ctx, 2), scale_y = float_argument(ctx, 3);
    const float factor_x = float_argument(ctx, 4), factor_y = float_argument(ctx, 5);
    const float product_x = psp_mul(scale_x, factor_x), product_y = psp_mul(scale_y, factor_y);
    {
        GuestFrame frame(ctx, 0x50u);
        const bool identity = x == 0.0f && y == 0.0f && scale_x == 1.0f && scale_y == 1.0f && factor_x == 1.0f && factor_y == 1.0f;
        const u32 flag = identity ? 0u : 1u;
        put8(rt, object, flag);
        give(ctx, flag);
        call(rt, ctx, 0x08AFCE94u, {object + 4u, flag != 0u ? first : 0u});
        u32 enabled = u8_at(rt, object);
        give(ctx, enabled);
        call(rt, ctx, 0x08AFCE94u, {object + 0x20u, enabled != 0u ? second : 0u});
        enabled = u8_at(rt, object);
        give(ctx, enabled);
        call(rt, ctx, 0x08AFCE94u, {object + 0x3Cu, enabled != 0u ? third : 0u});
        enabled = u8_at(rt, object);
        give(ctx, enabled);
        call(rt, ctx, 0x08AFCE94u, {object + 0x58u, enabled != 0u ? fourth : 0u});
        call(rt, ctx, 0x08AFCED4u, {object + 4u}, {x, y, scale_x, scale_y});
        call(rt, ctx, 0x08AFCED4u, {object + 0x20u}, {x, y, scale_x, scale_y});
        call(rt, ctx, 0x08AFCF50u, {object + 0x3Cu}, {product_x, product_y});
    }
    call(rt, ctx, 0x08AFCF50u, {object + 0x58u}, {product_x, product_y});
}

} // namespace

// Init of `object` (width, height, c, d, e): virtual +0x14, then 0x08B52B70 on object+0x2C; on success stores the size and calls
// virtual +0x34(0, 0, width, height). Returns whether it succeeded.
void func_08AFAD8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 width = argument(ctx, 1), height = argument(ctx, 2), field_0C = argument(ctx, 3);
    const u32 field_28 = argument(ctx, 4), extra = argument(ctx, 5);
    GuestFrame frame(ctx, 0x30u);
    call_virtual(rt, ctx, object, 0x14u, {object, width, height, field_0C, field_28, extra});
    put(rt, object + 0x28u, signed_of(field_28) < 2 ? 0u : field_28);
    put(rt, object + 0xCu, field_0C);
    put(rt, frame.at(0u), extra);
    const u32 ok = call(rt, ctx, 0x08B52B70u, {object + 0x2Cu, width, height, 0u, field_0C, field_28, 0u, 0u}) != 0u ? 1u : 0u;
    if (ok != 0u) {
        put(rt, object + 4u, width);
        put(rt, object + 8u, height);
        call_virtual(rt, ctx, object, 0x34u, {object, 0u, 0u, width, height});
    }
    give(ctx, ok);
}

// Constructor: base constructor 0x08AFB4E8, vtable 0x08CD78A0, clears +0xD4, then tail-calls 0x08AFAF44 with the original arguments.
void func_08AFB51C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1), second = argument(ctx, 2), third = argument(ctx, 3);
    const u32 fourth = argument(ctx, 4), fifth = argument(ctx, 5), sixth = argument(ctx, 6);
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08AFB4E8u, {object});
        put(rt, object, 0x08CD78A0u);
        put(rt, object + 0xD4u, 0u);
    }
    give(ctx, 0x08CD78A0u);
    tail_call(ctx, 0x08AFAF44u, {object, first, second, third, fourth, fifth, sixth});
}

// Constructor: vtables at +0 and +0x28, 1.0f at +0x24, clears +4..+0x20, 0x08B5284C(object+0x2C), then tail call 0x08AFACCC.
void func_08AFB8E4(Runtime &rt, AllegrexContext &ctx) {
    construct_and_init_623(rt, ctx);
}

// Constructor: vtables at +0 and +0x28, 1.0f at +0x24, clears +4..+0x20, 0x08B5284C(object+0x2C), then tail call 0x08AFACCC.
void func_08AFB9A4(Runtime &rt, AllegrexContext &ctx) {
    construct_and_init_623(rt, ctx);
}

// If the record holds an object, calls its virtual +0x34 with the record's integer rectangle transformed by f12..f15:
// (x + width * f12, y + height * f13, width * f14, height * f15), truncated.
void func_08AFCED4(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 object = word(rt, record);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    const float width = static_cast<float>(s32_at(rt, record + 0x14u));
    const float height = static_cast<float>(s32_at(rt, record + 0x18u));
    const float left = static_cast<float>(s32_at(rt, record + 0xCu));
    const float top = static_cast<float>(s32_at(rt, record + 0x10u));
    const float new_left = left + psp_mul(width, float_argument(ctx, 0));
    const float new_top = top + psp_mul(height, float_argument(ctx, 1));
    const float new_width = psp_mul(width, float_argument(ctx, 2));
    const float new_height = psp_mul(height, float_argument(ctx, 3));
    const u32 table = word(rt, object);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x34u),
              {object, static_cast<u32>(gt::trunc_word(new_left)), static_cast<u32>(gt::trunc_word(new_top)),
               static_cast<u32>(gt::trunc_word(new_width)), static_cast<u32>(gt::trunc_word(new_height))});
}

// If the holder has an object, stores the pair at holder+4/+8 in it and calls its virtual +0x34 twice: (0, 0, pair) and then
// (holder +0xC, +0x10, +0x14, +0x18).
void func_08AFCFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 first_object = word(rt, holder);
    if (first_object == 0u) {
        give(ctx, 0u);
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 width = word(rt, holder + 4u);
        const u32 height = word(rt, holder + 8u);
        put(rt, first_object + 4u, width);
        put(rt, first_object + 8u, height);
        call_virtual(rt, ctx, first_object, 0x34u, {first_object, 0u, 0u, width, height});
    }
    const u32 object = word(rt, holder);
    const u32 field_18 = word(rt, holder + 0x18u);
    const u32 field_0C = word(rt, holder + 0xCu);
    const u32 table = word(rt, object);
    const u32 field_10 = word(rt, holder + 0x10u);
    const u32 field_14 = word(rt, holder + 0x14u);
    give(ctx, table);
    tail_call(ctx, word(rt, table + 0x34u), {object, field_0C, field_10, field_14, field_18});
}

// (object, four blocks; f12..f17 = x, y, scale x/y, factor x/y): object[0] = not the identity; hands the blocks (or 0) to
// 0x08AFCE94 for the four slots, then applies the offset and scales to them.
void func_08AFD0EC(Runtime &rt, AllegrexContext &ctx) {
    set_transform_623(rt, ctx);
}

// (object, four blocks; f12..f17 = x, y, scale x/y, factor x/y): object[0] = not the identity; hands the blocks (or 0) to
// 0x08AFCE94 for the four slots, then applies the offset and scales to them.
void func_08AFD2A4(Runtime &rt, AllegrexContext &ctx) {
    set_transform_623(rt, ctx);
}

} // namespace st_08AFAD8C
} // namespace gt::game

GT_DECOMP(0x08AFAD8Cu, gt::game::st_08AFAD8C::func_08AFAD8C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFB51Cu, gt::game::st_08AFAD8C::func_08AFB51C, gt::ReturnKind::Word);
GT_DECOMP(0x08AFB8E4u, gt::game::st_08AFAD8C::func_08AFB8E4, gt::ReturnKind::Word);
GT_DECOMP(0x08AFB9A4u, gt::game::st_08AFAD8C::func_08AFB9A4, gt::ReturnKind::Word);
GT_DECOMP(0x08AFCED4u, gt::game::st_08AFAD8C::func_08AFCED4, gt::ReturnKind::Word);
GT_DECOMP(0x08AFCFECu, gt::game::st_08AFAD8C::func_08AFCFEC, gt::ReturnKind::Word);
GT_DECOMP(0x08AFD0ECu, gt::game::st_08AFAD8C::func_08AFD0EC, gt::ReturnKind::Word);
GT_DECOMP(0x08AFD2A4u, gt::game::st_08AFAD8C::func_08AFD2A4, gt::ReturnKind::Word);
