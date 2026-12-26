// Functions from 08960000 on, in address order.
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_08960A48(filter *f, kind, percent): sets a one-pole sound filter (kind +0x0) from a 0..100 amount —
// kind 1: amount a = max(p / 100, 0.001) (+0xC), b = (1 - a) / -2a (+0x4), c = b x b x -a (+0x8);
// kind 2: g = 1 + (100 - p) / 100 (+0xC), b = (g^2 - 1)^2 / -4g^2 (+0x4), c = -g x func_08B49D7C(-b) (+0x8);
// kind 3: a = p / 100 (+0xC), b = 0, c = 1 - a; other kinds clear the three.
GT_FUNCTION(0x08960A48u, func_08960A48, Void, (Game &game, u32 filter, u32 kind, u32 a2)) {
    const auto percent = static_cast<s32>(a2);
    const float hundredth = std::bit_cast<float>(0x3C23D70Au);
    const auto amount = [&] { return percent <= 0 ? 0.0f : (percent < 101 ? static_cast<float>(percent) : 100.0f); };
    put(game, filter, kind);
    if (kind == 2u) {
        const s32 inverse = percent < 0 ? 100 : (percent < 101 ? 100 - percent : 0);
        const float gain = hot::psp_mul(static_cast<float>(inverse), hundredth) + 1.0f;
        const float squared = hot::psp_mul(gain, gain);
        put_float(game, filter + 12u, gain);
        const float b = hot::psp_mul(squared - 1.0f, squared - 1.0f) / hot::psp_mul(squared, -4.0f);
        put_float(game, filter + 4u, b);
        Frame frame(game, 0x20u);
        const float root = func_08B49D7C(game, -b);
        put_float(game, filter + 8u, hot::psp_mul(-gain, root));
        return;
    }
    if (kind == 3u) {
        const float a = hot::psp_mul(amount(), hundredth);
        put(game, filter + 4u, 0u);
        put_float(game, filter + 12u, a);
        put_float(game, filter + 8u, 1.0f - a);
        return;
    }
    if (kind != 1u) {
        put(game, filter + 12u, 0u);
        put(game, filter + 4u, 0u);
        put(game, filter + 8u, 0u);
        return;
    }
    const float floor = std::bit_cast<float>(0x3A83126Fu);
    const float scaled = hot::psp_mul(amount(), hundredth);
    put_float(game, filter + 12u, scaled < floor ? floor : scaled);
    const float a = float_at(game, filter + 12u);
    const float b = (1.0f - a) / hot::psp_mul(a, -2.0f);
    put_float(game, filter + 4u, b);
    put_float(game, filter + 8u, hot::psp_mul(b, hot::psp_mul(b, -a)));
}

// func_08960D4C(self): for i = 0..3, A = func_08955300(self, i): s = |A[0x30] * 0.1f|, k = (2.0f < s) ? 1.0f : s - 1.0f, g = func_08B1ECFC(f12 = 1.0f) (a float function whose v0 is the one this function returns), then with x = A[0xF8], y = A[0xFC]:
// t = ((((k + 1.0f) * g * 2 - 1.0f) - x) * 500.0f + y * -10.0f) * 0.016668f (0x3C88AB7C); y' = y + t; x' = x + y' * 0.016668f. x' above 1.0f is 1.0f and y' becomes 0.0f; x' below -1.0f is -1.0f and y' becomes 0.0f; A[0xF8] = x', A[0xFC] = y'.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08960D4Cu, func_08960D4C, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x50u);
    for (u32 i = 0u; i != 4u; ++i) {
        const u32 a = func_08955300(game, self, i);
        float f0 = hot::psp_mul(float_at(game, a + 0x30u), std::bit_cast<float>(0x3DCCCCCDu));
        const float x = float_at(game, a + 0xF8u);
        const float y = float_at(game, a + 0xFCu);
        float k = 1.0f;
        if (f0 < 0.0f) f0 = -f0;
        if (!(2.0f < f0)) k = f0 - 1.0f;
        const float g = func_08B1ECFC(game, 1.0f);
        float f2 = k + 1.0f;
        const float f1 = hot::psp_mul(y, std::bit_cast<float>(0xC1200000u));
        f2 = hot::psp_mul(f2, g);
        f2 = f2 + f2;
        f2 = f2 - 1.0f;
        f2 = f2 - x;
        f2 = hot::psp_mul(f2, std::bit_cast<float>(0x43FA0000u));
        f2 = f2 + f1;
        f2 = hot::psp_mul(f2, std::bit_cast<float>(0x3C88AB7Cu));
        float new_y = y + f2;
        float new_x = x + hot::psp_mul(new_y, std::bit_cast<float>(0x3C88AB7Cu));
        if (1.0f < new_x) {
            new_x = 1.0f;
            new_y = 0.0f;
        } else if (new_x < -1.0f) {
            new_x = -1.0f;
            new_y = 0.0f;
        }
        put_float(game, a + 0xFCu, new_y);
        put_float(game, a + 0xF8u, new_x);
    }
}

