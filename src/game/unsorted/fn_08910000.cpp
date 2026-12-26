// Functions from 08910000 on, in address order.
#include "gt/functions/0891.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// Ranks `count` 20-byte records seen from `view`: each gets a key from its distance to the view's one or two points and its weight (+0xC),
// the (index, key) pairs on the stack are sorted, and record bytes +0x10 / +0x11 receive the rank and the value of the table for that rank.
GT_FUNCTION(0x089101F0u, func_089101F0, Void, (Game &game, u32 view, u32 records, u32 count)) {
    Frame fixed(game, 0xA0u);
    const SavedAndReloaded saved(game, fixed,
                      {{16u, 0x60u}, {17u, 0x64u}, {18u, 0x68u}, {19u, 0x6Cu}, {20u, 0x70u}, {21u, 0x74u}, {22u, 0x78u}, {23u, 0x7Cu},
                       {30u, 0x80u}, {31u, 0x84u}});
    const SavedFloats floats(game, fixed, 0x90u, 4u);
    VariableFrame frame(game, 0u);  // stays where the fixed frame is while the alloca lowers sp
    put(game, frame.at(0x44u), records);
    if (signed_of(count) <= 0) return;

    float second_distance = 0.0f;
    put(game, frame.at(0x10u), 0u);
    put_float(game, frame.at(0x14u), 0.0f);
    put_float(game, frame.at(0x18u), 0.0f);
    u32 vector = func_08AB8940(game, view);
    for (u32 axis = 0u; axis < 3u; ++axis) put(game, frame.at(4u + 4u * axis), word(game, vector + 4u * axis));
    const float first_distance = func_08AB8990(game, view, 0u, 0u);
    if (signed_of(func_08AB8718(game)) >= 2) {
        vector = func_08AB8940(game, view);
        for (u32 axis = 0u; axis < 3u; ++axis) put(game, frame.at(0x10u + 4u * axis), word(game, vector + 4u * axis));
        second_distance = func_08AB8990(game, view, 1u, 0u);
    }

    put(game, frame.at(0x40u), count * 8u);
    const u32 elements = frame.alloca_bytes(count * 8u, 0x26u, 4u);
    u32 record = word(game, frame.at(0x44u));
    u32 slot = elements;
    for (u32 index = 0u;;) {
        const u32 x = word(game, record);
        const u32 y = word(game, record + 4u);
        const u32 z = word(game, record + 8u);
        put(game, frame.at(0x1Cu), x);
        put(game, frame.at(0x20u), y);
        put(game, frame.at(0x24u), z);
        put(game, frame.at(0u), 0u);
        func_08B4AA68(game, frame.at(0x28u), frame.at(0x1Cu), frame.at(0x10u));
        func_08B4AA68(game, frame.at(0x1Cu), frame.at(0x1Cu), frame.at(4u));
        float first_length = std::sqrt(func_08B4A720(game, frame.at(0x1Cu)));
        if (first_length < 1.0f) first_length = 1.0f;
        float second_length = std::sqrt(func_08B4A720(game, frame.at(0x28u)));
        const float first_ratio = first_distance / first_length;
        if (second_length < 1.0f) second_length = 1.0f;
        const float second_ratio = second_distance / second_length;
        // A NaN keeps the bits of the first operand, as in the original's add and multiplications.
        const float ratio = std::isnan(first_ratio) ? first_ratio : first_ratio + second_ratio;
        const float weight = float_at(game, record + 0xCu);
        const float weighted = std::isnan(ratio) ? ratio : psp_mul(ratio, weight);
        record += 0x14u;
        put_float(game, frame.at(0u), std::isnan(ratio) ? ratio : psp_mul(ratio, weighted));
        const u32 key = word(game, frame.at(0u));
        put(game, slot, index);
        put(game, slot + 4u, key);
        ++index;
        if (count == index) break;
        slot += 8u;
    }

    const u32 end = elements + word(game, frame.at(0x40u));
    if (elements != end) {
        const s32 length = signed_of(end - elements) >> 3;
        u32 depth = 0u;
        if (length != 1) {
            s32 rest = length;
            do {
                rest >>= 1;
                ++depth;
            } while (rest != 1);
            depth <<= 1;
        }
        func_08BDBB44(game, elements, end, depth);
        func_08BDB970(game, elements, end);
    }

    u32 cursor = elements + (count - 1u) * 8u;
    u32 table = 0x08C8A5F4u;
    for (u32 rank = 0u;;) {
        const u32 ranked = u8_at(game, cursor) * 20u + word(game, frame.at(0x44u));
        cursor -= 8u;
        put8(game, ranked + 0x10u, rank);
        u32 value = 3u;
        if (signed_of(rank) < 4) value = static_cast<u32>(s8_at(game, table));
        put8(game, ranked + 0x11u, value);
        ++rank;
        ++table;
        if (count == rank) break;
    }
}

