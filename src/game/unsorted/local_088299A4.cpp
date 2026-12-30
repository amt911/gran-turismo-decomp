// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// 0x0899AD34 / 0x08A0D584: scales the integer rectangle `query` fills into the slots at sp (x, y, w, h) by the floats (f12, f13) in
// the original's order, rounds each product +0.5 toward zero and hands the four integers to `apply` with the object in a0.
// f20 / f21 (the scale copies) are restored.
u32 scale_rectangle(Game &game, u32 self, float position_scale, float size_scale, u32 query, u32 apply) {
    {
        GT_FRAME(0x30u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        GT_LOCAL(u32, local_8, 8u);
        const float scale_x = position_scale;
        const float scale_y = size_scale;
        {
            mComposite_scale_bounds_with_children(game, self, position_scale, size_scale);
        }
        call_address(game, query, {self, address_of(local_0), address_of(local_4), address_of(local_8), frame.at(0xCu)});
        auto as_int = [&](u32 slot) { return static_cast<float>(static_cast<s32>(std::bit_cast<u32>(float_at(game, slot)))); };
        const float half = 0.5f;
        const float x = hot::psp_mul(scale_x, as_int(address_of(local_0))) + half;
        const float y = hot::psp_mul(scale_x, as_int(address_of(local_4))) + half;
        const float w = hot::psp_mul(scale_y, as_int(address_of(local_8))) + half;
        const float h = hot::psp_mul(scale_y, as_int(frame.at(0xCu))) + half;
        const u32 x_int = static_cast<u32>(trunc_w_s(x));
        const u32 y_int = static_cast<u32>(trunc_w_s(y));
        const u32 w_int = static_cast<u32>(trunc_w_s(w));
        const u32 h_int = static_cast<u32>(trunc_w_s(h));
        local_4 = y_int;
        put(game, frame.at(0xCu), h_int);
        local_0 = x_int;
        local_8 = w_int;
        return call_address(game, apply, {self, x_int, y_int, w_int, h_int}).v0;
    }
}

// 0x0899AD34 / 0x08A0D584: scales the integer rectangle `query` fills into the slots at sp (x, y, w, h) by the floats (f12, f13) in
// the original's order, rounds each product +0.5 toward zero and hands the four integers to `apply` with the object in a0.
// f20 / f21 (the scale copies) are restored.
void scale_rectangle_void(Game &game, u32 self, float position_scale, float size_scale, u32 query, u32 apply) {
    {
        GT_FRAME(0x30u);
        GT_LOCAL(u32, local_0, 0u);
        GT_LOCAL(u32, local_4, 4u);
        GT_LOCAL(u32, local_8, 8u);
        const float scale_x = position_scale;
        const float scale_y = size_scale;
        {
            mComposite_scale_bounds_with_children(game, self, position_scale, size_scale);
        }
        call_address(game, query, {self, address_of(local_0), address_of(local_4), address_of(local_8), frame.at(0xCu)});
        auto as_int = [&](u32 slot) { return static_cast<float>(static_cast<s32>(std::bit_cast<u32>(float_at(game, slot)))); };
        const float half = 0.5f;
        const float x = hot::psp_mul(scale_x, as_int(address_of(local_0))) + half;
        const float y = hot::psp_mul(scale_x, as_int(address_of(local_4))) + half;
        const float w = hot::psp_mul(scale_y, as_int(address_of(local_8))) + half;
        const float h = hot::psp_mul(scale_y, as_int(frame.at(0xCu))) + half;
        const u32 x_int = static_cast<u32>(trunc_w_s(x));
        const u32 y_int = static_cast<u32>(trunc_w_s(y));
        const u32 w_int = static_cast<u32>(trunc_w_s(w));
        const u32 h_int = static_cast<u32>(trunc_w_s(h));
        local_4 = y_int;
        put(game, frame.at(0xCu), h_int);
        local_0 = x_int;
        local_8 = w_int;
        call_address(game, apply, {self, x_int, y_int, w_int, h_int});
    }
}

// 0x088299A4: for a count a2 > 0, builds an object into the slot at sp (0x088297A8), asks it for a value (0x088294D0, null message
// 0x08C9A2F8), releases the slot, fills the slot at sp + 4 from a3 (0x08A449B8) and calls 0x0885E164 with the value, the field +0x14
// of that object and its field +0x18 (null message 0x08C9A304, checked twice as the original loads it twice).
void apply_object_field(Game &game, u32 handle_source, u32 count, u32 source) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 0u);
    GT_LOCAL(u32, second_slot, 4u);
    if (static_cast<s32>(count) <= 0) return;
    {
        mOrganizer_holder_from(game, &slot, handle_source);
    }
    const u32 object = slot;
    if (object == 0u) {
                          gt_core_null_object_check(game);
                      }
    const u32 value = func_088294D0(game, object);
    gt_core_holder_destroy(game, &slot);
    mBlob_holder_from_2(game, &second_slot, source);
    const u32 first = second_slot;
    if (first == 0u) {
                         gt_core_null_object_check(game);
                     }
    const u32 second = second_slot;
    const u32 field = word(game, first + 0x14u);
    if (second == 0u) {
                          gt_core_null_object_check(game);
                      }
    func_0885E164(game, value, field, word(game, second + 0x18u));
    gt_core_holder_destroy(game, &second_slot);
}

