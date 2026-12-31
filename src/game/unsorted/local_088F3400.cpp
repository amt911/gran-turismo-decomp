// Functions that share the helpers of this file.
#include "gt/globals/08C8B.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Calls `callee` with the two words at self + first and self + second, returning the v0 it leaves.
u32 fields_call(Game &game, u32 self, u32 first, u32 second, u32 callee) {
    GT_FRAME(0x10u);
    return call_address(game, callee, {word(game, self + first), word(game, self + second)}).v0;
}

} // namespace

// from and to are x, y, z floats at +0/+4/+8, radius is the float argument. When radius² < the squared distance, to is
// moved to from + radius * (to - from) / distance; otherwise nothing is written.
GT_FUNCTION(0x088F3400u, limit_point_distance, Void, (Game &game, Ptr<Object_088F2BA8>, Ptr<Vector3> from, Ptr<Vector3> to, float radius)) {
    const float dx = to->x - from->x;
    const float dy = to->y - from->y;
    const float dz = to->z - from->z;
    const float distance_squared = dx * dx + dy * dy + dz * dz;
    if (!(radius * radius < distance_squared)) return;
    const float scale = radius / __builtin_sqrtf(distance_squared);
    to->x = from->x + dx * scale;
    to->y = from->y + dy * scale;
    to->z = from->z + dz * scale;
}

// Returns the float selected by the kind byte (+0x270, below 12; the jump table at 0x08C8B3B8 gives the handler) of the sub-object
// at record + 0xC, using object at record + 8: 0x08949D78 takes object + 0x600, 0x08949D80 object + 0x5FC, 0x08949D88 their mean,
// 0x08949DA4 object + 0x600 + (sub-object + 0x278) * (object + 0x5FC - object + 0x600). Any other kind leaves 0.
GT_FUNCTION(0x08949D40u, select_value_by_drive_kind, Float, (Game &game, Ptr<Car> record)) {
    const Ptr<CarState> object = record->state;
    const Ptr<CarRecord> sub = record->record;
    float result = 0.0f;
    const u32 kind = sub->vehicle_state.drivetrain_type;
    if (kind >= 0xCu) return result;
    switch (methods_08C8B3B8[kind]) {
    case 0x08949D78u: result = object->driven_wheel_speeds[1u]; break;
    case 0x08949D80u: result = object->driven_wheel_speeds[0u]; break;
    case 0x08949D88u: result = (object->driven_wheel_speeds[0u] + object->driven_wheel_speeds[1u]) * 0.5f; break;
    case 0x08949DA4u: {
        const float first = object->driven_wheel_speeds[1u];
        const float second = object->driven_wheel_speeds[0u];
        const float weight = sub->vehicle_state.ratio;
        result = first + weight * (second - first);
        break;
    }
    default: break;
    }
    return result;
}

// Locks object + 0x40 (0x08B34888), inserts value into object + 8 (0x08BE4120) and counts its entries (0x08BE3B38 with
// 0x80); when the count equals object[0x3C] calls 0x08B34CA0, then tail-calls the unlock 0x08B34B24(object + 0x40).
GT_FUNCTION(0x0896264Cu, free_block_4, Word, (Game &game, Ptr<Object_089625E0> object, u32 value)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD404_1> lock = address_of(object->lock);
    const Ptr<Object_08BE3BD0> inner = address_of(object->block);
    RecursiveLock_acquire(game, lock);
    free_block_by_address(game, inner, value);
    const u32 count = get_largest_aligned_free_size(game, pointer_cast<Object_08BE3B38>(inner), 0x80u);
    const u32 expected = object->expected;
    if (count == expected) move_pending_nodes_to_list(game, lock);
    frame.close();
    const u64 left = RecursiveLock_release(game, lock);
    return static_cast<u32>(left);
}

// If object is not null and 0x089660E8(object) answers 0, calls the virtual slot +0x1EC of object with (object, source, self)
// and returns its v0; otherwise returns 0. self, source and object are the arguments.
GT_FUNCTION(0x089C36D4u, mMotionEvent_forward_event_to_object, Word, (Game &game, Ptr<mMotionEvent> self, u32 source, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x10u);
    if (object == 0u) return 0u;
    if (mWidget_get_insensitive(game, object) != 0u) return 0u;
    frame.close();
    return call_virtual(game, object, 0x1ECu, {object, source, self}).v0;
}

// Calls convert_int64_to_float with the words at self + 0x18 and self + 0x1C, returning the v0 it leaves.
GT_FUNCTION(0x08A82CA0u, hLong_to_float, Word, (Game &game, Ptr<hLong> self)) {
    return fields_call(game, self, 24u, 28u, 0x08B6EF68u);
}

// Calls double_to_float with the words at self + 0x18 and self + 0x1C, returning the v0 it leaves.
GT_FUNCTION(0x08A8AB58u, hDouble_to_float, Word, (Game &game, Ptr<hDouble> self)) {
    return fields_call(game, self, 24u, 28u, 0x08B71EC8u);
}

// Pops the front node of `list` (head +0, tail +4, count +8). `pair` holds {that node, the node before it or 0}.
// Returns the node after the popped one and the node before it.
GT_FUNCTION(0x08BBD1B8u, unlink_list_node, DoubleWord, (Game &game, Ptr<Object_08BBD1B8> list, Ptr<Object_08BBD1B8_1> entry)) {
    const u32 node = entry->node;
    const u32 count = list->count;
    const Ptr<Object_08BBD5F8> previous = entry->previous;
    const Ptr<Object_08BBD5F8> next = word(game, node != 0u ? node + 4u : 0u);
    list->count = count - 1u;
    if (previous != 0u) {
        previous->next = next;
        if (next == 0u) list->tail = previous;
    } else {
        list->head = next;
        if (next == 0u) list->tail = 0u;
    }
    return pair(next, previous);
}

// Calls the virtual at +0x108 of self with a1 = a two-byte scratch in the frame and a2 = 2. When it answers 2, the scratch bytes
// are packed: byte i goes to bit 8 * i (8 * (1 - i) when the word at +0x24 is non-zero), OR-ed together and kept to 16 bits
// (unsigned); otherwise 0. Returns the packed value in v0 and the last shift (2 on the other path) in v1.
GT_FUNCTION(0x08C39D10u, read_unsigned_short_with_byte_order, DoubleWord, (Game &game, Ptr<Object_08AB5F80> self)) {
    GT_FRAME(0x20u);
    const u32 scratch = frame.at(0u);
    const u32 answer = call_virtual(game, self, 0x108u, {self, scratch, 2u}).v0;
    u32 result = 0u;
    u32 high = 2u;
    if (answer == 2u) {
        const u32 reversed = self->is_reversed;
        u32 packed = 0u;
        for (u32 i = 0u; i < 2u; ++i) {
            const u32 byte = u8_at(game, scratch + i);
            const u32 slot = reversed == 0u ? i : 1u - i;
            packed = (packed | (byte << (slot * 8u))) & 0xFFFFu;
        }
        result = packed;
        high = reversed == 0u ? 8u : 0u;
    }
    return pair(result, high);
}

} // namespace gt::game
