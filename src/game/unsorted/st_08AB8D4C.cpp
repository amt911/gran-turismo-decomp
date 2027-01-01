// Structured rewrites of functions from 08AB8D4C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Soft knee over several channels: for each channel pointer pair (sources, destinations) and count samples, shapes
// |sample| / threshold through the knee/curve and writes sample / (1 + gain). t0/t1 are the per-element source and
// destination byte steps in elements (scaled by 4 here); f12 = threshold, f13 = knee, f14 = curve.
GT_FUNCTION(0x08AB8D4Cu, apply_soft_knee_to_channels, Void,
            (Game &game, Ptr<u32> sources, Ptr<u32> destinations, s32 channels, s32 count, u32 source_stride, u32 destination_stride, float threshold, float knee, float curve)) {
    const u32 source_step = source_stride * 4u;
    const u32 destination_step = destination_stride * 4u;
    if (channels <= 0) return;
    const float inverse_threshold = 1.0f / threshold;
    for (s32 channel = 0; channel != channels; ++channel, ++sources, ++destinations) {
        u32 source = *sources;
        if (count <= 0) continue;
        u32 destination = *destinations;
        for (s32 index = 0; index != count; ++index) {
            const float sample = float_at(game, source);
            const float over = inverse_threshold * std::fabs(sample) - 1.0f;
            float square = 0.0f;
            float excess = over;
            if (over < 0.0f) {
                excess = 0.0f;
            } else {
                square = over * over;
            }
            const float shaped = curve * square;
            float gain = excess * knee + shaped;
            if (!(gain < excess)) gain = excess;
            source += source_step;
            put_float(game, destination, sample / (gain + 1.0f));
            destination += destination_step;
        }
    }
}

// Constructor: calls 0x08AB94A4(this), installs vtable 0x08CD5F28, clears +0x10..+0x1C and +0x20; v0 = vtable.
GT_FUNCTION(0x08AB92C8u, Class_08CD5F28_construct_2, Word, (Game &game, Ptr<Object_08911ED8_2> self)) {
    GT_FRAME(0x10u);
    Class_08CD5F38_construct(game, pointer_cast<Object_08AB93B4>(self));
    self->method_table = methods_08CD5F28;
    self->f20 = 0u;
    self->f10 = 0u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    return methods_08CD5F28;
}

// Clears a byte at a2 and words at a3 and t0 when each pointer is non-null.
GT_FUNCTION(0x08AB9ED0u, Class_08CD5FB8_clear_optional_outputs, Void, (Game &game, Ptr<Object_08AB9E30>, Ptr<Object_08AB9E30>, Ptr<u8> byte_ptr, Ptr<u32> first_ptr, Ptr<u32> second_ptr)) {
    if (byte_ptr != 0u) *byte_ptr = 0u;
    if (first_ptr != 0u) *first_ptr = 0u;
    if (second_ptr != 0u) *second_ptr = 0u;
}

// Constructor (a0 = this): vtable 0x08CD5FB8, links the node at +4 in front of the list head at 0x08D77180, calls
// 0x08C3C138(this + 0xC, this, 0x08D70000), stores -1 at +0x18; v0 = -1.
GT_FUNCTION(0x08ABA064u, Class_08CD5FB8_construct_2, Word, (Game &game, Ptr<Object_08AB9E30> self)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD5FB8;
    const Ptr<Object_08AB9F60_node> node = address_of(self->node);
    const u32 previous = g_pending_items_list_head;
    node->f4 = self;
    node->next = previous;
    g_pending_items_list_head = node;
    func_08C3C138(game, address_of(self->fC), self);
    self->fC.key[0u] = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

// entry points to a node whose +8 holds an object; if non-null, tail-calls the object's virtual slot +0x40(object, node).
GT_FUNCTION(0x08ABA964u, Class_08CD6018_call_node_object_virtual, Word, (Game &game, Ptr<Object_08ABA43C>, Ptr<Object_08ABA964_1> entry)) {
    const Ptr<Object_08ABA964_node> node = entry->node;
    if (node == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABA964_object> object = node->f0;
    low_word_before(game, object);
    return call_address(game, object->method_table->f40, {object, node}).v0;
}

// a0 = self, a1 = node: locks self + 0x14 (0x08B34888), and if node+0x10 is clear marks it and appends node to the
// self+0x44/0x48 list under the lock (0x08B28BE8); then tail-calls 0x08B34B24(self + 0x14).
GT_FUNCTION(0x08ABAB9Cu, enqueue_node_once, Word, (Game &game, Ptr<Object_08ABA43C> self, Ptr<Object_08ABAB9C_1> node)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
        RecursiveLock_acquire(game, lock);
        if (node->is_enqueued == 0u) {
            node->is_enqueued = 1u;
            const Ptr<Object_08ABAB9C_1> last = self->lock.node.f8.count;
            if (last == 0u) {
                self->lock.node.f4 = node;
            } else {
                last->next = node;
            }
            self->lock.node.f8.count = node;
            pulse_waiter_or_set_pending(game, lock);
        }
    }
    return static_cast<u32>(RecursiveLock_release(game, address_of(self->lock)));
}

// If a0 and *a0 are non-null, tail-calls the virtual slot +0x38 of *a0 with (object, holder).
GT_FUNCTION(0x08ABB5F0u, release_held_voice, Void, (Game &game, Ptr<Object_08ABB5F0> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->held_voice;
    if (object == 0u) {
        return;
    }
    call_slot(game, object, 0x38u, {object, holder});
}

} // namespace gt::game
