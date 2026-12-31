// Colours, material, lights and fog.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/output.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08B5.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <initializer_list>

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;

namespace {

// Gives where the next command goes, which is what the callers of these functions find in v0.
template <class... Words> u32 append(Words... words) { return render::write(words...) + 4u * sizeof...(words); }

inline u32 read_scalar_bits(auto &context, u32 index) { return context.vfpu_scalar_bits(index); }

u32 pack_floats(Game &game, u32 floats) {
    const u32 result = func_08B57E68(game, floats);
    return result;
}

} // namespace

// PspLists_leave_switches(mask) / clear_texture_given_bits(mask): clears the bits of `mask` in the word +0x48 / +0x278 of the state.
GT_FUNCTION(0x08B5711Cu, PspLists_leave_switches, Void, (Game &game, u32 switches)) {
    render_state->switches_ours = render_state->switches_ours & ~switches;
}

// Clears in the graphics state word at 0x08D6D078 every bit set in a0; returns the state base 0x08D6CE00 in v0.
GT_FUNCTION(0x08B57138u, clear_texture_given_bits, Word, (Game &game, u32 mask)) {
    render_state->texture_given = render_state->texture_given & ~mask;
    return &render_state;
}

// mark_light_changed(i): byte 1 at 0x08D6CE0C + i * 40 - 3601; bit 10 of the flags.
GT_FUNCTION(0x08B57154u, mark_light_changed, Void, (Game &game, u32 light_number)) {
    render_state->lights[light_number - 101u].changed = 1u;
    render_state->pending |= Pending::Lights;
}

// The light is off (light_number: 101 is the first).
GT_FUNCTION(0x08B5718Cu, turn_light_off, Word, (Game &game, u32 light_number)) {
    render_state->lights[light_number - 101u].on = 0u;
    return address_of(render_state->lock[12u]);  // what the sum of the address leaves in v0; nobody reads it
}

// add_forced_switches(mask): sets the bits of `mask` in the word +0x44 and bit 0 of the flags.
GT_FUNCTION(0x08B571ACu, add_forced_switches, Void, (Game &game, u32 enabled)) {
    const u32 mask = render_state->switches_forced;
    const u32 flags = render_state->pending;
    render_state->pending = flags | Pending::Switches;
    render_state->switches_forced = mask | enabled;
}

// Ors a0 into the graphics state's word at +0x27C and sets bit 7 of its flag word at +0x6C; v0 ends at the state address.
GT_FUNCTION(0x08B571D0u, PspLists_resend_texture, Void, (Game &game, u32 options)) {
    const Ptr<render::State> state = &render_state;
    const u32 value = state->texture_changed | options;
    state->pending |= Pending::Texture;
    state->texture_changed = value;
}

// PspLists_set_dither(values): appends four display-list words (commands 226..229) to the graphics library's list: command << 24 | the four values at
// values + 16 i + {12, 8, 4, 0}, each clamped to -8..7 and kept to 4 bits, in nibbles 3..0. The list pointer advances by 16; v0 = the library state.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a value below -8 or above 7 (the clamps).
GT_FUNCTION(0x08B571F4u, PspLists_set_dither, Void, (Game &game, Ptr<Object_08B571F4> rows)) {
    render::Output out(&render_state);
    const auto nibble = [&](Ptr<u32> at) {
        s32 v = static_cast<s32>(*at);
        if (v < -8) v = -8;
        if (v > 7) v = 7;
        return static_cast<u32>(v) & 0xFu;
    };
    for (u32 row = 0u; row != 4u; ++row) {
        const u32 packed = render::command(Command::Dither0 + row, (nibble(address_of(rows->fourth_nibble)) << 12) | (nibble(address_of(rows->third_nibble)) << 8) |
                                                                       (nibble(address_of(rows->second_nibble)) << 4) | nibble(address_of(rows->f0)));
        out.add(packed);
        ++rows;
    }
    out.end();
}

