// Meshes: lists that come made from the disc, with the addresses that have to be put into them before they are drawn. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: the memory for the copies of the meshes that change
inline void start_mesh_copies(Game &game, u32 start, u32 bytes, u32 unused) { game::PspLists_start_mesh_copies(game, start, bytes, unused); }

// read: gives back the copies that nobody used in the last two turns, and counts a turn
inline u32 age_mesh_copies(Game &game, u32 unused) { return game::PspLists_age_mesh_copies(game, unused); }

// read: the colour of the scene that a mesh with the bit 0x10 is drawn with
inline u32 set_mesh_ambient(Game &game, float red, float green, float blue, float alpha) {
    return game::PspLists_set_mesh_ambient(game, red, green, blue, alpha);
}

// read: the one that a mesh with the bit 4 is drawn with, the alpha made smaller by a constant
inline void set_mesh_ambient_low(Game &game, float red, float green, float blue, float alpha) {
    game::PspLists_set_mesh_ambient_low(game, red, green, blue, alpha);
}

// read: makes the two lists, three lights on and three off, that the materials of a mesh call
inline void set_mesh_lights(Game &game, u32 on, u32 first, u32 second, u32 third) { game::PspLists_set_mesh_lights(game, on, first, second, third); }

// read: what the file has as distances becomes addresses
inline void relocate_textures(Game &game, u32 distance, Ptr<game::Object_08B531B4> textures) { game::PspLists_relocate_textures(game, distance, textures); }

// read: the same with a mesh, and with the addresses in its list
inline void relocate_mesh(Game &game, u32 distance, Ptr<game::Object_08B53258> mesh, u32 other_distance, u32 from, u32 to) {
    game::PspLists_relocate_mesh(game, distance, mesh, other_distance, from, to);
}

// read: writes in the list of the mesh the addresses of the lists of its textures and materials
inline void link_mesh(Game &game, Ptr<game::Object_08B53258> mesh, Ptr<game::Object_08B531B4> textures, Ptr<game::Object_08B52730> materials,
        u32 material_bytes, Ptr<game::Object_08AF6D2C_1> animated, u32 texture_bytes) {
    game::PspLists_link_mesh(game, mesh, textures, materials, material_bytes, animated, texture_bytes);
}

// read: sends what is pending, then the list of the mesh
inline u32 draw_mesh(Game &game, u32 unused_1, Ptr<game::Object_08B53258> mesh, u32 unused_2, u32 unused_3, float unused_4) {
    return game::PspLists_draw_mesh(game, unused_1, mesh, unused_2, unused_3, unused_4);
}

// writes Morph0 Morph1
inline void set_morph(Game &game, float amount) { game::PspLists_set_morph(game, amount); }

}  // namespace gt::render
