// Structured rewrites of functions from 08B81874 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B81874 {

using namespace gt::game::structured;

namespace {

// The object held by `holder` answers through slot 0x4C, and the function in slot 0x88 of `self` finishes with (self, answer, value).
static void forward_answer_429(Runtime &rt, AllegrexContext &ctx, u32 message) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    u32 finish, answer;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 table = word(rt, self);
        const u32 object = word(rt, holder);
        finish = word(rt, table + 0x88u);
        if (object == 0u) call(rt, ctx, guest::null_object_check, {message});
        answer = call_virtual(rt, ctx, object, 0x4Cu, {object});
    }
    tail_call(ctx, finish, {self, answer, value});
}

} // namespace

// Applies the table step picked by the low two bits of `exponent` to `value`, then combines it with the chain of squared nodes at
// context + 0x48 (nodes made on demand) for each set bit of exponent >> 2. Returns the value.
void func_08B81874(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = argument(ctx, 0);
    u32 value = argument(ctx, 1);
    const u32 exponent = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 low_bits = exponent & 3u;
    if (low_bits != 0u) {
        value = call(rt, ctx, 0x08B81378u, {context, value, word(rt, 0x08C97708u + low_bits * 4u - 4u), 0u});
    }
    s32 rest = signed_of(exponent) >> 2;
    if (rest != 0) {
        u32 node = word(rt, context + 0x48u);
        if (node == 0u) {
            node = call(rt, ctx, 0x08B815FCu, {context, 0x271u});
            put(rt, context + 0x48u, node);
            put(rt, node, 0u);
        }
        for (;;) {
            const bool bit = (rest & 1) != 0;
            rest >>= 1;
            if (bit) {
                const u32 combined = call(rt, ctx, 0x08B81630u, {context, value, node});
                call(rt, ctx, 0x08B82318u, {context, value});
                value = combined;
            }
            if (rest == 0) break;
            u32 next = word(rt, node);
            if (next == 0u) {
                next = call(rt, ctx, 0x08B81630u, {context, node, node});
                put(rt, node, next);
                put(rt, next, 0u);
            }
            node = next;
        }
    }
    give(ctx, value);
}

// Unpacks the two objects with 0x08B81D9C, scales their exponent difference (+0x10 words and the unpacked ones) to bit 20, shifts
// the smaller one's high word by it and hands both pairs to 0x08B71720. Returns its 64-bit result.
void func_08B820E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u64 first_pair = call_wide(rt, ctx, 0x08B81D9Cu, {first, frame.at(0u)});
    const u64 second_pair = call_wide(rt, ctx, 0x08B81D9Cu, {second, frame.at(4u)});
    const u32 first_low = static_cast<u32>(first_pair);
    u32 first_high = static_cast<u32>(first_pair >> 32);
    const u32 second_low = static_cast<u32>(second_pair);
    u32 second_high = static_cast<u32>(second_pair >> 32);
    const u32 span = (word(rt, first + 0x10u) - word(rt, second + 0x10u)) << 5;
    const u32 difference = word(rt, frame.at(0u)) - word(rt, frame.at(4u)) + span;
    const u32 adjustment = difference << 20;
    if (signed_of(difference) > 0) {
        first_high += adjustment;
    } else {
        second_high -= adjustment;
    }
    call(rt, ctx, 0x08B71720u, {first_low, first_high, second_low, second_high});
}

// Returns the word at +0x1C of entry `index` (64-byte entries, 8 of them) of the table at 0x08D73CD4, or 0x80440005 out of range.
void func_08B82B28(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    if (index >= 8u) {
        give(ctx, 0x80440005u);
        return;
    }
    give(ctx, word(rt, 0x08D73CD4u + index * 0x40u + 0x1Cu));
}

// One-time start of the sound library with the given grain: initialises the Sas core, then (only if the init word is already set)
// resets its 32 voices, and sets the word. Returns 0, the init error, or 0x80420101 when already started.
void func_08B83CE8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 started = 0x08D740F8u, core = 0x08D74100u;
    const u32 grain = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, started) != 0u) {
        give(ctx, 0x80420101u);
        return;
    }
    if (call(rt, ctx, 0x08C7B048u, {core, grain, 32u, 0u, 44100u}) != 0u) return;
    for (u32 voice = 0u; voice < 32u; ++voice) {
        if (word(rt, started) == 0u) continue;
        call(rt, ctx, 0x08C7B0A8u, {core, voice, 0x1000u});
        if (word(rt, started) == 0u) continue;
        call(rt, ctx, 0x08C7B0C0u, {core, voice, 0xFu, 0x5FC0u});
        if (word(rt, started) == 0u) continue;
        call(rt, ctx, 0x08C7B050u, {core, voice, 0u, 0u, 0u, 0u});
    }
    put(rt, started, 1u);
    give(ctx, 0u);
}

