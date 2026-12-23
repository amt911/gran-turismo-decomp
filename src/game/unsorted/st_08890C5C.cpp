// Structured rewrites of functions from 08890C5C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08890C5C {

using namespace gt::game::structured;

namespace {

// Reverses the four bytes of a word (the Allegrex `wsbw` instruction; records in this engine are big-endian).
static u32 byte_swapped_521(u32 value) {
    return __builtin_bswap32(value);
}

} // namespace

// Resolves the entry of `self` (a0) through 0x08890AC0 and its record through 0x0888F548; when the record's flags (+4,
// big-endian) are zero, adds the word at self+0 to the big-endian word at first+8; answers that value big-endian.
void func_08890C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{31u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 first = call(rt, ctx, 0x08890AC0u, {self, argument(ctx, 1)});
    const u32 answer = call(rt, ctx, 0x0888F548u, {self});
    u32 value = word(rt, first + 8u);
    if (byte_swapped_521(word(rt, answer + 4u)) == 0u) {
        value = byte_swapped_521(byte_swapped_521(value) + word(rt, self));
    }
    put(rt, frame.at(0u), value);
    give(ctx, byte_swapped_521(word(rt, frame.at(0u))));
}

// Stores five words into the object (a0): a1..a3 at +0x8C..+0x94, t0 at +0x98, t1 at +0x9C.
void func_08891080(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x8Cu, argument(ctx, 1));
    put(rt, object + 0x90u, argument(ctx, 2));
    put(rt, object + 0x94u, argument(ctx, 3));
    put(rt, object + 0x98u, argument(ctx, 4));
    put(rt, object + 0x9Cu, argument(ctx, 5));
}

// Resets the object (a0) through 0x088DAD00(object->0x8C, 0), then tail-calls the virtual slot +0x20 of object->0x94.
void func_088910E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
        call(rt, ctx, 0x088DAD00u, {word(rt, object + 0x8Cu), 0u});
    }
    const u32 target = word(rt, object + 0x94u);
    const u32 vtable = word(rt, target);
    give(ctx, vtable);
    tail_call(ctx, word(rt, vtable + 0x20u), {target});
}

// Stores five words into the object (a0): a1..a3 at +4..+0xC, t0 at +0x10, t1 at +0x14.
void func_08891278(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 4u, argument(ctx, 1));
    put(rt, object + 8u, argument(ctx, 2));
    put(rt, object + 0xCu, argument(ctx, 3));
    put(rt, object + 0x10u, argument(ctx, 4));
    put(rt, object + 0x14u, argument(ctx, 5));
}

// Stores five words (a1..a3, t0, t1) into the object at self+0 via 0x08891080, then into self+0x14 via 0x08891278.
void func_088914B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 value3 = argument(ctx, 3);
    const u32 value4 = argument(ctx, 4);
    const u32 value5 = argument(ctx, 5);
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame,
                          {{31u, 0x18u}, {21u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
        call(rt, ctx, 0x08891080u, {word(rt, self), value1, value2, value3, value4, value5});
    }
    tail_call(ctx, 0x08891278u, {word(rt, self) + 0x14u, value1, value2, value3, value4, value5});
}

// Loads the entry `key` of `count` bytes into the buffer at self+0x34: when the capacity (+0x40) is at least `count`,
// 0x08891124(key, count) accepts it, the bytes are copied, the stream at self+0x4C is reset and 0x0889095C opens the
// record, whose flags (+0x7C, big-endian) go to self+0x58 with the byte at self+0x6A set. Returns 1 on success, 0 else.
void func_08891854(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    u32 ok = 0u;
    if (word(rt, self + 0x40u) >= count && call(rt, ctx, 0x08891124u, {key, count}) != 0u) {
        call(rt, ctx, 0x08B79A88u, {word(rt, self + 0x34u), key, count});
        call(rt, ctx, 0x08890068u, {word(rt, self + 0x4Cu)});
        const u32 stream = call(rt, ctx, 0x0889095Cu, {word(rt, self + 0x4Cu), 0u});
        const u32 record = byte_swapped_521(word(rt, stream + 0xCu));
        const u32 flags = word(rt, record + 0x7Cu);
        put8(rt, self + 0x6Au, 1u);
        put(rt, self + 0x58u, flags);
        ok = 1u;
    }
    give(ctx, ok);
}

