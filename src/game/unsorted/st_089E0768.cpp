// Structured rewrites of functions from 089E0768 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08C0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089E0768 {

using namespace gt::game::structured;

namespace {

// mul.s with the NaN of the first operand when both are NaN (the host compiler may swap the factors of a `*`).
static float mul_fs_ft_r393(float fs, float ft) { return std::isnan(fs) ? fs + 0.0f : psp_mul(fs, ft); }

// Empties a vector of 4-byte elements: moves its three pointers to the stack at `spill`, destroys the elements (0x08C02614)
// and frees the block.
static void clear_word_vector_r393(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 spill, u32 tag) {
    const u32 old_begin = word(rt, vector);
    const u32 old_end = word(rt, vector + 4u);
    const u32 old_capacity = word(rt, vector + 8u);
    put(rt, vector, 0u);
    put(rt, vector + 4u, 0u);
    put(rt, vector + 8u, 0u);
    put(rt, spill, old_begin);
    put(rt, spill + 8u, old_capacity);
    put(rt, spill + 4u, old_end);
    give(ctx, old_begin);
    call(rt, ctx, 0x08C02614u, {old_begin, old_end, tag, old_capacity});
    const u32 begin = word(rt, spill);
    const s32 count = signed_of(word(rt, spill + 8u) - begin) >> 2;
    give(ctx, static_cast<u32>(count));
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(count) * 4u, 4u});
}

} // namespace

} // namespace st_089E0768
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089E0768;

// Draws the object's textured quad: (object, sprite, texture, quad_argument, blend_argument; float x, float y). When the
// texture differs from the object's measured one at +0x210, the quad is rescaled and recentred to match.
GT_FUNCTION(0x089E0768u, draw_textured_quad_2, Void,
            (Game &game, Ptr<Object_089BE884> object, Ptr<Object_08809BB0_1> sprite, Ptr<Object_089E02C4_2> texture, u32 quad_argument, u32 blend_argument, float x, float y)) {
    GT_FRAME(0x80u);

    // The four texture corners, in texels of this texture, as an array on the stack.
    const float width = texture->width;
    const float height = texture->height;
    for (u32 corner = 0u; corner < 4u; ++corner) {
        const float u = object->f1E8[corner].f0;
        const float v = object->f1E8[corner].f4;
        put_float(game, frame.at(corner * 8u), mul_fs_ft_r393(width, u));
        put_float(game, frame.at(corner * 8u + 4u), mul_fs_ft_r393(height, v));
    }

    const float saved_state = mRenderContext_get_opacity(game, sprite);
    Ptr<Object_089E02C4_2> measured = object->f210;
    float shift_x = 0.0f, shift_y = 0.0f;
    float scale_x = 1.0f, scale_y = 1.0f;
    if (measured != 0u && measured != texture) {
        mRenderContext_set_opacity(game, sprite, psp_mul(saved_state, saved_state));
        measured = object->f210;
        const s32 texture_width = texture->f12;
        Ptr<Object_089E02C4_2> previous = measured;
        if (measured == 0u) {
            gt_core_null_object_check(game);
            measured = object->f210;
        }
        const s32 width_difference = texture_width - previous->f12;
        const s32 texture_height = texture->f14;
        shift_x = static_cast<float>(width_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            gt_core_null_object_check(game);
            measured = object->f210;
        }
        const s32 height_difference = texture_height - previous->f14;
        const float new_width = static_cast<float>(texture->f12);
        shift_y = static_cast<float>(height_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            gt_core_null_object_check(game);
            measured = object->f210;
        }
        const s32 old_width = previous->f12;
        const float new_height = static_cast<float>(texture->f14);
        scale_x = new_width / static_cast<float>(old_width);
        // This last check does not read the object again.
        if (measured == 0u) gt_core_null_object_check(game);
        scale_y = new_height / static_cast<float>(measured->f14);
    }

    float size_x = func_089A8B68(game, sprite);
    float size_y = func_089A8B80(game, sprite);
    const float epsilon = float_of(0x34000000u);
    const float move_x = x - shift_x;
    const float move_y = y - shift_y;
    bool moved = false;
    if (epsilon <= std::fabs(move_x) || epsilon <= std::fabs(move_y)) {
        const u32 transform = func_089A8B20(game, sprite);
        size_x = mul_fs_ft_r393(size_x, scale_x);
        size_y = mul_fs_ft_r393(size_y, scale_y);
        translate_matrix(game, transform, move_x, move_y);
        moved = true;
    }

    call_virtual(game, sprite, 0x110u, {sprite, blend_argument});
    sprite->drawn = 1u;
    sprite->f150 = bit_field(object->flags, 7u, 1u);
    sprite->f151 = bit_field(object->flags, 8u, 1u);
    sprite->f152 = bit_field(object->flags, 9u, 1u);
    Vector4_assign(game, sprite + 0x160u, object + 0x1C0u);
    sprite->tex_blur_x = object->tex_blur_x;
    const float field_1E4 = object->tex_blur_y;
    sprite->delegate = texture;
    sprite->tex_blur_y = field_1E4;

    if ((object->f1A0 & 0x20u) != 0u) {
        const Ptr<Object_089ACCA0_1> first = func_08A06FA8(game, object);
        const Ptr<Object_089ACCA0_1> second = func_08A06FB0(game, object);
        const Ptr<Object_089ACCA0_3> third = func_08A06FB8(game, object);
        draw_gradient_quad_grid(game, sprite, first, second, third, frame.at(0u), size_x, size_y);
    } else {
        draw_rounded_rectangle(game, sprite, frame.at(0u), quad_argument, size_x, size_y, float_at(game, object + 0x11Cu));
    }
    clear_state_fields(game, sprite);
    call_virtual(game, sprite, 0x114u, {sprite});
    if (moved) {
        const u32 transform = func_089A8B20(game, sprite);
        translate_matrix(game, transform, shift_x - x, shift_y - y);
    }
    mRenderContext_set_opacity(game, sprite, saved_state);
}

