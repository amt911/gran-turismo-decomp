// The picture that is drawn and the one that is shown, beginning, ending and sending a list, and the writers of what is pending.
#include "gt/functions/08B5.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D6C.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/screen.hpp"
#include "gt/render/commands.hpp"
#include "gt/render/state.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;
using render::Command;
using render::Pending;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// func_08B58D08(address, format, width, height): from now on the chip draws into this picture. Its five commands go to the list; the picture is kept in the
// state with its middle and the place of the screen that depends on it, the region of the scissor becomes pending, and it ends with the tail call
// func_08B589A0(state, flags). v0 = width_command = 0x08CB0000 (the `lui`s of the constants).
GT_FUNCTION(0x08B58D08u, func_08B58D08, Void, (Game &game, u32 picture, u32 picture_format, u32 picture_width, u32 picture_height)) {
    const u32 signed_width = static_cast<u32>(static_cast<s32>(static_cast<s16>(picture_width)));
    const u32 signed_height = static_cast<u32>(static_cast<s32>(static_cast<s16>(picture_height)));
    const Ptr<render::List> list = render_state->list;
    u32 width_command = render::command(Command::PictureWidth, (picture >> 24) << 16);
    u32 row_width = picture_width + 0x3Fu;
    u32 region_end_command = render::command(Command::RegionEnd, ((picture_height - 1u) & 0x3FFu) << 10);
    row_width &= ~0x3Fu;
    const u32 scaled_height = (0x1000u - signed_height) << 3;
    const u32 scaled_width = (0x1000u - signed_width) << 3;
    const u32 address_command = render::command(Command::Picture, picture);
    width_command = (width_command & ~0x7FFu) | (row_width & 0x7FFu);
    const u32 format_command = render::command(Command::PictureFormat, picture_format & 3u);
    region_end_command = (region_end_command & ~0x3FFu) | ((picture_width - 1u) & 0x3FFu);
    const u32 region_start_command = render::command(Command::RegionStart);
    render_state->screen_offset_x = scaled_width;
    render_state->screen_offset_y = scaled_height;
    render_state->picture_format = picture_format;
    render_state->picture = picture;
    render_state->picture_width = picture_width;
    render_state->picture_height = picture_height;
    render_state->picture_row = row_width;
    list->word[1] = width_command;
    list->word[0] = address_command;
    list->word[2] = format_command;
    list->word[3] = region_start_command;
    list->word[4] = region_end_command;
    const u32 flags = render_state->pending | Pending::ScreenOffset;
    const float f0 = g_08CB6200, f1 = g_08CB6204;
    render_state->list = list + 0x14u;
    render_state->f150 = f0;
    render_state->f160 = f1;
    render_state->pending = flags;
    render_state->view_width = signed_width;
    render_state->view_height = signed_height;
    render_state->f14C = f0;
    bits(render_state->f154) = 0u;
    bits(render_state->f158) = 0u;
    render_state->f15C = f1;
    render_state->view_x = 0u;
    render_state->view_y = 0u;
    func_08B589A0(game, &render_state);
}

GT_FUNCTION(0x08B58E1Cu, PspLists_drawn_picture, Word, (Game &game)) {
    return render_state->picture;
}

// func_08B58E28(shown, shown_format, shown_width, shown_height): records shown / shown_format / (shown_width + 63) & ~63 / shown_height in the state (+0x80 / +0x84 / halfwords +0x98, +0x94 = shown_width, +0x96 = shown_height) and tail
// calls the import func_08C7AC08(shown, rounded, shown_format, changed) where changed is 0 only when shown_format and the rounded shown_width equal the previous +0x84 / +0x98.
GT_FUNCTION(0x08B58E28u, func_08B58E28, Void, (Game &game, u32 shown, u32 shown_format, u32 shown_width, u32 shown_height)) {
    const u32 rounded = (shown_width + 0x3Fu) & ~0x3Fu;
    u32 changed = 1u;
    if (render_state->shown_format == shown_format && rounded == render_state->shown_row) changed = 0u;
    render_state->shown_width = static_cast<u16>(shown_width);
    render_state->shown_height = static_cast<u16>(shown_height);
    render_state->shown_row = static_cast<u16>(rounded);
    render_state->shown = shown;
    render_state->shown_format = shown_format;
    platform::display_set_frame_buf(game, shown, rounded, shown_format, changed);
}