// Writes four (x, y) float pairs, 8 bytes apart, at element a1 .. a1 + 3 of the table at +table_offset of the 12-byte entry picked by
// bit `bit` of the word at self+0x140 (self + 12 * bit). Element a1 gets y0 (f13) and x0 (f12); a1+1 gets y0 and x0 + f14; a1+2 gets
// x0 + f14 and y0 + f15; a1+3 gets y0 + f15 and x0 (f0). Every float add is `+ 0.0` where the asm adds f0 (keeps -0.0 as the asm does).
u32 write_four_pairs(Game &game, u32 self, u32 index, float x0, float y0, float width, float height, unsigned bit, u32 table_offset) {
    u32 result = 0u;
    const float zero = 0.0f;
    const auto selector = [&]() { return (word(game, self + 0x140u) >> bit) & 1u; };
    const auto pair_at = [&](u32 element) { return word(game, self + 12u * selector() + table_offset) + 8u * element; };
    const float x1 = x0 + width;
    const float y1 = y0 + height;
    put_float(game, pair_at(index) + 4u, y0 + zero);
    put_float(game, pair_at(index), x0 + zero);
    put_float(game, pair_at(index + 1u) + 4u, y0 + zero);
    put_float(game, pair_at(index + 1u), x1);
    put_float(game, pair_at(index + 2u), x1);
    put_float(game, pair_at(index + 2u) + 4u, y1);
    put_float(game, pair_at(index + 3u) + 4u, y1);
    put_float(game, pair_at(index + 3u), x0 + zero);
    result = pair_at(index + 3u);
    self + 12u * selector();
    return result;
}

// Writes four (x, y) float pairs, 8 bytes apart, at element a1 .. a1 + 3 of the table at +table_offset of the 12-byte entry picked by
// bit `bit` of the word at self+0x140 (self + 12 * bit). Element a1 gets y0 (f13) and x0 (f12); a1+1 gets y0 and x0 + f14; a1+2 gets
// x0 + f14 and y0 + f15; a1+3 gets y0 + f15 and x0 (f0). Every float add is `+ 0.0` where the asm adds f0 (keeps -0.0 as the asm does).
void write_four_pairs_void(Game &game, u32 self, u32 index, float x0, float y0, float marker, float height, unsigned bit, u32 table_offset) {
    const float zero = 0.0f;
    const auto selector = [&]() { return (word(game, self + 0x140u) >> bit) & 1u; };
    const auto pair_at = [&](u32 element) { return word(game, self + 12u * selector() + table_offset) + 8u * element; };
    const float x1 = x0 + marker;
    const float y1 = y0 + height;
    put_float(game, pair_at(index) + 4u, y0 + zero);
    put_float(game, pair_at(index), x0 + zero);
    put_float(game, pair_at(index + 1u) + 4u, y0 + zero);
    put_float(game, pair_at(index + 1u), x1);
    put_float(game, pair_at(index + 2u), x1);
    put_float(game, pair_at(index + 2u) + 4u, y1);
    put_float(game, pair_at(index + 3u) + 4u, y1);
    put_float(game, pair_at(index + 3u), x0 + zero);
    (void)(pair_at(index + 3u));
    self + 12u * selector();
}

} // namespace

GT_FUNCTION(0x088299A4u, MOrganizer_dumpReplayHeaderInfo, Void, (Game &game, u32, u32 handle_source, u32 count, u32 source)) {
    apply_object_field(game, handle_source, count, source);
}

GT_FUNCTION(0x0899AD34u, mScrollArea_scale_rectangle, Void, (Game &game, Ptr<Object_0899AD34> self, float position_scale, float size_scale)) {
    scale_rectangle_void(game, self, position_scale, size_scale, 0x0899A9E4u, 0x0899AC9Cu);
}

// 0x089DADCC: the table at +0xEC of the entry picked by bit 7 of self+0x140; see write_four_pairs.
GT_FUNCTION(0x089DADCCu, set_vertex_quad, Void, (Game &game, Ptr<Object_089DADCC> self, u32 index, float x0, float y0, float marker, float height)) {
    write_four_pairs_void(game, self, index, x0, y0, marker, height, 7u, 0xECu);
}

// 0x089DAFA4: the same with bit 8 and the table at +0x104.
GT_FUNCTION(0x089DAFA4u, set_texcoord_quad, Word, (Game &game, Ptr<Object_089DADCC> self, u32 index, float x0, float y0, float width, float height)) {
    return write_four_pairs(game, self, index, x0, y0, width, height, 8u, 0x104u);
}

GT_FUNCTION(0x08A0D584u, mBox_scale_rectangle, Word, (Game &game, Ptr<Object_0899AD34> self, float position_scale, float size_scale)) {
    return scale_rectangle(game, self, position_scale, size_scale, 0x08A0D048u, 0x08A0D51Cu);
}

} // namespace gt::game