// PspLists_set_material_from_vertex(a, b): state +0x23C = a code from (a, b), bit 9 of the flags.
GT_FUNCTION(0x08B57278u, PspLists_set_material_from_vertex, Void, (Game &game, u32 side, u32 which)) {
    u32 code;
    if (side == 2u) code = 0u;  // the original branches straight to the store of 0
    else if (which == 1u) code = 2u;
    else if (which == 0u) code = 1u;
    else if (which == 2u) code = 3u;
    else if (which == 4u) code = 4u;
    else code = 0u;
    const u32 flags = render_state->pending | Pending::Material;
    render_state->material_from_vertex = code;
    render_state->pending = flags;
}

// mode (a0), f12: unless mode is 2, appends the GE command 0x5B with the float's bits >> 8 to the display list.
GT_FUNCTION(0x08B572C8u, PspLists_set_material_shine, Word, (Game &game, u32 side, float shine)) {
    if (side == 2u) return 2u;
    const u32 bits = bits_of(shine);
    render::write(render::command(Command::MaterialShine, bits >> 8));
    return bits >> 8;
}

// Forwards with the third argument, an integer, as a float.
GT_FUNCTION(0x08B57300u, func_08B57300, Word, (Game &game, u32 side, u32, u32 integer_shine)) {
    const float shine = static_cast<float>(static_cast<s32>(integer_shine));
    return PspLists_set_material_shine(game, side, shine);
}

// Unless `mode` is 2 or `kind` is past 4, appends the GE commands of that kind carrying `value` (low 24 bits, and for some
// kinds its top byte) to the display list.
GT_FUNCTION(0x08B5730Cu, PspLists_set_material_colour, Void, (Game &game, u32 side, u32 which, u32 colour)) {
    if (side == 2u) {
        return;
    }
    if (which >= 5u) {
        return;
    }
    const u32 alpha = render::command(Command::MaterialAlpha, colour >> 24);
    switch (which) {
    case 0u: render::write(render::command(Command::MaterialAmbient, colour)); break;
    case 1u: render::write(render::command(Command::MaterialDiffuse, colour), alpha); break;
    case 3u: render::write(render::command(Command::MaterialEmitted, colour)); break;
    case 4u: render::write(render::command(Command::MaterialSpecular, colour)); break;
    default: render::write(render::command(Command::MaterialAmbient, colour), render::command(Command::MaterialDiffuse, colour), alpha); break;
    }
}

GT_FUNCTION(0x08B57420u, set_material_from_floats, Word, (Game &game, u32 mode, u32 selector, Ptr<Object_08B57420_2> floats)) {
    constexpr u32 kJumpTable = methods_08C956C8;
    GT_FRAME(0x10u);
    if (mode == 2u) {
        return 2u;
    }
    if (selector >= 12u) {
        return 0u;
    }
    switch (selector) {
    case 0u: {
        const u32 packed = pack_floats(game, floats);
        return append(render::command(Command::MaterialAmbient, packed));
    }
    case 1u: {
        const u32 packed = pack_floats(game, floats);
        return append(render::command(Command::MaterialDiffuse, packed), render::command(Command::MaterialAlpha, packed >> 24));
    }
    case 2u: {
        const u32 packed = pack_floats(game, floats);
        return append(render::command(Command::MaterialAmbient, packed), render::command(Command::MaterialDiffuse, packed), render::command(Command::MaterialAlpha, packed >> 24));
    }
    case 3u: {
        const u32 packed = pack_floats(game, floats);
        return append(render::command(Command::MaterialEmitted, packed));
    }
    case 4u: {
        const u32 packed = pack_floats(game, floats);
        return append(render::command(Command::MaterialSpecular, packed));
    }
    case 11u: {
        const u32 raw = floats->raw_value;
        const u32 command = render::command(Command::MaterialShine, raw >> 8);
        (void)append(command);
        return command;
    }
    default:
        return kJumpTable + selector * 4u;
    }
}

