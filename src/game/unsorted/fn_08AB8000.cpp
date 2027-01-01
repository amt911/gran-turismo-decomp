// Functions from 08AB8000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D70.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x08AB836C: skips the blanks (space, tab, LF, CR) of the string whose pointer is at word(a0 + 4) and stores the advanced pointer
// back there. v1 is the character it stopped on (v0 is 0x20 or 0x0D then). A null pointer returns at once.
GT_FUNCTION(0x08AB836Cu, skip_blank_characters, Void, (Game &game, Ptr<Object_08AB836C> self)) {
    Ptr<s8> cursor = self->cursor;
    if (cursor == 0u) return;
    u32 character = static_cast<u32>(*cursor);
    while (character != 0u) {
        ++cursor;
        if (character != 0x20u && character != 9u && character != 0xAu && character != 0xDu) {
            return;
        }
        self->cursor = cursor;
        character = static_cast<u32>(*cursor);
    }
}

// get_next_token(tokenizer, keep_quotes) -> the next token of the tokenizer {+4: cursor, +8: token count, +0xC: the byte
// that ended the token}, or 0 at the end: blanks are skipped (skip_blank_characters). A token opening with " or ' runs to the
// matching quote (find_char_in_string = strchr from just after the opening quote); without keep_quotes the quotes are cut off
// and the closing one becomes the terminator; with keep_quotes the quotes stay and a quote right after the closing one
// searches again from the token start. Any other token is scanned by skip_to_delimiter and its end byte is saved and replaced
// by a terminator. The token count goes up.
GT_FUNCTION(0x08AB8430u, get_next_token, Word, (Game &game, Ptr<Object_088755E4_2> tokenizer, u32 keep_word)) {
    const u32 keep = keep_word & 0xFFu;
    GT_FRAME(0x10u);
    tokenizer->fC = 0u;
    skip_blank_characters(game, pointer_cast<Object_08AB836C>(tokenizer));
    const Ptr<Object_08AB8430_result> cursor = tokenizer->cursor;
    if (cursor == 0u) return 0u;
    u32 quote = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(cursor->token[0u]))));
    if (quote == 0u) return 0u;
    Ptr<Object_08AB8430_result> start = cursor;
    bool scan_word = true;
    if (quote == 0x22u || quote == 0x27u) {
        scan_word = false;
        if (keep == 0u) start = cursor + 1u;
        Ptr<Object_08AB8430_result> from = cursor + 1u;
        for (;;) {
            const Ptr<Object_08AB8430_result> close = find_char_in_string(game, from, quote);
            tokenizer->cursor = close;
            if (keep == 0u) {
                if (close != 0u) {
                    close->token[0u] = 0u;
                    tokenizer->cursor = close + 1u;
                }
                break;
            }
            if (close == 0u || static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(close->token[0u])))) == 0u) break;
            tokenizer->cursor = close + 1u;
            const u32 next = static_cast<u32>(static_cast<s32>(static_cast<s8>(close->next)));
            if (next == 0u) break;
            if (next == 0x27u || next == 0x22u) {
                quote = next;
                from = start + 1u;
                continue;
            }
            scan_word = true;
            break;
        }
    }
    if (scan_word) {
        skip_to_delimiter(game, tokenizer);
        const Ptr<Object_08AB8430_result> end = tokenizer->cursor;
        tokenizer->fC = u8(end->token[0u]);
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8(end->token[0u])))) != 0u) {
            end->token[0u] = 0u;
            tokenizer->cursor = end + 1u;
        }
    }
    tokenizer->count += 1u;
    return start;
}

// Tokenizer_next_word(this) -> get_next_token(this, 0), or the constant 0x08C90518 when that answers 0.
GT_FUNCTION(0x08AB856Cu, Tokenizer_next_word, Word, (Game &game, Ptr<Object_088755E4_2> tokenizer)) {
    GT_FRAME(0x10u);
    const u32 result = get_next_token(game, tokenizer, 0u);
    return result != 0u ? result : data_default_token_word.address;
}

GT_FUNCTION(0x08AB8594u, func_08AB8594, Word, (Game &game, Ptr<Object_08AB8594> self)) {
    return self->f4;
}

// get_global_instance(out): *out = the global object 0x08CFF980 (a new 16608-byte object, operator_new, constructed with
// initialize_members, the first time).
GT_FUNCTION(0x08AB8644u, get_global_instance, Void, (Game &game, Ptr<Object_08AB8644> out)) {
    Ptr<Object_08AD1528> object = g_global_instance;
    if (object == 0u) {
        GT_FRAME(0x10u);
        object = static_cast<u32>(operator_new(game, 16608u));
        (void)initialize_members(game, object);
        g_global_instance = object;
    }
    out->global_instance = object;
}

GT_FUNCTION(0x08AB86A0u, func_08AB86A0, Void, (Game &)) {
}

GT_FUNCTION(0x08AB86A8u, func_08AB86A8, Void, (Game &)) {
}

// func_08AB86B0(this): func_08AD1BCC(the word +0x0) (tail call).
GT_FUNCTION(0x08AB86B0u, func_08AB86B0, Void, (Game &game, u32)) {
    func_08AD1BCC(game);
}

GT_FUNCTION(0x08AB86B8u, func_08AB86B8, Void, (Game &game, Ptr<Object_0890F664_1> self, float dt)) {
    update_voices(game, self->f0, dt);
}

// create_pooled_from_pointer(this, const word *p) -> this, after create_shared_pooled_object(this, *p).
GT_FUNCTION(0x08AB86C0u, create_pooled_from_pointer, Void, (Game &game, Ptr<Object_08AB86C0> self, Ptr<Object_08911D88> object)) {
    {
        GT_FRAME(0x10u);
        (void)create_shared_pooled_object(game, self, object->f0);
    }
}

GT_FUNCTION(0x08AB86ECu, func_08AB86EC, Word, (Game &)) {
    return 128u;
}

// func_08AC26BC with other constants:
GT_FUNCTION(0x08AB86F4u, func_08AB86F4, Word, (Game &game, Ptr<Object_08AB86F4> self)) {
    const Ptr<Object_08AB86F4_kept_v1> inner = self->f0;
    return inner->f270;
}

GT_FUNCTION(0x08AB8700u, func_08AB8700, Word, (Game &game, Ptr<Object_08AB8700> self)) {
    const Ptr<Object_08AB8700_kept_v1> inner = self->f0;
    return inner->f272;
}

GT_FUNCTION(0x08AB870Cu, func_08AB870C, Word, (Game &game, Ptr<Object_08AB870C> self)) {
    const Ptr<Object_08AB870C_kept_v1> inner = self->inner;
    return inner->f274;
}

GT_FUNCTION(0x08AB8718u, func_08AB8718, Word, (Game &)) {
    return 1u;
}

// Byte setters of *this: func_08AB8720 (sets +0x249), func_08AB8858(this, value) (+0x278).
GT_FUNCTION(0x08AB8720u, func_08AB8720, Void, (Game &game, Ptr<Object_0890F664_1> self)) {
    const Ptr<Object_08AD1518> inner = self->f0;
    inner->state_block.pending = 1u;
}

GT_FUNCTION(0x08AB8730u, func_08AB8730, Void, (Game &game, Ptr<Object_08AB8730> self, Ptr<Vector4> source)) {
    set_base_rotation_from_quaternion(game, self->rotation_target, source);
}

GT_FUNCTION(0x08AB8738u, func_08AB8738, Word, (Game &game, Ptr<Object_08AB8738> self, float value)) {
    const Ptr<Object_08AB8738_result> inner = self->inner;
    inner->f258 = value;
    return self->inner;
}

GT_FUNCTION(0x08AB8744u, func_08AB8744, Float, (Game &game, Ptr<Object_08AB8744> self)) {
    return self->inner->f258;
}

GT_FUNCTION(0x08AB8750u, func_08AB8750, Word, (Game &game, Ptr<Object_08AB8750> self, float value)) {
    const Ptr<Object_08AB8750_result> inner = self->f0;
    inner->f25C = value;
    return self->f0;
}

GT_FUNCTION(0x08AB875Cu, func_08AB875C, Float, (Game &game, Ptr<Object_08AB875C> self)) {
    return self->inner->f25C;
}

GT_FUNCTION(0x08AB8768u, func_08AB8768, Word, (Game &game, Ptr<Object_0890F664_1> self, float value)) {
    const Ptr<Object_08AD1518> inner = self->f0;
    inner->f260 = value;
    return self->f0;
}

GT_FUNCTION(0x08AB8774u, func_08AB8774, Void, (Game &)) {
}

GT_FUNCTION(0x08AB877Cu, func_08AB877C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB8784u, func_08AB8784, Word, (Game &game, Ptr<Object_08AB8784> self, float value)) {
    const Ptr<Object_08AB8784_result> inner = self->f0;
    inner->f250 = value;
    return self->f0;
}

GT_FUNCTION(0x08AB8790u, func_08AB8790, Float, (Game &game, Ptr<Object_08AB8790> self)) {
    return self->f0->f250;
}

GT_FUNCTION(0x08AB879Cu, func_08AB879C, Word, (Game &game, Ptr<Object_08AB879C> self, float value)) {
    const Ptr<Object_08AB879C_result> inner = self->f0;
    inner->f254 = value;
    return self->f0;
}

GT_FUNCTION(0x08AB87A8u, func_08AB87A8, Float, (Game &game, Ptr<Object_08AB87A8> self)) {
    return self->f0->f254;
}

GT_FUNCTION(0x08AB87B4u, func_08AB87B4, Word, (Game &game, Ptr<Object_0890F664_1> self, float value)) {
    const Ptr<Object_08AD1518> inner = self->f0;
    inner->f264 = value;
    return self->f0;
}

