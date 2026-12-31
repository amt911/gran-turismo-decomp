// Structured rewrites of functions from 08AED688 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D42.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AED688 {

using namespace gt::game::structured;

} // namespace st_08AED688
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AED688;

// Reads `length` bytes at `offset` of the file in *handle_slot into `buffer`, retrying (and reopening the file `path` when the drive
// allows it) until all of it arrives or *stop turns non-zero.
GT_FUNCTION(0x08AEE934u, read_file_with_retry_2, Void, (Game &game, Ptr<Object_08838DA8_1> path, Ptr<Object_08AEE934_1> handle_slot, Ptr<u32> offset, u32 buffer, u32 length, Ptr<Object_08AEE6E0> stop)) {
    GT_FRAME(0x40u);
    const bool has_data = signed_of(length) > 0;
    if (stop->stop_flag != 0u) return;
    put(game, frame.at(4u), has_data ? 1u : 0u);
    for (;;) {
        if (matches_six_byte_prefix(game, path) != 0u) {
            const u32 answer = wait_for_disc_ready(game);
            if (answer == 0u) return;
        }
        const u32 handle = handle_slot->handle;
        const s64 place = platform::lseek(game, handle, signed_of(offset), 0);
        u32 moved = static_cast<u32>(place);
        if (place >= 0) {
            if (word(game, frame.at(4u)) == 0u) {  // reloaded: the slot sits next to the out word of 0x08AEE744
                moved = 0u;
            } else {
                u32 done = 0u;
                for (;;) {
                    const u32 got = platform::read(game, handle, buffer + done, length - done);
                    done += got;
                    if (signed_of(got) < 0) {
                        moved = got;
                        break;
                    }
                    if (signed_of(done) >= signed_of(length)) {
                        moved = done;
                        break;
                    }
                }
            }
        }
        if (moved == length) return;
        if ((g_log_flags->flags & 1u) != 0u) {
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xC28u, text_08C92524, path, moved);
        }
        bool reopened = false;
        if (signed_of(moved) < 0) {
            if (matches_four_byte_prefix(game, path) != 0u) {
                close_file_with_error_log(game, path, handle_slot->handle);
                platform::delay_thread(game, 10000u);
                const u32 old_handle = handle_slot->handle;
                handle_slot->handle = 0xFFFFFFFFu;
                open_file_with_retry(game, path, address_of(handle_slot->handle), frame.at(0u), stop);
                if ((g_log_flags->flags & 4u) != 0u) {
                    print_formatted_message(game, text_08C92510, old_handle, u32(handle_slot->handle));
                }
                reopened = true;
            }
        }
        if (!reopened) wait_for_nonzero_word(game, stop);
        const u32 stop_now = stop->stop_flag;
        if (stop_now != 0u) return;
    }
}

// Sets up the subsystem: 0x08AD8960(arg0, 0x08C925D4, &0x08D42014, 2) reads the count, 0x08AD84B4(count * 64, 1)
// allocates the block kept at 0x08D42010, the two list heads at 0x08D42018/0x08D42028 are initialised and filled by
// 0x08AD8C18, and the handles from platform::create_semaphore / platform::create_event_flag go to 0x08D42008/0x08D4200C. Returns 1, or on any failure
// calls 0x08AEFF5C (after logging through 0x08AD83B8 when bit 0 of 0x08CDFB3C is set) and returns 0.
GT_FUNCTION(0x08AEFE28u, initialize_channels, Word, (Game &game, Ptr<s8> cursor)) {
    constexpr u32 kCount = &g_active_record_count;
    constexpr u32 kBlock = &g_active_record_block;
    constexpr u32 kFirstHandle = &g_channel_semaphore;
    constexpr u32 kSecondHandle = &g_channel_event_flag;
    constexpr u32 kFirstHead = &g_channel_list_head;
    constexpr u32 kSecondHead = &g_channel_free_list;
    GT_FRAME(0x10u);
    Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    get_string_or_default_3(game, cursor, text_08C925D4, kCount, 2u);
    const u32 block = allocate_aligned_block_2(game, word(game, kCount) * 0x40u, 1u);
    put(game, kBlock, block);
    if (block == 0u) {
        shut_down_channels(game);
        return 0u;
    }
    const u32 count = word(game, kCount);
    put(game, kSecondHead, kSecondHead);
    put(game, kSecondHead + 8u, 0xFFFFFFFFu);
    put(game, kSecondHead + 0xCu, 0u);
    put(game, kFirstHead + 4u, kFirstHead);
    put(game, kFirstHead + 8u, 0xFFFFFFFFu);
    put(game, kFirstHead + 0xCu, 0u);
    put(game, kSecondHead + 4u, kSecondHead);
    put(game, kFirstHead, kFirstHead);
    append_nodes_to_list(game, kSecondHead, block, count, 0x40u);
    const s32 first = platform::create_semaphore(game, text_08C925E4, 0u, 1, 1, 0u);
    put(game, kFirstHandle, first);
    if (first < 0) {
        if ((g_log_flags->flags & 1u) != 0u) log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xF3Bu, text_08C925FC);
        shut_down_channels(game);
        return 0u;
    }
    const s32 second = platform::create_event_flag(game, text_08C925F0, 0x200u, 0u, 0u);
    put(game, kSecondHandle, second);
    if (second < 0) {
        if ((g_log_flags->flags & 1u) != 0u) log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0xF3Bu, text_08C925FC);
        shut_down_channels(game);
        return 0u;
    }
    return 1u;
}

} // namespace gt::game