// Restarts the display list for the object a0 (or, when a0 is null, the one the graphics state keeps at +0x2D4) and
// stores what platform::ge_list_enqueue answers at state+0x34.
GT_FUNCTION(0x08B58E84u, PspLists_send_list, Void, (Game &game, Ptr<render::OpenList> list)) {
    Ptr<render::OpenList> object = list;
    const Ptr<render::State> state = &render_state;
    GT_FRAME(0x10u);
    if (object == 0u) object = state->ended_list;
    platform::dcache_writeback_all(game);
    platform::ge_draw_sync(game, 0u);
    const u32 list_id = platform::ge_list_enqueue(game, object->start, 0u, state->callback, 0u);
    state->sent_list = list_id;
}

// PspLists_end_list: closes the graphics library's display list. func_08B59ED0(0x08D6DE70), then at the state block
// (0x08D6CE00): +0x2D4 = +0x2D0; the GE commands FINISH (0x0F) and END (0x0C) are written at the write pointer, which moves
// past them; +0x2D0 = the next entry of the list it points to ((+0x2D0)->+4), and when there is one, its +0xC
// object gets the two words that point the GE at the new write pointer (0x10 with the high byte, 0x08 with the low 24
// bits). When +0x64 is 0 it tail-calls the import at platform::dcache_writeback_all (after vflush / sync, which a host does not need).
GT_FUNCTION(0x08B58EE4u, PspLists_end_list, Void, (Game &game)) {
    u32 answer = 0u;
    GT_FRAME(0x10u);
    func_08B59ED0(game, address_of(render_state->video_blocks));
    const Ptr<render::State> state = &render_state;
    const Ptr<render::List> list = state->list;
    state->ended_list = state->open_list;
    const Ptr<render::List> next = list + 8u;
    list->word[0] = render::command(Command::Finish);
    list->word[1] = render::command(Command::End);
    const Ptr<render::OpenList> outer = state->open_list->outer;
    state->open_list = outer;
    if (outer != 0u) {  // it goes on after the one that ends here
        const Ptr<render::List> jump = outer->jump;
        jump->word[1] = render::command(Command::Jump, next);
        jump->word[0] = render::base_of(next);
    }
    answer = state->uncached;
    state->list = next;
    if (answer != 0u) return;
    frame.close();
    platform::dcache_writeback_all(game);
}

// PspLists_begin_list(): the graphics library starts a new display-list node: when a previous node (state + 0x2D0) exists its word +0xC gets the list pointer and the list pointer moves on by 8; then a 16-byte node
// {0, previous, next, 0} is taken from the list (pointer += 0x10) and becomes the current node, the list gets the command words 0x13000000, 0x10000000, 0x3C000000 and the block of twelve words of 0x3D...
// (0x3D3F8000 in three of them), the flag word (+0x6C) becomes 0xFFF, bits 0-2 of the halfword at +0xFF8 are set, +0x44 / +0x48 = 0x3FFFF and the words +0x38, +0x3C, +0x12D0..+0x12DC are cleared.
// v0 = the new node, v1 = the new halfword.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a previous node (the word at state + 0x2D0 non-zero: its +0xC gets the list pointer, which moves on by 8).
GT_FUNCTION(0x08B58F84u, PspLists_begin_list, Void, (Game &game)) {
    constexpr u32 kOne = render::command(Command::ViewMatrix, 1.0f);
    if (render_state->open_list != 0u) {
        const Ptr<render::List> jump = render_state->list;
        render_state->open_list->jump = jump;
        render_state->list = jump + 8u;
    }
    const Ptr<render::OpenList> open = pointer_cast<render::OpenList>(render_state->list);
    const u32 start = open + 0x10u;
    render_state->list = start;
    open->f0 = 0u;
    const Ptr<render::OpenList> outer = render_state->open_list;
    open->start = start;
    open->outer = outer;
    open->jump = 0u;
    const Ptr<render::List> list = render_state->list;
    render_state->open_list = open;
    list->word[0] = render::command(Command::Offset);
    list->word[1] = render::command(Command::Base);
    render_state->f38 = 0u;
    render_state->f3C = 0u;
    // The view's matrix is always the identity (three numbers to a column): the game puts the camera in the world's one.
    list->word[2] = render::command(Command::ViewMatrixRow);
    for (u32 i = 0u; i < 12u; ++i) list->word[3u + i] = i % 4u == 0u ? kOne : render::command(Command::ViewMatrix);
    render_state->pending = Pending::All;
    const u32 halfword = render_state->matrices.unsent | 7u;
    render_state->list = list + 0x3Cu;
    render_state->switches_forced = 0x3FFFFu;
    render_state->switches_ours = 0x3FFFFu;
    render_state->matrices.unsent = halfword;
    render_state->f12D0[3u] = 0u;
    render_state->f12D0[0u] = 0u;
    render_state->f12D0[1u] = 0u;
    render_state->f12D0[2u] = 0u;
}

