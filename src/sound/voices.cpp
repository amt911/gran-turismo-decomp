// The mixer of 32 voices.
#include "gt/functions/08B8.hpp"
#include "gt/game/structured.hpp"
#include "gt/game/typed.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/platform/sound.hpp"
#include "gt/types/08B8.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Fills `count` bytes at `destination` with the byte `value` (nothing when count is 0); v0 is not touched.
GT_FUNCTION(0x08B83B00u, fill_bytes, Void, (Game &game, Ptr<u8> destination, u32 value, u32 count)) {
    u32 done = 0u;
    if (count != 0u) {
        do {
            ++done;
            *destination = value;
            ++destination;
        } while (done < count);
    }
}

// Copies `count` (a2) bytes from source (a1) to destination (a0); does nothing when count is zero.
GT_FUNCTION(0x08B83B24u, copy_bytes_2, Void, (Game &game, Ptr<u8> destination, Ptr<u8> source, u32 count)) {
    if (count == 0u) return;
    u32 index = 0u;
    do {
        const u32 value = *source;
        index += 1u;
        const u32 more = index < count ? 1u : 0u;
        *destination = value;
        ++source;
        ++destination;
        if (more == 0u) break;
    } while (true);
}

// 0x08B83B50: decodes one 16-byte block of 4-bit predictive samples (28 outputs) and keeps the two previous samples in
// `history`; returns the block's flag byte.
GT_FUNCTION(0x08B83B50u, decode_adpcm_block, Word, (Game &game, Ptr<u16> output, Ptr<u8> block, Ptr<Object_08B83B50_2> history)) {
    const u32 header = *block;
    const u32 flags = block[1u];
    constexpr u32 kFilters = table_adpcm_filters;
    const u32 filter = header >> 4;
    const u32 shift = header & 0xFu;
    const s32 coefficient_old = static_cast<s8>(u8_at(game, kFilters + filter));
    const s32 coefficient_new = static_cast<s8>(u8_at(game, kFilters + filter + 5u));
    s32 previous = history->previous;
    s32 before_previous = history->before_previous;
    u32 result = 7u;
    if (flags != 7u) {
        auto clamp16 = [](s32 value) { return std::min<s32>(std::max<s32>(value, -0x8000), 0x7FFF); };
        s32 low_sample = 0, high_sample = 0;
        for (u32 index = 0u; index < 14u; ++index) {
            const s32 packed = static_cast<s8>(block[index + 2u]);
            const s32 low_part = static_cast<s32>(static_cast<u32>(packed) << 28) >> ((shift + 10u) & 31u);
            const s32 high_part = static_cast<s32>((static_cast<u32>(packed) & ~0xFu) << ((14u - shift) & 31u));
            const u32 mix_low = static_cast<u32>(before_previous) * static_cast<u32>(coefficient_new) +
                                static_cast<u32>(previous) * static_cast<u32>(coefficient_old);
            low_sample = clamp16((low_part + static_cast<s32>(mix_low)) >> 6);
            *output = static_cast<u32>(low_sample);
            ++output;
            const u32 mix_high = static_cast<u32>(previous) * static_cast<u32>(coefficient_new) +
                                 static_cast<u32>(low_sample) * static_cast<u32>(coefficient_old);
            high_sample = clamp16((high_part + static_cast<s32>(mix_high)) >> 6);
            *output = static_cast<u32>(high_sample);
            ++output;
            before_previous = low_sample;
            previous = high_sample;
        }
        history->before_previous = static_cast<u32>(low_sample);
        history->previous = static_cast<u32>(high_sample);
        result = flags;
    }
    return result;
}

// SoundLibrary_mix(a): as SoundLibrary_mix_over with one argument: func_08C7B0A0(block, a).
GT_FUNCTION(0x08B83C2Cu, SoundLibrary_mix, Word, (Game &game, u32 output)) {
    constexpr u32 kFileStateReady = &g_sound_library_state;
    constexpr u32 kFileState = data_sound_library_core;
    if (word(game, kFileStateReady) == 0u) {
        return 0x80420100u;
    }
    if (output == 0u || (output & 63u) != 0u) return 0x80420005u;
    GT_FRAME(0x10u);
    return platform::sas_core(game, kFileState, output);
}