// (mode, format, value pointer): appends the GE commands for one value to the display list and returns the new list pointer
// (the float command returns the command word). Mode 2 returns 2, format >= 12 returns 0.
GT_FUNCTION(0x08B57598u, set_material_from_integers, Word, (Game &game, u32 mode, u32 format, Ptr<Object_08B57598_2> source)) {
    GT_FRAME(0x10u);
    if (mode == 2u) {
        return 2u;
    }
    if (format >= 12u) {
        return 0u;
    }
    const Ptr<u32> entry = methods_08C956F8 + format * 4u;
    // The jump table of the switch: the cases are the addresses of the original code blocks.
    switch (*entry) {
    case 0x08B575D0u: {
        const u32 value = func_08B57F14(game, source);
        return append(render::command(Command::MaterialEmitted, value));
    }
    case 0x08B575FCu: {
        const u32 value = func_08B57F14(game, source);
        return append(render::command(Command::MaterialAmbient, value));
    }
    case 0x08B57628u: {
        const u32 value = func_08B57F14(game, source);
        return append(render::command(Command::MaterialDiffuse, value), render::command(Command::MaterialAlpha, value >> 24));
    }
    case 0x08B57664u: {
        const u32 value = func_08B57F14(game, source);
        return append(render::command(Command::MaterialSpecular, value));
    }
    case 0x08B57690u: {
        const u32 value = func_08B57F14(game, source);
        return append(render::command(Command::MaterialAmbient, value), render::command(Command::MaterialDiffuse, value),
                          render::command(Command::MaterialAlpha, value >> 24));
    }
    case 0x08B576D8u: {
        const float converted = static_cast<float>(signed_of(source->red));
        const u32 command = render::command(Command::MaterialShine, converted);
        append(command);
        return command;
    }
    default:
        return entry;
    }
}

// 0x08B57714: appends the two-word command built from a1 to the display list at a0 + 0x5C and stores a1 at
// a0 + 0x244; v0 = the first command word (0x5C prefix).
GT_FUNCTION(0x08B57714u, set_ambient_2, Word, (Game &game, Ptr<render::State> self, u32 value)) {
    const u32 first = render::command(Command::AmbientColour, value);
    const u32 second = render::command(Command::AmbientAlpha, value >> 24);
    self->ambient_colour = value;
    render::write(self, first, second);
    return first;
}

// PspLists_set_ambient(): set_ambient_2(state) (tail call).
GT_FUNCTION(0x08B57744u, PspLists_set_ambient, Void, (Game &game, u32 which, u32 colour)) {
    set_ambient_2(game, &render_state, colour);
}

// PspLists_set_separate_specular(kind, bit): appends 0x5E000000 | bit & 1 only when kind is 3 (v0 = 3 otherwise, else the old list pointer).
GT_FUNCTION(0x08B57750u, PspLists_set_separate_specular, Void, (Game &game, u32 which, u32 on)) {
    if (which != 3u) return;
    render::write(render::command(Command::SeparateSpecular, on & 1u));
}

// PspLists_set_ambient_from(a0, a1): set_ambient_2(state, func_08B57E68(a1)) (a tail call).
GT_FUNCTION(0x08B57780u, PspLists_set_ambient_from, Void, (Game &game, u32 which, u32 colour)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B57E68(game, colour);
    set_ambient_2(game, &render_state, value);
}

// 0x08B577A8: components's four words are packed by func_08B57F14, then written into the graphics library's state block (+0x5C / +0x244).
GT_FUNCTION(0x08B577A8u, set_ambient_from_components, Word, (Game &game, u32, Ptr<Object_08B57598_2> components)) {
    u32 packed;
    {
        GT_FRAME(0x10u);
        packed = func_08B57F14(game, components);
    }
    return set_ambient_2(game, &render_state, packed);
}

// Appends one word command to the display list at a0 + 0x5C: top byte (a1 + 3 * a2) << 24 with the low 24 bits of a3; v0 is the word.
GT_FUNCTION(0x08B577D0u, write_indexed_command, Void, (Game &game, Ptr<render::State> state, u32 a, u32 b, u32 c)) {
    const u32 command = render::command(Command(a + b * 3u), c);
    render::write(state, command);
}

// Appends one float command to the display list at state + 0x5C: top byte (a + b) << 24 with bits 8..31 of f12;
// v0 is the command with its top byte cleared (the shifted float bits before `ins`).
GT_FUNCTION(0x08B577F8u, write_float_command, Void, (Game &game, Ptr<render::State> state, u32 a, u32 b, float value)) {
    const u32 float_bits = bits_of(value);
    const u32 shifted = float_bits >> 8;
    const u32 command = render::command(Command(a + b), shifted);
    render::write(state, command);
}