// func_08960EF0(this): for the four entries (func_08955300) +0x4C = the length of (+0x2C, +0x30)
// (func_08B49D7C of the squared sum) times 0.02, capped at 1.
GT_FUNCTION(0x08960EF0u, func_08960EF0, Void, (Game &game, u32 self)) {
    const float scale = std::bit_cast<float>(0x3CA3D709u);
    Frame frame(game, 0x30u);
    for (u32 i = 0; i < 4u; ++i) {
        const u32 entry = func_08955300(game, self, i);
        const float y = float_at(game, entry + 0x30u), x = float_at(game, entry + 0x2Cu);
        const float length = func_08B49D7C(game, hot::psp_mul(y, y) + hot::psp_mul(x, x));
        float value = hot::psp_mul(length, scale);
        if (1.0f < value) value = 1.0f;
        put(game, entry + 0x4Cu, std::bit_cast<u32>(value));
    }
}

// func_08960FA4(this, side) -> this->float18 / 2, negated for sides 0 and 1.
GT_FUNCTION(0x08960FA4u, func_08960FA4, Float, (Game &game, u32 a0, u32 a1)) {
    float half = float_at(game, a0 + 0x18u) * 0.5f;
    if (static_cast<s32>(a1) < 2) half = -half;
    return half;
}

GT_FUNCTION(0x08960FC8u, func_08960FC8, Word, (Game &)) {
    return 0x08CDE714u;
}

// func_08960FD4(this, pair, value in $f13) -> this->rows[pair / 2].float_36C - value (rows of 0x74 bytes).
GT_FUNCTION(0x08960FD4u, func_08960FD4, Float, (Game &game, u32 a0, u32 a1, float, float f1)) {
    const u32 row = static_cast<u32>(static_cast<s32>(a1) >> 1) * 0x74u + a0;
    return float_at(game, row + 0x36Cu) - f1;
}

// Initialises the two-word head and clears the other two.
GT_FUNCTION(0x08960FFCu, func_08960FFC, Void, (Game &game, u32 object, u32 a1, u32 a2)) {
    put(game, object, a1);
    put(game, object + 0x4u, a2);
    put(game, object + 0xCu, 0u);
    put(game, object + 0x8u, 0u);
}

// Stores a1 and a2 at +0 and +4, clears +8 and +0xC.
GT_FUNCTION(0x08961010u, func_08961010, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put(game, self + 0x0u, a1);
    put(game, self + 0x4u, a2);
    put(game, self + 0xCu, 0u);
    put(game, self + 0x8u, 0u);
}

// Pops the last word of the stack, zero when empty.
GT_FUNCTION(0x089612E4u, func_089612E4, Word, (Game &game, u32 self)) {
    const u32 count = word(game, self + 0xCu);
    u32 value = 0u;
    if (count != 0u) {
        const u32 items = word(game, self);
        put(game, self + 0xCu, count - 1u);
        value = word(game, items + ((count - 1u) << 2));
    }
    return value;
}

// func_089613A8(list, key, flag): in the circular list at list (next at +0, entries {key +8, flag byte +0xC}), the entry
// with key gets its flag OR-ed with flag (stored as 0/1); when there is none a 0x10-byte node from func_08B35DA0 gets
// {key, flag & 0xFF} and func_08B5C078(node, list) links it.
GT_FUNCTION(0x089613A8u, func_089613A8, Void, (Game &game, u32 list, u32 key, u32 a2)) {
    const u32 flag = a2 & 0xFFu;
    for (u32 node = word(game, list); node != list; node = word(game, node)) {
        if (word(game, node + 8u) != key) continue;
        const u32 entry = node + 8u;
        const u32 merged = (u8_at(game, entry + 4u) | flag) != 0u ? 1u : 0u;
        put8(game, entry + 4u, merged);
        return;
    }
    Frame frame(game, 0x10u);
    const u32 node = static_cast<u32>(gt_libc_malloc(game, 0x10u));
    if (node + 8u != 0u) {
        put8(game, node + 0xCu, flag);
        put(game, node + 8u, key);
    }
    frame.close();
    func_08B5C078(game, node, list);
}

