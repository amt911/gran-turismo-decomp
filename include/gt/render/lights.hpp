// Colours, material, lights and fog. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: takes them out of `switches_ours`, so the library does not send them
inline void leave_switches(Game &game, u32 switches) { game::PspLists_leave_switches(game, switches); }

// writes TextureMapping
inline void resend_texture(Game &game, u32 options) { game::PspLists_resend_texture(game, options); }

// writes Dither0 Dither0+1 Dither0+2 Dither0+3
inline void set_dither(Game &game, Ptr<game::Object_08B571F4> rows) { game::PspLists_set_dither(game, rows); }

// writes MaterialFromVertex
inline void set_material_from_vertex(Game &game, u32 side, u32 which) { game::PspLists_set_material_from_vertex(game, side, which); }

// writes MaterialShine
inline u32 set_material_shine(Game &game, u32 side, float shine) { return game::PspLists_set_material_shine(game, side, shine); }

// writes MaterialAmbient MaterialDiffuse MaterialAlpha
inline void set_material_colour(Game &game, u32 side, u32 which, u32 colour) { game::PspLists_set_material_colour(game, side, which, colour); }

// writes AmbientColour AmbientAlpha
inline void set_ambient(Game &game, u32 which, u32 colour) { game::PspLists_set_ambient(game, which, colour); }

// writes SeparateSpecular
inline void set_separate_specular(Game &game, u32 which, u32 on) { game::PspLists_set_separate_specular(game, which, on); }

// writes AmbientColour=0 AmbientAlpha=0
inline void set_ambient_from(Game &game, u32 which, u32 colour) { game::PspLists_set_ambient_from(game, which, colour); }

// writes 0x8F
inline void set_light_colour(Game &game, u32 light, u32 which, u32 colour) { game::PspLists_set_light_colour(game, light, which, colour); }

// writes 0x7B
inline void set_light_number(Game &game, u32 light, u32 which, float value) { game::PspLists_set_light_number(game, light, which, value); }

// writes 0x90
inline void set_light(Game &game, u32 light, u32 what, Ptr<float> values) { game::PspLists_set_light(game, light, what, values); }

// writes FogColour
inline void set_fog_colour(Game &game, float red, float green, float blue) { game::PspLists_set_fog_colour(game, red, green, blue); }

// writes FogEnd FogScale
inline u32 set_fog_range(Game &game, float nearest, float farthest) { return game::PspLists_set_fog_range(game, nearest, farthest); }

// read: the colour of the vertices of draw_points, draw_line and fill_rectangle
inline u32 set_colour(Game &game, u32 colour) { return game::PspLists_set_colour(game, colour); }

}  // namespace gt::render
