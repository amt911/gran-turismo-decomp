// Structured rewrites of functions from 088DDB6C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_088DDB6C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088DDB6C;

// Releases car slot `index` (argument 1) of the race object (argument 0); with the flag (argument 2, low byte) the world
// and the session are told too. Returns 1 when done, 0 when the object or the slot refuses.
GT_FUNCTION(0x088DEDE0u, func_088DEDE0, Word, (Game &game, u32 object, u32 index, u32 a2)) {
    const u32 notify = a2 & 0xFFu;
    Frame frame(game, 0x30u);
    if (func_088DE24C(game, object, 0u, 0u) == 0u) {
        return 0u;
    }
    const u32 slot = word(game, object + 0xC0u) + index * 0x2F8u;
    u32 state = word(game, slot + 4u);
    if (state == 1u) {
        if (func_088DE3F0(game, object, index) == 0u) {
            func_088D9BBC(game, object, 0u, 0u);
            return 0u;
        }
        state = word(game, slot + 4u);
    }
    if (state != 3u) {
        const u32 callback = word(game, object + 0x11Cu);
        if (callback != 0u) {
            const u32 first = word(game, slot);
            const u32 context_word = word(game, object + 0x128u);
            put(game, frame.at(0u), first);
            const u32 field_1C = word(game, slot + 0x1Cu);
            put(game, frame.at(8u), context_word);
            put(game, frame.at(4u), field_1C);
            put(game, frame.at(0xCu), 0u);
            call_address(game, callback, {index, frame.at(0u), callback});
        }
        if (notify != 0u && word(game, object + 0x640u) != 0u) {
            const u32 world = word(game, object + 0x148u);
            call_virtual(game, world, 0x2Cu, {world, index});
            func_088E5FE4(game, word(game, object + 0x640u), word(game, slot + 0x2E4u));
        }
        func_088E8184(game, slot);
    }
    func_088D9BBC(game, object, 0u, 0u);
    return 1u;
}

// Clears the four bytes at +0x4AC and the byte at +0x52B of the object held by argument 0; returns that object.
GT_FUNCTION(0x088E4380u, func_088E4380, Void, (Game &game, u32 holder)) {
    for (u32 index = 0u; index != 4u; ++index) put8(game, word(game, holder) + index + 0x4ACu, 0u);
    const u32 object = word(game, holder);
    put8(game, object + 0x52Bu, 0u);
}

// 1 when the virtual at +0x34 of the object held by argument 0 answers nonzero and its byte +0x525 is set, else 0.
GT_FUNCTION(0x088E494Cu, func_088E494C, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    const bool answered = call_virtual(game, object, 0x34u, {object}).v0 != 0u;
    const bool result = answered && u8_at(game, word(game, holder) + 0x525u) != 0u;
    return result ? 1u : 0u;
}

// 0 only when the object held by argument 0 has byte +0x554 clear and byte +0x525 set, else 1.
GT_FUNCTION(0x088E4A30u, func_088E4A30, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const bool result = u8_at(game, object + 0x554u) != 0u || u8_at(game, object + 0x525u) == 0u;
    return result ? 1u : 0u;
}

// Address of record `index` (argument 1, 0x90 bytes each) in the table at +0x218 of the object held by argument 0.
GT_FUNCTION(0x088E4C08u, func_088E4C08, Word, (Game &game, u32 a0, u32 index)) {
    const u32 object = word(game, a0);
    return object + index * 0x90u + 0x218u;
}