GT_FUNCTION(0x08961468u, func_08961468, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x14u, static_cast<u8>(1u));
    return 1u;
}

GT_FUNCTION(0x08961474u, func_08961474, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 20u);
}

GT_FUNCTION(0x0896147Cu, func_0896147C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08961468(game, self);
    put8(game, self + 0x48u, 1u);
    return 1u;
}

// Reference-counted pointer assignment: the value at src is copied to self+0xC, and self+0x10 takes the pointer at
// src+4 (count incremented first). The old pointer is released (its slot 8 on the last count, then slot 0xC), and
// the object at self is finished through its slot 0xC; then tail call into 0x08B3457C.
GT_FUNCTION(0x0896167Cu, func_0896167C, Word, (Game &game, u32 self, u32 src)) {
    Frame frame(game, 0x20u);
    const u32 s4 = self + 0x18u;

    gt_libc_page_heap_heap_lock(game, s4);
    const u32 value = word(game, src);
    const u32 old = word(game, self + 0x10u);
    put(game, self + 0xCu, value);
    const u32 s2 = word(game, src + 4u);
    if (s2 != old) {
        if (s2 != 0u) {
            put(game, s2 + 4u, word(game, s2 + 4u) + 1u);
        }
        const u32 cur = word(game, self + 0x10u);
        if (cur != 0u) {
            const u32 prev = word(game, cur + 4u);
            put(game, cur + 4u, prev - 1u);
            if (prev == 1u) {
                call_pointer(game, word(game, word(game, cur) + 8u), {cur});
                const u32 prev2 = word(game, cur + 8u);
                put(game, cur + 8u, prev2 - 1u);
                if (prev2 == 1u) {
                    call_pointer(game, word(game, word(game, cur) + 0xCu), {cur});
                }
            }
        }
        put(game, self + 0x10u, s2);
    }
    call_pointer(game, word(game, word(game, self) + 0xCu), {self});
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, s4));
}

GT_FUNCTION(0x089624E4u, func_089624E4, Void, (Game &)) {
}

// func_089624EC(x) -> x.
GT_FUNCTION(0x089624ECu, func_089624EC, Word, (Game &, u32 a0)) {
    return a0;
}

GT_FUNCTION(0x089624F4u, func_089624F4, Word, (Game &, u32 a0)) {
    return a0 + 0x8u;
}

// func_089624FC(pair) -> whether its first or third word is set.
GT_FUNCTION(0x089624FCu, func_089624FC, Word, (Game &game, u32 a0)) {
    return (word(game, a0) != 0u || word(game, a0 + 0x8u) != 0u) ? 1u : 0u;
}

// 0x08962520 (192 B): two optional blocks, each with calls on its member at +0x6C / +0x40 and a compare; the second block ends in a
// tail call with its member as a0. v0 is left as the last call set it when the second block is null.
GT_FUNCTION(0x08962520u, func_08962520, Void, (Game &game, u32 holder)) {
    bool tail = false;
    u32 tail_arg = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, holder);
        if (first != 0u) {
            const u32 s1 = first + 0x6Cu;
            func_08B34888(game, s1);
            const u32 v = func_08B2D1A8(game, first + 8u);
            if (v != word(game, first + 0x68u)) func_08B34B2C(game, s1);
            func_08B34B24(game, s1);
        }
        const u32 second = word(game, holder + 8u);
        if (second != 0u) {
            const u32 s1 = second + 0x40u;
            func_08B34888(game, s1);
            const u32 v = func_08BE3B38(game, second + 8u, 0x80u);
            if (v != word(game, second + 0x3Cu)) func_08B34B2C(game, s1);
            tail = true;
            tail_arg = s1;
        }
    }
    if (tail) func_08B34B24(game, tail_arg);
}

