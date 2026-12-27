// Functions that share the helpers of this file.
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 vcall(Game &game, u32 object, u32 slot, std::initializer_list<u32> arguments) {
    return call_virtual(game, object, slot, arguments).v0;
}

u32 store16(Runtime &rt, u32 address, u32 value) {
    put16(rt, address, static_cast<u16>(value));
    return value;
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------
// 0x088C2E20 (a0 = state): one step of a state machine. The step's mode byte (state[0x24][0x10]) picks the branch; the
// normal one asks the object at state[0x1C] to advance (slot 0x18, argument 4), reads a float through slots 0x44 (or 0x40)
// and 0x14, folds it into state[0x24][0x10]'s timer and, when the window is met, reports code 6 or 7 through
// 0x088BF978. The other one reports 4, or drives the object at state+8 (byte +3 / +0xE / +0x69E) with slots 0x18 and 0x24
// and then 0x088BF94C.
GT_FUNCTION(0x088C2E20u, func_088C2E20, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 state = word(game, self + 0x24u);  // s2
    const u32 mode = u8_at(game, state + 0x10u);
    if (mode != 3u) {
        if (mode == 4u) {
              // the delay slot of the mode-4 test
            return;
        }
        const u32 step = word(game, self + 8u);  // a0 in the second branch
        const u32 object = word(game, self + 0x1Cu);
        if (static_cast<s8>(u8_at(game, step + 3u)) == 2 || u8_at(game, step + 0xEu) != 0u) {
            if ((u8_at(game, state + 0x97u) & 0x10u) != 0u) {
                if (u8_at(game, step + 0x69Eu) != 0u) {
                    if (vcall(game, object, 0x18u, {object, 3u}) != 0u) {
                        const u32 outcome = vcall(game, object, 0x24u, {object, 3u});
                        func_088BF94C(game, outcome, self);
                    }
                    return;
                }
            }
        }
        return;
    }
    const u32 object = word(game, self + 0x1Cu);  // s0
    if (vcall(game, object, 0x18u, {object, 4u}) == 0u) {
        func_088BF978(game, 6u, 0u, self);
        return;
    }
    func_088C50B8(game, frame.at(4u), object, 4u);
    if (static_cast<s32>(word(game, frame.at(4u))) < 6) {
        func_088BF978(game, 6u, 0u, self);
        return;
    }
    const u32 chain = self + 4u;              // s3
    const u32 child = word(game, chain + 4u);    // word(self + 8)
    bool early_slot = false;
    if (static_cast<s8>(u8_at(game, child + 3u)) == 0) {
        const u32 found = func_088DF13C(game, word(game, chain + 8u), word(game, chain + 0xCu));
        early_slot = u8_at(game, found + 0x25u) == 0u;
    }
    if (early_slot) (void)vcall(game, object, 0x40u, {object, frame.at(0u)});
    else (void)vcall(game, object, 0x44u, {object, frame.at(0u)});
    const float span = call_virtual(game, object, 0x14u, {object}).f0;  // f22
    const float half = hot::psp_mul(span, 0.5f);                                 // f21
    const float reach = span + half;                                        // f1
    const float timer = float_at(game, frame.at(0u));                         // f2
    if (reach <= timer) put_float(game, frame.at(0u), timer - span);
    u32 table = func_088DF13C(game, word(game, chain + 8u), word(game, chain + 0xCu));
    float low = float_at(game, table);                                        // f20
    table = func_088DF13C(game, word(game, chain + 8u), word(game, chain + 0xCu));
    float high = float_at(game, table + 4u);                                  // f0
    if (low < half) low = low + span;
    if (high < half) high = high + span;
    const float window = float_at(game, frame.at(0u));
      // v0 is the last 0x088DF13C result on both early exits
    if (!(high < window)) return;
    if (!(window <= low)) return;
    u32 code = 6u;
    if (static_cast<s8>((u8_at(game, word(game, chain + 4u) + 3u))) == 0 && u8_at(game, state + 0xA5u) == 0u) code = 7u;
    func_088BF978(game, code, 0u, self);
}

// ---------------------------------------------------------------------------------------------------------------
// 0x088DC974 (a0 = owner, a1 = mode): selection sort over the index list 0x088D9F80(owner) builds in the frame. Each
// candidate's key is 0x088DAA64(owner, index), plus 1000 times 0x088D4D14(owner+4, index) when that is positive, plus a
// penalty from 0x088DC90C (0xF4240, or 0x1E8480 when it answers 3); mode 2 / 4 sorts descending (the flag at sp+0x14), any
// other non-zero mode ascending.
// The sorted list goes through 0x088D4D48(owner+4, permutations); v0 is that call's (a1 == 0 leaves v0 untouched).
GT_FUNCTION(0x088DC974u, func_088DC974, Void, (Game &game, u32 owner, u32 mode)) {
    if (mode == 0u) return;
    Frame frame(game, 0x50u);
    const u32 descending = (mode == 2u || mode == 4u) ? 0u : 1u;
    put(game, frame.at(0x14u), descending);
    const u32 count = func_088D9F80(game, owner);
    for (s32 i = 0; static_cast<s32>(count) > i; ++i) store16(game, frame.at(0u) + static_cast<u32>(i) * 2u, static_cast<u32>(i));
    put(game, frame.at(0x10u), frame.at(0u));
    u32 lowest = 0u;  // s0
    for (;;) {
        const u32 total = func_088D9F80(game, owner);
        if (!(static_cast<s32>(lowest) < static_cast<s32>(total - 1u))) break;
        const u32 at = word(game, frame.at(0x10u));
        u32 current = static_cast<u32>(static_cast<s16>(u16_at(game, at)));  // s6
        u32 best = func_088DAA64(game, owner, current);
        const u32 best_delay = RaceParameter_delay_start_second(game, owner + 4u, current);
        if (static_cast<s32>(best_delay) > 0) best += best_delay * 1000u;
        {
            const u32 penalty = func_088DC90C(game, owner, current);
            if (penalty == 0u) best += 0xF4240u;
            else if (penalty == 3u) best += 0x1E8480u;
        }
        const u32 next = lowest + 1u;
        u32 index = next;
        u32 slot = frame.at(0u) + next * 2u;
        for (;;) {
            const u32 total_now = func_088D9F80(game, owner);
            if (!(static_cast<s32>(index) < static_cast<s32>(total_now))) break;
            const u32 element = static_cast<u32>(static_cast<s16>(u16_at(game, slot)));  // s1
            u32 key = func_088DAA64(game, owner, element);
            const u32 key_delay = RaceParameter_delay_start_second(game, owner + 4u, element);
            if (static_cast<s32>(key_delay) > 0) key += key_delay * 1000u;
            const u32 penalty = func_088DC90C(game, owner, element);
            if (penalty == 0u) key += 0xF4240u;
            else if (penalty == 3u) key += 0x1E8480u;
            const u32 below = static_cast<s32>(best) < static_cast<s32>(key) ? 1u : 0u;
            if (best != key && descending != below) {
                best = key;
                store16(game, at, element);
                store16(game, slot, current);
                current = element;
            }
            ++index;
            slot += 2u;
        }
        lowest = next;
        put(game, frame.at(0x10u), at + 2u);
    }
    // The permutation for the list: entry [sorted[i]] = i, byte-swapped (`wsbh`), at sp+8.
    for (s32 i = 0; i < static_cast<s32>(func_088D9F80(game, owner)); ++i) {
        const u32 slot = static_cast<u32>(static_cast<s16>((u16_at(game, frame.at(0u) + static_cast<u32>(i) * 2u))));
        const u32 rank = static_cast<u32>(i);
        store16(game, frame.at(8u) + slot * 2u, ((rank & 0x00FF00FFu) << 8u) | ((rank >> 8u) & 0x00FF00FFu));
    }
    func_088D4D48(game, owner + 4u, frame.at(8u));
}

} // namespace gt::game
