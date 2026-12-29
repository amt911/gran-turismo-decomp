// What decides whether a point is drawn and how it is mixed: scissor, alpha, stencil, depth, blending. And clearing the picture. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// numbers: the sine and the cosine of an angle in degrees
inline void sin_cos(Game &game, u32 sine, u32 cosine, float angle) { game::PspLists_sin_cos(game, sine, cosine, angle); }

// read: the depth that `clear` leaves, from 0 to 1
inline void set_clear_depth(Game &game, float depth) { game::PspLists_set_clear_depth(game, depth); }

// read: the colour that `clear` leaves
inline void set_clear_colour(Game &game, float red, float green, float blue, float alpha) { game::PspLists_set_clear_colour(game, red, green, blue, alpha); }

// writes Clear Base Vertices VertexFormat Draw Clear
inline u32 clear(Game &game, u32 what) { return game::PspLists_clear(game, what); }

// writes StencilAction
inline void set_stencil_action(Game &game, u32 fails, u32 depth_fails, u32 passes) { game::PspLists_set_stencil_action(game, fails, depth_fails, passes); }

// writes StencilTest
inline void set_stencil_test(Game &game, u32 comparison, u32 value, u32 mask) { game::PspLists_set_stencil_test(game, comparison, value, mask); }

// writes Blend
inline void set_blend_factors(Game &game, u32 source, u32 target) { game::PspLists_set_blend_factors(game, source, target); }

// writes Blend
inline void set_blend_operation(Game &game, u32 operation) { game::PspLists_set_blend_operation(game, operation); }

// writes Blend
inline void set_blend(Game &game, u32 operation, u32 source, u32 target) { game::PspLists_set_blend(game, operation, source, target); }

// writes Blend BlendColourA BlendColourB
inline void set_blend_preset(Game &game, u32 which, float amount) { game::PspLists_set_blend_preset(game, which, amount); }

// writes AlphaTest
inline void set_alpha_test(Game &game, u32 comparison, u32 value, u32 mask) { game::PspLists_set_alpha_test(game, comparison, value, mask); }

// writes AlphaTest
inline void set_alpha_test_scaled(Game &game, u32 comparison, float value) { game::PspLists_set_alpha_test_scaled(game, comparison, value); }

// writes DepthTest
inline void set_depth_test(Game &game, u32 comparison) { game::PspLists_set_depth_test(game, comparison); }

// writes FrontFace=0
inline void set_culled_side(Game &game, u32 side) { game::PspLists_set_culled_side(game, side); }

// read: what set_culled_side keeps
inline u32 culled_side(Game &game) { return game::PspLists_culled_side(game); }

// writes FrontFace=0
inline void set_front_face(Game &game, u32 which) { game::PspLists_set_front_face(game, which); }

// writes Light0=1
inline u32 enable(Game &game, u32 what) { return game::PspLists_enable(game, what); }

// writes ScreenScaleZ ScreenCentreZ DepthLowest DepthHighest
inline void set_depth_offset(Game &game, float offset) { game::PspLists_set_depth_offset(game, offset); }

// writes ScreenScaleZ ScreenCentreZ DepthLowest DepthHighest
inline void set_depth_range(Game &game, float nearest, float farthest) { game::PspLists_set_depth_range(game, nearest, farthest); }

// writes ScissorStart ScissorEnd
inline void set_scissor(Game &game, u32 x, u32 y, u32 width, u32 height) { game::PspLists_set_scissor(game, x, y, width, height); }

// writes ScreenScaleX ScreenScaleY ScreenCentreX ScreenCentreY ScissorStart ScissorEnd
inline void set_viewport(Game &game, u32 x, u32 y, u32 width, u32 height) { game::PspLists_set_viewport(game, x, y, width, height); }

// writes DepthKept
inline void set_depth_written(Game &game, u32 written) { game::PspLists_set_depth_written(game, written); }

// writes ColourKept
inline void set_colour_written(Game &game, u32 red, u32 green, u32 blue, u32 alpha) { game::PspLists_set_colour_written(game, red, green, blue, alpha); }

// read: gives the system the picture that is shown, or none
inline void show_screen(Game &game, u32 on) { game::PspLists_show_screen(game, on); }

}  // namespace gt::render