// Answers 0x80420100 while 0x08D740F8 is 0, 0x80420005 when `address` is 0 or not 64-aligned, else the result of
// platform::sas_core_with_mix(0x08D74100, address, size, flags).
GT_FUNCTION(0x08B83C84u, SoundLibrary_mix_over, Word, (Game &game, u32 output, u32 left, u32 right)) {
    GT_FRAME(0x10u);
    if (g_sound_library_state == 0u) {
        return 0x80420100u;
    }
    if (output == 0u || (output & 0x3Fu) != 0u) {
        return 0x80420005u;
    }
    return platform::sas_core_with_mix(game, data_sound_library_core, output, left, right);
}

// One-time start of the sound library with the given grain: initialises the Sas core, then (only if the init word is already set)
// resets its 32 voices, and sets the word. Returns 0, the init error, or 0x80420101 when already started.
GT_FUNCTION(0x08B83CE8u, SoundLibrary_start_voices, Word, (Game &game, u32 grain)) {
    u32 result = 0u;
    constexpr Ptr<u32> started = &g_sound_library_state;
    constexpr u32 core = data_sound_library_core;
    GT_FRAME(0x20u);
    if (*started != 0u) {
        return 0x80420101u;
    }
    if ((result = platform::sas_init(game, core, grain, 32u, 0u, 44100u)) != 0u) return result;
    for (u32 voice = 0u; voice < 32u; ++voice) {
        if (*started == 0u) continue;
        platform::sas_set_pitch(game, core, voice, 0x1000);
        if (*started == 0u) continue;
        platform::sas_set_simple_adsr(game, core, voice, 0xFu, 0x5FC0u);
        if (*started == 0u) continue;
        platform::sas_set_volume(game, core, voice, 0, 0, 0, 0);
    }
    *started = 1u;
    return 0u;
}

// SoundLibrary_key_on / SoundLibrary_key_off(index): the flag word at 0x08D740F8 set: worker(0x08D74100, index, flag) (platform::sas_set_key_on / platform::sas_set_key_off); v0 = its result, else 0x80420100.
GT_FUNCTION(0x08B83DE8u, SoundLibrary_key_on, Word, (Game &game, u32 voice)) {
    constexpr u32 kFlag = &g_sound_library_state;
    constexpr u32 kBlock = data_sound_library_core;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    GT_FRAME(0x10u);
    return platform::sas_set_key_on(game, kBlock, voice);
}

GT_FUNCTION(0x08B83E24u, SoundLibrary_key_off, Void, (Game &game, u32 voice)) {
    constexpr u32 kFlag = &g_sound_library_state;
    constexpr u32 kBlock = data_sound_library_core;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return;
    GT_FRAME(0x10u);
    platform::sas_set_key_off(game, kBlock, voice);
}

// When the sound library is started and voice < 32, calls platform::sas_set_pause with the voice's bit and the second argument.
GT_FUNCTION(0x08B83E60u, SoundLibrary_pause_voice, Void, (Game &game, u32 voice, u32 setting)) {
    const u32 started = g_sound_library_state;
    GT_FRAME(0x10u);
    if (started == 0u) {
        return;
    }
    if (voice < 32u) platform::sas_set_pause(game, data_sound_library_core, 1u << (voice & 31u), setting);
}

GT_FUNCTION(0x08B83EB8u, set_voices_pause, Word, (Game &game, u32 voices, u32 pause)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = &g_sound_library_state;
    constexpr u32 kTable = data_sound_library_core;
    GT_FRAME(0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) != 0u) result = platform::sas_set_pause(game, kTable, voices, pause);
    return result;
}

// Calls the system routine when the global handle is set.
GT_FUNCTION(0x08B83F04u, get_pause_flags, Word, (Game &game)) {
    const u32 handle = g_sound_library_state;
    GT_FRAME(0x10u);
    if (handle != 0u) return platform::sas_get_pause_flag(game, data_sound_library_core);
    return 0u;
}

// Calls platform::sas_set_volume on the core at 0x08D74100 when the word at 0x08D740F8 is nonzero.
GT_FUNCTION(0x08B83F40u, SoundLibrary_set_volume, Void, (Game &game, u32 voice, u32 left, u32 right, u32 effect_left, u32 effect_right)) {
    GT_FRAME(0x10u);
    if (g_sound_library_state == 0u) {
        return;
    }
    platform::sas_set_volume(game, data_sound_library_core, voice, left, right, effect_left, effect_right);
}

