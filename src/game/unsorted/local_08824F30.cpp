// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"


namespace gt::game {

using namespace structured;

namespace {

// hModule_get_item / hMap_get_item(o, p) -> o: the virtual +0x9C of p, called with (o, p).
u32 virtual_of_second(Game &game, u32 first, u32 second) {
    GT_FRAME(0x10u);
    (void)call_virtual(game, second, 0x9Cu, {first, second});
    return first;
}

} // namespace

// Calls 0x08A76AB4(a0, 0x08CF6ED8), then tail-calls mRaceOperator_take_or_empty(a0, a1).
GT_FUNCTION(0x08824F30u, mRaceOperator_holder_from_2, Word, (Game &game, Ptr<u32> object, u32 argument)) {
    GT_FRAME(0x10u);
    (void)Holder_copy(game, object, &g_empty_holder);
    frame.close();
    return mRaceOperator_take_or_empty(game, object, argument);
}

// When a1 >= 0 and 0x088D9F80 answers above a1 (signed) and the word at a0 + 0x14C is nonzero, tail-calls
// 0x088F8D58(that word, a1); otherwise returns 0.
GT_FUNCTION(0x088DA5F4u, find_selected_object_in_range, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 limit)) {
    GT_FRAME(0x10u);
    if (signed_of(limit) < 0) return 0u;
    const u32 result = func_088D9F80(game, self);
    if (signed_of(limit) < signed_of(result)) {
        const Ptr<Object_08865F04_2> target = word(game, self + 0x14Cu);
        if (target != 0u) {
            frame.close();
            return get_selected_slot_object(game, target, limit);
        }
    }
    return 0u;
}

// Calls 0x08A005C0(self, value); if value equals self->+0x120 it calls 0x0896A824(value, 1), 0x089663BC(self->+0x120, 1)
// and tail-calls 0x089662F8(self->+0x120, 1); otherwise returns self->+0x120.
GT_FUNCTION(0x0899261Cu, mScrolledWindow_request_child_layout, Word, (Game &game, Ptr<Object_08965BE0> self, Ptr<Object_0899261C_1> value)) {
    GT_FRAME(0x10u);
    mComposite_request_child_layout(game, self, value);
    const Ptr<Object_08808D54> current = self->current_child;
    if (value != current) return current;
    mWidget_set_packing(game, pointer_cast<Object_08808D54>(value), 1u);
    mWidget_set_pack_fill_x(game, self->current_child, 1u);
    frame.close();
    return mWidget_set_pack_fill_y(game, self->current_child, 1u);
}

// The point (s, t) of a 2D quad, written to a0: by s (f12) along the edges from corner 0 to 1 and from corner 3 to 2,
// then by t (f13) between those two points. a1 = the four corners, x and y each.
GT_FUNCTION(0x089A900Cu, interpolate_quad_point_2d, Void, (Game &game, u32 result, u32 corners, float s, float t)) {
    vfpu::move_to(game.ctx, bits_of(s), 0x03u);
    vfpu::load_scalar(game.rt, game.ctx, 0x01u, corners);
    vfpu::load_scalar(game.rt, game.ctx, 0x21u, corners + 4u);
    vfpu::load_scalar(game.rt, game.ctx, 0x02u, corners + 8u);
    vfpu::load_scalar(game.rt, game.ctx, 0x22u, corners + 0xCu);
    vfpu::load_scalar(game.rt, game.ctx, 0x41u, corners + 0x18u);
    vfpu::load_scalar(game.rt, game.ctx, 0x61u, corners + 0x1Cu);
    vfpu::load_scalar(game.rt, game.ctx, 0x42u, corners + 0x10u);
    vfpu::load_scalar(game.rt, game.ctx, 0x62u, corners + 0x14u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x00u, 0x02u, 0x01u, 4u);
    vfpu::scale(game.ctx, 0x00u, 0x00u, 0x03u, 4u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x01u, 0x01u, 0x00u, 4u);
    vfpu::move_to(game.ctx, bits_of(t), 0x03u);
    vfpu::binary(game.ctx, vfpu::Binary::Sub, 0x00u, 0x41u, 0x01u, 2u);
    vfpu::scale(game.ctx, 0x00u, 0x00u, 0x03u, 2u);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0x01u, 0x01u, 0x00u, 2u);
    vfpu::store_scalar(game.rt, game.ctx, 0x01u, result);
    vfpu::store_scalar(game.rt, game.ctx, 0x21u, result + 4u);
}

// Walks the box list at self+0x3C..0x40 back to its last 16-byte entry. When that box has a positive
// x extent and then a positive y extent, copies it to dest (four floats, when dest is not the box itself) and returns 1; else 0.
GT_FUNCTION(0x08A15534u, get_last_nonempty_box, Word, (Game &game, Ptr<Object_08A15534> self, Ptr<Vector4> dest)) {
    const Ptr<Object_08C15F9C> first = self->entry_list.begin;
    const u32 last = self->entry_list.end;
    const Ptr<Vector4> box = last - 0x10u;
    if (first == last) return 0u;
    const float x0 = box->x;
    const float x1 = box->z;
    if (!(0.0f < x1 - x0)) return 0u;
    const float y1 = box->w;
    const float y0 = box->y;
    if (!(0.0f < y1 - y0)) return 0u;
    if (box != dest) {
        dest->w = y1;
        dest->x = x0;
        dest->y = y0;
        dest->z = x1;
    }
    return 1u;
}

// Looks up 0x08ADB278(a0, 0x08C90EA4); while a1 is set and the found record's word +0x198 stays positive, calls
// 0x08AD96D8(a0, 0.0f) repeatedly.
GT_FUNCTION(0x08ADC27Cu, update_while_record_busy, Void, (Game &game, u32 object, u32 nonzero)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADC27C_found> found = get_live_record(game, object, text_08C90EA4);
    if (found == 0u) return;
    while (nonzero != 0u && static_cast<s32>(found->reference_count) > 0) {
        apply_changes_and_update_submodules(game, 0.0f);
    }
}

// hModule_get_item(o, p) -> o: calls p's virtual +0x9C with (o, p) and returns o.
GT_FUNCTION(0x08B851D0u, hModule_get_item, Word, (Game &game, u32 first, u32 second)) {
    return virtual_of_second(game, first, second);
}

// hMap_get_item(o, p) -> o: calls p's virtual +0x9C with (o, p) and returns o.
GT_FUNCTION(0x08B87514u, hMap_get_item, Word, (Game &game, Ptr<Object_08A80F84> first, u32 second)) {
    return virtual_of_second(game, first, second);
}

// Calls the virtual at +0x24 of a0 on the record at a1 (see call_record_virtual); v0 = its result,
// v1 = the low byte of its high result word placed in a frame slot and read back as a word.
GT_FUNCTION(0x08C59DE0u, func_08C59DE0, DoubleWord, (Game &game, Ptr<Object_08C59DE0> object, Ptr<Object_08C59DE0_1> record, u32 third, u32 fourth)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08C59DE0_table> table = object->method_table;
    const u32 tag = record->tag;
    const u32 record_word = record->f0;
    const u32 target = table->method;
    put8(game, frame.at(0xCu), tag);
    put(game, frame.at(8u), record_word);
    high_word_before(game, tag);
    const u32 signed_fourth = static_cast<u32>(static_cast<s32>(static_cast<s8>(fourth)));
    const GuestResult result = call_pointer(game, target, {object, frame.at(8u), third, signed_fourth});
    put8(game, frame.at(4u), result.v1 & 0xFFu);
    return pair(result.v0, word(game, frame.at(4u)));
}

} // namespace gt::game
