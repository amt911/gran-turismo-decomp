// Structured rewrites of functions from 08B166F8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D61.hpp"
#include "gt/globals/08D62.hpp"
#include "gt/globals/08D77.hpp"
#include "gt/types/08B0.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B166F8 {

using namespace gt::game::structured;

namespace {

static void copy_words_121(Game &game, u32 from, u32 to, u32 count) {
    for (u32 i = 0u; i < count; ++i) put(game, to + i * 4u, word(game, from + i * 4u));
}

} // namespace

} // namespace st_08B166F8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B166F8;

// Attaches a node (argument 2, created when null) to the object, builds a string of the object's text at +0xA0 joined with `text`,
// hands it to the object's virtual +0x9C and returns the node (0 when none could be created).
GT_FUNCTION(0x08B166F8u, enqueue_joined_path_request, Word, (Game &game, Ptr<Object_08B0CE24> self, Ptr<u8> text, Ptr<Object_08B10BB4_1> node)) {
    GT_FRAME(0x30u);
    if (node == 0u) {
        node = allocate_request(game);
        if (node == 0u) {
            return node;
        }
    } else {
        func_08B17A20(game, node);
    }
    node->request.node.f8.count = self;
    const u32 prefix_length = gt_libc_strlen(game, word(game, self + 0xA0u));
    const u32 text_length = gt_libc_strlen(game, text);
    const u32 length = prefix_length + 2u + text_length;
    const u32 block = func_08B17A88(game, length);
    func_08B17AE4(game, node, block);
    const Ptr<u8> data = func_08B17A98(game, block);
    // The string builder on the stack: {buffer, capacity, length}.
    put(game, frame.at(0u), data);
    put(game, frame.at(4u), length);
    put(game, frame.at(8u), 0u);
    *data = 0u;
    copy_normalized_path(game, frame.at(0u), word(game, self + 0xA0u));
    const Ptr<u8> found = skip_common_path_components(game, word(game, self + 0xA4u), text);
    append_path_components(game, frame.at(0u), found);
    call_virtual(game, self, 0x9Cu, {self, data, word(game, frame.at(8u))});
    func_08B17AA8(game, block);
    enqueue_request(game, self, node);
    return node;
}

// Asks the object (argument 0) for a 60-byte record through its virtual +0xA4, using the value of its virtual +0xA0, and stores
// the record at +0xA8 of the destination (argument 1).
GT_FUNCTION(0x08B168B8u, store_record_from_virtual, Word, (Game &game, u32 self, u32 destination)) {
    GT_FRAME(0xA0u);
    const u32 handle = call_virtual(game, self, 0xA0u, {self}).v0;
    const u32 data = func_08B17A98(game, handle);
    call_virtual(game, self, 0xA4u, {frame.at(0x40u), self, data});
    copy_words_121(game, frame.at(0x40u), frame.at(0u), 15u);
    copy_words_121(game, frame.at(0u), destination + 0xA8u, 15u);
    return func_08B17AA8(game, handle);
}

// Takes a value of the object (argument 0) for itself and one for the field +0xA0 of argument 1, combines both through the
// virtual +0xB4, stores the answer at +0xA8 of argument 1 and releases both values.
GT_FUNCTION(0x08B16BB0u, store_combined_value, Word, (Game &game, Ptr<Object_08B16BB0> self, Ptr<Object_08B16BB0_1> other)) {
    u32 second = 0u;
    {
        GT_FRAME(0x20u);
        const u32 other_field = other->fA0;
        const u32 first = call_virtual(game, self, 0xA0u, {self}).v0;
        second = call_virtual(game, self, 0xA0u, {self, other_field}).v0;
        const u32 first_data = func_08B17A98(game, first);
        const u32 second_data = func_08B17A98(game, second);
        const u32 method = self->method_table->fB4;
        const u32 answer = call_address(game, method, {self, first_data, second_data}).v0;
        other->answer = answer;
        func_08B17AA8(game, first);
    }
    return func_08B17AA8(game, second);
}

// Like 0x08B168B8, but the record comes from the virtual +0xA8, which also gets the fields +0x98, +0x9C and whether +0x7C is 3
// of argument 1; the record is stored at +0xA8 of argument 1.
GT_FUNCTION(0x08B16DA4u, store_record_from_fields, Word, (Game &game, Ptr<Object_08B16DA4> self, Ptr<Object_08B16DA4_1> other)) {
    GT_FRAME(0xA0u);
    const u32 handle = call_virtual(game, self, 0xA0u, {self}).v0;
    const u32 data = func_08B17A98(game, handle);
    const Ptr<Object_08B16DA4_vtable> vtable = self->method_table;
    const u32 is_three = other->kind == 3u ? 1u : 0u;
    const u32 field_9C = other->f9C;
    const u32 field_98 = other->f98;
    call_address(game, vtable->method, {frame.at(0x40u), self, data, field_98, field_9C, is_three});
    copy_words_121(game, frame.at(0x40u), frame.at(0u), 15u);
    copy_words_121(game, frame.at(0u), other + 0xA8u, 15u);
    return func_08B17AA8(game, handle);
}

