// Functions that share the helpers of this file.
#include "gt/types/0897.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

void copy_buffer(Game &game, u32 buffer_slot, u32 length_slot, u32 source_buffer_slot) {
    for (s32 i = 0; i < static_cast<s32>(word(game, length_slot)); ++i) {
        const u32 at = static_cast<u32>(i);
        put8(game, word(game, buffer_slot) + at, u8_at(game, word(game, source_buffer_slot) + at));
    }
}

} // namespace

GT_FUNCTION(0x08C52070u, assign_circular_range_list, Void, (Game &game, Ptr<Object_089613A8> self, Ptr<Object_08C52070_1> other)) {
    GT_FRAME(0x20u);
    if (self == other) {
        return;
    }

    Ptr<Object_08C5201C_1> destination = pointer_cast<Object_08C5201C_1>(self->next);
    Ptr<Object_08C52070_source> source = other->source;

    // Both lists have nodes: the values are assigned in place (0x08C520B4).
    while (destination != self && source != other) {
        if (destination + 8u != source + 8u) {
            destination->f8 = source->f8;
            destination->fC = source->fC;
            destination->f10 = source->f10;
            if (destination + 0x14u != source + 0x14u) {
                const u32 old_buffer = destination->buffer;
                if (old_buffer != 0u) operator_delete_array(game, old_buffer);
                const s32 length = static_cast<s32>(source->length);
                destination->buffer = 0u;
                destination->length = static_cast<u32>(length);
                if (length > 0) {
                    destination->buffer = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
                    copy_buffer(game, destination + 0x14u, destination + 0x18u, source + 0x14u);
                }
            }
        }
        destination = destination->next;
        source = source->next;
    }

    if (source == other) {
        // The source ended first: erase what is left of the destination.
        if (destination != self) {
            Ptr<Object_08C5201C_1> next = destination;
            do {
                next = destroy_node_and_get_next(game, self, next);
            } while (next != self);
        }
        return;
    }

    // The destination ended first: every remaining source value gets a new node at the end.
    do {
        const Ptr<Object_08B5F174> node = static_cast<u32>(gt_libc_malloc(game, 0x1Cu));
        if (node + 8u != 0u) {
            node->entry.f0 = source->f10;
            node->rightmost.f0 = source->fC;
            put8(game, node + 8u, source->f8);
            node->entry.f8 = 0u;
            node->entry.key = 0u;
            const s32 length = static_cast<s32>(source->length);
            if (length > 0) {
                node->entry.f8 = static_cast<u32>(length);
                node->entry.key = static_cast<u32>(operator_new_array(game, static_cast<u32>(length)));
                copy_buffer(game, node + 0x14u, node + 0x18u, source + 0x14u);
            } else {
                node->entry.f8 = static_cast<u32>(length);
            }
        }
        ListNode_hook(game, pointer_cast<Object_089613A8>(node), self);
        source = source->next;
    } while (source != other);
}

} // namespace gt::game
