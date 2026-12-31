// Functions that share the helpers of this file.
#include "gt/globals/08C9F.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0895.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Under the lock `key`, gives the node at self + offset when it exists and its word at +4 is not zero, else 0.
u32 keyed_node(Game &game, u32 self, u32 key, u32 offset) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, key);
    const u32 node = word(game, self + offset);
    u32 result = 0u;
    if (node != 0u && word(game, node + 4u) != 0u) result = node;
    gt_libc_page_heap_heap_unlock(game, key);
    return result;
}

} // namespace

// Constructor: stores the table 0x08CC67E8, builds the member at +0x28 and clears the fields (+8 is -1). Returns -1.
GT_FUNCTION(0x089384F8u, Class_08CC67E8_construct, Word, (Game &game, Ptr<Object_089382B0> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC67E8;
    Class_08CC6808_construct_2(game, address_of(self->f28));
    self->records = 0xFFFFFFFFu;
    self->resource_base = 0u;
    self->f4 = 0u;
    for (u32 offset = 0xCu; offset <= 0x20u; offset += 4u) put(game, self + offset, 0u);
    return 0xFFFFFFFFu;
}

// Blends the records of `index` (+0x48 of func_089551B0's, +0xCC of get_indexed_state_member's) by the progress of func_089559C4 plus `offset`,
// and hands the owner's +0x520 and the blend to get_row_value_minus of the object at +0xC.
GT_FUNCTION(0x08956650u, get_interpolated_row_value, Float, (Game &game, Ptr<Car> self, u32 index, float offset)) {
    GT_FRAME(0x20u);
    const float progress = func_089559C4(game, self) + offset;
    const Ptr<CarRecord> target = self->record;
    const Ptr<Object_08956650_record> record = func_089551B0(game, self);
    const float far_value = record->far_values[index];
    const float near_value = Ptr<Object_08956650_given>(get_indexed_state_member(game, self, index))->fCC;
    const float near_part = psp_mul(near_value, 1.0f - progress);
    const float blended = psp_mul(progress, far_value) + near_part;
    const float owner_value = self->state->steering_angle;
    frame.close();
    return get_row_value_minus(game, target, index, owner_value, blended);
}

// The node at +0x144 of `self`, read under the lock 0x08CF442C.
GT_FUNCTION(0x0899360Cu, get_node, Word, (Game &game, u32 self)) {
    return keyed_node(game, self, &g_scrollbar_node_mutex, 0x144u);
}

// The node at +0x138 of `self`, read under the lock 0x08CF45FC.
GT_FUNCTION(0x08999970u, get_held_object_locked, Word, (Game &game, u32 self)) {
    return keyed_node(game, self, &g_scroll_box_object_mutex, 0x138u);
}

// std::string-style append of `count` copies of `character`: `self`->+0 is the data pointer, the word at -0xC of it its capacity.
// A count over 0x3FFFFFFC raises the length error; an exact fit does nothing.
GT_FUNCTION(0x08B99E48u, resize_with_character, Void, (Game &game, Ptr<u32> self, u32 count, u32 character)) {
    GT_FRAME(0x10u);
    const u32 capacity = word(game, *self - 0xCu);
    if (count > 0x3FFFFFFCu) throw_length_error(game, text_08C9FFE4);
    if (capacity < count) {
        const u32 signed_character = static_cast<u32>(static_cast<s32>(static_cast<s8>(character)));
        frame.close();
        append_repeated_char_2(game, self, count - capacity, signed_character);
        return;
    }
    if (capacity > count) {
        frame.close();
        resize_string_gap(game, pointer_cast<Object_08B943A0>(self), count, capacity - count, 0u);
    }
}

} // namespace gt::game