// Resets the object (a0; a1 is passed on to its builders): empties the vectors at +0x168 and +0x174, runs two builders with
// temporary strings, reloads the strings at +0x184/+0x188/+0x18C and releases a string made from object+0x1E0.
GT_FUNCTION(0x089E9F90u, mIconBox_reset_contents, Void, (Game &game, Ptr<mIconBox> object, Ptr<Object_08809BB0_1> extra)) {
    constexpr u32 source_text = &g_empty_holder;
    GT_FRAME(0x60u);
    mScrollable_reset_tree_and_holders(game, object, extra);
    const u32 field_19C = word(game, object + 0x19Cu);
    put(game, object + 0x1A8u, field_19C);
    resize_item_grid(game, object, extra, 0u, 0u);
    clear_word_vector_r393(game.rt, game.ctx, object + 0x168u, frame.at(0x28u), frame.at(2u));
    clear_word_vector_r393(game.rt, game.ctx, object + 0x174u, frame.at(0x1Cu), frame.at(1u));

    GT_LOCAL(u32, first, 0x18u);
    func_08969188(game, &first, source_text);
    replace_attached_object_3(game, object, extra, &first);
    gt_core_holder_destroy(game, &first);
    GT_LOCAL(u32, second, 0x14u);
    func_08969188(game, &second, source_text);
    replace_selection_object(game, object, extra, &second);
    gt_core_holder_destroy(game, &second);

    for (u32 i = 0u; i < 3u; ++i) {
        const u32 slot = object + 0x184u + i * 4u;
        const u32 temporary = frame.at(0x10u - i * 4u);
        Holder_copy_2(game, temporary, source_text);
        const u32 value = word(game, temporary);
        if (slot != temporary) gt_core_holder_reset(game, slot, value);
        gt_core_holder_destroy(game, temporary);
    }

    constexpr u32 empty_cell = &g_empty_string_sentinel;
    put(game, frame.at(4u), empty_cell + 0xCu);
    swap_strings(game, frame.at(4u), address_of(object->text));
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != empty_cell && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        String_free_block(game, header);
    }
}

// (size): resizes the vector of 12-byte elements of 0x089F9BFC to `size`, destroys the temporary the resize filled and
// empties the registry's tree. Returns the tree's header node.
GT_FUNCTION(0x089FB3A4u, resize_vector_and_clear_tree, Word, (Game &game, u32 size)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08C0E874> container = get_static_three_words(game);
    const u32 filler = frame.at(4u);
    put(game, filler + 4u, 0u);
    put(game, filler + 8u, 0u);
    put(game, filler, 0u);
    const Ptr<Object_08C0DCF0> end = container->end;
    const Ptr<Object_08C0DCF0> begin = container->begin;
    const u32 current = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;  // exact division by 3
    if (size < current) {
        erase_12_byte_element_range(game, container, begin + size * 12u, end);
    } else {
        insert_12_byte_element_copies(game, container, end, size - current, filler);
    }
    func_08BE5888(game, word(game, filler), word(game, filler + 4u));
    const u32 block = word(game, filler);
    if (block != 0u) gt_libc_free(game, block);
    const Ptr<Object_0896BF44> tree = get_static_tree(game);
    erase_string_key(game, tree, tree->string_tree.parent.root);
    tree->string_tree.rightmost.f0 = address_of(tree->string_tree);
    tree->string_tree.entry.f0 = 0u;
    tree->string_tree.leftmost.leftmost = address_of(tree->string_tree);
    tree->string_tree.parent.root = 0u;
    return tree + 4u;
}

// self, object: runs object's virtual slot 8 with (object, &record, self+0x11C, vtable) where record is
// {0x08CCD9F0, empty string 0x08D74FD0+0xC, -1, self+0x11C}; then replaces the record's first word with
// 0x08CCD990 and releases the record's string (unless it is the empty one, when exchange_and_add(text-4, -1) is not
// positive, String_free_block(rep, &record) frees it).
GT_FUNCTION(0x08A0A398u, mColorFace_load_round, Void, (Game &game, u32 self, Ptr<u32> object)) {
    constexpr u32 kEmpty = &g_empty_string_sentinel;
    GT_FRAME(0x30u);
    const u32 record = frame.at(4u);
    put(game, record, methods_08CCD9F0);
    put(game, frame.at(8u), kEmpty + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), self + 0x11Cu);
    call_virtual(game, object, 8u, {object, record, self + 0x11Cu, *object});
    const u32 text = word(game, frame.at(8u));
    put(game, record, methods_08CCD990);
    const u32 rep = text - 0xCu;
    if (rep == kEmpty) return;
    if (signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    String_free_block(game, rep);
}

// Calls 0x089670A0(object) and returns 2 when its result is 2 or 3, else 1.
GT_FUNCTION(0x08A17B38u, map_flag_bits_to_code, Word, (Game &game, Ptr<Object_08A17B38>, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x10u);
    const u32 result = mWidget_get_pack_side(game, object);
    return result - 2u < 2u ? 2u : 1u;
}

} // namespace gt::game
