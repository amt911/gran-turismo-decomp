// Structured rewrites of functions from 08AE9CD8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C91.hpp"
#include "gt/globals/08C92.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D41.hpp"
#include "gt/types/08AE.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/threads.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Copies the text a0 into a1 (limit a2), skipping leading characters accepted by the set t0 and stopping at one accepted
// by t1 or a3, then trims trailing characters of set t0 from the copy. Returns the source past the next run of set t0.
GT_FUNCTION(0x08AEAB24u, copy_token_bounded, Word, (Game &game, Ptr<s8> source, Ptr<s8> dest, u32 limit, Ptr<u8> end_set, Ptr<u8> skip_set, Ptr<u8> abort_set)) {
    GT_FRAME(0x30u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u},
                                       {21u, 0x14u}, {22u, 0x18u}, {23u, 0x1Cu}, {31u, 0x20u}});
    const auto in_set = [&](Ptr<u8> set, s32 character) {
        return find_char_in_string(game, set, static_cast<u32>(character)) != 0u;
    };
    s32 c = *source;
    while (c != 0) {
        if (!in_set(skip_set, c)) {
            c = *source;
            break;
        }
        ++source;
        c = *source;
    }
    u32 out = dest;
    s32 written = 0;
    if (c != 0) {
        const s32 room = signed_of(limit - 1u);
        do {
            if (in_set(abort_set, c)) {
                source = pointer_cast<s8>(table_08C91D1C);
                break;
            }
            if (in_set(end_set, *source)) {
                ++source;
                break;
            }
            bool copy = false;
            if (out != 0u) {
                copy = written < room;
                ++written;
            }
            if (copy) {
                const u32 lead = u8(*source);
                if (static_cast<s8>(lead) < 0) {
                    *Ptr<s8>{out} = lead;
                    ++out;
                    ++source;
                }
                *Ptr<s8>{out} = u8(*source);
                ++out;
                ++source;
            } else {
                source += *source < 0 ? 2u : 1u;
            }
            c = *source;
        } while (c != 0);
    }
    if (dest != 0u) {
        *Ptr<s8>{out} = 0u;
        Ptr<s8> keep = dest;
        if (*dest != 0) {
            Ptr<s8> cursor = dest;
            do {
                const bool trimmed = in_set(skip_set, *cursor);
                const Ptr<s8> next = cursor + (*cursor < 0 ? 2u : 1u);
                if (!trimmed) keep = cursor;
                cursor = next;
            } while (*cursor != 0);
        }
        keep[1u] = 0u;
    }
    for (;;) {
        c = *source;
        if (c == 0 || !in_set(skip_set, c)) break;
        ++source;
    }
    return source;
}

