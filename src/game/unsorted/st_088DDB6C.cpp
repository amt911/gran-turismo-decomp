// Structured rewrites of functions from 088DDB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088DDB6C {

using namespace gt::game::structured;

namespace {

// Writes one (key, 64-bit value) result to the race session through 0x088E4360, the value sign-extended from 32 bits.
static void record_result_737(Runtime &rt, AllegrexContext &ctx, u32 session, u32 key, u32 value) {
    call(rt, ctx, 0x088E4360u, {session, key, value, static_cast<u32>(signed_of(value) >> 31)});
}

// Stores the state's +0x14 word at object+0x51C, then sets +0x526 of the held object to whether its +0x11C is set (also v0).
static void finish_state_737(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 state_out, u32 object) {
    put(rt, object + 0x51Cu, word(rt, state_out + 0x14u));
    const u32 current = word(rt, holder);
    const u32 present = word(rt, current + 0x11Cu) != 0u ? 1u : 0u;
    put8(rt, current + 0x526u, present);
    give(ctx, present);
}

} // namespace

// Ends the race (argument 0): stops its parts, tells the world about each active car, records the results in the
// session (+0x640) when there is one, then raises the end-of-race flags.
void func_088DDB6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 race = argument(ctx, 0);
    GuestFrame frame(ctx, 0x440u);
    const u32 counters = word(rt, race + 0x130u);
    put(rt, counters + 0x38u, 0u);
    put(rt, counters + 0x3Cu, 0u);
    const u32 counters_again = word(rt, race + 0x130u);
    put(rt, counters_again + 0x40u, 0u);
    put(rt, counters_again + 0x44u, 0u);
    call(rt, ctx, 0x088D1F60u, {word(rt, race + 0x618u), 0u});
    if (word(rt, race + 0x628u) != 0u) call(rt, ctx, 0x088CF0E0u, {word(rt, race + 0x628u)});
    if (word(rt, race + 0x630u) != 0u) call(rt, ctx, 0x088E77C0u, {word(rt, race + 0x630u)});

    for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {race})); ++index) {
        put8(rt, word(rt, race + 0x598u) + index * 8u, 1u);
        const u32 car = word(rt, race + 0xC0u) + index * 0x2F8u;
        if (word(rt, car + 4u) != 1u) continue;
        const u32 world = word(rt, race + 0x148u);
        const u32 player = word(rt, car + 0x1Cu) == 1u ? 1u : 0u;
        const u32 view_source = word(rt, race + 0x14Cu);
        const u32 method = word(rt, word(rt, world) + 0x40u);
        const u32 view = call(rt, ctx, 0x088F8D58u, {view_source, static_cast<u32>(index)});
        call(rt, ctx, method, {world, static_cast<u32>(index), player, view});
    }

    if (word(rt, race + 0x640u) != 0u) {
        const u32 rules = race + 4u;
        const u32 totals = word(rt, race + 0x130u);
        call(rt, ctx, 0x088E4360u, {word(rt, race + 0x640u), 0x4Fu, word(rt, totals + 0x48u), word(rt, totals + 0x4Cu)});
        const u32 byte_value = u8_at(rt, word(rt, race + 0x130u) + 0xFu);
        call(rt, ctx, 0x088E4360u, {word(rt, race + 0x640u), 7u, byte_value, 0u});
        u32 session = word(rt, race + 0x640u);
        const u32 entry_max = call(rt, ctx, guest::over_entry_max, {rules});
        call(rt, ctx, 0x088E4360u, {session, 0xDu, entry_max, 0u});
        session = word(rt, race + 0x640u);
        const u32 type = call(rt, ctx, guest::race_type, {rules});
        call(rt, ctx, 0x088E4360u, {session, 0x12u, type, 0u});
        session = word(rt, race + 0x640u);
        const u32 no_collision = call(rt, ctx, guest::disable_collision, {rules});
        call(rt, ctx, 0x088E4360u, {session, 0x14u, no_collision, 0u});
        session = word(rt, race + 0x640u);
        record_result_737(rt, ctx, session, 0x16u, call(rt, ctx, 0x088DA160u, {race}));
        session = word(rt, race + 0x640u);
        record_result_737(rt, ctx, session, 0xCu, call(rt, ctx, 0x088DA168u, {race}));
        session = word(rt, race + 0x640u);
        record_result_737(rt, ctx, session, 0x13u, call(rt, ctx, 0x088DA170u, {race, 0u}));

        const u64 total_time = call_wide(rt, ctx, 0x088E43A8u, {word(rt, race + 0x640u), 0u});
        const u64 used_time = call_wide(rt, ctx, 0x088E6D90u, {word(rt, race + 0x640u), 0xFFFFFFFFu});
        const u64 time = total_time - used_time;
        call(rt, ctx, 0x088E4360u,
             {word(rt, race + 0x640u), 0x19u, static_cast<u32>(time), static_cast<u32>(time >> 32)});

        const s32 cars = signed_of(call(rt, ctx, 0x088D9F80u, {race}));
        for (s32 index = 0; index < cars; ++index) {
            const u32 number = static_cast<u32>(index);
            if (call(rt, ctx, 0x088DC858u, {race, number}) != 0u) continue;
            session = word(rt, race + 0x640u);
            const u32 car = word(rt, race + 0xC0u) + number * 0x2F8u;
            record_result_737(rt, ctx, session, 0xEu, call(rt, ctx, 0x088DA1C8u, {race, number}));
            session = word(rt, race + 0x640u);
            record_result_737(rt, ctx, session, 0xFu, call(rt, ctx, 0x088D636Cu, {rules, number}));
            record_result_737(rt, ctx, word(rt, race + 0x640u), 0x10u, number);
            session = word(rt, race + 0x640u);
            record_result_737(rt, ctx, session, 0x27u, call(rt, ctx, 0x088E82E4u, {car, 0xFFFFFFFFu}));
            session = word(rt, race + 0x640u);
            record_result_737(rt, ctx, session, 0x28u, call(rt, ctx, 0x088E82E4u, {car, 0u}));
            session = word(rt, race + 0x640u);
            record_result_737(rt, ctx, session, 0x29u, call(rt, ctx, 0x088E82E4u, {car, 1u}));
            session = word(rt, race + 0x640u);
            record_result_737(rt, ctx, session, 0x2Au, call(rt, ctx, 0x088E82E4u, {car, 2u}));
            break;
        }

        const u32 chosen = call(rt, ctx, 0x088DD984u, {race, 0u});
        if (signed_of(chosen) >= 0) {
            const u32 entry = word(rt, race + 0x644u) + chosen * 0xD0u;
            for (u32 field = 0u; field < 12u; ++field) {
                // Keys 0x1A-0x1F for the first six words, 0x21-0x26 for the next six.
                const u32 key = field < 6u ? 0x1Au + field : 0x1Bu + field;
                const u32 value = word(rt, entry + field * 4u);
                record_result_737(rt, ctx, word(rt, race + 0x640u), key, value);
            }
            record_result_737(rt, ctx, word(rt, race + 0x640u), 0x20u, chosen);
            const u32 world = word(rt, race + 0x148u);
            if (call_virtual(rt, ctx, world, 0x7Cu, {world, chosen, entry}) != 0u) {
                const u32 thousandths = static_cast<u32>(gt::trunc_word(float_at(rt, entry + 0x34u) * 1000.0f));
                record_result_737(rt, ctx, word(rt, race + 0x640u), 0x2Fu, thousandths);
                const u32 entries = call(rt, ctx, 0x088E444Cu, {word(rt, race + 0x640u)});
                if (signed_of(entries) > 0) {
                    const s32 laps = quotient(s32_at(rt, entry + 0x38u), signed_of(entries + 0xCu));
                    float first_ratio = 0.0f;
                    float second_ratio = 0.0f;
                    if (laps != 0) {
                        const u32 subtracted = word(rt, entry + 0x3Cu);
                        const u32 extra = word(rt, entry + 0x40u);
                        const float count = static_cast<float>(laps);
                        const s32 kept = signed_of(static_cast<u32>(laps) - subtracted + extra);
                        first_ratio = static_cast<float>(kept) / count * 10000.0f;
                        second_ratio = static_cast<float>(signed_of(extra)) / count * 10000.0f;
                    }
                    const u32 first_points = static_cast<u32>(gt::trunc_word(first_ratio));
                    const u32 second_points = static_cast<u32>(gt::trunc_word(second_ratio));
                    record_result_737(rt, ctx, word(rt, race + 0x640u), 0x30u, first_points);
                    record_result_737(rt, ctx, word(rt, race + 0x640u), 0x31u, second_points);
                }
                call(rt, ctx, 0x088E436Cu, {word(rt, race + 0x640u), 0x33u, entry + 0x50u});
            }
        }

        const u32 bonus = word(rt, race + 0x5B0u);
        if (bonus != 0u) record_result_737(rt, ctx, word(rt, race + 0x640u), 0x39u, bonus);
        call(rt, ctx, guest::memset, {frame.at(0u), 0u, 0x400u});
        call(rt, ctx, 0x088E4168u, {word(rt, race + 0x640u), frame.at(0u), 0x400u});
        if (call(rt, ctx, 0x088D9D50u, {race}) == 0u) call(rt, ctx, 0x088E6E14u, {word(rt, race + 0x640u), 6u});
    }

    call(rt, ctx, 0x088D776Cu, {race, 1u});
    call(rt, ctx, 0x088DC1B8u, {race, 3u});
    const u32 listener = word(rt, race + 0x134u);
    put8(rt, race + 0x1Fu, 0u);
    put8(rt, race + 0x23u, 0u);
    put8(rt, race + 0x5C1u, 1u);
    if (listener != 0u) call_virtual(rt, ctx, listener, 0x34u, {listener});
    call(rt, ctx, 0x088DC784u, {race, 1u});
    const u32 pending = u8_at(rt, race + 0x5BAu);
    if (pending != 0u) put8(rt, race + 0x22u, 1u);
    give(ctx, pending);
}