// PspLists_set_light_colour(a, kind, c): kind 1 -> code 144, 0 -> 143, 4 -> 145 (another kind returns 4); then write_indexed_command(kGuState, code, a - 101, c)
// (tail call; v0 = 1 for kind 0 or 1, 4 for kind 4).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a kind other than 0, 1 and 4 (returns 4).
GT_FUNCTION(0x08B57820u, PspLists_set_light_colour, Void, (Game &game, u32 light, u32 which, u32 colour)) {
    u32 code;
    if (which == 1u) {
        code = 144u;
    } else if (which == 0u) {
        code = 143u;
    } else {
        if (which != 4u) return;
        code = 145u;
    }
    write_indexed_command(game, &render_state, code, light - 101u, colour);
}

// Stores the vector C000 in record `index` (40 bytes, from +0x190) at +0xC, its transform by the matrix at object->0xFE0 at +0x18,
// and flags whether its fourth lane is not zero.
GT_FUNCTION(0x08B57860u, set_light_position, Void, (Game &game, Ptr<render::State> object, u32 index)) {
    const Ptr<render::Light> light = address_of(object->lights[index]);
    // The fourth number is read through the first word, which the first number overwrites at once.
    vfpu::store_scalar(game.rt, game.ctx, 0x60u, address_of(light->given.x));
    const bool is_zero = light->given.x == 0.0f;
    vfpu::store_scalar(game.rt, game.ctx, 0x00u, address_of(light->given.x));
    vfpu::store_scalar(game.rt, game.ctx, 0x20u, address_of(light->given.y));
    vfpu::store_scalar(game.rt, game.ctx, 0x40u, address_of(light->given.z));
    const u32 matrix = object->matrices.world;
    for (u32 column = 0u; column < 4u; ++column) vfpu::load_quad(game.rt, game.ctx, 4u + column, matrix + 0x10u * column);
    vfpu::transform(game.ctx, 0x01u, 0x24u, 0x00u, 4u, 4u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, address_of(light->place.x));
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, address_of(light->place.y));
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, address_of(light->place.z));
    light->on = 1u;
    light->near = is_zero ? 0u : 1u;
    light->changed = 1u;
    object->pending |= render::Pending::Lights;
}

// a0 = the object, index = a slot index (40-byte records at +0x19C): the slot's position is the point in C000 through
// the 3x3 part of the matrix at [a0 + 0xFE0]; marks the slot set (+0x26, +0x27) and the object dirty (0x400).
GT_FUNCTION(0x08B578E8u, set_light_direction, Void, (Game &game, Ptr<render::State> self, u32 index)) {
    const Ptr<render::Light> light = address_of(self->lights[index]);
    const u32 matrix = self->matrices.world;
    vfpu::load_quad(game.rt, game.ctx, 0x04u, matrix);
    vfpu::load_quad(game.rt, game.ctx, 0x05u, matrix + 0x10u);
    vfpu::load_quad(game.rt, game.ctx, 0x06u, matrix + 0x20u);
    vfpu::transform(game.ctx, 0x01u, 0x24u, 0x00u, 3u, 3u);
    light->on = 1u;
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, address_of(light->direction.x));
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, address_of(light->direction.y));
    light->changed = 1u;
    vfpu::store_scalar(game.rt, game.ctx, 0x41u, address_of(light->direction.z));
    self->pending |= Pending::Lights;
}

// Appends GE command index*3+base_command with the float f12 (top 24 bits) to the list at +0x5C.
GT_FUNCTION(0x08B57938u, write_indexed_float_command, Void, (Game &game, Ptr<render::State> self, u32 base_command, u32 index, float value)) {
    const u32 code = index * 3u + base_command;
    const u32 bits = std::bit_cast<u32>(value);
    const u32 argument_value = bits >> 8;
    const u32 command = render::command(Command(code), argument_value);
    render::write(self, command);
}

