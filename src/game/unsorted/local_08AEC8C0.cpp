// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Closes the session: releases each active voice's thread and semaphores, frees the record table and the block semaphore.
static void close_voices(Game &game) {
    constexpr u32 kBlock = &g_08D41AD0;
    if (word(game, kBlock + 0x478u) != 0u) {
        for (s32 index = 0; index < s32_at(game, kBlock + 0x47Cu); ++index) {
            const u32 record = word(game, kBlock + 0x478u) + static_cast<u32>(index) * 0x60B0u;
            if (word(game, record) != 0u) {
                if (s32_at(game, record + 0x14u) >= 0)
                    platform::delete_thread(game, word(game, record + 0x14u));
                if (s32_at(game, record + 0x1Cu) >= 0)
                    platform::delete_semaphore(game, word(game, record + 0x1Cu));
                if (s32_at(game, record + 0x18u) >= 0)
                    platform::delete_semaphore(game, word(game, record + 0x18u));
            }
        }
        call_hook_if_non_null(game, word(game, kBlock + 0x478u));
    }
    if (s32_at(game, kBlock + 0x474u) >= 0) platform::delete_semaphore(game, word(game, kBlock + 0x474u));
}

} // namespace

// Opens a session (count, first, second), allocates `count` 0x60B0-byte voice records at 0x08D41AD0 + 0x478 and, for each,
// creates its two semaphores and its worker thread (0x08AED0AC) and starts it. Sets +0x464 to 1 and returns 1, or 0 on failure.
GT_FUNCTION(0x08AEC8C0u, open_voices, Word, (Game &game, u32 count, u32 first, u32 second)) {
    constexpr u32 kBlock = &g_08D41AD0;
    constexpr u32 kRecordSize = 0x60B0u;
    GT_FRAME(0x40u);
    put(game, kBlock + 0x474u, 0xFFFFFFFFu);
    if (first != 2u && second != 2u) {
        const s32 opened = platform::atrac_reinit(game, first, second);
        if (opened < 0) {
            if ((g_log_flags->flags & 1u) != 0u)
                log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0x704u, text_08C92228, opened, first, second);
            close_voices(game);
            return 0u;
        }
        if ((g_log_flags->flags & 4u) != 0u) print_formatted_message(game, text_08C9210C, first, second);
    }
    put(game, kBlock + 0x480u, first);
    put(game, kBlock + 0x484u, second);
    put(game, kBlock + 0x47Cu, count);
    const u32 table = allocate_aligned_block_2(game, count * kRecordSize, 1u);
    put(game, kBlock + 0x478u, table);
    if (table == 0u) {
        close_voices(game);
        return 0u;
    }
    const s32 block_sema = platform::create_semaphore(game, text_08C9213C, 0u, 1, 1, 0u);
    put(game, kBlock + 0x474u, block_sema);
    if (block_sema < 0) {
        if ((g_log_flags->flags & 1u) != 0u)
            log_formatted_message(game, g_logger->log_handle, text_08C91F50, 0x71Du, text_08C92208);
        close_voices(game);
        return 0u;
    }
    const u32 slot = frame.at(0u);
    // Logs the failure of one voice, releases what it had created and closes the session.
    const auto fail = [&](bool logged, u32 line, u32 message) {
        if (logged) log_formatted_message(game, g_logger->log_handle, text_08C91F50, line, message);
        if (s32_at(game, word(game, slot) + 0x14u) >= 0)
            platform::delete_thread(game, word(game, word(game, slot) + 0x14u));
        if (s32_at(game, word(game, slot) + 0x1Cu) >= 0)
            platform::delete_semaphore(game, word(game, word(game, slot) + 0x1Cu));
        if (s32_at(game, word(game, slot) + 0x18u) >= 0)
            platform::delete_semaphore(game, word(game, word(game, slot) + 0x18u));
        close_voices(game);
    };
    const auto logging = [&]() { return (g_log_flags->flags & 1u) != 0u; };
    for (s32 index = 0; index < s32_at(game, kBlock + 0x47Cu); ++index) {
        const Ptr<Object_08AEC8C0_record> record = word(game, kBlock + 0x478u) + static_cast<u32>(index) * kRecordSize;
        put(game, slot, record);
        record->index = static_cast<u32>(index);
        record->f10 = 1u;
        record->f2C = 0xFFFFFFFFu;
        record->f18 = 0xFFFFFFFFu;
        record->f1C = 0xFFFFFFFFu;
        record->f14 = 0xFFFFFFFFu;
        const s32 first_sema = platform::create_semaphore(game, text_08C92164, 0u, 0, 1, 0u);
        record->f18 = first_sema;
        if (first_sema < 0) {
            fail(logging(), 0x738u, text_08C921E8);
            return 0u;
        }
        const Ptr<Object_08AEC8C0_current> current = word(game, slot);
        const s32 second_sema = platform::create_semaphore(game, text_08C92178, 0u, 1, 1, 0u);
        current->second_semaphore = second_sema;
        if (second_sema < 0) {
            fail(logging(), 0x743u, text_08C921C8);
            return 0u;
        }
        const u32 priority = word(game, kBlock + 0x46Cu);
        const u32 stack_size = word(game, kBlock + 0x470u);
        const Ptr<Object_08AEC8C0_worker> worker = word(game, slot);
        const s32 thread = platform::create_thread(game, text_08C92154, 0x08AED0ACu, priority, stack_size, 0u, 0u);
        worker->f14 = thread;
        if (thread < 0) {
            fail(logging(), 0x751u, text_08C921A8);
            return 0u;
        }
        const s32 started = platform::start_thread(game, word(game, word(game, slot) + 0x14u), 4, slot);
        if (started < 0) {
            fail(logging(), 0x757u, text_08C9218C);
            return 0u;
        }
        put(game, word(game, slot), 1u);
    }
    put(game, kBlock + 0x464u, 1u);
    return 1u;
}

} // namespace gt::game
