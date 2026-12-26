// Structured rewrites of functions from 088B4938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Resets the object: caches 0x088B4384(object[0x14]) at +0x38, zeroes the words +0x1B8..+0x227 and sets three halfwords to -1,
// hands the answer of the virtual +0x5C of object[4] to 0x088BB44C, then updates the parts and tail-calls 0x088B4894(object).
GT_FUNCTION(0x088B4938u, func_088B4938, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x20u);
        const u32 value = func_088B4384(game);
        put(game, self + 0x38u, value);
        for (u32 offset = 0x1B8u; offset <= 0x224u; offset += 4u) put(game, self + offset, 0u);
        put16(game, self + 0x228u, 0xFFFFu);
        put16(game, self + 0x22Cu, 0xFFFFu);
        put16(game, self + 0x22Au, 0xFFFFu);
        const u32 object = word(game, self + 4u);
        // The addresses of the blocks just zeroed are still in a2..t3 when the virtual function starts.
        const u32 answer = call_virtual(game, object, 0x5Cu, {object, u8_at(game, self + 0x3FCu), self + 0x1E0u, self + 0x1ECu, self + 0x1F8u, self + 0x204u, self + 0x210u, self + 0x21Cu}).v0;
        if (answer != 0u) {
            func_088BB44C(game, self + 0x3Cu, answer, self + 8u, word(game, self + 0x18u), u8_at(game, self + 0x3FCu));
        }
        func_088B55EC(game, self + 0x1B8u, self + 8u);
        func_088B6664(game, self + 0x260u);
    }
    return func_088B4894(game, self);
}

// Fills the object (a0) with the float parameters decoded from the bytes of a record (a1); a2 holds a scale at +0xFC and a3 is a
// mode that also indexes the percentage table returned by 0x088BA61C.
GT_FUNCTION(0x088BAE08u, func_088BAE08, Void, (Game &game, u32 object, u32 record, u32 aux, u32 mode)) {
    Frame frame(game, 0x10u);
    const float degree_step = float_of(0x3E8E38E4u);
    const float hundredth = float_of(0x3C23D70Au);
    const float radians_per_degree = float_of(0x3C8EFA35u);

    put_float(game, object + 0x14u, static_cast<float>(u8_at(game, record + 3u) * 5u) * hundredth);
    put_float(game, object + 0x24u, static_cast<float>(u8_at(game, record + 7u)));
    put_float(game, object + 0x28u, static_cast<float>(u8_at(game, record + 8u)));
    const u32 divisor = u8_at(game, record + 6u);
    put_float(game, object + 0x40u, 1.0f);
    put_float(game, object + 0x20u, 1.0f / (static_cast<float>(divisor * 2u) * degree_step));
    put8(game, object + 0x94u, u8_at(game, record + 0x1Eu));
    if (mode == 3u) put8(game, object + 0x94u, 1u);
    put8(game, object + 0x95u, u8_at(game, record + 0x2Au));

    // A zero byte takes the default of the table at 0x08C89DC0.
    for (u32 i = 0u; i < 3u; ++i) {
        u32 value = u8_at(game, record + 0x27u + i);
        if (value == 0u) value = u8_at(game, 0x08C89DC0u + i);
        put_float(game, object + 0x88u + i * 4u, static_cast<float>(value));
    }

    const u32 first = u8_at(game, record);
    put_float(game, object + 4u, 1.0f);
    put_float(game, object, static_cast<float>(first) * hundredth);
    const u32 second = u8_at(game, record + 1u);
    put_float(game, object + 0xCu, 1.0f);
    put_float(game, object + 8u, static_cast<float>(second) * hundredth);
    put_float(game, object + 0x10u, static_cast<float>(signed_of(u8_at(game, record + 2u)) - 100) * degree_step);
    put_float(game, object + 0x18u, static_cast<float>(u8_at(game, record + 4u)) * hundredth);
    put_float(game, object + 0x1Cu, static_cast<float>(u8_at(game, record + 5u)) * hundredth);
    put_float(game, object + 0x2Cu, static_cast<float>(u8_at(game, record + 0xEu)) * hundredth);
    put_float(game, object + 0x30u, static_cast<float>(u8_at(game, record + 0xFu)) * degree_step);
    put_float(game, object + 0x34u, static_cast<float>(u8_at(game, record + 0x10u) * 10u) * radians_per_degree);
    put(game, object + 0x3Cu, u8_at(game, record + 0x11u) * 10u);

    float range = 80.0f;
    const u32 range_byte = u8_at(game, record + 0x12u);
    if (range_byte != 0u) range = static_cast<float>(range_byte);
    const float unscaled = float_at(game, object);
    put_float(game, object + 0x38u, range * degree_step);
    const float scale = float_at(game, aux + 0xFCu);
    put8(game, object + 0x4Cu, 0u);
    const float scaled = psp_mul(unscaled, scale);
    put(game, object + 0x50u, 0u);
    put_float(game, object, scaled);
    put(game, object + 0x54u, 0u);
    if (u8_at(game, record + 0x1Du) != 0u && u8_at(game, record + 0x1Cu) != 0u) {
        put8(game, object + 0x4Cu, 1u);
        put_float(game, object + 0x50u, static_cast<float>(u8_at(game, record + 0x1Cu)) * radians_per_degree);
        put_float(game, object + 0x54u, static_cast<float>(u8_at(game, record + 0x1Du)) * degree_step);
    }

    const u32 table = func_088BA61C(game);
    const u32 percent = u8_at(game, mode + table + 0x20u);
    if (percent != 0u && percent != 100u) {
        const float ratio = static_cast<float>(percent) / 100.0f;
        put_float(game, object + 0x54u, float_at(game, object + 0x54u) * ratio);
    }

    // Three percentages for the entries of type 0x20; 1.0 otherwise.
    u32 last = 0u;
    for (u32 i = 0u; i < 3u; ++i) {
        put_float(game, object + 0x7Cu + i * 4u, 1.0f);
        last = u8_at(game, record + 0x1Bu);
        if (last != 0x20u) continue;
        last = u8_at(game, record + 0x20u + i);
        if (last != 0u && last != 100u) put_float(game, object + 0x7Cu + i * 4u, static_cast<float>(last) / 100.0f);
    }
    put8(game, object + 0x99u, 0u);
    put8(game, object + 0x96u, 0u);
    put8(game, object + 0x97u, 0u);
    put8(game, object + 0x98u, 0u);
}