// Registers one 0x40-byte record from the table, then the same record on the second chain.
GT_FUNCTION(0x089104C8u, func_089104C8, Word, (Game &game, u32 s3, u32 s2, u32 s6)) {
    Frame frame(game, 0x50u);
    const u32 sp = frame.at(0u);
    const u32 s4 = sp + 0xCu;
    const u32 s7 = sp + 0x10u;
    bool ok = false;

    func_08A9FA9C(game, s4, 0x08CA17F8u);
    if (word(game, sp + 0xCu) != 0u) {
        func_08A810F4(game, s7, s4);
        if (word(game, sp + 0x10u) != 0u) {
            const u32 s0 = sp + 0x8u;
            func_08B85EB8(game, s0, s6, sp + 0x1u);
            const u32 s5 = sp + 0x14u;
            func_08A6D2D4(game, s5, s0);
            const u32 a0v = word(game, sp + 0x8u);
            if (a0v - 0xCu != 0x08D74FD0u) {
                if (static_cast<s32>(func_08B60804(game, a0v - 0x4u, 0xFFFFFFFFu)) <= 0) {
                    func_08B8542C(game, a0v - 0xCu);
                }
            }
            const u32 s1 = word(game, sp + 0x10u);
            if (s1 == 0u) {
                gt_core_null_object_check(game);
            }
            const u32 fn = word(game, word(game, s1) + 0x9Cu);
            call_address(game, fn, {sp + 0x4u, s1, s5});
            gt_core_holder_reset(game, s4, word(game, sp + 0x4u));
            gt_core_holder_destroy(game, sp + 0x4u);
            if (word(game, sp + 0xCu) != 0u) {
                const u32 s1b = sp + 0x18u;
                func_08A6C410(game, s1b, s4);
                const u32 p = word(game, sp + 0x18u);
                if (p == 0u) {
                    gt_core_null_object_check(game);
                }
                const u32 v = func_08A6BFFC(game, p);
                func_08B7C830(game, s3, v, s2);
                put8(game, s3 + s2 - 1u, 0u);
                gt_core_holder_destroy(game, s1b);
                gt_core_holder_destroy(game, s5);
                gt_core_holder_destroy(game, s7);
                ok = true;
            } else {
                gt_core_holder_destroy(game, s5);
                gt_core_holder_destroy(game, s7);
            }
        } else {
            gt_core_holder_destroy(game, s7);
        }
    }
    if (!ok) {
        func_08B7C830(game, s3, s6, s2);
        put8(game, s3 + s2 - 1u, 0u);
    }
    gt_core_holder_destroy(game, s4);
    return ok ? 1u : 0u;
}

// func_08910864(curve): each segment (16 bytes from +0x40, count s8 +0x44) gets its slope (+0x8) and
// intercept (+0xC) from its point and the next — in log10 (func_08B847A8 x log10 2) on the axes flagged by
// +0x46 (bit 0 x, bit 1 y); a run below FLT_MIN is FLT_MIN, a non-positive run gives slope 0.
GT_FUNCTION(0x08910864u, func_08910864, Void, (Game &game, u32 curve)) {
    constexpr float kLog10Of2 = std::bit_cast<float>(0x3E9A209Bu);
    Frame frame(game, 0x30u);
    const auto log10_of = [&](float value) { return hot::psp_mul(func_08B847A8(game, value), kLog10Of2); };
    for (s32 i = 0; i < s8_at(game, curve + 68u); ++i) {
        const u32 segment = word(game, curve + 64u) + static_cast<u32>(i) * 16u;
        u32 flags = u8_at(game, curve + 70u);
        float x0 = float_at(game, segment), y0 = float_at(game, segment + 4u);
        float x1 = float_at(game, segment + 16u), y1 = float_at(game, segment + 20u);
        if ((flags & 1u) != 0u) {
            x0 = log10_of(x0);
            x1 = log10_of(x1);
            flags = u8_at(game, curve + 70u);
        }
        if ((flags & 2u) != 0u) {
            y0 = log10_of(y0);
            y1 = log10_of(y1);
        }
        float run = x1 - x0;
        const float rise = y1 - y0;
        float slope = 0.0f, negated = -0.0f;
        if (0.0f < run) {
            if (run < std::bit_cast<float>(0x00800000u)) run = std::bit_cast<float>(0x00800000u);
            slope = rise / run;
            negated = -slope;
        }
        put_float(game, segment + 8u, slope);
        put_float(game, segment + 12u, y0 + hot::psp_mul(x0, negated));
    }
}

// Evaluates the piecewise curve of `object` at `t`, using the 16-byte key/value records at object[0x40].
// object[0x44], object[0x46] and object[0x47] select the segment count, evaluation mode and below-first-key rule.
// Returns the resulting float, or 0.0f when there is no table or the mode selects zero.
GT_FUNCTION(0x089109A0u, func_089109A0, Float, (Game &game, u32 object, float t)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, object + 0x40u);
    if (table == 0u) return 0.0f;
    const float scale = float_of(0x3E9A209Bu);
    const float exponent = float_of(0x40135D8Eu);
    const auto way = [&](u32 record) -> float {
        const s32 mode = s8_at(game, object + 0x46u);
        const float b = float_at(game, record + 0xCu);
        const float a = float_at(game, record + 8u);
        const auto logarithmic = [&]() -> float {
            const float r = func_08B847A8(game, t);
            return b + psp_mul(a, psp_mul(r, scale));
        };
        if (mode == 1) return logarithmic();
        if (mode < 2) return mode == 0 ? b + psp_mul(t, a) : 0.0f;
        if (mode == 2) {
            const float value = psp_mul(exponent, b + psp_mul(t, a));
            frame.close();
            return func_08B84954(game, value);
        }
        if (mode == 3) {
            const float value = psp_mul(logarithmic(), exponent);
            frame.close();
            return func_08B84954(game, value);
        }
        return 0.0f;
    };
    const float first_key = float_at(game, table);
    if (t < first_key) {
        const s32 below = s8_at(game, object + 0x47u);
        if (below == 1) {
            const float tiny = float_of(0x00800000u);
            float divisor = tiny;
            if (!(first_key < tiny)) divisor = first_key;
            return psp_mul(t, float_at(game, table + 4u) / divisor);
        }
        if (below == 2) return way(table);
        return 0.0f;
    }
    const s32 count = s8_at(game, object + 0x44u);
    if (count <= 0) return float_at(game, table + (static_cast<u32>(count) << 4u) + 4u);
    for (s32 k = 0; k != count; ++k) {
        if (t < float_at(game, table + 16u * static_cast<u32>(k + 1))) {
            return way(table + 16u * static_cast<u32>(k));
        }
    }
    return float_at(game, table + (static_cast<u32>(count) << 4u) + 4u);
}

