// Functions that share the helpers of this file.
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08A9.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Builds a temporary value object on the stack from `value`, assigns it to `self`, destroys the temporary and returns `self`.
u32 assign_built(Game &game, u32 self, void (*build)(Game &, u32, u32), u32 value) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    build(game, address_of(local_0), value);
    Holder_copy_3(game, self, &local_0);
    gt_core_holder_destroy(game, &local_0);
    return self;
}

} // namespace

// Releases the child object and resets the three queues and the bit set of the object.
GT_FUNCTION(0x088B1A90u, release_child_and_reset, Word, (Game &game, Ptr<Object_088B16E0> self)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_08BB0C78_2, local_0, 0u);
    const Ptr<Object_088B1A90_child> child = word(game, self + 0x330u);
    if (child != 0u) {
        const Ptr<Object_088B1A90_table> table = child->method_table;
        const u32 method = table->f2C;
        low_word_before(game, table);
        high_word_before(game, method);
        call_address(game, method, {child});
        put(game, self + 0x330u, 0u);
    }
    func_088B40F8(game, address_of(self->settings_buffer));
    const u32 count = self->element_pool.count;
    const Ptr<Object_088B4740> items = pointer_cast<Object_088B4740>(self->element_pool.elements);
    put(game, frame.at(0x4u), 0x088B4638u);
    put(game, frame.at(0x8u), 0u);
    low_word_before(game, 0x088B4638u);
    const u64 end = call_method_on_each_block(game, items, items + (count << 10u), frame.at(0x4u));
    const u32 low = static_cast<u32>(end);
    const u32 high = static_cast<u32>(end >> 32u);
    const u32 pointer_count = self->pointer_list.size;
    const Ptr<Object_08BB0C98_1> pointers = self->pointer_list.f0;
    put(game, frame.at(0xCu), low);
    put(game, frame.at(0x10u), high);
    put(game, frame.at(0x20u), low);
    put(game, frame.at(0x24u), high);
    local_0.f0 = 0u;
    clear_pool_pointer_array(game, address_of(pointers->pointers[0u]), pointers + (pointer_count << 2u), &local_0);
    const u32 bits = self->bitmap.f4;
    const Ptr<Object_08BB0C98_1> first = self->pointer_list.f0;
    const Ptr<Object_088B1A90_map> map = pointer_cast<Object_088B1A90_map>(self->bitmap.slots);
    self->list_head = first;
    const u64 cleared = gt_libc_memset(game, pointer_cast<u8>(map), 0u, ((bits + 0x1Fu) >> 5u) << 2u);
    put8(game, self + 0x328u, 0u);
    self->element = 0u;
    self->fC = 0u;
    return static_cast<u32>(cleared);
}

// Builds on the stack an identity matrix with the position of `source` in its last row and gives it to the camera at
// object + 0x10, then passes it source[4], source[3] and source[5].
GT_FUNCTION(0x08922DF4u, set_camera_from_pose, Word, (Game &game, Ptr<Object_08922DF4> object, Ptr<Object_08922DF4_1> source)) {
    GT_FRAME(0x50u);
    const u32 camera = object + 0x10u;
    const u32 matrix = frame.at(0u);
    const float x = source->position_x;
    const float y = source->position_y;
    const float z = source->position_z;
    put_float(game, matrix + 0x30u, x);
    put_float(game, matrix + 0x34u, y);
    put_float(game, matrix + 0x38u, z);
    put_float(game, matrix + 0x3Cu, 1.0f);
    put_float(game, matrix, 1.0f);
    put_float(game, matrix + 0x14u, 1.0f);
    put_float(game, matrix + 0x28u, 1.0f);
    put(game, matrix + 0x10u, 0u);
    put(game, matrix + 0x20u, 0u);
    put(game, matrix + 4u, 0u);
    put(game, matrix + 0x24u, 0u);
    put(game, matrix + 8u, 0u);
    put(game, matrix + 0x18u, 0u);
    put(game, matrix + 0xCu, 0u);
    put(game, matrix + 0x1Cu, 0u);
    put(game, matrix + 0x2Cu, 0u);
    func_08B4E9D4(game, camera, matrix);
    rotate_about_y(game, camera, source->f10);
    rotate_about_x(game, camera, source->fC);
    return rotate_about_z(game, camera, source->f14);
}

// Assigns to `self` the value built from the member at +0x14 of `source`; returns `self`.
GT_FUNCTION(0x08A6D334u, hString_copy_of_value, Word, (Game &game, Ptr<hString> self, u32 source)) {
    return assign_built(game, self, with_words<StringObject_make>, source + 0x14u);
}

// Assigns to `self` a boolean object built from the byte at +0x14 of `source`; returns `self`.
GT_FUNCTION(0x08A97B40u, hBool_copy_of_value, Word, (Game &game, Ptr<hBool> self, Ptr<Object_08A97B40_1> source)) {
    return assign_built(game, self, adhoc_new_bool_object, source->f14 != 0u ? 1u : 0u);
}

// Assigns to `self` a boolean object built from the low byte of `value`.
GT_FUNCTION(0x08AA20B0u, assign_bool_object, Void, (Game &game, u32 self, u32 value)) {
    assign_built(game, self, adhoc_new_bool_object, value & 0xFFu);
}

// Returns a pair of words: from a table for index < 0x18, otherwise the pair of the globals advanced `index` times.
GT_FUNCTION(0x08B821A4u, get_power_of_ten, DoubleWord, (Game &game, u32 index)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(index) < 0x18) {
        const Ptr<Object_08B821A4_entry> entry = data_power_of_ten_entries + (index << 3u);
        const u32 low = entry->low;
        return pair(low, entry->high);
    }
    u32 low = g_power_of_ten_low;
    u32 high = g_power_of_ten_high;
    const u32 key_low = g_pow10_key_low;
    const u32 key_high = g_pow10_key_high;
    for (u32 i = 0u; i != index; ++i) {
        const u64 next = multiply_doubles(game, low, high, key_low, key_high);
        low = static_cast<u32>(next);
        high = static_cast<u32>(next >> 32u);
    }
    return pair(low, high);
}

} // namespace gt::game
