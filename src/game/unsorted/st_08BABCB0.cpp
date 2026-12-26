// Structured rewrites of functions from 08BABCB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/functions/08BB.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Tail-calls 0x08894CC8 with a1 = sign-extended 16-bit (a2 - a1); a0 and a2 pass through unchanged.
GT_FUNCTION(0x08BABCB0u, func_08BABCB0, Void, (Game &game, u32 first, u32 a1, u32 third)) {
    const u32 delta = third - a1;
    func_08894CC8(game, first, static_cast<u32>(static_cast<s32>(static_cast<s16>(delta))));
}

// Sets the vtable word at self+0 to 0x08CC2020, calls 0x088978B4(self+0x20), stores 0x08CC3E60 at self+0, then tail-calls 0x08B64654(self).
GT_FUNCTION(0x08BABEFCu, func_08BABEFC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC2020u);
        func_088978B4(game, self + 0x20u);
        put(game, self, 0x08CC3E60u);
    }
    func_08B64654(game, self);
}

// Returns the constant -1.0f.
GT_FUNCTION(0x08BAC038u, func_08BAC038, Float, (Game &)) {
    return float_of(0xBF800000u);
}

// Copies three floats from a1 (f0, f1, f2 = at +0, +4, +8) and 1.0f into a 16-byte stack block, then calls 0x08B5A7F0 with a1 = that block.
GT_FUNCTION(0x08BAC1E8u, func_08BAC1E8, Void, (Game &game, u32 a0, u32 source)) {
    Frame frame(game, 0x20u);
    put_float(game, frame.at(0x0u), float_at(game, source));
    put_float(game, frame.at(0x4u), float_at(game, source + 4u));
    put_float(game, frame.at(0x8u), float_at(game, source + 8u));
    put_float(game, frame.at(0xCu), 1.0f);
    func_08B5A7F0(game, a0, frame.at(0x0u));
}

// Copies the words of [a0, a1) that differ from *a3 into a2, advancing a2 for each; returns the final a2 (or the initial a2 when a0 == a1).
GT_FUNCTION(0x08BB0DF4u, func_08BB0DF4, Word, (Game &game, u32 source, u32 end, u32 dest, u32 filter)) {
    if (source == end) {
        return dest;
    }
    for (;;) {
        const u32 value = word(game, source);
        const u32 expected = word(game, filter);
        source += 4u;
        if (value != expected) {
            put(game, dest, value);
            dest += 4u;
        }
        if (source == end) {
            return dest;
        }
    }
}

// One-time setup of the static object at 0x08D75F9C guarded by byte 0x08D75F90: initialises its fields,
// calls 0x08B64494(guard, 0x20), then 0x08B77B1C(0x088B82DC); returns the object address.
GT_FUNCTION(0x08BB1F48u, func_08BB1F48, Word, (Game &game)) {
    constexpr u32 guard = 0x08D75F90u;
    constexpr u32 object = 0x08D75F9Cu;
    Frame frame(game, 0x10u);
    if (u8_at(game, guard) == 0u) {
        if (static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
            put(game, object + 0x38u, 0x20u);
            put(game, object + 0x10u, 0x24u);
            put(game, object + 0x4u, 0u);
            put(game, object + 0x8u, 0u);
            put(game, object + 0xCu, 0u);
            put(game, object + 0x14u, 0x20u);
            put(game, object + 0x18u, 0u);
            put(game, object + 0x1Cu, 0u);
            put(game, object + 0x20u, 0u);
            put(game, object + 0x24u, 0u);
            put(game, object + 0x28u, 0u);
            put(game, object + 0x2Cu, 0u);
            put(game, object + 0x30u, 0u);
            put(game, object + 0x34u, 0u);
            put(game, object, 0u);
            func_08B64494(game, guard);
            func_08B77B1C(game, 0x088B82DCu);
        }
    }
    return object;
}

// If a1 (the object) is non-null, calls 0x088D1E0C(a1) and then tail-calls 0x08B64654(a1).
GT_FUNCTION(0x08BB85E0u, func_08BB85E0, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_088D1E0C(game);
    }
    func_08B64654(game, object);
}

// Copies the 16-bit words of [a0, a1) that differ from *a3 (loaded as a word) into a2, advancing a2 for each; returns the final a2.
GT_FUNCTION(0x08BB8A38u, func_08BB8A38, Word, (Game &game, u32 source, u32 end, u32 dest, u32 filter)) {
    if (source == end) {
        return dest;
    }
    for (;;) {
        const s32 value = s16_at(game, source);
        const u32 expected = word(game, filter);
        source += 2u;
        if (static_cast<u32>(value) != expected) {
            put16(game, dest, static_cast<u32>(value));
            dest += 2u;
        }
        if (source == end) {
            return dest;
        }
    }
}

// Linearly interpolates between f12 (start) and f13 (end): calls 0x08B1ED60(start, end), passes its v0 to
// 0x08B1EFF8 as a0, returns start + factor * (end - start).
GT_FUNCTION(0x08BB9130u, func_08BB9130, Float, (Game &game, u32 a0, float start, float end)) {
    Frame frame(game, 0x20u);
    const u32 factor_index = func_08B1ED60(game, a0);
    const float factor = func_08B1EFF8(game, factor_index);
    return start + psp_mul(factor, end - start);
}

// If a1 (the object) is non-null, calls 0x088F40CC(a1) and then tail-calls 0x08B64654(a1).
GT_FUNCTION(0x08BB9298u, func_08BB9298, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        func_088F40CC(game, object);
    }
    func_08B64654(game, object);
}

// Decrements the reference count at a1+4; when it becomes -1, tail-calls 0x08B64654(a1). v0 is the new count otherwise.
GT_FUNCTION(0x08BB941Cu, func_08BB941C, Void, (Game &game, u32, u32 object)) {
    const u32 count = word(game, object + 0x4u) - 1u;
    put(game, object + 0x4u, count);
    if (count == 0xFFFFFFFFu) func_08B64654(game, object);
}

} // namespace gt::game
