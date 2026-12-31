// Structured rewrites of functions from 08BDE2F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08D74.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDE2F0 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08BDE2F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BDE2F0;

// Stores the float argument f12 at frame+0 and calls 0x0896A9C4(a0, 0, 0, frame+0, 0); returns what the call leaves.
GT_FUNCTION(0x08BE96B0u, mWidget_set_w, Void, (Game &game, u32 object, float value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    local_0 = value;
    set_bounds_2(game, object, 0u, 0u, &local_0, 0u);
}

// Calls two functions picked from the pairs at self +0x14/+0x18 and +0x1C/+0x20 (an odd member holds a table offset; the
// second call gets the first answer), then builds a holder from the result, assigns it to `output` and releases it.
GT_FUNCTION(0x08BEB7BCu, Class_08CCDB70_assign_string_from_getters, Void, (Game &game, Ptr<Object_08BEB7BC> self, u32 output, Ptr<Object_08BEB7BC_2> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 member = self->member;
    const u32 object = holder->f0;
    const u32 adjust = self->adjust;
    const Ptr<Object_08BEB7BC_target> target = object + static_cast<u32>(signed_of(member) >> 1);
    const u32 function = (member & 1u) != 0u ? word(game, target->f0 + adjust) : adjust;
    const u32 answer = call_pointer(game, function, {target, adjust, object}).v0;
    const u32 second_member = self->second_member;
    const Ptr<Object_08BEB7BC_second_target> second_target = answer + static_cast<u32>(signed_of(second_member) >> 1);
    u32 second_function = 0u;
    if ((second_member & 1u) != 0u) {
        const u32 table = second_target->f0;
        second_function = word(game, table + self->second_offset);
    } else {
        second_function = self->second_offset;
    }
    low_word_before(game, (second_member & 1u) != 0u ? second_target.address : 0u);
    const Ptr<u32> result = call_address(game, second_function, {second_target, second_member, answer}).v0;
    String_copy(game, pointer_cast<Object_08B88F44>(&local_4), result);
    assign_string_value(game, address_of(local_8), &local_4);
    if (output != address_of(local_8)) gt_core_holder_reset(game, output, local_8);
    gt_core_holder_destroy(game, &local_8);
    const u32 text = local_4;
    if (text - 0xCu != &g_empty_string_sentinel) {
        const u32 count = exchange_and_add(game, text - 4u, 0xFFFFFFFFu);
        if (signed_of(count) <= 0) String_free_block(game, text - 0xCu);
    }
}

// Drops the record at `buffer` from the vector at `container` (0x30-byte records, end at +4): the later records move
// down by one (the 0x2C bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns buffer.
GT_FUNCTION(0x08BECA44u, erase_vector_record, Word, (Game &game, Ptr<Object_08BE5A78> container, u32 buffer)) {
    GT_FRAME(0x10u);
    Ptr<Object_0897434C> end = pointer_cast<Object_0897434C>(container->end);
    if (buffer + 0x30u != end) {
        const s32 units = signed_of(end - (buffer + 0x30u)) >> 4;
        // Exact division by 3: the low word of the product with the inverse of 3.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xAAAAAAABu);
        if (moved > 0) {
            u32 record = buffer;
            for (s32 index = 0; index != moved; ++index, record += 0x30u) {
                for (u32 offset = 4u; offset < 0x30u; offset += 4u) put(game, record + offset, word(game, record + 0x30u + offset));
            }
            end = pointer_cast<Object_0897434C>(container->end);
        }
    }
    const Ptr<Object_0897434C> last = end - 0x30u;
    container->end = pointer_cast<Object_08BECEAC_2>(last);
    const Ptr<u32> table = word(game, end - 0x30u);
    call_address(game, *table, {last});
    return buffer;
}

// Removes the record at `destination` from the vector at `self` (0x28-byte records, end at +4): the later records move
// down by one (the 0x24 bytes after +0), the end drops, the last record's destructor (vtable slot 0) runs; returns destination.
GT_FUNCTION(0x08BF4814u, erase_record, Word, (Game &game, Ptr<Object_08BE5A78> self, u32 destination)) {
    GT_FRAME(0x10u);
    Ptr<Object_089A0774> end = pointer_cast<Object_089A0774>(self->end);
    if (destination + 0x28u != end) {
        const s32 units = signed_of(end - (destination + 0x28u)) >> 3;
        // Exact division by 5: the low word of the product with the inverse of 5.
        const s32 moved = signed_of(static_cast<u32>(units) * 0xCCCCCCCDu);
        if (moved > 0) {
            u32 record = destination;
            for (s32 index = 0; index != moved; ++index, record += 0x28u) {
                for (u32 offset = 4u; offset < 0x28u; offset += 4u) put(game, record + offset, word(game, record + 0x28u + offset));
            }
            end = pointer_cast<Object_089A0774>(self->end);
        }
    }
    const Ptr<Object_089A0774> last = end - 0x28u;
    self->end = pointer_cast<Object_08BECEAC_2>(last);
    const Ptr<u32> table = word(game, end - 0x28u);
    call_address(game, *table, {last});
    return destination;
}

} // namespace gt::game
