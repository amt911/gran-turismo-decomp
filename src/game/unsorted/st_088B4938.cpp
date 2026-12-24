// Structured rewrites of functions from 088B4938 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088B4938 {

using namespace gt::game::structured;

// Resets the object: caches 0x088B4384(object[0x14]) at +0x38, zeroes the words +0x1B8..+0x227 and sets three halfwords to -1,
// hands the answer of the virtual +0x5C of object[4] to 0x088BB44C, then updates the parts and tail-calls 0x088B4894(object).
void func_088B4938(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 value = call(rt, ctx, 0x088B4384u, {word(rt, self + 0x14u)});
        put(rt, self + 0x38u, value);
        for (u32 offset = 0x1B8u; offset <= 0x224u; offset += 4u) put(rt, self + offset, 0u);
        put16(rt, self + 0x228u, 0xFFFFu);
        put16(rt, self + 0x22Cu, 0xFFFFu);
        put16(rt, self + 0x22Au, 0xFFFFu);
        const u32 object = word(rt, self + 4u);
        // The addresses of the blocks just zeroed are still in a2..t3 when the virtual function starts.
        const u32 answer = call_virtual(rt, ctx, object, 0x5Cu,
                                        {object, u8_at(rt, self + 0x3FCu), self + 0x1E0u, self + 0x1ECu, self + 0x1F8u,
                                         self + 0x204u, self + 0x210u, self + 0x21Cu});
        if (answer != 0u) {
            call(rt, ctx, 0x088BB44Cu, {self + 0x3Cu, answer, self + 8u, word(rt, self + 0x18u), u8_at(rt, self + 0x3FCu)});
        }
        call(rt, ctx, 0x088B55ECu, {self + 0x1B8u, self + 8u});
        call(rt, ctx, 0x088B6664u, {self + 0x260u});
    }
    tail_call(ctx, 0x088B4894u, {self});
}