GT_FUNCTION(0x08910C04u, func_08910C04, Void, (Game &)) {
}

GT_FUNCTION(0x08910C0Cu, func_08910C0C, Void, (Game &game, float f0)) {
    put(game, 0x08CDD8A0u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08910C18u, func_08910C18, Float, (Game &game)) {
    return float_at(game, 0x08CDD8A0u);
}

GT_FUNCTION(0x08910C24u, func_08910C24, Void, (Game &game, float f0)) {
    put(game, 0x08CDD89Cu, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08910C30u, func_08910C30, Float, (Game &game)) {
    return float_at(game, 0x08CDD89Cu);
}

GT_FUNCTION(0x08910C3Cu, func_08910C3C, Void, (Game &game, float f0)) {
    put(game, 0x08CDD894u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08910C48u, func_08910C48, Float, (Game &game)) {
    return float_at(game, 0x08CDD898u);
}

// Float setters ($f12 stored in a global): func_08910C54 (0x08CDD898), func_08910C3C (0x08CDD894), func_08910C24
// (0x08CDD89C), func_08910C0C (0x08CDD8A0).
GT_FUNCTION(0x08910C54u, func_08910C54, Void, (Game &game, float f0)) {
    put(game, 0x08CDD898u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08910C60u, func_08910C60, Float, (Game &game)) {
    return float_at(game, 0x08CDD894u);
}

GT_FUNCTION(0x08910C6Cu, func_08910C6C, Void, (Game &)) {
}

GT_FUNCTION(0x08910C74u, func_08910C74, Void, (Game &)) {
}

GT_FUNCTION(0x08910C7Cu, func_08910C7C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    func_08910B8C(game, word(game, self), a1, a2);
}

// Drops the reference held at a0 + 0x14 (both holder fields cleared): when the object's count at +4 falls to 0, its virtual +8 runs;
// when its count at +8 then falls to 0, its virtual +0xC runs. The holder's flag bytes +1 and +0 are cleared last.
// (The original uses ll/sc; this is the same sequence without atomicity.)
GT_FUNCTION(0x08910C84u, func_08910C84, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, self + 0x14u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    if (holder != 0u) {
        const u32 uses = word(game, holder + 4u);
        put(game, holder + 4u, uses - 1u);
        if (uses == 1u) {
            const u32 vtable = word(game, holder);
            call_pointer(game, word(game, vtable + 8u), {holder});
            const u32 second_uses = word(game, holder + 8u);
            put(game, holder + 8u, second_uses - 1u);
            if (second_uses == 1u) {
                const u32 second_vtable = word(game, holder);
                call_pointer(game, word(game, second_vtable + 0xCu), {holder});
            }
        }
    }
    put8(game, self + 1u, 0u);
    put8(game, self, 0u);
}

GT_FUNCTION(0x08910D24u, func_08910D24, Void, (Game &game, u32 self)) {
    func_08910C84(game, word(game, self + 0x00000000u));
}

// func_08910EE0 with other constants:
GT_FUNCTION(0x08910EBCu, func_08910EBC, Word, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0xFFFFFFFFu);
    put(game, a0 + 0x14u, 0u);
    put8(game, a0, 0u);
    put8(game, a0 + 1u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0xCu, 0u);
    put(game, a0 + 0x10u, 0u);
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08910EE0u, func_08910EE0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0xFFFFFFFFu);
    put(game, a0 + 0x14u, 0u);
    put8(game, a0, 0u);
    put8(game, a0 + 1u, 0u);
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0xCu, 0u);
    put(game, a0 + 0x10u, 0u);
}

// Written out here, not through guarded_singleton: the asm sets v0 to the vtable (lui/addiu at 08910F70/74) before the
// release call at 08910F7C, and the shared helper leaves v0 as the guard call's answer there.
GT_FUNCTION(0x08910F04u, func_08910F04, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 guard = 0x08D769F8u;
    const u32 slot = 0x08D76A00u;
    const u32 vtable = 0x08CC57C8u;
    const u32 obj = static_cast<u32>(func_08B62344(game, 0x0018u));
    func_08910EE0(game, obj);
    put(game, self, obj);
    // The two relocated `lui`s (08910F34/38) leave v1 and v0 at the high half of the guard / slot addresses.
    result = 0x08D70000u;
    if (s8_at(game, guard) == 0) {
        answer = static_cast<u32>(func_08B6441C(game, guard)); result = answer;
        if (answer != 0u) {
            put(game, slot, vtable);
            result = static_cast<u32>(func_08B64494(game, guard));
        }
    }
    put(game, self + 4u, slot);
    return result;
}

GT_FUNCTION(0x0891103Cu, func_0891103C, Void, (Game &)) {
}

GT_FUNCTION(0x089110C0u, func_089110C0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC57F8u);
    put(game, a0 + 4u, 0u);
    return 0x08CC57F8u;
}

