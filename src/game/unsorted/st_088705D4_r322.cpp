// Structured rewrites of functions from 088705D4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Per-frame update of the record at self+0xC with the owner at self+8: applies its three pending values and its pending block,
// then advances the angle at record+0x90 by (object's virtual +0x1C) * 0x0886B0F8(owner) * record[0x94] and rotates by it.
GT_FUNCTION(0x088705D4u, func_088705D4, Word, (Game &game, u32 self, u32 object)) {
    u32 result = 0u;
    Frame frame(game, 0xD0u);
    const u32 record = word(game, self + 0xCu);
    const u32 owner = word(game, self + 8u);
    put(game, frame.at(0x80u), self + 0xCu);
    const u32 values = frame.at(0u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 entry = record + 0xCu * i;
        const u32 pending = u8_at(game, entry + 0x98u);
        if (pending == 0u) continue;
        const u32 name = word(game, entry + 0xA0u);
        float value = float_at(game, entry + 0x9Cu);
        if (func_0886CBE8(game, owner, values, name) != 0u) value = value + float_at(game, values + 0x30u + 4u * i);
        put_float(game, record + 0x30u + 4u * i, value);
        put8(game, entry + 0x98u, 0u);
    }
    const u32 text = word(game, record + 0x88u);
    const u32 length = word(game, text - 0xCu);
    if (length != 0u) {
        const u32 block = frame.at(0x40u);
        if (func_0886CBE8(game, owner, block, text) != 0u) {
            const u32 whole = u8_at(game, record + 0x8Cu);
            if (whole != 0u) {
                const u32 x = word(game, block + 0x30u);
                const u32 y = word(game, block + 0x34u);
                const u32 z = word(game, block + 0x38u);
                const u32 w = word(game, block + 0x3Cu);
                put(game, frame.at(4u), y);
                put(game, frame.at(8u), z);
                put(game, frame.at(0xCu), w);
                put(game, frame.at(0u), x);
                put(game, record + 0x30u, x);
                put(game, record + 0x34u, word(game, frame.at(4u)));
                put(game, record + 0x38u, word(game, frame.at(8u)));
                put(game, record + 0x3Cu, word(game, frame.at(0xCu)));
                func_08B4E9D4(game, record, record + 0x40u);
            } else {
                func_08B4E9CC(game, record, block, record + 0x40u);
            }
        }
    }
    const u32 method = word(game, word(game, object) + 0x1Cu);
    low_word_before(game, method);
    const float step = call_pointer(game, method, {object}).f0;
    const float factor = func_0886B0F8(game, word(game, self + 8u));
    const float amount = psp_mul(step, factor);
    const u32 holder = word(game, frame.at(0x80u));
    const u32 current = word(game, holder);
    const float rate = float_at(game, current + 0x94u);
    float angle = float_at(game, current + 0x90u);
    if (!(rate == 0.0f)) {
        angle = angle + psp_mul(amount, rate);
        put_float(game, current + 0x90u, angle);
        if (angle <= -180.0f) {
            do {
                angle = angle + 360.0f;
            } while (angle <= -180.0f);
            put_float(game, current + 0x90u, angle);
        }
        if (180.0f < angle) {
            do {
                angle = angle - 360.0f;
            } while (180.0f < angle);
            put_float(game, current + 0x90u, angle);
        }
    }
    if (angle == 0.0f) return holder;
    const u32 x = word(game, current + 0x30u);
    const u32 y = word(game, current + 0x34u);
    const u32 z = word(game, current + 0x38u);
    const u32 w = word(game, current + 0x3Cu);
    put(game, frame.at(0u), x);
    put(game, frame.at(4u), y);
    put(game, frame.at(8u), z);
    put(game, frame.at(0xCu), w);
    result = func_08B4F174(game, current, float_at(game, current + 0x90u) * float_of(0x3C8EFA35u));
    put(game, current + 0x30u, word(game, frame.at(0u)));
    put(game, current + 0x34u, word(game, frame.at(4u)));
    put(game, current + 0x38u, word(game, frame.at(8u)));
    put(game, current + 0x3Cu, word(game, frame.at(0xCu)));
    return result;
}

// Stores a float into the object at self+0x44 (+0x1C): the float at self+0x164, or what the +0x50 virtual of the owner at
// self+0x48 leaves in f0 when that owner's +0x14 virtual answers non-zero (arg goes to +0x50); when bit 14 of self+0x78 is
// set, 0x08B6728C runs first with the value and 1.0 and its f0 is stored.
GT_FUNCTION(0x08884BD8u, func_08884BD8, Void, (Game &game, u32 self, u32 arg)) {
    Frame frame(game, 0x10u);
    u32 target = word(game, self + 0x44u);
    if (target == 0u) return;
    bool loaded = true;
    float value = 0.0f;
    const u32 owner = word(game, self + 0x48u);
    if (owner != 0u) {
        if (call_virtual(game, owner, 0x14u, {owner}).v0 != 0u) {
            const u32 owner_again = word(game, self + 0x48u);
            const u32 method = word(game, word(game, owner_again) + 0x50u);
            low_word_before(game, method);
            value = call_pointer(game, method, {owner_again, arg}).f0;
            loaded = false;
        }
        target = word(game, self + 0x44u);
    }
    if (loaded) {
        value = float_at(game, self + 0x164u);
    }
    const u32 limited = bit_field(word(game, self + 0x78u), 14u, 1u);
    if (limited != 0u) value = func_08B6728C(game, value, 1.0f);
    put_float(game, target + 0x1Cu, value);
}

} // namespace gt::game
