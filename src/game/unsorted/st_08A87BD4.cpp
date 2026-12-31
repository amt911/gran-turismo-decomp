// Structured rewrites of functions from 08A87BD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A87BD4 {

using namespace gt::game::structured;

namespace {

// Calls the virtual method `object->vtable[slot](object)` that returns its float result in f0.
static float call_virtual_float_377(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot) {
    call_virtual(rt, ctx, object, slot, {object});
    return ctx.fpr[0];
}

} // namespace

} // namespace st_08A87BD4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A87BD4;

// Makes a float holder from the float at self + 0x14 into a stack slot (0x08A87EEC), copies it to a1 (0x08A5BAD8)
// when a1 is not the slot, and releases the slot.
GT_FUNCTION(0x08A887F4u, make_float_copy, Word, (Game &game, Ptr<Object_08A887F4> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    adhoc_new_float_object(game, address_of(local_0), self->f14);
    if (out != address_of(local_0)) {
        gt_core_holder_reset(game, out, local_0);
    }
    return gt_core_holder_destroy(game, &local_0);
}

// Calls the object's virtual slot 0x120 with a1, then 0x08B0C5C0(self + 0x20, 0, a1, 0); when bit 0 of word(self+0x18)
// is set, clears the words at self + 0x13C and self + 0x140.
GT_FUNCTION(0x08A88F54u, hFileStream_seek_and_reset_buffer, Word, (Game &game, Ptr<Object_08A88C48> self, u32 arg)) {
    GT_FRAME(0x10u);
    call_virtual(game, self, 0x120u, {self, arg});
    const u32 result = static_cast<u32>(seek_file(game, address_of(self->buffer), 0u, arg, 0u));
    if ((self->flags & 1u) != 0u) {
        self->buffer.archive_data.file_request.f4 = 0u;
        put(game, self + 0x140u, 0u);
    }
    return result;
}

// self = a0, out = a1. The child at self + 0x18 (null is reported to 0x08A5BB7C) runs its virtual +0x70(frame, child,
// self + 0x1C) filling a stack holder; the holder is copied into out when out is not that slot (0x08A5BAD8), then
// destroyed (0x08A5B9EC).
GT_FUNCTION(0x08A8A464u, hElementVariable_get_element_value, Word, (Game &game, Ptr<hElementVariable> self, u32 out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A8A464_child> child = self->element_value;
    if (child == 0u) gt_core_null_object_check(game);
    call_virtual(game, child, 0x70u, {address_of(local_0), child, self + 0x1Cu});
    if (out != address_of(local_0)) {
        gt_core_holder_reset(game, out, local_0);
    }
    return gt_core_holder_destroy(game, &local_0);
}

// Takes the two words at self + 0x18 / +0x1C: 0x08B71C58(first, second, 0, 0xBCB00000); if that answer is positive,
// 0x08B71B30(first, second, 0, 0x3CB00000) runs and the result is 0 only when its answer is negative, else 1.
GT_FUNCTION(0x08A8A9DCu, hDouble_to_bool, Word, (Game &game, Ptr<hDouble> self)) {
    GT_FRAME(0x10u);
    const Ptr<u32> first = self->f18;
    const u32 second = self->f1C;
    const s32 first_answer = static_cast<s32>(compare_double_for_hdouble_bool(game, first, second, 0u, 0xBCB00000u));
    u32 answer = 1u;
    if (first_answer > 0) {
        const s32 second_answer = static_cast<s32>(compare_doubles_2(game, first, second, 0u, 0x3CB00000u));
        answer = second_answer < 0 ? 0u : 1u;
    }
    return answer;
}

// Allocates a 0x20-byte block (0x08A5BC20(0x20, 4)), fills it with 0x08A8A888(block, a2, a3), and passes self and a
// frame slot holding the block to 0x08A76AB4.
GT_FUNCTION(0x08A8B098u, construct_double_holder_in_place, Void, (Game &game, Ptr<u32> self, u32, u32 arg2, u32 arg3)) {
    GT_FRAME(0x30u);
    const Ptr<hDouble> block = allocate_memory(game, 0x20u, 4u);
    hDouble_construct(game, block, 4u, arg2, arg3);
    put(game, frame.at(0u), block);
    Holder_copy(game, self, frame.at(0u));
}

// The pair at self + 0x18 / +0x1C becomes 0x08B71328(lo, hi, 0, 1.0) and is stored back; 0x08A8B098 fills a stack
// holder from that pair; when a1 is not the slot the holder is copied into a1 (0x08A5BAD8); the slot is released.
GT_FUNCTION(0x08A8BB2Cu, increment_stored_double_value, Word, (Game &game, Ptr<Object_08A8BB2C> self, u32 other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u64 pair = double_add(game, self->f18, self->f1C, 0u, 0x3FF00000u);
    const u32 lo = static_cast<u32>(pair);
    const u32 hi = static_cast<u32>(pair >> 32);
    self->f18 = lo;
    self->f1C = hi;
    construct_double_holder_in_place(game, &local_0, 4u, lo, hi);
    if (other != address_of(local_0)) {
        gt_core_holder_reset(game, other, local_0);
    }
    return gt_core_holder_destroy(game, &local_0);
}

// Same as 0x08A8BB2C with 0x08B712B0 in place of 0x08B71328.
GT_FUNCTION(0x08A8BB9Cu, decrement_stored_double_value, Word, (Game &game, Ptr<Object_08A8BB9C> self, u32 other)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u64 pair = subtract_doubles(game, self->f18, self->f1C, 0u, 0x3FF00000u);
    const u32 lo = static_cast<u32>(pair);
    const u32 hi = static_cast<u32>(pair >> 32);
    self->f18 = lo;
    self->f1C = hi;
    construct_double_holder_in_place(game, &local_0, 4u, lo, hi);
    if (other != address_of(local_0)) {
        gt_core_holder_reset(game, other, local_0);
    }
    return gt_core_holder_destroy(game, &local_0);
}

// a0 = self, a1 = out. node = word(out) (null reported to 0x08A5BB7C(0x08CB1C98)); 0x08B855E0(node + 0x10, self + 0x74)
// runs and node + 0x14 gets the word at self + 0x78; v0 is the call's answer.
GT_FUNCTION(0x08A8C104u, copy_string_and_word, Word, (Game &game, Ptr<Object_08A8C104> self, Ptr<Object_08A8C104_1> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08A8C104_node> node = out->f0;
    if (node == 0u) gt_core_null_object_check(game);
    const u32 value = self->f78;
    const u32 result = String_assign(game, address_of(node->f10), address_of(self->f74));
    node->f14 = value;
    return result;
}

} // namespace gt::game