// Fills the object (a0) with the float parameters decoded from the bytes of a record (a1); a2 holds a scale at +0xFC and a3 is a
// mode that also indexes the percentage table returned by 0x088BA61C.
void func_088BAE08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 record = argument(ctx, 1);
    const u32 aux = argument(ctx, 2);
    const u32 mode = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const float degree_step = float_of(0x3E8E38E4u);
    const float hundredth = float_of(0x3C23D70Au);
    const float radians_per_degree = float_of(0x3C8EFA35u);

    put_float(rt, object + 0x14u, static_cast<float>(u8_at(rt, record + 3u) * 5u) * hundredth);
    put_float(rt, object + 0x24u, static_cast<float>(u8_at(rt, record + 7u)));
    put_float(rt, object + 0x28u, static_cast<float>(u8_at(rt, record + 8u)));
    const u32 divisor = u8_at(rt, record + 6u);
    put_float(rt, object + 0x40u, 1.0f);
    put_float(rt, object + 0x20u, 1.0f / (static_cast<float>(divisor * 2u) * degree_step));
    put8(rt, object + 0x94u, u8_at(rt, record + 0x1Eu));
    if (mode == 3u) put8(rt, object + 0x94u, 1u);
    put8(rt, object + 0x95u, u8_at(rt, record + 0x2Au));

    // A zero byte takes the default of the table at 0x08C89DC0.
    for (u32 i = 0u; i < 3u; ++i) {
        u32 value = u8_at(rt, record + 0x27u + i);
        if (value == 0u) value = u8_at(rt, 0x08C89DC0u + i);
        put_float(rt, object + 0x88u + i * 4u, static_cast<float>(value));
    }

    const u32 first = u8_at(rt, record);
    put_float(rt, object + 4u, 1.0f);
    put_float(rt, object, static_cast<float>(first) * hundredth);
    const u32 second = u8_at(rt, record + 1u);
    put_float(rt, object + 0xCu, 1.0f);
    put_float(rt, object + 8u, static_cast<float>(second) * hundredth);
    put_float(rt, object + 0x10u, static_cast<float>(signed_of(u8_at(rt, record + 2u)) - 100) * degree_step);
    put_float(rt, object + 0x18u, static_cast<float>(u8_at(rt, record + 4u)) * hundredth);
    put_float(rt, object + 0x1Cu, static_cast<float>(u8_at(rt, record + 5u)) * hundredth);
    put_float(rt, object + 0x2Cu, static_cast<float>(u8_at(rt, record + 0xEu)) * hundredth);
    put_float(rt, object + 0x30u, static_cast<float>(u8_at(rt, record + 0xFu)) * degree_step);
    put_float(rt, object + 0x34u, static_cast<float>(u8_at(rt, record + 0x10u) * 10u) * radians_per_degree);
    put(rt, object + 0x3Cu, u8_at(rt, record + 0x11u) * 10u);

    float range = 80.0f;
    const u32 range_byte = u8_at(rt, record + 0x12u);
    if (range_byte != 0u) range = static_cast<float>(range_byte);
    const float unscaled = float_at(rt, object);
    put_float(rt, object + 0x38u, range * degree_step);
    const float scale = float_at(rt, aux + 0xFCu);
    put8(rt, object + 0x4Cu, 0u);
    const float scaled = psp_mul(unscaled, scale);
    put(rt, object + 0x50u, 0u);
    put_float(rt, object, scaled);
    put(rt, object + 0x54u, 0u);
    if (u8_at(rt, record + 0x1Du) != 0u && u8_at(rt, record + 0x1Cu) != 0u) {
        put8(rt, object + 0x4Cu, 1u);
        put_float(rt, object + 0x50u, static_cast<float>(u8_at(rt, record + 0x1Cu)) * radians_per_degree);
        put_float(rt, object + 0x54u, static_cast<float>(u8_at(rt, record + 0x1Du)) * degree_step);
    }

    const u32 table = call(rt, ctx, 0x088BA61Cu);
    const u32 percent = u8_at(rt, mode + table + 0x20u);
    if (percent != 0u && percent != 100u) {
        const float ratio = static_cast<float>(percent) / 100.0f;
        put_float(rt, object + 0x54u, float_at(rt, object + 0x54u) * ratio);
    }

    // Three percentages for the entries of type 0x20; 1.0 otherwise.
    u32 last = 0u;
    for (u32 i = 0u; i < 3u; ++i) {
        put_float(rt, object + 0x7Cu + i * 4u, 1.0f);
        last = u8_at(rt, record + 0x1Bu);
        if (last != 0x20u) continue;
        last = u8_at(rt, record + 0x20u + i);
        if (last != 0u && last != 100u) put_float(rt, object + 0x7Cu + i * 4u, static_cast<float>(last) / 100.0f);
    }
    put8(rt, object + 0x99u, 0u);
    put8(rt, object + 0x96u, 0u);
    put8(rt, object + 0x97u, 0u);
    put8(rt, object + 0x98u, 0u);
    give(ctx, last);
}

// Advances the small state machine at object[0x24]: moves its sequence to the next entry, keeps the previous value when the
// current entry allows it, and reloads the float at state+0x1C from object[4]+0x1360 or from 0x088BDEE0(object, key).
void func_088BE160(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 state = word(rt, self + 0x24u);
    const u32 sequence = frame.at(0u);
    call(rt, ctx, 0x088C50B8u, {sequence, word(rt, self + 0x1Cu), u8_at(rt, state + 0x10u)});
    const u32 length = word(rt, sequence);
    call(rt, ctx, 0x088BB57Cu, {state});
    s32 previous_index = signed_of(u8_at(rt, state + 0x11u)) - 1;
    if (previous_index < 0) previous_index = signed_of(static_cast<u32>(previous_index) + length);
    const u32 entry = call(rt, ctx, 0x088C50C4u, {sequence, static_cast<u32>(previous_index)});
    if (s8_at(rt, entry + 2u) >= -0x7E) {
        const u32 kind_now = u8_at(rt, state + 0x13u);
        const float value = float_at(rt, state + 0x1Cu);
        put8(rt, state + 0x12u, kind_now);
        put_float(rt, state + 0x18u, value);
    }
    u32 position = u8_at(rt, state + 0x11u);
    if (position == length) position = 0u;
    const u32 key = call(rt, ctx, 0x088C5324u, {sequence, position});
    const u32 code = call(rt, ctx, 0x088C50C4u, {sequence, key});
    const u32 kind = u8_at(rt, code);
    put8(rt, state + 0x13u, kind);
    if (kind == 0u) {
        const u32 owner = word(rt, self + 4u);
        put_float(rt, state + 0x1Cu, float_at(rt, owner + 0x1360u));
    } else if (kind < 3u) {
        put_float(rt, state + 0x1Cu, call_float(rt, ctx, 0x088BDEE0u, {self, key}));
    }
}