GT_FUNCTION(0x089110D4u, func_089110D4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC57F8u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x089110E4u, func_089110E4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC57F8u);
    return func_08AF20E8(game, self);
}

GT_FUNCTION(0x089110F4u, func_089110F4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC57F8u);
    {
        Frame frame(game, 0x10u);
        func_08AF20E8(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08911128u, func_08911128, Void, (Game &)) {
}

GT_FUNCTION(0x08911130u, func_08911130, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 destination = a0 + 0x8Cu;
    const u32 source = func_08ABB924(game, 0x08CA18D8u);
    if (source != 0u) {
        const u32 first = word(game, source + 4u);
        const u32 flag = u8_at(game, source + 0xDu);
        const u32 second = word(game, source + 8u);
        put(game, destination + 4u, first);
        put8(game, destination + 0xDu, flag);
        put(game, destination + 8u, second);
        return flag;
    }
    return source;
}

GT_FUNCTION(0x089111F4u, func_089111F4, Void, (Game &)) {
}

GT_FUNCTION(0x089111FCu, func_089111FC, Void, (Game &)) {
}

GT_FUNCTION(0x08911204u, func_08911204, Void, (Game &)) {
}

GT_FUNCTION(0x0891120Cu, func_0891120C, Void, (Game &)) {
}

// 0x08911214: initialises the node at a0 (kind 7, float 1.0 at +0xC, three zeroed words at +0x10); v0 = 7.
GT_FUNCTION(0x08911214u, func_08911214, Void, (Game &game, u32 self)) {
    put_float(game, self + 0xCu, 1.0f);
    put(game, self, 7u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
}

GT_FUNCTION(0x08911244u, func_08911244, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x08911250u, func_08911250, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

// func_088F4A90 with other constants:
GT_FUNCTION(0x0891125Cu, func_0891125C, Void, (Game &game, u32 a0)) {
    put8(game, word(game, a0) + 42u, 1u);
}

// func_0891126C / func_08911284 / func_08911278(this, value): the byte at +0x2C / +0x2D / +0x2F of the
// object at +0x0.
GT_FUNCTION(0x0891126Cu, func_0891126C, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    put8(game, object + 0x2Cu, static_cast<u8>(a1));
}

GT_FUNCTION(0x08911278u, func_08911278, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    put8(game, object + 0x2Fu, static_cast<u8>(a1));
}

GT_FUNCTION(0x08911284u, func_08911284, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0);
    put8(game, object + 0x2Du, static_cast<u8>(a1));
}

// func_08911290(this) -> x * x + k * y * y for the object at +0x0 (x at +0x114, y at +0x118; k = 4
// when the byte at +0x2C is set, 1 otherwise).
GT_FUNCTION(0x08911290u, func_08911290, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0);
    const float x = float_at(game, object + 0x114u);
    const float y = float_at(game, object + 0x118u);
    const u32 wide = u8_at(game, object + 0x2Cu);
    const float k = wide != 0u ? 4.0f : 1.0f;
    return hot::psp_mul(x, x) + hot::psp_mul(k, hot::psp_mul(y, y));
}

// ---------------------------------------------------------------------------------------------------------------
// 0x089112C8 (a0 = phase, a1 = tag): a table-init switch. a0 == 1 and a1 == 0xFFFF builds the tables (two copies from
// .rodata, 0x08C96200 / 0x08C96208 / 0x08C96210 read later as float tables; 48 records of 0x288 bytes, each with eight
// 0x4C-byte sub-records whose +0x40 word points at themselves); a0 == 0 and a1 == 0xFFFF tears them down with two
// 0x08B84D4C calls, the second a tail call. Every other combination answers 0xFFFF and touches nothing.
GT_FUNCTION(0x089112C8u, func_089112C8, Word, (Game &game, u32 phase, u32 tag)) {
    if (phase != 1u) {
        if (phase != 0u) return 0xFFFFu;
        if (tag != 0xFFFFu) return 0xFFFFu;
        Frame frame(game, 0x10u);
        func_08B84D4C(game, 0x08CF1C08u);
        frame.close();
        return func_08B84D4C(game, 0x08CF1C1Cu);
    }
    if (tag != 0xFFFFu) {
        return 0xFFFFu;
    }
    Frame frame(game, 0x10u);
    func_08B84C84(game, 0x08CF1C1Cu, 0x08CA18ECu, 0x300u);
    func_08B84C84(game, 0x08CF1C08u, 0x08CA190Cu, 0x80u);
    const float one = 1.0f;
    const float minus_one = std::bit_cast<float>(0xBF800000u);
    const float root = std::bit_cast<float>(0x3F3504F3u);        // 0.70710677f
    const float minus_root = std::bit_cast<float>(0xBF3504F3u);
    put_float(game, 0x08CF1BF8u, minus_root);
    put_float(game, 0x08CF1BECu, root);
    put(game, 0x08CF1C04u, 0u);
    put_float(game, 0x08CF1BE0u, one);
    put_float(game, 0x08CF1BC0u, minus_one);
    put_float(game, 0x08CF1BCCu, one);
    put(game, 0x08CF1BD4u, 0u);
    put(game, 0x08CF1BFCu, 0u);
    put_float(game, 0x08CF1C00u, one);
    put_float(game, 0x08CF1BF4u, root);
    put_float(game, 0x08CF1BE8u, root);
    put(game, 0x08CF1BDCu, 0u);
    put(game, 0x08CF1BF0u, 0u);
    put(game, 0x08CF1BE4u, 0u);
    put(game, 0x08CF1BD8u, 0u);
    put_float(game, 0x08CF1BA8u, minus_one);
    put(game, 0x08CF1BACu, 0u);
    put(game, 0x08CF1BB0u, 0u);
    put_float(game, 0x08CF1BB4u, one);
    put(game, 0x08CF1BB8u, 0u);
    put(game, 0x08CF1BBCu, 0u);
    put(game, 0x08CF1BC4u, 0u);
    put(game, 0x08CF1BC8u, 0u);
    put(game, 0x08CF1BD0u, 0u);
    func_08911214(game, 0x08CF1B84u);
    func_08911214(game, 0x08CF1B68u);
    func_08911214(game, 0x08CF1B4Cu);
    func_08911214(game, 0x08CF1B30u);
    for (u32 i = 0u; i != 4u; ++i) (void)func_08911244(game, 0x08CF1B10u + i * 8u);
    // 16 passes of three 0x288-byte records, then eight 0x4C-byte sub-records of 0x40 zero bytes each.
    u32 base = 0x08CEA190u;
    do {
        for (u32 record = 0u; record != 3u; ++record) {
            const u32 here = base + record * 0x288u;
            put8(game, here + 0xFu, 0u);
            put(game, here + 0x10u, 0u);
            put(game, here + 0x14u, 0u);
            put_float(game, here + 0x18u, one);
            put_float(game, here + 0x1Cu, one);
            put8(game, here, 0u);
            for (u32 sub_index = 0u; sub_index != 8u; ++sub_index) {
                const u32 sub = here + 0x20u + sub_index * 0x4Cu;
                for (u32 word_index = 0u; word_index != 0x40u; word_index += 4u) put(game, sub + word_index, 0u);
                put(game, sub + 0x40u, sub);
                put8(game, sub + 0x44u, 0u);
                put8(game, sub + 0x45u, 4u);
                put8(game, sub + 0x46u, 0u);
                put8(game, sub + 0x47u, 0u);
                put8(game, sub + 0x48u, 0u);
                put8(game, sub + 0x49u, 0u);
            }
            put8(game, here + 0x280u, 0u);
            put8(game, here + 0x281u, 0u);
        }
        base += 0x798u;
    } while (base != 0x08CF1B10u);
    return 0x08CF1B10u;
}

// func_08911214 with other constants:
GT_FUNCTION(0x089116A0u, func_089116A0, Word, (Game &game, u32 self)) {
    put_float(game, self + 0xCu, 1.0f);
    put(game, self, 7u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0x18u, 0u);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x14u, 0u);
    return 7u;
}