GT_FUNCTION(0x08AB87C0u, func_08AB87C0, Word, (Game &game, Ptr<Object_08AB87C0> holder, u32 value, float scale)) {
    const Ptr<Object_08A22090_result> target = holder->f0;
    target->f27A = value;
    target->f268 = bits_of(scale);
    return target;
}

GT_FUNCTION(0x08AB87D0u, func_08AB87D0, Word, (Game &game, Ptr<Object_08AB87D0> self, float value)) {
    return func_08AD1D20(game, self->f0, value);
}

GT_FUNCTION(0x08AB87D8u, func_08AB87D8, Float, (Game &game, Ptr<Object_08AB87D8> self)) {
    return func_08AD1D2C(game, self->f0);
}

GT_FUNCTION(0x08AB87ECu, func_08AB87EC, Float, (Game &game, Ptr<Object_08AB87EC> self)) {
    return self->f0->f288;
}

GT_FUNCTION(0x08AB8804u, func_08AB8804, Float, (Game &game, Ptr<Object_08AB8804> self)) {
    return self->f0->f284;
}

GT_FUNCTION(0x08AB8810u, func_08AB8810, Word, (Game &game, Ptr<Object_08AB8810> self, float value)) {
    const Ptr<Object_08AB8810_result> inner = self->f0;
    inner->f28C = value;
    return self->f0;
}

GT_FUNCTION(0x08AB881Cu, func_08AB881C, Float, (Game &game, Ptr<Object_08AB881C> self)) {
    return self->f0->f28C;
}

GT_FUNCTION(0x08AB8828u, func_08AB8828, Word, (Game &game, Ptr<Object_08AB8828> self, float value)) {
    const Ptr<Object_08AB8828_result> inner = self->f0;
    inner->f290 = value;
    return self->f0;
}

GT_FUNCTION(0x08AB8834u, func_08AB8834, Float, (Game &game, Ptr<Object_08AB8834> self)) {
    return self->f0->f290;
}

GT_FUNCTION(0x08AB8840u, func_08AB8840, Word, (Game &game, Ptr<Object_08AB8840> self, float value)) {
    const Ptr<Object_08AB8840_result> inner = self->f0;
    inner->f298 = value;
    return self->f0;
}

GT_FUNCTION(0x08AB884Cu, func_08AB884C, Float, (Game &game, Ptr<Object_08AB884C> self)) {
    return self->f0->f298;
}

GT_FUNCTION(0x08AB8858u, func_08AB8858, Void, (Game &game, Ptr<Object_08AB8858> child, u32 value)) {
    const Ptr<Object_08AB8858_object> object = child->f0;
    object->f278 = static_cast<u8>(value);
}

GT_FUNCTION(0x08AB8864u, func_08AB8864, Word, (Game &game, Ptr<Object_08AB8864> self)) {
    const Ptr<Object_08AB8864_kept_v1> inner = self->f0;
    return inner->f278;
}

// func_08AB8870(this): the byte +0x279 of the object +0x0 = 1.
GT_FUNCTION(0x08AB8870u, func_08AB8870, Void, (Game &game, Ptr<Object_0890F664_1> self)) {
    self->f0->f279 = 1u;
}

GT_FUNCTION(0x08AB8880u, func_08AB8880, Void, (Game &game, u32 self)) {
    func_08AD1BDC(game);
}

GT_FUNCTION(0x08AB8888u, func_08AB8888, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5EC0;
    return methods_08CD5EC0;
}

GT_FUNCTION(0x08AB8898u, func_08AB8898, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5EC0;
    return methods_08CD5EC0;
}

GT_FUNCTION(0x08AB88A8u, func_08AB88A8, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD5EC0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB88B8u, func_08AB88B8, Word, (Game &game, Ptr<Object_08AB88B8> self)) {
    self->method_table = methods_08CD5EA8;
    self->f4 = 0u;
    return methods_08CD5EA8;
}

GT_FUNCTION(0x08AB88CCu, func_08AB88CC, Word, (Game &game, Ptr<Object_08AB88B8> self)) {
    self->method_table = methods_08CD5EA8;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AB88DCu, func_08AB88DC, Word, (Game &game, Ptr<Object_08AB88B8> self)) {
    self->method_table = methods_08CD5EA8;
    return func_08AF20E8(game, address_of(self->method_table));
}

