// Structured rewrites of functions from 08AB7260 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB7260 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters are at `text`; frees it on the last one (the empty string is kept).
static void release_string_r169(Runtime &rt, AllegrexContext &ctx, u32 text, u32 allocator) {
    const u32 header = text - 0xCu;
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {header + 8u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {header, allocator});
}

} // namespace

} // namespace st_08AB7260
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB7260;

// Compares the string at self + 0x14 with the one 0x08AB7004 gives for self, and formats a message into `output`:
// 0x08CB428C with both strings when they differ, 0x08CB42A0 with one when they are equal.
GT_FUNCTION(0x08AB7260u, Class_08CD5E58_print_member_comparison, Void, (Game &game, Ptr<Object_08AB6F7C_1> self, Ptr<Object_08A62908_1> output)) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    quote_member_name_if_needed(game, frame.at(0xCu), pointer_cast<Object_08AB7004_1>(self));
    const Ptr<Object_08838DA8_1> current = self->text;
    const Ptr<Object_08838DA8_1> other = word(game, frame.at(0xCu));
    const u32 current_length = word(game, current - 0xCu);
    put(game, frame.at(0x10u), current_length);
    const u32 other_length = word(game, other - 0xCu);
    put(game, frame.at(0x14u), other_length);
    const u32 shorter = other_length < current_length ? other_length : current_length;
    u32 difference = current_length - other_length;
    const u32 compared = gt_libc_memcmp(game, current, other, shorter);
    if (compared != 0u) difference = compared;
    release_string_r169(game.rt, game.ctx, other, frame.at(2u));
    if (difference != 0u) {
        get_member_qualified_identifier(game, address_of(local_8), self);
        const Ptr<Object_08838DA8_1> value = self->text;
        print_indented_format(game, output, text_08CB428C, static_cast<u32>(local_8), value);
        release_string_r169(game.rt, game.ctx, local_8, frame.at(1u));
    } else {
        get_member_qualified_identifier(game, address_of(local_4), self);
        print_indented_format(game, output, text_08CB42A0, static_cast<u32>(local_4));
        release_string_r169(game.rt, game.ctx, local_4, frame.at(0u));
    }
}

// (record, object): when object is non-null and its +0xA8 is zero, resets the record's byte +0xC, copies object's +0xC8
// and +0xB8 into record+4/+8, calls 0x08ABB984(record, 0) and sets byte +0xD (v0 = 1); then tail-calls the handler at
// record+0x1C with the word at record+0x20 and object.
GT_FUNCTION(0x08AB91D8u, reset_record_from_object, Void, (Game &game, Ptr<Object_08AB91D8> record, Ptr<Object_08AB91D8_1> object)) {
    {
        GT_FRAME(0x10u);
        if (object != 0u) {
            const u32 busy = object->busy;
            if (busy == 0u) {
                const u32 first = object->fC8;
                const u32 second = object->fB8;
                record->fC = 0u;
                record->f4 = first;
                record->f8 = second;
                broadcast_to_listeners(game, record, 0u);
                record->fD = 1u;
            }
        }
    }
    const u32 handler = record->handler;
    if (handler != 0u) call_address(game, handler, {record->handler_arg, object});
}

// (container): drains the container's work list (node at +0x44, lock at +0x14) while byte +0x4C is set: takes a node off
// (clearing +0x48 when empty), runs its virtual +0x38 hook, 0x08ABA914(node) and the node's +0x14 callback with its
// +0x18 link; returns 0 once the flag is clear.
GT_FUNCTION(0x08ABAC94u, run_work_list_loop, Word, (Game &game, Ptr<Object_08ABAC94> container)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08ACD404_1> base = address_of(container->base);
    while (u8_at(game, container + 0x4Cu) != 0u) {
        wait_for_signal_locked(game, base);
        for (;;) {
            RecursiveLock_acquire(game, base);
            const Ptr<Object_08ABA404> node = container->base.node.f4;
            if (node != 0u) {
                const Ptr<Object_08ABA404> next = node->next;
                container->base.node.f4 = next;
                if (next == 0u) container->base.node.f8.count = 0u;
            }
            RecursiveLock_release(game, base);
            if (node == 0u) break;
            const Ptr<Object_08ABAC94_map> map = node->map;
            const u32 holder = map->f0;
            call_virtual(game, holder, 0x38u, {holder, map});
            RecursiveLock_acquire(game, base);
            const u32 callback = node->callback;
            const u32 link = node->link;
            release_pooled_node(game, node);
            RecursiveLock_release(game, base);
            if (callback != 0u) call_pointer(game, callback, {link});
        }
    }
    return 0u;  // the cleared running byte
}

