// Functions that share the helpers of this file.
#include "gt/types/0884.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

namespace gt::game {

using namespace structured;

namespace {

static u32 unwrap_707(Game &game, u32 holder) {
    const u32 value = word(game, holder);
    if (value == 0u) gt_core_null_object_check(game);
    const u32 result = func_0884177C(game, value);
    gt_core_holder_destroy(game, holder);
    return result;
}
static u32 reverse_bytes_707(u32 value) {
    return value << 24 | (value & 0x0000FF00u) << 8 | (value >> 8 & 0x0000FF00u) | value >> 24;
}
static u32 move_to_holder_707(Game &game, u32 target, u32 temporary) {
    if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

} // namespace

// Puts into the holder `target` a new integer object with the byte-reversed word at +0xE0 of the record of the
// object that 0x088418B4 reads from `source`.
GT_FUNCTION(0x08842018u, mReplayInfo_total_frame_num, Word, (Game &game, u32 target, u32 source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    mReplayInfo_holder_from(game, &local_4, source);
    const u32 object = unwrap_707(game, address_of(local_4));
    const Ptr<Object_08842018_record> record = func_0888EB9C(game, object);
    adhoc_new_integer_object(game, address_of(local_0), reverse_bytes_707(record->total_frame_num));
    return move_to_holder_707(game, target, address_of(local_0));
}

// (self, -, source): when word(source) is zero, resets the slot self+0x14 with 0 unless source is that slot. Otherwise,
// if the child at self+0x14 exists and its virtual +0x28 is non-zero, tail-calls the child's virtual +0x64(child, source);
// else resets the slot with word(source) unless source is that slot.
GT_FUNCTION(0x08A74758u, Class_08CD3A18_assign_value, Word, (Game &game, Ptr<Object_08A74418> self, u32, Ptr<Object_08A74758_2> source)) {
    GT_FRAME(0x10u);
    const Ptr<u32> slot = address_of(self->held_value);
    const u32 value = source->f0;
    if (value == 0u) {
        if (source == slot) return 0u;
        frame.close();
        return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), 0u);
    }
    const Ptr<Object_0881B068> child = *slot;
    if (child != 0u) {
        const u32 result = call_virtual(game, child, 0x28u, {child}).v0;
        if (result != 0u) {
            const Ptr<Object_0881B068> receiver = *slot;
            if (receiver == 0u) gt_core_null_object_check(game);
            frame.close();
            return call_slot(game, receiver, 0x64u, {receiver, source}).v0;
        }
        if (source == slot) return result;
    } else if (source == slot) {
        return value;
    }
    frame.close();
    return gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), source->f0);
}

} // namespace gt::game
