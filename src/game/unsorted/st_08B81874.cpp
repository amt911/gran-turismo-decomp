// Structured rewrites of functions from 08B81874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C97.hpp"
#include "gt/globals/08C98.hpp"
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D73.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/sound.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B81874 {

using namespace gt::game::structured;

namespace {

} // namespace

} // namespace st_08B81874
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B81874;

// The object held by `holder` answers through slot 0x4C, and the function in slot 0x88 of `self` finishes with (self, answer, value).
static u32 forward_answer_429(Game &game, u32 self, u32 holder, u32 value, u32 message) {
    u32 finish;
    u32 answer;
    {
        GT_FRAME(0x20u);
        const u32 table = word(game, self);
        const u32 object = word(game, holder);
        finish = word(game, table + 0x88u);
        if (object == 0u) gt_core_null_object_check(game);
        answer = call_virtual(game, object, 0x4Cu, {object}).v0;
    }
    return call_address(game, finish, {self, answer, value}).v0;
}

// Applies the table step picked by the low two bits of `exponent` to `value`, then combines it with the chain of squared nodes at
// context + 0x48 (nodes made on demand) for each set bit of exponent >> 2. Returns the value.
GT_FUNCTION(0x08B81874u, multiply_by_power_of_five, Word, (Game &game, Ptr<Object_08B35E30> context, Ptr<Object_08B81630_1> value, u32 exponent)) {
    GT_FRAME(0x20u);
    const u32 low_bits = exponent & 3u;
    if (low_bits != 0u) {
        value = multiply_add_big_integer(game, context, pointer_cast<Object_08B81378_1>(value), word(game, data_08C97708 + low_bits * 4u - 4u), 0u);
    }
    s32 rest = signed_of(exponent) >> 2;
    if (rest != 0) {
        Ptr<Object_08B81630_1> node = context->f48;
        if (node == 0u) {
            node = create_big_integer(game, context, 0x271u);
            context->f48 = node;
            node->f0 = 0u;
        }
        for (;;) {
            const bool bit = (rest & 1) != 0;
            rest >>= 1;
            if (bit) {
                const Ptr<Object_08B81630_1> combined = multiply_big_integers(game, context, value, node);
                free_block_2(game, context, pointer_cast<Object_08B82318_1>(value));
                value = combined;
            }
            if (rest == 0) break;
            Ptr<Object_08B81630_1> next = node->f0;
            if (next == 0u) {
                next = multiply_big_integers(game, context, node, node);
                node->f0 = next;
                next->f0 = 0u;
            }
            node = next;
        }
    }
    return value;
}

// Unpacks the two objects with 0x08B81D9C, scales their exponent difference (+0x10 words and the unpacked ones) to bit 20, shifts
// the smaller one's high word by it and hands both pairs to 0x08B71720. Returns its 64-bit result.
GT_FUNCTION(0x08B820E0u, divide_big_integers_as_double, DoubleWord, (Game &game, Ptr<Object_08B81630_1> first, Ptr<Object_08B81630_1> second)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u64 first_pair = convert_big_integer_to_double(game, first, &local_0);
    const u64 second_pair = convert_big_integer_to_double(game, second, &local_4);
    const u32 first_low = static_cast<u32>(first_pair);
    u32 first_high = static_cast<u32>(first_pair >> 32);
    const u32 second_low = static_cast<u32>(second_pair);
    u32 second_high = static_cast<u32>(second_pair >> 32);
    const u32 span = (first->f10 - second->f10) << 5;
    const u32 difference = local_0 - local_4 + span;
    const u32 adjustment = difference << 20;
    if (signed_of(difference) > 0) {
        first_high += adjustment;
    } else {
        second_high -= adjustment;
    }
    return divide_doubles(game, first_low, first_high, second_low, second_high);
}

