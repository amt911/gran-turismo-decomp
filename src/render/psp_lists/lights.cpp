// Colours, material, lights and fog.
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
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

inline u32 read_scalar_bits(auto &context, u32 index) { return context.vfpu_scalar_bits(index); }

void append(u32 first) {
    const Ptr<render::List> list = render_state->list;
    list->word[0] = first;
    render_state->list = list + 4u;
}

void append(u32 first, u32 second) {
    const Ptr<render::List> list = render_state->list;
    list->word[0] = first;
    list->word[1] = second;
    render_state->list = list + 8u;
}

u32 append(std::initializer_list<u32> words) {
    const Ptr<render::List> list = render_state->list;
    u32 count = 0u;
    for (const u32 value : words) list->word[count++] = value;
    render_state->list = list + 4u * count;
    return list + 4u * count;
}

u32 pack_floats(Game &game, u32 floats) {
    const u32 result = func_08B57E68(game, floats);
    return result;
}

} // namespace

// PspLists_leave_switches(mask) / func_08B57138(mask): clears the bits of `mask` in the word +0x48 / +0x278 of the state.
GT_FUNCTION(0x08B5711Cu, PspLists_leave_switches, Void, (Game &game, u32 switches)) {
    render_state->switches_ours = render_state->switches_ours & ~switches;
}

// Clears in the graphics state word at 0x08D6D078 every bit set in a0; returns the state base 0x08D6CE00 in v0.
GT_FUNCTION(0x08B57138u, func_08B57138, Word, (Game &game, u32 mask)) {
    render_state->texture_given = render_state->texture_given & ~mask;
    return &render_state;
}

// func_08B57154(i): byte 1 at 0x08D6CE0C + i * 40 - 3601; bit 10 of the flags.
GT_FUNCTION(0x08B57154u, func_08B57154, Void, (Game &game, u32 light_number)) {
    render_state->lights[light_number - 101u].changed = 1u;
    render_state->pending |= Pending::Lights;
}

// The light is off (light_number: 101 is the first).
GT_FUNCTION(0x08B5718Cu, func_08B5718C, Word, (Game &game, u32 light_number)) {
    render_state->lights[light_number - 101u].on = 0u;
    return address_of(render_state->lock[12u]);  // what the sum of the address leaves in v0; nobody reads it
}

// func_08B571AC(mask): sets the bits of `mask` in the word +0x44 and bit 0 of the flags.
GT_FUNCTION(0x08B571ACu, func_08B571AC, Void, (Game &game, u32 enabled)) {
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
    Ptr<render::List> list = render_state->list;
    const auto nibble = [&](Ptr<u32> at) {
        s32 v = static_cast<s32>(*at);
        if (v < -8) v = -8;
        if (v > 7) v = 7;
        return static_cast<u32>(v) & 0xFu;
    };
    for (u32 row = 0u; row != 4u; ++row) {
        const u32 packed = render::command(Command::Dither0 + row, (nibble(address_of(rows->fC)) << 12) | (nibble(address_of(rows->f8)) << 8) |
                                                                       (nibble(address_of(rows->f4)) << 4) | nibble(address_of(rows->f0)));
        list->word[row] = packed;
        ++rows;
    }
    render_state->list = list + 0x10u;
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
    const Ptr<render::List> list = render_state->list;
    list->word[0] = render::command(Command::MaterialShine, bits >> 8);
    render_state->list = list + 4u;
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
    const Ptr<render::List> list = render_state->list;
    u32 command = 0u;
    switch (which) {
    case 0u:
    case 3u:
    case 4u:
        command = render::command(which == 0u ? Command::MaterialAmbient : which == 3u ? Command::MaterialEmitted : Command::MaterialSpecular, colour);
        list->word[0] = command;
        render_state->list = list + 4u;
        break;
    case 1u:
        command = render::command(Command::MaterialDiffuse, colour);
        list->word[0] = command;
        list->word[1] = render::command(Command::MaterialAlpha, colour >> 24);
        render_state->list = list + 8u;
        break;
    default:
        command = render::command(Command::MaterialAmbient, colour);
        list->word[0] = command;
        list->word[1] = render::command(Command::MaterialDiffuse, colour);
        list->word[2] = render::command(Command::MaterialAlpha, colour >> 24);
        render_state->list = list + 12u;
        break;
    }
}

