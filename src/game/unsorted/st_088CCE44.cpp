// Structured rewrites of functions from 088CCE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Looks up the object at word[a0 + 4] with 0x088DA5F4 and tail-calls its virtual +8 method with (object, 0).
GT_FUNCTION(0x088CE770u, func_088CE770, Word, (Game &game, u32 holder, u32 a1)) {
    u32 result = 0u;
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = (result = func_088DA5F4(game, word(game, holder + 4u), a1));
    }
    if (object == 0u) return result;
    return call_address(game, word(game, word(game, object) + 8u), {object, 0u}).v0;
}

// Looks up the object at word[a0 + 4] with 0x088DA5F4 and tail-calls its virtual +8 method with (object, 1).
GT_FUNCTION(0x088CE7B0u, func_088CE7B0, Word, (Game &game, u32 holder, u32 a1)) {
    u32 result = 0u;
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = (result = func_088DA5F4(game, word(game, holder + 4u), a1));
    }
    if (object == 0u) return result;
    return call_address(game, word(game, word(game, object) + 8u), {object, 1u}).v0;
}

// Initialises the object: zeroes the header and members, builds the sub-objects through 0x088CEA34, 0x088CEA60 and
// 0x088CEA7C (with 0x08CDD21C), then tail-calls 0x088CED68.
GT_FUNCTION(0x088CEDC4u, func_088CEDC4, Word, (Game &game, u32 object)) {
    {
        Frame frame(game, 0x10u);
        put(game, object + 0x130u, 0x78u);
        put(game, object + 0x00u, 0u);
        put(game, object + 0x04u, 0u);
        put(game, object + 0x08u, 0u);
        put(game, object + 0x0Cu, 0u);
        put(game, object + 0x10u, 0u);
        put(game, object + 0x98u, 0u);
        put(game, object + 0x9Cu, 0u);
        put8(game, object + 0x94u, 0u);
        put8(game, object + 0x95u, 0u);
        put(game, object + 0x134u, 0u);
        put(game, object + 0x124u, 0u);
        func_088CEA34(game, object);
        func_088CEA60(game, object);
        put_float(game, object + 0x13Cu, 1.0f);
        put(game, object + 0x140u, 0u);
        put(game, object + 0x144u, 0u);
        put(game, object + 0x148u, 0u);
        put(game, object + 0x14Cu, 0u);
        put(game, object + 0x150u, 0u);
        put(game, object + 0x154u, 0u);
        put(game, object + 0x158u, 0u);
        func_088CEA7C(game, object, 0x08CDD21Cu);
        put(game, object + 0xA0u, 0u);
        put8(game, object + 0xA4u, 0u);
        put8(game, object + 0xA5u, 0u);
    }
    return func_088CED68(game, object);
}

// Stores the four words a1..t0 at +0, +4, +8, +0xC, clears +0x124, +0xA0 and the bytes +0xA4, +0xA5, and tail-calls
// 0x088CEA34 with the object.
GT_FUNCTION(0x088CEF14u, func_088CEF14, Void, (Game &game, u32 object, u32 a1, u32 a2, u32 a3, u32 a4)) {
    put(game, object + 0x0u, a1);
    put(game, object + 0x4u, a2);
    put(game, object + 0x8u, a3);
    put(game, object + 0xCu, a4);
    put(game, object + 0x124u, 0u);
    put(game, object + 0xA0u, 0u);
    put8(game, object + 0xA4u, 0u);
    put8(game, object + 0xA5u, 0u);
    func_088CEA34(game, object);
}