GT_FUNCTION(0x08AB88ECu, Class_08CD5EA8_destroy_and_delete, Void, (Game &game, Ptr<Object_08AB88B8> self)) {
    self->method_table = methods_08CD5EA8;
    {
        GT_FRAME(0x10u);
        func_08AF20E8(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB8920u, func_08AB8920, Void, (Game &)) {
}

GT_FUNCTION(0x08AB8928u, func_08AB8928, Word, (Game &)) {
    return 0u;
}

// func_08AB8930(holder, -, value): set_axes_from_rotation(&object->block1D0, value).
GT_FUNCTION(0x08AB8930u, func_08AB8930, Void, (Game &game, Ptr<Object_0890F664_1> self, u32, Ptr<Vector4> vector)) {
    set_axes_from_rotation(game, address_of(self->f0->state_block), vector);
}

// Readers: func_08AB8940 (*this + 0x210), func_0889410C (*this + 0x4), func_08AB8718 (1),
// func_08917898 (the byte at +0x19), func_088D4FC0 / func_08AB8864 (the byte at +0x75 / +0x278 of
// *this), race_parameter::lucky_slot_id (the signed byte at +0x25 of *this), race_parameter::with_ghost (whether the byte at
// +0x4F of *this is set).
GT_FUNCTION(0x08AB8940u, func_08AB8940, Word, (Game &game, Ptr<Object_089101F0> view)) {
    return view->f0 + 0x210u;
}

GT_FUNCTION(0x08AB894Cu, func_08AB894C, Word, (Game &game, Ptr<Object_08AB894C> self)) {
    return self->f0 + static_cast<std::uint32_t>(540);
}

GT_FUNCTION(0x08AB8958u, func_08AB8958, Word, (Game &game, Ptr<Object_08AB8958> self)) {
    return self->f0 + static_cast<std::uint32_t>(552);
}

GT_FUNCTION(0x08AB8964u, func_08AB8964, Word, (Game &game, Ptr<Object_08AB8964> self)) {
    return self->f0 + static_cast<std::uint32_t>(564);
}

GT_FUNCTION(0x08AB8970u, func_08AB8970, Void, (Game &game, Ptr<Object_0890F664_1> self, float value)) {
    const Ptr<Object_08AD1518> inner = self->f0;
    inner->state_block.spatial_factor = value;
}

// Sets byte +0x78 to `flag` and float +0x70 to `value` in the block at +0x1D0 of the holder's object; returns the block's address.
GT_FUNCTION(0x08AB897Cu, func_08AB897C, Word, (Game &game, Ptr<Object_0890F664_1> holder, u32, u32 flag, float value)) {
    const Ptr<Object_08AD1040> block = address_of(holder->f0->state_block);
    block->f78 = static_cast<u8>(flag);
    block->factor = value;
    return block;
}

// get_value_and_flag(holder, -, int *flag) -> the float at +0x70 of the object's block at +0x1D0, and
// *flag = the block's byte at +0x78 when flag isn't null (func_08AB897C's getter).
GT_FUNCTION(0x08AB8990u, get_value_and_flag, Float, (Game &game, Ptr<Object_089101F0> view, u32, Ptr<Object_08AB8990_2> flag)) {
    const Ptr<Object_08AB8990_object> object = view->f0;
    const Ptr<Object_08AB8990_block> block = address_of(object->block);
    if (flag != 0u) {
        const u32 answer = block->f78;
        flag->f0 = answer;
    }
    return block->f70;
}

GT_FUNCTION(0x08AB89ACu, func_08AB89AC, Word, (Game &game, Ptr<Object_08AB89AC> self)) {
    return push_matrix_3(game, self->f0);
}

GT_FUNCTION(0x08AB89B4u, func_08AB89B4, Void, (Game &game, Ptr<Object_08AB89B4> self)) {
    pop_matrix_3(game, self->matrix);
}

GT_FUNCTION(0x08AB89BCu, func_08AB89BC, Void, (Game &game, Ptr<Object_08AB89BC> self)) {
    load_identity_matrix(game, self->matrix);
}

GT_FUNCTION(0x08AB89C4u, func_08AB89C4, Void, (Game &game, Ptr<Object_08AB89C4> self, float x, float y, float z)) {
    translate_matrix_3(game, self->matrix, x, y, z);
}

GT_FUNCTION(0x08AB89CCu, func_08AB89CC, Void, (Game &game, Ptr<Object_08AB89CC> self, float first, float second, float third)) {
    translate_position_locally(game, self->matrix, first, second, third);
}

GT_FUNCTION(0x08AB89D4u, func_08AB89D4, Void, (Game &)) {
}

GT_FUNCTION(0x08AB89DCu, func_08AB89DC, Void, (Game &game, Ptr<Object_08AB89DC> self, float angle)) {
    rotate_matrix_about_x(game, self->matrix, angle);
}

GT_FUNCTION(0x08AB89E4u, func_08AB89E4, Void, (Game &game, Ptr<Object_08AB89E4> self, float angle)) {
    rotate_matrix_about_y(game, self->matrix, angle);
}

GT_FUNCTION(0x08AB89ECu, func_08AB89EC, Void, (Game &game, Ptr<Object_08AB89EC> self, float angle)) {
    rotate_matrix_about_z(game, self->matrix, angle);
}

GT_FUNCTION(0x08AB89F4u, func_08AB89F4, Void, (Game &game, Ptr<Object_08AB89F4> self, Ptr<Object_08AB89F4_1> object)) {
    rotate_by_quaternion(game, self->matrix, address_of(object->quaternion));
}

GT_FUNCTION(0x08AB89FCu, func_08AB89FC, Void, (Game &game, Ptr<Object_08AB89FC> self)) {
    reset_base_matrix(game, self->matrix);
}

GT_FUNCTION(0x08AB8A04u, set_first_vector3, Void, (Game &game, Ptr<Object_0890F664_1> self, u32, Ptr<u32> v)) {
    const Ptr<Object_08AD1518> object = self->f0;
    for (u32 k = 0u; k < 3u; ++k) object->state_block.f64[k] = v[k];
}

GT_FUNCTION(0x08AB8A28u, set_second_vector3, Void, (Game &game, Ptr<Object_0890F664_1> self, u32, Ptr<u32> v)) {
    const Ptr<Object_08AD1518> object = self->f0;
    for (u32 k = 0u; k < 3u; ++k) put(game, object + 0x210u + k * 4u, v[k]);
}

// set_first_vector3 with other constants:
GT_FUNCTION(0x08AB8A4Cu, set_third_vector3, Void, (Game &game, Ptr<Object_08AB8A4C> self, u32, Ptr<u32> v)) {
    const Ptr<Object_08AB8A4C_object> object = self->f0;
    for (u32 k = 0u; k < 3u; ++k) object->third_vector[k] = v[k];
}

GT_FUNCTION(0x08AB8A70u, set_fourth_vector3, Void, (Game &game, Ptr<Object_08AB8A70> self, u32, Ptr<u32> v)) {
    const Ptr<Object_08AB8A70_object> object = self->f0;
    for (u32 k = 0u; k < 3u; ++k) object->fourth_vector[k] = v[k];
}

// Field 0x2ACu of the object at +0x0.
GT_FUNCTION(0x08AB8A94u, func_08AB8A94, Word, (Game &game, Ptr<Object_08AB8A94> self)) {
    const Ptr<Object_08AB8A94_object> object = self->f0;
    return static_cast<u32>(object->f2AC);
}

GT_FUNCTION(0x08AB8AFCu, func_08AB8AFC, Word, (Game &game, Ptr<Object_08AB88B8> self)) {
    self->method_table = methods_08CD5EA8;
    self->f4 = 0u;
    return methods_08CD5EA8;
}

// reset_ramp_state_2 with other constants:
GT_FUNCTION(0x08AB8B64u, reset_ramp_state, Void, (Game &game, Ptr<Object_08AB8B64> self)) {
    self->fC = 0x3F800000u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0x3F800000u;
}

// reset_ramp_state_2(this): +0xC = 1.0, +0x0 = +0x4 = 0, +0x8 = 1.0.
GT_FUNCTION(0x08AB8B80u, reset_ramp_state_2, Void, (Game &game, Ptr<Object_08AB8B80> self)) {
    self->fC = float_of(0x3F800000u);
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = float_of(0x3F800000u);
}

// Zeroes eight words at a0.
GT_FUNCTION(0x08AB8B9Cu, clear_eight_words, DoubleWord, (Game &game, Ptr<u32> base)) {
    for (u32 index = 0; index < 8u; ++index) base[index] = 0u;
    return pair(8u, 8u);
}

// Zeroes eight words at a0.
GT_FUNCTION(0x08AB8BBCu, clear_eight_words_2, DoubleWord, (Game &game, Ptr<u32> base)) {
    for (u32 index = 0; index < 8u; ++index) base[index] = 0u;
    return pair(8u, 8u);
}

// approach_target_value_3(this, dt): moves the value at +0x0 towards the target at +0x4 by rate +0x8 (up) or +0xC
// (down) times dt, without overshooting.
GT_FUNCTION(0x08AB8BDCu, approach_target_value_3, Void, (Game &game, Ptr<Vector4> self, float dt)) {
    const float value = self->x;
    const float target = self->y;
    float next;
    if (0.0f <= target - value) {
        next = value + hot::psp_mul(dt, self->z);
        if (!(next < target)) next = target;
    } else {
        next = value - hot::psp_mul(self->w, dt);
        if (next < target) next = target;
    }
    self->x = next;
}

GT_FUNCTION(0x08AB9110u, func_08AB9110, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9118u, func_08AB9118, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9184u, func_08AB9184, Void, (Game &game, Ptr<Object_08911ED8_2> self)) {
    self->method_table = methods_08CD5F28;
    func_08AB93F4(game, pointer_cast<Object_08AB93B4>(self));
}

GT_FUNCTION(0x08AB9194u, Class_08CD5F28_destroy, Void, (Game &game, Ptr<Object_08911ED8_2> self)) {
    self->method_table = methods_08CD5F28;
    func_08AB93F4(game, pointer_cast<Object_08AB93B4>(self));
}

GT_FUNCTION(0x08AB91A4u, Class_08CD5F28_destroy_and_free, Void, (Game &game, Ptr<Object_08911ED8_2> self)) {
    self->method_table = methods_08CD5F28;
    {
        GT_FRAME(0x10u);
        func_08AB93F4(game, pointer_cast<Object_08AB93B4>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB925Cu, func_08AB925C, Void, (Game &game, Ptr<Object_08AB925C> self)) {
    self->fC = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
}

GT_FUNCTION(0x08AB9270u, func_08AB9270, Void, (Game &game, Ptr<Object_08A24D04> self)) {
    self->fC = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
}

// Class_08CD5F28_construct(this): constructor — base Class_08CD5F38_construct, vtable 0x08CD5F28, +0x10..+0x20 cleared.
GT_FUNCTION(0x08AB9284u, Class_08CD5F28_construct, Void, (Game &game, Ptr<Object_08911ED8_2> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD5F38_construct(game, pointer_cast<Object_08AB93B4>(self));
    }
    self->method_table = methods_08CD5F28;
    for (const u32 at : {32u, 16u, 20u, 24u, 28u}) put(game, self + at, 0u);
}

// release_owned_buffer(this): v0 = the byte this[0xC]; when set, kNodeFree(this[4]) and this[8] = this[4] = this[0xC] = 0 (the call's result is v0); this[0xD] = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the byte set (the routes only see 0: v0 = 0, only this[0xD] cleared). The set side (kNodeFree(this[4]), then
// sw this[8] = 0, sw this[4] = 0, sb this[0xC] = 0) is checked against the asm only.
GT_FUNCTION(0x08AB93B4u, release_owned_buffer, Void, (Game &game, Ptr<Object_08AB93B4> self)) {
    const u32 flag = self->fC;
    if (flag != 0u) {
        {
            GT_FRAME(0x10u);
            gt_libc_free(game, self->owned_buffer);
        }
        self->f8 = 0u;
        self->owned_buffer = 0u;
        self->fC = 0u;
    }
    self->fD = 0u;
}

GT_FUNCTION(0x08AB93F4u, func_08AB93F4, Void, (Game &game, Ptr<Object_08AB93B4> self)) {
    self->method_table = methods_08CD5F38;
    release_owned_buffer(game, self);
}

GT_FUNCTION(0x08AB9404u, Class_08CD5F38_destroy, Void, (Game &game, Ptr<Object_08AB93B4> self)) {
    self->method_table = methods_08CD5F38;
    release_owned_buffer(game, self);
}

GT_FUNCTION(0x08AB9414u, Class_08CD5F38_destroy_and_free, Void, (Game &game, Ptr<Object_08AB93B4> self)) {
    self->method_table = methods_08CD5F38;
    {
        GT_FRAME(0x10u);
        release_owned_buffer(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB94A4u, Class_08CD5F38_construct, Void, (Game &game, Ptr<Object_08AB93B4> self)) {
    self->method_table = methods_08CD5F38;
    self->fD = 0u;
    self->owned_buffer = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08AB94C4u, Class_08CD5F38_construct_2, Void, (Game &game, Ptr<Object_08AB94C4> self)) {
    constexpr u32 kVtable5F38 = methods_08CD5F38;
    {
        self->method_table = kVtable5F38;
    }
    self->fD = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
}

GT_FUNCTION(0x08AB94E4u, func_08AB94E4, Word, (Game &game, Ptr<Object_08AB94E4> self)) {
    self->method_table = methods_08CD5F48;
    return methods_08CD5F48;
}

GT_FUNCTION(0x08AB94F4u, Class_08CD5F48_destroy, Word, (Game &game, Ptr<Object_08AB94E4> self)) {
    self->method_table = methods_08CD5F48;
    return methods_08CD5F48;
}

GT_FUNCTION(0x08AB9504u, Class_08CD5F48_destroy_and_free, Void, (Game &game, Ptr<Object_08AB94E4> self)) {
    self->method_table = methods_08CD5F48;
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB9514u, func_08AB9514, Void, (Game &)) {
}

GT_FUNCTION(0x08AB951Cu, func_08AB951C, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9524u, func_08AB9524, Void, (Game &)) {
}

GT_FUNCTION(0x08AB952Cu, func_08AB952C, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9534u, func_08AB9534, Void, (Game &)) {
}

GT_FUNCTION(0x08AB953Cu, func_08AB953C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9544u, func_08AB9544, Word, (Game &)) {
    return text_08CB4318;
}

GT_FUNCTION(0x08AB9550u, func_08AB9550, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9558u, func_08AB9558, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9560u, func_08AB9560, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9568u, func_08AB9568, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9570u, func_08AB9570, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9578u, func_08AB9578, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9580u, func_08AB9580, Word, (Game &)) {
    return 0u;
}

// func_08B1C3E4 with other constants:
GT_FUNCTION(0x08AB95FCu, func_08AB95FC, DoubleWord, (Game &game, u32 a0, u32 a1)) {
    return wait_for_counter_value(game, pointer_cast<Object_08B1C590>(&g_counter_object), a1, a0, a1);
}

// func_08B1C47C with other constants; a1 is not set, the caller's goes on.
GT_FUNCTION(0x08AB9610u, func_08AB9610, Void, (Game &game)) {
    advance_counter_and_wake(game, &g_counter_object, later_argument(game, 1), 0xFFFFFFFFu, 0xFFFFFFFFu);
}

// Stores two words and initialises the member at +8 from the object.
GT_FUNCTION(0x08AB9688u, func_08AB9688, Void, (Game &game, Ptr<Object_08AB9688> self, u32 value, u32 second)) {
    self->f0 = value;
    self->f4 = second;
    func_08C3C040(game, address_of(self->f8), self);
}

// Copies a pair into a0, then tail calls with the parts 8 bytes further on.
GT_FUNCTION(0x08AB96A0u, func_08AB96A0, Void, (Game &game, Ptr<Object_08AB96A0> out, Ptr<Object_08AB96A0_1> in)) {
    const u32 second = in->f4;
    const u32 first = in->f0;
    out->f4 = second;
    out->f0 = first;
    func_08C3C040(game, address_of(out->f8), out);
}

// end_all_items_2 with other constants:
GT_FUNCTION(0x08AB96F4u, notify_listeners_first_event, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = ((0x08D7717Cu + 0x8000u) & 0xFFFF0000u);
    for (Ptr<Object_08AB96F4_next> node = g_listeners_list_head; node != 0u;) {
        const Ptr<Object_08AB96F4_object> object = node->f4;
        const Ptr<Object_08AB96F4_table> table = object->f0;
        result = call_pointer(game, table->f18, {object}).v0;
        const Ptr<Object_08AB96F4_next> next = node->next;
        node = next;
    }
    return result;
}

// 0x08AB9740: the same list, virtual +0x1C.
GT_FUNCTION(0x08AB9740u, notify_listeners_second_event, Word, (Game &game)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        low_word_before(game, 0x08D70000u); result = &g_empty_listener_list;
        for (Ptr<Object_08AB9740_node> node = g_listeners_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08AB9740_object> object = node->f4;
            const Ptr<Object_08AB9740_vtable> vtable = object->method_table;
            result = call_pointer(game, vtable->f1C, {object}).v0;
        }
    }
    return result;
}

// broadcast_float_to_listeners(value in $f12): calls the virtual at +0x20 of every object in another global list with
// `value`.
GT_FUNCTION(0x08AB978Cu, broadcast_float_to_listeners, Void, (Game &game, float value)) {
    constexpr u32 kListHeadE = &g_listeners_list_head;
    GT_FRAME(0x20u);
    for (Ptr<Object_08AB978C_node> node = word(game, kListHeadE); node != 0u; node = node->next) {
        const Ptr<Object_08AB978C_object> object = node->f4;
        call_pointer(game, object->method_table->f20, {object}, {value});
    }
}

// 0x08AB97E0: the list at 0x08D7717C (node: next +0, item +4); the vtable slot 0x24 of each item answering nonzero gives 1; else 0.
GT_FUNCTION(0x08AB97E0u, does_any_listener_say_yes, Word, (Game &game)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AB97E0_node> node = g_listeners_list_head;
    while (node != 0u) {
        const Ptr<Object_08AB97E0_item> item = node->item;
        const u32 answer = call_pointer(game, item->f0->f24, {item}).v0;
        if (answer != 0u) {
            return 1u;
        }
        node = node->next;
    }
    return 0u;
}

// get_audio_output_mode() -> the first non-zero virtual +0x28 among the listeners at kListeners, else 0.
GT_FUNCTION(0x08AB983Cu, get_audio_output_mode, Word, (Game &game)) {
    constexpr u32 kListeners = &g_listeners_list_head;
    u32 result = 0u;
    GT_FRAME(0x10u);
    for (Ptr<Object_08AB983C_node> node = word(game, kListeners); node != 0u; node = node->f0) {
        const Ptr<Object_08AB983C_listener> listener = node->listener;
        const u32 answer = call_pointer(game, listener->method_table->f28, {listener}).v0;
        result = answer;
        if (answer != 0u) return result;
    }
    return result;
}

// set_audio_output_mode(x): the virtual +0x2C of each object of the chain at 0x08D7717C with x.
GT_FUNCTION(0x08AB9894u, set_audio_output_mode, Void, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08AB9894_node> node = g_listeners_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08AB9894_object> object = node->f4;
        if (true)
            (void)call_pointer(game, object->method_table->f2C, {object, x});
        else
            (void)call_pointer(game, object->method_table->f2C, {object});
    }
}

// 0x08AB994C: walks the global list at 0x08D7717C (a node: next at +0, object at +4) and calls the virtual at slot
// +0x34 of each object's vtable with the object in a0. v0 is the last call's result; an empty list leaves the `lui`'s
// own value, high_half(0x08D7717C) = 0x08D70000.
GT_FUNCTION(0x08AB994Cu, notify_listeners_third_event, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = ((0x08D7717Cu + 0x8000u) & 0xFFFF0000u);
    for (Ptr<Object_08AB994C_node> node = g_listeners_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08AB994C_object> object = node->f4;
        result = call_pointer(game, object->method_table->f34, {object}).v0;
    }
    return result;
}

// 0x08AB9998 (a0 = self, a1 = arg): for each node of the list at 0x08D7717C: obj = word(node+4);
// r = slot 0x38 of obj's vtable(obj, self, arg); a non-zero r is returned. Otherwise v0 = 0.
GT_FUNCTION(0x08AB9998u, find_first_listener_answer, Word, (Game &game, u32 self, u32 arg)) {
    GT_FRAME(0x10u);
    Ptr<Object_08AB9998_node> node = g_listeners_list_head;
    while (node != 0u) {
        const Ptr<Object_08AB9998_obj> obj = node->f4;
        const u32 target = obj->method_table->f38;
        const u32 r = call_pointer(game, target, {obj, self, arg}).v0;
        if (r != 0u) {
            return r;
        }
        node = node->next;
    }
    return 0u;
}

// Walks the global list head 0x08D7717C (node +4 = object, +0 = next), calling each object's vtable slot 0x3C with
// (object, low byte of this).
GT_FUNCTION(0x08AB9A08u, broadcast_flag_to_listeners, Word, (Game &game, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x10u);
    u32 result = &g_empty_listener_list;  // v0 left by the lui of the global's address when the list is empty
    Ptr<Object_08AB9A08_node> node = g_listeners_list_head;
    while (node != 0u) {
        const Ptr<Object_08AB9A08_obj> obj = node->f4;
        const u32 fn = obj->method_table->f3C;
        result = call_pointer(game, fn, {obj, flag}).v0;
        node = node->next;
    }
    return result;
}

// func_08AB9688 with other constants:
GT_FUNCTION(0x08AB9A5Cu, func_08AB9A5C, Void, (Game &game, Ptr<Object_08AB9A5C> self, u32 value, u32 second)) {
    self->f0 = value;
    self->f4 = second;
    func_08C3C040(game, address_of(self->f8), self);
}

// Copies the pair from object into a0 and tail-calls func_08C3C040 on the sub-object at +8 with a0.
GT_FUNCTION(0x08AB9A74u, copy_pair_and_update_subobject, Void, (Game &game, Ptr<Object_08AB9A74> self, Ptr<Object_08AB9A74_1> object)) {
    const u32 first = object->f4;
    const u32 second = object->f0;
    self->f4 = first;
    self->f0 = second;
    func_08C3C040(game, address_of(self->subobject), self);
}

GT_FUNCTION(0x08AB9A94u, func_08AB9A94, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9A9Cu, run_second_callback_list, Void, (Game &game)) {
    constexpr Ptr<Object_08AB9A9C_kListHeadB> kListHeadB = &g_second_callback_list_head;
    constexpr u32 kListLockB = data_callback_list_lock_b;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kListLockB);
        for (Ptr<Object_08AB9A9C_next> node = kListHeadB->f0; node != 0u;) {
            const Ptr<Object_08AB9A9C_entry> entry = node->entry;
            const Ptr<Object_08AB9A9C_next> next = node->next;
            const u32 function = entry->callback;
            if (function != 0u) (void)call_pointer(game, function, {entry->f4});
            node = next;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kListLockB);
}

// run_first_callback_list / run_second_callback_list(): run the callbacks of two global lists ({function, argument}
// entries, next at +8), each under its lock.
GT_FUNCTION(0x08AB9C48u, run_first_callback_list, Void, (Game &game)) {
    constexpr Ptr<Object_08AB9C48_kListHeadA> kListHeadA = &g_first_callback_list_head;
    constexpr u32 kListLockA = data_callback_list_lock_a;
    {
        GT_FRAME(0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kListLockA);
        for (Ptr<Object_08AB9C48_next> node = kListHeadA->first_node; node != 0u;) {
            const Ptr<Object_08AB9C48_entry> entry = node->entry;
            const Ptr<Object_08AB9C48_next> next = node->next;
            const u32 function = entry->callback;
            if (function != 0u) (void)call_pointer(game, function, {entry->f4});
            node = next;
        }
    }
    gt_libc_page_heap_heap_unlock(game, kListLockA);
}

GT_FUNCTION(0x08AB9CB0u, broadcast_listeners_before_voice_action, Void, (Game &game)) {
    constexpr u32 kListeners = &g_listeners_list_head;
    GT_FRAME(0x10u);
    for (Ptr<Object_08AB9CB0_node> node = word(game, kListeners); node != 0u; node = node->next) {
        const Ptr<Object_08AB9CB0_listener> listener = node->listener;
        call_pointer(game, listener->f0->f18, {listener});
    }
}

// Listener broadcasts: broadcast_listeners_after_voice_action (virtual +0x1C), broadcast_listeners_before_voice_action (+0x18).
GT_FUNCTION(0x08AB9CFCu, broadcast_listeners_after_voice_action, Word, (Game &game)) {
    constexpr u32 kListeners = &g_listeners_list_head;
    u32 result = &g_empty_listener_list;
    GT_FRAME(0x10u);
    for (Ptr<Object_08AB9CFC_node> node = word(game, kListeners); node != 0u; node = node->next) {
        const Ptr<Object_08AB9CFC_listener> listener = node->listener;
        result = call_pointer(game, listener->method_table->f1C, {listener}).v0;
    }
    return result;
}

GT_FUNCTION(0x08AB9E30u, func_08AB9E30, Word, (Game &game, Ptr<Object_08AB9E30> self)) {
    self->method_table = methods_08CD5FB8;
    return methods_08CD5FB8;
}

GT_FUNCTION(0x08AB9E40u, Class_08CD5FB8_destroy, Word, (Game &game, Ptr<Object_08AB9E30> self)) {
    self->method_table = methods_08CD5FB8;
    return methods_08CD5FB8;
}

GT_FUNCTION(0x08AB9E50u, Class_08CD5FB8_destroy_and_free, Void, (Game &game, Ptr<Object_08AB9E30> self)) {
    self->method_table = methods_08CD5FB8;
    operator_delete(game, self);
}

GT_FUNCTION(0x08AB9E60u, func_08AB9E60, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E68u, func_08AB9E68, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E70u, func_08AB9E70, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E78u, func_08AB9E78, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E80u, func_08AB9E80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9E88u, func_08AB9E88, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9E90u, func_08AB9E90, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9E98u, func_08AB9E98, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9EA0u, func_08AB9EA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9EA8u, func_08AB9EA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08AB9EB0u, func_08AB9EB0, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9EB8u, func_08AB9EB8, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9EC0u, func_08AB9EC0, Void, (Game &)) {
}

GT_FUNCTION(0x08AB9EC8u, func_08AB9EC8, Void, (Game &)) {
}

// find_first_accepting_object(x) -> the first object (+0x0) of the chain (next at +0x8) at 0x08CFFA24 whose virtual +0x24 (object, x) is non-zero, else 0.
GT_FUNCTION(0x08AB9EF0u, find_first_accepting_object, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    for (Ptr<Object_08AB9EF0_node> node = g_first_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08AB9EF0_object> object = node->f0;
        if ((result = call_pointer(game, object->f0->f24, {object, x}).v0) != 0u) {
            return object;
        }
    }
    return result;
}

GT_FUNCTION(0x08ABA11Cu, call_all_second_list_objects, Word, (Game &game)) {
    constexpr u32 kHi0x08D0 = 0x08D00000u;
    GT_FRAME(0x10u);
    u32 result = kHi0x08D0;
    {
        Ptr<Object_08ABA11C_head> head = g_second_list_head;
        for (Ptr<Object_08ABA11C_head> node = head; node != 0u; node = node->f4) {
            const Ptr<Object_08ABA11C_object> object = node->f0;
            result = call_pointer(game, object->method_table->fC, {object}).v0;
        }
    }
    return result;
}

GT_FUNCTION(0x08ABA168u, call_all_first_list_objects, Word, (Game &game)) {
    constexpr u32 kHi0x08D0 = 0x08D00000u;
    GT_FRAME(0x10u);
    u32 result = kHi0x08D0;
    {
        Ptr<Object_08ABA168_head> head = g_first_list_head;
        for (Ptr<Object_08ABA168_head> node = head; node != 0u; node = node->next) {
            const Ptr<Object_08ABA168_object> object = node->f0;
            result = call_pointer(game, object->f0->f8, {object}).v0;
        }
    }
    return result;
}

// Static constructor/destructor entry of the object at 0x08CFFA20.
GT_FUNCTION(0x08ABA200u, func_08ABA200, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return Class_08CD6008_construct(game, pointer_cast<u32>(&g_pending_item_list_head));
        return 0xFFFFu;
    }
    if (phase != 0u || priority != 0xFFFFu) return 0xFFFFu;
    g_pending_item_list_head->method_table = methods_08CD6008;
    return func_08B1FD74(game, &g_pending_item_list_head);
}

GT_FUNCTION(0x08ABA314u, notify_all_second_list_objects, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08ABA314_node> node = g_second_list_head; node != 0u; node = node->f4) {
            const Ptr<Object_08ABA314_object> object = node->f0;
            call_pointer(game, object->f0->fC, {object});
        }
    }
}

