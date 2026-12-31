// Structured rewrites of functions from 08AFAD8C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD7.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/pictures.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// The body of the constructors at 0x08AFB8E4 and 0x08AFB9A4, which are the same code.
static u32 construct_and_init_623(Game &game, u32 object, u32 value, u32 a2, u32 a3, u32 a4, u32 a5) {
    const u32 first = value;
    const u32 second = a2;
    const u32 third = a3;
    const u32 fourth = a4;
    const u32 fifth = a5;
    {
        GT_FRAME(0x20u);
        put(game, object, methods_08CD7738);
        put(game, object + 0x28u, methods_08CD777C);
        put_float(game, object + 0x24u, 1.0f);
        for (u32 offset = 4u; offset <= 0x20u; offset += 4u) put(game, object + offset, 0u);
        render::reset_picture(game, object + 0x2Cu);
    }
    return create_picture(game, object, first, second, third, fourth, fifth);
}

// The body of 0x08AFD0EC and 0x08AFD2A4, which are the same code.
static u32 set_transform_623(Game &game, u32 object, u32 value, u32 a2, u32 a3, u32 a4, float position_x, float position_y, float horizontal_scale, float vertical_scale, float horizontal_factor, float vertical_factor) {
    const u32 first = value;
    const u32 second = a2;
    const u32 third = a3;
    const u32 fourth = a4;
    const float x = position_x, y = position_y;
    const float scale_x = horizontal_scale, scale_y = vertical_scale;
    const float factor_x = horizontal_factor, factor_y = vertical_factor;
    const float product_x = psp_mul(scale_x, factor_x), product_y = psp_mul(scale_y, factor_y);
    {
        GT_FRAME(0x50u);
        const bool identity = x == 0.0f && y == 0.0f && scale_x == 1.0f && scale_y == 1.0f && factor_x == 1.0f && factor_y == 1.0f;
        const u32 flag = identity ? 0u : 1u;
        put8(game, object, flag);
        set_source(game, object + 4u, flag != 0u ? first : 0u);
        u32 enabled = u8_at(game, object);
        set_source(game, object + 0x20u, enabled != 0u ? second : 0u);
        enabled = u8_at(game, object);
        set_source(game, object + 0x3Cu, enabled != 0u ? third : 0u);
        enabled = u8_at(game, object);
        set_source(game, object + 0x58u, enabled != 0u ? fourth : 0u);
        apply_scaled_rectangle(game, object + 4u, x, y, scale_x, scale_y);
        apply_scaled_rectangle(game, object + 0x20u, x, y, scale_x, scale_y);
        apply_scaled_size(game, object + 0x3Cu, product_x, product_y);
    }
    return apply_scaled_size(game, object + 0x58u, product_x, product_y);
}

// Init of `object` (width, height, field_0C, field_28, extra): virtual +0x14, then 0x08B52B70 on object+0x2C; on success stores the
// size and calls virtual +0x34(0, 0, width, height). Returns whether it succeeded.
GT_FUNCTION(0x08AFAD8Cu, create_textured_picture, Word, (Game &game, Ptr<Object_08AFA5C0> object, u32 width, u32 height, u32 field_0C, u32 field_28, u32 extra)) {
    Frame frame(game, 0x30u);
    call_virtual(game, object, 0x14u, {object, width, height, field_0C, field_28, extra});
    object->picture[0u].f28 = signed_of(field_28) < 2 ? 0u : field_28;
    object->picture[0u].fC = field_0C;
    put(game, frame.at(0u), extra);
    const u32 ok = render::make_textured_picture(game, object + 0x2Cu, width, height, 0u, field_0C, field_28, 0u, 0u) != 0u ? 1u : 0u;
    if (ok != 0u) {
        object->picture[0u].f4 = width;
        object->picture[0u].f8 = height;
        call_virtual(game, object, 0x34u, {object, 0u, 0u, width, height});
    }
    return ok;
}

// Constructor: base constructor 0x08AFB4E8, vtable 0x08CD78A0, clears +0xD4, then tail-calls 0x08AFAF44 with the original arguments.
GT_FUNCTION(0x08AFB51Cu, Class_08CD78A0_construct, Word, (Game &game, Ptr<Object_08AFA874> object, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 sixth)) {
    {
        GT_FRAME(0x20u);
        Class_08CD77F0_construct_2(game, pointer_cast<Object_08AFA5C0>(object));
        object->method_table = methods_08CD78A0;
        object->part.f20.f88 = 0u;
    }
    return prepare_textured_picture(game, object, first, second, third, fourth, fifth, sixth);
}