// Builds two values from self+0xC with self+0x18 and self+0x1C into self+0x24 / +0x28, submits the indexed entry
// (self+0x44 + 4*self+0x70) with the object's words +4..+0x18 to 0x0888FBD8, feeds both 0x08890C5C and 0x08890B20
// results of that entry to 0x0889605C, runs 0x088963C4 on self+0x24, writes 0x481907FF into the indexed self+0x50
// and sets the byte at self+0x6B. Leaves the command in v0 and the indexed slot in v1.
void func_08891984(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0xCu}, {18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}});
    const u32 first = call(rt, ctx, 0x088984D4u, {word(rt, self + 0xCu), word(rt, self + 0x18u)});
    put(rt, self + 0x24u, first);
    const u32 second = call(rt, ctx, 0x088984D4u, {word(rt, self + 0xCu), word(rt, self + 0x1Cu)});
    const u32 entry = word(rt, self + word(rt, self + 0x70u) * 4u + 0x44u);
    const u32 arg_c = word(rt, self + 0xCu);
    const u32 arg_10 = word(rt, self + 0x10u);
    const u32 arg_14 = word(rt, self + 0x14u);
    const u32 arg_18 = word(rt, self + 0x18u);
    const u32 arg_8 = word(rt, self + 8u);
    const u32 arg_4 = word(rt, self + 4u);
    put(rt, self + 0x28u, second);
    call(rt, ctx, 0x0888FBD8u, {entry, arg_4, arg_8, arg_c, arg_10, arg_14, 1u, arg_18});
    const u32 key = word(rt, self + 0x24u);
    const u32 entry2 = word(rt, self + word(rt, self + 0x70u) * 4u + 0x44u);
    const u32 first_value = call(rt, ctx, 0x08890C5Cu, {entry2, 0u});
    const u32 entry3 = word(rt, self + word(rt, self + 0x70u) * 4u + 0x44u);
    const u32 second_value = call(rt, ctx, 0x08890B20u, {entry3, 0u});
    call(rt, ctx, 0x0889605Cu, {key, first_value, second_value});
    call(rt, ctx, 0x088963C4u, {word(rt, self + 0x24u)});
    const u32 slot = self + word(rt, self + 0x70u) * 4u;
    put(rt, slot + 0x50u, 0x481907FFu);
    put8(rt, self + 0x6Bu, 1u);
    give(ctx, 0x481907FFu);
}

// Tail-calls 0x088921E0 with the pointed-to object (a0 = *a0) and a null seventh argument (t2).
void func_0889245C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088921E0u,
              {word(rt, argument(ctx, 0)), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4),
               argument(ctx, 5), 0u});
}

// Tail-calls 0x088921E0 with the pointed-to object (a0 = *a0) and t2 = 1, the other arguments unchanged.
void func_08892468(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x088921E0u,
              {word(rt, argument(ctx, 0)), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4),
               argument(ctx, 5), 1u});
}

// Clears 0x26D0 bytes of the object (a0) with memset (0x08B36018) and sets the two sentinels at +0x22A8 / +0x22AC to -1;
// returns the memset result.
void func_08892B68(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{31u, 0x4u}, {16u, 0x0u}});
    const u32 result = call(rt, ctx, 0x08B36018u, {self, 0u, 0x26D0u});
    put(rt, self + 0x22A8u, 0xFFFFFFFFu);
    put(rt, self + 0x22ACu, 0xFFFFFFFFu);
    give(ctx, result);
}