// PspLists_set_list_memory(a, b): the graphics state takes +84 = +92 = a, +88 = b, +96 = a + b, +720 = 0; when the word +100 is nonzero, a memory barrier and
// func_08C7AAD8(a, b) (tail call); else v0 = the state's address.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): the word +100 zero (returns; v0 stays the state's address, which
// the function leaves in r2).
GT_FUNCTION(0x08B5908Cu, PspLists_set_list_memory, Void, (Game &game, u32 start, u32 bytes)) {
    const u32 enabled = render_state->uncached;
    render_state->vertices_top = start + bytes;
    render_state->block = start;
    render_state->block_bytes = bytes;
    render_state->list = start;
    render_state->open_list = 0u;
    if (enabled == 0u) return;
    game.rt.memory().memory_barrier();
    platform::dcache_writeback_all(game);
}

// ---- 0x08B590D0: resets the graphics library's state — platform::ge_draw_sync(0), then platform::ge_list_sync(word(0x08D6CE00 + 0x34), 0)
// when that word is set, and the word is cleared. v0 is that call's result, or 0. ----
GT_FUNCTION(0x08B590D0u, PspLists_wait_for_list, Void, (Game &game)) {
    GT_FRAME(0x10u);
    platform::ge_draw_sync(game, 0u);
    const u32 handle = render_state->sent_list;
    if (handle != 0u) platform::ge_list_sync(game, handle, 0u);
    render_state->sent_list = 0u;
}

// object (a0), mask (a1): clears the mask's bits in word(object + 0x6C); for each bit that was set, from the highest down,
// calls the handler word at 0x08CE0E50 - 4 * (leading zeros of the rest) with (object, handler). Returns the leading-zero
// count of the last bits (32 after the last bit); nothing to clear leaves v0 untouched.
GT_FUNCTION(0x08B59118u, func_08B59118, Void, (Game &game, Ptr<render::State> object, u32 mask)) {
    const auto clz = [](u32 x) { return x == 0u ? 32u : static_cast<u32>(__builtin_clz(x)); };
    GT_FRAME(0x10u);
    const u32 flags = object->pending;
    u32 bits = flags & mask;
    if (bits == 0u) return;
    object->pending = ~mask & flags;
    u32 entry = methods_08CE0E54;
    u32 shift = clz(bits);
    do {
        entry -= shift * 4u + 4u;  // one entry back per bit, the clear ones above included
        const u32 handler = word(game, entry);
        bits = (bits << shift) << 1;
        call_address(game, handler, {object, handler});
        shift = clz(bits);
    } while (bits != 0u);
}

// object (a0), tag (a1), src (a2): writes tag << 24 at the display-list pointer (object + 0x5C), then four 16-byte rows
// from src, each word >> 8 with (tag + 1) << 24 in the top byte; stores the advanced pointer back.
GT_FUNCTION(0x08B59194u, func_08B59194, Void, (Game &game, Ptr<render::State> object, u32 tag, Ptr<render::Matrix> matrix)) {
    const Ptr<render::List> list = object->list;
    list->word[0] = render::command(Command(tag));
    u32 next = 1u;
    for (u32 i = 0u; i < 4u; ++i) {
        const float x = matrix->column[i].x, y = matrix->column[i].y, z = matrix->column[i].z, w = matrix->column[i].w;
        list->word[next++] = render::command(Command(tag + 1u), x);
        list->word[next++] = render::command(Command(tag + 1u), y);
        list->word[next++] = render::command(Command(tag + 1u), z);
        list->word[next++] = render::command(Command(tag + 1u), w);
    }
    object->list = list + 0x44u;
}

