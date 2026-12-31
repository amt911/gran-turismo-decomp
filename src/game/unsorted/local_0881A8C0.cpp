// Functions that share the helpers of this file.
#include "gt/types/0881.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0898.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08AE.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

void init_list_head(Game &game, u32 self) {
    const u32 link = self + 0xCu;
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put(game, self + 0x18u, link);
    put(game, self + 0x1Cu, 0u);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, link);
}
void build_slot_table(Game &game, u32 self, u32 first, u32 slots, u32 count_word) {
    put(game, self + 0xCu, 0u);
    put(game, self, slots);
    put(game, self + 4u, count_word);
    put(game, self + 8u, 0u);
    const s32 count = static_cast<s32>(count_word);
    if (count <= 0) return;
    u32 slot = slots;
    u32 record = first;
    for (s32 i = 0; i < count; ++i) {
        put(game, slot, record);
        slot += 4u;
        record += 48u;
    }
}

} // namespace

// The low nibble of byte (offset + 2) of the record 0x0881A840 returns for the arguments it passes on.
GT_FUNCTION(0x0881A8C0u, get_color_owned_count, Word, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 offset)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0881A8C0_record> record = get_car_record(game, first, second, third, fourth);
    return record->color_counts[offset] & 0xFu;
}

// With a child at this + 0x18, tail-calls 0x0893AD80(child) with the same output pointers; without one, writes zero
// to the word and four floats given.
GT_FUNCTION(0x088A3D88u, get_value_limit_ratio_2, Float, (Game &game, Ptr<Object_088A3D88> self, Ptr<float> out_word, Ptr<float> out_f1, Ptr<float> out_f2, Ptr<float> out_f3,
                                                Ptr<float> out_f4)) {
    const Ptr<Object_0893AD80> child = self->f18;
    if (child != 0u) return get_value_limit_ratio(game, child, out_word, pointer_cast<Object_0893AD80_2>(out_f1), pointer_cast<Object_0893AD80_3>(out_f2), out_f3, out_f4);
    *out_word = 0.0f;
    *out_f1 = 0.0f;
    *out_f2 = 0.0f;
    *out_f3 = 0.0f;
    *out_f4 = 0.0f;
    return 0.0f;
}

// Runs 0x0896275C on *self and then tail-calls 0x0896275C on *self + 0x10.
GT_FUNCTION(0x088AA698u, destroy_both_members, Void, (Game &game, Ptr<Object_088AA698> self)) {
    GT_FRAME(0x10u);
    destroy_two_shared_pointer_members(game, pointer_cast<Object_088D8B20_1>(self->owner));
    const u32 second = self->owner + 0x10u;
    frame.close();
    destroy_two_shared_pointer_members(game, second);
}

// Sets up a list head in self (a null pair at +0/+4, empty links at +0xC..+0x1C, the loop head at +0x14) and
// tail-calls 0x08B28D34 on self + 0x20.
GT_FUNCTION(0x088B07B8u, init_list_and_lock, Void, (Game &game, Ptr<Object_088B07B8> self)) {
    init_list_head(game, self);
    RecursiveLock_reset(game, address_of(self->lock));
}

// Same list-head setup as 0x088B07B8 and the same tail call on self + 0x20.
GT_FUNCTION(0x088B07E8u, init_list_and_lock_2, Word, (Game &game, Ptr<Object_088B07B8> self)) {
    init_list_head(game, self);
    return RecursiveLock_reset(game, address_of(self->lock));
}

// Bounds-checks index against the signed +8 count and index >= 0, then returns the low word of the accumulator
// (hi:lo) + index * word(object+0xC), with lo seeded from word(object+0x10); v0 = 0 when out of range.
GT_FUNCTION(0x0893A0D0u, get_checked_strided_element_address, Word, (Game &game, Ptr<Object_08939F4C> object, u32 index_word)) {
    const s32 index = static_cast<s32>(index_word);
    if (index < 0 || index >= static_cast<s32>(object->entry_count)) return 0u;
    const u32 stride = object->entry_stride;
    const u32 low = object->key_low;
    return low + static_cast<u32>(index) * stride;
}