// Whether the value for the object (a0) is available: returns 1 or 0, and when the float pointer a1 is not null stores the value
// there, built from the lap counts, the object's rate virtual and the tuning curves.
void func_088BE9C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 key = object + 4u;
    const u32 race = word(rt, key + 8u);
    const u32 settings = word(rt, object + 0x18u);
    const s32 laps = signed_of(call(rt, ctx, guest::complete_laps, {race + 4u}));
    const u32 record = call(rt, ctx, 0x088DF13Cu, {word(rt, key + 8u), word(rt, key + 0xCu)});
    const u32 enabled = u8_at(rt, settings + 0x98u);
    const s32 needed = s32_at(rt, record + 0x18u);
    if (enabled == 0u || laps <= 0 || needed <= 0 || laps < needed) {
        give(ctx, 0u);
        return;
    }
    if (out == 0u) {
        give(ctx, 1u);
        return;
    }
    const u32 clock = word(rt, object + 0x1Cu);
    const float rate = call_float(rt, ctx, word(rt, word(rt, clock) + 0x14u), {clock});
    const s32 remaining = needed - 1;
    const u32 key_first = word(rt, key + 8u);
    const u32 key_second = word(rt, key + 0xCu);
    const float total = rate * static_cast<float>(laps);
    const u32 base = call(rt, ctx, 0x088DF13Cu, {key_first, key_second});
    const float sum = psp_mul(rate, static_cast<float>(remaining)) + float_at(rt, base);
    float offset = 0.0f;
    if (0.0f < total) offset = sum / total;
    const u32 tuning = word(rt, object + 0x14u);
    float result = call_float(rt, ctx, 0x089468C0u, {tuning + 0x27Cu}, {offset});
    const u32 second = word(rt, key + 0xCu);
    const s32 variants = signed_of(call(rt, ctx, 0x088DA1C8u, {word(rt, key + 8u), second}) + 1u);
    if (variants >= 2) result = psp_mul(result, float_at(rt, tuning + 0x288u) / static_cast<float>(variants));
    const u32 level = u8_at(rt, settings + 0x99u);
    if (level != 0u) {
        const float percent = static_cast<float>(signed_of(level - 1u)) / 100.0f;
        result = psp_mul(result, call_float(rt, ctx, 0x089468C0u, {tuning + 0x2B0u}, {percent}));
    }
    give(ctx, 1u);
    put_float(rt, out, result);
}

