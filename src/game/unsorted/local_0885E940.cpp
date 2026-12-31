// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089E.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/08AA.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Ten steps on word(self)[0x5AC], then ends in 0x08866FA8.
GT_FUNCTION(0x0885E940u, reset_on_course_exit, Void, (Game &game, Ptr<Object_0885E940> self)) {
    GT_FRAME(0x10u);
    set_flag_if_state_holds(game, self->f0->f5AC);
    get_driving_line_disp_flags(game);
    reset_all_record_tables(game);
    get_forwarded_static_instance(game);
    func_088C9780(game);
    get_static_zero_flag_instance(game);
    func_08916194(game);
    func_088C7F64(game);
    func_088C78B4(game);
    func_08B1C47C(game);
    frame.close();
    func_08866FA8(game);
}

// Stores `angle` at +0x94 of the object self[0xC], then writes to its +0x90 the second float of a vector from 0x08A517B4 after 0x08B4A6A0
// (factor 57.2958).
GT_FUNCTION(0x08870870u, set_angle_and_store_euler_degrees, Void, (Game &game, Ptr<Object_08870870> self, float angle)) {
    GT_FRAME(0x30u);
    self->fC->f94 = angle;
    extract_euler_angles(game, frame.at(0x10u), address_of(self->fC->f0), 3u);
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x10u + offset)));
    scale_vector4(game, frame.at(0u), float_of(0x42652EE0u));
    const Ptr<Object_08870870_object> object = self->fC;
    object->frame_word = word(game, frame.at(4u));
}

// When flag 0x200 of the word at self+0x60 is set: stores the result of 0x08A0F8C8(self) at self+0x78, then runs 0x089C1A1C with
// (self+0x80, 1.0f) if the byte at self+0xC8 is set, else with (self+0x90, the float at self+0xA0). Returns 0 when the flag is clear.
GT_FUNCTION(0x089C1E34u, mMoveActor_refresh_state_box, Word, (Game &game, Ptr<mMoveActor> self)) {
    const u32 flags = self->flags & 0x200u;
    if (flags == 0u) return flags;
    GT_FRAME(0x10u);
    const u32 value = query_first_unflagged_object(game, pointer_cast<Object_08A0F8C8>(self));
    const bool from_offset = self->use_offset != 0u;
    self->target_object = value;
    const Ptr<Object_089C1A1C_1> source = from_offset ? address_of(self->base_box) : address_of(self->scaled_box);
    const float amount = from_offset ? 1.0f : float(self->factor);
    frame.close();
    return set_box_and_reset_state(game, self, source, amount);
}

// Base step, then scales the pair at self+0x26C by the factors and adds 0.5. Returns what the base step returned.
GT_FUNCTION(0x089F17ECu, mFrameImageFace_scale_bounds_and_padding, Word, (Game &game, Ptr<Object_089E1C90> self, float scale_x, float scale_y)) {
    GT_FRAME(0x20u);
    const u32 left = mWidget_scale_bounds_and_padding(game, pointer_cast<Object_08808D54>(self), scale_x, scale_y);
    const float x = float_at(game, self + 0x26Cu);
    const float y = float_at(game, self + 0x270u);
    put_float(game, self + 0x26Cu, psp_mul(scale_x, x) + 0.5f);
    put_float(game, self + 0x270u, psp_mul(scale_y, y) + 0.5f);
    return left;
}

// Calls virtual +0x58 of the object *holder (assert when null), builds a temporary holder from its 64-bit result, assigns it to
// `self` and destroys the temporary.
GT_FUNCTION(0x08AA2244u, convert_to_double_value, Void, (Game &game, u32 self, Ptr<Object_08A8ADC0_1> holder)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A8ADC0_object> object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AA2244_table> table = object->f0;
    const u32 method = table->method;
    low_word_before(game, table);  // an empty method hands this back as its result
    const GuestResult result = call_address(game, method, {object, method});
    GT_LOCAL(u32, slot, 0u);
    construct_double_holder_in_place(game, &slot, holder, result.v0, result.v1);
    Holder_copy_3(game, self, &slot);
    gt_core_holder_destroy(game, &slot);
}

} // namespace gt::game