GT_FUNCTION(0x08911780u, func_08911780, Word, (Game &game, u32 self)) {
    return func_089116D0(game, word(game, self));
}

GT_FUNCTION(0x08911788u, func_08911788, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC57F8u);
    put(game, a0 + 4u, 0u);
    return 0x08CC57F8u;
}

// func_0891179C(): func_089106A4(0), func_08915714(); two value objects in the frame (func_08A9FA9C from 0x08CA1940,
// func_08A76AB4 from 0x08CF6ED8); when the first is set the second is assigned from func_08A7C3A4's result and, if that
// is set too, an array value is looked up (func_08A76AA0, func_08A69B3C(0x08CA1954), func_08A7BFD0) and, when found,
// four pairs of floats at 0x08CF1B10.. are filled from the virtual slot 0x54 of the two objects at its +0x14 entries
// (func_08A98674 element lookups, func_08A5BB7C(0x08CA192C) for null). Then 16 groups (stride 0x798) of 3 entries
// (stride 0x288) from 0x08CEA190: entry->+0x10/+0x14 = the 64-bit result of func_08B1CE38(entry) and the byte +0x281 =
// the 8 flag bytes at +0x69 + 0x4C k (k = 0..7) packed into bits 7 - k. Last, byte 0x08CF1BA1 = 1 and the value objects
// are destroyed.
GT_FUNCTION(0x0891179Cu, func_0891179C, Word, (Game &game)) {
    Frame frame(game, 0x50u);
    const u32 first = frame.at(8u);
    const u32 second = frame.at(0xCu);
    func_089106A4(game);
    func_08915714(game);
    func_08A9FA9C(game, first, 0x08CA1940u);
    func_08A76AB4(game, second, 0x08CF6ED8u);
    if (word(game, first) != 0u) {
        const u32 temporary = frame.at(4u);
        func_08A7C3A4(game, temporary, first);
        gt_core_holder_reset(game, second, word(game, temporary));
        const u32 found = word(game, second);
        gt_core_holder_destroy(game, temporary);
        if (found != 0u) {
            const u32 list = frame.at(0x10u);
            func_08A76AA0(game, list);
            u32 owner = word(game, second);
            if (owner == 0u) gt_core_null_object_check(game);
            func_08A69B3C(game, frame.at(0u), 0x08CA1954u);
            func_08A7BFD0(game, owner, list, frame.at(0u));
            func_08A69D68(game, frame.at(0u));
            if (word(game, list) != 0u) {
                const u32 outer = frame.at(0x14u);
                const u32 inner = frame.at(0x18u);
                func_08A98674(game, outer, list);
                u32 output = 0x08CF1B14u;
                for (u32 offset = 0u; offset != 0x10u; offset += 4u, output += 8u) {
                    func_08A98674(game, inner, word(game, word(game, outer) + 0x14u) + offset);
                    const u32 pair = word(game, word(game, inner) + 0x14u);
                    u32 object = word(game, pair);
                    if (object == 0u) gt_core_null_object_check(game);
                    const float answer = call_virtual(game, object, 0x54u, {object}).f0;
                    put_float(game, output - 4u, answer);
                    object = word(game, word(game, word(game, inner) + 0x14u) + 4u);
                    if (object == 0u) gt_core_null_object_check(game);
                    const float answer_2 = call_virtual(game, object, 0x54u, {object}).f0;
                    put_float(game, output, answer_2);
                    gt_core_holder_destroy(game, inner);
                }
                gt_core_holder_destroy(game, outer);
            }
            gt_core_holder_destroy(game, list);
        }
    }
    u32 group = 0x08CEA190u;
    for (u32 index = 0u; index != 0x10u; ++index, group += 0x798u) {
        u32 entry = group;
        for (u32 slot = 0u; slot != 3u; ++slot, entry += 0x288u) {
            const u64 both = func_08B1CE38(game, entry);
            put(game, entry + 0x10u, static_cast<u32>(both));
            put(game, entry + 0x14u, static_cast<u32>(both >> 32));
            u32 mask = 0u;
            for (u32 bit = 0u; bit != 8u; ++bit) {
                u32 value = 0u;
                if (u8_at(game, entry + 0x69u + 0x4Cu * bit) != 0u) value = static_cast<u32>(static_cast<s32>(static_cast<s8>((1u << (7u - bit)))));
                mask = (value | mask) & 0xFFu;
            }
            put8(game, entry + 0x281u, mask);
        }
    }
    put8(game, 0x08CF1BA1u, 1u);
    gt_core_holder_destroy(game, second);
    return gt_core_holder_destroy(game, first);
}

