// Structured rewrites of functions from 089E0768 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Draws the object's textured quad: (object, sprite, texture, quad_argument, blend_argument; float x, float y). When the
// texture differs from the object's measured one at +0x210, the quad is rescaled and recentred to match.
void func_089E0768(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 sprite = argument(ctx, 1);
    const u32 texture = argument(ctx, 2);
    const u32 quad_argument = argument(ctx, 3);
    const u32 blend_argument = argument(ctx, 4);
    const float x = float_argument(ctx, 0);
    const float y = float_argument(ctx, 1);
    GuestFrame frame(ctx, 0x80u);

    // The four texture corners, in texels of this texture, as an array on the stack.
    const float width = float_at(rt, texture + 0x18u);
    const float height = float_at(rt, texture + 0x1Cu);
    for (u32 corner = 0u; corner < 4u; ++corner) {
        const float u = float_at(rt, object + 0x1E8u + corner * 8u);
        const float v = float_at(rt, object + 0x1ECu + corner * 8u);
        put_float(rt, frame.at(corner * 8u), mul_fs_ft_r393(width, u));
        put_float(rt, frame.at(corner * 8u + 4u), mul_fs_ft_r393(height, v));
    }

    const float saved_state = call_float(rt, ctx, 0x089A8BF4u, {sprite});
    u32 measured = word(rt, object + 0x210u);
    float shift_x = 0.0f, shift_y = 0.0f;
    float scale_x = 1.0f, scale_y = 1.0f;
    give(ctx, measured);
    if (measured != 0u && measured != texture) {
        call(rt, ctx, 0x089A8C0Cu, {sprite}, {psp_mul(saved_state, saved_state)});
        measured = word(rt, object + 0x210u);
        const s32 texture_width = s16_at(rt, texture + 0x12u);
        u32 previous = measured;
        if (measured == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
            measured = word(rt, object + 0x210u);
        }
        const s32 width_difference = texture_width - s16_at(rt, previous + 0x12u);
        const s32 texture_height = s16_at(rt, texture + 0x14u);
        shift_x = static_cast<float>(width_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
            measured = word(rt, object + 0x210u);
        }
        const s32 height_difference = texture_height - s16_at(rt, previous + 0x14u);
        const float new_width = static_cast<float>(s16_at(rt, texture + 0x12u));
        shift_y = static_cast<float>(height_difference) * 0.5f;
        previous = measured;
        if (measured == 0u) {
            call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
            measured = word(rt, object + 0x210u);
        }
        const s32 old_width = s16_at(rt, previous + 0x12u);
        const float new_height = static_cast<float>(s16_at(rt, texture + 0x14u));
        scale_x = new_width / static_cast<float>(old_width);
        // This last check does not read the object again.
        if (measured == 0u) call(rt, ctx, guest::null_object_check, {0x08CA779Cu});
        scale_y = new_height / static_cast<float>(s16_at(rt, measured + 0x14u));
    }

    float size_x = call_float(rt, ctx, 0x089A8B68u, {sprite});
    float size_y = call_float(rt, ctx, 0x089A8B80u, {sprite});
    const float epsilon = float_of(0x34000000u);
    const float move_x = x - shift_x;
    const float move_y = y - shift_y;
    bool moved = false;
    if (epsilon <= std::fabs(move_x) || epsilon <= std::fabs(move_y)) {
        const u32 transform = call(rt, ctx, 0x089A8B20u, {sprite});
        size_x = mul_fs_ft_r393(size_x, scale_x);
        size_y = mul_fs_ft_r393(size_y, scale_y);
        call(rt, ctx, 0x089C3DA8u, {transform}, {move_x, move_y});
        moved = true;
    }

    call_virtual(rt, ctx, sprite, 0x110u, {sprite, blend_argument});
    put8(rt, sprite + 0x118u, 1u);
    put8(rt, sprite + 0x150u, bit_field(word(rt, object + 0x1B0u), 7u, 1u));
    put8(rt, sprite + 0x151u, bit_field(word(rt, object + 0x1B0u), 8u, 1u));
    put8(rt, sprite + 0x152u, bit_field(word(rt, object + 0x1B0u), 9u, 1u));
    call(rt, ctx, 0x089641C4u, {sprite + 0x160u, object + 0x1C0u});
    put_float(rt, sprite + 0x170u, float_at(rt, object + 0x1E0u));
    const float field_1E4 = float_at(rt, object + 0x1E4u);
    put(rt, sprite + 0x11Cu, texture);
    put_float(rt, sprite + 0x174u, field_1E4);

    if ((word(rt, object + 0x1A0u) & 0x20u) != 0u) {
        const u32 first = call(rt, ctx, 0x08A06FA8u, {object}, {size_x});
        const u32 second = call(rt, ctx, 0x08A06FB0u, {object});
        const u32 third = call(rt, ctx, 0x08A06FB8u, {object});
        call(rt, ctx, 0x089ACCA0u, {sprite, first, second, third, frame.at(0u)}, {size_x, size_y});
    } else {
        call(rt, ctx, 0x089A9654u, {sprite, frame.at(0u), quad_argument},
             {size_x, size_y, float_at(rt, object + 0x11Cu)});
    }
    call(rt, ctx, 0x089A8C24u, {sprite});
    call_virtual(rt, ctx, sprite, 0x114u, {sprite});
    if (moved) {
        const u32 transform = call(rt, ctx, 0x089A8B20u, {sprite}, {saved_state});
        call(rt, ctx, 0x089C3DA8u, {transform}, {shift_x - x, shift_y - y});
    }
    call(rt, ctx, 0x089A8C0Cu, {sprite}, {saved_state});
}