// Returns the word at +0x1C of entry `index` (64-byte entries, 8 of them) of the table at 0x08D73CD4, or 0x80440005 out of range.
GT_FUNCTION(0x08B82B28u, is_channel_playing, Word, (Game &game, u32 index)) {
    if (index >= 8u) {
        return 0x80440005u;
    }
    return word(game, table_08D73CD4 + index * 0x40u + 0x1Cu);
}

// One-time start of the sound library with the given grain: initialises the Sas core, then (only if the init word is already set)
// resets its 32 voices, and sets the word. Returns 0, the init error, or 0x80420101 when already started.
GT_FUNCTION(0x08B83CE8u, initialize_sas, Word, (Game &game, u32 grain)) {
    u32 result = 0u;
    constexpr Ptr<u32> started = &g_08D740F8;
    constexpr u32 core = data_08D74100;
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

// When the sound library is started and voice < 32, calls platform::sas_set_pause with the voice's bit and the second argument.
GT_FUNCTION(0x08B83E60u, set_voice_pause, Void, (Game &game, u32 voice, u32 setting)) {
    const u32 started = g_08D740F8;
    GT_FRAME(0x10u);
    if (started == 0u) {
        return;
    }
    if (voice < 32u) platform::sas_set_pause(game, data_08D74100, 1u << (voice & 31u), setting);
}

// When the sound library is started, passes the value to platform::sas_get_envelope_height for the Sas core.
GT_FUNCTION(0x08B842ACu, get_envelope_height, Word, (Game &game, u32 value)) {
    const u32 started = g_08D740F8;
    GT_FRAME(0x10u);
    if (started != 0u) return platform::sas_get_envelope_height(game, data_08D74100, value);
    return 0x80420100u;
}

// Clears the sound library's started word. Returns 0, or 0x80420100 when the word was not 1.
GT_FUNCTION(0x08B84698u, mark_sas_stopped, Void, (Game &game)) {
    constexpr Ptr<u32> started = &g_08D740F8;
    if (*started != 1u) {
        return;
    }
    *started = 0u;
}

// Builds a holder with 0x08A9B748 from the data at 0x08CF6ED8 and stores what it holds in the holder at object + 0x14.
GT_FUNCTION(0x08B85394u, hAny_reset_member_to_default, Word, (Game &game, Ptr<hAny> self)) {
    const Ptr<u32> member = address_of(self->f14);
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local, 0u);
    func_08A9B748(game, address_of(local), &g_08CF6ED8);
    if (member != address_of(local)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(member), local);
    return gt_core_holder_destroy(game, &local);
}

// Asks the object held by `holder` (a1) through slot 0x4C and passes the answer and `value` (a2) to slot 0x88 of `self` (a0).
GT_FUNCTION(0x08B85948u, hString_set_item, Word, (Game &game, Ptr<hString> self, u32 holder, u32 value)) {
    return forward_answer_429(game, self, holder, value, text_08C97BA4);
}

// Makes a string from the bytes in [begin, end) and returns its characters; an empty range gives the shared empty string.
GT_FUNCTION(0x08B85E00u, create_chars_from_range, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    GT_FRAME(0x20u);
    Ptr<Object_0880D054_2> chars = pointer_cast<Object_0880D054_2>(&g_08D74FDC);
    if (begin != end) {
        const u32 length = end - begin;
        if (begin == 0u && end != 0u) func_08B5AADC(game, text_08C97BAC);
        const Ptr<Object_08B85E00_block> block = func_08B8543C(game, length, 0u);
        chars = address_of(block->fC);
        if (length == 1u) {
            chars->f0[0u] = *begin;
        } else {
            gt_libc_memcpy(game, chars, begin, length);
        }
        const u32 terminator = g_08CB7430;
        block->f0 = length;
        block->f8 = 0u;
        chars->f0[length] = terminator;
    }
    return chars;
}

// The same as 0x08B85948 with another report message for a null object.
GT_FUNCTION(0x08B89BB0u, hByteData_set_item, Word, (Game &game, Ptr<hByteData> self, u32 holder, u32 value)) {
    return forward_answer_429(game, self, holder, value, text_08C98D34);
}

} // namespace gt::game