// SoundLibrary_set_pitch(a, b) -> 0x80420100 when the word at 0x08D740F8 is 0; 0x80420012 when b is 0; else func_08C7B0A8(0x08D74100, a, b).
GT_FUNCTION(0x08B83FA4u, SoundLibrary_set_pitch, Void, (Game &game, u32 voice, u32 pitch)) {
    constexpr u32 kStreamFlag = &g_sound_library_state;
    constexpr u32 kStreamObject = data_sound_library_core;
    if (word(game, kStreamFlag) == 0u) return;
    if (pitch == 0u) return;
    GT_FRAME(0x10u);
    platform::sas_set_pitch(game, kStreamObject, voice, pitch);
}

// Sets a SAS voice with the four arguments; does nothing while the flag word is zero.
GT_FUNCTION(0x08B83FF4u, SoundLibrary_set_samples, Void, (Game &game, u32 voice, u32 samples, u32 size, u32 loop)) {
    constexpr u32 kFlag = &g_sound_library_state;
    constexpr u32 kBlock = data_sound_library_core;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return;
    GT_FRAME(0x10u);
    platform::sas_set_voice(game, kBlock, voice, samples, size, loop);
}

// Sets a PCM SAS voice with the four arguments; returns 0x80420100 while the flag word is zero.
GT_FUNCTION(0x08B84050u, set_voice_pcm_data, Word, (Game &game, u32 voice, u32 samples, u32 size, u32 loop)) {
    constexpr u32 kFlag = &g_sound_library_state;
    constexpr u32 kBlock = data_sound_library_core;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    GT_FRAME(0x10u);
    return platform::sas_set_voice_pcm(game, kBlock, voice, samples, size, loop);
}

// 0x08B840AC (a0, a1; v0 =): when the handler stored at 0x08D740F8 is set, platform::sas_set_noise(0x08D74100, a0, a1, 0x80420100) gives
// the result; otherwise 0x80420100 is the result (and v1 stays 0x80420000).
GT_FUNCTION(0x08B840ACu, SoundLibrary_set_noise, Void, (Game &game, u32 voice, u32 frequency)) {
    GT_FRAME(0x10u);
    constexpr u32 kBase = 0x80420000u;
    constexpr u32 kArgument = kBase | 0x100u;
    u32 result = kArgument;
    if (g_sound_library_state != 0u) result = platform::sas_set_noise(game, data_sound_library_core, voice, frequency);
}

// Forwards to platform::sas_set_adsr on the core at 0x08D74100 when the module at 0x08D740F8 is up, else returns 0x80420100.
GT_FUNCTION(0x08B840F8u, set_voice_adsr, Word, (Game &game, u32 voice, u32 flags, u32 attack, u32 decay, u32 sustain, u32 release)) {
    GT_FRAME(0x10u);
    if (g_sound_library_state == 0u) {
        return 0x80420100u;
    }
    return platform::sas_set_adsr(game, data_sound_library_core, voice, flags, attack, decay, sustain, release);
}

// Forwards voice..t1 to platform::sas_set_adsr_mode(0x08D74100, voice..t1, 0x80420000) when the module at 0x08D740F8 is up and returns its
// answer; otherwise returns the error 0x80420100.
GT_FUNCTION(0x08B84164u, set_voice_adsr_mode, Word, (Game &game, u32 voice, u32 flags, u32 attack_mode, u32 value, u32 sustain_mode, u32 release_mode)) {
    const u32 arg0 = voice, arg1 = flags, arg2 = attack_mode, arg3 = value;
    const u32 arg4 = sustain_mode, arg5 = release_mode;
    Frame frame(game, 0x10u);
    Saved(game.rt, game.ctx, frame, {{31u, 0x0u}});
    u32 result = 0x80420100u;
    if (g_sound_library_state != 0u) {
          // what an empty callee hands back
        result = platform::sas_set_adsr_mode(game, data_sound_library_core, arg0, arg1, arg2, arg3, arg4, arg5);
    }
    return result;
}

GT_FUNCTION(0x08B841D0u, set_voice_sustain_level, Word, (Game &game, u32 voice, u32 level)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = &g_sound_library_state;
    constexpr u32 kTable = data_sound_library_core;
    GT_FRAME(0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) != 0u) result = platform::sas_set_sl(game, kTable, voice, level);
    return result;
}

