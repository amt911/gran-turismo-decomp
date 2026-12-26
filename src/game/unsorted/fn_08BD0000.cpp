// Functions from 08BD0000 on, in address order.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Copies the shared-pointer pair of the weak reference at a1 (object +0x20, control block +0x24) into the pointer at a0 and returns it.
// Takes a use on the control block (its count at +4) only while that count is nonzero: an ll/sc loop, read again when it changed.
GT_FUNCTION(0x08BD0310u, func_08BD0310, Void, (Game &game, u32 out, u32 source)) {
    const u32 control = word(game, source + 0x24u);
    put(game, out + 4u, control);
    if (control != 0u) {
        for (;;) {
            const u32 uses = word(game, control + 4u);
            if (uses == 0u) break;
            if (word(game, control + 4u) == uses) {
                put(game, control + 4u, uses + 1u);
                break;
            }
        }
    }
    const u32 object = word(game, source + 0x20u);
    put(game, out, object);
}

// 0x08BD2A58: copies three floats from the object word(source) reads into dest, re-reading that word per element
// (v0 = the last re-read, f0 = the last float).
GT_FUNCTION(0x08BD2A58u, func_08BD2A58, Void, (Game &game, u32 dest, u32 source)) {
    put(game, dest, bits_of(float_at(game, word(game, source))));
    put(game, dest + 4u, bits_of(float_at(game, word(game, source) + 4u)));
    const u32 object = word(game, source);
    const float z = float_at(game, object + 8u);
    put(game, dest + 8u, bits_of(z));
}

GT_FUNCTION(0x08BD2A80u, func_08BD2A80, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    float kept_f0 = 0.0f;
    for (u32 offset = 0u; offset < 0x10u; offset += 4u) { answer = word(game, a1);  kept_f0 = float_at(game, answer + offset); put(game, a0 + offset, bits_of(kept_f0)); }
}

GT_FUNCTION(0x08BD2AB4u, func_08BD2AB4, Void, (Game &game, u32)) {
    func_089000F4(game);
}

GT_FUNCTION(0x08BD2ABCu, func_08BD2ABC, Void, (Game &game, u32)) {
    func_089000FC(game);
}

GT_FUNCTION(0x08BD2AC4u, func_08BD2AC4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0890013C(game, a0 + 0xFFFFFFF8u, a1);
}

GT_FUNCTION(0x08BD2B04u, func_08BD2B04, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08900158(game, a0 + 0xFFFFFFF8u, a1, a2);
}

GT_FUNCTION(0x08BD2B0Cu, func_08BD2B0C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089002E8(game, a0 + 0xFFFFFFFCu, a1);
}

GT_FUNCTION(0x08BD2B48u, func_08BD2B48, Void, (Game &game, u32 self, u32 a1, u32, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x10u);
    put(game, self, 0u);
    put(game, self + 4u, 0u);
    put8(game, self + 8u, 0u);
    (void)func_08BD2B14(game, self, a1, 0u, a3, a4, a5, a6, a7);
}

GT_FUNCTION(0x08BD2BB8u, func_08BD2BB8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC4358u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BD2BC8u, func_08BD2BC8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC4358u);
    return 0x08CC4358u;
}

// func_08BD2BD8 / BF0 / C08 / C20 / C38(field, delta): *field += delta unless *field is null; v0 = the old *field.
GT_FUNCTION(0x08BD2BD8u, func_08BD2BD8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a0);
    if (old != 0u) put(game, a0, old + a1);
}

GT_FUNCTION(0x08BD2BF0u, func_08BD2BF0, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a0);
    if (old != 0u) put(game, a0, old + a1);
}

GT_FUNCTION(0x08BD2C08u, func_08BD2C08, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a0);
    if (old != 0u) put(game, a0, old + a1);
}

GT_FUNCTION(0x08BD2C20u, func_08BD2C20, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a0);
    if (old != 0u) put(game, a0, old + a1);
}

GT_FUNCTION(0x08BD2C38u, func_08BD2C38, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 old = word(game, a0);
    if (old != 0u) put(game, a0, old + a1);
}

GT_FUNCTION(0x08BD2C50u, func_08BD2C50, Void, (Game &game, u32 a0)) {
    if (a0 == 0u) return;
    func_08AF75A0(game, a0);
}