// Writes a1 << 24 at the buffer pointer of the object at a0 (word +0x5C), then copies four 16-byte records from a2 into it as
// 12-byte records, each word shifted right 8 and ORed with (a1 + 1) << 24; stores the new pointer back at +0x5C. v0 = the last first word.
GT_FUNCTION(0x08B59210u, func_08B59210, Word, (Game &game, Ptr<render::State> self, u32 a1, Ptr<render::Matrix> matrix)) {
    const Ptr<render::List> list = self->list;
    list->word[0] = render::command(Command(a1));
    u32 next = 1u;
    u32 first = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        first = render::command(Command(a1 + 1u), matrix->column[i].x);
        const u32 second = render::command(Command(a1 + 1u), matrix->column[i].y);
        const u32 third = render::command(Command(a1 + 1u), matrix->column[i].z);
        list->word[next++] = first;
        list->word[next++] = second;
        list->word[next++] = third;
    }
    self->list = list + 0x34u;
    return first;
}

// Writes a three-word GE texture-function command group into the list at +0x5C.
GT_FUNCTION(0x08B5927Cu, func_08B5927C, Word, (Game &game, Ptr<render::State> self)) {
    const u32 first = self->blend_source;
    const u32 second = self->blend_target;
    const u32 third = self->blend_operation;
    u32 firstColour = self->blend_colour_a;
    u32 secondColour = self->blend_colour_b;
    u32 firstMode = first & 0xFu;
    if (first == 0u) {
        firstMode = 0xAu;
        firstColour = 0u;
    } else if (first == 1u) {
        firstColour = 0x00FFFFFFu;
        firstMode = 0xAu;
    }
    u32 secondMode = second & 0xFu;
    if (second == 0u) {
        secondMode = 0xAu;
        secondColour = 0u;
    } else if (second == 1u) {
        secondColour = 0x00FFFFFFu;
        secondMode = 0xAu;
    }
    const Ptr<render::List> list = self->list;
    const u32 header = render::command(Command::Blend, ((third & 0x7u) << 8u) | (secondMode << 4u));
    list->word[0] = (header & ~0xFu) | (firstMode & 0xFu);
    u32 next = list + 4u;
    if (firstMode == 0xAu) {
        list->word[1] = render::command(Command::BlendColourA, firstColour);
        next = list + 8u;
    }
    u32 result = render::command(Command::BlendColourB);
    if (secondMode == 0xAu) {
        result = render::command(Command::BlendColourB, secondColour);
        put(game, next, result);
        next += 4u;
    }
    self->list = next;
    return result;
}

// Appends GE command 0x53 (low 3 bits of +0x23C when enabled) to the list at +0x5C.
GT_FUNCTION(0x08B59334u, func_08B59334, Word, (Game &game, Ptr<render::State> self)) {
    u32 material = 0u;
    if (self->material_from_vertex_on != 0u) material = self->material_from_vertex;
    const Ptr<render::List> list = self->list;
    const u32 command = render::command(Command::MaterialFromVertex, material & 7u);
    list->word[0] = command;
    self->list = list + 4u;
    return list;
}

// Appends the GE command 0x9B with the face culling bit to the display list.
GT_FUNCTION(0x08B59360u, func_08B59360, Word, (Game &game, Ptr<render::State> self)) {
    u32 face = self->front_face;
    const u32 flip = self->culled_side;
    const Ptr<render::List> list = self->list;
    if (flip == 1u) face ^= 1u;
    self->front_face_sent = face;
    list->word[0] = render::command(Command::FrontFace, face & 1u);
    self->list = list + 0x4u;
    return list + 0x4u;
}

// Appends one display-list word (0x50000000 | bit 0 of +0x4C) at the cursor +0x5C.
GT_FUNCTION(0x08B59394u, func_08B59394, Word, (Game &game, Ptr<render::State> self)) {
    const Ptr<render::List> cursor = self->list;
    const u32 flags = self->smooth_shading;
    const u32 command = render::command(Command::SmoothShading, flags & 1u);
    cursor->word[0] = command;
    self->list = cursor + 0x4u;
    return command;
}

// Appends the four buffer-setting GE commands to the display list at +0x5C.
GT_FUNCTION(0x08B593B4u, func_08B593B4, Word, (Game &game, Ptr<render::State> self)) {
    const u32 second = bits(self->screen_centre_z);
    const u32 first = bits(self->screen_scale_z);
    const Ptr<render::List> list = self->list;
    const u32 width = self->depth_lowest;
    const u32 height = self->depth_highest;
    list->word[0] = render::command(Command::ScreenScaleZ, first >> 8);
    list->word[1] = render::command(Command::ScreenCentreZ, second >> 8);
    list->word[2] = render::command(Command::DepthLowest, width);
    list->word[3] = render::command(Command::DepthHighest, height);
    self->list = list + 0x10u;
    return list + 0x10u;
}

