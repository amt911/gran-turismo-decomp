// Functions that share the helpers of this file.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void unlink_node_r25(Game &game, u32 node) {
    const u32 first = word(game, node);
    if (first == node) return;
    put(game, first + 4u, word(game, node + 4u));
    const u32 second = word(game, node + 4u);
    put(game, node + 4u, node);
    put(game, second, first);
    put(game, node, node);
}
static void link_node_r25(Game &game, u32 node, u32 head) {
    const u32 first = word(game, head);
    put(game, node + 4u, head);
    put(game, first + 4u, node);
    const u32 second = word(game, node + 4u);
    put(game, node, first);
    put(game, second, node);
}

} // namespace

// Takes a block descriptor for `size` bytes (for `handle` >= 0 carved from that handle, else with `spare` as the buffer or 0 to
// allocate one; `tag` goes to +0x44), links it into the ring at 0x08D40600 and answers its id at +8, or -1 on failure.
GT_FUNCTION(0x08ADA094u, create_block_entry, Word, (Game &game, u32 handle_arg, u32 spare_arg, u32 size_arg, u32 tag_arg)) {
    const s32 handle = signed_of(handle_arg);
    u32 spare = spare_arg;
    const s32 size = signed_of(size_arg);
    const u32 tag = tag_arg;
    const u32 owner = static_cast<u32>(handle);
    const u32 bytes = static_cast<u32>(size);
    GT_FRAME(0x30u);
    u32 filled = 0u;
    bool taken = false;
    Ptr<Object_08ADA094_candidate> found = 0u;

    const auto unwind = [&]() -> u32 {
        if (taken && handle >= 0) release_entry_reference(game, owner);
        if (filled != 0u) call_hook_if_non_null(game, filled);
        if (found != 0u) {
            call_enter_hook(game);
            unlink_node_r25(game, found);
            link_node_r25(game, found, &g_block_entry_list);
            call_leave_hook(game);
        }
        return 0xFFFFFFFFu;
    };

    if (handle >= 0 && signed_of(get_buffer_size(game, owner)) < size) {
        if ((g_log_flags->flags & 1u) != 0u)
            log_formatted_message(game, g_logger->log_handle, text_08C90B68, 0xB0u, text_08C90C18);
        return unwind();
    }
    call_enter_hook(game);
    const Ptr<Object_08ADA094_candidate> candidate = g_block_entry_candidate;
    if (signed_of(candidate->f8) >= 0) found = candidate;
    if (found != 0u) unlink_node_r25(game, found);
    call_leave_hook(game);
    if (found == 0u) {
        if ((g_log_flags->flags & 2u) != 0u)
            log_formatted_message(game, g_log_target, text_08C90B68, 0xC2u, text_08C90BFC, spare, bytes);
        return unwind();
    }
    if (handle >= 0) {
        if (add_entry_reference(game, owner) == 0u) return unwind();
        const s32 state = signed_of(get_filled_size(game, owner));
        taken = true;
        if (state > 0) {
            if ((g_log_flags->flags & 1u) != 0u)
                log_formatted_message(game, g_logger->log_handle, text_08C90B68, 0xD7u, text_08C90BA0);
            return unwind();
        }
        if (signed_of(get_buffer_size(game, owner)) < size) {
            if ((g_log_flags->flags & 1u) != 0u)
                log_formatted_message(game, g_logger->log_handle, text_08C90B68, 0xDFu, text_08C90BC0, bytes);
            return unwind();
        }
        const Ptr<Object_08ADA094_source> source = get_active_entry(game, owner, 0u);
        const u32 available = source->available;
        const u32 length = source->length;
        const u32 base = source->f28;
        const u32 hook = source->hook;
        const u32 remaining = length - bytes;
        source->available = available - bytes;
        spare = base + remaining;
        source->length = remaining;
        if (hook != 0u || source->rounding != 0u)
            align_buffer_range(game, owner, found->range_start, found->range_end);
    } else if (spare == 0u) {
        filled = allocate_aligned_block_2(game, bytes, 0u);
        spare = filled;
        if (filled == 0u) {
            if ((g_log_flags->flags & 2u) != 0u)
                log_formatted_message(game, g_log_target, text_08C90B68, 0xF9u, text_08C90BE0, bytes);
            return unwind();
        }
    }
    found->f10 = 1u;
    found->owner = owner;
    found->f18 = filled;
    found->spare_2 = spare;
    found->bytes_3 = bytes;
    found->tag = tag;
    found->f54 = 0xFFFFFFFFu;
    found->fC = 1u;
    found->f14 = 0u;
    found->f15 = 0u;
    found->f16 = 0u;
    found->f17 = 0u;
    found->spare_1 = spare;
    found->bytes_1 = bytes;
    found->bytes_2 = bytes;
    found->range_start = 0u;
    found->range_end = 0u;
    found->f38 = 0u;
    found->f3C = 0u;
    found->f40 = 0u;
    found->f48 = 0u;
    found->f4C = 0u;
    found->f50 = 0xFFFFFFFFu;
    call_enter_hook(game);
    unlink_node_r25(game, found);
    link_node_r25(game, found, &g_entry_list);
    call_leave_hook(game);
    return found->f8;
}

} // namespace gt::game