// Initializes the rows/columns (a1/a2) of the table object (a0): fills the per-index cells (+0x988 / +0xA08, 0x20 bytes
// each) with 0x481907FF through 0x08ABE178 and copies the indexed rows (+0x18 / +0x28 words, relative to the first)
// into the cells and the +0x788 / +0x808 / +0x888 / +0x908 and +0xA88 / +0x1288 / +0x1A88 blocks through 0x08ABE090.
// Returns `rows`.
void func_08892C28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 rows = static_cast<s32>(argument(ctx, 1));
    const u32 columns = argument(ctx, 2);
    constexpr u32 kFill = 0x481907FFu;
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame,
                      {{31u, 0x44u}, {30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu},
                       {18u, 0x28u}, {17u, 0x24u}, {16u, 0x20u}});
    put(rt, frame.at(4u), static_cast<u32>(rows));
    put(rt, frame.at(8u), columns);

    if (s16_at(rt, self + 4u) > 0) {
        s32 index = 0;
        u32 low = self + 0x988u;
        u32 high = self + 0xA08u;
        do {
            call(rt, ctx, 0x08ABE178u, {kFill, low, 0x20u});
            call(rt, ctx, 0x08ABE178u, {kFill, high, 0x20u});
            ++index;
            low += 0x20u;
            high += 0x20u;
        } while (index < s16_at(rt, self + 4u));
    }
    if (s16_at(rt, self + 6u) > 0) {
        const u32 first_slot = static_cast<u32>(s16_at(rt, self + 0x560u));
        call(rt, ctx, 0x08ABE178u, {kFill, first_slot * 0x20u + self + 0xA08u, 0x20u});
        const u32 base = word(rt, self + first_slot * 4u + 0x28u);
        if (s16_at(rt, self + 6u) >= 2) {
            s32 index = 1;
            u32 cursor = self;
            do {
                const u32 slot = static_cast<u32>(s16_at(rt, cursor + 0x562u));
                u32 value = word(rt, self + slot * 4u + 0x28u);
                if (value != kFill) value -= base;
                call(rt, ctx, 0x08ABE178u, {value, slot * 0x20u + self + 0xA08u, 0x20u});
                ++index;
                cursor += 2u;
            } while (index < s16_at(rt, self + 6u));
        }
    }
    if (s16_at(rt, self + 4u) > 0) {
        const u32 first_slot = static_cast<u32>(s16_at(rt, self + 0x558u));
        call(rt, ctx, 0x08ABE178u, {kFill, first_slot * 0x20u + self + 0x988u, 0x20u});
        const u32 base = word(rt, self + first_slot * 4u + 0x18u);
        if (s16_at(rt, self + 4u) >= 2) {
            s32 index = 1;
            u32 cursor = self;
            do {
                const u32 slot = static_cast<u32>(s16_at(rt, cursor + 0x55Au));
                u32 value = word(rt, self + slot * 4u + 0x18u);
                if (value != kFill) value -= base;
                call(rt, ctx, 0x08ABE178u, {value, slot * 0x20u + self + 0x988u, 0x20u});
                ++index;
                cursor += 2u;
            } while (index < s16_at(rt, self + 4u));
        }
    }
    if (rows > 0) {
        s32 row = 0;
        do {
            const u32 u = static_cast<u32>(row);
            const u32 row_word = self + 4u * u;
            const u32 block = self + 0x200u * u;
            const u32 cell = u * 0x20u;
            const u32 head = word(rt, row_word + 0x18u);
            if (head == kFill) {
                put8(rt, self + 0x20u * u + 0x788u, 0u);
            } else {
                call(rt, ctx, 0x08ABE090u, {head, cell + self + 0x788u, 0x20u});
            }
            call(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x28u), cell + self + 0x808u, 0x20u});
            call(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x38u), cell + self + 0x888u, 0x20u});
            call(rt, ctx, 0x08ABE090u, {word(rt, row_word + 0x48u), cell + self + 0x908u, 0x20u});
            if (static_cast<s32>(columns) > 0) {
                u32 source = self + 0x50u + 0x40u * u + 8u;
                u32 first = block + 0x1288u;
                u32 second = block + 0x1A88u;
                u32 third = block + 0xA88u;
                u32 column = 0u;
                do {
                    call(rt, ctx, 0x08ABE090u, {word(rt, source), first, 0x20u});
                    call(rt, ctx, 0x08ABE090u, {word(rt, source + 0x200u), second, 0x20u});
                    call(rt, ctx, 0x08ABE090u, {word(rt, source + 0x100u), third, 0x20u});
                    ++column;
                    first += 0x20u;
                    second += 0x20u;
                    third += 0x20u;
                    source += 4u;
                } while (column != columns);
            }
            ++row;
        } while (row != rows);
    }
    give(ctx, static_cast<u32>(rows));
}

