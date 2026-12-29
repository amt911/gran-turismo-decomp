// Textures: the block of commands that describes one, and sending it.
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08C95.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"
#include "gt/types/08AF.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;

// Sets entry buffer of the 8-byte entries at a0+0x48 (word value, halfword t0) and the object's byte +0x24 (format).
GT_FUNCTION(0x08B52308u, func_08B52308, Void, (Game &game, Ptr<Object_08B52308> object, u32 buffer, u32 value, u32 format, u32 count)) {
    object->f48[buffer].f4 = count;
    object->f48[buffer].f0 = value;
    object->f24 = format;
}

// Value for a kind below 11, chosen by the case address in the jump table at 0x08C955B8: 8, 16, 32 or 4; otherwise 0.
GT_FUNCTION(0x08B52320u, func_08B52320, Word, (Game &game, u32 kind)) {
    u32 value = 0u;
    if (kind < 11u) {
        switch (methods_08C955B8[kind]) {
        case 0x08B52344u: value = 8u; break;
        case 0x08B52354u: value = 16u; break;
        case 0x08B5235Cu: value = 32u; break;
        case 0x08B52364u: value = 4u; break;
        default: break;
        }
    }
    return value;
}

// Calls 0x08B52308 with the number of items of size 0x08B52320(a2) that fit in t3 bytes (t3 * 8 bits), then tail-calls
// 0x08B54730(a0, a3, t0, t1).
GT_FUNCTION(0x08B5236Cu, func_08B5236C, Void,
            (Game &game, Ptr<Object_08B52308> object, u32 second, u32 format, u32 buffer, u32 third, u32 fourth, u32, u32 byte_count)) {
    const u32 bits = byte_count * 8u;
    {
        GT_FRAME(0x20u);
        const u32 item_bits = func_08B52320(game, format);
        const u32 count = item_bits == 0u ? 0xFFFFFFFFu : bits / item_bits;
        func_08B52308(game, object, buffer, second, format, count);
    }
    func_08B54730(game, object, buffer, third, fourth);
}

// Writes into the display list at *self the address `value` (when not zero; also kept at self+0x44), then one command pair
// per buffer of self (1 to 8) pointing at consecutive parts of `cursor`, each sized from the format kind at self+0x24.
GT_FUNCTION(0x08B5240Cu, PspLists_place_texture, Void, (Game &game, Ptr<Object_08AF6D2C_1> texture, u32 pixels, u32 palette)) {
    GT_FRAME(0x20u);
    u32 list = texture->f0;
    if (list == 0u) return;
    put(game, texture + 0x44u, palette);
    if (palette != 0u) {
        const u32 first = word(game, list);
        const u32 second = word(game, list + 4u);
        put(game, list, (first & 0xFF000000u) | (palette & 0x00FFFFFFu));
        put(game, list + 4u, (second & 0xFF000000u) | ((palette & 0xFF000000u) >> 8));
        list += 8u;
    }
    const u32 kind = texture->f18.fC & 0xFu;
    const u32 factor = func_08B52320(game, kind);
    const u32 entries = (texture->f18.fA & 7u) + 1u;
    const s32 minimum_scale = kind - 8u < 3u ? 4 : 1;
    u32 group = texture + 0x40u;
    s32 advance = 0;
    for (u32 index = 0u; index < entries; ++index) {
        put(game, group + 8u, pixels);
        const u32 first = word(game, list);
        const u32 second = word(game, list + 4u);
        put(game, list, (first & 0xFF000000u) | (pixels & 0x00FFFFFFu));
        put(game, list + 4u, (second & ~0x00FF0000u) | ((pixels & 0xFF000000u) >> 8));
        list += 0xCu;
        const u32 width = u16_at(game, group + 0xCu);
        const u32 shift = u8_at(game, group + 0xFu);
        group += 8u;
        s32 scale = signed_of(1u << (shift & 31u));
        if (scale < minimum_scale) scale = minimum_scale;
        advance = signed_of(factor * width * static_cast<u32>(scale)) / 8;
        pixels += static_cast<u32>(advance);
    }
}

// func_08876B7C with other constants:
GT_FUNCTION(0x08B52550u, func_08B52550, Void, (Game &game, Ptr<Object_08AF6D2C_1> texture, u32 pixels)) {
    PspLists_place_texture(game, texture, pixels, 0u);
}

GT_FUNCTION(0x08B52558u, func_08B52558, Void, (Game &)) {
}