// 0x08ABA360: for every node of the list 0x08CFFA24 (next at +8), the virtual at +0x10 of the vtable of node[0] is called
// with that object in a0. v0 = the last call's.
GT_FUNCTION(0x08ABA360u, broadcast_to_first_list, Void, (Game &game)) {
      // the `lui v0` (HI of 0x08CFFA24, lo = -0x5DC): the empty list answers it
    GT_FRAME(0x10u);
    Ptr<Object_08ABA360_node> node = g_first_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABA360_object> object = node->f0;
        call_pointer(game, object->method_table->f10, {object});
        node = node->next;
    }
}

// 0x08ABA3AC: the same over 0x08CFFA28 (next at +4) with the virtual at +0x14.
GT_FUNCTION(0x08ABA3ACu, call_virtual_on_all_nodes, Void, (Game &game)) {
    GT_FRAME(0x10u);
    // lui $v0 leaves the high half of 0x08CFFA28 in v0 (0x08D00000, as in create_thread_and_notify_instance); the loop exits with that
    // value when the list is empty, and with the last callee's v0 otherwise.
    Ptr<Object_08ABA3AC_node> node = g_second_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABA3AC_object> object = node->f0;
        call_pointer(game, object->method_table->f14, {object});
        node = node->next;
    }
}