GT_FUNCTION(0x08BD2C68u, func_08BD2C68, Void, (Game &game, u32 field, u32 delta)) {
    const u32 old = word(game, field);
    const u32 sum = old + delta;
    // func_08BD2C68 sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    put(game, field, sum);
    func_08AF98F0(game, sum, true ? 0u : delta);
}

// func_08BD2C94 / func_08BD2CDC / func_08BD2D00 / func_08BD2C68(field, delta): as above, then for a non-null *field a tail call (a0 = the new
// pointer, a1 = delta, a2 = field; func_08BD2C68 passes a1 = 0 and has v0 = the new pointer even when *field is null).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): func_08BD2C68 with a non-null *field (the store and the tail call with a1 = 0); the null *field of the others is taken (v0 = 0).
GT_FUNCTION(0x08BD2C94u, func_08BD2C94, Void, (Game &game, u32 field, u32 delta)) {
    const u32 old = word(game, field);
    const u32 sum = old + delta;
    // func_08BD2C68 sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    put(game, field, sum);
    func_0890815C(game, sum);
}

GT_FUNCTION(0x08BD2CDCu, func_08BD2CDC, Void, (Game &game, u32 field, u32 delta)) {
    const u32 old = word(game, field);
    const u32 sum = old + delta;
    // func_08BD2C68 sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    put(game, field, sum);
    func_08909CB4(game, sum);
}

GT_FUNCTION(0x08BD2D00u, func_08BD2D00, Void, (Game &game, u32 field, u32 delta)) {
    const u32 old = word(game, field);
    const u32 sum = old + delta;
    // func_08BD2C68 sets v0 = delta + old before testing old; the others keep v0 = old.
    if (old == 0u) return;
    put(game, field, sum);
    func_08903958(game, sum);
}

GT_FUNCTION(0x08BD2D60u, func_08BD2D60, Void, (Game &)) {
}

GT_FUNCTION(0x08BD2D68u, func_08BD2D68, Word, (Game &, u32 a0, u32 a1)) {
    return a0 != 0u ? a0 : a1;
}

// func_08BD2D74(flag, a, b) -> a when the low byte of flag is set, else b (or a when b is 0).
GT_FUNCTION(0x08BD2D74u, func_08BD2D74, Word, (Game &, u32 a0, u32 a1, u32 fallback)) {
    if (fallback == 0u) fallback = a1;
    return (a0 & 0xFFu) != 0u ? a1 : fallback;
}

GT_FUNCTION(0x08BD2D88u, func_08BD2D88, Word, (Game &game, u32 self)) {
    const u32 target = word(game, self + 0x8u);
    put(game, self + 0x10u, 0x08BD3824u);
    put(game, self + 0x14u, self);
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BD3718u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BD3718u;
}

GT_FUNCTION(0x08BD2DB8u, func_08BD2DB8, Word, (Game &)) {
    return 0x08BD3DE4u;
}

// func_08BD2DC4(a, n): n when it is not negative, else func_08AF2954(a, n) (tail call, v0 holds n meanwhile).
// Branches the routes do not take (checked against the asm by hand): a non-negative n (returned as it is).
GT_FUNCTION(0x08BD2DC4u, func_08BD2DC4, Word, (Game &game, u32 a0, u32 a1)) {
    if (static_cast<s32>(a1) >= 0) return a1;
    return func_08AF2954(game, a0);
}

GT_FUNCTION(0x08BD2DF4u, func_08BD2DF4, Void, (Game &game, u32, u32 out)) {
    put(game, out + 0x0u, 0u);
    put(game, out + 0x8u, 0u);
    put(game, out + 0x4u, 0u);
}

GT_FUNCTION(0x08BD2E04u, func_08BD2E04, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    {
        u32 key = word(game, a1);
        const u32 self = a0;
        const bool enabled = (a2 & 0xFFu) != 0u;
        const u32 result = func_08AF2724(game, key); returned = result;
        if (enabled) {
            func_08B5A5E0(game, 7u, self, result, 1u, 0u);
            return self;
        }
    }
    return returned;
}

GT_FUNCTION(0x08BD2E5Cu, func_08BD2E5C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    {
        u32 key = a1;
        const u32 self = a0;
        const bool enabled = (a2 & 0xFFu) != 0u;
        const u32 result = func_08AF2724(game, key); returned = result;
        if (enabled) {
            func_08B5A5E0(game, 7u, self, result, 1u, 0u);
            return self;
        }
    }
    return returned;
}

