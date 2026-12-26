// Structured rewrites of functions from 0893AE44 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// this: clears the word at +0x740 of the object at word(this+8) unless its signed byte at +0x748 is 2.
// Leaves 2 in v0.
GT_FUNCTION(0x0893AE44u, func_0893AE44, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    if (s8_at(game, object + 0x748u) != 2) put(game, object + 0x740u, 0u);
}

// this: counts down the byte at +0x74A of the object at word(this+8) when it is set, clearing the word at +0x744 when it reaches 0.
GT_FUNCTION(0x0893AEF8u, func_0893AEF8, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 8u);
    const u32 count = u8_at(game, object + 0x74Au);
    const u32 next = (count - 1u) & 0xFFu;
    if (count != 0u) {
        put8(game, object + 0x74Au, next);
        if (next == 0u) put(game, object + 0x744u, 0u);
    }
}

// this: if 0x0893ECA4(this) is nonzero, returns trunc(word(this+8)->+0x77C * 8 + 0.5), else 0.
GT_FUNCTION(0x08940154u, func_08940154, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 ok = func_0893ECA4(game, self);
    u32 result = 0u;
    if (ok != 0u) {
        const float value = float_at(game, word(game, self + 8u) + 0x77Cu);
        result = static_cast<u32>(gt::trunc_word(psp_mul(value, 8.0f) + 0.5f));
    }
    return result;
}

// (object, source): copies the byte at source+8 into word(object+8)+8, then decides a state byte at +9 from 0x0894D050(word(object))
// and the signed byte at source+0xA, and a mode byte at +6 from the signed byte at source+5.
GT_FUNCTION(0x08940290u, func_08940290, Void, (Game &game, u32 a0, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 owner = word(game, a0 + 8u);
    put8(game, owner + 8u, u8_at(game, source + 8u));
    const s32 index = s8_at(game, source + 0xAu);
    const u32 answer = func_0894D050(game, word(game, a0));
    if (answer != 0u) {
        put8(game, owner + 9u, 0u);
    } else if (index == -1) {
        put8(game, owner + 9u, u8_at(game, owner + 8u));
    } else {
        put8(game, owner + 9u, static_cast<u32>(index) & 0xFFu);
    }
    const s32 mode = s8_at(game, source + 5u);
    if (mode == 1 || mode == 3) {
        put8(game, owner + 6u, static_cast<u32>(mode));
    } else {
        put8(game, owner + 6u, mode != 0 ? 2u : 0u);
    }
}

// (self, record): maps the signed byte at record+4 to a mode, calls 0x089525D4(self, mode), then stores the byte at record+0xD
// into word(self+8)+0xB and returns it.
GT_FUNCTION(0x0894052Cu, func_0894052C, Void, (Game &game, u32 self, u32 record)) {
    Frame frame(game, 0x10u);
    const s32 kind = s8_at(game, record + 4u);
    u32 mode = 1u;
    if (kind == 2) {
        mode = 2u;
    } else if (kind < 3) {
        mode = kind == 0 ? 0u : 1u;
    } else if (kind == 3) {
        mode = 3u;
    } else if (kind == 4) {
        mode = 4u;
    }
    const u32 target = word(game, self + 8u);
    func_089525D4(game, self, mode);
    const u32 value = u8_at(game, record + 0xDu);
    put8(game, target + 0xBu, value);
}

// (value): returns 100.0f / float(value & 0xFF).
GT_FUNCTION(0x089416B8u, func_089416B8, Float, (Game &, u32 a0)) {
    const float divisor = static_cast<float>(static_cast<s32>(a0 & 0xFFu));
    return 100.0f / divisor;
}

// (object, record, flag, factor): stores record's byte at +3 times 0.25 at object+0x40 and times 9.8 at object+0x44; with a
// nonzero flag they become the first value times factor and the second times factor. Returns the byte.
GT_FUNCTION(0x08941978u, func_08941978, Void, (Game &game, u32 object, u32 record, u32 a2, float factor)) {
    const u32 flag = a2 & 0xFFu;
    const u32 count = u8_at(game, record + 3u);
    const float first = static_cast<float>(static_cast<s32>(count)) * 0.25f;
    put_float(game, object + 0x40u, first);
    const float scaled = first * factor;
    const float second = static_cast<float>(static_cast<s32>(u8_at(game, record + 3u))) * 0.25f * float_of(0x411CCCCDu);
    put_float(game, object + 0x44u, second);
    if (flag != 0u) {
        put_float(game, object + 0x44u, factor * second);
        put_float(game, object + 0x40u, scaled);
    }
}

// (this, index, value): stores value at byte index of word(this+8)+0x53F and returns 1 when 0 < index < 7, else 0.
GT_FUNCTION(0x089448ACu, func_089448AC, Void, (Game &game, u32 a0, s32 index, u32 a2)) {
    const u32 object = word(game, a0 + 8u);
    if (index > 0 && index < 7) {
        put8(game, object + static_cast<u32>(index) + 0x53Fu, a2);
    }
}

// Tail-calls 0x08944A7C with a0 = 1 and a1 = 0xFFFF.
GT_FUNCTION(0x08944AA0u, func_08944AA0, Void, (Game &game)) {
    func_08944A7C(game, 1u, 0xFFFFu);
}

} // namespace gt::game