GT_FUNCTION(0x08ABA3F8u, func_08ABA3F8, Void, (Game &game, Ptr<Object_08ABA3F8> self)) {
    self->f4 = 0u;
    self->f0 = 0u;
}

GT_FUNCTION(0x08ABA404u, func_08ABA404, Void, (Game &game, Ptr<Object_08ABA404> self)) {
    self->next = 0u;
    self->f0 = 0u;
}

// 0x08ABA43C (72 B): base init, sub-object at +0x14, byte +0x4C and words +0x40..+0x48 cleared; v0 from the last call.
GT_FUNCTION(0x08ABA43Cu, Class_08CD6018_construct, Word, (Game &game, Ptr<Object_08ABA43C> self)) {
    GT_FRAME(0x10u);
    Class_08CD60C8_construct_2(game, pointer_cast<Object_08ABB0B8>(self));
    self->method_table = pointer_cast<Object_08ABA600_vtable>(methods_08CD6018);
    const u32 result = RecursiveLock_reset(game, address_of(self->lock));
    put8(game, self + 0x4Cu, 0u);
    self->lock.node.f0 = 0u;
    self->lock.node.f4 = 0u;
    self->lock.node.f8.count = 0u;
    return result;
}

// Class_08CD6018_construct_2(this): Class_08CD60C8_construct_2(this), vtable 0x08CD6018, RecursiveLock_reset(this + 0x14), byte +0x4C = 0, +0x40 = +0x44 =
// +0x48 = 0.
GT_FUNCTION(0x08ABA484u, Class_08CD6018_construct_2, Void, (Game &game, Ptr<Object_08ABA43C> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD60C8_construct_2(game, pointer_cast<Object_08ABB0B8>(self));
        self->method_table = pointer_cast<Object_08ABA600_vtable>(methods_08CD6018);
        (void)RecursiveLock_reset(game, address_of(self->lock));
    }
    put8(game, self + 76u, 0u);
    self->lock.node.f0 = 0u;
    self->lock.node.f4 = 0u;
    self->lock.node.f8.count = 0u;
}

GT_FUNCTION(0x08ABA4CCu, func_08ABA4CC, Word, (Game &game, Ptr<Object_08ABA43C> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = pointer_cast<Object_08ABA600_vtable>(methods_08CD6018);
        func_08B28BE0(game);
    }
    return func_08ABB100(game, self + 0x0u);
}

GT_FUNCTION(0x08ABA504u, Class_08CD6018_destroy, Word, (Game &game, Ptr<Object_08ABA43C> self)) {
    self->method_table = pointer_cast<Object_08ABA600_vtable>(methods_08CD6018);
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
    }
    return func_08ABB100(game, pointer_cast<Object_08ABB0B8>(self));
}

GT_FUNCTION(0x08ABA53Cu, Class_08CD6018_destroy_and_free, Void, (Game &game, Ptr<Object_08ABA43C> self)) {
    self->method_table = pointer_cast<Object_08ABA600_vtable>(methods_08CD6018);
    {
        GT_FRAME(0x10u);
        func_08B28BE0(game);
        func_08ABB100(game, pointer_cast<Object_08ABB0B8>(self));
    }
    operator_delete(game, self);
}

// 0x08ABA57C: 0x08AD3B00() runs first (result discarded), then 0x08B2B6F4(0x08CFFA54) makes a handle and
// 0x08B35254(handle) runs as a tail call.
GT_FUNCTION(0x08ABA57Cu, Class_08CD6018_destroy_node_pool, Void, (Game &game)) {
    GT_FRAME(0x10u);
    release_shared_buffer(game);
    const u32 handle = func_08B2B6F4(game, pointer_cast<Object_08AD68C8>(&g_08CFFA54));
    frame.close();
    gt_libc_free(game, handle);
}

// Class_08CD6018_open_if_name_matches(this, name) -> 0x08CFFA8C (and the slot takes this, its +0x4 cleared) when gt_libc_strcmp(name,
// 0x08CB4328) is 0, else 0.
GT_FUNCTION(0x08ABA5A8u, Class_08CD6018_open_if_name_matches, Word, (Game &game, Ptr<Object_08ABA43C> self, Ptr<u8> name)) {
    GT_FRAME(0x10u);
    u32 value = 0u;
    if (gt_libc_strcmp(game, name, text_08CB4328) == 0u) {
        g_kept_object = self;
        value = pointer_cast<Object_08AB8864_kept_v1>(&g_kept_object);
        g_08CFFA90 = 0u;
    }
    return value;
}

GT_FUNCTION(0x08ABA5F8u, func_08ABA5F8, Void, (Game &)) {
}

