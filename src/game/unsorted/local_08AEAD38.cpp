// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/shared.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/sound/channels.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 teardown_block(Game &game) {
    constexpr u32 kBlock = &g_08D41AD0;
    put(game, kBlock + 0x90u, 0u);
    stop_thread(game, kBlock + 0x64u);
    stop_thread(game, kBlock + 0x3Cu);
    release_sound_system_global(game);
    destroy_record_table(game);
    if (word(game, kBlock + 0x498u) != 0u) (void)shut_down_sas(game);
    shut_down_channels(game);
    shut_down_sound_session(game);
    sound::release_channels(game);
    platform::delete_lw_mutex(game, kBlock + 0x10u);
    const u32 sema = word(game, kBlock + 0xCu);
    if (!(static_cast<s32>(sema) < 0)) platform::delete_semaphore(game, sema);
    return 0u;
}

} // namespace

GT_FUNCTION(0x08AEAD38u, initialize_audio_system, Word, (Game &game, Ptr<s8> handle)) {
    constexpr u32 kBlock = &g_08D41AD0;
    constexpr u32 kDebugFlags = &g_log_flags;
    constexpr u32 kDebugContext = &g_logger;
    constexpr u32 kDebugFile = text_08C91F50;
    GT_FRAME(0x50u);
    // Setting slots in the frame.
    GT_LOCAL(Object_08AD8960_2, list_count, 0u);
    GT_LOCAL(Object_08AD8960_2, stream_count, 4u);
    GT_LOCAL(Object_08AD8960_2, voices_a, 8u);
    GT_LOCAL(Object_08AD8960_2, voices_b, 0xCu);
    GT_LOCAL(Object_08AD8960_2, extra_count, 0x10u);
    GT_LOCAL(Object_08AD8960_2, list_size, 0x14u);
    GT_LOCAL(Object_08AD8960_2, first_size, 0x18u);
    GT_LOCAL(Object_08AD8960_2, second_size, 0x1Cu);
    GT_LOCAL(Object_08AD8960_2, two_lists, 0x20u);
    GT_LOCAL(Object_08AD8960_2, second_rate, 0x24u);

    stream_count.count = 0x100u;
    list_size.count = 0x10u;
    second_rate.count = 0x3E8u;
    list_count.count = 0u;
    extra_count.count = 0u;
    two_lists.count = 1u;
    gt_libc_memset(game, kBlock, 0u, 0x568u);
    put(game, kBlock + 0x4BCu, 1u);
    put(game, kBlock + 0xCu, 0xFFFFFFFFu);

    const auto setting = [&](Ptr<u8> name, Ptr<Object_08AD8960_2> destination, u32 fallback) {
        get_string_or_default_3(game, handle, name, destination, fallback);
    };
    setting(text_08C91DEC, kBlock + 0x4u, 1u);
    setting(text_08C91E00, kBlock + 0x498u, 1u);
    setting(text_08C91E10, &list_count, 0x20u);
    setting(text_08C91E24, &stream_count, 0x100u);
    setting(text_08C91E38, &voices_a, 2u);
    setting(text_08C91E4C, &voices_b, 2u);
    setting(text_08C91E60, &extra_count, voices_a.count + voices_b.count);
    setting(text_08C91E74, kBlock + 0x46Cu, 0x10u);
    setting(text_08C91E84, kBlock + 0x468u, 1u);
    setting(text_08C91E94, kBlock + 0x470u, 0xC000u);
    setting(text_08C91EA8, kBlock + 0x4D8u, 0u);
    setting(text_08C91EB8, &list_size, 0x10u);
    setting(text_08C91EC8, &first_size, 0u);
    setting(text_08C91ED8, &second_size, 1u);
    setting(text_08C91EE8, &two_lists, 0u);
    setting(text_08C91EFC, &second_rate, 0x3E8u);
    setting(text_08C91F10, kBlock + 0x94u, 0x4000u);
    setting(text_08C91F24, kBlock + 0x30u, 1u);

    const s32 wanted = static_cast<s32>(list_count.count);
    list_count.count = wanted < 0 ? 0u : static_cast<u32>(wanted < 0x20 ? wanted : 0x20);

    const s32 mode = static_cast<s32>(word(game, kBlock + 0x30u));
    if (mode == 0) {
        put(game, kBlock + 0x38u, 0x08AEB734u);
        put(game, kBlock + 0x34u, 0x08AEB6ECu);
    } else if (mode == 1) {
        put(game, kBlock + 0x38u, 0x08AEB798u);
        put(game, kBlock + 0x34u, 0x08AEB770u);
    } else if (mode == 2) {
        put(game, kBlock + 0x38u, 0x08AEB7E4u);
        put(game, kBlock + 0x34u, 0x08AEB7BCu);
    }

    const s32 sema = platform::create_semaphore(game, text_08C91F34, 0u, 1, 1, 0u);
    put(game, kBlock + 0xCu, sema);
    if ((sema < 0)) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kDebugContext), kDebugFile, 0x20Fu, text_08C91F90);
    }
        return teardown_block(game);
    }
    if (platform::create_lw_mutex(game, kBlock + 0x10u, text_08C91F40, 0u, 0, 0u) < 0) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kDebugContext), kDebugFile, 0x21Cu, text_08C91F70);
    }
        return teardown_block(game);
    }
    if (sound::start_channels(game) != 0u) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kDebugContext), kDebugFile, 0x224u, text_08C91F5C);
    }
        return teardown_block(game);
    }
    if (initialize_file_request_worker(game, handle, extra_count.count) == 0u ||
        initialize_channels(game, handle) == 0u) {
        return teardown_block(game);
    }
    if (word(game, kBlock + 0x498u) != 0u &&
        initialize_sas_system(game, list_count.count, stream_count.count) == 0u) {
        return teardown_block(game);
    }
    if (word(game, kBlock + 0x468u) != 0u &&
        open_voices(game, extra_count.count, voices_a.count, voices_b.count) == 0u) {
        return teardown_block(game);
    }
    if (allocate_numbered_entry_table(game, list_count.count + extra_count.count) == 0u) {
        return teardown_block(game);
    }

    const u32 first_end = set_range_entries(game, 0u, 0u, 0u);
    const u32 second_end = first_end + set_range_entries(game, 1u, first_end, list_count.count);
    set_range_entries(game, 2u, second_end, extra_count.count);
    put(game, kBlock + 0x9Cu, func_08AE9528(game));
    put(game, kBlock + 0xA0u, func_08AE9534(game));
    for (s32 index = 0; index < static_cast<s32>(list_count.count); ++index) {
        const Ptr<Object_08AEAD38_entry> entry = static_cast<u32>(index) * 0x38u + word(game, kBlock + 0x9Cu);
        entry->index = static_cast<u32>(index);
    }
    put(game, kBlock + 0x90u, 1u);

    if (two_lists.count != 0u) {
        if (start_task_thread(game, kBlock + 0x3Cu, 1u, list_size.count, first_size.count, stream_count.count, 0u, 0u) == 0u ||
            start_task_thread(game, kBlock + 0x64u, 2u, list_size.count, second_size.count, 0x400u, 1u, second_rate.count) == 0u) {
            return teardown_block(game);
        }
        put(game, kBlock + 0x8Cu, 2u);
    } else {
        if (start_task_thread(game, kBlock + 0x3Cu, 0u, list_size.count, first_size.count, stream_count.count, 0u, 0u) == 0u) {
            return teardown_block(game);
        }
        put(game, kBlock + 0x8Cu, 1u);
    }
    put(game, kBlock, 1u);
    return 1u;
}

} // namespace gt::game