// Copies the state held by the +0x114 block of the object (holder in argument 0) into argument 1 (may be null), as its
// +0x548 / +0x54C line allows; argument 2 is the byte written when the two agree.
GT_FUNCTION(0x088E5454u, func_088E5454, Void, (Game &game, u32 holder, u32 out, u32 mode)) {
    Frame frame(game, 0x20u);
    if (out == 0u) return;
    const u32 owner = word(game, holder);
    const u32 line = word(game, owner + 0x548u);
    if (line == 0xFFFFFFFFu) {
        finish_state_737(game.rt, game.ctx, holder, out, owner);
        return;
    }
    const u32 other_line = word(game, owner + 0x54Cu);
    if (line == other_line) {
        const u32 moved = u16_at(game, out + 2u);
        put8(game, out, line);
        put16(game, out + 0x10u, moved);
        put8(game, out + 1u, mode);
        func_088EF2C4(game, word(game, word(game, holder) + 0x114u), out);
        put8(game, word(game, holder) + 0x514u, 1u);
        finish_state_737(game.rt, game.ctx, holder, out, word(game, holder));
        return;
    }
    if (other_line == 0xFFFFFFFFu) {
        finish_state_737(game.rt, game.ctx, holder, out, owner);
        return;
    }

    gt_libc_page_heap_heap_lock(game, word(game, owner + 0x114u) + 4u);
    const u32 block = word(game, word(game, holder) + 0x114u);
    const u32 state = u8_at(game, block + 0x280u) != 0u ? block + 0x160u : block + 0x40u;
    const u32 low_40 = word(game, state + 0x40u), high_44 = word(game, state + 0x44u);
    const u32 field_38 = word(game, state + 0x38u), field_3C = word(game, state + 0x3Cu);
    put(game, out + 0x38u, field_38);
    put(game, out + 0x3Cu, field_3C);
    if ((low_40 | high_44) != 0u) {
        put(game, out + 0x40u, low_40);
        put(game, out + 0x44u, high_44);
    }
    const u32 field_48 = word(game, state + 0x48u), field_4C = word(game, state + 0x4Cu);
    const u32 field_20 = word(game, state + 0x20u), field_24 = word(game, state + 0x24u);
    const u32 byte_01 = u8_at(game, state + 0x01u), byte_1A = u8_at(game, state + 0x1Au);
    const u32 half_0C = u16_at(game, state + 0x0Cu), byte_0E = u8_at(game, state + 0x0Eu);
    const u32 half_0A = u16_at(game, state + 0x0Au), half_10 = u16_at(game, state + 0x10u);
    const u32 byte_00 = u8_at(game, state), field_14 = word(game, state + 0x14u);
    const u32 byte_18 = u8_at(game, state + 0x18u), byte_19 = u8_at(game, state + 0x19u);
    const u32 byte_1B = u8_at(game, state + 0x1Bu);
    const u32 field_2C = word(game, state + 0x2Cu), field_28 = word(game, state + 0x28u);
    const u32 byte_13 = u8_at(game, state + 0x13u);
    put8(game, out + 0x01u, byte_01);
    put8(game, out + 0x1Au, byte_1A);
    put16(game, out + 0x0Cu, half_0C);
    put8(game, out + 0x0Eu, byte_0E);
    put16(game, out + 0x0Au, half_0A);
    put16(game, out + 0x10u, half_10);
    put8(game, out, byte_00);
    put(game, out + 0x48u, field_48);
    put(game, out + 0x4Cu, field_4C);
    put(game, out + 0x14u, field_14);
    put8(game, out + 0x18u, byte_18);
    put8(game, out + 0x19u, byte_19);
    put8(game, out + 0x1Bu, byte_1B);
    put(game, out + 0x20u, field_20);
    put(game, out + 0x24u, field_24);
    put(game, out + 0x28u, field_28);
    put(game, out + 0x2Cu, field_2C);
    if (byte_13 != 0u) put8(game, out + 0x13u, 1u);

    // The +0x30 / +0x34 pair is taken when +0x34 is positive, or zero with a nonzero +0x30.
    const s32 count = s32_at(game, state + 0x34u);
    const u32 first = word(game, state + 0x30u);
    if (count > 0 || (count == 0 && first != 0u)) {
        put(game, out + 0x30u, first);
        put(game, out + 0x34u, static_cast<u32>(count));
    }
    for (u32 offset = 0x5Cu; offset != 0x11Cu; offset += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = unaligned_word(game, state + offset + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put_unaligned(game, out + offset + i * 4u, words[i]);
    }
    const u32 field_50 = unaligned_word(game, state + 0x50u);
    const u32 field_54 = unaligned_word(game, state + 0x54u);
    const u32 field_58 = unaligned_word(game, state + 0x58u);
    put_unaligned(game, out + 0x54u, field_54);
    put_unaligned(game, out + 0x50u, field_50);
    put_unaligned(game, out + 0x58u, field_58);
    gt_libc_page_heap_heap_unlock(game, word(game, word(game, holder) + 0x114u) + 4u);

    const u32 object = word(game, holder);
    const u32 selected = word(game, object + 0x510u);
    if (selected == 0xFFFFFFFFu) {
        put8(game, object + 0x514u, 0u);
    } else {
        put8(game, object + 0x514u, selected == u8_at(game, out + 0x1Bu) ? 1u : 0u);
    }
    finish_state_737(game.rt, game.ctx, holder, out, word(game, holder));
}

// Whether the object held by argument 0 is busy: from its +0x534, the +0x548 / +0x54C line, the count at +0x550,
// then 0x08B08A58 on +0xA8 and, failing that, the byte at +0x524.
GT_FUNCTION(0x088E5B9Cu, func_088E5B9C, Word, (Game &game, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    u32 result = 0u;
    if (word(game, object + 0x534u) == 1u) {
        result = 1u;
    } else {
        const u32 line = word(game, object + 0x548u);
        if (line != 0xFFFFFFFFu) {
            if (line != word(game, object + 0x54Cu)) {
                result = 1u;
            } else if (s32_at(game, object + 0x550u) >= 2) {
                if (func_08B08A58(game, word(game, object + 0xA8u)) != 0u) {
                    result = 1u;
                } else {
                    result = u8_at(game, word(game, holder) + 0x524u);
                }
            }
        }
    }
    return result;
}

} // namespace gt::game
