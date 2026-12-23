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

// (object, rows, index, source, t0, position): composes the source's inverse rotation with the object's (a quaternion
// product), writes the transformed rows of block `index` (0x200 bytes each) to `rows`, and copies 3 words to `position` if not null.
void func_08AFF7E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    u32 row = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 source = argument(ctx, 3);
    const u32 field_t0 = argument(ctx, 4);
    const u32 position = argument(ctx, 5);
    GuestFrame frame(ctx, 0xE0u);
    const u32 block_offset = (index << 9) + 0x80u;

    const u32 rotation = call(rt, ctx, 0x08BAC230u, {source});
    put(rt, frame.at(0u), rotation);
    put_float(rt, frame.at(0x3Cu), -float_at(rt, rotation));
    put_float(rt, frame.at(0x40u), -float_at(rt, rotation + 4u));
    put_float(rt, frame.at(0x44u), -float_at(rt, rotation + 8u));
    put(rt, frame.at(0x48u), word(rt, rotation + 0xCu));

    const u64 offset_pair = call_wide(rt, ctx, 0x08BAC270u, {object + 0x20u, field_t0});
    put(rt, frame.at(0x20u), static_cast<u32>(offset_pair));
    put(rt, frame.at(0x24u), static_cast<u32>(offset_pair >> 32));

    const u64 turned = call_wide(rt, ctx, 0x08BAC25Cu, {frame.at(0x3Cu), frame.at(0x20u)});
    const u32 turned_low = static_cast<u32>(turned), turned_high = static_cast<u32>(turned >> 32);
    put(rt, frame.at(0x28u), turned_low);
    put(rt, frame.at(0x2Cu), turned_high);

    call(rt, ctx, 0x08BAC428u, {frame.at(0x4Cu), word(rt, turned_high), word(rt, turned_high + 4u)});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x30u), word(rt, frame.at(0x28u)), frame.at(0x4Cu)});

    const u64 operands = call_wide(rt, ctx, 0x08BAC248u, {frame.at(0x3Cu), object});
    put(rt, frame.at(0x10u), static_cast<u32>(operands));
    put(rt, frame.at(0x14u), static_cast<u32>(operands >> 32));

    const u64 factors = call_wide(rt, ctx, 0x08C45E94u, {frame.at(0x10u), frame.at(0x30u)});
    const u32 factors_low = static_cast<u32>(factors), factors_high = static_cast<u32>(factors >> 32);
    put(rt, frame.at(0x18u), factors_low);
    put(rt, frame.at(0x1Cu), factors_high);

    const u32 right = word(rt, factors_low + 4u);
    const u32 left = word(rt, factors_low);
    const float right_w = float_at(rt, right + 0xCu), left_w = float_at(rt, left + 0xCu);
    const float left_x = float_at(rt, left), left_y = float_at(rt, left + 4u), left_z = float_at(rt, left + 8u);
    const float right_x = float_at(rt, right), right_y = float_at(rt, right + 4u), right_z = float_at(rt, right + 8u);

    const float product_w = psp_mul(left_w, right_w) - psp_mul(left_x, right_x) - psp_mul(left_y, right_y) - psp_mul(left_z, right_z);
    const float product_x = psp_mul(left_y, right_z) - psp_mul(left_z, right_y) + psp_mul(left_x, right_w) + psp_mul(left_w, right_x);
    const float product_y = psp_mul(left_z, right_x) - psp_mul(left_x, right_z) + psp_mul(left_y, right_w) + psp_mul(left_w, right_y);
    const float product_z = psp_mul(left_x, right_y) - psp_mul(left_y, right_x) + psp_mul(left_z, right_w) + psp_mul(left_w, right_z);

    put_float(rt, frame.at(0x4Cu), product_x);
    put_float(rt, frame.at(0x58u), product_w);
    put_float(rt, frame.at(0x50u), product_y);
    put_float(rt, frame.at(0x54u), product_z);
    call(rt, ctx, 0x08C46184u, {frame.at(0x5Cu), frame.at(0x4Cu), factors_high, factors_low});

    const u32 block = word(rt, object + 0xD8u) + block_offset;
    const u32 size = word(rt, block + 0x1FCu) & 0xF0u;
    const u32 end = block + size;
    put(rt, frame.at(4u), block);
    give(ctx, size);
    if (end != block) {
        u32 next;
        do {
            const u32 entry = call(rt, ctx, 0x08C45D84u, {frame.at(4u)});
            const u64 result = call_wide(rt, ctx, 0x08C45F1Cu, {frame.at(0x5Cu), entry});
            put(rt, frame.at(8u), static_cast<u32>(result));
            put(rt, frame.at(0xCu), static_cast<u32>(result >> 32));
            const u32 out = row;
            row += 0x10u;
            call(rt, ctx, 0x08C46A5Cu, {out, word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
            next = word(rt, frame.at(4u)) + 0x10u;
            put(rt, frame.at(4u), next);
        } while (next != end);
        give(ctx, next);
    }
    if (position != 0u) {
        const u32 pos_y = word(rt, frame.at(0x34u));
        const u32 pos_z = word(rt, frame.at(0x38u));
        const u32 pos_x = word(rt, frame.at(0x30u));
        put(rt, position + 4u, pos_y);
        put(rt, position, pos_x);
        put(rt, position + 8u, pos_z);
        give(ctx, pos_x);
    }
}

// (context, first, first_data, second, second_data): tests every block of `first` against every block of `second` with
// 0x08AFDA58 / 0x08AFDCD8, keeping the last hit; flags it, passes it to 0x08B012D8 and returns whether there was one.
void func_08AFFA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 first_data = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    const u32 second_data = argument(ctx, 4);
    GuestFrame frame(ctx, 0x240u);
    const u32 first_table = word(rt, first + 0xD8u);
    const u32 second_table = word(rt, second + 0xD8u);
    u32 hit = 0u;
    if (u16_at(rt, first_table + 0x7Eu) > 0u) {
        const u32 first_rows = frame.at(0x30u), second_rows = frame.at(0x110u);
        const u32 first_position = frame.at(0x18u), second_position = frame.at(0x24u);
        u32 first_entry = first_table + 0x27Cu;
        s32 outer = 0;
        do {
            const u32 i = static_cast<u32>(outer);
            call(rt, ctx, 0x08AFF7E0u, {first, first_rows, i, second, second + 0x20u, first_position});
            const u32 first_kind = bit_field(word(rt, first_entry), 8u, 4u);
            if (u16_at(rt, second_table + 0x7Eu) > 0u) {
                u32 second_entry = second_table + 0x27Cu;
                s32 inner = 0;
                do {
                    const u32 j = static_cast<u32>(inner);
                    call(rt, ctx, 0x08AFF7E0u, {second, second_rows, j, first, first + 0x20u, second_position});
                    const u32 second_kind = bit_field(word(rt, second_entry), 8u, 4u);
                    put(rt, frame.at(8u), hit);
                    second_entry += 0x200u;
                    put(rt, frame.at(4u), j);
                    put(rt, frame.at(0x10u), 0u);
                    put(rt, frame.at(0x14u), 0u);
                    put(rt, frame.at(0u), second_data);
                    put(rt, frame.at(0xCu), frame.at(0x14u));
                    const u32 near_first = call(rt, ctx, 0x08AFDA58u,
                                                {first, context, first_data, i, second_rows, second_kind, second_position, second});
                    put(rt, frame.at(0xCu), frame.at(0x10u));
                    put(rt, frame.at(8u), near_first);
                    put(rt, frame.at(0u), first_data);
                    put(rt, frame.at(4u), i);
                    const u32 near_second = call(rt, ctx, 0x08AFDA58u,
                                                 {second, context, second_data, j, first_rows, first_kind, first_position, first});
                    put(rt, frame.at(4u), near_second);
                    put(rt, frame.at(8u), word(rt, frame.at(0x14u)));
                    put(rt, frame.at(0u), j);
                    const u32 edge_first = call(rt, ctx, 0x08AFDCD8u,
                                                {first, context, first_data, i, second_rows, second_position, second, second_data});
                    put(rt, frame.at(4u), edge_first);
                    put(rt, frame.at(8u), word(rt, frame.at(0x10u)));
                    ++inner;
                    put(rt, frame.at(0u), i);
                    hit = call(rt, ctx, 0x08AFDCD8u,
                               {second, context, second_data, j, first_rows, first_position, first, first_data});
                } while (inner < signed_of(u16_at(rt, second_table + 0x7Eu)));
            }
            ++outer;
            first_entry += 0x200u;
        } while (outer < signed_of(u16_at(rt, first_table + 0x7Eu)));
        if (hit != 0u) {
            put16(rt, hit, u16_at(rt, hit) | 1u);
            call(rt, ctx, 0x08B012D8u, {hit, context});
        }
    }
    give(ctx, hit != 0u ? 1u : 0u);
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
GT_DECOMP(0x08AFF7E0u, gt::game::st_08AFAD8C::func_08AFF7E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFFA70u, gt::game::st_08AFAD8C::func_08AFFA70, gt::ReturnKind::Word);
