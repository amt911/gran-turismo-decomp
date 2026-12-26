// Structured rewrites of functions from 08ADD6FC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADD6FC {

using namespace gt::game::structured;

namespace {

// Stack bytes for one pointer per entry slot (the count at 0x08D4069C), rounded up to 16.
static u32 entry_list_bytes_110(Runtime &rt) {
    return (word(rt, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
}

} // namespace

} // namespace st_08ADD6FC
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08ADD6FC;

// Binary search by name in a table {+0 string base, +4 fallback index, +8 count, +0xC name offsets, +0x10 result}. A match stores its
// index at a2 and returns +0x10; a miss returns 0 and stores the fallback index (when >= 0) at a3 if *a3 is still negative.
GT_FUNCTION(0x08ADD6FCu, func_08ADD6FC, Word, (Game &game, u32 object, u32 name, u32 index_out, u32 fallback_out)) {
    Frame frame(game, 0x30u);
    const u32 base = word(game, object);
    if (base == 0u) {
        return 0u;
    }
    s32 last = signed_of(word(game, object + 8u) - 1u);
    s32 first = 0;
    if (last >= 0) {
        do {
            const s32 middle = first + ((last - first) >> 1);
            const u32 offset = word(game, word(game, object + 0xCu) + static_cast<u32>(middle) * 4u);
            const u32 entry_name = offset == 0u ? 0x08C90E14u : base + offset;
            const s32 order = signed_of(gt_libc_strcmp(game, entry_name, name));
            if (order == 0) {
                put(game, index_out, static_cast<u32>(middle));
                return word(game, object + 0x10u);
            }
            if (order > 0) last = middle - 1;
            else first = middle + 1;
        } while (last >= first);
    }
    const s32 fallback = s32_at(game, object + 4u);
    if (fallback >= 0 && s32_at(game, fallback_out) < 0) put(game, fallback_out, static_cast<u32>(fallback));
    return 0u;
}

// Sets the word +0x2B4 of the object at 0x08D40674 to a0; on a change, when bit 2 of 0x08CDFB3C is set, logs it through
// 0x08AD8464 with one of two strings.
GT_FUNCTION(0x08ADEB40u, func_08ADEB40, Void, (Game &game, u32 value)) {
    Frame frame(game, 0x10u);
    constexpr u32 object = 0x08D40674u;
    if (word(game, object + 0x2B4u) == value) {
        return;
    }
    const u32 log_flags = word(game, 0x08CDFB3Cu);
    put(game, object + 0x2B4u, value);
    if ((log_flags & 4u) == 0u) return;
    const u32 text = value != 0u ? 0x08C91034u : 0x08C91048u;
    func_08AD8464(game, 0x08C91038u, text, value);
}

// 0x08ADBF4C(a0, a1, &count, a3); on success with count > 0 returns 0x08ADEBA0(1, a0, a1, a2, a3, 0). Otherwise reports the
// failure (when bit 0 of 0x08CDFB3C is set) and returns -2.
GT_FUNCTION(0x08ADF39Cu, func_08ADF39C, Word, (Game &game, u32 self, u32 first, u32 second, u32 third)) {
    Frame frame(game, 0x30u);
    if (func_08ADBF4C(game, self, first, frame.at(0u)) != 0u) {
        const u32 count = word(game, frame.at(0u));
        if (signed_of(count) > 0) {
            return func_08ADEBA0(game, 1u, self, first, second, third, 0u);
        }
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u) {
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x46Fu, 0x08C910CCu, self, first, second);
    }
    return 0xFFFFFFFEu;
}

// For entry a0: drops the slot it holds (+0x22); when a2 > 0 takes a new one with 0x08ADA488(a1, a2, a3), and lets the
// entry's table (+0x90, +0x1C) give two parameters for 0x08ADA644.
GT_FUNCTION(0x08AE0830u, func_08AE0830, Word, (Game &game, u32 index, u32 first, s32 count, u32 third, u32, u32, u32, u32)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    const u32 entry = func_08ADDCD4(game, index, 0x08C91198u);
    if (entry == 0u) return entry;
    const s32 held = s16_at(game, entry + 0x22u);
    result = static_cast<u32>(held);
    if (held >= 0) {
        func_08ADA528(game, static_cast<u32>(held));
        result = 0xFFFFFFFFu;
        put16(game, entry + 0x22u, 0xFFFFFFFFu);
    }
    if (count <= 0) return result;
    const u32 slot = func_08ADA488(game, first, static_cast<u32>(count), third);
    put16(game, entry + 0x22u, slot);
    if (static_cast<s16>(slot) < 0) return slot;
    const u32 callback = word(game, word(game, entry + 0x90u) + 0x1Cu);
    if (callback == 0u) {
        return 0u;
    }
    call_pointer(game, callback, {entry, frame.at(0u), frame.at(4u)});
    const u32 param_a = word(game, frame.at(0u));
    const u32 param_b = word(game, frame.at(4u));
    return func_08ADA644(game, static_cast<u32>(s16_at(game, entry + 0x22u)), param_a, param_b);
}

// Moves entry a0's level (+0x2A) to a1, clamped to +-0x1000: over f12 time units when positive, else at once. a2 != 0 sets
// the byte +0xE9 to 1.
GT_FUNCTION(0x08AE0EB0u, func_08AE0EB0, Word, (Game &game, u32 entry, s32 level, u32 mark, float duration)) {
    if (level < -0x1000) level = -0x1000;
    else if (level > 0x1000) level = 0x1000;
    Frame frame(game, 0x20u);
    func_08AEB808(game);
    if (0.0f < duration) {
        const u32 current = u16_at(game, entry + 0x2Au);
        put_float(game, entry + 0x30u, 0.0f);
        put16(game, entry + 0x2Cu, static_cast<u32>(level));
        put_float(game, entry + 0x34u, duration);
        put16(game, entry + 0x2Eu, current);
    } else {
        put16(game, entry + 0x2Au, static_cast<u32>(level));
        put_float(game, entry + 0x34u, 0.0f);
        put_float(game, entry + 0x30u, 0.0f);
        func_08ADDF88(game, entry, 0u);
    }
    if (mark != 0u) put8(game, entry + 0xE9u, 1u);
    return func_08AEB82C(game);
}

// Calls 0x08AE0EB0(entry, a2, 0; f12) for each of the a1 entry pointers at a0.
GT_FUNCTION(0x08AE0F64u, func_08AE0F64, Void, (Game &game, u32 entries, s32 count, u32 level, float duration)) {
    Frame frame(game, 0x20u);
    for (s32 i = 0; i < count; ++i) {
        func_08AE0EB0(game, word(game, entries + static_cast<u32>(i) * 4u), level, 0u, duration);
    }
}

} // namespace gt::game
