// Functions that share the helpers of this file.
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls `first` on the two values inside a 0x10-byte frame, which is given back before the caller goes on with the result.
u32 first_result(Game &game, auto first, u32 left, u32 right) {
    GT_FRAME(0x10u);
    return first(game, left, right);
}

} // namespace

// Stores at self+0xA8 (64 bits) the value of get_time_milliseconds(self) plus `rate` * 1000 and `extra` * 1000 in the high word, as the original
// mixes them. A negative `extra` takes both rate and extra from self+0xA0 / +0xA4.
GT_FUNCTION(0x088DA0CCu, set_deadline_after_seconds, Void, (Game &game, Ptr<Object_08865F04_2> self, u32, u32 rate, u32 extra)) {
    GT_FRAME(0x10u);
    if (static_cast<s32>(extra) < 0) {
        rate = self->time_scale;
        extra = self->deadline_extra;
    }
    const u64 base = get_time_milliseconds(game, self);
    const u32 base_low = static_cast<u32>(base);
    const u32 base_high = static_cast<u32>(base >> 32);
    const u64 product = static_cast<u64>(rate) * 1000u;
    const u32 low = base_low + static_cast<u32>(product);
    const u32 carry = low < base_low ? 1u : 0u;
    const u32 upper = static_cast<u32>(product >> 32) + extra * 1000u;
    self->deadline_low = low;
    self->deadline_high = base_high + upper + carry;
}

// Passes the result of get_entry_data(first, second) on to copy_record_to_buffer with `dest`.
GT_FUNCTION(0x088DF1F4u, copy_entry_data_to_buffer, Word, (Game &game, u32 first, u32 second, Ptr<Object_088A220C_2> dest)) {
    const Ptr<Object_088D176C> source = first_result(game, with_words<get_entry_data>, first, second);
    return copy_record_to_buffer(game, source, dest);
}

// Passes the result of get_entry_member_14ac(first, second) on to unpack_byte_record with `source` and 1.
GT_FUNCTION(0x0894D9A0u, unpack_entry_byte_record, Void, (Game &game, Ptr<World> first, u32 second, Ptr<u8> source)) {
    const Ptr<Object_08945630> record = first_result(game, with_words<get_entry_member_14ac>, first, second);
    unpack_byte_record(game, record, source, 1u);
}

// Destroys `object`: sets its vtable 0x08CD5618, destroys and releases the range at +0x3C, clears the tree at +0x24 and runs the base.
GT_FUNCTION(0x08AAEAACu, destroy_element_range_and_tree, Word, (Game &game, Ptr<Object_08AAE288> object)) {
    GT_FRAME(0x20u);
    object->method_table = methods_08CD5618;
    destroy_element_holders(game, object->elements.f0, object->elements.count, frame.at(0u));
    const u32 begin = object->elements.f0;
    if (begin != 0u) free_memory(game, begin);
    destroy_class_list_subtree(game, address_of(object->tree), object->tree.subtree);
    return destroy_buffer_symbol_owned(game, pointer_cast<Object_08AAE250>(object));
}

// calloc(count, size) retried until it succeeds; after the first failure add_to_locked_counter(1) is called once, and undone with -1.
GT_FUNCTION(0x08B2B55Cu, allocate_zeroed_with_retry, Word, (Game &game, u32 count, u32 size)) {
    GT_FRAME(0x20u);
    bool raised = false;
    u32 block = 0u;
    while ((block = gt_libc_calloc(game, count, size)) == 0u) {
        delay_briefly(game);
        if (!raised) {
            add_to_locked_counter(game, 1u);
            raised = true;
        }
    }
    if (raised) add_to_locked_counter(game, 0xFFFFFFFFu);
    return block;
}

// For each pointer in [first, last): unless pointer-0xC is 0x08D75298, adds -1 through exchange_and_add(pointer-4) and, when the answer
// is not positive, calls free_memory_3(pointer-0xC).
GT_FUNCTION(0x08B9688Cu, release_string_range, Void, (Game &game, Ptr<u32> first, Ptr<Object_088B0AA0> last)) {
    GT_FRAME(0x30u);
    for (Ptr<u32> entry = first; entry != last; ++entry) {
        const u32 text = *entry;
        const u32 object = text - 0xCu;
        if (object == data_shared_empty_cell) continue;
        if (static_cast<s32>(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) free_memory_3(game, object);
    }
}

// Asks the virtual at +0x108 of `self` to fill two bytes of the frame. When it answers 2, they are packed into a sign-extended 16-bit
// value (byte order swapped when self+0x24 is non-zero); otherwise 0. The high word is what the original leaves in v1.
GT_FUNCTION(0x08C39B30u, read_int16, DoubleWord, (Game &game, Ptr<Object_08AB5F38> self)) {
    GT_FRAME(0x20u);
    const u32 scratch = frame.at(0u);
    const u32 answer = call_virtual(game, self, 0x108u, {self, scratch, 2u}).v0;
    if (answer != 2u) return pair(0u, 2u);
    const u32 reversed = self->is_reversed;
    u32 packed = 0u;
    for (u32 index = 0u; index < 2u; ++index) {
        const u32 byte = u8_at(game, scratch + index);
        const u32 slot = reversed == 0u ? index : 1u - index;
        packed = static_cast<u32>(static_cast<s32>(static_cast<s16>(packed | (byte << (slot * 8u)))));
    }
    return pair(packed, reversed == 0u ? 8u : 0u);
}

} // namespace gt::game