// Advances the timer object (a0) to the 64-bit tick count a2:a3: converts the ticks to a float in seconds (0x08B6EE4C
// decides whether the count fits; 0x08B6EF68 converts, halving with a sticky low bit and doubling when it does not) and
// scales it by 0.001. With the previous time (+0x8454) zero the start (+0x8458) takes the new time, else the elapsed
// time (+0x8450) is new - start; the new time is stored at +0x8454. With a callback (+0x30) and an active byte (+0x8448),
// when the whole-second count left (+0x844C minus the tick step) differs from the count remaining (+0x845C - time minus
// the step) and is 1..3 the callback gets 8 and the count in the frame; likewise the remaining count without the step
// gives 7. When the remaining time (+0x845C - time) is not above zero the time left (+0x844C) is cleared and the active
// byte zeroed. Returns 0x10000 without a callback, 0 when not active, object+0x10000 otherwise.
void func_088932A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 tick_lo = argument(ctx, 2);
    const u32 tick_hi = argument(ctx, 3);
    GuestFrame frame(ctx, 0x150u);
    const Saved saved(rt, ctx, frame,
                      {{17u, 0x134u}, {16u, 0x130u}, {18u, 0x138u}, {31u, 0x13Cu}, {52u, 0x140u}});
    float ticks;
    if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {tick_lo, tick_hi, 0u, 0u})) > 0) {
        ticks = call_float(rt, ctx, 0x08B6EF68u, {tick_lo, tick_hi});
    } else {
        const float half = call_float(rt, ctx, 0x08B6EF68u, {(tick_lo & 1u) | ((tick_hi << 31) | (tick_lo >> 1)), tick_hi >> 1});
        ticks = half + half;
    }
    const u32 at_time = object + 0x8454u;
    const u32 at_start = object + 0x8458u;
    const u32 at_elapsed = object + 0x8450u;
    const u32 at_active = object + 0x8448u;
    const u32 at_end = object + 0x845Cu;
    const u32 at_left = object + 0x844Cu;
    const u32 at_count = object + 0x8460u;
    const float now = psp_mul(ticks, float_of(0x3A83126Fu));
    if (float_at(rt, at_time) == 0.0f) put_float(rt, at_start, now);
    else put_float(rt, at_elapsed, now - float_at(rt, at_start));
    const u32 callback = word(rt, object + 0x30u);
    put_float(rt, at_time, now);
    give(ctx, 0x10000u);
    if (callback == 0u) return;
    give(ctx, u8_at(rt, at_active));
    if (u8_at(rt, at_active) == 0u) return;
    const u32 count = word(rt, at_count);
    if (count != 0u) {
        const float step = psp_mul(static_cast<float>(static_cast<s32>(count)), float_of(0x3A83126Fu));
        const u32 left = static_cast<u32>(gt::trunc_word(float_at(rt, at_left) - step));
        const u32 remaining = static_cast<u32>(gt::trunc_word((float_at(rt, at_end) - now) - step));
        if (left != remaining && static_cast<s32>(left) < 4 && static_cast<s32>(left) > 0) {
            put(rt, frame.at(0u), 8u);
            put_float(rt, frame.at(8u), static_cast<float>(static_cast<s32>(left)));
            call(rt, ctx, callback, {word(rt, object + 0x34u), frame.at(0u)});
        }
    }
    const float remaining_time = float_at(rt, at_end) - now;
    const u32 whole_left = static_cast<u32>(gt::trunc_word(float_at(rt, at_left)));
    const u32 whole_remaining = static_cast<u32>(gt::trunc_word(remaining_time));
    if (whole_left != whole_remaining && static_cast<s32>(whole_left) < 4 && static_cast<s32>(whole_left) > 0) {
        put(rt, frame.at(0x98u), 7u);
        put_float(rt, frame.at(0xA0u), static_cast<float>(static_cast<s32>(whole_left)));
        call(rt, ctx, word(rt, object + 0x30u), {word(rt, object + 0x34u), frame.at(0x98u)});
    }
    const float zero = 0.0f;
    if (!(remaining_time <= zero)) {
        put_float(rt, at_left, remaining_time);
        give(ctx, object + 0x10000u);
    } else {
        put_float(rt, at_left, zero);
        put8(rt, at_active, 0u);
        give(ctx, object + 0x10000u);
    }
}

} // namespace st_08890C5C
} // namespace gt::game

GT_DECOMP(0x08890C5Cu, gt::game::st_08890C5C::func_08890C5C, gt::ReturnKind::Word);
GT_DECOMP(0x08891080u, gt::game::st_08890C5C::func_08891080, gt::ReturnKind::Word);
GT_DECOMP(0x088910E4u, gt::game::st_08890C5C::func_088910E4, gt::ReturnKind::Word);
GT_DECOMP(0x08891278u, gt::game::st_08890C5C::func_08891278, gt::ReturnKind::Word);
GT_DECOMP(0x088914B4u, gt::game::st_08890C5C::func_088914B4, gt::ReturnKind::Void);
GT_DECOMP(0x08891854u, gt::game::st_08890C5C::func_08891854, gt::ReturnKind::Word);
GT_DECOMP(0x08891984u, gt::game::st_08890C5C::func_08891984, gt::ReturnKind::Word);
GT_DECOMP(0x0889245Cu, gt::game::st_08890C5C::func_0889245C, gt::ReturnKind::Word);
GT_DECOMP(0x08892468u, gt::game::st_08890C5C::func_08892468, gt::ReturnKind::Word);
GT_DECOMP(0x08892B68u, gt::game::st_08890C5C::func_08892B68, gt::ReturnKind::Word);
GT_DECOMP(0x08892C28u, gt::game::st_08890C5C::func_08892C28, gt::ReturnKind::Word);
GT_DECOMP(0x088932A0u, gt::game::st_08890C5C::func_088932A0, gt::ReturnKind::Word);