// Handles the settings commands 6..10 (a1) for slot a0 - 0x65; f12 is the value of command 7, which sets the slot's flag
// byte (0 when the value equals the constant at 0x08CB61C4) and raises the state's dirty bit 0x400.
GT_FUNCTION(0x08B57968u, PspLists_set_light_number, Void, (Game &game, u32 light, u32 which, float value)) {
    const u32 command = which - 6u;
    const u32 index = light - 0x65u;
    const Ptr<render::State> state = &render_state;
    {
        GT_FRAME(0x10u);
        if (command >= 5u) {
            return;
        }
        if (command == 1u) {
            const Ptr<u8> enabled = state + index * 0x28u + 0x1C1u;
            if (value == g_light_number_sentinel) {
                *enabled = 0u;
            } else {
                *enabled = 1u;
                // light still holds this case's own address, taken from the jump table.
                const float scaled = cos_degrees(game, value);
                write_float_command(game, state, 0x8Bu, index, scaled);
            }
            const u32 dirty = state->pending | Pending::Lights;
            state->pending = dirty;
            return;
        }
    }
      // the jump-table entry's address
    if (command == 0u) {
        write_float_command(game, state, 0x87u, index, value);
    } else if (command == 2u) {
        write_indexed_float_command(game, state, 0x7Bu, index, value);
    } else if (command == 3u) {
        write_indexed_float_command(game, state, 0x7Cu, index, value);
    } else {
        write_indexed_float_command(game, state, 0x7Du, index, value);
    }
}

// PspLists_set_light(id, kind, value): dispatches on kind (jump table at 0x08C9573C, read from the ELF) with s = id - 0x65:
// kinds 0 / 1 / 4 tail-call write_indexed_command(state, 0x8F / 0x90 / 0x91, s, func_08B57E68(value)); 5 loads value's three
// floats into VFPU C000 and tail-calls set_light_direction(state, s); 6-10 tail-call PspLists_set_light_number(s, kind, f12 = *value); 13 loads
// four floats and tail-calls set_light_position(state, s); 2, 3, 11, 12 and kinds past 13 return.
GT_FUNCTION(0x08B57AB8u, PspLists_set_light, Void, (Game &game, u32 light, u32 what, Ptr<float> values)) {
    const u32 s = light - 0x65u;
    GT_FRAME(0x10u);
    if (what >= 14u) return;
    switch (what) {
    case 0u: case 1u: case 4u: {
        const u32 command = what == 0u ? 0x8Fu : (what == 1u ? 0x90u : 0x91u);
        const u32 result = func_08B57E68(game, values);
        frame.close();
        return write_indexed_command(game, &render_state, command, s, result);
    }
    case 5u:
        for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, values + 4u * row);
        frame.close();
        return set_light_direction(game, &render_state, s);
    case 13u:
        for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, values + 4u * row);
        frame.close();
        return set_light_position(game, &render_state, s);
    case 6u: case 7u: case 8u: case 9u: case 10u: {
        const float number = *values;
        frame.close();
        return PspLists_set_light_number(game, s, what, number);
    }
    default:
        return;
    }
}

// 0x08B57D40: appends one display-list command to the buffer at 0x08D6CE00: writes
// `0xCF000000 | (a0 & 0xFFFFFF)` at the current write pointer (base->[0x5C]), advances it by 4, and
// saves a0 as the previous value (base->[0x190]); returns that previous value (v0, and v1 = the command).
GT_FUNCTION(0x08B57D40u, set_fog_colour_2, Void, (Game &game, u32 value)) {
    render_state->fog_colour = value;
    render::write(render::command(Command::FogColour, value));
}

// PspLists_set_fog_colour(a0..): f15 = the float at 0x08CB61C8 for pack_colour_from_floats, whose result is passed to set_fog_colour_2 as its only argument (a tail call).
GT_FUNCTION(0x08B57D6Cu, PspLists_set_fog_colour, Void, (Game &game, float red, float green, float blue)) {
    GT_FRAME(0x10u);
    const float next_f3 = g_fog_colour_next_f3;
    const u32 result = pack_colour_from_floats(game, red, green, blue, next_f3);
    set_fog_colour_2(game, result);
}