// Virtual call: the float moves to the second float argument, the first is 0, the flag is cut to a byte.
GT_FUNCTION(0x08ABA600u, func_08ABA600, Word, (Game &game, Ptr<Object_08ABA43C> object, u32 first, u32 second, u32 flag, float value)) {
    const Ptr<Object_08ABA600_vtable> vtable = object->method_table;
    low_word_before(game, vtable);
    const float zero = 0.0f;
    const u32 flag_byte = flag & 0xFFu;
    return call_table(game, vtable, 0x34u, {object, first, second, flag_byte}, {zero, value}).v0;
}

// Virtual call through slot +0x38 with a zero float argument.
GT_FUNCTION(0x08ABA630u, func_08ABA630, Word, (Game &game, Ptr<Object_08ABA43C> self)) {
    const Ptr<Object_08ABA600_vtable> vtable = self->method_table;
    const u32 method = vtable->second_method;
    low_word_before(game, vtable);
    const float zero_argument = 0.0f;
    low_word_before(game, vtable);
    return call_address(game, method, {self}, {zero_argument}).v0;
}

GT_FUNCTION(0x08ABA640u, func_08ABA640, Word, (Game &game)) {
    return get_global_object_field_18(game);
}

// Word +0x10 of what 08AD3C5C finds for key; 0 when nothing.
GT_FUNCTION(0x08ABA648u, Class_08CD6018_get_table_value_by_name, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, Ptr<u8> key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABA648_found> found = find_global_table_by_name(game, key);
    u32 value = 0u;
    if (found != 0u) value = found->f10;
    return value;
}

GT_FUNCTION(0x08ABA674u, Class_08CD6018_get_record_sixth_word, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, Ptr<u8> text, u32 a3)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABA674_record> record = get_record_by_name(game, text, a3);
    return record != 0u ? u32(record->sixth_word) : 0u;
}

// The first word of what the lookup of key finds, zero when it finds nothing.
GT_FUNCTION(0x08ABA75Cu, Class_08CD6018_get_table_value_by_index, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, u32 key)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08AD3C14_result> found = get_global_table_by_index(game, key);
    u32 value = 0u;
    if (found != 0u) value = found->f0;
    return value;
}

GT_FUNCTION(0x08ABA788u, Class_08CD6018_get_record_seventh_word, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, Ptr<u8> text, u32 a3)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABA788_record> record = get_record_by_name(game, text, a3);
    return record != 0u ? u32(record->seventh_word) : 0u;
}

GT_FUNCTION(0x08ABA7B8u, Class_08CD6018_get_record_first_word, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, Ptr<u8> text, u32 a3)) {
    GT_FRAME(0x10u);
    const Ptr<u32> record = get_record_by_name(game, text, a3);
    return record != 0u ? u32(*record) : 0u;
}

GT_FUNCTION(0x08ABA7E8u, Class_08CD6018_get_record_third_word, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, Ptr<u8> text, u32 a3)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABA7E8_record> record = get_record_by_name(game, text, a3);
    return record != 0u ? u32(record->f8) : 0u;
}

// Record fields: Class_08CD6018_get_record_eighth_word / Class_08CD6018_get_record_third_word / Class_08CD6018_get_record_first_word / Class_08CD6018_get_record_seventh_word / Class_08CD6018_get_record_sixth_word(-, -, x, y)
// -> the word at +0x1C / +0x8 / +0x0 / +0x18 / +0x14 of the record get_record_by_name(x, y) finds.
GT_FUNCTION(0x08ABA818u, Class_08CD6018_get_record_eighth_word, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA43C>, Ptr<u8> text, u32 a3)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ABA818_record> record = get_record_by_name(game, text, a3);
    return record != 0u ? u32(record->eighth_word) : 0u;
}

GT_FUNCTION(0x08ABA848u, clear_seven_words, Void, (Game &game, Ptr<Object_08ABA404> created)) {
    created->next = 0u;
    created->map = 0u;
    created->fC = 0u;
    created->f10 = 0u;
    created->callback = 0u;
    created->link = 0u;
    created->f0 = 0u;
}

// ---------------------------------------------------------------------------------------------------------------
// 0x08ABA868 (a0 = the object): allocate one 0x80-byte block per 0x08C1A1B8(0x08CFFA70) entry
// (0x08B2B4D8(0x80, count << 7)), register it with 0x08B2B760(0x08CFFA54, block, size, 0x80) and 0x08AD3E70(),
// set byte +0x4C = 1, then build the two-word record at sp (handler 0x08ABAD68, this) and register it:
// 0x08B2E314(6, -0x40), 0x08B2E134(that) and 0x08B1B96C(sp, that, 0), stored at +0x40. v0 = that last call's.
// No branches.
GT_FUNCTION(0x08ABA868u, Class_08CD6018_initialize_pool_and_thread, Word, (Game &game, Ptr<Object_08ABA43C> self)) {
    GT_FRAME(0x20u);
    const u32 count = get_dynres_blob_second_value(game, pointer_cast<Object_08C1A1B8>(&g_pool_init_config));
    const u32 size = count << 7;
    const u32 block = allocate_aligned_with_retry(game, 0x80u, size);
    initialize_pool_2(game, pointer_cast<Object_08AD68C8>(&g_08CFFA54), block, size, 0x80u);
    load_table_on_first_use(game);
    put8(game, self + 0x4Cu, 1u);
    put(game, frame.at(0u), 0x08ABAD68u);
    put(game, frame.at(4u), self);
    const u32 first = get_ranged_priority(game, 6u, 0xFFFFFFC0u);
    const u32 second = func_08B2E134(game, first);
    const u32 handler = create_thread_record_with_empty_callback(game, frame.at(0u), second, 0u);
    self->lock.node.f0 = handler;
    return handler;
}

GT_FUNCTION(0x08ABA90Cu, func_08ABA90C, Void, (Game &game, Ptr<Object_08ABA90C> self, u32 value)) {
    self->f4 = value;
}

// 0x08ABA914: runs 0x08ABA404(a0) under the 0x08CFFA2C lock: locked with 0x08B344E0, then 0x08B2B800(0x08CFFA54, a0),
// and the lock released by tail-calling 0x08B3457C(0x08CFFA2C).
GT_FUNCTION(0x08ABA914u, release_pooled_node, Void, (Game &game, Ptr<Object_08ABA404> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_node_pool_lock);
    func_08ABA404(game, self);
    push_node_onto_pool_free_list(game, &g_08CFFA54, pointer_cast<Object_08B2B800_1>(self));
    frame.close();
    gt_libc_page_heap_heap_unlock(game, &g_node_pool_lock);
}

// clear_seven_words with other constants:
GT_FUNCTION(0x08ABA98Cu, clear_seven_words_2, Void, (Game &game, Ptr<Object_08ABA98C> self)) {
    self->f4 = 0u;
    self->f8 = 0u;
    self->fC = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f0 = 0u;
}

// Virtual +0x30 of the object the holder at record+8 points to.
GT_FUNCTION(0x08ABA9ACu, Class_08CD6018_forward_entry_flag_to_owner, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA9AC_1> record, u32 flag_word)) {
    const Ptr<Object_08ABA9AC_holder> holder = record->holder;
    const u32 flag = flag_word & 0xFFu;
    if (holder == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABA9AC_object> object = holder->f0;
    const Ptr<Object_08ABA9AC_table> table = object->f0;
    low_word_before(game, object);
    return call_address(game, table->f30, {object, holder, flag}).v0;
}

GT_FUNCTION(0x08ABAA00u, Class_08CD6018_visit_used_blocks, Word, (Game &game, Ptr<Object_08ABA43C> self)) {
    constexpr u32 kList = &g_08CFFA54;
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    u32 pending = 0u;
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, lock);
        const u32 high = word(game, kList + 0x18u);
        const u32 low = word(game, kList + 0x14u);
        const u32 buffer = static_cast<u32>(operator_new_array(game, high + low));
        mark_free_slots(game, kList, buffer);
        if (word(game, kList + 0x14u) + word(game, kList + 0x18u) != 0u) {
            u32 index = 0u;
            u32 length = 0u;
            do {
                const u32 flag = u8_at(game, buffer + index);
                const u32 position = index;
                ++index;
                if (flag == 0u) {
                    const u32 method = self->method_table->f28;
                    const u32 item = Class_08CD60A8_get_block_address(game, kList, position);
                    call_address(game, method, {self, item});
                }
                length = word(game, kList + 0x14u) + word(game, kList + 0x18u);
            } while (index < length);
        }
        if (buffer != 0u) operator_delete_array(game, buffer);
        const u32 result = static_cast<u32>(RecursiveLock_release(game, lock));
        pending = self->lock.node.f0;
        self->lock.node.f0 = 0u;
        if (pending == 0u) return result;
        put8(game, self + 0x4Cu, 0u);
        signal_waiter_locked(game, lock);
    }
    return destroy_and_delete_global_thread(game, pending);
}

GT_FUNCTION(0x08ABAB44u, Class_08CD6018_set_two_fields_locked, Word, (Game &game, Ptr<Object_08ABA43C> self, Ptr<Object_08ABAB44_1> target, u32 value, u32 a3)) {
    {
        GT_FRAME(0x20u);
        RecursiveLock_acquire(game, address_of(self->lock));
        target->f14 = value;
        target->f18 = a3;
    }
    return static_cast<u32>(RecursiveLock_release(game, address_of(self->lock)));
}

// Continues only when the second argument has something at +8.
GT_FUNCTION(0x08ABAC10u, Class_08CD6018_enqueue_node_if_pending, Word, (Game &game, Ptr<Object_08ABA43C> self, Ptr<Object_08ABAB9C_1> node)) {
    const Ptr<Object_08ABAC10_pending> pending = node->pending;
    if (pending != 0u) return enqueue_node_once(game, self, node);
    return pending;
}