// Float helper: scales angle by 2*pi, squares radius, multiplies factor by the scaled angle and then angle by that
// product, divides by the squared radius and stores the results to *out_angle and *out_ratio.
GT_FUNCTION(0x0895EDD8u, compute_angle_and_ratio, Void, (Game &game, Ptr<float> out_ratio, Ptr<float> out_angle, float factor, float radius,
                                               float angle)) {
    const float turned = psp_mul(angle, float_of(0x40C90FDBu));
    const float radius_sq = psp_mul(radius, radius);
    const float product = psp_mul(turned, factor);
    const float result = psp_mul(turned, product);
    *out_angle = result;
    *out_ratio = result / radius_sq;
}

// build_slot_table_3 with other constants:
GT_FUNCTION(0x08961024u, build_slot_table_2, Void, (Game &game, Ptr<Object_08961024> self, u32 first, Ptr<u32> slots, u32 count_word)) {
    build_slot_table(game, self, first, slots, count_word);
}

// build_slot_table_3(this, first, slots, count): a table of `count` slots pointing at 48-byte records.
GT_FUNCTION(0x08961058u, build_slot_table_3, Void, (Game &game, Ptr<Object_08961024> self, u32 first, Ptr<u32> slots, u32 count_word)) {
    build_slot_table(game, self, first, slots, count_word);
}

// Walks the circular list from the header's first word (a node equal to the header ends it) comparing wanted with
// each node's word +8; a match is tail-called in 0x08BDFFD0 with the node as its second argument.
GT_FUNCTION(0x08961374u, remove_node_by_value, Void, (Game &game, Ptr<Object_08961374> header, u32 wanted)) {
    Ptr<Object_08BDFFD0_1> node = header->head;
    while (node != header) {
        const u32 value = node->f8;
        if (wanted == value) {
            destroy_and_free_node(game, header, node);
            return;
        }
        node = node->next;
    }
}

// Tail-calls 0x08995064 on the object with floats built from its integer and float fields at +0x4A8, +0x4B8 and +0x4AC.
GT_FUNCTION(0x0898D9C0u, update_fade_window, Void, (Game &game, Ptr<Object_0898D9C0> self)) {
    const float first = static_cast<float>(self->f4A8);
    const float third = self->f4B8;
    const float second = static_cast<float>(self->f4AC);
    set_adjustment_fade_window(game, self, first - third - second, second, first, 0.0f);
}

// Bounds-checks index against the signed +0x154 field and low against the +0x158 field, then returns the low
// word of the accumulator (hi:lo) + index * word(object+0x158) with lo seeded from low; -1 when either fails.
GT_FUNCTION(0x089E4DE0u, get_cell_index, Word, (Game &game, Ptr<mIconBox> object, u32 index_word, u32 low)) {
    const s32 index = static_cast<s32>(index_word);
    if (index < static_cast<s32>(object->column_count)) {
        const u32 stride = object->row_count;
        if (static_cast<s32>(low) < static_cast<s32>(stride)) return low + static_cast<u32>(index) * stride;
    }
    return 0xFFFFFFFFu;
}

// Returns the object address plus 0x20A0 plus (word at +0x2094 + addend) / (word at +0x2098), the unsigned remainder.
GT_FUNCTION(0x08AECFE4u, get_ring_read_address, Word, (Game &game, Ptr<Object_08AECF9C> object, u32 addend)) {
    const u32 divisor = object->ring_size;
    if (divisor == 0u) return 0u;
    const u32 offset = object->read_position + addend;
    return object + static_cast<u32>(remainder(signed_of(offset), signed_of(divisor))) + 0x20A0u;
}

// Returns the 64-bit result of 0x08B2DF58 plus 0x7E90.
GT_FUNCTION(0x08B2E030u, get_time_plus_nine_hours, DoubleWord, (Game &game)) {
    GT_FRAME(0x10u);
    const u64 result = get_current_time_seconds(game);
    const u64 sum = result + 0x7E90u;
    return pair(static_cast<u32>(sum), static_cast<u32>(sum >> 32));
}

} // namespace gt::game