// Appends four GE commands (0x42..0x46) built from the object's values to the list at +0x5C.
GT_FUNCTION(0x08B5940Cu, func_08B5940C, Word, (Game &game, Ptr<render::State> self)) {
    const u32 second = bits(self->screen_scale_y);
    const u32 first = bits(self->screen_scale_x);
    const u32 third = bits(self->screen_centre_x);
    const u32 fourth = bits(self->screen_centre_y);
    const Ptr<render::List> list = self->list;
    list->word[0] = render::command(Command::ScreenScaleX, first >> 8);
    list->word[1] = render::command(Command::ScreenScaleY, second >> 8);
    list->word[2] = render::command(Command::ScreenCentreX, third >> 8);
    list->word[3] = render::command(Command::ScreenCentreY, fourth >> 8);
    self->list = list + 0x10u;
    return list + 0x10u;
}

// Sets fields of the graphics state and hands it to the update routine.
GT_FUNCTION(0x08B5946Cu, func_08B5946C, Void, (Game &game)) {
    const u32 flags = render_state->matrices.unsent | 0x7u;
    render_state->pending = Pending::All;
    render_state->switches_forced = 0x0003FFFFu;
    render_state->matrices.unsent = static_cast<u16>(flags);
    func_08B59118(game, &render_state, Pending::All);
}

// Clears the graphics library's pending bits and re-sends three commands.
GT_FUNCTION(0x08B594A0u, func_08B594A0, Word, (Game &game)) {
    {
        GT_FRAME(0x10u);
        const Ptr<render::State> state = &render_state;
        const u32 dirty = state->matrices.unsent & ~0x7u;
        const u32 flags = state->pending & ~0x2u;
        const Ptr<render::Matrix> first = state->matrices.world;
        state->matrices.unsent = static_cast<u16>(dirty);
        state->pending = flags;
        func_08B59210(game, state, 0x3Au, first);
        func_08B59194(game, state, 0x3Eu, state->matrices.projection);
    }
    return func_08B59210(game, &render_state, 0x40u, render_state->matrices.texture);
}

// func_08B59508(this): the halfword this[0xFF8] holds three request bits; the low three bits are cleared first (the store comes before the calls), then bit 0 runs
// func_08B59210(this, 0x3A, this[0xFE0]), bit 1 func_08B59194(this, 0x3E, this[0xFE4]) and bit 2 the tail call func_08B59210(this, 0x40, this[0xFE8]).
// v0 = (flags & 4) | 0 and v1 = 0 as the instructions leave them.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): bit 0 clear (the `beqz` skips the first call); bits 1 and 2 are taken and not taken.
GT_FUNCTION(0x08B59508u, func_08B59508, Word, (Game &game, Ptr<render::State> self)) {
    {
        GT_FRAME(0x20u);
        const Ptr<render::Matrices> block = address_of(self->matrices);
        const u32 flags = block->unsent;
        block->unsent = static_cast<u16>(flags & ~7u);
        if ((flags & 1u) != 0u) (void)func_08B59210(game, self, 0x3Au, block->world);
        if ((flags & 2u) != 0u) (void)func_08B59194(game, self, 0x3Eu, block->projection);
        if ((flags & 4u) == 0u) return flags & 4u;
    }
    return func_08B59210(game, self, 0x40u, self->matrices.texture);
}

