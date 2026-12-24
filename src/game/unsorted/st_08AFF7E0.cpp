// Structured rewrites of functions from 08AFF7E0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AFF7E0 {

using namespace gt::game::structured;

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

    call_full(rt, ctx, 0x08BAC270u, {object + 0x20u, field_t0});
    const u32 offset_low = given(ctx), offset_high = given_high(ctx);
    put(rt, frame.at(0x20u), offset_low);
    put(rt, frame.at(0x24u), offset_high);
    put(rt, frame.at(0xA0u), offset_low);
    put(rt, frame.at(0xA4u), offset_high);

    call_full(rt, ctx, 0x08BAC25Cu, {frame.at(0x3Cu), frame.at(0x20u)});
    const u32 turned_low = given(ctx), turned_high = given_high(ctx);
    put(rt, frame.at(0x28u), turned_low);
    put(rt, frame.at(0x2Cu), turned_high);
    put(rt, frame.at(0xA0u), turned_low);
    put(rt, frame.at(0xA4u), turned_high);

    call(rt, ctx, 0x08BAC428u, {frame.at(0x4Cu), word(rt, turned_high), word(rt, turned_high + 4u)});
    call(rt, ctx, 0x08BAC284u, {frame.at(0x30u), word(rt, frame.at(0x28u)), frame.at(0x4Cu)});

    call_full(rt, ctx, 0x08BAC248u, {frame.at(0x3Cu), object});
    const u32 operands_low = given(ctx), operands_high = given_high(ctx);
    put(rt, frame.at(0x10u), operands_low);
    put(rt, frame.at(0x14u), operands_high);
    put(rt, frame.at(0xA0u), operands_low);
    put(rt, frame.at(0xA4u), operands_high);

    call_full(rt, ctx, 0x08C45E94u, {frame.at(0x10u), frame.at(0x30u)});
    const u32 factors_low = given(ctx), factors_high = given_high(ctx);
    put(rt, frame.at(0xA0u), factors_low);
    put(rt, frame.at(0xA4u), factors_high);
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
    u32 last = size;
    if (end == block) {
        give(ctx, size);  // the `andi $v0, $v0, 0xF0` result is still in v0
    } else {
        put(rt, frame.at(4u), block);
        do {
            const u32 entry = call(rt, ctx, 0x08C45D84u, {frame.at(4u)});
            call_full(rt, ctx, 0x08C45F1Cu, {frame.at(0x5Cu), entry});
            const u32 result_low = given(ctx), result_high = given_high(ctx);
            put(rt, frame.at(8u), result_low);
            put(rt, frame.at(0xCu), result_high);
            const u32 out = row;
            row += 0x10u;
            put(rt, frame.at(0xA0u), result_low);
            put(rt, frame.at(0xA4u), result_high);
            call(rt, ctx, 0x08C46A5Cu, {out, word(rt, frame.at(8u)), word(rt, frame.at(0xCu))});
            last = word(rt, frame.at(4u)) + 0x10u;
            put(rt, frame.at(4u), last);
        } while (end != last);
    }
    if (position != 0u) {
        const u32 pos_y = word(rt, frame.at(0x34u));
        const u32 pos_z = word(rt, frame.at(0x38u));
        const u32 pos_x = word(rt, frame.at(0x30u));
        put(rt, position + 4u, pos_y);
        put(rt, position, pos_x);
        put(rt, position + 8u, pos_z);
        last = pos_x;
    }
    give(ctx, last);  // pos_x when position is written, the last advanced offset (or the size) otherwise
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
    put(rt, frame.at(0x1F8u), first_table);
    put(rt, frame.at(0x1F4u), second_table);
    u32 hit = 0u;
    if (u16_at(rt, first_table + 0x7Eu) > 0u) {
        const u32 first_rows = frame.at(0x30u), second_rows = frame.at(0x110u);
        const u32 first_position = frame.at(0x18u), second_position = frame.at(0x24u);
        u32 first_entry = first_table + 0x27Cu;
        put(rt, frame.at(0x1FCu), second + 0x20u);
        put(rt, frame.at(0x200u), first + 0x20u);
        put(rt, frame.at(0x204u), first_entry);
        s32 outer = 0;
        do {
            const u32 i = static_cast<u32>(outer);
            call(rt, ctx, 0x08AFF7E0u, {first, first_rows, i, second, second + 0x20u, first_position});
            const u32 first_kind = bit_field(word(rt, first_entry), 8u, 4u);
            if (u16_at(rt, second_table + 0x7Eu) > 0u) {
                put(rt, frame.at(0x1F0u), first_kind);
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
                    call(rt, ctx, 0x08AFDA58u,
                         {first, context, first_data, i, second_rows, second_kind, second_position, second});
                    put(rt, frame.at(0xCu), frame.at(0x10u));
                    put(rt, frame.at(8u), given(ctx));
                    put(rt, frame.at(0u), first_data);
                    put(rt, frame.at(4u), i);
                    call(rt, ctx, 0x08AFDA58u,
                         {second, context, second_data, j, first_rows, first_kind, first_position, first});
                    put(rt, frame.at(4u), given(ctx));
                    put(rt, frame.at(8u), word(rt, frame.at(0x14u)));
                    put(rt, frame.at(0u), j);
                    call(rt, ctx, 0x08AFDCD8u,
                         {first, context, first_data, i, second_rows, second_position, second, second_data});
                    put(rt, frame.at(4u), given(ctx));
                    put(rt, frame.at(8u), word(rt, frame.at(0x10u)));
                    ++inner;
                    put(rt, frame.at(0u), i);
                    hit = call(rt, ctx, 0x08AFDCD8u,
                               {second, context, second_data, j, first_rows, first_position, first, first_data});
                } while (inner < signed_of(u16_at(rt, second_table + 0x7Eu)));
            }
            ++outer;
            first_entry += 0x200u;
            put(rt, frame.at(0x204u), first_entry);
        } while (outer < signed_of(u16_at(rt, first_table + 0x7Eu)));
    }
    if (hit != 0u) {
        put16(rt, hit, u16_at(rt, hit) | 1u);
        call(rt, ctx, 0x08B012D8u, {hit, context});
    }
    give(ctx, hit != 0u ? 1u : 0u);
}

} // namespace st_08AFF7E0
} // namespace gt::game

GT_DECOMP(0x08AFF7E0u, gt::game::st_08AFF7E0::func_08AFF7E0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFFA70u, gt::game::st_08AFF7E0::func_08AFFA70, gt::ReturnKind::Word);