// Updates the object's mode and counter and fills the floats at +0x138/+0x13C from the handle of word[+0xC] according
// to the mode; v0 = 4, 1, the handle's byte or the last call's result.
GT_FUNCTION(0x088CF328u, func_088CF328, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    if (word(game, object + 0x12Cu) == 2u) {
        const u32 next = word(game, object + 0x128u) + 1u;
        const bool below = static_cast<s32>(next) < static_cast<s32>(word(game, object + 0x124u));
        put(game, object + 0x128u, next);
        if (!below) {
            if (u8_at(game, object + 0x94u) == 0u) {
                put(game, object + 0x12Cu, 4u);
                return;
            }
            put(game, object + 0x128u, 0u);
        }
    }
    const u32 quiet = u8_at(game, object + 0x95u);
    if (quiet != 0u) {
        put_float(game, object + 0x13Cu, 100.0f);
        put(game, object + 0x138u, 0u);
        return;
    }
    const u32 handle = func_088FE2FC(game, word(game, object + 0xCu));
    if (handle == 0u) return;
    const u32 mode = word(game, object + 0x12Cu);
    if (mode == 0u || mode == 2u) {
        put_float(game, object + 0x138u, func_088FDC78(game, handle, word(game, object + 0x128u)));
        put_float(game, object + 0x13Cu, func_088FDCF4(game, handle, word(game, object + 0x128u)));
        return;
    }
    if (mode != 1u) {
        return;
    }
    put_float(game, object + 0x138u, func_088FDB9C(game, handle, word(game, object + 0x128u)));
    put(game, object + 0xE4u, 0u);
}

// Converts the object's word +0xAC to float, divides by the result of 0x088FB028(0x088FE518(word[+0xC])), stores the
// quotient at +0xDC and a level 0..4 at +0xE0 (v0 = the level).
GT_FUNCTION(0x088CF7DCu, func_088CF7DC, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_088FE518(game, word(game, object + 0xCu));
    const float divisor = func_088FB028(game, handle);
    const s32 count = s32_at(game, object + 0xACu);
    const float ratio = static_cast<float>(count) / divisor;
    if (ratio < 0.25f) {
        put(game, object + 0xE0u, 0u);
    } else if (ratio < 0.5f) {
        put(game, object + 0xE0u, 1u);
    } else if (ratio < 0.75f) {
        put(game, object + 0xE0u, 2u);
    } else if (ratio < 1.0f) {
        put(game, object + 0xE0u, 3u);
    } else {
        put(game, object + 0xE0u, 4u);
    }
    put_float(game, object + 0xDCu, static_cast<float>(count) / divisor);
}

// Looks up an entry through 0x088DA788(word[self], word[self + 0x10]); when its +0x14 and +0x18 words match and entry[0]
// is not below entry[+0xC], asks the handle of word[+0xC] for a distance and returns 1 when it is positive, else 0.
GT_FUNCTION(0x088CFCD4u, func_088CFCD4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 entry = func_088DA788(game, word(game, self), word(game, self + 0x10u));
    u32 result = 0u;
    if (word(game, entry + 0x14u) == word(game, entry + 0x18u) && !(float_at(game, entry) < float_at(game, entry + 0xCu))) {
        const u32 handle = func_088FE2FC(game, word(game, self + 0xCu));
        if (handle != 0u) {
            if (u8_at(game, self + 0x95u) != 0u) {
                if (static_cast<s32>(word(game, entry + 0x18u)) >= 2) {
                    const u32 owner = func_088FE518(game, word(game, self + 0xCu));
                    if (static_cast<s32>(func_088FB144(game, owner, 0.0f, float_at(game, entry + 0x4u), float_at(game, entry))) > 0) {
                        result = 1u;
                    }
                }
            } else {
                const u32 owner = func_088FE518(game, word(game, self + 0xCu));
                const float zero = func_088FDC18(game, handle);
                if (static_cast<s32>(func_088FB144(game, owner, zero, float_at(game, entry + 0x4u), float_at(game, entry))) > 0) {
                    result = 1u;
                }
            }
        }
    }
    return result;
}

// Calls 0x088D04FC(object + 0x98, object + 0x88), then tail-calls 0x088D04F0(object + 0x88).
GT_FUNCTION(0x088D0674u, func_088D0674, Void, (Game &game, u32 a0)) {
    const u32 second = a0 + 0x88u;
    {
        Frame frame(game, 0x10u);
        func_088D04FC(game, a0 + 0x98u, second);
    }
    func_088D04F0(game, second);
}

// Calls 0x088FB100(a1, 0) with the floats at object + 0 and + 4; sets byte +0x3C to 0 when the result is >= 0 (not NaN),
// else 1; v0 = 1.
GT_FUNCTION(0x088D0A60u, func_088D0A60, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    const float result = func_088FB100(game, a1, 0u, float_at(game, object), float_at(game, object + 4u));
    put8(game, object + 0x3Cu, 0.0f <= result ? 0u : 1u);
}

} // namespace gt::game