GT_FUNCTION(0x08B595C8u, func_08B595C8, Word, (Game &game, Ptr<render::State> self)) {
    // Writes the two scissor/offset commands for the clamped, scaled view origin to the display list.
    const float e = self->f160;
    const float d = self->f150;
    const float c = self->f14C;
    const float f = self->f15C;
    const float x_delta = hot::psp_mul(d, e);
    float x = self->f158;
    const float y_delta = hot::psp_mul(c, f);
    float y = self->f154;
    x = x + x_delta;
    y = y + y_delta;
    const float scale = g_08CB6208;
    const u32 base_y = self->screen_offset_y;
    x = hot::psp_mul(x, scale);
    y = hot::psp_mul(y, scale);
    const u32 base_x = self->screen_offset_x;
    const Ptr<render::List> list = self->list;
    const s32 ix = trunc_w_s(x);
    const s32 iy = trunc_w_s(y);
    const u32 second = static_cast<u32>(ix < 15 ? ix : 15) - 8u + base_y;
    const u32 first = static_cast<u32>(iy < 15 ? iy : 15) - 8u + base_x;
    list->word[0] = render::command(Command::ScreenOffsetX, first & 0xFFFFu);
    list->word[1] = render::command(Command::ScreenOffsetY, second & 0xFFFFu);
    self->list = list + 8u;
    return list + 8u;
}

// Writes the GE scissor command pair: the intersection of two rectangles with the screen size.
GT_FUNCTION(0x08B5965Cu, func_08B5965C, Word, (Game &game, Ptr<render::State> self)) {
    s32 left = self->view_x;
    s32 top = self->view_y;
    const s32 width = self->view_width;
    const s32 height = self->view_height;
    const s32 screenWidth = static_cast<s32>(self->picture_width);
    const s32 screenHeight = static_cast<s32>(self->picture_height);
    const u32 nested = self->scissor_on;
    s32 right = std::min(left + width, screenWidth);
    s32 clippedTop = std::max(top, 0);
    s32 bottom = std::min(top + height, screenHeight);
    s32 clippedLeft = std::max(left, 0);
    if (nested != 0u) {
        const s32 innerLeft = self->scissor_x;
        const s32 innerTop = self->scissor_y;
        const s32 innerWidth = self->scissor_width;
        const s32 innerHeight = self->scissor_height;
        clippedLeft = std::max(clippedLeft, innerLeft);
        clippedTop = std::max(clippedTop, innerTop);
        right = std::min(right, innerLeft + innerWidth);
        bottom = std::min(bottom, innerTop + innerHeight);
    }
    u32 x0 = 0u;
    u32 y0 = 0u;
    u32 x1 = 0xFFFFFFFFu;
    u32 y1 = 0xFFFFFFFFu;
    if (!(right < clippedLeft) && !(bottom < clippedTop)) {
        y0 = static_cast<u32>(clippedTop);
        x0 = static_cast<u32>(clippedLeft);
        y1 = static_cast<u32>(bottom) - 1u;
        x1 = static_cast<u32>(right) - 1u;
    }
    const Ptr<render::List> list = self->list;
    const u32 start = render::command(Command::ScissorStart, ((y0 & 0x3FFu) << 10u) | (x0 & 0x3FFu));
    const u32 end = render::command(Command::ScissorEnd, ((y1 & 0x3FFu) << 10u) | (x1 & 0x3FFu));
    list->word[0] = start;
    list->word[1] = end;
    self->list = list + 8u;
    return start;
}

GT_FUNCTION(0x08B59728u, func_08B59728, Word, (Game &game, Ptr<render::State> self)) {
    // Encodes each pending bit of the object's state into a word of the output stream and marks it sent.
    u32 current = self->switches & 0x3FFFFu;
    const u32 sent = self->switches_sent;
    const u32 dirty = self->switches_forced;
    const u32 mask = self->switches_ours;
    const u32 changed = (current ^ sent) | dirty;
    u32 pending = changed & mask;
    if (pending == 0u) return changed;
    const u32 keep = ~pending;
    const u32 next_sent = (keep & sent) | (current & pending);
    Ptr<render::List> out = self->list;
    const u32 next_dirty = dirty & keep;
    self->switches_forced = next_dirty;
    self->switches_sent = next_sent;
    u32 position = 0x37u;
    u32 packed = 0u;
    u32 last_bit = 0u;
    do {
        const u32 skip = static_cast<u32>(std::countl_zero(pending));
        current <<= (skip & 31u);
        position = position - skip - 1u;
        last_bit = current >> 31;
        const u32 shifted = pending << (skip & 31u);
        packed = render::command(Command(position), last_bit);
        pending = shifted << 1;
        out->word[0] = packed;
        current <<= 1;
        out = out + 4u;
    } while (pending != 0u);
    self->list = out;
    return packed;
}