// Builds two "rtext.rt2" paths from the names that `source` gives (virtual slots 0x108 and 0x10C; low 2 bits of the second kept
// at self+0x31) and passes each to 0x08BC0808, for the holders at self+0x34 and self+0x3C, releasing the returned blocks.
GT_FUNCTION(0x08911B80u, func_08911B80, Void, (Game &game, u32 self, u32 first_option, u32 second_option, u32 source)) {
    Frame frame(game, 0x60u);
    const u32 text = frame.at(0x10u);
    const u32 name = call_virtual(game, source, 0x108u, {source}).v0;
    const u32 kind = call_virtual(game, source, 0x10Cu, {source}).v0;
    put8(game, self + 0x31u, kind & 3u);
    gt_libc_snprintf(game, text, 0x20u, 0x08CA19BCu, name, 0x08C8A5F8u);
    put(game, frame.at(8u), 0u);
    put(game, frame.at(0xCu), 0u);
    func_08BC0808(game, self + 0x34u, second_option, text, first_option, 0x10u, frame.at(8u));
    release_block(game, word(game, frame.at(0xCu)));
    const u32 kind_name = word(game, 0x08CDD8E4u + kind * 4u);
    gt_libc_snprintf(game, text, 0x20u, 0x08CA19D4u, kind_name, name, 0x08C8A5F8u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_08BC0808(game, self + 0x3Cu, second_option, text, first_option, 0x10u, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));
}

GT_FUNCTION(0x08911D80u, func_08911D80, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    func_08911B80(game, word(game, self), a1, a2, a3);
}

// Calls 0x08911D88 with the caller's arguments. Then, when the word at a1 is set and the word at +4 of a2 is set, tail-calls the
// object's virtual slot 3 (+0xC) with the object, 0, 0 and that word as a3. Otherwise returns the call's v0 (0 when the a2 word is clear).
GT_FUNCTION(0x08911ED8u, func_08911ED8, Void, (Game &game, u32 object, u32 slot, u32 context)) {
    u32 target = 0u;
    u32 receiver = 0u;
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        func_08911D88(game, object, slot);
        receiver = word(game, slot);
        if (receiver == 0u) return;
        value = word(game, context + 4u);
        if (value == 0u) return;
        const u32 table = word(game, receiver);
        target = word(game, table + 0xCu);
    }
    if (target != 0u) call_address(game, target, {receiver, 0u, 0u, value});
}