// Releases car slot `index` (argument 1) of the race object (argument 0); with the flag (argument 2, low byte) the world
// and the session are told too. Returns 1 when done, 0 when the object or the slot refuses.
void func_088DEDE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 notify = argument(ctx, 2) & 0xFFu;
    GuestFrame frame(ctx, 0x30u);
    if (call(rt, ctx, 0x088DE24Cu, {object, 0u, 0u}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 slot = word(rt, object + 0xC0u) + index * 0x2F8u;
    u32 state = word(rt, slot + 4u);
    if (state == 1u) {
        if (call(rt, ctx, 0x088DE3F0u, {object, index}) == 0u) {
            call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
            give(ctx, 0u);
            return;
        }
        state = word(rt, slot + 4u);
    }
    if (state != 3u) {
        const u32 callback = word(rt, object + 0x11Cu);
        if (callback != 0u) {
            const u32 first = word(rt, slot);
            const u32 context_word = word(rt, object + 0x128u);
            put(rt, frame.at(0u), first);
            const u32 field_1C = word(rt, slot + 0x1Cu);
            put(rt, frame.at(8u), context_word);
            put(rt, frame.at(4u), field_1C);
            put(rt, frame.at(0xCu), 0u);
            give(ctx, field_1C);
            call(rt, ctx, callback, {index, frame.at(0u), callback});
        }
        if (notify != 0u && word(rt, object + 0x640u) != 0u) {
            const u32 world = word(rt, object + 0x148u);
            call_virtual(rt, ctx, world, 0x2Cu, {world, index});
            call(rt, ctx, 0x088E5FE4u, {word(rt, object + 0x640u), word(rt, slot + 0x2E4u)});
        }
        call(rt, ctx, 0x088E8184u, {slot});
    }
    call(rt, ctx, 0x088D9BBCu, {object, 0u, 0u});
    give(ctx, 1u);
}

// Clears the four bytes at +0x4AC and the byte at +0x52B of the object held by argument 0; returns that object.
void func_088E4380(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    for (u32 index = 0u; index != 4u; ++index) put8(rt, word(rt, holder) + index + 0x4ACu, 0u);
    const u32 object = word(rt, holder);
    put8(rt, object + 0x52Bu, 0u);
    give(ctx, object);
}

// 1 when the virtual at +0x34 of the object held by argument 0 answers nonzero and its byte +0x525 is set, else 0.
void func_088E494C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    const bool answered = call_virtual(rt, ctx, object, 0x34u, {object}) != 0u;
    const bool result = answered && u8_at(rt, word(rt, holder) + 0x525u) != 0u;
    give(ctx, result ? 1u : 0u);
}