// Advances the small state machine at object[0x24]: moves its sequence to the next entry, keeps the previous value when the
// current entry allows it, and reloads the float at state+0x1C from object[4]+0x1360 or from 0x088BDEE0(object, key).
GT_FUNCTION(0x088BE160u, func_088BE160, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 state = word(game, self + 0x24u);
    const u32 sequence = frame.at(0u);
    func_088C50B8(game, sequence, word(game, self + 0x1Cu), u8_at(game, state + 0x10u));
    const u32 length = word(game, sequence);
    func_088BB57C(game, state);
    s32 previous_index = signed_of(u8_at(game, state + 0x11u)) - 1;
    if (previous_index < 0) previous_index = signed_of(static_cast<u32>(previous_index) + length);
    const u32 entry = func_088C50C4(game, sequence, static_cast<u32>(previous_index));
    if (s8_at(game, entry + 2u) >= -0x7E) {
        const u32 kind_now = u8_at(game, state + 0x13u);
        const float value = float_at(game, state + 0x1Cu);
        put8(game, state + 0x12u, kind_now);
        put_float(game, state + 0x18u, value);
    }
    u32 position = u8_at(game, state + 0x11u);
    if (position == length) position = 0u;
    const u32 key = func_088C5324(game, sequence, position);
    const u32 code = func_088C50C4(game, sequence, key);
    const u32 kind = u8_at(game, code);
    put8(game, state + 0x13u, kind);
    if (kind == 0u) {
        const u32 owner = word(game, self + 4u);
        put_float(game, state + 0x1Cu, float_at(game, owner + 0x1360u));
    } else if (kind < 3u) {
        put_float(game, state + 0x1Cu, func_088BDEE0(game, self, key));
    }
}

