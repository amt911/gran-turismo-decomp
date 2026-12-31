// Structured rewrites of functions from 08B7450C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CE0.hpp"
#include "gt/globals/08D72.hpp"
#include "gt/types/08B7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B7450C {

using namespace gt::game::structured;

namespace {

// Walks one chain of record lists for 0x08B794F4: every 0x5C-byte entry with a non-zero half-word at +0xC goes to the callback.
static void walk_records_134(Runtime &rt, AllegrexContext &ctx, u32 node, u32 callback, u32 &result) {
    while (node != 0u) {
        const u32 count = word(rt, node + 4u);
        if (signed_of(count - 1u) >= 0) {
            u32 entry = word(rt, node + 8u);
            u32 index = 0u;
            do {
                const s32 flag = s16_at(rt, entry + 0xCu);
                ++index;
                if (flag != 0) {
                    give(ctx, static_cast<u32>(flag));
                    result |= call(rt, ctx, callback, {entry});
                }
                entry += 0x5Cu;
            } while (index != count);
        }
        node = word(rt, node);
    }
}

} // namespace

} // namespace st_08B7450C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B7450C;

// Work loop of the item `a0` over the entry `a1`: scan it, run the step at item+0xC, then the callback the scan left at
// +0x9B0 of the buffer, for as long as that asks to go on (8). Returns 2, 5 or 7.
GT_FUNCTION(0x08B753BCu, run_forced_unwind_phase, Word, (Game &game, Ptr<Object_08B753BC> item, Ptr<Object_08B63574_1> entry)) {
    GT_FRAME(0xA00u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x9D0u}, {17u, 0x9D4u}, {18u, 0x9D8u}, {19u, 0x9DCu}, {20u, 0x9E0u}, {21u, 0x9E4u}, {22u, 0x9E8u}, {23u, 0x9ECu}, {31u, 0x9F0u}});
    const u32 buffer = frame.at(0u);
    const u32 step = item->step;
    const u32 step_data = item->step_data;
    for (;;) {
        const u32 scan = build_frame_state(game, entry, buffer);
        u32 code = 0xAu;
        if (scan != 0u) {
            if (scan != 5u) break;
            code = 0x1Au;
        }
        if (call_address(game, step, {1u, code, item->f0, item->f4, item, entry, step_data}).v0 != 0u) break;
        if (scan == 5u) {
            return 5u;
        }
        const u32 callback = word(game, frame.at(0x9B0u));
        if (callback != 0u) {
            const u32 status =
                call_pointer(game, callback, {1u, 0xAu, item->f0, item->f4, item, entry}).v0;
            if (status == 7u) {
                return 7u;
            }
            if (status != 8u) break;
        }
        update_unwind_return_address(game, entry, buffer);
    }
    return 2u;
}