// 0 only when the object held by argument 0 has byte +0x554 clear and byte +0x525 set, else 1.
void func_088E4A30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const bool result = u8_at(rt, object + 0x554u) != 0u || u8_at(rt, object + 0x525u) == 0u;
    give(ctx, result ? 1u : 0u);
}

// Address of record `index` (argument 1, 0x90 bytes each) in the table at +0x218 of the object held by argument 0.
void func_088E4C08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    const u32 index = argument(ctx, 1);
    give(ctx, object + index * 0x90u + 0x218u);
}

// Copies the state held by the +0x114 block of the object (holder in argument 0) into argument 1 (may be null), as its
// +0x548 / +0x54C line allows; argument 2 is the byte written when the two agree.
void func_088E5454(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 mode = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (out == 0u) return;
    const u32 owner = word(rt, holder);
    const u32 line = word(rt, owner + 0x548u);
    if (line == 0xFFFFFFFFu) {
        finish_state_737(rt, ctx, holder, out, owner);
        return;
    }
    const u32 other_line = word(rt, owner + 0x54Cu);
    if (line == other_line) {
        const u32 moved = u16_at(rt, out + 2u);
        put8(rt, out, line);
        put16(rt, out + 0x10u, moved);
        put8(rt, out + 1u, mode);
        call(rt, ctx, 0x088EF2C4u, {word(rt, word(rt, holder) + 0x114u), out, mode});
        put8(rt, word(rt, holder) + 0x514u, 1u);
        finish_state_737(rt, ctx, holder, out, word(rt, holder));
        return;
    }
    if (other_line == 0xFFFFFFFFu) {
        finish_state_737(rt, ctx, holder, out, owner);
        return;
    }

    call(rt, ctx, guest::heap_lock, {word(rt, owner + 0x114u) + 4u, 0xFFFFFFFFu});
    const u32 block = word(rt, word(rt, holder) + 0x114u);
    const u32 state = u8_at(rt, block + 0x280u) != 0u ? block + 0x160u : block + 0x40u;
    const u32 low_40 = word(rt, state + 0x40u), high_44 = word(rt, state + 0x44u);
    const u32 field_38 = word(rt, state + 0x38u), field_3C = word(rt, state + 0x3Cu);
    put(rt, out + 0x38u, field_38);
    put(rt, out + 0x3Cu, field_3C);
    if ((low_40 | high_44) != 0u) {
        put(rt, out + 0x40u, low_40);
        put(rt, out + 0x44u, high_44);
    }
    const u32 field_48 = word(rt, state + 0x48u), field_4C = word(rt, state + 0x4Cu);
    const u32 field_20 = word(rt, state + 0x20u), field_24 = word(rt, state + 0x24u);
    const u32 byte_01 = u8_at(rt, state + 0x01u), byte_1A = u8_at(rt, state + 0x1Au);
    const u32 half_0C = u16_at(rt, state + 0x0Cu), byte_0E = u8_at(rt, state + 0x0Eu);
    const u32 half_0A = u16_at(rt, state + 0x0Au), half_10 = u16_at(rt, state + 0x10u);
    const u32 byte_00 = u8_at(rt, state), field_14 = word(rt, state + 0x14u);
    const u32 byte_18 = u8_at(rt, state + 0x18u), byte_19 = u8_at(rt, state + 0x19u);
    const u32 byte_1B = u8_at(rt, state + 0x1Bu);
    const u32 field_2C = word(rt, state + 0x2Cu), field_28 = word(rt, state + 0x28u);
    const u32 byte_13 = u8_at(rt, state + 0x13u);
    put8(rt, out + 0x01u, byte_01);
    put8(rt, out + 0x1Au, byte_1A);
    put16(rt, out + 0x0Cu, half_0C);
    put8(rt, out + 0x0Eu, byte_0E);
    put16(rt, out + 0x0Au, half_0A);
    put16(rt, out + 0x10u, half_10);
    put8(rt, out, byte_00);
    put(rt, out + 0x48u, field_48);
    put(rt, out + 0x4Cu, field_4C);
    put(rt, out + 0x14u, field_14);
    put8(rt, out + 0x18u, byte_18);
    put8(rt, out + 0x19u, byte_19);
    put8(rt, out + 0x1Bu, byte_1B);
    put(rt, out + 0x20u, field_20);
    put(rt, out + 0x24u, field_24);
    put(rt, out + 0x28u, field_28);
    put(rt, out + 0x2Cu, field_2C);
    if (byte_13 != 0u) put8(rt, out + 0x13u, 1u);

    // The +0x30 / +0x34 pair is taken when +0x34 is positive, or zero with a nonzero +0x30.
    const s32 count = s32_at(rt, state + 0x34u);
    const u32 first = word(rt, state + 0x30u);
    if (count > 0 || (count == 0 && first != 0u)) {
        put(rt, out + 0x30u, first);
        put(rt, out + 0x34u, static_cast<u32>(count));
    }
    for (u32 offset = 0x5Cu; offset != 0x11Cu; offset += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = unaligned_word(rt, state + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put_unaligned(rt, out + offset + i * 4u, words[i]);
    }
    const u32 field_50 = unaligned_word(rt, state + 0x50u);
    const u32 field_54 = unaligned_word(rt, state + 0x54u);
    const u32 field_58 = unaligned_word(rt, state + 0x58u);
    put_unaligned(rt, out + 0x54u, field_54);
    put_unaligned(rt, out + 0x50u, field_50);
    put_unaligned(rt, out + 0x58u, field_58);
    call(rt, ctx, guest::heap_unlock, {word(rt, word(rt, holder) + 0x114u) + 4u});

    const u32 object = word(rt, holder);
    const u32 selected = word(rt, object + 0x510u);
    if (selected == 0xFFFFFFFFu) {
        put8(rt, object + 0x514u, 0u);
    } else {
        put8(rt, object + 0x514u, selected == u8_at(rt, out + 0x1Bu) ? 1u : 0u);
    }
    finish_state_737(rt, ctx, holder, out, word(rt, holder));
}

// Whether the object held by argument 0 is busy: from its +0x534, the +0x548 / +0x54C line, the count at +0x550,
// then 0x08B08A58 on +0xA8 and, failing that, the byte at +0x524.
void func_088E5B9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 object = word(rt, holder);
    u32 result = 0u;
    if (word(rt, object + 0x534u) == 1u) {
        result = 1u;
    } else {
        const u32 line = word(rt, object + 0x548u);
        if (line != 0xFFFFFFFFu) {
            if (line != word(rt, object + 0x54Cu)) {
                result = 1u;
            } else if (s32_at(rt, object + 0x550u) >= 2) {
                if (call(rt, ctx, 0x08B08A58u, {word(rt, object + 0xA8u), object}) != 0u) {
                    result = 1u;
                } else {
                    result = u8_at(rt, word(rt, holder) + 0x524u);
                }
            }
        }
    }
    give(ctx, result);
}

} // namespace st_088DDB6C
} // namespace gt::game

GT_DECOMP(0x088DDB6Cu, gt::game::st_088DDB6C::func_088DDB6C, gt::ReturnKind::Void);
GT_DECOMP(0x088DEDE0u, gt::game::st_088DDB6C::func_088DEDE0, gt::ReturnKind::Word);
GT_DECOMP(0x088E4380u, gt::game::st_088DDB6C::func_088E4380, gt::ReturnKind::Word);
GT_DECOMP(0x088E494Cu, gt::game::st_088DDB6C::func_088E494C, gt::ReturnKind::Word);
GT_DECOMP(0x088E4A30u, gt::game::st_088DDB6C::func_088E4A30, gt::ReturnKind::Word);
GT_DECOMP(0x088E4C08u, gt::game::st_088DDB6C::func_088E4C08, gt::ReturnKind::Word);
GT_DECOMP(0x088E5454u, gt::game::st_088DDB6C::func_088E5454, gt::ReturnKind::Word);
GT_DECOMP(0x088E5B9Cu, gt::game::st_088DDB6C::func_088E5B9C, gt::ReturnKind::Word);
