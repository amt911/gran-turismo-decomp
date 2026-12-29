// Pictures that the game draws into and then uses as a texture. Generated from config/render.tsv (tools/render_names.py).
#pragma once

#include "gt/functions/08B5.hpp"
#include "gt/render/state.hpp"

namespace gt::render {

// read: gives back the block of copy_to_video_memory
inline void free_video_copy(Game &game, u32 block) { game::PspLists_free_video_copy(game, block); }

// read: the eight words of the picture are 0
inline void reset_picture(Game &game, Ptr<game::Object_08B5284C> picture) { game::PspLists_reset_picture(game, picture); }

// read: takes width x height points of the video memory, the row a multiple of 64
inline u32 make_picture(Game &game, Ptr<game::Object_08B5284C> picture, u32 width, u32 height, u32 format) {
    return game::PspLists_make_picture(game, picture, width, height, format);
}

// read: gives back the memory of make_picture
inline u32 free_picture(Game &game, Ptr<game::Object_08B52910> picture) { return game::PspLists_free_picture(game, picture); }

// read: keeps the corners that draw_into_picture and use_picture_as_depth set
inline void set_picture_area(Game &game, Ptr<game::Object_08B5284C> picture, u32 x, u32 y, u32 width, u32 height) {
    game::PspLists_set_picture_area(game, picture, x, y, width, height);
}

// writes Picture PictureWidth PictureFormat RegionStart RegionEnd ScreenScaleX ScreenScaleY ScreenCentreX ScreenCentreY ScissorStart ScissorEnd ScreenOffsetX ScreenOffsetY
inline u32 draw_into_picture(Game &game, Ptr<game::Object_08B5284C> picture) { return game::PspLists_draw_into_picture(game, picture); }

// writes Depth DepthWidth ScreenScaleZ ScreenCentreZ DepthLowest DepthHighest ScreenScaleX ScreenScaleY ScreenCentreX ScreenCentreY ScissorStart ScissorEnd
inline u32 use_picture_as_depth(Game &game, Ptr<game::Object_08B5284C> picture) { return game::PspLists_use_picture_as_depth(game, picture); }

// read: the first size of the texture is the memory, the format and the size of the picture
inline void make_texture_of_picture(Game &game, Ptr<game::Object_08B52A64> picture, Ptr<game::Object_08AFA3F0> texture) {
    game::PspLists_make_texture_of_picture(game, picture, texture);
}

// read: memory + (x + row * y) * bytes of a point
inline u32 picture_pixel(Game &game, Ptr<game::Object_08B5284C> picture, u32 x, u32 y) { return game::PspLists_picture_pixel(game, picture, x, y); }

// read: reset_picture, and the texture at +0x20
inline void reset_textured_picture(Game &game, Ptr<game::Object_08B5284C> picture) { game::PspLists_reset_textured_picture(game, picture); }

// read: make_picture, and the texture at +0x20 as make_texture_of_picture does
inline u32 make_textured_picture(Game &game, Ptr<game::Object_08B5284C> picture, u32 width, u32 height, u32 unused_1, u32 format, u32 unused_2, u32 unused_3,
        u32 flags) {
    return game::PspLists_make_textured_picture(game, picture, width, height, unused_1, format, unused_2, unused_3, flags);
}

// read: free_picture
inline u32 free_textured_picture(Game &game, u32 picture) { return game::PspLists_free_textured_picture(game, picture); }

// read: the format of the texture at +0x20; gives the one before
inline u32 set_textured_picture_format(Game &game, Ptr<game::Object_08B52C8C> picture, u32 format) {
    return game::PspLists_set_textured_picture_format(game, picture, format);
}

// read: the powers of two of the eight sizes of the texture at +0x20
inline void set_textured_picture_size(Game &game, Ptr<game::Object_08B5284C> picture, u32 width, u32 height) {
    game::PspLists_set_textured_picture_size(game, picture, width, height);
}

// read: set_picture_area
inline void set_textured_picture_area(Game &game, Ptr<game::Object_08B5284C> picture, u32 x, u32 y, u32 width, u32 height) {
    game::PspLists_set_textured_picture_area(game, picture, x, y, width, height);
}

// read: draw_into_picture
inline u32 draw_into_textured_picture(Game &game, Ptr<game::Object_08B5284C> picture) { return game::PspLists_draw_into_textured_picture(game, picture); }

// read: use_picture_as_depth
inline u32 use_textured_picture_as_depth(Game &game, Ptr<game::Object_08B5284C> picture) { return game::PspLists_use_textured_picture_as_depth(game, picture); }

// read: picture_pixel
inline u32 textured_picture_pixel(Game &game, Ptr<game::Object_08B5284C> picture, u32 x, u32 y) {
    return game::PspLists_textured_picture_pixel(game, picture, x, y);
}

// read: gives the picture to the screen (sceDisplaySetFrameBuf)
inline void show_picture(Game &game, Ptr<game::Object_08B52D58> picture) { game::PspLists_show_picture(game, picture); }

}  // namespace gt::render
