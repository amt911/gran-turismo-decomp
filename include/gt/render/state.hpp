// What the game's graphics library (08B52000-08B5A900) remembers: one object, at 08D6CE00 (`render_state`), of the 0x12F0 bytes that its start clears.
// Most of its functions do not write a command. They leave a value here and turn on the bit of its writer in `pending`; before something is drawn,
// run_pending_handlers calls the writers that are on. A field has the name of the command that its writer sends (commands.hpp); one that nothing explains is
// called by its offset.
#pragma once

#include "gt/render/commands.hpp"
#include "gt/types/shared.hpp"

namespace gt::render {

// Words of a list of commands: `list->word[1] = command(...)`.
GT_STRUCT(List, 0x80) {
    GT_STRUCT_BEGIN(List, 0x80)
    GT_MEMBER(u32[32], word, 0x0);
};

// The writers, in the order of their table (it ends at 08CE0E54): bit 0 is the first.
struct Pending {
    enum Writer : u32 {
        Switches = 0x001,       // 08B59728: Lighting and the 17 after it, those of `switches`
        Matrices = 0x002,       // 08B59508: the ones that are on in Matrices::unsent
        ScreenOffset = 0x004,   // 08B595C8: ScreenOffsetX, ScreenOffsetY
        Scissor = 0x008,        // 08B5965C: ScissorStart, ScissorEnd
        ScreenScale = 0x010,    // 08B5940C: ScreenScaleX and Y, ScreenCentreX and Y
        DepthRange = 0x020,     // 08B593B4: ScreenScaleZ, ScreenCentreZ, DepthLowest, DepthHighest
        SmoothShading = 0x040,  // 08B59394
        Texture = 0x080,        // 08B597B4: those of `texture_commands` that are on in `texture_changed`
        FrontFace = 0x100,      // 08B59360
        Material = 0x200,       // 08B59334: MaterialFromVertex
        Lights = 0x400,         // 08B5985C: the ones that have `changed`
        Blend = 0x800,          // 08B5927C: Blend, BlendColourA, BlendColourB
        All = 0xFFF,
    };
};

// One of the four lights. The game gives a place and a direction, and the matrix of that moment takes them to where the chip wants them.
GT_STRUCT(Light, 0x28) {
    GT_STRUCT_BEGIN(Light, 0x28)
    GT_MEMBER(game::Vector3, given, 0x0);       // the place as the game gave it (08B57860)
    GT_MEMBER(game::Vector3, place, 0xc);       // LightPosition
    GT_MEMBER(game::Vector3, direction, 0x18);  // LightDirection
    GT_MEMBER(u8, near, 0x24);                  // it is somewhere; 0: as far as the sun, `place` is where it comes from (the fourth number was 0)
    GT_MEMBER(u8, spot, 0x25);                  // a cone: its angle is not 180 degrees (08B57968)
    GT_MEMBER(u8, on, 0x26);
    GT_MEMBER(u8, changed, 0x27);               // its commands have to be written
};

GT_STRUCT(Matrix, 0x40) {
    GT_STRUCT_BEGIN(Matrix, 0x40)
    GT_MEMBER(game::Vector4[4], column, 0x0);
};

// Four stacks of matrices, and what is worked out from their tops only when somebody asks for it. The numbers of the matrices, for 08B56E20: 0-3 the tops,
// 4-12 the products, 15 the identity; for 08B56EC0, the inverse of the same.
GT_STRUCT(Matrices, 0xd7c) {
    GT_STRUCT_BEGIN(Matrices, 0xd7c)
    GT_MEMBER(Matrix[16], world_stack, 0x0);
    GT_MEMBER(Matrix[4], projection_stack, 0x400);
    GT_MEMBER(Matrix[2], texture_stack, 0x500);
    GT_MEMBER(Matrix[4], fourth_stack, 0x580);      // never sent to the chip
    GT_MEMBER(Matrix, projection_world, 0x680);     // number 4, the product of the two tops (08B56C34)
    GT_MEMBER(Matrix, texture_world, 0x6c0);        // 5 (08B56C94)
    GT_MEMBER(Matrix, kept_world, 0x700);           // 6: the world's top when 08B56A30 was called
    GT_MEMBER(Matrix, since_kept, 0x740);           // 7: the inverse of 6, by the world: what came after it (08B56F34)
    GT_MEMBER(Matrix, projection_kept, 0x780);      // 8 (08B56CF4)
    GT_MEMBER(Matrix, f7C0, 0x7c0);                 // 9 (08B56A88)
    GT_MEMBER(Matrix, f7C0_world, 0x800);           // 10 (08B56D4C)
    GT_MEMBER(Matrix, fourth_world, 0x840);         // 11 (08B56DC0)
    GT_MEMBER(Matrix, projection_fourth, 0x880);    // 12 (08B56B10)
    GT_MEMBER(Matrix, identity, 0x8c0);             // 15
    GT_MEMBER(Matrix[16], inverse, 0x900);          // of each number (08B56EC0)
    GT_MEMBER(Ptr<Matrix>[4], top, 0xd00);          // of each stack
    GT_MEMBER(Ptr<Matrix>, world, 0xd00);           // WorldMatrix
    GT_MEMBER(Ptr<Matrix>, projection, 0xd04);      // ProjectionMatrix
    GT_MEMBER(Ptr<Matrix>, texture, 0xd08);         // TextureMatrix
    GT_MEMBER(Ptr<Matrix>, fourth, 0xd0c);
    GT_MEMBER(u32, stack, 0xd10);                   // which of the four the game works on (08B569AC)
    GT_MEMBER(u16, unsent, 0xd18);                  // the matrices that changed: bits 0-2 are the ones that the chip has to hear of
    GT_MEMBER(u32, unsent_word, 0xd18);
    GT_MEMBER(u32, stale, 0xd1c);                   // to be worked out again: a bit for each number, and the upper half for the inverses
    GT_MEMBER(u16, touches_unsent, 0xd20);          // what a change of this stack turns on in `unsent`
    GT_MEMBER(u32, touches_unsent_word, 0xd20);
    GT_MEMBER(u16, fD22, 0xd22);
    GT_MEMBER(u32, touches_stale, 0xd24);           // and in `stale`
    GT_MEMBER(float, fD28, 0xd28);                  // the five numbers that matrix 9 is made of
    GT_MEMBER(float, fD2C, 0xd2c);
    GT_MEMBER(float, fD30, 0xd30);
    GT_MEMBER(float, fD34, 0xd34);
    GT_MEMBER(float, fD38, 0xd38);
    GT_MEMBER(u32[16], fD3C, 0xd3c);
};

// The chip's own memory is given out in blocks of 8 KB (08B59AC8 takes, 08B59ADC gives back). A piece is a row of them; the pieces are named by their
// number, 0xFF is none.
GT_STRUCT(VideoPiece, 0x10) {
    GT_STRUCT_BEGIN(VideoPiece, 0x10)
    GT_MEMBER(u8, use, 0x0);       // 0 nobody's, 1 free, 2 given, 3 kept: the list where it is
    GT_MEMBER(u8, before, 0x2);    // in that list
    GT_MEMBER(u8, after, 0x3);
    GT_MEMBER(u8, next, 0x4);      // in the memory
    GT_MEMBER(u8, previous, 0x5);
    GT_MEMBER(u16, blocks, 0x6);
    GT_MEMBER(u32, place, 0x8);
    GT_MEMBER(u32, key, 0xc);      // what is in a kept one: 08B59CA4 finds it again by this
};

GT_STRUCT(PieceList, 0x2) {
    GT_STRUCT_BEGIN(PieceList, 0x2)
    GT_MEMBER(u8, first, 0x0);
    GT_MEMBER(u8, last, 0x1);
};

GT_STRUCT(VideoMemory, 0x214) {
    GT_STRUCT_BEGIN(VideoMemory, 0x214)
    GT_MEMBER(VideoPiece[32], pieces, 0x0);
    GT_MEMBER(PieceList, free, 0x200);
    GT_MEMBER(PieceList, given, 0x202);
    GT_MEMBER(PieceList, kept, 0x204);  // free as soon as somebody needs it; all of them when a list ends
    GT_MEMBER(u8, unused, 0x206);       // the first of the pieces that are nobody's
    GT_MEMBER(u16, largest, 0x208);     // blocks of the largest free one
    GT_MEMBER(u32, start, 0x20c);
    GT_MEMBER(u32, blocks, 0x210);
};

// A list that is open or waits for the chip. It is at its own beginning: the commands come after it.
GT_STRUCT(OpenList, 0x10) {
    GT_STRUCT_BEGIN(OpenList, 0x10)
    GT_MEMBER(u32, f0, 0x0);
    GT_MEMBER(Ptr<OpenList>, outer, 0x4);  // the one that was open when this one began
    GT_MEMBER(u32, start, 0x8);            // its first command
    GT_MEMBER(Ptr<List>, jump, 0xc);       // two words kept in it when an inner list begins: they will jump over that one (08B58EE4)
};

GT_STRUCT(State, 0x12f0) {
    GT_STRUCT_BEGIN(State, 0x12f0)
    GT_MEMBER(u8[32], lock, 0x0);              // a light mutex of the console
    GT_MEMBER(u32, vblanks, 0x20);             // 08B59A24 waits until it has grown enough
    GT_MEMBER(u32, vblank_handler, 0x24);
    GT_MEMBER(u32, video_memory, 0x28);        // the chip's own memory: where it is and how long
    GT_MEMBER(s32, video_memory_bytes, 0x2c);
    GT_MEMBER(u32, callback, 0x30);            // called when a list ends
    GT_MEMBER(u32, sent_list, 0x34);           // the number that the console gave to the last list
    GT_MEMBER(u32, f38, 0x38);
    GT_MEMBER(u32, f3C, 0x3c);

    // What can only be on or off: bit n is the command Lighting + n.
    GT_MEMBER(u32, switches_sent, 0x40);       // as the chip has them
    GT_MEMBER(u32, switches_forced, 0x44);     // to be written even if they are the same
    GT_MEMBER(u32, switches_ours, 0x48);       // the ones that this library looks after
    GT_MEMBER(u32, switches, 0x70);            // as the game wants them

    // The list that is being written, and the vertices that the library makes itself: they go in the same block, from its end down.
    GT_MEMBER(u32, block, 0x54);
    GT_MEMBER(u32, block_bytes, 0x58);
    GT_MEMBER(Ptr<List>, list, 0x5c);
    GT_MEMBER(u32, vertices_top, 0x60);
    GT_MEMBER(u32, uncached, 0x64);            // the block is not in the processor's cache: nothing to write back when a list ends
    GT_MEMBER(u32, pending, 0x6c);             // Pending
    GT_MEMBER(Ptr<OpenList>, open_list, 0x2d0);
    GT_MEMBER(Ptr<OpenList>, ended_list, 0x2d4);

    GT_MEMBER(u32, smooth_shading, 0x4c);
    GT_MEMBER(u32, front_face, 0x74);
    GT_MEMBER(u32, culled_side, 0x78);         // 1: the other one of `front_face` is left out
    GT_MEMBER(u32, front_face_sent, 0x7c);

    // The picture on the screen.
    GT_MEMBER(u32, shown, 0x80);
    GT_MEMBER(u32, shown_format, 0x84);
    GT_MEMBER(u16, shown_width, 0x94);
    GT_MEMBER(u16, shown_height, 0x96);
    GT_MEMBER(u16, shown_row, 0x98);           // points from one row to the next, a multiple of 64

    // The picture where it draws, and how it is cleared.
    GT_MEMBER(u32, picture, 0x9c);
    GT_MEMBER(u32, picture_format, 0xa0);
    GT_MEMBER(u32, clear_colour, 0xa4);
    GT_MEMBER(u32, colour_written, 0xa8);      // the bits of the colour that may change
    GT_MEMBER(u16, screen_offset_x, 0xac);     // sixteenths of a point
    GT_MEMBER(u16, screen_offset_y, 0xae);
    GT_MEMBER(u16, picture_width, 0xb0);
    GT_MEMBER(u16, picture_height, 0xb2);
    GT_MEMBER(u16, picture_row, 0xb4);
    GT_MEMBER(u32, depth, 0xb8);
    GT_MEMBER(u32, depth_format, 0xbc);
    GT_MEMBER(u32, depth_test, 0xc0);
    GT_MEMBER(float, clear_depth, 0xc4);       // from 0 to 1
    GT_MEMBER(float, depth_units, 0xc8);       // what 1 is in the depth buffer
    GT_MEMBER(float, depth_offset, 0xcc);
    GT_MEMBER(u16, depth_width, 0xd0);
    GT_MEMBER(u16, depth_height, 0xd2);
    GT_MEMBER(u16, depth_row, 0xd4);
    GT_MEMBER(u16, depth_lowest, 0xd6);
    GT_MEMBER(u16, depth_highest, 0xd8);
    GT_MEMBER(u32, clear_stencil, 0xdc);

    GT_MEMBER(u32, alpha_test, 0xf0);
    GT_MEMBER(u8, alpha_value, 0xf4);
    GT_MEMBER(u8, alpha_mask, 0xf5);
    GT_MEMBER(u32, blend_source, 0xf8);
    GT_MEMBER(u32, blend_target, 0xfc);
    GT_MEMBER(u32, blend_operation, 0x100);
    GT_MEMBER(u32, blend_colour_a, 0x104);
    GT_MEMBER(u32, blend_colour_b, 0x108);

    // From the unit cube to the picture.
    GT_MEMBER(float, screen_scale_x, 0x110);
    GT_MEMBER(float, screen_scale_y, 0x114);
    GT_MEMBER(float, screen_scale_z, 0x118);
    GT_MEMBER(float, screen_centre_x, 0x120);
    GT_MEMBER(float, screen_centre_y, 0x124);
    GT_MEMBER(float, screen_centre_z, 0x128);
    GT_MEMBER(s16, view_x, 0x130);             // the part of the picture where the scene goes
    GT_MEMBER(s16, view_y, 0x132);
    GT_MEMBER(s16, view_width, 0x134);
    GT_MEMBER(s16, view_height, 0x136);
    GT_MEMBER(float, depth_near, 0x138);
    GT_MEMBER(float, depth_far, 0x13c);
    GT_MEMBER(s16, scissor_x, 0x140);
    GT_MEMBER(s16, scissor_y, 0x142);
    GT_MEMBER(s16, scissor_width, 0x144);
    GT_MEMBER(s16, scissor_height, 0x146);
    GT_MEMBER(u8, scissor_on, 0x148);
    // ScreenOffset is moved by part of a point: x by f154 + f14C * f15C, y by f158 + f150 * f160.
    GT_MEMBER(float, f14C, 0x14c);
    GT_MEMBER(float, f150, 0x150);
    GT_MEMBER(float, f154, 0x154);
    GT_MEMBER(float, f158, 0x158);
    GT_MEMBER(float, f15C, 0x15c);
    GT_MEMBER(float, f160, 0x160);
    // What is drawn flat on the picture, without matrices, goes through these (08B55218, 08B554D4).
    GT_MEMBER(game::Vector4, flat_scale, 0x170);
    GT_MEMBER(game::Vector4, flat_offset, 0x180);
    GT_MEMBER(u32, flat_depth, 0x2c0);

    GT_MEMBER(u32, fog_colour, 0x190);
    GT_MEMBER(float, fog_near, 0x194);
    GT_MEMBER(float, fog_far, 0x198);
    GT_MEMBER(Light[4], lights, 0x19c);
    GT_MEMBER(u32, material_from_vertex, 0x23c);
    GT_MEMBER(u8, material_from_vertex_on, 0x240);
    GT_MEMBER(u32, ambient_colour, 0x244);
    GT_MEMBER(u8, ambient_alpha, 0x247);       // its upper byte
    GT_MEMBER(u32, colour, 0x2c4);             // of the vertices that the library makes

    // The twelve commands from TextureMapping on, ready to be sent, and a bit for each in the two words after them.
    GT_MEMBER(u32[12], texture_commands, 0x248);
    GT_MEMBER(u8, texture_format, 0x254);
    GT_MEMBER(u8, f255, 0x255);
    GT_MEMBER(u8, palette_blocks, 0x258);
    GT_MEMBER(u32, palette_form, 0x25c);       // bits 0-1 the format of its colours
    GT_MEMBER(u8, palette_mask, 0x25d);
    GT_MEMBER(u32, texture_given, 0x278);      // the game has said something about it
    GT_MEMBER(u32, texture_changed, 0x27c);

    GT_MEMBER(u32, vertices, 0x2d8);
    GT_MEMBER(u32, vertex_format, 0x2dc);

    GT_MEMBER(Matrices, matrices, 0x2e0);
    GT_MEMBER(VideoMemory, video_blocks, 0x1070);
    GT_MEMBER(Matrix, seen, 0x1290);           // projection by world when 08B5436C was called: 08B542AC asks if points are on the screen
    GT_MEMBER(u32[4], f12D0, 0x12d0);
    GT_MEMBER(u32, f12E0, 0x12e0);
    GT_MEMBER(u32, f12E4, 0x12e4);
};

}  // namespace gt::render
