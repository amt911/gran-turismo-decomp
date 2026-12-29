// Textures: the block of commands that describes one, and sending it. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: writes the two addresses into the list that the texture has, one pair for each size
inline void place_texture(Game &game, Ptr<game::Object_08AF6D2C_1> texture, u32 pixels, u32 palette) {
    game::PspLists_place_texture(game, texture, pixels, palette);
}

// read: the options of set_texture_option (08B5596C), in the block of a texture and not in the state
inline void set_texture_option_of(Game &game, Ptr<game::Object_08AF6D2C_1> texture, u32 option, u32 value) {
    game::PspLists_set_texture_option_of(game, texture, option, value);
}

// writes Base Call TextureMapping+11
inline u32 use_texture(Game &game, Ptr<game::Object_08AF6CE0> texture) { return game::PspLists_use_texture(game, texture); }

// read: puts the numbers of MaterialEmitted, Ambient, Alpha, Diffuse, Specular and Shine before six values, and Return
inline void make_material_list(Game &game, Ptr<game::Object_08B52730> material) { game::PspLists_make_material_list(game, material); }

// read: takes a block of the video memory and copies the source into it
inline u32 copy_to_video_memory(Game &game, u32 unused, u32 bytes, Ptr<u8> source) { return game::PspLists_copy_to_video_memory(game, unused, bytes, source); }

}  // namespace gt::render