// SoundLibrary_set_envelope(a, b, c): 0x80420100 while the ready word is 0, else func_08C7B0C0(block, a, b, c).
GT_FUNCTION(0x08B8421Cu, SoundLibrary_set_envelope, Void, (Game &game, u32 voice, u32 attack_and_decay, u32 sustain_and_release)) {
    constexpr u32 kFileStateReady = &g_sound_library_state;
    constexpr u32 kFileState = data_sound_library_core;
    if (word(game, kFileStateReady) == 0u) {
        return;
    }
    GT_FRAME(0x10u);
    platform::sas_set_simple_adsr(game, kFileState, voice, attack_and_decay, sustain_and_release);
}

// SoundLibrary_ended_voices(): 0 while the word at 0x08D740F8 is 0, else func_08C7B068(0x08D74100, that word) (an import).
GT_FUNCTION(0x08B84270u, SoundLibrary_ended_voices, Word, (Game &game)) {
    GT_FRAME(0x10u);
    const u32 handle = g_sound_library_state;
    if (handle == 0u) {
        return 0u;
    }
    return platform::sas_get_end_flag(game, data_sound_library_core);
}

// When the sound library is started, passes the value to platform::sas_get_envelope_height for the Sas core.
GT_FUNCTION(0x08B842ACu, SoundLibrary_envelope_height, Word, (Game &game, u32 voice)) {
    const u32 started = g_sound_library_state;
    GT_FRAME(0x10u);
    if (started != 0u) return platform::sas_get_envelope_height(game, data_sound_library_core, voice);
    return 0x80420100u;
}

// SoundLibrary_key_on with other constants:
GT_FUNCTION(0x08B842E8u, get_all_envelope_heights, Word, (Game &game, u32 heights_destination)) {
    constexpr u32 kFlag = &g_sound_library_state;
    constexpr u32 kBlock = data_sound_library_core;
    const u32 flag = word(game, kFlag);
    if (flag == 0u) return 0x80420100u;
    GT_FRAME(0x10u);
    return platform::sas_get_all_envelope_heights(game, kBlock, heights_destination);
}

// ---- 0x08B84324: when the global word 0x08D740F8 is 1, v0 = platform::sas_set_grain(0x08D74100, a0, 0x80420100, 1); otherwise
// v0 = 0x80420100 (lui 0x8042 | 0x100, a literal: no relocation). ----
GT_FUNCTION(0x08B84324u, set_grain, Word, (Game &game, u32 grain)) {
    GT_FRAME(0x10u);
    u32 result = 0x80420100u;
    if (g_sound_library_state == 1u)
        result = platform::sas_set_grain(game, data_sound_library_core, grain);
    return result;
}

// ---- 0x08B8436C: a1 = 0x80420100 (lui 0x8042 + ori 0x100, in the bne delay slot); when the global word 0x08D740F8 is
// 1, v0 = platform::sas_get_grain(0x08D74100, a1, 1) and a1 = v0; v0 = a1 in both cases. ----
GT_FUNCTION(0x08B8436Cu, get_grain, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = 0x80420100u;
    if (g_sound_library_state == 1u) result = platform::sas_get_grain(game, data_sound_library_core);
    return result;
}

// ---- 0x08B843B0: as 0x08B84324 with platform::sas_set_outputmode. ----
GT_FUNCTION(0x08B843B0u, set_output_mode, Word, (Game &game, u32 mode)) {
    GT_FRAME(0x10u);
    u32 result = 0x80420100u;
    if (g_sound_library_state == 1u)
        result = platform::sas_set_outputmode(game, data_sound_library_core, mode);
    return result;
}

GT_FUNCTION(0x08B843F8u, get_output_mode, Word, (Game &game)) {
    constexpr u32 kLastArgument = 0x80420100u;
    constexpr u32 kGateWord = &g_sound_library_state;
    constexpr u32 kTable = data_sound_library_core;
    GT_FRAME(0x10u);
    u32 result = kLastArgument;
    if (word(game, kGateWord) == 1u) result = platform::sas_get_outputmode(game, kTable);
    return result;
}

// update_submodules_3 with other constants:
GT_FUNCTION(0x08B8467Cu, initialize_default_sas, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return SoundLibrary_start_voices(game, 256u);
}

// Clears the sound library's started word. Returns 0, or 0x80420100 when the word was not 1.
GT_FUNCTION(0x08B84698u, SoundLibrary_stop_voices, Void, (Game &game)) {
    constexpr Ptr<u32> started = &g_sound_library_state;
    if (*started != 1u) {
        return;
    }
    *started = 0u;
}

}  // namespace gt::game