// Selects entry `index` (a0) through the virtual +0x24 of the proxy at owner[0x1C] (owner = a2); returns 0 when it answers -1,
// else 1. Without the flag (a1) the state at owner[0x24] records the choice and blinks; with it only 0x088BF94C runs.
void func_088BF978(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    const u32 owner = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 proxy = word(rt, owner + 0x1Cu);
    const u32 state = word(rt, owner + 0x24u);
    const u32 answer = call_virtual(rt, ctx, proxy, 0x24u, {proxy, index, owner});
    if (answer == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    if (flag == 0u) {
        if (index == u8_at(rt, state + 0x15u)) {
            put_float(rt, state + 0x20u, 1.0f - float_at(rt, state + 0x20u));
        } else {
            put_float(rt, state + 0x20u, 1.0f);
        }
        const u32 previous = u8_at(rt, state + 0x10u);
        put8(rt, state + 0x10u, answer);
        put8(rt, state + 0x15u, previous);
        call(rt, ctx, 0x088BF82Cu, {owner, owner, answer});
    } else {
        call(rt, ctx, 0x088BF94Cu, {answer, owner, answer});
    }
    give(ctx, 1u);
}

// One state step of the object (a0): when the state record at +0x24 has nothing pending and the mode byte is 2 it is cleared and
// restarted; then states 7 and 9 run 0x088BD0C4, any other updates, drops bit 0 of the flags at +0x2C and calls 0x088BFE70.
void func_088C066C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x40u);
    const u32 record = word(rt, self + 0x24u);
    const float saved_value = float_at(rt, record + 0x28u);
    call(rt, ctx, 0x088BCA5Cu, {self});
    if (s32_at(rt, record + 8u) <= 0) {
        const u32 block = word(rt, self + 8u);
        const s32 mode = s8_at(rt, block + 3u);
        if (mode == 2) {
            put_float(rt, record + 0x28u, saved_value);
            put(rt, record + 0x24u, 0u);
            put(rt, record + 0x34u, 0u);
            call(rt, ctx, 0x088BCC9Cu, {self, static_cast<u32>(mode)});
        }
    }
    const u32 state = u8_at(rt, record + 0xA5u);
    if (state == 7u || state == 9u) {
        give(ctx, state);
        call(rt, ctx, 0x088BD0C4u, {self}, {0.0f});
    } else {
        give(ctx, 9u);
        call(rt, ctx, 0x088BEC3Cu, {self}, {0.0f});
        const u32 flags = word(rt, self + 0x2Cu);
        const u32 value = word(rt, flags) & ~1u;
        put(rt, flags, value);
        give(ctx, value);
        call(rt, ctx, 0x088BFE70u, {self, frame.at(0u)});
    }
}

