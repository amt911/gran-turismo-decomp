// Functions that share the helpers of this file.
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/memory.hpp"
#include "gt/platform/sound.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 stop_player(Game &game, u32 player) {
    release_atrac_id_2(game, player);
    cancel_requests_by_key(game, word(game, player + 4u));
    const u32 position = word(game, player + 0x2Cu);
    if (static_cast<s32>(position) >= 0) {
        replace_queued_request(game, word(game, player + 4u), word(game, player + 0x20u), position);
        put8(game, player + 0x3Fu, 0u);
        put(game, player + 0x2Cu, 0xFFFFFFFFu);
    }
    const u32 channel = word(game, player + 0x208Cu);
    if (static_cast<s32>(channel) >= 0) {
        release_entry_reference(game, channel);
        put(game, player + 0x208Cu, 0xFFFFFFFFu);
    }
    put8(game, player + 0x38u, 0u);
    return platform::wait_semaphore(game, word(game, player + 0x18u), 1, 0u);
}

bool wait_stream_idle(Game &game, u32 player) {
    constexpr u32 kPollMicroseconds = 0x2710u;
    while (check_or_wait_request(game, word(game, player + 4u), 0u) != 0u) {
        if (u8_at(game, player + 0x3Au) != 0u) {
            stop_player(game, player);
            return false;
        }
        platform::delay_thread(game, kPollMicroseconds);
    }
    return true;
}