// func_08912A10(self = a0): constructor. func_08B28DCC(self), the flag bytes / words, four func_08AB9284 rows at
// +0x44 / +0x68 / +0x8C / +0xB0, five func_0891156C blocks at +0x120 / +0x138 / +0x150 / +0x168 / +0x180 (f12 = 0),
// 1.0f at +0x114 / +0x118 / +0x1A8 / +0x7B0, sixteen zeroed 0x40-byte rows at +0x800 and +0x11C cleared. v0 = 0.
GT_FUNCTION(0x08912A10u, func_08912A10, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);

    func_08B28DCC(game, self);
    put8(game, self + 0x2Eu, 0xFFu);
    put8(game, self + 0x28u, 0u);
    put8(game, self + 0x2Bu, 0u);
    put8(game, self + 0x29u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Du, 0u);
    put8(game, self + 0x2Fu, 0u);
    put8(game, self + 0x30u, 0u);
    put8(game, self + 0x31u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    func_08AB9284(game, self + 0x44u);
    func_08AB9284(game, self + 0x68u);
    func_08AB9284(game, self + 0x8Cu);
    func_08AB9284(game, self + 0xB0u);

    for (u32 offset = 0xD4u; offset <= 0x110u; offset += 4u) put(game, self + offset, 0u);
    put_float(game, self + 0x114u, 1.0f);
    put_float(game, self + 0x118u, 1.0f);
    func_0891156C(game, self + 0x120u, 0.0f);
    func_0891156C(game, self + 0x138u, 0.0f);
    func_0891156C(game, self + 0x150u, 0.0f);
    func_0891156C(game, self + 0x168u, 0.0f);
    func_0891156C(game, self + 0x180u, 0.0f);
    put_float(game, self + 0x1A8u, 1.0f);
    put(game, self + 0x198u, 0u);
    put(game, self + 0x19Cu, 0u);
    put(game, self + 0x1A0u, 0u);
    put(game, self + 0x1A4u, 0u);
    put8(game, self + 0x1ACu, 0u);
    // The original spins a two-decrement delay loop (0x08912B28) here; it has no side effect.

    put_float(game, self + 0x7B0u, 1.0f);
    for (u32 offset = 0x7B4u; offset <= 0x7F8u; offset += 4u) put(game, self + offset, 0u);
    for (u32 block = 0u; block != 4u; ++block) {
        const u32 base = self + 0x800u + block * 0x40u;
        for (u32 offset = 0u; offset <= 0x34u; offset += 4u) put(game, base + offset, 0u);
    }
    put(game, self + 0x11Cu, 0u);
    return 0u;
}

// --- 0x08912C0C ---
// a0 = object: constructor. Initialises the base through 0x08B28DCC, clears 0x28..0x40 and 0xD4..0x110, four
// sub-objects through 0x08AB9284 (+0x44, +0x68, +0x8C, +0xB0), five through 0x0891156C (+0x120, +0x138, +0x150,
// +0x168, +0x180) with f12 = 0 and 1.0f at +0x114/+0x118/+0x1A8, then clears the table at +0x7B0 and +0x800 (four
// passes of 0x40 bytes). v0 = 0.
GT_FUNCTION(0x08912C0Cu, func_08912C0C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_08B28DCC(game, self);
    put8(game, self + 0x2Eu, 0xFFFFFFFFu);
    put8(game, self + 0x28u, 0u);
    put8(game, self + 0x2Bu, 0u);
    put8(game, self + 0x29u, 0u);
    put8(game, self + 0x2Cu, 0u);
    put8(game, self + 0x2Du, 0u);
    put8(game, self + 0x2Fu, 0u);
    put8(game, self + 0x30u, 0u);
    put8(game, self + 0x31u, 0u);
    put(game, self + 0x34u, 0u);
    put(game, self + 0x38u, 0u);
    put(game, self + 0x3Cu, 0u);
    func_08AB9284(game, self + 0x44u);
    put(game, self + 0x40u, 0u);
    func_08AB9284(game, self + 0x68u);
    func_08AB9284(game, self + 0x8Cu);
    func_08AB9284(game, self + 0xB0u);
    for (u32 offset = 0xD4u; offset <= 0x110u; offset += 4u) put(game, self + offset, 0u);
    put_float(game, self + 0x114u, 1.0f);
    func_0891156C(game, self + 0x120u, 0.0f);
    put_float(game, self + 0x118u, 1.0f);
    func_0891156C(game, self + 0x138u, 0.0f);
    func_0891156C(game, self + 0x150u, 0.0f);
    func_0891156C(game, self + 0x168u, 0.0f);
    func_0891156C(game, self + 0x180u, 0.0f);
    put_float(game, self + 0x1A8u, 1.0f);
    put(game, self + 0x198u, 0u);
    put(game, self + 0x19Cu, 0u);
    put(game, self + 0x1A0u, 0u);
    put(game, self + 0x1A4u, 0u);
    put8(game, self + 0x1ACu, 0u);
    u32 counter = 0x7Fu;
    for (;;) {
        const bool again = counter != 0u;
        counter -= 1u;
        if (!again) break;
    }
    put_float(game, self + 0x7B0u, 1.0f);
    put(game, self + 0x7B4u, 0u);
    put(game, self + 0x7BCu, 0u);
    put(game, self + 0x7B8u, 0u);
    put(game, self + 0x7C0u, 0u);
    put(game, self + 0x7C8u, 0u);
    put(game, self + 0x7C4u, 0u);
    put(game, self + 0x7CCu, 0u);
    put(game, self + 0x7D4u, 0u);
    put(game, self + 0x7D0u, 0u);
    put(game, self + 0x7D8u, 0u);
    put(game, self + 0x7E0u, 0u);
    put(game, self + 0x7DCu, 0u);
    put(game, self + 0x7E4u, 0u);
    put(game, self + 0x7ECu, 0u);
    put(game, self + 0x7E8u, 0u);
    put(game, self + 0x7F0u, 0u);
    put(game, self + 0x7F8u, 0u);
    put(game, self + 0x7F4u, 0u);
    u32 table = self + 0x800u;
    for (u32 passes = 4u; passes != 0u; passes -= 1u, table += 0x40u) {
        put(game, table, 0u);
        put(game, table + 0x04u, 0u);
        put(game, table + 0x08u, 0u);
        put(game, table + 0x10u, 0u);
        put(game, table + 0x14u, 0u);
        put(game, table + 0x20u, 0u);
        put(game, table + 0x24u, 0u);
        put(game, table + 0x0Cu, 0u);
        put(game, table + 0x18u, 0u);
        put(game, table + 0x1Cu, 0u);
        put(game, table + 0x28u, 0u);
        put(game, table + 0x2Cu, 0u);
        put(game, table + 0x30u, 0u);
        put(game, table + 0x34u, 0u);
    }
    put(game, self + 0x11Cu, 0u);
}

