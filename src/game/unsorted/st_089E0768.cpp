// Structured rewrites of functions from 089E0768 on, in address order (each was a register-style body before; same address, same behaviour).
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
    const u32 old_begin = word(rt, vector), old_end = word(rt, vector + 4u), old_capacity = word(rt, vector + 8u);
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
GT_FUNCTION(0x089E0768u, func_089E0768, Void,
            (Game &game, u32 object, u32 sprite, u32 texture, u32 quad_argument, u32 blend_argument, float x, float y)) {
    Frame frame(game, 0x80u);

    // The four texture corners, in texels of this texture, as an array on the stack.
    const float width = float_at(game, texture + 0x18u);
    const float height = float_at(game, texture + 0x1Cu);
    for (u32 corner = 0u; corner < 4u; ++corner) {
        const float u = float_at(game, object + 0x1E8u + corner * 8u);
        const float v = float_at(game, object + 0x1ECu + corner * 8u);
        put_float(game, frame.at(corner * 8u), mul_fs_ft_r393(width, u));
        put_float(game, frame.at(corner * 8u + 4u), mul_fs_ft_r393(height, v));
    }

    const float saved_state = func_089A8BF4(game, sprite);
    u32 measured = word(game, object + 0x210u);
    float shift_x = 0.0f, shift_y = 0.0f;
    float scale_x = 1.0f, scale_y = 1.0f;
    if (measured != 0u && measured != texture) {
        func_089A8C0C(game, sprite, psp_mul(saved_state, saved_state));
        measured = word(game, object + 0x210u);
        const s32 texture_width = s16_at(game, texture + 0x12u);
        u32 previous = measured;
        if (measured == 0u) {
            gt_core_null_object_check(game);
            measured = word(game, object + 0x210u);
        }
        const s32 width_difference = texture_width - s16_at(game, previous + 0x12u);
        const s32 texture_height = s16_at(game, texture + 0x14u);
        shift_x = static_cast<float>(width_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            gt_core_null_object_check(game);
            measured = word(game, object + 0x210u);
        }
        const s32 height_difference = texture_height - s16_at(game, previous + 0x14u);
        const float new_width = static_cast<float>(s16_at(game, texture + 0x12u));
        shift_y = static_cast<float>(height_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            gt_core_null_object_check(game);
            measured = word(game, object + 0x210u);
        }
        const s32 old_width = s16_at(game, previous + 0x12u);
        const float new_height = static_cast<float>(s16_at(game, texture + 0x14u));
        scale_x = new_width / static_cast<float>(old_width);
        // This last check does not read the object again.
        if (measured == 0u) gt_core_null_object_check(game);
        scale_y = new_height / static_cast<float>(s16_at(game, measured + 0x14u));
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
        func_089C3DA8(game, transform, move_x, move_y);
        moved = true;
    }

    call_virtual(game, sprite, 0x110u, {sprite, blend_argument});
    put8(game, sprite + 0x118u, 1u);
    put8(game, sprite + 0x150u, bit_field(word(game, object + 0x1B0u), 7u, 1u));
    put8(game, sprite + 0x151u, bit_field(word(game, object + 0x1B0u), 8u, 1u));
    put8(game, sprite + 0x152u, bit_field(word(game, object + 0x1B0u), 9u, 1u));
    func_089641C4(game, sprite + 0x160u, object + 0x1C0u);
    put_float(game, sprite + 0x170u, float_at(game, object + 0x1E0u));
    const float field_1E4 = float_at(game, object + 0x1E4u);
    put(game, sprite + 0x11Cu, texture);
    put_float(game, sprite + 0x174u, field_1E4);

    if ((word(game, object + 0x1A0u) & 0x20u) != 0u) {
        const u32 first = func_08A06FA8(game, object);
        const u32 second = func_08A06FB0(game, object);
        const u32 third = func_08A06FB8(game, object);
        func_089ACCA0(game, sprite, first, second, third, frame.at(0u), size_x, size_y);
    } else {
        func_089A9654(game, sprite, frame.at(0u), quad_argument, size_x, size_y, float_at(game, object + 0x11Cu));
    }
    func_089A8C24(game, sprite);
    call_virtual(game, sprite, 0x114u, {sprite});
    if (moved) {
        const u32 transform = func_089A8B20(game, sprite);
        func_089C3DA8(game, transform, shift_x - x, shift_y - y);
    }
    func_089A8C0C(game, sprite, saved_state);
}