GT_FUNCTION(0x08BD2F04u, func_08BD2F04, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC5500u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BD2F14u, func_08BD2F14, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC5500u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BD2F48u, func_08BD2F48, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC54C8u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BD2F58u, func_08BD2F58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC54C8u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

// func_08BD2F8C(out, first, last, state) -> out: func_08AF9E88(*state[0], halfword p, state[0], state[1]) for each halfword p of [first, last)
// (state re-read for each); then out = {state[0], state[1]}.
GT_FUNCTION(0x08BD2F8Cu, func_08BD2F8C, Void, (Game &game, u32 out, u32 p, u32 last, u32 state)) {
    {
        Frame frame(game, 0x20u);
        while (p != last) {
            const u32 first_word = word(game, state);
            const u32 element = u16_at(game, p);
            const u32 second_word = word(game, state + 4u);
            const u32 target = word(game, first_word);
            p += 2u;
            func_08AF9E88(game, target, element, first_word, second_word);
        }
    }
    put(game, out + 4u, word(game, state + 4u));
    put(game, out, word(game, state));
}

// 0x08BD3088(out, begin, end, record): out = {+0: record->+0, +4: record->+4, +8: record->+8}, one func_08AFA208 call
// per halfword in [begin, end) with (word(record->+4), record->+0, record->+8, halfword, record->+4); v0 = out.
GT_FUNCTION(0x08BD3088u, func_08BD3088, Void, (Game &game, u32 out, u32 begin, u32 end, u32 record)) {
    Frame frame(game, 0x20u);
    const u32 inner = word(game, record + 4u);
    const u32 scale = u8_at(game, record + 8u);
    const u32 base = word(game, record);
    if (begin != end) {
        for (u32 at = begin; at != end; at += 2u) func_08AFA208(game, word(game, inner), base, scale, u16_at(game, at), inner);
    }
    put8(game, out + 8u, scale);
    put(game, out, base);
    put(game, out + 4u, inner);
}

// Passes the two words of the pair at a0 on to 08BD311C.
GT_FUNCTION(0x08BD3190u, func_08BD3190, Void, (Game &game, u32 pair_value, u32 a1)) {
    const u32 third = word(game, pair_value + 0x8u);
    const u32 first = word(game, pair_value + 0x4u);
    func_08BD311C(game, first, a1, third);
}

GT_FUNCTION(0x08BD319Cu, func_08BD319C, Void, (Game &, u32 cursor, u32 last)) {
    while (cursor != last) cursor += 0x8u;
}

GT_FUNCTION(0x08BD31ACu, func_08BD31AC, Void, (Game &game, u32 a0, u32 source)) {
    u32 answer = 0u;
    answer = source == 0u ? 0u : word(game, source + 0x68u);
    put(game, a0 + 4u, answer);
}

GT_FUNCTION(0x08BD31C0u, func_08BD31C0, Void, (Game &game, u32 a0, u32 source)) {
    u32 answer = 0u;
    answer = source == 0u ? 0u : word(game, source + 0x68u);
    put(game, a0 + 4u, answer);
}

// func_08BD31D4 / func_08BD3400(a0, object): runs func_08BD31C0 / func_08BD31AC(a0, object), then sets bit 1 of the word at +0x28 of the
// record object[0x68 / 4] when object is not null. v0 = the new word, else the callee's v0.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null object (returns with the callee's v0).
GT_FUNCTION(0x08BD31D4u, func_08BD31D4, Void, (Game &game, u32 a0, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08BD31C0(game, a0, object);
    }
    if (object == 0u) return;
    const u32 record = word(game, object + 0x68u);
    const u32 flags = word(game, record + 0x28u) | 2u;
    put(game, record + 0x28u, flags);
}

// func_08BD3210(this, destination, from): erase the elements [from, this[1]) of a vector of 8-byte elements by moving them down to `destination`
// (the elements at `from` and above go to `destination` and up, two words each, in order), then func_08BD319C(end, this[1], &frame) and this[1] -= (from -
// destination) & ~7. v0 = destination.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a positive count (the `blez` falls into the copy loop, whose rounds load both words
// before storing them and advance both pointers by 8); the compared cases all have an empty tail, so the call gets the destination as its first argument.
GT_FUNCTION(0x08BD3210u, func_08BD3210, Word, (Game &game, u32 self, u32 destination, u32 from)) {
    Frame frame(game, 0x20u);
    const s32 count = static_cast<s32>(word(game, self + 4u) - from) >> 3;
    u32 source = from, target = destination;
    if (count > 0) {
        for (s32 i = 0; i < count; ++i) {
            const u32 low = word(game, source), high = word(game, source + 4u);
            put(game, target, low);
            put(game, target + 4u, high);
            source += 8u;
            target += 8u;
        }
    }
    func_08BD319C(game, target, word(game, self + 4u));
    const u32 end = word(game, self + 4u) - ((from - destination) & ~7u);
    put(game, self + 4u, end);
    return destination;
}

GT_FUNCTION(0x08BD3400u, func_08BD3400, Void, (Game &game, u32 a0, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08BD31AC(game, a0, object);
    }
    if (object == 0u) return;
    const u32 record = word(game, object + 0x68u);
    const u32 flags = word(game, record + 0x28u) | 2u;
    put(game, record + 0x28u, flags);
}

GT_FUNCTION(0x08BD343Cu, func_08BD343C, Void, (Game &game, u32, u32 out)) {
    put(game, out + 0x0u, 0u);
    put(game, out + 0x8u, 0u);
    put(game, out + 0x4u, 0u);
}

// When the entry is active, records its index in the context and forwards to one of two handlers by sign.
GT_FUNCTION(0x08BD3554u, func_08BD3554, Void, (Game &game, u32 self, u32, u32 context)) {
    const u32 active = u16_at(game, self + 0x16u) & 1u;
    if (active == 0u) return;
    put(game, context + 0x7334u, static_cast<u32>(s8_at(game, self + 0x15u)));
    const u32 flags = word(game, self + 0x14u);
    const u32 value = word(game, self + 0xCu);
    const u32 data = word(game, self + 0x4u);
    const u32 bit = (flags >> 17) & 1u;
    if (static_cast<s32>(value) < 0) {
        func_08AFA364(game, word(game, data), context, bit, data);
    } else {
        func_08AFA208(game, word(game, data), context, bit, value, data);
    }
}

GT_FUNCTION(0x08BD35B4u, func_08BD35B4, Word, (Game &game, u32 self, u32 a1)) {
    const u32 enable = a1 & 0xFFu;
    const u32 target = word(game, self + 8u);
    if (enable != 0u) {
        put(game, target + 0x6Cu, 0x08BD3924u);
        put(game, target + 0x74u, 0x08BD3718u);
        put(game, target + 0x70u, self);
        put(game, target + 0x78u, self);
        return target;
    }
    put(game, target + 0x78u, self);
    put(game, target + 0x74u, 0x08BD3718u);
    put(game, target + 0x6Cu, 0u);
    put(game, target + 0x70u, 0u);
    return 0x08BD3718u;
}

// func_08B8EB80 with other constants:
GT_FUNCTION(0x08BD3608u, func_08BD3608, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 12u);
    if (child == 0u) return child;
    const u32 table = word(game, child);
    const u32 method = word(game, table + 4u);
    low_word_before(game, table);
    return call_address(game, method, {child}).v0;
}

GT_FUNCTION(0x08BD362Cu, func_08BD362C, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) return object;
    low_word_before(game, word(game, object)); answer = word(game, object);
    kept_r25 = word(game, answer + 0x4u);
    low_word_before(game, answer);
    return call_address(game, kept_r25, {object}).v0;
}

GT_FUNCTION(0x08BD3C3Cu, func_08BD3C3C, Void, (Game &game, u32 dest, u32 source)) {
    const u32 block = word(game, source + 0x24u);
    put(game, dest + 4u, block);
    if (block != 0u) {
        const u32 count = word(game, block + 4u);
        if (count != 0u) put(game, block + 4u, count + 1u);
    }
    const u32 value = word(game, source + 0x20u);
    put(game, dest, value);
}

GT_FUNCTION(0x08BD3EDCu, func_08BD3EDC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BD3EECu, func_08BD3EEC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x08BD3EFCu, func_08BD3EFC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08BD3F90u, func_08BD3F90, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC1730u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

} // namespace gt::game