GT_FUNCTION(0x08B57420u, func_08B57420, Word, (Game &game, u32 mode, u32 selector, Ptr<Object_08B57420_2> floats)) {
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
        return append({render::command(Command::MaterialAmbient, packed)});
    }
    case 1u: {
        const u32 packed = pack_floats(game, floats);
        return append({render::command(Command::MaterialDiffuse, packed), render::command(Command::MaterialAlpha, packed >> 24)});
    }
    case 2u: {
        const u32 packed = pack_floats(game, floats);
        return append({render::command(Command::MaterialAmbient, packed), render::command(Command::MaterialDiffuse, packed), render::command(Command::MaterialAlpha, packed >> 24)});
    }
    case 3u: {
        const u32 packed = pack_floats(game, floats);
        return append({render::command(Command::MaterialEmitted, packed)});
    }
    case 4u: {
        const u32 packed = pack_floats(game, floats);
        return append({render::command(Command::MaterialSpecular, packed)});
    }
    case 11u: {
        const u32 raw = floats->f0;
        const u32 command = render::command(Command::MaterialShine, raw >> 8);
        (void)append({command});
        return command;
    }
    default:
        return kJumpTable + selector * 4u;
    }
}

// (mode, format, value pointer): appends the GE commands for one value to the display list and returns the new list pointer
// (the float command returns the command word). Mode 2 returns 2, format >= 12 returns 0.
GT_FUNCTION(0x08B57598u, func_08B57598, Word, (Game &game, u32 mode, u32 format, Ptr<Object_08B57598_2> source)) {
    GT_FRAME(0x10u);
    if (mode == 2u) {
        return 2u;
    }
    if (format >= 12u) {
        return 0u;
    }
    auto append = [&](std::initializer_list<u32> words) -> u32 {
        const Ptr<render::List> list = render_state->list;
        u32 count = 0u;
        for (const u32 value : words) list->word[count++] = value;
        render_state->list = list + 4u * count;
        return list + 4u * count;
    };
    const Ptr<u32> entry = methods_08C956F8 + format * 4u;
    // The jump table of the switch: the cases are the addresses of the original code blocks.
    switch (*entry) {
    case 0x08B575D0u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialEmitted, value)});
    }
    case 0x08B575FCu: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialAmbient, value)});
    }
    case 0x08B57628u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialDiffuse, value), render::command(Command::MaterialAlpha, value >> 24)});
    }
    case 0x08B57664u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialSpecular, value)});
    }
    case 0x08B57690u: {
        const u32 value = func_08B57F14(game, source);
        return append({render::command(Command::MaterialAmbient, value), render::command(Command::MaterialDiffuse, value),
                          render::command(Command::MaterialAlpha, value >> 24)});
    }
    case 0x08B576D8u: {
        const float converted = static_cast<float>(signed_of(source->f0));
        const u32 command = render::command(Command::MaterialShine, converted);
        append({command});
        return command;
    }
    default:
        return entry;
    }
}

// 0x08B57714: appends the two-word command built from a1 to the display list at a0 + 0x5C and stores a1 at
// a0 + 0x244; v0 = the first command word (0x5C prefix).
GT_FUNCTION(0x08B57714u, func_08B57714, Word, (Game &game, Ptr<render::State> self, u32 value)) {
    const Ptr<render::List> pointer = self->list;
    const u32 first = render::command(Command::AmbientColour, value);
    const u32 second = render::command(Command::AmbientAlpha, value >> 24);
    self->ambient_colour = value;
    pointer->word[0] = first;
    pointer->word[1] = second;
    self->list = pointer + 8u;
    return first;
}

// PspLists_set_ambient(): func_08B57714(state) (tail call).
GT_FUNCTION(0x08B57744u, PspLists_set_ambient, Void, (Game &game, u32 which, u32 colour)) {
    func_08B57714(game, &render_state, colour);
}