// Resets the object (a0; a1 is passed on to its builders): empties the vectors at +0x168 and +0x174, runs two builders with
// temporary strings, reloads the strings at +0x184/+0x188/+0x18C and releases a string made from object+0x1E0.
GT_FUNCTION(0x089E9F90u, func_089E9F90, Void, (Game &game, u32 object, u32 extra)) {
    constexpr u32 source_text = 0x08CF6ED8u;
    Frame frame(game, 0x60u);
    func_08994B6C(game, object, extra);
    const u32 field_19C = word(game, object + 0x19Cu);
    put(game, object + 0x1A8u, field_19C);
    func_089E8408(game, object, extra, 0u, 0u);
    clear_word_vector_r393(game.rt, game.ctx, object + 0x168u, frame.at(0x28u), frame.at(2u));
    clear_word_vector_r393(game.rt, game.ctx, object + 0x174u, frame.at(0x1Cu), frame.at(1u));

    const u32 first = frame.at(0x18u);
    func_08969188(game, first, source_text);
    func_089E5E90(game, object, extra, first);
    gt_core_holder_destroy(game, first);
    const u32 second = frame.at(0x14u);
    func_08969188(game, second, source_text);
    func_089E6218(game, object, extra, second);
    gt_core_holder_destroy(game, second);

    for (u32 i = 0u; i < 3u; ++i) {
        const u32 slot = object + 0x184u + i * 4u;
        const u32 temporary = frame.at(0x10u - i * 4u);
        func_08A76AAC(game, temporary, source_text);
        const u32 value = word(game, temporary);
        if (slot != temporary) gt_core_holder_reset(game, slot, value);
        gt_core_holder_destroy(game, temporary);
    }

    constexpr u32 empty_cell = 0x08D74FD0u;
    put(game, frame.at(4u), empty_cell + 0xCu);
    func_08BEEF60(game, frame.at(4u), object + 0x1E0u);
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != empty_cell && signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, header);
    }
}

// (size): resizes the vector of 12-byte elements of 0x089F9BFC to `size`, destroys the temporary the resize filled and
// empties the registry's tree. Returns the tree's header node.
GT_FUNCTION(0x089FB3A4u, func_089FB3A4, Word, (Game &game, u32 size)) {
    Frame frame(game, 0x20u);
    const u32 container = func_089F9BFC(game);
    const u32 filler = frame.at(4u);
    put(game, filler + 4u, 0u);
    put(game, filler + 8u, 0u);
    put(game, filler, 0u);
    const u32 end = word(game, container + 4u), begin = word(game, container);
    const u32 current = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;  // exact division by 3
    if (size < current) {
        func_08C0EBC0(game, container, begin + size * 12u, end);
    } else {
        func_08C0E874(game, container, end, size - current, filler);
    }
    func_08BE5888(game, word(game, filler), word(game, filler + 4u));
    const u32 block = word(game, filler);
    if (block != 0u) gt_libc_free(game, block);
    const u32 tree = func_089F9E54(game);
    func_08C0DD50(game, tree, word(game, tree + 8u));
    put(game, tree + 0x10u, tree + 4u);
    put(game, tree + 0x14u, 0u);
    put(game, tree + 0xCu, tree + 4u);
    put(game, tree + 8u, 0u);
    return tree + 4u;
}

// self, object: runs object's virtual slot 8 with (object, &record, self+0x11C, vtable) where record is
// {0x08CCD9F0, empty string 0x08D74FD0+0xC, -1, self+0x11C}; then replaces the record's first word with
// 0x08CCD990 and releases the record's string (unless it is the empty one, when func_08B60804(text-4, -1) is not
// positive, func_08B8542C(rep, &record) frees it).
GT_FUNCTION(0x08A0A398u, func_08A0A398, Void, (Game &game, u32 self, u32 object)) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    Frame frame(game, 0x30u);
    const u32 record = frame.at(4u);
    put(game, record, 0x08CCD9F0u);
    put(game, frame.at(8u), kEmpty + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x10u), self + 0x11Cu);
    call_virtual(game, object, 8u, {object, record, self + 0x11Cu, word(game, object)});
    const u32 text = word(game, frame.at(8u));
    put(game, record, 0x08CCD990u);
    const u32 rep = text - 0xCu;
    if (rep == kEmpty) return;
    if (signed_of(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// Calls 0x089670A0(a1) and returns 2 when its result is 2 or 3, else 1.
GT_FUNCTION(0x08A17B38u, func_08A17B38, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 result = func_089670A0(game, a1);
    return result - 2u < 2u ? 2u : 1u;
}

} // namespace gt::game