// func_08912E08(holder *out): make_with_static — a 2304-byte object (func_08912C0C), static 0x08D76A10
// (vtable 0x08CC5810).
GT_FUNCTION(0x08912E08u, func_08912E08, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 out = a0;
        const u32 object = static_cast<u32>(func_08B62344(game, 2304u));
        (void)func_08912C0C(game, object + 0u);
        put(game, out, object);
        if (u8_at(game, 0x08D76A08u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D76A08u)) != 0u) {
            put(game, 0x08D76A10u, 0x08CC5810u);
            (void)func_08B64494(game, 0x08D76A08u);
        }
        put(game, out + 4u, 0x08D76A10u);
    }
}

GT_FUNCTION(0x08912EA4u, func_08912EA4, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    // The asm's `lui $v0` leaves v0 = 0x08D70000 (high half of the slot 0x08D76A10, whose low half is positive),
    // so v0 on the guard-set exit is 0x08D70000, not the 0x08D70000 raw immediate the other singletons use.
    {
        u32 self = a0;
        const u32 obj = static_cast<u32>(func_08B62344(game, 0x0900u));
        func_08912C0C(game, obj);
        put(game, self, obj);
        result = 0x08D70000u;
        if (s8_at(game, 0x08D76A08u) == 0) {
            answer = static_cast<u32>(func_08B6441C(game, 0x08D76A08u)); result = answer;
            if (answer != 0u) {
                put(game, 0x08D76A10u, 0x08CC5810u);
                result = static_cast<u32>(func_08B64494(game, 0x08D76A08u));
            }
        }
        put(game, self + 4u, 0x08D76A10u);
    }
    return result;
}

// Teardown of `object` under the heap lock. Only when the byte at +0x28 is set: clears it and every counted link pair at
// +0xD4..+0x110 and in the four 0x40-byte slots at +0x800, releasing each old link. Ends by unlocking.
GT_FUNCTION(0x08912F40u, func_08912F40, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    gt_libc_page_heap_heap_lock(game, object);
    if (u8_at(game, object + 0x28u) != 0u) {
        // Each step clears the pair (+n, +n+4) and releases the old link that sat in the second word.
        const u32 first = word(game, object + 0xD8u);
        put8(game, object + 0x28u, 0u);
        put(game, object + 0xD4u, 0u);
        put(game, object + 0xD8u, 0u);
        release_block(game, first);
        for (u32 offset = 0xDCu; offset <= 0x10Cu; offset += 8u) {
            const u32 link = word(game, object + offset + 4u);
            put(game, object + offset, 0u);
            put(game, object + offset + 4u, 0u);
            release_block(game, link);
        }
        for (u32 index = 0u; index != 4u; ++index) {
            const u32 slot = object + 0x800u + index * 0x40u;
            const u32 head = word(game, slot + 0x34u);
            put(game, slot + 0x30u, 0u);
            put(game, slot + 0x34u, 0u);
            release_block(game, head);
            for (u32 part = 0u; part != 3u; ++part) {
                const u32 entry = slot + part * 0x10u;
                const u32 link = word(game, entry + 0xCu);
                put(game, entry, 0u);
                put(game, entry + 4u, 0u);
                put(game, entry + 8u, 0u);
                put(game, entry + 0xCu, 0u);
                release_block(game, link);
            }
        }
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, object));
}

GT_FUNCTION(0x08913524u, func_08913524, Word, (Game &game, u32 self)) {
    return func_08912F40(game, word(game, self + 0x00000000u));
}

// 0x0891352C (a0 = this): 0x08B344E0(this), 0x08912F40(this), 0x08AB93B4(this + 0xB0), the byte at this + 0x29 cleared and
// 0x08B3457C(this) finishing.
GT_FUNCTION(0x0891352Cu, func_0891352C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        gt_libc_page_heap_heap_lock(game, self);
        func_08912F40(game, self);
        func_08AB93B4(game, self + 0xB0u);
        put8(game, self + 0x29u, 0u);
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

GT_FUNCTION(0x08913568u, func_08913568, Word, (Game &game, u32 self)) {
    return func_0891352C(game, word(game, self + 0x00000000u));
}

} // namespace gt::game