// func_089625E0(this, a, b) -> func_08BE40AC(this + 8, a, b) under the lock +0x40.
GT_FUNCTION(0x089625E0u, func_089625E0, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x20u);
    (void)func_08B34888(game, self + 64u);
    const u32 result = func_08BE40AC(game, self + 8u, a1, a2);
    (void)func_08B34B24(game, self + 64u);
    return result;
}

// 0x089628B0 (a0 = this, a1 = an argument, a2 = a value): 0x08BE43B0(self, a1), the member at +8 takes (word(self), a2, sp)
// through 0x08BE3FB4, 0x08BE3B38(member, 0x80) answers what is stored at +0x3C, and +0x40 is built by 0x08B28D34.
// v0 = that last call's result.
GT_FUNCTION(0x089628B0u, func_089628B0, Word, (Game &game, u32 self, u32 argument_value, u32 value)) {
    Frame frame(game, 0x20u);
    func_08BE43B0(game, self, argument_value);
    const u32 member = self + 8u;
    func_08BE3FB4(game, member, word(game, self), value);
    put(game, self + 0x3Cu, func_08BE3B38(game, member, 0x80u));
    return func_08B28D34(game, self + 0x40u);
}

// out receives two shared pointers, names = {first name, second name}. Clears the output, then for each
// non-null name builds the object through temporary shared pointers and copies it into the output.
GT_FUNCTION(0x0896301Cu, func_0896301C, Void, (Game &game, u32 out, u32 names)) {
    Frame frame(game, 0x40u);

    const u32 first = word(game, names);
    const u32 second = word(game, names + 4u);
    put(game, out, 0u);
    put(game, out + 4u, 0u);
    put(game, out + 8u, 0u);
    put(game, out + 0x0Cu, 0u);

    // Stores the object in `slot` and shares its control block, read from `temporary`; then drops the temporary's use.
    const auto assign = [&](u32 slot, u32 temporary) {
        const u32 built = word(game, temporary);
        const u32 previous = word(game, slot + 4u);
        u32 block = word(game, temporary + 4u);
        put(game, slot, built);
        if (block != previous) {
            retain_block(game, block);
            release_block(game, word(game, slot + 4u));
            put(game, slot + 4u, block);
            block = word(game, temporary + 4u);
        }
        release_block(game, block);
    };

    if (first != 0u) {
        const u32 allocated = func_08B2B4D8(game, 0x80u, first);
        func_08BE43E4(game, frame.at(0u), allocated, 0x08B35254u);
        const u32 object = static_cast<u32>(func_08B62344(game, 0xA0u));
        func_08BE45C4(game, object, frame.at(0u), first);
        put(game, frame.at(0x18u), object);
        const u32 counter = static_cast<u32>(func_08B62344(game, 0x10u));
        put(game, counter + 4u, 1u);
        put(game, counter + 0x0Cu, object);
        put(game, counter, 0x08CC6928u);
        put(game, counter + 8u, 1u);
        put(game, frame.at(0x1Cu), counter);
        func_08B8E380(game, frame.at(0x1Cu), object, object, 1u);

        release_block(game, word(game, frame.at(4u)));
        assign(out, frame.at(0x18u));
    }

    if (second == 0u) return;
    const u32 allocated = func_08B59AC8(game, second);
    func_08BE43E4(game, frame.at(8u), allocated, 0x08B59ADCu);
    func_08BE449C(game, frame.at(0x10u), frame.at(8u), second, 0u);
    assign(out + 8u, frame.at(0x10u));
    release_block(game, word(game, frame.at(0x0Cu)));
}