// self (a0), a1, a2: clears *self and tail-calls 0x08B5596C(a1, a2, self + 0x18).
GT_FUNCTION(0x08B52560u, PspLists_set_texture_option_of, Void, (Game &game, Ptr<Object_08AF6D2C_1> texture, u32 option, u32 value)) {
    texture->f0 = 0u;
    func_08B5596C(game, option, value, address_of(texture->f18));
}

// Colour-lookup upload for the block in a0: saves its 11 parameter words (block+0x18) and appends to the display list either
// a two-word reference (block[0] set) or the base commands, one triple per row (block+0x40) and, for types 4-7, two more.
GT_FUNCTION(0x08B52578u, PspLists_use_texture, Word, (Game &game, Ptr<Object_08AF6CE0> texture)) {
    constexpr u32 kState = &render_state;
    const Ptr<Object_08B52578_params> params = address_of(texture->f18);
    for (u32 i = 0u; i < 11u; ++i) render_state->texture_commands[i] = params->f0[i];
    const u32 reference = texture->f0;
    if (reference != 0u) {
        const Ptr<render::List> list = render_state->list;
        list->word[0] = render::base_of(reference);
        list->word[1] = render::command(Command::Call, texture->f0);
        render_state->texture_changed = 0x800u;
        render_state->list = list + 8u;
    } else {
        const u32 base = texture->f8;
        const Ptr<render::List> list = render_state->list;
        list->word[0] = render::command(Command::TextureScaleU, base >> 8);
        list->word[1] = render::command(Command::TextureScaleV, texture->fC >> 8);
        list->word[2] = render::command(Command::TextureOffsetU, texture->f10 >> 8);
        list->word[3] = render::command(Command::TextureOffsetV, texture->f14 >> 8);
        u32 out = list + 0x10u;
        u32 row = texture + 0x40u;
        u32 size = 0u;
        s32 rows_done = 0;
        do {
            put(game, out, render::command(Command::Texture0 + size, word(game, row + 8u)));
            ++rows_done;
            const u32 format = u8_at(game, row + 0xBu);
            const u32 width = u16_at(game, row + 0xCu);
            put(game, out + 4u, render::command(Command::TextureWidth0 + size, format << 16 | (width & 0x7FFu)));
            const u32 high = u8_at(game, row + 0xFu);
            const u32 low = u8_at(game, row + 0xEu);
            put(game, out + 8u, render::command(Command::TextureSize0 + size, high << 8 | low));
            ++size;
            row += 8u;
            out += 0xCu;
        } while (signed_of(params->fA) >= rows_done);
        if (((params->fC - 4u) & 0xFFu) < 4u) {
            put(game, out, render::command(Command::Palette, texture->f40.f4));
            put(game, out + 4u, render::command(Command::PaletteTop, u8_at(game, texture + 0x47u) << 16));
            out += 8u;
        }
        render_state->texture_changed = 0xFFFu;
        render_state->list = out;
    }
    const u32 flags = render_state->pending;
    render_state->texture_given = 0xFFFu;
    render_state->pending = flags | Pending::Texture;
    return kState;
}

// Replaces the top byte of the seven words at self+0..0x18 with fixed GE command numbers. Returns the new word at +0x18.
GT_FUNCTION(0x08B52730u, PspLists_make_material_list, Void, (Game &game, Ptr<Object_08B52730> material)) {
    const u32 field_18 = material->f18;
    const u32 field_00 = material->f0;
    const u32 field_04 = material->f4;
    const u32 field_08 = material->f8;
    const u32 field_0c = material->fC;
    const u32 field_10 = material->f10;
    const u32 field_14 = material->f14;
    const u32 last_command = render::command(Command::Return, field_18);
    material->f18 = last_command;
    material->f0 = render::command(Command::MaterialEmitted, field_00);
    material->f4 = render::command(Command::MaterialAmbient, field_04);
    material->f8 = render::command(Command::MaterialAlpha, field_08);
    material->fC = render::command(Command::MaterialDiffuse, field_0c);
    material->f10 = render::command(Command::MaterialSpecular, field_10);
    material->f14 = render::command(Command::MaterialShine, field_14);
}

// Gets a block of a1 bytes from 0x08B59AC8 and, when there is one and a2 is not null, copies a2 into it. Returns the block.
GT_FUNCTION(0x08B527B4u, PspLists_copy_to_video_memory, Word, (Game &game, u32 unused, u32 bytes, Ptr<u8> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0880D054_2> block = PspLists_take_video_memory(game, bytes);
    if (block != 0u && source != 0u) gt_libc_memcpy(game, block, source, bytes);
    return block;
}

} // namespace gt::game
