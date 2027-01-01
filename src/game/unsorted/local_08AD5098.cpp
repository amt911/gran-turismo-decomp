// Functions that share the helpers of this file.
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AC.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<s32>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

} // namespace

// Sets up the two views' settings: from a script-style record (state 0) or by copying them (state 1).
GT_FUNCTION(0x08AD5098u, apply_or_copy_reverb_settings, Word, (Game &game, Ptr<Object_08AC94B8_1> self, Ptr<Object_08AC94B8_2> source)) {
    u32 returned = 0u;
    GT_FRAME(0x20u);
    const u32 state = self->state;
    if (state == 0u) {
        const u32 volume_bits = bits(source->source[0u].f4);
        const u32 third_field = source->source[0u].f8;
        const u32 first_channel_bits = bits(source->source[0u].fC);
        const u32 second_channel_bits = bits(source->source[0u].f10);
        const u32 record_kind = source->source[0u].f0;
        g_reverb_second_channel_bits = second_channel_bits;
        g_reverb_volume_bits = volume_bits;
        g_reverb_third_field = third_field;
        g_reverb_first_channel_bits = first_channel_bits;
        g_record_kind = record_kind;
        broadcast_listeners_before_voice_action(game);
        const u32 kind = source->source[0u].f0;
        u32 setting = 0u;
        switch (kind) {
        case 0u: setting = 5u; break;
        case 2u: setting = 1u; break;
        case 4u: setting = 2u; break;
        case 5u: setting = 3u; break;
        case 6u: setting = 4u; break;
        case 7u: setting = 6u; break;
        case 8u:
            set_reverb_param(game, 0u, 1u, static_cast<u32>(trunc_w_s(hot::psp_mul(source->source[0u].f10, 128.0f))));
            setting = 7u;
            break;
        case 9u:
            set_reverb_param(game, 0u, 0u, static_cast<u32>(trunc_w_s(hot::psp_mul(source->source[0u].fC, 128.0f))));
            setting = 8u;
            break;
        case 10u: setting = 9u; break;
        default: break;
        }
        apply_reverb_preset(game, 0u, setting);
        const u32 volume = static_cast<u32>(trunc_w_s(hot::psp_mul(source->source[0u].f4, 128.0f)));
        set_clamped_reverb_volume(game, 0u, volume, volume);
        frame.close();
        return broadcast_listeners_after_voice_action(game);
    }
    if (state != 1u) {
        return 1u;
    }
    u32 from = source;
    Ptr<Object_08AD5098_to> to = &g_audio_output_entries;
    const u32 limit = source + 0x80u;
    do {
        const u32 word_0 = word(game, from);
        const u32 word_1 = word(game, from + 4u);
        const u32 word_2 = word(game, from + 8u);
        const u32 word_3 = word(game, from + 0xCu);
        to->f0 = word_0;
        to->f4 = word_1;
        to->f8 = word_2;
        to->fC = word_3;
        from += 0x10u;
        ++to;
    } while (from != limit);
    const u32 last_second = word(game, from + 4u);
    const u32 last_first = word(game, from);
    to->f4 = last_second;
    to->f0 = last_first;
    u32 index = 0u;
    do {
        const float level = static_cast<float>(static_cast<s32>(source->source[0u].f8));
        const u32 enabled = (bits(source->source[0u].f4) == 1u) ? 1u : 0u;
        const float scale = source->source[0u].f10;
        const u32 view = index;
        ++index;
        const u32 result = set_entry_parameters(game, &g_audio_output_settings, view, enabled, level, scale);
        returned = result;
        ++source;
    } while (index != 2u);
    return returned;
}

} // namespace gt::game