// Resets the object (a0; a1 is passed on to its builders): empties the vectors at +0x168 and +0x174, runs two builders with
// temporary strings, reloads the strings at +0x184/+0x188/+0x18C and releases a string made from object+0x1E0.
void func_089E9F90(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 extra = argument(ctx, 1);
    constexpr u32 source_text = 0x08CF6ED8u;
    GuestFrame frame(ctx, 0x60u);
    call(rt, ctx, 0x08994B6Cu, {object, extra});
    const u32 field_19C = word(rt, object + 0x19Cu);
    put(rt, object + 0x1A8u, field_19C);
    give(ctx, field_19C);
    call(rt, ctx, 0x089E8408u, {object, extra, 0u, 0u});
    clear_word_vector_r393(rt, ctx, object + 0x168u, frame.at(0x28u), frame.at(2u));
    clear_word_vector_r393(rt, ctx, object + 0x174u, frame.at(0x1Cu), frame.at(1u));

    const u32 first = frame.at(0x18u);
    call(rt, ctx, 0x08969188u, {first, source_text});
    call(rt, ctx, 0x089E5E90u, {object, extra, first});
    call(rt, ctx, guest::holder_destroy, {first});
    const u32 second = frame.at(0x14u);
    call(rt, ctx, 0x08969188u, {second, source_text});
    call(rt, ctx, 0x089E6218u, {object, extra, second});
    call(rt, ctx, guest::holder_destroy, {second});

    for (u32 i = 0u; i < 3u; ++i) {
        const u32 slot = object + 0x184u + i * 4u;
        const u32 temporary = frame.at(0x10u - i * 4u);
        call(rt, ctx, 0x08A76AACu, {temporary, source_text});
        const u32 value = word(rt, temporary);
        if (slot != temporary) call(rt, ctx, guest::holder_reset, {slot, value});
        call(rt, ctx, guest::holder_destroy, {temporary});
    }

    constexpr u32 empty_cell = 0x08D74FD0u;
    put(rt, frame.at(4u), empty_cell + 0xCu);
    give(ctx, empty_cell + 0xCu);
    call(rt, ctx, 0x08BEEF60u, {frame.at(4u), object + 0x1E0u});
    const u32 text = word(rt, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != empty_cell && signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
}

// (size): resizes the vector of 12-byte elements of 0x089F9BFC to `size`, destroys the temporary the resize filled and
// empties the registry's tree. Returns the tree's header node.
void func_089FB3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 size = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 container = call(rt, ctx, 0x089F9BFCu, {size});
    const u32 filler = frame.at(4u);
    put(rt, filler + 4u, 0u);
    put(rt, filler + 8u, 0u);
    put(rt, filler, 0u);
    const u32 end = word(rt, container + 4u), begin = word(rt, container);
    const u32 current = static_cast<u32>(signed_of(end - begin) >> 2) * 0xAAAAAAABu;  // exact division by 3
    if (size < current) {
        call(rt, ctx, 0x08C0EBC0u, {container, begin + size * 12u, end, filler});
    } else {
        call(rt, ctx, 0x08C0E874u, {container, end, size - current, filler});
    }
    call(rt, ctx, 0x08BE5888u, {word(rt, filler), word(rt, filler + 4u), frame.at(0u)});
    const u32 block = word(rt, filler);
    if (block != 0u) call(rt, ctx, guest::free, {block});
    const u32 tree = call(rt, ctx, 0x089F9E54u);
    call(rt, ctx, 0x08C0DD50u, {tree, word(rt, tree + 8u)});
    put(rt, tree + 0x10u, tree + 4u);
    put(rt, tree + 0x14u, 0u);
    put(rt, tree + 0xCu, tree + 4u);
    put(rt, tree + 8u, 0u);
    give(ctx, tree + 4u);
}

// self, object: runs object's virtual slot 8 with (object, &record, self+0x11C, vtable) where record is
// {0x08CCD9F0, empty string 0x08D74FD0+0xC, -1, self+0x11C}; then replaces the record's first word with
// 0x08CCD990 and releases the record's string (unless it is the empty one, when func_08B60804(text-4, -1) is not
// positive, func_08B8542C(rep, &record) frees it).
void func_08A0A398(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(4u);
    put(rt, record, 0x08CCD9F0u);
    put(rt, frame.at(8u), kEmpty + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), self + 0x11Cu);
    call_virtual(rt, ctx, object, 8u, {object, record, self + 0x11Cu, word(rt, object)});
    const u32 text = word(rt, frame.at(8u));
    put(rt, record, 0x08CCD990u);
    const u32 rep = text - 0xCu;
    give(ctx, 0x08CCD990u);
    if (rep == kEmpty) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
}

// Calls 0x089670A0(a1) and returns 2 when its result is 2 or 3, else 1.
void func_08A17B38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 result = call(rt, ctx, 0x089670A0u, {argument(ctx, 1)});
    give(ctx, result - 2u < 2u ? 2u : 1u);
}

} // namespace st_089E0768
} // namespace gt::game

GT_DECOMP(0x089E0768u, gt::game::st_089E0768::func_089E0768, gt::ReturnKind::Word);
GT_DECOMP(0x089E9F90u, gt::game::st_089E0768::func_089E9F90, gt::ReturnKind::Word);
GT_DECOMP(0x089FB3A4u, gt::game::st_089E0768::func_089FB3A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A0A398u, gt::game::st_089E0768::func_08A0A398, gt::ReturnKind::Word);
GT_DECOMP(0x08A17B38u, gt::game::st_089E0768::func_08A17B38, gt::ReturnKind::Word);