// Fills a parameter block with its default values (float bit patterns) and a 32-entry table.
GT_FUNCTION(0x08963D84u, func_08963D84, Word, (Game &game, u32 self)) {
    put(game, self + 0x4u, 0xC0800000u);
    put(game, self + 0x18u, 0x3E19999Au);
    put(game, self + 0x1Cu, 0xBD75C28Fu);
    put(game, self + 0x34u, 0x3CF5C28Fu);
    put(game, self + 0x40u, 0xC0000000u);
    put(game, self + 0x4Cu, 0x40266666u);
    put(game, self + 0x68u, 0x4059999Au);
    put(game, self + 0x28u, 0x3E99999Au);
    put(game, self + 0x3Cu, 0x41500000u);
    put(game, self + 0x6Cu, 0xBDCCCCCDu);
    put(game, self + 0x44u, 0x3F666666u);
    put(game, self + 0x78u, 0x43960000u);
    put(game, self + 0x48u, 0x3E851EB8u);
    put(game, self + 0x80u, 0x41A00000u);
    put(game, self + 0x70u, 0x420C0000u);
    put(game, self + 0x60u, 0x42200000u);
    put(game, self + 0x64u, 0x3F4CCCCDu);
    put(game, self + 0x74u, 0x42C80000u);
    put(game, self + 0x7Cu, 0x41200000u);
    put(game, self + 0x0u, 0x42700000u);
    put(game, self + 0x8u, 0x3F4CCCCDu);
    put(game, self + 0xCu, 0x3F800000u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0x3F800000u);
    put(game, self + 0x20u, 0x3F333333u);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x2Cu, 0u);
    put(game, self + 0x30u, 0u);
    put(game, self + 0x38u, 0x3DCCCCCDu);
    put(game, self + 0x50u, 0u);
    put(game, self + 0x54u, 0x42200000u);
    put(game, self + 0x58u, 0x42C80000u);
    put(game, self + 0x5Cu, 0x41200000u);
    put(game, self + 0x84u, 0xC2700000u);
    put(game, self + 0x88u, 0x42480000u);
    put(game, self + 0x8Cu, 0x42A00000u);
    put(game, self + 0x90u, 0x43AF0000u);
    put(game, self + 0x94u, 0xC1B00000u);
    put(game, self + 0x98u, 0x40000000u);
    put(game, self + 0x9Cu, 0x43870000u);
    put(game, self + 0xA0u, 0xC1D80000u);
    put(game, self + 0xA4u, 0x3FB0A3D7u);
    put(game, self + 0xB0u, 0x3BD4FDF4u);
    put(game, self + 0xB4u, 0x42040000u);
    put(game, self + 0xBCu, 0x3BA3D70Au);
    put(game, self + 0xC0u, 0x40E00000u);
    put(game, self + 0xC4u, 0x3F11EB85u);
    put(game, self + 0xC8u, 0x414147AEu);
    put(game, self + 0xA8u, 0x42700000u);
    put(game, self + 0xB8u, 0x3D4CCCCDu);
    put(game, self + 0xD0u, 0x41F00000u);
    put(game, self + 0xD4u, 0x40A00000u);
    put(game, self + 0xACu, 0x3D4CCCCDu);
    put(game, self + 0xCCu, 0u);
    for (u32 i = 0; i < 0x20u; ++i) {
        const float index = static_cast<float>(static_cast<s32>(i));
        const float scaled = hot::psp_mul(index, std::bit_cast<float>(0x3F333333u));
        const float next = index + std::bit_cast<float>(0x3F800000u);
        const float weight = hot::psp_mul(scaled, std::bit_cast<float>(0x3DCCCCCDu));
        put(game, self + 0xD8u + i * 0xCu, 0x3F147AE1u);
        put_float(game, self + 0xDCu + i * 0xCu, next);
        put_float(game, self + 0xE0u + i * 0xCu, weight);
    }
    put(game, self + 0x27Cu, 0x3E99999Au);
    put(game, self + 0xDCu, 0x3E4CCCCDu);
    put(game, self + 0xE0u, 0x3ECCCCCDu);
    put(game, self + 0xE8u, 0x3F99999Au);
    put(game, self + 0xECu, 0x3F4CCCCDu);
    put(game, self + 0xF4u, 0x40400000u);
    put(game, self + 0xF8u, 0x3F8CCCCDu);
    put(game, self + 0x100u, 0x41000000u);
    put(game, self + 0x104u, 0x3FD9999Au);
    put(game, self + 0x10Cu, 0x41500000u);
    put(game, self + 0x258u, 0x5u);
    put(game, self + 0x25Cu, 0x42C80000u);
    put8(game, self + 0x260u, 1u);
    put(game, self + 0x264u, 0x40000000u);
    put(game, self + 0x274u, 0x40200000u);
    put(game, self + 0x278u, 0x3F000000u);
    put(game, self + 0x110u, 0x40000000u);
    put(game, self + 0x268u, 0u);
    put(game, self + 0x26Cu, 0u);
    put8(game, self + 0x270u, 0u);
    return 1u;
}

} // namespace gt::game