// Static constructor / destructor entry: mode (argument 0) 1 constructs and 0 destroys, only for priority (argument 1) 0xFFFF.
GT_FUNCTION(0x08B17698u, func_08B17698, Word, (Game &game, u32 mode, u32 priority)) {
    if (mode == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        {
            GT_FRAME(0x10u);
            push_node_with_values(game, &g_pushed_node, 0x08B17044u, 0u);
            Class_08CD91A0_construct_2(game, &g_global_waiters);
        }
        return RecursiveLock_reset(game, &g_recursive_lock);
    } else if (mode == 0u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        {
            GT_FRAME(0x10u);
            func_08B28BE0(game);
        }
        return Class_08CD91A0_destroy(game, &g_global_waiters);
    } else {
        return 1u;
    }
}

// Static constructor / destructor entry: mode (argument 0) 1 constructs (and links the record at 0x08D62BD0 into the list head at
// 0x08D77350) and 0 destroys, only for priority (argument 1) 0xFFFF.
GT_FUNCTION(0x08B17D00u, run_static_init_or_teardown, Void, (Game &game, u32 mode, u32 priority)) {
    GT_FRAME(0x20u);
    if (mode == 1u) {
        if (priority != 0xFFFFu) return;
        Class_08CD91C8_construct_2(game, &g_08D62BD8);
        const u32 head = g_global_list_head;
        const u32 value = g_08CE0A2C;
        g_global_list_head_node = head;
        g_global_list_head = &g_global_list_head_node;
        g_static_object_address = &g_08D62BD8;
        put(game, frame.at(0u), data_08D62C88);
        put(game, frame.at(4u), value);
        func_08B2B97C(game, pointer_cast<Object_08B2B97C>(&g_block_pool), frame.at(0u));
    } else if (mode == 0u) {
        if (priority != 0xFFFFu) return;
        func_08B2B910(game, &g_block_pool);
        Class_08CD91C8_destroy(game, &g_08D62BD8);
    }
}

// Fills the destination (argument 0: two words and a flag byte) from the source (argument 1) with argument 2, or zeroes it when
// the source's pointer or argument 2 is null. Returns the destination.
GT_FUNCTION(0x08B195ECu, assign_record_or_clear, Void, (Game &game, Ptr<Object_08B18A58> destination, Ptr<Object_08B195EC_1> source, u32 extra, u32 option)) {
    GT_FRAME(0x20u);
    const u32 pointer = source->f0;
    if (pointer != 0u && extra != 0u) {
        GT_LOCAL(Object_08B18A58, temporary, 0u);
        fill_record_or_clear(game, pointer_cast<Object_08B194E0>(&temporary), pointer, source->f4, extra, option);
        copy_handle_and_notify(game, destination, &temporary);
        release_active_handle(game, &temporary);
    } else {
        destination->target_object = 0u;
        destination->f4 = 0u;
        destination->f8 = 0u;
    }
}

// Writes the UTF-8 form (1 to 3 bytes) of the 16-bit character (argument 1) at argument 0; returns the position after it, or
// argument 0 itself when the flag byte (argument 2) is zero.
GT_FUNCTION(0x08B1AC90u, write_utf8_character, Word, (Game &game, Ptr<Object_08B1AC90> out, u32 code, u32 advance_word)) {
    const u32 advance = advance_word & 0xFFu;
    const u32 length = 3u - (code < 0x800u ? 1u : 0u) - (code < 0x80u ? 1u : 0u);
    const u32 last = (code & 0x3Fu) | 0xFFFFFF80u;
    if (length == 2u) {
        out->f0 = bit_field(code, 6, 5) | 0xFFFFFFC0u;
        out->f1 = last;
    } else if (length == 3u) {
        out->f0 = bit_field(code, 12, 4) | 0xFFFFFFE0u;
        out->f1 = bit_field(code, 6, 6) | 0xFFFFFF80u;
        out->f2 = last;
    } else if (length == 1u) {
        out->f0 = code;
    }
    return advance != 0u ? out + length : out.address;
}

// The 64-bit time elapsed since the start stored at +0x28 of the object (read under its lock); 0 when no start is set.
GT_FUNCTION(0x08B1B000u, get_elapsed_time, DoubleWord, (Game &game, Ptr<Object_08B1B000> self)) {
    GT_FRAME(0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 start_low = self->start_low;
    const u32 start_high = self->start_high;
    gt_libc_page_heap_heap_unlock(game, self);
    u64 elapsed = 0u;
    if ((start_low | start_high) != 0u) {
        const u64 start = static_cast<u64>(start_high) << 32 | start_low;
        elapsed = func_08B2E05C(game) - start;
    }
    return pair(static_cast<u32>(elapsed), static_cast<u32>(elapsed >> 32));
}

// The fraction of the object's 64-bit total at +0x30 that has elapsed (0x08B1B000); 0 when the total is not positive.
GT_FUNCTION(0x08B1B0F4u, get_elapsed_fraction, Float, (Game &game, Ptr<Object_08B1B000> self)) {
    GT_FRAME(0x30u);
    const u64 elapsed = get_elapsed_time(game, self);
    gt_libc_page_heap_heap_lock(game, self);
    const u32 total_high = self->total_high;
    const u32 total_low = self->total_low;
    gt_libc_page_heap_heap_unlock(game, self);
    if (signed_of(total_high) <= 0 && (total_high != 0u || total_low == 0u)) {
        return 0.0f;
    }
    const float passed = convert_int64_to_float(game, static_cast<u32>(elapsed), static_cast<u32>(elapsed >> 32));
    const float total = convert_int64_to_float(game, total_low, total_high);
    return passed / total;
}

} // namespace gt::game