// Runs the deferred work of the list at self (a0) + 0x20: clears a 0x20-byte scratch matrix, sets up a scratch object
// at sp+8 (0x08C3C4E0), then while the list has a pending entry copies it through the lock into the matrix, drops it
// from the list and processes the scratch object; then drains the deferred callbacks stored at sp+0 and returns
// 0x08C3C518(scratch).
GT_FUNCTION(0x08ABD44Cu, process_queued_work, Word, (Game &game, Ptr<Object_08ABD44C> self)) {
    GT_FRAME(0x60u);
    const u32 matrix = frame.at(0x24u);
    for (u32 i = 0u; i < 0x20u; i += 4u) put(game, matrix + i, 0u);
    const u32 scratch = frame.at(8u);
    Class_08CD6350_construct(game, scratch, matrix, 4u);
    const Ptr<Object_08B242AC> list = address_of(self->work_list);
    if (list->count != 0u) {
        const u32 lock = self + 0x3Cu;
        do {
            put(game, frame.at(0u), 0u);
            put(game, frame.at(4u), 0u);
            gt_libc_page_heap_heap_lock(game, lock);
            const u32 first = list->f10;
            const u32 left = list->read_index;
            const u32 right = list->stride;
            gt_libc_memcpy(game, frame.at(0u), left * right + first, right);
            advance_read_position(game, list, 1u);
            gt_libc_page_heap_heap_unlock(game, lock);
            const u32 low = word(game, frame.at(0x18u));
            const u32 high = word(game, frame.at(0x1Cu));
            const u32 value = word(game, frame.at(0xCu));
            gt_libc_memcpy(game, value * high + low, frame.at(0u), high);
            advance_write_position(game, scratch, 1u);
        } while (list->count != 0u);
    }
    while (word(game, frame.at(0x14u)) != 0u) {
        const u32 low = word(game, frame.at(0x18u));
        const u32 high = word(game, frame.at(0x1Cu));
        const u32 value = word(game, frame.at(0x10u));
        put(game, frame.at(0u), 0u);
        put(game, frame.at(4u), 0u);
        gt_libc_memcpy(game, frame.at(0u), value * high + low, high);
        advance_read_position(game, scratch, 1u);
        const u32 callback = word(game, frame.at(0u));
        if (callback != 0u) call_pointer(game, callback, {word(game, frame.at(4u))});
    }
    return Class_08CD6350_destroy(game, scratch);
}

// Advances the cursor at self+0xC98 from the count 0x08AC38AC(self+0x9DC) gives. Count <= 0: cursor = -1, returns 0.
// Otherwise the cursor becomes (old + 1) mod count (0 while the old one is negative) when +0xCA8 is clear, or the
// result of 0x08AC30B4(self, 0) (refreshing +0xC9C on change) when it is set. Returns 1.
GT_FUNCTION(0x08AC391Cu, pick_next_entry_index, Word, (Game &game, Ptr<Object_08AC30B4> self)) {
    GT_FRAME(0x10u);
    const s32 count = signed_of(get_open_directory_entry_count(game, address_of(self->directory)));
    if (count <= 0) {
        self->entry_index = 0xFFFFFFFFu;
        return 0u;
    }
    u32 cursor = 0u;
    if (self->fCA8 == 0u) {
        const s32 previous = signed_of(self->entry_index);
        if (previous >= 0) cursor = static_cast<u32>(signed_of(static_cast<u32>(previous) + 1u) % count);
    } else {
        const u32 known = self->session_id;
        if (known != static_cast<u32>(count)) {
            self->session_id = static_cast<u32>(count);
            self->start_index = 0u;
            self->count = 0u;
        }
        cursor = draw_unrepeated_random_value(game, self);
    }
    self->entry_index = cursor;
    return 1u;
}

// Decoder loop of an audio stream (a0 = the player) while its running byte +0x567 is set: it takes samples from the ring at
// +0x5BC (or clears a requested count) and copies them into 0x400-frame output blocks, ending each full or cut-short block.
GT_FUNCTION(0x08AC7A98u, run_audio_decode_loop, Word, (Game &game, Ptr<Object_08AC7A98> self)) {
    u32 result = 0u;
    const Ptr<Object_08AC6FE0> ring = self + 0x5BCu;
    const Ptr<u8> samples = address_of(self->samples);
    const Ptr<Object_08ACD404_1> lock = address_of(self->lock);
    const Ptr<Object_08B242AC> state = address_of(self->state);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32[2], remaining_slot, 4u);
    const u32 channels = ring->f30;
    u32 out = 0u;
    u32 filled = 0u;
    while (self->running != 0u) {
        const s32 request = signed_of(self->state.f2C);
        remaining_slot[0] = 0u;
        if (request > 0) {
            const u32 chunk = request < 0x801 ? static_cast<u32>(request) : 0x800u;
            local_0 = 0x800u;
            self->state.f2C = static_cast<u32>(request) - chunk;
            remaining_slot[0] = chunk;
            gt_libc_memset(game, samples, 0u, chunk * 4u);
        } else {
            const u32 status = decode_atrac_data(game, ring, samples, &remaining_slot[0]);
            if (status != 0u) {
                if (status == 2u) return status;
                sleep_microseconds(game, 0x2710u);
                if ((result = is_decode_finished(game, ring)) != 0u) return result;
                continue;
            }
        }
        u32 total = 0u;
        while (remaining_slot[0] != 0u) {
            if (out == 0u) {
                for (;;) {
                    RecursiveLock_acquire(game, lock);
                    if (state->capacity == state->count) {
                        put8(game, self + 0x594u, 1u);
                        wait_releasing_lock(game, lock);
                    }
                    out = state->f10 + state->write_index * state->stride;
                    RecursiveLock_release(game, lock);
                    if (self->running == 0u || out != 0u) break;
                }
                if (self->running == 0u) break;
            }
            const u32 remaining = remaining_slot[0];
            const u32 room = 0x400u - filled;
            remaining_slot[1] = room;
            const u32 count = room < remaining ? room : remaining;
            gt_libc_memcpy(game, out + filled * channels * 2u, samples + channels * total * 2u, channels * count * 2u);
            const u32 left = remaining_slot[0] - count;
            filled += count;
            total += count;
            remaining_slot[0] = left;
            if (filled < 0x400u) {
                if (is_decode_finished(game, ring) == 0u) continue;
                gt_libc_memset(game, out + channels * filled * 2u, 0u, channels * (0x400u - filled) * 2u);
            }
            RecursiveLock_acquire(game, lock);
            advance_write_position(game, state, 1u);
            RecursiveLock_release(game, lock);
            out = 0u;
            filled = 0u;
        }
        if ((result = is_decode_finished(game, ring)) != 0u) return result;
    }
    return 0u;  // the running byte
}

} // namespace gt::game