GT_FUNCTION(0x08B597B4u, func_08B597B4, Void, (Game &game, Ptr<render::State> self)) {
    // Appends each command of the texture that has changed and that somebody has given; the palette's only when the format (4-7) has one.
    const u32 pending = self->texture_changed;
    const u32 enabled = self->texture_given;
    u32 commands = pending & enabled;
    if ((commands & 0x10) != 0) {
        const u32 format = self->texture_format;
        if (!(((format - 4) & 0xFF) < 4)) commands &= ~0x10u;
    }
    if (commands == 0) return;
    Ptr<render::List> list = self->list;
    self->texture_changed = pending & ~commands;
    u32 remaining = 0;
    for (u32 bit = 0; bit < 32; ++bit) remaining |= ((commands >> bit) & 1u) << (31 - bit);
    u32 index = 0u;
    do {
        const u32 skip = static_cast<u32>(std::countl_zero(remaining));
        index += skip;
        const u32 value = self->texture_commands[index];
        remaining = remaining << (skip & 31) << 1;
        list->word[0] = value;
        ++index;
        list = list + 4u;
    } while (remaining != 0);
    self->list = list;
}

// PspLists_send_pending(): the flag word +0x6C of the state; when nonzero, func_08B59118(state, flags) (tail call).
GT_FUNCTION(0x08B59838u, PspLists_send_pending, Void, (Game &game)) {
    const u32 flags = render_state->pending;
    if (flags == 0u) return;
    func_08B59118(game, &render_state, flags);
}

// Writes to the display list at self+0x5C the commands of the four 0x28-byte light slots at self+0x190 that are enabled
// (+0x32) and changed (+0x33, cleared): position words, color words when +0x30 is set, and a type word.
GT_FUNCTION(0x08B5985Cu, func_08B5985C, Word, (Game &game, Ptr<render::State> self)) {
    Ptr<render::List> list = self->list;
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<render::Light> light = address_of(self->lights[index]);
        if (light->on == 0u || light->changed == 0u) continue;
        const u32 number = index * 3u;  // three commands for each light
        const float place_x = light->place.x, place_y = light->place.y, place_z = light->place.z;
        light->changed = 0u;
        list->word[0] = render::command(Command::LightPosition0X + number, place_x);
        list->word[1] = render::command(Command::LightPosition0Y + number, place_y);
        list->word[2] = render::command(Command::LightPosition0Z + number, place_z);
        list = list + 0xCu;
        u32 mode = 0u;
        if (light->near != 0u) {
            const float direction_x = light->direction.x, direction_y = light->direction.y, direction_z = light->direction.z;
            list->word[0] = render::command(Command::LightDirection0X + number, direction_x);
            list->word[1] = render::command(Command::LightDirection0Y + number, direction_y);
            list->word[2] = render::command(Command::LightDirection0Z + number, direction_z);
            list = list + 0xCu;
            mode = light->spot == 0u ? 1u : 2u;
        }
        list->word[0] = render::command(Command::LightType0 + index, mode << 8u | 1u);
        list = list + 4u;
    }
    self->list = list;
    return 4u;  // the loop's end value
}

// Calls platform::display_wait_vblank_start_cb `count` times (signed; none when not positive) and returns the word at 0x08D6CE20.
GT_FUNCTION(0x08B599E0u, PspLists_wait_vblanks, Word, (Game &game, u32 count)) {
    GT_FRAME(0x10u);
    for (s32 index = 0; index < static_cast<s32>(count); ++index) platform::display_wait_vblank_start_cb(game);
    return render_state->vblanks;
}

// 0x08B59A24 (a0 = a count, a1 = a base, a2 = a flag byte): with a positive count, wait until the graphics state's
// counter at 0x08D6CE20 has moved a0 (minus one when the flag is zero) past a1, polling func_08C7AC18; a zero flag
// polls once more. v0 = the counter.
GT_FUNCTION(0x08B59A24u, PspLists_wait_vblanks_since, Word, (Game &game, u32 count, u32 start, u32 past)) {
    const u32 flag = past & 0xFFu;
    GT_FRAME(0x20u);
    if (signed_of(count) > 0) {
        const u32 wanted = count - (flag < 1u ? 1u : 0u);
        if ((render_state->vblanks - start) < wanted) {
            do {
                platform::display_wait_vblank_start_cb(game);
            } while ((render_state->vblanks - start) < wanted);
        }
    }
    if (flag == 0u) platform::display_wait_vblank_start_cb(game);
    return render_state->vblanks;
}

} // namespace gt::game