// Class_08CD6018_notify_owner_and_enqueue(this, x): with x's object (+0x8), its owner's (+0x0) virtual +0x34(object), then
// enqueue_node_once(this, x).
GT_FUNCTION(0x08ABAC2Cu, Class_08CD6018_notify_owner_and_enqueue, Void, (Game &game, Ptr<Object_08ABA43C> self, Ptr<Object_08ABAB9C_1> x)) {
    const Ptr<Object_08ABAC10_pending> object = x->pending;
    if (object == 0u) return;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ABAC2C_owner> owner = object->owner;
        (void)call_address(game, owner->method_table->f34, {owner, object});
    }
    enqueue_node_once(game, self, x);
}

GT_FUNCTION(0x08ABAD68u, func_08ABAD68, Word, (Game &game, Ptr<Object_08ABAC94> container)) {
    return run_work_list_loop(game, container);
}

GT_FUNCTION(0x08ABAD70u, allocate_pooled_node, Word, (Game &game)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, &g_node_pool_lock);
    Ptr<Object_08ABA404> created = 0u;
    if (g_08CFFA6C != 0u) {
        created = pop_free_node(game, &g_08CFFA54);
        if (created != 0u) clear_seven_words(game, created);
    }
    gt_libc_page_heap_heap_unlock(game, &g_node_pool_lock);
    return created;
}

// 0x08ABB0B8 (72 B): base init, then pushes the object onto the list head at 0x08D77184; v0 = the old head.
GT_FUNCTION(0x08ABB0B8u, Class_08CD60C8_construct, Word, (Game &game, Ptr<Object_08ABB0B8> self)) {
    GT_FRAME(0x10u);
    Class_08CD6248_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CD60C8;
    const Ptr<Object_08ABB0B8_head_slot> head_slot = pointer_cast<Object_08ABB0B8_head_slot>(&g_nodes_list_head);
    const Ptr<Object_08ABB0B8_result> old_head = head_slot->head;
    self->link.next = self;
    self->link.previous = old_head;
    head_slot->head = address_of(self->link);
    return old_head;
}

GT_FUNCTION(0x08ABB100u, func_08ABB100, Word, (Game &game, Ptr<Object_08ABB0B8> self)) {
    self->method_table = methods_08CD60C8;
    return func_08ABC75C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08ABB110u, Class_08CD60C8_destroy, Word, (Game &game, Ptr<Object_08ABB0B8> self)) {
    self->method_table = methods_08CD60C8;
    return func_08ABC75C(game, address_of(self->method_table));
}

GT_FUNCTION(0x08ABB120u, Class_08CD60C8_destroy_and_free, Void, (Game &game, Ptr<Object_08ABB0B8> self)) {
    self->method_table = methods_08CD60C8;
    {
        GT_FRAME(0x10u);
        func_08ABC75C(game, address_of(self->method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABB154u, func_08ABB154, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB15Cu, func_08ABB15C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB164u, func_08ABB164, Void, (Game &)) {
}

// --- list walks: head global, object at node+obj, next at node+next, slot of the object's vtable ---
GT_FUNCTION(0x08ABB204u, notify_nodes_third_event, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = &g_empty_listener_list;
    Ptr<Object_08ABB204_node> node = g_nodes_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABB204_obj> obj = node->f4;
        const Ptr<Object_08ABB204_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->f6C, {obj}).v0;
        node = node->next;
    }
    return result;
}

// Base constructor 0x08ABCD64 plus a vtable, then self is linked at the head of the global list at 0x08D77184; v0 is
// the list's old head.
GT_FUNCTION(0x08ABB250u, Class_08CD60C8_construct_2, Void, (Game &game, Ptr<Object_08ABB0B8> self)) {
    GT_FRAME(0x10u);
    constexpr u32 kListHead = &g_nodes_list_head;
    Class_08CD6248_construct_2(game, address_of(self->method_table));
    self->method_table = methods_08CD60C8;
    const Ptr<Object_08ABB0B8_result> previous = word(game, kListHead);
    const Ptr<Object_08ABB0B8_result> link = address_of(self->link);
    link->next = self;
    self->link.previous = previous;
    put(game, kListHead, link);
}

// 0x08ABB298: the global list at 0x08D77184 (object at +4, next at +0, virtual at +0x64), then the walk of
// 0x08ABA360.
GT_FUNCTION(0x08ABB298u, broadcast_to_all_lists, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_08ABB298_next> node = g_nodes_list_head; node != 0u;) {
            const Ptr<Object_08ABB298_object> object = node->f4;
            const Ptr<Object_08ABB298_table> table = object->table;
            call_pointer(game, table->broadcast_method, {object});
            const Ptr<Object_08ABB298_next> next = node->next;
            node = next;
        }
    }
    broadcast_to_first_list(game);
}

// 0x08ABB2E4: calls vtable slot 0x68 on each word +4 of the list at 0x08D77184, calls 0x08ABA3AC, then calls slot 0x6C
// on the (re-read) list's members.
GT_FUNCTION(0x08ABB2E4u, call_hooks_on_all_nodes, Void, (Game &game)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABB2E4_node> node = g_nodes_list_head; node != 0u; node = node->f0) {
        const Ptr<Object_08ABB2E4_object> object = node->f4;
        const Ptr<Object_08ABB2E4_table> table = object->f0;
        call_pointer(game, table->f68, {object});
    }
    call_virtual_on_all_nodes(game);
    for (Ptr<Object_08ABB2E4_node_v2> node = g_nodes_list_head; node != 0u; node = node->f0) {
        const Ptr<Object_08ABB2E4_object_v2> object = node->f4;
        const Ptr<Object_08ABB2E4_table_v2> table = object->f0;
        call_pointer(game, table->f6C, {object});
    }
}

GT_FUNCTION(0x08ABB390u, func_08ABB390, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    return methods_08CD6140;
}

GT_FUNCTION(0x08ABB3A0u, Class_08CD6140_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    return methods_08CD6140;
}

GT_FUNCTION(0x08ABB3B0u, Class_08CD6140_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6140;
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABB3C0u, func_08ABB3C0, Word, (Game &)) {
    return text_08CB436C;
}

GT_FUNCTION(0x08ABB3CCu, func_08ABB3CC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB3D4u, func_08ABB3D4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB3DCu, func_08ABB3DC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB3E4u, func_08ABB3E4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB3ECu, func_08ABB3EC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB3F4u, func_08ABB3F4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB3FCu, func_08ABB3FC, Word, (Game &)) {
    return 0u;
}

// invoke_if_name_matches(this, name) -> 0 when this's name (virtual +0x8) differs from name (gt_libc_strcmp);
// otherwise virtual +0x28.
GT_FUNCTION(0x08ABB404u, invoke_if_name_matches, Word, (Game &game, Ptr<Object_08ABB404> self, Ptr<u8> name)) {
    {
        GT_FRAME(0x10u);
        const Ptr<u8> mine = call_pointer(game, self->method_table->f8, {self}).v0;
        if (gt_libc_strcmp(game, name, mine) != 0u) {
            low_word_before(game, 0u); return 0u;
        }
    }
    return call_slot(game, self, 0x28u, {self}).v0;
}

GT_FUNCTION(0x08ABB470u, func_08ABB470, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB478u, func_08ABB478, Word, (Game &)) {
    return data_default_object_value;
}

GT_FUNCTION(0x08ABB484u, func_08ABB484, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABB48Cu, func_08ABB48C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB494u, func_08ABB494, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB49Cu, func_08ABB49C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4A4u, func_08ABB4A4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4ACu, func_08ABB4AC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4B4u, func_08ABB4B4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4BCu, func_08ABB4BC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4C4u, func_08ABB4C4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4CCu, func_08ABB4CC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4D4u, func_08ABB4D4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4DCu, func_08ABB4DC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4E4u, func_08ABB4E4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4ECu, func_08ABB4EC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4F4u, func_08ABB4F4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB4FCu, func_08ABB4FC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABB504u, notify_all_registered_objects, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = &g_empty_listener_list;
    Ptr<Object_08ABB504_node> node = g_listeners_list_head_2;
    while (node != 0u) {
        const Ptr<Object_08ABB504_obj> obj = node->f4;
        const Ptr<Object_08ABB504_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->notify_method, {obj}).v0;
        node = node->next;
    }
    return result;
}

