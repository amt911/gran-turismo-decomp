// Functions that share the helpers of this file.
#include "gt/types/08AC.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// The float in token 0 of the line, through the token object at `token`.
float read_position_value(Game &game, u32 token, u32 text) {
    lookup_variable_stride_entry(game, token, text, 0u);
    const float value = func_08AC28E8(game, token);
    func_08AC26DC(game);
    return value;
}

// The string in token `index` of the line, through the token object at `token`.
u32 read_token_string(Game &game, u32 token, u32 text, u32 index) {
    lookup_variable_stride_entry(game, token, text, index);
    const u32 string = func_08AC2900(game, token);
    func_08AC26DC(game);
    return string;
}

// POSX / POSY / POSZ with a name: sets the axis flag and value of the object's data and hands it the name and its length.
void set_named_position(Game &game, u32 self, u32 name, float value, u32 flag_offset) {
    const u32 data = word(game, self + 0xCu);
    const u32 axis = (flag_offset - 0x98u) / 0xCu;
    put8(game, data + flag_offset, 1u);
    put_float(game, data + 0x9Cu + 0xCu * axis, value);
    const u32 length = gt_libc_strlen(game, name);
    assign_chars_2(game, data + 0xA0u + 0xCu * axis, name, length);
}

} // namespace

// Applies one text line to a settings object, by the line's four-character key: PLCK, DIRE, DIRY or POSX / POSY / POSZ.
// Returns 1 for a known key, 0 otherwise.
GT_FUNCTION(0x08870A38u, apply_setting_line, Word, (Game &game, Ptr<Object_0886AAA4_1> self, u32, u32 text)) {
    GT_FRAME(0xC0u);
    GT_LOCAL(Object_08AC2894, local_0, 0u);
    GT_LOCAL(Object_08AC2894, local_10, 0x10u);
    GT_LOCAL(Object_08AC28E8, local_14, 0x14u);
    GT_LOCAL(Object_08AC28E8, local_1C, 0x1Cu);
    GT_LOCAL(Object_08AC28E8, local_20, 0x20u);
    GT_LOCAL(Object_08AC2894, local_3C, 0x3Cu);
    const u32 key = func_08AC2690(game, text);
    if (key == 0x504C434Bu) {
        // PLCK
        lookup_variable_stride_entry(game, address_of(local_10), text, 0u);
        const u32 present = has_nonzero_target_word(game, &local_10);
        func_08AC26DC(game);
        if (present == 0u) {
            set_name_and_transform(game, self, 0u, 0u, 0u, 0u);
            return 1u;
        }
        const Ptr<u8> handle = read_token_string(game, frame.at(0xCu), text, 1u);
        if (handle == 0u || *handle == 0u) {
            set_name_and_transform(game, self, handle, 0u, 0u, 0u);
            return 1u;
        }
        Ptr<Vector3> position = 0u;
        const Ptr<u8> position_text = read_token_string(game, frame.at(0x8u), text, 2u);
        if (position_text != 0u && *position_text != 0u) {
            parse_comma_separated_floats(game, frame.at(0x60u), pointer_cast<s8>(position_text));
            for (u32 i = 0u; i < 4u; ++i) put_float(game, frame.at(0x70u) + 4u * i, float_at(game, frame.at(0x60u) + 4u * i));
            position = frame.at(0x70u);
        }
        Ptr<Vector3> rotation = 0u;
        const Ptr<u8> rotation_text = read_token_string(game, frame.at(0x4u), text, 3u);
        if (rotation_text != 0u && *rotation_text != 0u) {
            parse_comma_separated_floats(game, frame.at(0x40u), pointer_cast<s8>(rotation_text));
            for (u32 i = 0u; i < 4u; ++i) put_float(game, frame.at(0x50u) + 4u * i, float_at(game, frame.at(0x40u) + 4u * i));
            scale_vector4(game, frame.at(0x50u), float_of(0x3C8EFA35u));  // degrees to radians
            for (u32 i = 0u; i < 4u; ++i) put_float(game, frame.at(0x80u) + 4u * i, float_at(game, frame.at(0x50u) + 4u * i));
            rotation = frame.at(0x80u);
        }
        lookup_variable_stride_entry(game, address_of(local_0), text, 4u);
        const u32 flag = has_nonzero_target_word(game, &local_0);
        func_08AC26DC(game);
        set_name_and_transform(game, self, handle, flag, position, rotation);
    } else if (key == 0x44495245u) {
        // DIRE
        const float x = read_position_value(game, frame.at(0x24u), text);
        lookup_variable_stride_entry(game, address_of(local_20), text, 1u);
        const float y = func_08AC28E8(game, &local_20);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, address_of(local_1C), text, 2u);
        const float z = func_08AC28E8(game, &local_1C);
        func_08AC26DC(game);
        set_rotation_from_angles(game, pointer_cast<Object_0887051C>(self), x, y, z);
    } else if (key == 0x44495259u) {
        // DIRY
        lookup_variable_stride_entry(game, address_of(local_3C), text, 0u);
        const u32 present = has_nonzero_target_word(game, &local_3C);
        func_08AC26DC(game);
        lookup_variable_stride_entry(game, address_of(local_14), text, 1u);
        const float value = func_08AC28E8(game, &local_14);
        func_08AC26DC(game);
        if (present != 0u) put_float(game, self->target + 0x84u, value);
        else set_rotation_from_angles(game, pointer_cast<Object_0887051C>(self), 0.0f, value, 0.0f);
    } else if (key == 0x504F5359u) {
        // POSY
        const float value = read_position_value(game, frame.at(0x34u), text);
        const Ptr<u8> name = read_token_string(game, frame.at(0x30u), text, 1u);
        if (name != 0u && *name != 0u) set_named_position(game, self, name, value, 0xA4u);
        else func_08870470(game, self, value);
    } else if (key == 0x504F535Au) {
        // POSZ
        const float value = read_position_value(game, frame.at(0x2Cu), text);
        const Ptr<u8> name = read_token_string(game, frame.at(0x28u), text, 1u);
        if (name != 0u && *name != 0u) set_named_position(game, self, name, value, 0xB0u);
        else func_0887047C(game, self, value);
    } else if (key == 0x504F5358u) {
        // POSX
        const float value = read_position_value(game, address_of(local_3C), text);
        const Ptr<u8> name = read_token_string(game, frame.at(0x38u), text, 1u);
        if (name != 0u && *name != 0u) set_named_position(game, self, name, value, 0x98u);
        else func_08870464(game, self, value);
    } else {
        return 0u;
    }
    return 1u;
}

} // namespace gt::game
