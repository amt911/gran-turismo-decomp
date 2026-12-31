// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

namespace {

bool start_objects(Game &game) {
    constexpr u32 kLogFlag = &g_log_flags;
    constexpr u32 kLogger = &g_logger;
    constexpr u32 kSourceFile = text_08C91F50;
    constexpr u32 kState = &g_08D41AD0;
    const auto log = [&](u32 line, u32 message) {
        if ((word(game, kLogFlag) & 1u) != 0u) (void)log_formatted_message(game, word(game, kLogger), kSourceFile, line, message);
    };
    const auto failed = [](u32 handle) { return static_cast<s32>(handle) < 0; };

    u32 handle = platform::create_semaphore(game, text_08C923CC, 0u, 0, word(game, kState + 0x504u) + 1u, 0u);
    put(game, kState + 0x4F0u, handle);
    if (failed(handle)) {
        log(0xB37u, text_08C92490);
        return false;
    }
    const u32 slots = word(game, kState + 0x504u);
    handle = platform::create_semaphore(game, text_08C923E4, 0u, slots, slots, 0u);
    put(game, kState + 0x4F4u, handle);
    if (failed(handle)) {
        log(0xB37u, text_08C92490);
        return false;
    }
    handle = platform::create_semaphore(game, text_08C923FC, 0u, 1, 1, 0u);
    put(game, kState + 0x4F8u, handle);
    if (failed(handle)) {
        log(0xB37u, text_08C92490);
        return false;
    }
    handle = platform::create_event_flag(game, text_08C92414, 0x200u, 0u, 0u);
    put(game, kState + 0x4FCu, handle);
    if (failed(handle)) {
        log(0xB37u, text_08C92490);
        return false;
    }
    handle = platform::create_thread(game, text_08C9242C, 0x08AEEB08u, word(game, kState + 0x4E0u), word(game, kState + 0x4E4u), 0u, 0u);
    put(game, kState + 0x4ECu, handle);
    if (failed(handle)) {
        log(0xB3Fu, text_08C92468);
        return false;
    }
    if (failed(static_cast<u32>(platform::start_thread(game, handle, 0, 0u)))) {
        log(0xB45u, text_08C92440);
        return false;
    }
    return true;
}

} // namespace

GT_FUNCTION(0x08AEE144u, initialize_file_request_worker, Word, (Game &game, Ptr<s8> owner, u32 count)) {
    constexpr u32 kTables = &g_file_request_tables;
    constexpr u32 kState = &g_08D41AD0;
    constexpr u32 kLogFlag = &g_log_flags;
    constexpr u32 kLogger = &g_logger;
    constexpr u32 kSourceFile = text_08C91F50;
    GT_FRAME(0x10u);
    get_string_or_default_3(game, owner, text_08C92378, kTables, 0x10u);
    get_string_or_default_3(game, owner, text_08C9238C, kTables + 4u, 0x4000u);

    const Ptr<Object_08AEE144_record> record = kState + 0x514u;  // the last-event record, addressed from its own base
    record->f1C = 0u;
    put(game, kState + 0x518u, 0xFFFFFFFFu);
    put(game, kState + 0x4E8u, 1u);
    for (u32 offset = 0x4ECu; offset <= 0x4FCu; offset += 4u) put(game, kState + offset, 0xFFFFFFFFu);
    put(game, kState + 0x500u, 0u);
    put(game, kState + 0x504u, count);
    put(game, kState + 0x508u, 0u);
    put(game, kState + 0x50Cu, 0u);
    put(game, kState + 0x510u, 0u);
    for (u32 offset = 0x8u; offset <= 0x18u; offset += 4u) put(game, record + offset, 0u);
    record->f0 = 0xFFFFFFFFu;
    const u32 ring = allocate_aligned_block_2(game, count << 5, 1u);
    put(game, kState + 0x500u, ring);

    if (ring != 0u) {
        if (start_objects(game)) {
            put(game, kState + 0x4DCu, 1u);
            return 1u;
        }
    } else {
        if ((word(game, kLogFlag) & 1u) != 0u) {
            log_formatted_message(game, word(game, kLogger), kSourceFile, 0xB2Cu, text_08C923A0, word(game, kState + 0x504u));
        }
    }

    // Cleanup: each live handle is deleted and reset to -1 (which v1 keeps).
    const auto drop = [&](u32 offset, u32 destroy) {
        const u32 handle = word(game, kState + offset);
        if (static_cast<s32>(handle) < 0) return;
        call_address(game, destroy, {handle});
        put(game, kState + offset, 0xFFFFFFFFu);
    };
    drop(0x4ECu, platform::stub::delete_thread);
    drop(0x4FCu, platform::stub::delete_event_flag);
    drop(0x4F8u, platform::stub::delete_semaphore);
    drop(0x4F4u, platform::stub::delete_semaphore);
    drop(0x4F0u, platform::stub::delete_semaphore);
    const u32 pool = word(game, kState + 0x500u);
    if (pool != 0u) {
        call_hook_if_non_null(game, pool);
        put(game, kState + 0x500u, 0u);
    }
    return 0u;
}

} // namespace gt::game
