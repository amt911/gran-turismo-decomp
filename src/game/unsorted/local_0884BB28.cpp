// Functions that share the helpers of this file.
#include "gt/globals/08CCB.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/transforms.hpp"


namespace gt::game {

using namespace structured;

// Online hash code of a race parameter: builds a temporary from source, looks up its object (asserting when null),
// converts it to a 64-bit value and stores that in a slot, then releases both temporaries and returns the last
// release's result. The source word and the slot object are passed on.
GT_FUNCTION(0x0884BB28u, MRaceParameter_getHashCodeForOnline, Word, (Game &game, u32 destination, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, temporary, 0u);
    GT_LOCAL(u32, slot, 4u);
    mRaceParameter_holder_from(game, &temporary, source);
    const u32 object = temporary;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult found = call_address(game, 0x08846E50u, {object});
    const u64 value = func_088D4810(game, found.v0);
    const u32 low = static_cast<u32>(value);
    const u32 high = static_cast<u32>(value >> 32);
    adhoc_new_long_object(game, &slot, found.a1, low, high);
    if (destination != address_of(slot)) gt_core_holder_reset(game, destination, slot);
    gt_core_holder_destroy(game, &slot);
    return gt_core_holder_destroy(game, &temporary);
}

// Destroys the object at self: frees the blocks at +0xC and +8 (when set, clearing +4 first and the slot after), then
// calls the vtable slot +0 of each 0x440-byte element of the array at +0x10 from the last to the first and frees the
// array block (array - 4); +0x10 becomes 0.
GT_FUNCTION(0x088AF1D0u, Class_08CC2F18_destroy, Void, (Game &game, Ptr<Object_088AF0F8> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088ABCA8_1> first_block = self->pose_array;
    self->element_count = 0u;
    if (first_block != 0u) {
        operator_delete_array(game, first_block);
        self->pose_array = 0u;
    }
    const Ptr<u32> second_block = self->element_pointers;
    if (second_block != 0u) {
        operator_delete_array(game, second_block);
        self->element_pointers = 0u;
    }
    const Ptr<Object_088AB42C> array = self->record_array;
    if (array == 0u) return;
    const u32 count = word(game, array - 4u);
    const Ptr<Object_088AB42C> end = array + count * 0x440u;
    u32 element = end;
    if (array != end) {
        for (;;) {
            element -= 0x440u;
            call_virtual(game, element, 0u, {element});
            if (self->record_array == element) break;
        }
    }
    operator_delete_array(game, element - 4u);
    self->record_array = 0u;
}

// Checks the record with is_entry_vehicle_with_flag(self, record, fourth); when that answers nonzero, releases the string at
// record + 0x5C8 and tail-calls set_mode_and_apply(self->field_1E0, 0); otherwise copies 0x1D0 bytes from the table's
// +0x10 to self + 0x10, clears the byte at record + 0x1FC5 when it is 1 and returns 1.
GT_FUNCTION(0x08920470u, Class_08CC6020_check_record_and_copy_table, Word, (Game &game, Ptr<Object_08920470> self, Ptr<Object_08865F04_2> record, u32, u32 fourth)) {
    GT_FRAME(0x10u);
    if (is_entry_vehicle_with_flag(game, self, record, fourth) != 0u) {
        set_flags_and_record_list(game, record->observer, 0u, 0u, 0u);
        frame.close();
        return set_mode_and_apply(game, self->f1E0, 0u);
    }
    const Ptr<Object_0891FC34_3> holder = self->f1E0;
    const Ptr<Object_0891FC34_3> table = holder->previous_entry;
    const u32 end = table + 0x1E0u;
    Ptr<Object_08BDCDC4_result> from = address_of(table->area);
    Ptr<Object_08920470_to> to = address_of(self->f10);
    do {
        const u32 w0 = from->f0;
        const u32 w1 = from->f4;
        const u32 w2 = from->f8;
        const u32 w3 = from->fC;
        to->f0 = w0;
        to->f4 = w1;
        to->f8 = w2;
        to->fC = w3;
        ++from;
        ++to;
    } while (from != end);
    const u32 flag = holder->pending_flag;
    if (flag == 1u) holder->pending_flag = 0u;
    return 1u;
}

// Constructor of self: vtable 0x08CCB980, zeroed fields, sub-objects built at +0x20, +0x24, +0x3C, +0x4C and +0x54
// and the byte at +0x58 copied from 0x08CFF20C; ends with a tail call reserve_thread_scope_vector(self+0x24, 0xA).
GT_FUNCTION(0x08A629FCu, hThread_construct, Void, (Game &game, Ptr<hThread> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08C22DDC> sub = address_of(self->f24);
    SlotObject_construct(game, pointer_cast<Object_08A76ACC>(self));
    self->method_table = methods_of_hThread;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    self->current_thread = get_current_thread_object(game);
    sub->end = 0u;
    sub->capacity = 0u;
    sub->begin = 0u;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f38 = 0u;
    self->group = create_with_groups(game, 0u, 0u, 0u, 1u);
    self->f40 = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    Holder_make_empty(game, self + 0x4Cu);
    self->f50 = 0u;
    gt_core_holder_copy_2(game, self + 0x54u, &g_empty_holder);
    put8(game, self + 0x58u, g_stack_depth_flag);
    frame.close();
    reserve_thread_scope_vector(game, sub, 0xAu);
}

// Sets the four float arguments (f12-f15) from the flag bit 4 at self+0xE2 (identity or swap), calls 0x08B5A838,
// 0x08B569A0, builds a 64-bit value from 0x08C45F08(self, self+0x20) into the frame records for 0x08C46184, runs
// 0x08B566BC on the record and finishes with 0x08B053E8(self->0xD8) and 0x08B56940.
GT_FUNCTION(0x08B05444u, draw_element_lines, Void, (Game &game, Ptr<Object_08AFD524> self)) {
    GT_FRAME(0x70u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const bool flagged = (self->flags & 4u) != 0u;
    render::set_colour_from(game, flagged ? 0.0f : 1.0f, flagged ? 1.0f : 0.0f, 0.0f, 1.0f);
    render::push_matrix(game);
    const u64 value = func_08C45F08(game, self, self + 0x20u);
    const Ptr<Vector4> low = static_cast<u32>(value);
    const Ptr<Vector3> high = static_cast<u32>(value >> 32);
    put(game, frame.at(0x50u), low);
    put(game, frame.at(0x54u), high);
    local_0 = low;
    local_4 = high;
    build_transform_matrix(game, frame.at(8u), low, high);
    render::multiply_matrix(game, frame.at(8u));
    draw_all_element_lines(game, self->collision_shape);
    render::pop_matrix(game);
}

} // namespace gt::game