// PspLists_set_fog_range(near, far): records both (+0x194, +0x198) and appends 0xCD000000 | bits(far) >> 8 and 0xCE000000 | bits(K / (far - near)) >> 8, K the float at 0x08CB61CC.
GT_FUNCTION(0x08B57D90u, PspLists_set_fog_range, Word, (Game &game, float nearest, float farthest)) {
    const float quotient = g_fog_range_numerator / (farthest - nearest);
    render::write(render::command(Command::FogEnd, farthest), render::command(Command::FogScale, quotient));
    render_state->fog_far = farthest;
    render_state->fog_near = nearest;
    return std::bit_cast<u32>(quotient);  // the last value the original moves through v0
}

// Stores a0 at 0x08D6D0C4 and returns the base address 0x08D70000 in v0.
GT_FUNCTION(0x08B57DE8u, PspLists_set_colour, Word, (Game &game, u32 colour)) {
    render_state->colour = colour;
    return 0x08D70000u;
}

// The vector is already in the VFPU (C000); rounds to the nearest and returns the packed scalar bits.
GT_FUNCTION(0x08B57DF4u, pack_colour_vector, Word, (Game &game)) {
    ::gt::vfpu::load_half(game.ctx, 1u, 0x5BF8u);
    ::gt::vfpu::unary(game.ctx, 4u, 0u, 0u, 4u);
    ::gt::vfpu::scale(game.ctx, 0u, 0u, 1u, 4u);
    ::gt::vfpu::float_to_int(game.ctx, 16u, 0u, 0u, 23u, 4u);
    ::gt::vfpu::pack_ints(game.ctx, 0u, 0u, 0u, 4u);
    return read_scalar_bits(game.ctx, 0u);
}

// Five floats (f12..f16): f16 scales the colour (f12, f13, f14, f15) in the VFPU, then 0x08B57DF4 packs it.
GT_FUNCTION(0x08B57E10u, pack_scaled_colour, Word, (Game &game, float value, float green, float blue, float alpha, float f4)) {
    const u32 first = std::bit_cast<u32>(value);
    const u32 second = std::bit_cast<u32>(green);
    const u32 third = std::bit_cast<u32>(blue);
    const u32 fourth = std::bit_cast<u32>(alpha);
    const u32 factor = std::bit_cast<u32>(f4);
    vfpu::move_to(game.ctx, factor, 0x00u);
    vfpu::move_to(game.ctx, first, 0x01u);
    vfpu::move_to(game.ctx, second, 0x21u);
    vfpu::move_to(game.ctx, third, 0x41u);
    vfpu::move_to(game.ctx, fourth, 0x61u);
    vfpu::scale(game.ctx, 0x00u, 0x01u, 0x00u, 4u);
    return pack_colour_vector(game);
}

// Moves the four floats into VFPU S000..S003 and goes on in 0x08B57DF4.
GT_FUNCTION(0x08B57E40u, pack_colour_from_floats, Word, (Game &game, float x, float y, float z, float w)) {
    vfpu::move_to(game.ctx, bits_of(x), 0x00u);
    vfpu::move_to(game.ctx, bits_of(y), 0x20u);
    vfpu::move_to(game.ctx, bits_of(z), 0x40u);
    vfpu::move_to(game.ctx, bits_of(w), 0x60u);
    return pack_colour_vector(game);
}

// 0x08B57E68 (a0 = four floats): loads them into VFPU S000..S003 (C000) and tail calls pack_colour_vector.
GT_FUNCTION(0x08B57E68u, func_08B57E68, Word, (Game &game, u32 floats)) {
    vfpu::load_scalar(game.rt, game.ctx, (0u * 0x20u), floats);
    vfpu::load_scalar(game.rt, game.ctx, (1u * 0x20u), floats + 4u);
    vfpu::load_scalar(game.rt, game.ctx, (2u * 0x20u), floats + 8u);
    vfpu::load_scalar(game.rt, game.ctx, (3u * 0x20u), floats + 0xCu);
    return pack_colour_vector(game);
}