// Whether the value for the object (a0) is available: returns 1 or 0, and when the float pointer a1 is not null stores the value
// there, built from the lap counts, the object's rate virtual and the tuning curves.
GT_FUNCTION(0x088BE9C4u, func_088BE9C4, Word, (Game &game, u32 object, u32 out)) {
    Frame frame(game, 0x30u);
    const u32 key = object + 4u;
    const u32 race = word(game, key + 8u);
    const u32 settings = word(game, object + 0x18u);
    const s32 laps = signed_of(RaceParameter_complete_laps(game, race + 4u));
    const u32 record = func_088DF13C(game, word(game, key + 8u), word(game, key + 0xCu));
    const u32 enabled = u8_at(game, settings + 0x98u);
    const s32 needed = s32_at(game, record + 0x18u);
    if (enabled == 0u || laps <= 0 || needed <= 0 || laps < needed) {
        return 0u;
    }
    if (out == 0u) {
        return 1u;
    }
    const u32 clock = word(game, object + 0x1Cu);
    const float rate = call_pointer(game, word(game, word(game, clock) + 0x14u), {clock}).f0;
    const s32 remaining = needed - 1;
    const u32 key_first = word(game, key + 8u);
    const u32 key_second = word(game, key + 0xCu);
    const float total = rate * static_cast<float>(laps);
    const u32 base = func_088DF13C(game, key_first, key_second);
    const float sum = psp_mul(rate, static_cast<float>(remaining)) + float_at(game, base);
    float offset = 0.0f;
    if (0.0f < total) offset = sum / total;
    const u32 tuning = word(game, object + 0x14u);
    float result = func_089468C0(game, tuning + 0x27Cu, offset);
    const u32 second = word(game, key + 0xCu);
    const s32 variants = signed_of(func_088DA1C8(game, word(game, key + 8u), second) + 1u);
    if (variants >= 2) result = psp_mul(result, float_at(game, tuning + 0x288u) / static_cast<float>(variants));
    const u32 level = u8_at(game, settings + 0x99u);
    if (level != 0u) {
        const float percent = static_cast<float>(signed_of(level - 1u)) / 100.0f;
        result = psp_mul(result, func_089468C0(game, tuning + 0x2B0u, percent));
    }
    put_float(game, out, result);
    return 1u;
}

// Selects entry `index` (a0) through the virtual +0x24 of the proxy at owner[0x1C] (owner = a2); returns 0 when it answers -1,
// else 1. Without the flag (a1) the state at owner[0x24] records the choice and blinks; with it only 0x088BF94C runs.
GT_FUNCTION(0x088BF978u, func_088BF978, Void, (Game &game, u32 index, u32 a1, u32 owner)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x20u);
    const u32 proxy = word(game, owner + 0x1Cu);
    const u32 state = word(game, owner + 0x24u);
    const u32 answer = call_virtual(game, proxy, 0x24u, {proxy, index, owner}).v0;
    if (answer == 0xFFFFFFFFu) {
        return;
    }
    if (flag == 0u) {
        if (index == u8_at(game, state + 0x15u)) {
            put_float(game, state + 0x20u, 1.0f - float_at(game, state + 0x20u));
        } else {
            put_float(game, state + 0x20u, 1.0f);
        }
        const u32 previous = u8_at(game, state + 0x10u);
        put8(game, state + 0x10u, answer);
        put8(game, state + 0x15u, previous);
        func_088BF82C(game, owner);
    } else {
        func_088BF94C(game, answer, owner);
    }
}

// One state step of the object (a0): when the state record at +0x24 has nothing pending and the mode byte is 2 it is cleared and
// restarted; then states 7 and 9 run 0x088BD0C4, any other updates, drops bit 0 of the flags at +0x2C and calls 0x088BFE70.
GT_FUNCTION(0x088C066Cu, func_088C066C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 record = word(game, self + 0x24u);
    const float saved_value = float_at(game, record + 0x28u);
    func_088BCA5C(game, self);
    if (s32_at(game, record + 8u) <= 0) {
        const u32 block = word(game, self + 8u);
        const s32 mode = s8_at(game, block + 3u);
        if (mode == 2) {
            put_float(game, record + 0x28u, saved_value);
            put(game, record + 0x24u, 0u);
            put(game, record + 0x34u, 0u);
            func_088BCC9C(game, self);
        }
    }
    const u32 state = u8_at(game, record + 0xA5u);
    if (state == 7u || state == 9u) {
        func_088BD0C4(game, self, 0.0f);
    } else {
        func_088BEC3C(game, self);
        const u32 flags = word(game, self + 0x2Cu);
        const u32 value = word(game, flags) & ~1u;
        put(game, flags, value);
        func_088BFE70(game, self, frame.at(0u));
    }
}