// PspLists_set_separate_specular(kind, bit): appends 0x5E000000 | bit & 1 only when kind is 3 (v0 = 3 otherwise, else the old list pointer).
GT_FUNCTION(0x08B57750u, PspLists_set_separate_specular, Void, (Game &game, u32 which, u32 on)) {
    if (which != 3u) return;
    append(render::command(Command::SeparateSpecular, on & 1u));
}

// PspLists_set_ambient_from(a0, a1): func_08B57714(state, func_08B57E68(a1)) (a tail call).
GT_FUNCTION(0x08B57780u, PspLists_set_ambient_from, Void, (Game &game, u32 which, u32 colour)) {
    GT_FRAME(0x10u);
    const u32 value = func_08B57E68(game, colour);
    func_08B57714(game, &render_state, value);
}

// 0x08B577A8: components's four words are packed by func_08B57F14, then written into the graphics library's state block (+0x5C / +0x244).
GT_FUNCTION(0x08B577A8u, func_08B577A8, Word, (Game &game, u32, Ptr<Object_08B57598_2> components)) {
    u32 packed;
    {
        GT_FRAME(0x10u);
        packed = func_08B57F14(game, components);
    }
    return func_08B57714(game, &render_state, packed);
}

// Appends one word command to the display list at a0 + 0x5C: top byte (a1 + 3 * a2) << 24 with the low 24 bits of a3; v0 is the word.
GT_FUNCTION(0x08B577D0u, func_08B577D0, Void, (Game &game, Ptr<render::State> state, u32 a, u32 b, u32 c)) {
    const u32 command = render::command(Command(a + b * 3u), c);
    const Ptr<render::List> cursor = state->list;
    cursor->word[0] = command;
    state->list = cursor + 4u;
}

// Appends one float command to the display list at state + 0x5C: top byte (a + b) << 24 with bits 8..31 of f12;
// v0 is the command with its top byte cleared (the shifted float bits before `ins`).
GT_FUNCTION(0x08B577F8u, func_08B577F8, Void, (Game &game, Ptr<render::State> state, u32 a, u32 b, float value)) {
    const u32 float_bits = bits_of(value);
    const u32 shifted = float_bits >> 8;
    const u32 command = render::command(Command(a + b), shifted);
    const Ptr<render::List> cursor = state->list;
    cursor->word[0] = command;
    state->list = cursor + 4u;
}

// PspLists_set_light_colour(a, kind, c): kind 1 -> code 144, 0 -> 143, 4 -> 145 (another kind returns 4); then func_08B577D0(kGuState, code, a - 101, c)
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
    func_08B577D0(game, &render_state, code, light - 101u, colour);
}

// Stores the vector C000 in record `index` (40 bytes, from +0x190) at +0xC, its transform by the matrix at object->0xFE0 at +0x18,
// and flags whether its fourth lane is not zero.
GT_FUNCTION(0x08B57860u, func_08B57860, Void, (Game &game, Ptr<render::State> object, u32 index)) {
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
GT_FUNCTION(0x08B578E8u, func_08B578E8, Void, (Game &game, Ptr<render::State> self, u32 index)) {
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
GT_FUNCTION(0x08B57938u, func_08B57938, Void, (Game &game, Ptr<render::State> self, u32 base_command, u32 index, float value)) {
    const u32 code = index * 3u + base_command;
    const u32 bits = std::bit_cast<u32>(value);
    const Ptr<render::List> list = self->list;
    const u32 argument_value = bits >> 8;
    const u32 command = render::command(Command(code), argument_value);
    list->word[0] = command;
    self->list = list + 4u;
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
            if (value == g_08CB61C4) {
                *enabled = 0u;
            } else {
                *enabled = 1u;
                // light still holds this case's own address, taken from the jump table.
                const float scaled = func_08B58178(game, value);
                func_08B577F8(game, state, 0x8Bu, index, scaled);
            }
            const u32 dirty = state->pending | Pending::Lights;
            state->pending = dirty;
            return;
        }
    }
      // the jump-table entry's address
    if (command == 0u) {
        func_08B577F8(game, state, 0x87u, index, value);
    } else if (command == 2u) {
        func_08B57938(game, state, 0x7Bu, index, value);
    } else if (command == 3u) {
        func_08B57938(game, state, 0x7Cu, index, value);
    } else {
        func_08B57938(game, state, 0x7Du, index, value);
    }
}