// Refreshes the record at object[0x24] (a0 = object): its counters and values from the members, then asks the follower at +0x1C
// for the next entry and raises the flag byte +0xE when that entry's span or the turn towards its target calls for it.
void func_088C2724(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 members = self + 4u;
    GuestFrame frame(ctx, 0x90u);
    const u32 record = word(rt, self + 0x24u);
    put16(rt, record + 0x68u, 1u);
    u32 first = word(rt, self + 4u);
    s32 mode;
    if (first == 0u || word(rt, members + 4u) == 0u || word(rt, members + 8u) == 0u) {
        mode = 6;
        put_float(rt, record + 0x1Cu, 78.0f);
        put_float(rt, record + 0x18u, 78.0f);
    } else {
        if (s8_at(rt, word(rt, members + 4u) + 3u) == 2) {
            put16(rt, record + 0x68u, word(rt, members + 0xCu) + 1u);
            first = word(rt, self + 4u);
        }
        const float level = float_at(rt, first + 0x1360u);
        mode = 7;
        put_float(rt, record + 0x1Cu, level);
        put_float(rt, record + 0x18u, level);
        if (s8_at(rt, word(rt, members + 4u) + 3u) != 0) mode = -1;
    }

    const u32 owner = word(rt, self);
    if (owner != 0u) put8(rt, record + 0xEu, call(rt, ctx, 0x088B1A18u, {owner}));
    if (u8_at(rt, record + 0xEu) == 0u) {
        const u32 kind = call(rt, ctx, 0x088B1A0Cu, {word(rt, self)});
        if (kind - 2u < 2u) put8(rt, record + 0xEu, 1u);
    }
    put_float(rt, record + 0x78u, 1.0f);
    put_float(rt, record + 0x70u, 1.0f);
    put_float(rt, record + 0x74u, 1.0f);
    call(rt, ctx, 0x088BB57Cu, {record});
    put16(rt, record + 0x6Au, u16_at(rt, record + 0x68u) | 1u);
    call(rt, ctx, 0x088BB5A0u, {record});
    call(rt, ctx, 0x088C4D20u, {self});

    const u32 follower = word(rt, self + 0x1Cu);
    if (follower == 0u) return;
    if (call_virtual(rt, ctx, follower, 8u, {follower}) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (mode == -1 && word(rt, members) != 0u && word(rt, members + 4u) != 0u && word(rt, members + 8u) != 0u) {
        mode = signed_of(call(rt, ctx, 0x088BF760u, {follower, members}));
    }
    mode = signed_of(call_virtual(rt, ctx, follower, 0x24u, {follower, static_cast<u32>(mode)}));
    call(rt, ctx, 0x088BF94Cu, {static_cast<u32>(mode), self});
    if (mode == 3) put8(rt, record + 0xEu, 1u);
    if (u8_at(rt, record + 0xEu) != 0u) return;

    const u32 sequence = frame.at(8u);
    call(rt, ctx, 0x088C50B8u, {sequence, follower, u8_at(rt, record + 0x10u)});
    const s32 length = s32_at(rt, sequence);
    s32 index = length + signed_of(u8_at(rt, record + 0x11u)) - 1;
    while (index >= length) index -= length;
    const u32 step = call(rt, ctx, 0x088C50C4u, {sequence, static_cast<u32>(index)});
    float span = float_at(rt, step + 0x18u);
    if (span < 0.0f) span = -span;
    if (span != 0.0f && !(1200.0f <= span)) {
        put8(rt, record + 0xEu, 1u);
        give(ctx, 1u);
        return;
    }

    // The request handed to the follower's handler (frame +0x10) and the position it is asked about (frame +0x38).
    put(rt, frame.at(0x18u), static_cast<u32>(mode));
    put(rt, frame.at(0x10u), 1u);
    put(rt, frame.at(0x14u), 1u);
    const u32 from = word(rt, members + 0xCu);
    const u32 to = word(rt, members + 8u);
    put(rt, frame.at(0x1Cu), u8_at(rt, record + 0x11u));
    const u32 position = call(rt, ctx, 0x088DF13Cu, {to, from});
    const float target = float_at(rt, position);
    const u32 anchor = word(rt, members + 4u);
    put_float(rt, frame.at(0x24u), 200.0f);
    put_float(rt, frame.at(0x20u), target);
    put_float(rt, frame.at(0x38u), float_at(rt, anchor + 0x10u));
    put_float(rt, frame.at(0x3Cu), float_at(rt, anchor + 0x14u));
    put_float(rt, frame.at(0x40u), float_at(rt, anchor + 0x18u));
    const u32 holder = call_virtual(rt, ctx, follower, 0x1Cu, {follower});
    call_virtual(rt, ctx, holder, 8u, {holder, follower, frame.at(0x10u)});

    const u32 anchor_now = word(rt, members + 4u);
    const float dx = float_at(rt, frame.at(0x38u)) - float_at(rt, anchor_now + 0x10u);
    const float dy = float_at(rt, frame.at(0x3Cu)) - float_at(rt, anchor_now + 0x14u);
    const float angle = call_float(rt, ctx, 0x08B4A430u, {}, {-dx, dy});
    const u32 anchor_last = word(rt, members + 4u);
    put_float(rt, frame.at(4u), angle);
    put_float(rt, frame.at(0u), float_at(rt, anchor_last + 0x704u));
    float turn = call_float(rt, ctx, 0x0893C60Cu, {frame.at(4u), frame.at(0u)});
    if (turn < 0.0f) turn = -turn;
    if (float_of(0x3DD67750u) < turn) put8(rt, record + 0xEu, 1u);
}

} // namespace st_088B4938
} // namespace gt::game

GT_DECOMP(0x088B4938u, gt::game::st_088B4938::func_088B4938, gt::ReturnKind::Word);
GT_DECOMP(0x088BAE08u, gt::game::st_088B4938::func_088BAE08, gt::ReturnKind::Word);
GT_DECOMP(0x088BE160u, gt::game::st_088B4938::func_088BE160, gt::ReturnKind::Void);
GT_DECOMP(0x088BE9C4u, gt::game::st_088B4938::func_088BE9C4, gt::ReturnKind::Word);
GT_DECOMP(0x088BF978u, gt::game::st_088B4938::func_088BF978, gt::ReturnKind::Word);
GT_DECOMP(0x088C066Cu, gt::game::st_088B4938::func_088C066C, gt::ReturnKind::Word);
GT_DECOMP(0x088C2724u, gt::game::st_088B4938::func_088C2724, gt::ReturnKind::Void);