// Constructor: vtables at +0 and +0x28, 1.0f at +0x24, clears +4..+0x20, 0x08B5284C(object+0x2C), then tail call 0x08AFACCC.
GT_FUNCTION(0x08AFB8E4u, func_08AFB8E4, Word, (Game &game, Ptr<Object_08AFA3F0> object, u32 first, u32 second, u32 third, u32 fourth, u32 fifth)) {
    return construct_and_init_623(game, object, first, second, third, fourth, fifth);
}

// Constructor: vtables at +0 and +0x28, 1.0f at +0x24, clears +4..+0x20, 0x08B5284C(object+0x2C), then tail call 0x08AFACCC.
GT_FUNCTION(0x08AFB9A4u, construct_picture_object_with_args, Word, (Game &game, Ptr<Object_08AFA3F0> object, u32 first, u32 second, u32 third, u32 fourth, u32 fifth)) {
    return construct_and_init_623(game, object, first, second, third, fourth, fifth);
}

// If the record holds an object, calls its virtual +0x34 with the record's integer rectangle moved and scaled:
// (left + width * x, top + height * y, width * scale_x, height * scale_y), truncated.
GT_FUNCTION(0x08AFCED4u, apply_scaled_rectangle, Void, (Game &game, Ptr<Object_08AFCE94> record, float x, float y, float scale_x, float scale_y)) {
    const Ptr<Object_08AFCE94_1> object = record->source;
    if (object == 0u) {
        return;
    }
    const float width = static_cast<float>(signed_of(bits(record->width)));
    const float height = static_cast<float>(signed_of(bits(record->height)));
    const float left = static_cast<float>(signed_of(record->left));
    const float top = static_cast<float>(signed_of(record->top));
    const float new_left = left + psp_mul(width, x);
    const float new_top = top + psp_mul(height, y);
    const float new_width = psp_mul(width, scale_x);
    const float new_height = psp_mul(height, scale_y);
    const Ptr<Object_08AFCED4_table> table = object->table;
    call_address(game, table->callback, {object, static_cast<u32>(gt::trunc_word(new_left)), static_cast<u32>(gt::trunc_word(new_top)),
        static_cast<u32>(gt::trunc_word(new_width)), static_cast<u32>(gt::trunc_word(new_height))});
}

// If the holder has an object, stores the pair at holder+4/+8 in it and calls its virtual +0x34 twice: (0, 0, pair) and then
// (holder +0xC, +0x10, +0x14, +0x18).
GT_FUNCTION(0x08AFCFECu, apply_size_and_rectangle, Word, (Game &game, Ptr<Object_08AFCFEC> holder)) {
    const Ptr<Object_08AFCFEC_first_object> first_object = holder->f0;
    if (first_object == 0u) {
        return 0u;
    }
    {
        GT_FRAME(0x10u);
        const u32 width = holder->width;
        const u32 height = holder->f8;
        first_object->width = width;
        first_object->height = height;
        call_virtual(game, first_object, 0x34u, {first_object, 0u, 0u, width, height});
    }
    const Ptr<Object_08AFCFEC_first_object> object = holder->f0;
    const u32 field_18 = holder->f18;
    const u32 field_0C = holder->fC;
    const Ptr<Object_08AFCFEC_table> table = object->table;
    const u32 field_10 = holder->f10;
    const u32 field_14 = holder->f14;
    low_word_before(game, table);
    return call_address(game, table->f34, {object, field_0C, field_10, field_14, field_18}).v0;
}

// (object, four blocks, x, y, scale x/y, factor x/y): object[0] = not the identity; hands the blocks (or 0) to 0x08AFCE94 for the
// four slots, then applies the offset and scales to them.
GT_FUNCTION(0x08AFD2A4u, set_transform, Word, (Game &game, Ptr<Object_08AFD2A4> object, u32 first_block, u32 second_block, u32 third_block, u32 fourth_block, float x, float y, float scale_x, float scale_y, float factor_x, float factor_y)) {
    return set_transform_623(game, object, first_block, second_block, third_block, fourth_block, x, y, scale_x, scale_y, factor_x, factor_y);
}

} // namespace gt::game