bool stream_step(Game &game, u32 player, u32 locals, u32 buffer) {
    constexpr u32 kPollMicroseconds = 0x2710u;
    constexpr u32 kDebugFlags = &g_log_flags;
    constexpr u32 kLogger = &g_logger;
    constexpr u32 kSourceName = text_08C91F50;
    const u32 available_out = locals;          // sp + 0x2040
    const u32 samples_out = locals + 0x04u;    // sp + 0x2044
    const u32 more_out = locals + 0x08u;       // sp + 0x2048
    const u32 flag_out = locals + 0x0Cu;       // sp + 0x204C
    const u32 extra_out = locals + 0x10u;      // sp + 0x2050
    const u32 data_out = locals + 0x14u;       // sp + 0x2054
    const u32 bytes_out = locals + 0x18u;      // sp + 0x2058
    const u32 position_out = locals + 0x1Cu;   // sp + 0x205C

    if (u8_at(game, player + 0x3Au) != 0u) {
        stop_player(game, player);
        return false;
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x3Cu))))) != 0u || static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x37u))))) != 0u) return true;

    if (static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x34u)))))) < 0) {
        if (acquire_atrac_id(game, player) == 0u) return true;
        const u32 channel = word(game, player + 0x208Cu);
        if (static_cast<s32>(channel) >= 0) {
            if (flag_entry_without_overlap(game, channel) == 0u) {
                while (flag_entry_without_overlap(game, word(game, player + 0x208Cu)) == 0u) {
                    if (u8_at(game, player + 0x3Au) != 0u) {
                        stop_player(game, player);
                        return false;
                    }
                    platform::delay_thread(game, kPollMicroseconds);
                }
            }
        }
        s32 length = static_cast<s32>(word(game, player + 0x2088u));
        const s32 limit = static_cast<s32>(word(game, player + 0x28u));
        const u32 mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x36u)))));
        if (limit < length) length = limit;

        if (mode == 0u) {
            gt_libc_memcpy(game, word(game, player + 0x2084u), word(game, player + 0x20u), static_cast<u32>(length));
        } else if (mode == 1u) {
            push_type_zero_request(game, word(game, player + 4u), word(game, player + 0x20u), player + 0x2Cu, available_out);
            if (!wait_stream_idle(game, player)) return false;
            const u32 position = word(game, player + 0x2Cu);
            if (static_cast<s32>(position) < 0) {
                put8(game, player + 0x37u, 1u);
                if (u8_at(game, player + 0x3Au) != 0u) {
                    stop_player(game, player);
                    return false;
                }
                return true;
            }
            const s32 available = static_cast<s32>(word(game, available_out));
            if (available < length) length = available;
            push_type_two_request(game, word(game, player + 4u), word(game, player + 0x20u), position, word(game, player + 0x24u), word(game, player + 0x2084u), static_cast<u32>(length));
            if (!wait_stream_idle(game, player)) return false;
        }

        platform::dcache_writeback_invalidate_all(game);
        u32 error = platform::atrac_set_data(game, static_cast<s8>(u8_at(game, (player + 0x34u))), word(game, player + 0x2084u), static_cast<u32>(length));
        if (static_cast<s32>(error) < 0) {
            if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x89Cu, text_08C9224C, error);
    }
            put8(game, player + 0x3Cu, 1u);
            return true;
        }
        const u32 loops = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x3Eu)))));
        if (static_cast<s32>(loops) >= 0) {
            error = platform::atrac_set_loop_num(game, static_cast<s8>(u8_at(game, (player + 0x34u))), loops != 0u ? loops : 0xFFFFFFFFu);
            if (static_cast<s32>(error) < 0) {
                if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x8A7u, text_08C922EC, error);
    }
                put8(game, player + 0x3Cu, 1u);
                return true;
            }
        }
    }

    u32 error = platform::atrac_get_next_sample(game, static_cast<s8>(u8_at(game, (player + 0x34u))), samples_out);
    if (static_cast<s32>(error) < 0) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x8B4u, text_08C922D0, error);
    }
        put8(game, player + 0x3Cu, 1u);
        return true;
    }
    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x3Du))))) != 0u) {
        platform::atrac_get_remain_frame(game, static_cast<s8>(u8_at(game, (player + 0x34u))), more_out);
    } else {
        put(game, more_out, 1u);
    }
    const s32 samples = static_cast<s32>(word(game, samples_out));

    bool decode = false;
    if (samples > 0) {
        const s32 room = static_cast<s32>(func_08AECEBC(game, player));
        decode = room >= static_cast<s32>(static_cast<u32>(samples) << 2) && word(game, more_out) != 0u;
    }
    if (decode) {
        error = platform::atrac_decode_data(game, static_cast<s8>(u8_at(game, (player + 0x34u))), buffer, samples_out, flag_out, extra_out);
        if (static_cast<s32>(error) < 0) {
            if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x8CFu, text_08C922B8, error);
    }
            put8(game, player + 0x3Cu, 1u);
            return true;
        }
        write_ring_buffer(game, player, buffer, word(game, samples_out));
        put8(game, player + 0x3Du, 1u);
        if (word(game, flag_out) != 0u) {
            release_atrac_id_2(game, player);
            cancel_requests_by_key(game, word(game, player + 4u));
            const u32 position = word(game, player + 0x2Cu);
            if (static_cast<s32>(position) >= 0) {
                replace_queued_request(game, word(game, player + 4u), word(game, player + 0x20u), position);
                put8(game, player + 0x3Fu, 0u);
                put(game, player + 0x2Cu, 0xFFFFFFFFu);
            }
            put8(game, player + 0x3Cu, 1u);
            return false;
        }
    }

    if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x36u))))) == 1u && static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x3Fu))))) != 0u) {
        if (check_or_wait_request(game, word(game, player + 4u), 0u) != 0u) return true;
        platform::dcache_writeback_invalidate_all(game);
        error = platform::atrac_add_stream_data(game, static_cast<s8>(u8_at(game, (player + 0x34u))), word(game, player + 0x60A0u));
        if (static_cast<s32>(error) < 0) {
            if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x901u, text_08C9227C, error);
    }
            put8(game, player + 0x3Cu, 1u);
            return true;
        }
        put8(game, player + 0x3Fu, 0u);
    }

    error = platform::atrac_get_stream_data_info(game, static_cast<s8>(u8_at(game, (player + 0x34u))), data_out, bytes_out, position_out);
    if (static_cast<s32>(error) < 0) {
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x90Du, text_08C92298, error);
    }
        put8(game, player + 0x3Cu, 1u);
        return true;
    }
    const u32 bytes = word(game, bytes_out);
    if (static_cast<s32>(bytes) <= 0) return true;
    const u32 kind = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (player + 0x36u)))));
    const u32 position = word(game, position_out);
    if (kind == 0u) {
        gt_libc_memcpy(game, word(game, data_out), word(game, player + 0x20u) + position, bytes);
        platform::dcache_writeback_invalidate_all(game);
        error = platform::atrac_add_stream_data(game, static_cast<s8>(u8_at(game, (player + 0x34u))), word(game, bytes_out));
        if (static_cast<s32>(error) >= 0) return false;
        if ((word(game, kDebugFlags) & 1u) != 0u) {
        log_formatted_message(game, word(game, kLogger), kSourceName, 0x91Eu, text_08C9227C, error);
    }
        put8(game, player + 0x3Cu, 1u);
        return true;
    }
    if (kind == 1u) {
        push_type_two_request(game, word(game, player + 4u), word(game, player + 0x20u), word(game, player + 0x2Cu), word(game, player + 0x24u) + position, word(game, data_out), bytes);
        const u32 queued = word(game, bytes_out);
        put8(game, player + 0x3Fu, static_cast<u8>(kind));
        put(game, player + 0x60A0u, queued);
        return false;
    }
    return true;
}

} // namespace

GT_FUNCTION(0x08AED0ACu, run_stream_thread, Word, (Game &game, u32, Ptr<Object_08AED0AC_1> holder)) {
    constexpr u32 kPollMicroseconds = 0x2710u;
    constexpr u32 kDebugFlags = &g_log_flags;
    GT_FRAME(0x2090u);
    const u32 buffer = frame.at(0x3Fu) & ~63u;
    const Ptr<Object_08AEC6F8> player = holder->player;
    while (player->f10 != 0u) {
        platform::wait_semaphore(game, player->stream_semaphore, 1, 0u);
        platform::signal_semaphore(game, player->stream_semaphore, 1);
        if (player->f10 == 0u) break;
        if (stream_step(game, player, frame.at(0x2040u), buffer)) {
            platform::delay_thread(game, kPollMicroseconds);
        }
    }
    if ((word(game, kDebugFlags) & 4u) != 0u) {
        const u32 value = platform::get_thread_stack_free_size(game, 0);
        print_formatted_message(game, text_08C92260, value, static_cast<u32>(g_stream_thread_message_value));
    }
    return 0u;
}

} // namespace gt::game