// PspLists_set_light(id, kind, value): dispatches on kind (jump table at 0x08C9573C, read from the ELF) with s = id - 0x65:
// kinds 0 / 1 / 4 tail-call func_08B577D0(state, 0x8F / 0x90 / 0x91, s, func_08B57E68(value)); 5 loads value's three
// floats into VFPU C000 and tail-calls func_08B578E8(state, s); 6-10 tail-call PspLists_set_light_number(s, kind, f12 = *value); 13 loads
// four floats and tail-calls func_08B57860(state, s); 2, 3, 11, 12 and kinds past 13 return.
GT_FUNCTION(0x08B57AB8u, PspLists_set_light, Void, (Game &game, u32 light, u32 what, Ptr<float> values)) {
    const u32 s = light - 0x65u;
    GT_FRAME(0x10u);
    if (what >= 14u) return;
    switch (what) {
    case 0u: case 1u: case 4u: {
        const u32 command = what == 0u ? 0x8Fu : (what == 1u ? 0x90u : 0x91u);
        const u32 result = func_08B57E68(game, values);
        frame.close();
        return func_08B577D0(game, &render_state, command, s, result);
    }
    case 5u:
        for (u32 row = 0u; row < 3u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, values + 4u * row);
        frame.close();
        return func_08B578E8(game, &render_state, s);
    case 13u:
        for (u32 row = 0u; row < 4u; ++row) vfpu::load_scalar(game.rt, game.ctx, row * 0x20u, values + 4u * row);
        frame.close();
        return func_08B57860(game, &render_state, s);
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
GT_FUNCTION(0x08B57D40u, func_08B57D40, Void, (Game &game, u32 value)) {
    const Ptr<render::State> base = &render_state;
    const Ptr<render::List> write = base->list;
    const u32 command = render::command(Command::FogColour, value);
    const Ptr<render::List> next = write + 4u;
    write->word[0] = command;
    base->fog_colour = value;
    base->list = next;
}

// PspLists_set_fog_colour(a0..): f15 = the float at 0x08CB61C8 for func_08B57E40, whose result is passed to func_08B57D40 as its only argument (a tail call).
GT_FUNCTION(0x08B57D6Cu, PspLists_set_fog_colour, Void, (Game &game, float red, float green, float blue)) {
    GT_FRAME(0x10u);
    const float next_f3 = g_08CB61C8;
    const u32 result = func_08B57E40(game, red, green, blue, next_f3);
    func_08B57D40(game, result);
}

// PspLists_set_fog_range(near, far): records both (+0x194, +0x198) and appends 0xCD000000 | bits(far) >> 8 and 0xCE000000 | bits(K / (far - near)) >> 8, K the float at 0x08CB61CC.
GT_FUNCTION(0x08B57D90u, PspLists_set_fog_range, Word, (Game &game, float nearest, float farthest)) {
    const float quotient = g_08CB61CC / (farthest - nearest);
    const Ptr<render::List> list = render_state->list;
    list->word[0] = render::command(Command::FogEnd, farthest);
    list->word[1] = render::command(Command::FogScale, quotient);
    render_state->fog_far = farthest;
    render_state->list = list + 8u;
    render_state->fog_near = nearest;
    return std::bit_cast<u32>(quotient);  // the last value the original moves through v0
}

// Stores a0 at 0x08D6D0C4 and returns the base address 0x08D70000 in v0.
GT_FUNCTION(0x08B57DE8u, PspLists_set_colour, Word, (Game &game, u32 colour)) {
    render_state->colour = colour;
    return 0x08D70000u;
}

// The vector is already in the VFPU (C000); rounds to the nearest and returns the packed scalar bits.
GT_FUNCTION(0x08B57DF4u, func_08B57DF4, Word, (Game &game)) {
    ::gt::vfpu::load_half(game.ctx, 1u, 0x5BF8u);
    ::gt::vfpu::unary(game.ctx, 4u, 0u, 0u, 4u);
    ::gt::vfpu::scale(game.ctx, 0u, 0u, 1u, 4u);
    ::gt::vfpu::float_to_int(game.ctx, 16u, 0u, 0u, 23u, 4u);
    ::gt::vfpu::pack_ints(game.ctx, 0u, 0u, 0u, 4u);
    return read_scalar_bits(game.ctx, 0u);
}

// Five floats (f12..f16): f16 scales the colour (f12, f13, f14, f15) in the VFPU, then 0x08B57DF4 packs it.
GT_FUNCTION(0x08B57E10u, func_08B57E10, Word, (Game &game, float value, float green, float blue, float alpha, float f4)) {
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
    return func_08B57DF4(game);
}

// Moves the four floats into VFPU S000..S003 and goes on in 0x08B57DF4.
GT_FUNCTION(0x08B57E40u, func_08B57E40, Word, (Game &game, float x, float y, float z, float w)) {
    vfpu::move_to(game.ctx, bits_of(x), 0x00u);
    vfpu::move_to(game.ctx, bits_of(y), 0x20u);
    vfpu::move_to(game.ctx, bits_of(z), 0x40u);
    vfpu::move_to(game.ctx, bits_of(w), 0x60u);
    return func_08B57DF4(game);
}

// 0x08B57E68 (a0 = four floats): loads them into VFPU S000..S003 (C000) and tail calls func_08B57DF4.
GT_FUNCTION(0x08B57E68u, func_08B57E68, Word, (Game &game, u32 floats)) {
    vfpu::load_scalar(game.rt, game.ctx, (0u * 0x20u), floats);
    vfpu::load_scalar(game.rt, game.ctx, (1u * 0x20u), floats + 4u);
    vfpu::load_scalar(game.rt, game.ctx, (2u * 0x20u), floats + 8u);
    vfpu::load_scalar(game.rt, game.ctx, (3u * 0x20u), floats + 0xCu);
    return func_08B57DF4(game);
}

// Packs an 8888 colour into 5551.
GT_FUNCTION(0x08B57E7Cu, func_08B57E7C, DoubleWord, (Game &, u32 colour)) {
    const u32 red = (colour >> 3) & 0x1Fu;
    const u32 green = (colour >> 11) & 0x1Fu;
    const u32 blue = (colour >> 19) & 0x1Fu;
    const u32 alpha = (colour >> 31) & 1u;
    const u32 high = blue | (alpha << 5);
    return pair(red | (green << 5) | (high << 10), high);
}

// RGBA5551 to RGBA8888.
GT_FUNCTION(0x08B57E9Cu, func_08B57E9C, Word, (Game &, u32 packed)) {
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
GT_FUNCTION(0x08B57EDCu, func_08B57EDC, Word, (Game &, u32 red, u32 green, u32 blue, u32 alpha)) {
    auto channel = [](u32 value) { return static_cast<s32>(value) > 0 ? value >> 23 : 0u; };
    const u32 low = (channel(red) & 0xFFFF00FFu) | ((channel(green) & 0xFFu) << 8);
    const u32 high = (channel(blue) & 0xFFFF00FFu) | ((channel(alpha) & 0xFFu) << 8);
    return (high << 16) | low;
}

// Calls 0x08B51F38 with s0 = the sign-extended low byte of a1; v0 = 1 unless the returned record is null, or its byte at +0xC
// is set and its sign-extended byte at +4 differs from s0.
GT_FUNCTION(0x08B57F14u, func_08B57F14, Word, (Game &game, Ptr<Object_08B57598_2> self)) {
    return func_08B57EDC(game, self->f0, self->f4, self->f8, self->fC);
}

} // namespace gt::game