// Packs an 8888 colour into 5551.
GT_FUNCTION(0x08B57E7Cu, convert_8888_to_5551, DoubleWord, (Game &, u32 colour)) {
    const u32 red = (colour >> 3) & 0x1Fu;
    const u32 green = (colour >> 11) & 0x1Fu;
    const u32 blue = (colour >> 19) & 0x1Fu;
    const u32 alpha = (colour >> 31) & 1u;
    const u32 high = blue | (alpha << 5);
    return pair(red | (green << 5) | (high << 10), high);
}

// RGBA5551 to RGBA8888.
GT_FUNCTION(0x08B57E9Cu, convert_5551_to_8888, Word, (Game &, u32 packed)) {
    const u32 red5 = packed & 0x1Fu;
    const u32 green5 = (packed >> 5) & 0x1Fu;
    const u32 blue5 = (packed >> 10) & 0x1Fu;
    const u32 red = ((red5 >> 2) & ~(0x1Fu << 3)) | (red5 << 3);
    const u32 green = ((green5 >> 2) & ~(0x1Fu << 3)) | (green5 << 3);
    const u32 blue = ((blue5 >> 2) & ~(0x1Fu << 3)) | (blue5 << 3);
    const u32 alpha = ((packed >> 15) & 0x1u) != 0u ? 0xFFu : 0u;
    const u32 low = (red & ~0xFF00u) | ((green & 0xFFu) << 8);
    const u32 high = (blue & ~0xFF00u) | (alpha << 8);
    return (low & 0xFFFFu) | (high << 16);
}

// Packs the top bits of four channels (negative as 0) into one colour word.
GT_FUNCTION(0x08B57EDCu, pack_fixed_colour_channels, Word, (Game &, u32 red, u32 green, u32 blue, u32 alpha)) {
    auto channel = [](u32 value) { return static_cast<s32>(value) > 0 ? value >> 23 : 0u; };
    const u32 low = (channel(red) & 0xFFFF00FFu) | ((channel(green) & 0xFFu) << 8);
    const u32 high = (channel(blue) & 0xFFFF00FFu) | ((channel(alpha) & 0xFFu) << 8);
    return (high << 16) | low;
}

// Calls 0x08B51F38 with s0 = the sign-extended low byte of a1; v0 = 1 unless the returned record is null, or its byte at +0xC
// is set and its sign-extended byte at +4 differs from s0.
GT_FUNCTION(0x08B57F14u, func_08B57F14, Word, (Game &game, Ptr<Object_08B57598_2> self)) {
    return pack_fixed_colour_channels(game, self->red, self->green, self->blue, self->alpha);
}

// A whole number for a light: as the one that takes a float.
GT_FUNCTION(0x08B57BF4u, PspLists_set_light_integer, Void, (Game &game, u32 light, u32 which, s32 value)) {
    PspLists_set_light_number(game, light, which, static_cast<float>(value));
}

// PspLists_set_light with whole numbers.
GT_FUNCTION(0x08B57C00u, PspLists_set_light_integers, Void, (Game &game, u32 light, u32 what, Ptr<s32> values)) {
    const u32 s = light - 0x65u;
    GT_FRAME(0x10u);
    const auto load = [&](u32 count) {
        for (u32 row = 0u; row < count; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, values + 4u * row);
        vfpu::int_to_float(game.ctx, 0u, 0u, 0u, count);
    };
    switch (what) {
    case 0u: case 1u: case 4u: {
        const u32 command = what == 0u ? 0x8Fu : (what == 1u ? 0x90u : 0x91u);
        const u32 result = func_08B57F14(game, pointer_cast<Object_08B57598_2>(values));
        frame.close();
        return write_indexed_command(game, &render_state, command, s, result);
    }
    case 5u:
        load(3u);
        frame.close();
        return set_light_direction(game, &render_state, s);
    case 13u:
        load(4u);
        frame.close();
        return set_light_position(game, &render_state, s);
    case 6u: case 7u: case 8u: case 9u: case 10u: {
        const float number = static_cast<float>(signed_of(*values));
        frame.close();
        return PspLists_set_light_number(game, s, what, number);
    }
    default:
        return;
    }
}

} // namespace gt::game
