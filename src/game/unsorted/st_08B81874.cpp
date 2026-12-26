// Structured rewrites of functions from 08B81874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B81874 {

using namespace gt::game::structured;

namespace {

} // namespace

// Stores at self + 0x14 the float that the object held by `holder` answers through slot 0x54.
void func_08B889D4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08C9832Cu});
    const u32 method = word(rt, word(rt, object) + 0x54u);
    give(ctx, method);
    put_float(rt, self + 0x14u, call_float(rt, ctx, method, {object}));
}

} // namespace st_08B81874
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B81874;

// The object held by `holder` answers through slot 0x4C, and the function in slot 0x88 of `self` finishes with (self, answer, value).
static u32 forward_answer_429(Game &game, u32 self, u32 holder, u32 value, u32 message) {
    u32 finish, answer;
    {
        Frame frame(game, 0x20u);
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
GT_FUNCTION(0x08B81874u, func_08B81874, Word, (Game &game, u32 context, u32 value, u32 exponent)) {
    Frame frame(game, 0x20u);
    const u32 low_bits = exponent & 3u;
    if (low_bits != 0u) {
        value = func_08B81378(game, context, value, word(game, 0x08C97708u + low_bits * 4u - 4u), 0u);
    }
    s32 rest = signed_of(exponent) >> 2;
    if (rest != 0) {
        u32 node = word(game, context + 0x48u);
        if (node == 0u) {
            node = func_08B815FC(game, context, 0x271u);
            put(game, context + 0x48u, node);
            put(game, node, 0u);
        }
        for (;;) {
            const bool bit = (rest & 1) != 0;
            rest >>= 1;
            if (bit) {
                const u32 combined = func_08B81630(game, context, value, node);
                func_08B82318(game, context, value);
                value = combined;
            }
            if (rest == 0) break;
            u32 next = word(game, node);
            if (next == 0u) {
                next = func_08B81630(game, context, node, node);
                put(game, node, next);
                put(game, next, 0u);
            }
            node = next;
        }
    }
    return value;
}

// Unpacks the two objects with 0x08B81D9C, scales their exponent difference (+0x10 words and the unpacked ones) to bit 20, shifts
// the smaller one's high word by it and hands both pairs to 0x08B71720. Returns its 64-bit result.
GT_FUNCTION(0x08B820E0u, func_08B820E0, DoubleWord, (Game &game, u32 first, u32 second)) {
    Frame frame(game, 0x30u);
    const u64 first_pair = func_08B81D9C(game, first, frame.at(0u));
    const u64 second_pair = func_08B81D9C(game, second, frame.at(4u));
    const u32 first_low = static_cast<u32>(first_pair);
    u32 first_high = static_cast<u32>(first_pair >> 32);
    const u32 second_low = static_cast<u32>(second_pair);
    u32 second_high = static_cast<u32>(second_pair >> 32);
    const u32 span = (word(game, first + 0x10u) - word(game, second + 0x10u)) << 5;
    const u32 difference = word(game, frame.at(0u)) - word(game, frame.at(4u)) + span;
    const u32 adjustment = difference << 20;
    if (signed_of(difference) > 0) {
        first_high += adjustment;
    } else {
        second_high -= adjustment;
    }
    return func_08B71720(game, first_low, first_high, second_low, second_high);
}

// Returns the word at +0x1C of entry `index` (64-byte entries, 8 of them) of the table at 0x08D73CD4, or 0x80440005 out of range.
GT_FUNCTION(0x08B82B28u, func_08B82B28, Word, (Game &game, u32 index)) {
    if (index >= 8u) {
        return 0x80440005u;
    }
    return word(game, 0x08D73CD4u + index * 0x40u + 0x1Cu);
}

// One-time start of the sound library with the given grain: initialises the Sas core, then (only if the init word is already set)
// resets its 32 voices, and sets the word. Returns 0, the init error, or 0x80420101 when already started.
GT_FUNCTION(0x08B83CE8u, func_08B83CE8, Word, (Game &game, u32 grain)) {
    u32 result = 0u;
    constexpr u32 started = 0x08D740F8u, core = 0x08D74100u;
    Frame frame(game, 0x20u);
    if (word(game, started) != 0u) {
        return 0x80420101u;
    }
    if ((result = call_address(game, 0x08C7B048u, {core, grain, 32u, 0u, 44100u}).v0) != 0u) return result;
    for (u32 voice = 0u; voice < 32u; ++voice) {
        if (word(game, started) == 0u) continue;
        call_address(game, 0x08C7B0A8u, {core, voice, 0x1000u});
        if (word(game, started) == 0u) continue;
        call_address(game, 0x08C7B0C0u, {core, voice, 0xFu, 0x5FC0u});
        if (word(game, started) == 0u) continue;
        call_address(game, 0x08C7B050u, {core, voice, 0u, 0u, 0u, 0u});
    }
    put(game, started, 1u);
    return 0u;
}

// When the sound library is started and voice < 32, calls 0x08C7B080 with the voice's bit and the second argument.
GT_FUNCTION(0x08B83E60u, func_08B83E60, Void, (Game &game, u32 voice, u32 setting)) {
    const u32 started = word(game, 0x08D740F8u);
    Frame frame(game, 0x10u);
    if (started == 0u) {
        return;
    }
    if (voice < 32u) call_address(game, 0x08C7B080u, {0x08D74100u, 1u << (voice & 31u), setting});
}

// When the sound library is started, passes the value to 0x08C7B070 for the Sas core.
GT_FUNCTION(0x08B842ACu, func_08B842AC, Word, (Game &game, u32 value)) {
    const u32 started = word(game, 0x08D740F8u);
    Frame frame(game, 0x10u);
    if (started != 0u) return call_address(game, 0x08C7B070u, {0x08D74100u, value}).v0;
    return 0x80420100u;
}

// Clears the sound library's started word. Returns 0, or 0x80420100 when the word was not 1.
GT_FUNCTION(0x08B84698u, func_08B84698, Void, (Game &game)) {
    constexpr u32 started = 0x08D740F8u;
    if (word(game, started) != 1u) {
        return;
    }
    put(game, started, 0u);
}

// Builds a holder with 0x08A9B748 from the data at 0x08CF6ED8 and stores what it holds in the holder at object + 0x14.
GT_FUNCTION(0x08B85394u, func_08B85394, Word, (Game &game, u32 a0)) {
    const u32 member = a0 + 0x14u;
    Frame frame(game, 0x20u);
    const u32 local = frame.at(0u);
    func_08A9B748(game, local, 0x08CF6ED8u);
    if (member != local) gt_core_holder_reset(game, member, word(game, local));
    return gt_core_holder_destroy(game, local);
}

// Asks the object held by `holder` (a1) through slot 0x4C and passes the answer and `value` (a2) to slot 0x88 of `self` (a0).
GT_FUNCTION(0x08B85948u, func_08B85948, Word, (Game &game, u32 self, u32 holder, u32 value)) {
    return forward_answer_429(game, self, holder, value, 0x08C97BA4u);
}

// Makes a string from the bytes in [begin, end) and returns its characters; an empty range gives the shared empty string.
GT_FUNCTION(0x08B85E00u, func_08B85E00, Word, (Game &game, u32 begin, u32 end)) {
    Frame frame(game, 0x20u);
    u32 chars = 0x08D74FD0u + 0xCu;
    if (begin != end) {
        const u32 length = end - begin;
        if (begin == 0u && end != 0u) func_08B5AADC(game, 0x08C97BACu);
        const u32 block = func_08B8543C(game, length, 0u);
        chars = block + 0xCu;
        if (length == 1u) {
            put8(game, chars, u8_at(game, begin));
        } else {
            gt_libc_memcpy(game, chars, begin, length);
        }
        const u32 terminator = u8_at(game, 0x08CB7430u);
        put(game, block, length);
        put(game, block + 8u, 0u);
        put8(game, chars + length, terminator);
    }
    return chars;
}

// The same as 0x08B85948 with another report message for a null object.
GT_FUNCTION(0x08B89BB0u, func_08B89BB0, Word, (Game &game, u32 self, u32 holder, u32 value)) {
    return forward_answer_429(game, self, holder, value, 0x08C98D34u);
}

} // namespace gt::game

GT_DECOMP(0x08B889D4u, gt::game::st_08B81874::func_08B889D4, gt::ReturnKind::Word);
