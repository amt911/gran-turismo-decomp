// Structured rewrites of functions from 088F1098 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC3.hpp"
#include "gt/types/08BB.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088F1098 {

using namespace gt::game::structured;

namespace {

// Ends the check of 0x088F13A4: sets or clears bit 1 of the flag byte at object+0x4F and returns the object's word +0.
static void finish_check_741(Runtime &rt, AllegrexContext &ctx, u32 object, bool set) {
    const u32 flags = u8_at(rt, object + 0x4Fu);
    put8(rt, object + 0x4Fu, set ? flags | 2u : with_bit_field(flags, 0u, 1u, 1u));
    give(ctx, word(rt, object));
}

} // namespace

} // namespace st_088F1098
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088F1098;

// Appends the pair (first, second) to the list: a count at +0 followed by 8-byte entries. Returns the new count.
GT_FUNCTION(0x088F1098u, append_pair, Void, (Game &game, Ptr<Object_088F1098> list, u32 first, u32 second)) {
    const u32 count = list->count;
    const Ptr<Object_088F1098_entry> entry = address_of(list->entries[count]);
    list->count = count + 1u;
    entry->f4 = second;
    entry->f0 = first;
}

// Clears the object's word +0 and calls 0x08BB8D60 on its part at +4, with its part at +0x14 and a local {0x08BB8D54, 0}.
GT_FUNCTION(0x088F1288u, clear_and_visit_elements, Void, (Game &game, Ptr<Object_088F1288> object)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08BB8D60_2, local_0, 0u);
    object->f0 = 0u;
    local_0.f0 = 0x08BB8D54u;
    local_0.f4 = 0u;
    call_element_member_void(game, object + 4u, object + 0x14u, &local_0);
}

// Per-frame update with the given factor: the float at +0x9BC times the factor raises the peak at +0x9C0 when larger, and
// the rise plus the pending amount at +0x9B8, if positive, goes to 0x088F5DF0 for the part at +0x844.
GT_FUNCTION(0x088F1AE8u, advance_nodes_by_peak_rise, Void, (Game &game, Ptr<Object_088F1AC4> self, float factor)) {
    GT_FRAME(0x20u);
    float rise = 0.0f;
    const float level = self->level * factor;
    const float peak = self->peak;
    if (peak < level) {
        rise = level - peak;
        self->peak = level;
    }
    const float amount = rise + self->total;
    if (0.0f < amount) {
        step_and_move_nodes(game, address_of(self->nodes), amount);
        self->total = 0.0f;
    }
}

// When the byte at +0x9C4 of the object's part (word +8) is set, clears it and releases the array at +0x844 (0x088F60DC).
GT_FUNCTION(0x088F1C98u, release_array_if_active, Void, (Game &game, Ptr<Object_088F1C98> self)) {
    const Ptr<Object_088F1C98_part> part = self->part;
    const u32 active = part->active;
    if (active == 0u) return;
    part->active = 0u;
    release_element_array(game, address_of(self->part->f844));
}

// Destructor: runs 0x088F1C98, hands the word at +8 to the handler at +0xC (first virtual) and clears both, then leaves
// the base vtable at +0.
GT_FUNCTION(0x088F2078u, Class_08CC3B48_destroy, Word, (Game &game, Ptr<Object_088F1C40> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CC3B48;
    release_array_if_active(game, pointer_cast<Object_088F1C98>(self));
    const u32 handler = self->handler;
    if (handler != 0u) {
        call_virtual(game, handler, 0u, {handler, self->renderer.lock_base});
        self->renderer.lock_base = 0u;
        self->handler = 0u;
    }
    self->method_table = methods_08CBF518;
    return methods_08CBF518;
}

// Calls 0x088F29EC with (1, 0xFFFF).
GT_FUNCTION(0x088F2A3Cu, func_088F2A3C, Word, (Game &game)) {
    return register_static_listener(game, 1u, 0xFFFFu);
}

// Walks the chain of 64-byte rows (rows at +4, first index at +8, next index in the low 13 bits of each row) and returns
// the index of the row with the smallest product of its floats at +0xC and +0x10; 0 when none is below 1e7.
GT_FUNCTION(0x088F2D38u, find_smallest_particle, Word, (Game &game, Ptr<Object_088F2BA8> header)) {
    s32 index = s16(header->active_index);
    s32 best = 0;
    if (index >= 0) {
        const Ptr<Object_088F2BA8_buffer> rows = header->buffer;
        float smallest = 10000000.0f;
        do {
            const Ptr<Object_088F2D38_row> row = address_of(rows->rows[index]);
            const float second = row->height;
            const float product = row->width * second;
            const s32 next = signed_of(row->next << 19) >> 19;
            if (product < smallest) {
                smallest = product;
                best = index;
            }
            index = next;
        } while (index >= 0);
    }
    return static_cast<u32>(best);
}

// Calls 0x088F4104 with (1, 0xFFFF).
GT_FUNCTION(0x088F4154u, func_088F4154, Word, (Game &game)) {
    return register_static_listener_2(game, 1u, 0xFFFFu);
}

// Pushes the node (third argument) at the front of the doubly linked list (second argument is the head pointer): previous
// at +0x104, next at +0x108. Returns the old head.
GT_FUNCTION(0x088F5BB8u, push_node_front, Void, (Game &game, Ptr<Object_088F5AFC>, Ptr<Object_088F5BB8_1> head, Ptr<Object_088F5BB8_2> node)) {
    node->previous = 0u;
    node->next = head->head;
    const Ptr<Object_088F5BB8_2> old_head = head->head;
    if (old_head != 0u) old_head->previous = node;
    head->head = node;
}

// Unlinks the node (third argument) from its doubly linked list (previous at +0x104, next at +0x108); the second argument
// is the head pointer. The node's links are cleared.
GT_FUNCTION(0x088F5C54u, unlink_node, Void, (Game &game, Ptr<Object_088F5AFC>, Ptr<Object_088F5BB8_1> head, Ptr<Object_088F5BB8_2> node)) {
    const Ptr<Object_088F5BB8_2> previous = node->previous;
    const Ptr<Object_088F5BB8_2> next = node->next;
    if (previous != 0u) {
        previous->next = next;
    } else {
        head->head = next;
    }
    const Ptr<Object_088F5BB8_2> following = node->next;
    if (following != 0u) {
        const Ptr<Object_088F5BB8_2> preceding = node->previous;
        following->previous = preceding;
    }
    node->previous = 0u;
    node->next = 0u;
}

// Releases the object's array at +0xC (elements of 0x10C bytes, count in the word before it) through 0x08B61FC0 when the
// byte at +0x14 is set, then clears that byte and the words at +4 to +0x10.
GT_FUNCTION(0x088F60DCu, release_element_array, Void, (Game &game, Ptr<Object_088F60DC> self)) {
    GT_FRAME(0x10u);
    const u32 array = self->element_array;
    if (array != 0u) {
        const u32 owned = self->is_owned;
        if (owned != 0u) {
            // The original walks back over the elements (no destructor to run) and ends at the array's start.
            operator_delete_array(game, array - 4u);
        }
    }
    self->is_owned = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    self->element_array = 0u;
    self->f10 = 0u;
}

} // namespace gt::game