// Refreshes the record at object[0x24] (a0 = object): its counters and values from the members, then asks the follower at +0x1C
// for the next entry and raises the flag byte +0xE when that entry's span or the turn towards its target calls for it.
GT_FUNCTION(0x088C2724u, func_088C2724, Void, (Game &game, u32 self)) {
    const u32 members = self + 4u;
    Frame frame(game, 0x90u);
    const u32 record = word(game, self + 0x24u);
    put16(game, record + 0x68u, 1u);
    u32 first = word(game, self + 4u);
    s32 mode;
    if (first == 0u || word(game, members + 4u) == 0u || word(game, members + 8u) == 0u) {
        mode = 6;
        put_float(game, record + 0x1Cu, 78.0f);
        put_float(game, record + 0x18u, 78.0f);
    } else {
        if (s8_at(game, word(game, members + 4u) + 3u) == 2) {
            put16(game, record + 0x68u, word(game, members + 0xCu) + 1u);
            first = word(game, self + 4u);
        }
        const float level = float_at(game, first + 0x1360u);
        mode = 7;
        put_float(game, record + 0x1Cu, level);
        put_float(game, record + 0x18u, level);
        if (s8_at(game, word(game, members + 4u) + 3u) != 0) mode = -1;
    }

    const u32 owner = word(game, self);
    if (owner != 0u) put8(game, record + 0xEu, func_088B1A18(game, owner));
    if (u8_at(game, record + 0xEu) == 0u) {
        const u32 kind = func_088B1A0C(game, word(game, self));
        if (kind - 2u < 2u) put8(game, record + 0xEu, 1u);
    }
    put_float(game, record + 0x78u, 1.0f);
    put_float(game, record + 0x70u, 1.0f);
    put_float(game, record + 0x74u, 1.0f);
    func_088BB57C(game, record);
    put16(game, record + 0x6Au, u16_at(game, record + 0x68u) | 1u);
    func_088BB5A0(game, record);
    func_088C4D20(game, self);

    const u32 follower = word(game, self + 0x1Cu);
    if (follower == 0u) return;
    if (call_virtual(game, follower, 8u, {follower}).v0 == 0u) {
        return;
    }
    if (mode == -1 && word(game, members) != 0u && word(game, members + 4u) != 0u && word(game, members + 8u) != 0u) {
        mode = signed_of(func_088BF760(game, follower, members));
    }
    mode = signed_of(call_virtual(game, follower, 0x24u, {follower, static_cast<u32>(mode)}).v0);
    func_088BF94C(game, static_cast<u32>(mode), self);
    if (mode == 3) put8(game, record + 0xEu, 1u);
    if (u8_at(game, record + 0xEu) != 0u) return;

    const u32 sequence = frame.at(8u);
    func_088C50B8(game, sequence, follower, u8_at(game, record + 0x10u));
    const s32 length = s32_at(game, sequence);
    s32 index = length + signed_of(u8_at(game, record + 0x11u)) - 1;
    while (index >= length) index -= length;
    const u32 step = func_088C50C4(game, sequence, static_cast<u32>(index));
    float span = float_at(game, step + 0x18u);
    if (span < 0.0f) span = -span;
    if (span != 0.0f && !(1200.0f <= span)) {
        put8(game, record + 0xEu, 1u);
        return;
    }

    // The request handed to the follower's handler (frame +0x10) and the position it is asked about (frame +0x38).
    put(game, frame.at(0x18u), static_cast<u32>(mode));
    put(game, frame.at(0x10u), 1u);
    put(game, frame.at(0x14u), 1u);
    const u32 from = word(game, members + 0xCu);
    const u32 to = word(game, members + 8u);
    put(game, frame.at(0x1Cu), u8_at(game, record + 0x11u));
    const u32 position = func_088DF13C(game, to, from);
    const float target = float_at(game, position);
    const u32 anchor = word(game, members + 4u);
    put_float(game, frame.at(0x24u), 200.0f);
    put_float(game, frame.at(0x20u), target);
    put_float(game, frame.at(0x38u), float_at(game, anchor + 0x10u));
    put_float(game, frame.at(0x3Cu), float_at(game, anchor + 0x14u));
    put_float(game, frame.at(0x40u), float_at(game, anchor + 0x18u));
    const u32 holder = call_virtual(game, follower, 0x1Cu, {follower}).v0;
    call_virtual(game, holder, 8u, {holder, follower, frame.at(0x10u)});

    const u32 anchor_now = word(game, members + 4u);
    const float dx = float_at(game, frame.at(0x38u)) - float_at(game, anchor_now + 0x10u);
    const float dy = float_at(game, frame.at(0x3Cu)) - float_at(game, anchor_now + 0x14u);
    const float angle = func_08B4A430(game, -dx, dy);
    const u32 anchor_last = word(game, members + 4u);
    put_float(game, frame.at(4u), angle);
    put_float(game, frame.at(0u), float_at(game, anchor_last + 0x704u));
    float turn = func_0893C60C(game, frame.at(4u), frame.at(0u));
    if (turn < 0.0f) turn = -turn;
    if (float_of(0x3DD67750u) < turn) put8(game, record + 0xEu, 1u);
}

} // namespace gt::game