// When the sound library is started and voice < 32, calls 0x08C7B080 with the voice's bit and the second argument.
void func_08B83E60(Runtime &rt, AllegrexContext &ctx) {
    const u32 voice = argument(ctx, 0);
    const u32 setting = argument(ctx, 1);
    const u32 started = word(rt, 0x08D740F8u);
    GuestFrame frame(ctx, 0x10u);
    if (started == 0u) {
        give(ctx, 0x80420100u);
        return;
    }
    give(ctx, 0x80420010u);
    if (voice < 32u) call(rt, ctx, 0x08C7B080u, {0x08D74100u, 1u << (voice & 31u), setting});
}

// When the sound library is started, passes the value to 0x08C7B070 for the Sas core.
void func_08B842AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 started = word(rt, 0x08D740F8u);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = argument(ctx, 0);
    give(ctx, 0x80420100u);
    if (started != 0u) call(rt, ctx, 0x08C7B070u, {0x08D74100u, value});
}

// Clears the sound library's started word. Returns 0, or 0x80420100 when the word was not 1.
void func_08B84698(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 started = 0x08D740F8u;
    if (word(rt, started) != 1u) {
        give(ctx, 0x80420100u);
        return;
    }
    put(rt, started, 0u);
    give(ctx, 0u);
}

// Builds a holder with 0x08A9B748 from the data at 0x08CF6ED8 and stores what it holds in the holder at object + 0x14.
void func_08B85394(Runtime &rt, AllegrexContext &ctx) {
    const u32 member = argument(ctx, 0) + 0x14u;
    GuestFrame frame(ctx, 0x20u);
    const u32 local = frame.at(0u);
    call(rt, ctx, 0x08A9B748u, {local, 0x08CF6ED8u});
    if (member != local) call(rt, ctx, guest::holder_reset, {member, word(rt, local)});
    call(rt, ctx, guest::holder_destroy, {local});
}

// Asks the object held by `holder` (a1) through slot 0x4C and passes the answer and `value` (a2) to slot 0x88 of `self` (a0).
void func_08B85948(Runtime &rt, AllegrexContext &ctx) {
    forward_answer_429(rt, ctx, 0x08C97BA4u);
}

// Makes a string from the bytes in [begin, end) and returns its characters; an empty range gives the shared empty string.
void func_08B85E00(Runtime &rt, AllegrexContext &ctx) {
    const u32 begin = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    u32 chars = 0x08D74FD0u + 0xCu;
    if (begin != end) {
        const u32 length = end - begin;
        if (begin == 0u && end != 0u) call(rt, ctx, 0x08B5AADCu, {0x08C97BACu});
        const u32 block = call(rt, ctx, 0x08B8543Cu, {length, 0u});
        chars = block + 0xCu;
        if (length == 1u) {
            put8(rt, chars, u8_at(rt, begin));
        } else {
            call(rt, ctx, guest::memcpy, {chars, begin, length});
        }
        const u32 terminator = u8_at(rt, 0x08CB7430u);
        put(rt, block, length);
        put(rt, block + 8u, 0u);
        put8(rt, chars + length, terminator);
    }
    give(ctx, chars);
}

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

// The same as 0x08B85948 with another report message for a null object.
void func_08B89BB0(Runtime &rt, AllegrexContext &ctx) {
    forward_answer_429(rt, ctx, 0x08C98D34u);
}

} // namespace st_08B81874
} // namespace gt::game

GT_DECOMP(0x08B81874u, gt::game::st_08B81874::func_08B81874, gt::ReturnKind::Word);
GT_DECOMP(0x08B820E0u, gt::game::st_08B81874::func_08B820E0, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08B82B28u, gt::game::st_08B81874::func_08B82B28, gt::ReturnKind::Word);
GT_DECOMP(0x08B83CE8u, gt::game::st_08B81874::func_08B83CE8, gt::ReturnKind::Word);
GT_DECOMP(0x08B83E60u, gt::game::st_08B81874::func_08B83E60, gt::ReturnKind::Word);
GT_DECOMP(0x08B842ACu, gt::game::st_08B81874::func_08B842AC, gt::ReturnKind::Word);
GT_DECOMP(0x08B84698u, gt::game::st_08B81874::func_08B84698, gt::ReturnKind::Word);
GT_DECOMP(0x08B85394u, gt::game::st_08B81874::func_08B85394, gt::ReturnKind::Word);
GT_DECOMP(0x08B85948u, gt::game::st_08B81874::func_08B85948, gt::ReturnKind::Word);
GT_DECOMP(0x08B85E00u, gt::game::st_08B81874::func_08B85E00, gt::ReturnKind::Word);
GT_DECOMP(0x08B889D4u, gt::game::st_08B81874::func_08B889D4, gt::ReturnKind::Word);
GT_DECOMP(0x08B89BB0u, gt::game::st_08B81874::func_08B89BB0, gt::ReturnKind::Word);