// Sifts element `a3` down the heap of `t0` words at `a2`; `a1` is the comparison (negative: first is below second) and
// `a0` its context.
GT_FUNCTION(0x08B76150u, sift_down_heap, Word, (Game &game, Ptr<Object_08B76150> context, u32 compare, Ptr<Object_08B76150_2> base, u32 parent, s32 count)) {
    GT_FRAME(0x30u);
    const Saved callers(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    u32 child = parent * 2u + 1u;
    u32 result = parent * 2u;
    while (signed_of(child) < count) {
        u32 child_slot = base + child * 4u;
        const u32 right = child + 1u;
        if (signed_of(right) < count &&
            signed_of(call_address(game, compare, {context, word(game, child_slot), word(game, child_slot + 4u)}).v0) < 0) {
            child = right;
            child_slot = base + child * 4u;
        }
        const Ptr<Object_08B76150_child_slot> parent_slot = address_of(base->child_slots[parent]);
        low_word_before(game, parent * 4u);
        const u32 order = call_address(game, compare, {context, parent_slot->f0[0u], word(game, child_slot)}).v0;
        parent = child;
        child = child * 2u + 1u;
        if (signed_of(order) >= 0) return order;
        const u32 upper = parent_slot->f0[0u];
        const u32 lower = word(game, child_slot);
        parent_slot->f0[0u] = lower;
        put(game, child_slot, upper);
        result = lower;
    }
    return result;
}

// If the object `a0` is set and its first word too, fills the record `a1` (with `a2`, `a3`) and links it at the head of the
// list at 0x08D72CF8, between platform::cpu_suspend_intr and platform::cpu_resume_intr.
GT_FUNCTION(0x08B767D0u, register_object_record, Void, (Game &game, Ptr<Object_08B5F174> object, Ptr<Object_08B5F174> record, Ptr<Object_08B5F174> field_4, Ptr<Object_08B5F174> field_8)) {
    u32 handle = 0u;
    {
        GT_FRAME(0x10u);
        if (object == 0u) return;
        if (object->node_colour == 0u) {
            return;
        }
        record->rightmost.f0 = object;
        record->entry.f0 = 0x7F8u;
        record->node_colour = 0xFFFFFFFFu;
        record->parent.root = pointer_cast<Object_08B5F2B8_1>(field_4);
        record->leftmost.leftmost = field_8;
        handle = platform::cpu_suspend_intr(game);
        record->entry.key = g_record_list_head;
        g_record_list_head = record;
        g_lock_word->token = handle;
    }
    platform::cpu_resume_intr(game, handle);
}

// Compares the values decoded from the two strings `a1` and `a2` (`a0` is passed to the decoder): 1 when the second is
// smaller, -1 when the first is smaller, 0 when equal.
GT_FUNCTION(0x08B773C0u, compare_encoded_values, Word, (Game &game, u32 context, u32 left, u32 right)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const auto decode = [&](Ptr<Object_08B773C0_string_decode> string, u32 out) {
        const u32 header = string + 4u - string->f4;
        const u32 type = get_augmentation_encoding(game, header) & 0xFFu;
        const u32 base = func_08B75EDC(game, type, context);
        read_encoded_value_3(game, type, base, address_of(string->f8), out);
    };
    decode(left, address_of(local_0));
    decode(right, frame.at(4u));
    const u32 first = local_0;
    const u32 second = word(game, frame.at(4u));
    if (second < first) return 1u;
    else if (first < second) return 0xFFFFFFFFu;
    else return 0u;
}

// Allocates (with the reentrancy block `a0`) a header of 0xC bytes followed by `a1` zeroed records of 92 bytes; the header
// holds 0, the count and the data pointer. Returns the block, or 0.
GT_FUNCTION(0x08B783B8u, allocate_record_block, Word, (Game &game, Ptr<u32> reent, u32 count)) {
    GT_FRAME(0x10u);
    const u32 size = count * 92u;
    const Ptr<Object_08B783B8_result> block = gt_libc_malloc_r(game, reent, size + 0xCu);
    if (block != 0u) {
        const Ptr<Object_08B784B0_result> data = address_of(block->record_data);
        block->count = count;
        block->next = 0u;
        block->records = data;
        gt_libc_memset(game, pointer_cast<u8>(data), 0u, size);
    }
    return block;
}

// Calls `a1` on the live entries of the record lists of the block `a0` (unless it is the global one) and then of the global
// block at 0x08CE0E60. Returns the callbacks' results or-ed together.
GT_FUNCTION(0x08B794F4u, for_each_live_record, Word, (Game &game, u32 block, u32 callback)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    if (g_default_thread_data != block) walk_records_134(game.rt, game.ctx, block + 0x25Cu, callback, result);
    walk_records_134(game.rt, game.ctx, g_default_thread_data + 0x25Cu, callback, result);
    return result;
}

// Asks 0x08B79074 (stream `a3`) to consume `a2` items of `a1` bytes from the buffer `a0`. Returns the items done, worked
// out from the bytes left over, or `a2` when it reports no error.
GT_FUNCTION(0x08B79618u, write_stream_blocks, Word, (Game &game, u32 data, u32 item_size, u32 item_count, Ptr<Object_08B6197C_1> stream)) {
    const u32 total = item_count * item_size;
    GT_FRAME(0x30u);
    GT_LOCAL(u32[2], vector, 0u);
    const u32 request = frame.at(8u);
    const u32 remaining = frame.at(0x10u);
    vector[0] = data;
    vector[1] = total;
    put(game, request, address_of(vector[0]));
    put(game, request + 4u, 1u);
    put(game, remaining, total);
    if (write_vectors_to_stream(game, stream, request) == 0u) {
        return item_count;
    }
    const u32 done = total - word(game, remaining);
    // The original traps on a zero item size; 0 is what it would go on to return.
    return item_size != 0u ? done / item_size : 0u;
}

// Writes or reads through 0x08B82344 on the file object `a0` (buffer `a1`, size `a2`). A result >= 0 moves the position at
// +0x50; a negative one clears bit 12 of the flags at +0xC. Returns the result.
GT_FUNCTION(0x08B7B6F0u, read_from_stream_file, Word, (Game &game, Ptr<Object_08B7B6F0> file, u32 buffer, u32 size)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B82344> reent = libc_reent(game);
    const u32 descriptor = static_cast<u32>(file->descriptor);
    const u32 result = read_file_storing_errno(game, reent, descriptor, buffer, size);
    if (signed_of(result) >= 0) file->position = result + file->position;
    else file->flags = with_bit_field(file->flags, 0u, 12u, 1u);
    return result;
}

} // namespace gt::game