// Services the subsystem records under the lock G+0x49C: handles each record's flags (0x1800, 0x3C0, 0x400, bit 1
// mode machine, bit 5), steps the counter, releases the lock, gets a mask (0x08B83C2C when b, else 0x08B83C84),
// clears byte +0 of the selected records and returns 0.
GT_FUNCTION(0x08AEC210u, update_voices_and_render, Void, (Game &game, Ptr<Object_08AEC210> a, u32 b)) {
    constexpr Ptr<Object_08AEC210_g> g = pointer_cast<Object_08AEC210_g>(&g_08D41AD0);
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Saved saved(game.rt, game.ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {20u, 0x20u},
                                       {21u, 0x24u}, {22u, 0x28u}, {23u, 0x2Cu}, {30u, 0x30u}, {31u, 0x34u}});
    local_0 = a;
    local_4 = b;
    platform::wait_semaphore(game, g->f49C, 1, 0u);
    const s32 total = static_cast<s32>(g->f4B4);
    if (total > 0) {
        u32 index = 0u;
        u32 offset = 0u;
        do {
            const Ptr<Object_08AEC210_record> record = g->f4B0 + offset;
            u32 flags = record->f38.f0;
            if (flags != 0u) {
                const Ptr<Object_08AEC210_state> state = address_of(record->f38);
                record->f38.f0 = 0u;
                if ((flags & 0x1800u) != 0u) {
                    u32 low = state->f2C;
                    u32 high = state->f30;
                    if ((low | high) == 0u) {
                        low = 0x80FFu;
                        high = 0x9FC3u;
                    }
                    set_voice_simple_adsr(game, index, low, high);
                }
                if ((flags & 0x3C0u) != 0u) {
                    set_voice_volume_2(game, index, state->f18, state->f1C, state->f20, state->f24);
                }
                if ((flags & 0x400u) != 0u) set_voice_pitch(game, index, state->f28);
                if ((flags & 2u) != 0u) {
                    const u32 mode = state->f4;
                    if (mode == 1u) {
                        if (record->f1 != 0) {
                            set_voice_pause(game, index, 0u);
                            record->f1 = 0u;
                        }
                        if (record->f0 != 0) set_voice_key_off(game, index);
                        set_voice_noise(game, index, state->f10);
                        if (static_cast<s32>(set_voice_key_on(game, index)) < 0) {
                            set_voice_key_off(game, index);
                            set_voice_key_on(game, index);
                        }
                        record->f0 = mode;
                    } else if (static_cast<s32>(mode) < 2) {
                        if (mode == 0u) {
                            if (record->f1 != 0) {
                                set_voice_pause(game, index, 0u);
                                record->f1 = 0u;
                            }
                            if (record->f0 != 0) set_voice_key_off(game, index);
                            set_voice_data(game, index, state->f8, state->fC, 1u);
                            if (static_cast<s32>(set_voice_key_on(game, index)) < 0) {
                                set_voice_key_off(game, index);
                                set_voice_key_on(game, index);
                            }
                            record->f0 = 1u;
                        }
                    } else if (mode == 2u) {
                        flags &= ~0x20u;
                        if (record->f1 != 0) {
                            set_voice_volume_2(game, index, 0u, 0u, 0u, 0u);
                            set_voice_pause(game, index, 0u);
                            record->f1 = 0u;
                            set_voice_key_off(game, index);
                            record->f0 = 0u;
                        } else {
                            set_voice_key_off(game, index);
                        }
                    } else if (mode == 3u) {
                        flags &= ~0x20u;
                        if (record->f1 != 0) {
                            set_voice_volume_2(game, index, 0u, 0u, 0u, 0u);
                            set_voice_pause(game, index, 0u);
                            record->f1 = 0u;
                            set_voice_key_off(game, index);
                            record->f0 = 0u;
                        } else {
                            set_voice_simple_adsr(game, index, 0x80FFu, 0x9FE6u);
                            set_voice_key_off(game, index);
                            record->f0 = 0u;
                        }
                    }
                }
                if ((flags & 0x20u) != 0u) {
                    const u32 value = state->f14;
                    if (static_cast<u32>(record->f1) != value) {
                        set_voice_pause(game, index, value);
                        record->f1 = value;
                    }
                }
            }
            ++index;
            offset += 0x6Cu;
        } while (static_cast<s32>(index) < static_cast<s32>(g->f4B4));
    }
    const u32 counter = g->f4BC;
    g->f4BC = counter + 1u;
    g->f4C0 = counter;
    platform::signal_semaphore(game, g->f49C, 1);
    u32 mask;
    if (local_4 != 0u) {
        mask = render_sas_output(game, local_0);
        if (static_cast<s32>(mask) < 0 && (g_08CDFB3C->f0 & 1u) != 0u) {
            log_formatted_message(game, g_08CDFB40->f0, text_08C91F50, 0x664u, text_08C920DC);
        }
    } else {
        mask = render_sas_output_with_mix(game, local_0, 0x1000u, 0x1000u);
        if (static_cast<s32>(mask) < 0 && (g_08CDFB3C->f0 & 1u) != 0u) {
            log_formatted_message(game, g_08CDFB40->f0, text_08C91F50, 0x66Bu, text_08C920F0);
        }
    }
    const u32 bits = get_voice_end_flags(game);
    const s32 count = static_cast<s32>(g->f4B4);
    if (count <= 0) {
        return;
    }
    u32 index = 0u;
    u32 offset = 0u;
    do {
        if (((bits >> (index & 31u)) & 1u) != 0u) put8(game, g->f4B0 + offset, 0u);
        ++index;
        offset += 0x6Cu;
    } while (static_cast<s32>(index) < static_cast<s32>(g->f4B4));
}

} // namespace gt::game