GT_FUNCTION(0x08ABB57Cu, set_voice_looping_flag, Void, (Game &game, Ptr<Object_08ABB57C> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = holder->voice_object;
    if (object == 0u) return;
    call_slot(game, object, 0x70u, {object, holder, a1});
}

// Static init/fini entry: registers only for (1, 0xFFFF).
GT_FUNCTION(0x08ABB5ACu, run_static_initializer_2, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return;
    if (priority != 0xFFFFu) return;
    func_08AB9688(game, &g_08CFFA94, 0x08ABBC64u, 0u);
}

GT_FUNCTION(0x08ABB61Cu, set_voice_buffer_size, Void, (Game &game, Ptr<Object_08ABB61C> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = holder->held_voice;
    if (object == 0u) return;
    call_slot(game, object, 0x3Cu, {object, holder, a1});
}

GT_FUNCTION(0x08ABB64Cu, start_held_voice, Void, (Game &game, Ptr<Object_08ABB64C> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->held_voice;
    if (object == 0u) return;
    call_slot(game, object, 0x40u, {object, holder});
}

// set_voice_loop_count_or_length / set_voice_looping_flag(holder, arg): the virtual +0x48 / +0x70 of *holder (object, holder, arg).
GT_FUNCTION(0x08ABB6A4u, set_voice_loop_count_or_length, Void, (Game &game, Ptr<Object_08ABB6A4> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x48u, {object, holder, a1});
}

GT_FUNCTION(0x08ABB6D4u, set_voice_pan, Void, (Game &game, Ptr<Object_08ABB6D4> holder, float f0, float pan)) {
    if (holder == 0u) return;
    const u32 object = holder->held_voice;
    if (object == 0u) return;
    call_slot(game, object, 0x4Cu, {object, holder}, {f0, pan});
}

GT_FUNCTION(0x08ABB700u, set_voice_pitch_2, Void, (Game &game, Ptr<Object_08ABB57C> holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = holder->voice_object;
    if (object == 0u) return;
    call_slot(game, object, 0x50u, {object, holder}, {f0});
}

GT_FUNCTION(0x08ABB72Cu, set_voice_volume, Void, (Game &game, Ptr<Object_08ABB72C> holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x54u, {object, holder}, {f0});
}

// set_voice_looping_flag with other constants:
GT_FUNCTION(0x08ABB758u, func_08ABB758, Void, (Game &game, Ptr<Object_08ABB758> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x58u, {object, holder, a1});
}

// set_voice_looping_flag with other constants:
GT_FUNCTION(0x08ABB788u, func_08ABB788, Void, (Game &game, Ptr<Object_08ABB788> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x5Cu, {object, holder, a1});
}

GT_FUNCTION(0x08ABB860u, func_08ABB860, Void, (Game &game, Ptr<Object_08ABB860> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x6Cu, {object, holder});
}

GT_FUNCTION(0x08ABB88Cu, call_each_listener, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = &g_empty_listener_list;
    Ptr<Object_08ABB88C_node> node = g_listeners_list_head_2;
    while (node != 0u) {
        const Ptr<Object_08ABB88C_obj> obj = node->f4;
        const Ptr<Object_08ABB88C_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->call_method, {obj}).v0;
        node = node->next;
    }
    return result;
}

GT_FUNCTION(0x08ABB8D8u, call_each_listener_2, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = &g_empty_listener_list;
    Ptr<Object_08ABB8D8_node> node = g_listeners_list_head_2;
    while (node != 0u) {
        const Ptr<Object_08ABB8D8_obj> obj = node->f4;
        const Ptr<Object_08ABB8D8_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->call_method, {obj}).v0;
        node = node->next;
    }
    return result;
}

// find_first_listener_answer_2(x) -> the first non-zero virtual +0x20 (listener, x) on the list at kListeners7188.
GT_FUNCTION(0x08ABB924u, find_first_listener_answer_2, Word, (Game &game, Ptr<Object_08ABB924> x)) {
    constexpr u32 kListeners7188 = &g_listeners_list_head_2;
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABB924_node> node = word(game, kListeners7188); node != 0u; node = node->next) {
        const Ptr<Object_08ABB924_listener> listener = node->listener;
        const u32 answer = call_pointer(game, listener->method_table->f20, {listener, x}).v0;
        const u32 result = answer;
        if (answer != 0u) return result;
    }
    return 0u;
}

// broadcast_to_listeners(a, b): every registered handler (list at 0x08D77188, object +0x4) gets its virtual
// +0x24(a, b).
GT_FUNCTION(0x08ABB984u, broadcast_to_listeners, Void, (Game &game, Ptr<Object_08AB91D8> a, u32 b)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABB984_node> node = g_listeners_list_head_2; node != 0u; node = node->f0) {
        const Ptr<Object_08ABB984_handler> handler = node->handler;
        call_pointer(game, handler->method_table->f24, {handler, a, b});
    }
}

// query_listeners_by_name(const char *name) -> whether a listener (list at kListHeadD, virtual +0x2C(name), name
// defaulting to 0x08CB4374) answers; when exactly one listener did not, its virtual +0x28 instead.
GT_FUNCTION(0x08ABB9E8u, query_listeners_by_name, Word, (Game &game, u32 requested_name)) {
    constexpr u32 kListHeadD = &g_listeners_list_head_2;
    const u32 name = requested_name != 0u ? requested_name : text_08CB4374.address;
    u32 answered = 0u;
    u32 refused = 0u;
    Ptr<Object_08ABB9E8_listener> single = 0u;
    {
        GT_FRAME(0x20u);
        for (Ptr<Object_08ABB9E8_node> node = word(game, kListHeadD); node != 0u; node = node->next) {
            const Ptr<Object_08ABB9E8_listener> listener = node->f4;
            answered = call_pointer(game, listener->f0->f2C, {listener, name}).v0;
            if (answered != 0u) break;
            if (++refused == 1u) single = listener;
        }
    }
    const u32 result = answered;
    if (refused == 1u && single != 0u && answered == 0u) return call_slot(game, single, 0x28u, {single}).v0;
    return result;
}

GT_FUNCTION(0x08ABBBB8u, func_08ABBBB8, Void, (Game &game)) {
    GT_FRAME(0x10u);
    func_08AB9C38(game, &g_08CFFA94);
      // 0x08ABBBD0, the lui that reaches the list head; an empty list leaves it
    for (Ptr<Object_08ABBBB8_node> node = g_listeners_list_head_2; node != 0u; node = node->f0) {
        const Ptr<Object_08ABBBB8_object> object = node->f4;
        call_pointer(game, object->method_table->f10, {object});
    }
}

// func_08ABBC10(): the virtual +0xC of each object of the chain at 0x08D77188, then func_08AB9C28(0x08CFFA94) (tail call).
GT_FUNCTION(0x08ABBC10u, func_08ABBC10, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_08ABBC10_node> node = g_listeners_list_head_2; node != 0u; node = node->next) {
            const Ptr<Object_08ABBC10_object> object = node->f4;
            if (false)
                (void)call_pointer(game, object->method_table->fC, {object});
            else
                (void)call_pointer(game, object->method_table->fC, {object});
        }
    }
    func_08AB9C28(game, pointer_cast<Object_08AB9C28>(&g_08CFFA94));
}

// call_each_listener_3(): calls the virtual at +0x14 of every object in a global list (next at +0, object
// at +4).
GT_FUNCTION(0x08ABBC64u, call_each_listener_3, Void, (Game &game)) {
    constexpr u32 kListHeadD = &g_listeners_list_head_2;
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABBC64_node> node = word(game, kListHeadD); node != 0u; node = node->next) {
        const Ptr<Object_08ABBC64_object> object = node->f4;
        call_pointer(game, object->f0->f14, {object});
    }
}

GT_FUNCTION(0x08ABBCD8u, func_08ABBCD8, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    return methods_08CD61C0;
}

GT_FUNCTION(0x08ABBCE8u, Class_08CD61C0_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    return methods_08CD61C0;
}

GT_FUNCTION(0x08ABBCF8u, Class_08CD61C0_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD61C0;
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABBD08u, func_08ABBD08, Word, (Game &)) {
    return text_08CB437C;
}

GT_FUNCTION(0x08ABBD14u, func_08ABBD14, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD1Cu, func_08ABBD1C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD24u, func_08ABBD24, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD2Cu, func_08ABBD2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD34u, func_08ABBD34, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD3Cu, func_08ABBD3C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD44u, func_08ABBD44, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD4Cu, func_08ABBD4C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD54u, func_08ABBD54, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD5Cu, func_08ABBD5C, Word, (Game &)) {
    return 0xFFFFFFFFu;
}

// Writes 0 and -1 to the two outputs; returns 0.
GT_FUNCTION(0x08ABBD64u, func_08ABBD64, Word, (Game &game, Ptr<u32>, Ptr<u32>, Ptr<u32> zero_destination, Ptr<u32> minus_one_destination)) {
    *zero_destination = 0u;
    *minus_one_destination = 0xFFFFFFFFu;
    return 0u;
}

GT_FUNCTION(0x08ABBD78u, func_08ABBD78, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD80u, func_08ABBD80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBD88u, func_08ABBD88, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD90u, func_08ABBD90, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBD98u, func_08ABBD98, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDA0u, func_08ABBDA0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDA8u, func_08ABBDA8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDB0u, func_08ABBDB0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDB8u, func_08ABBDB8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDC0u, func_08ABBDC0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDC8u, func_08ABBDC8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDD0u, func_08ABBDD0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDD8u, func_08ABBDD8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDE0u, func_08ABBDE0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDE8u, func_08ABBDE8, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDF0u, func_08ABBDF0, Void, (Game &)) {
}

GT_FUNCTION(0x08ABBDF8u, func_08ABBDF8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABBE30u, forward_block_to_held_object, Void, (Game &game, Ptr<Object_08ABBE30> holder, u32 block)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const u32 object = holder->held_object;
    if (object == 0u) return;
    call_slot(game, object, 0x20u, {object, holder, block});
}

GT_FUNCTION(0x08ABBF28u, release_voice_object, Void, (Game &game, Ptr<Object_08ABBEF8> holder)) {
    if (holder == 0u) return;
    const Ptr<Object_08ABBEF8_object> object = holder->held_object;
    if (object == 0u) return;
    call_slot(game, object, 0x40u, {object, holder});
}

GT_FUNCTION(0x08ABBF54u, set_pan, Void, (Game &game, Ptr<Object_08ABBF54> holder, float f0, float pan)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x44u, {object, holder}, {f0, pan});
}

GT_FUNCTION(0x08ABBF80u, set_pitch, Void, (Game &game, Ptr<Object_08ABBF80> holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x48u, {object, holder}, {f0});
}

GT_FUNCTION(0x08ABBFACu, set_volume, Void, (Game &game, Ptr<Object_08ABBFAC> holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x4Cu, {object, holder}, {f0});
}

// func_08ABBFD8(holder, x): the virtual +0x50 of the object *holder (object, holder, x) (tail call). A null holder, or a null object
// (v0 = 0), only returns: the original branches to its own `jr ra` at 0x08ABC000.
GT_FUNCTION(0x08ABBFD8u, func_08ABBFD8, Void, (Game &game, Ptr<Object_08ABBFD8> holder, u32 x)) {
    if (holder == 0u) {
        return;
    }
    const u32 object = holder->held_object;
    if (object == 0u) {
        return;
    }
    call_slot(game, object, 80u, {object, holder, x});
}

} // namespace gt::game
