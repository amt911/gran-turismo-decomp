// Functions from 08908000 on, in address order.
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Clips three parameter intervals against each other. For k = 0..2, with x = a1[k], d = a1[k+3], lo = a0[k] and hi = a0[k+3]:
// when |d| < 1e-5 the interval is empty and the function returns 0 if x < lo or hi < x; otherwise the bounds (hi - x) / d and
// (lo - x) / d (smaller first) narrow the running range [best_lo, best_hi] (starting at -FLT_MAX..FLT_MAX). An empty
// running range returns 0; otherwise it is written to a2 (lower) and a3 (upper) and the function returns 1. v1 is left at 3.
GT_FUNCTION(0x08908260u, func_08908260, Word, (Game &game, u32 lo_base, u32 x_base, u32 out_lo, u32 out_hi)) {
    const float epsilon = std::bit_cast<float>(0x3727C5ACu);
    float best_lo = std::bit_cast<float>(0xFF7FFFFFu);
    float best_hi = std::bit_cast<float>(0x7F7FFFFFu);
    for (u32 k = 0; k < 3u; ++k) {
        const float x = float_at(game, x_base + 4u * k);
        const float d = float_at(game, x_base + 4u * k + 0xCu);
        const float lo = float_at(game, lo_base + 4u * k);
        const float hi = float_at(game, lo_base + 4u * k + 0xCu);
        const float magnitude = d < 0.0f ? -d : d;
        if (magnitude < epsilon) {
            if (x < lo || hi < x) {
                return 0u;
            }
        }
        const float a = (hi - x) / d;
        const float b = (lo - x) / d;
        const float first = a < b ? a : b;
        const float second = a < b ? b : a;
        if (best_lo < first) best_lo = first;
        if (second < best_hi) best_hi = second;
        if (best_hi < best_lo) {
            return 0u;
        }
    }
    put_float(game, out_lo, best_lo);
    put_float(game, out_hi, best_hi);
    return 1u;
}

// func_08AF6D14 with other constants:
GT_FUNCTION(0x08908DB8u, func_08908DB8, Word, (Game &game, u32 a0)) {
    return word(game, a0) + 0xBCB0AFD0u == 0u ? 1u : 0u;
}

// The vertex furthest along a direction (or against it) among those a list indexes, or 0.
GT_FUNCTION(0x08908E4Cu, func_08908E4C, Word, (Game &game, u32 self, u32 direction, u32 a2)) {
    const bool against = (a2 & 0xFFu) != 0u;
    const s32 count = static_cast<s32>(u16_at(game, self + 0x4u));
    u32 best = 0u;
    if (count > 0) {
        u32 element = word(game, self + 0x24u);
        const u32 vertices = word(game, self + 0x1Cu);
        const float z = float_at(game, direction + 0x8u);
        const float x = float_at(game, direction + 0x0u);
        const float y = float_at(game, direction + 0x4u);
        float furthest = -100.0f;
        for (s32 index = 0; index != count; ++index) {
            const u32 vertex = vertices + (static_cast<u32>(u16_at(game, element)) << 4);
            element += 0x10u;
            const float along_x = hot::psp_mul(float_at(game, vertex), x);
            const float along_y = hot::psp_mul(float_at(game, vertex + 0x4u), y);
            const float along_z = hot::psp_mul(float_at(game, vertex + 0x8u), z);
            const float distance = hot::psp_mul(against ? -1.0f : 1.0f, (along_x + along_y) + along_z);
            if (furthest < distance) {
                furthest = distance;
                best = vertex;
            }
        }
    }
    return best;
}

GT_FUNCTION(0x08908EF0u, func_08908EF0, Void, (Game &game, u32 a0, u32 a1)) {
    func_08BD5B0C(game, a1, (a0 + 0xCu));
}

GT_FUNCTION(0x08908F00u, func_08908F00, Void, (Game &game, u32 self, u32 target)) {
    {
        Frame frame(game, 0x10u);
        func_08BD5AF4(game, target, self + 0x1Cu);
        func_08BD5B6C(game, target, self + 0x20u, u16_at(game, self + 2u));
    }
    func_08BD5C04(game, target, self + 0x24u, u16_at(game, self + 4u));
}

GT_FUNCTION(0x08909038u, func_08909038, Word, (Game &game, u32 mesh, u32 point, u32 a2)) {
    constexpr float kFloatMax = 3.4028234663852886e38f;
    const Frame original_frame(game, 0x40u);
    const float sign = (a2 & 0xFFu) != 0u ? 1.0f : -1.0f;

    u32 best = 0u;
    float best_distance = kFloatMax;
    u32 count = u16_at(game, mesh + 4u);
    for (u32 i = 0u; i < count; ++i) {
        const u32 face = word(game, mesh + 0x24u) + i * 16u;
        const u32 plane = word(game, mesh + 0x1Cu) + u16_at(game, face) * 16u;
        float side = hot::psp_mul(float_at(game, plane), float_at(game, point));
        side = side + hot::psp_mul(float_at(game, plane + 4u), float_at(game, point + 4u));
        side = side + hot::psp_mul(float_at(game, plane + 8u), float_at(game, point + 8u));
        side = side + float_at(game, plane + 0xCu);
        side = hot::psp_mul(sign, side);
        if (!(0.0f < side)) continue;
        const float distance = func_08908DD0(game, face, point);
        count = u16_at(game, mesh + 4u);  // read again after each call
        if (distance < best_distance) {
            best_distance = distance;
            best = plane;
        }
    }
    return best;
}

// 0x08909520 (a0 = table holder, a1 = key): 0x08909468() answers a best match directly (its nonzero v0 is the
// answer and the flag byte is 1). Otherwise the array at +0x14 (count words at +0x10, entries 0x40 bytes) is scanned:
// each entry goes to 0x08908F70(entry, a1), whose v1 is the score compared as a float against 0x7F7FFFFF and then
// against the best so far; the entry with the lowest score is v0 (0 if none compared lower). v1 is the byte flag read
// back out of the frame word the asm stores it in.
GT_FUNCTION(0x08909520u, func_08909520, DoubleWord, (Game &game, u32 self, u32 key)) {
    Frame frame(game, 0x60u);
    const u32 first = func_08909468(game, self, key);
    u32 flag = 1u;
    u32 answer = first;
    if (first == 0u) {
        flag = 0u;
        if (static_cast<s32>(word(game, self + 0x10u)) > 0) {
            float best = std::bit_cast<float>(0x7F7FFFFFu);
            u32 best_entry = 0u;
            u32 index = 0u;
            for (;;) {
                const u32 entry = word(game, self + 0x14u) + (index << 6u);
                const u64 score = func_08908F70(game, entry, key);
                put(game, frame.at(0x14u), static_cast<u32>(score >> 32));
                index += 1u;
                const float value = float_at(game, frame.at(0x14u));
                put(game, frame.at(0x10u), static_cast<u32>(score));
                const bool lower = value < best;
                put(game, frame.at(0x20u), static_cast<u32>(score));
                put(game, frame.at(0x24u), static_cast<u32>(score >> 32));
                if (lower) {
                    best = value;
                    best_entry = entry;
                }
                if (static_cast<s32>(index) >= static_cast<s32>(word(game, self + 0x10u))) break;
            }
            answer = best_entry;
        }
    }
    put8(game, frame.at(4u), flag);
    return pair(answer, word(game, frame.at(4u)));
}

// 0x08909628 (a0 = the object; v0 = 1 when the kind at +0xC is 3 or 4, else 0): the object's word +4 is set to 1 and its byte +0x15 cleared; a kind
// below 7 selects one of the jump table's handlers at 0x08C8A578, whose cases touch the byte +1, the byte +0x14, the byte +0x15 and the word +4. A
// kind of 3 or 4 with a non-zero word +0x10 then sets the byte +0x15 and the word +4 to 1.
GT_FUNCTION(0x08909628u, func_08909628, Word, (Game &game, u32 object)) {
    const u32 kind = word(game, object + 0xCu);
    put(game, object + 0x4u, 0x1u);
    put8(game, object + 0x15u, 0u);
    if (kind < 0x7u) {
        switch (kind) {
        case 0x1u:
            put8(game, object + 0x1u, 0u);
            break;
        case 0x2u:
            put8(game, object + 0x1u, 0x1u);
            break;
        case 0x3u:
        case 0x6u:
            put8(game, object + 0x14u, 0x1u);
            put(game, object + 0x4u, 0x2u);
            break;
        case 0x4u:
            put(game, object + 0x4u, 0x2u);
            put8(game, object + 0x14u, 0u);
            break;
        case 0x5u:
            put8(game, object + 0x14u, 0x1u);
            put8(game, object + 0x15u, 0x1u);
            put(game, object + 0x4u, 0x1u);
            break;
        default:
            break;
        }
    }
    if (kind - 0x3u >= 0x2u) {
        return 0u;
    }
    if (word(game, object + 0x10u) != 0u) {
        put8(game, object + 0x15u, 0x1u);
        put(game, object + 0x4u, 0x1u);
    }
    return 0x1u;
}

// func_0890974C with other constants:
GT_FUNCTION(0x089096D8u, func_089096D8, Void, (Game &game, u32 self)) {
    put(game, self + 8u, 0x3D051EB8u);
    put(game, self + 12u, 3u);
    put(game, self + 24u, 0x3F800000u);
    put8(game, self + 20u, 1u);
    put(game, self + 28u, 1920u);
    put(game, self + 32u, 1080u);
    put(game, self + 36u, 0xBF000000u);
    put(game, self + 40u, 0x3E619B91u);
    put8(game, self + 44u, 0u);
    put8(game, self, 0u);
    put8(game, self + 1u, 0u);
    put(game, self + 4u, 1u);
    put(game, self + 16u, 0u);
    put8(game, self + 21u, 0u);
    func_08909628(game, self);
}

// func_0890974C(this): the record at this takes its start values (floats 0.03, 1.0, -0.5, 0.2199, ints 3, 1920, 1080, flags).
GT_FUNCTION(0x0890974Cu, func_0890974C, Void, (Game &game, u32 self)) {
    put(game, self + 8u, 0x3D051EB8u);
    put(game, self + 12u, 3u);
    put(game, self + 24u, 0x3F800000u);
    put8(game, self + 20u, 1u);
    put(game, self + 28u, 1920u);
    put(game, self + 32u, 1080u);
    put(game, self + 36u, 0xBF000000u);
    put(game, self + 40u, 0x3E619B91u);
    put8(game, self + 44u, 0u);
    put8(game, self, 0u);
    put8(game, self + 1u, 0u);
    put(game, self + 4u, 1u);
    put(game, self + 16u, 0u);
    put8(game, self + 21u, 0u);
    func_08909628(game, self);
}

// 1, or the word at +4 when the object is on and byte +0x15 is clear.
GT_FUNCTION(0x089097C0u, func_089097C0, Word, (Game &game, u32 self)) {
    u32 result = 1u;
    if (u8_at(game, self) != 0u && u8_at(game, self + 0x15u) == 0u) result = word(game, self + 4u);
    return result;
}

// A byte of the object, or whether its flag byte equals "a1 is zero".
GT_FUNCTION(0x089097F0u, func_089097F0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 wanted = a1 == 0u ? 1u : 0u;
    if (static_cast<s32>(word(game, self + 0x4u)) < 2) {
        return u8_at(game, self + 0x1u);
    }
    return (wanted ^ u8_at(game, self + 0x14u)) == 0u ? 1u : 0u;
}

// Toggles the byte at a0+1 while the word at a0+0xC is zero.
GT_FUNCTION(0x08909818u, func_08909818, Word, (Game &game, u32 self)) {
    const u32 busy = word(game, self + 0xCu);
    if (busy != 0u) return busy;
    const u32 value = (u8_at(game, self + 1u) ^ 1u) != 0u ? 1u : 0u;
    put8(game, self + 1u, static_cast<u8>(value));
    return value;
}

// Value of a linear ramp at a frame.
GT_FUNCTION(0x0890983Cu, func_0890983C, Float, (Game &game, u32 self, u32 frame)) {
    u32 answer = 0u;
    float value = 0.0f;
    answer = u8_at(game, self);
    if (answer != 0u) {
        const s32 count = static_cast<s32>(word(game, self + 0x4u));
        const u32 last = static_cast<u32>(count) - 1u;
        const float span = static_cast<float>(static_cast<s32>(last));
        if (count < 2) {
            const u32 rising = u8_at(game, self + 0x1u);
            const float amplitude = float_at(game, self + 0x8u);
            value = hot::psp_mul(rising != 0u ? -1.0f : 1.0f, amplitude);
        } else {
            const u32 forward = u8_at(game, self + 0x14u);
            const float amplitude = float_at(game, self + 0x8u);
            const u32 position = forward == 0u ? last - frame : frame;
            const u32 twice = (position << 1) - last;
            value = hot::psp_mul(amplitude, static_cast<float>(static_cast<s32>(twice))) / span;
        }
    }
    return value;
}

// func_089098B8(this, x): func_08AF128C(child, x) for the children this[1] and (when set) this[2]; for this[3], when set, as the tail call.
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): this[2] set (the second call); this[3] null (returns
// 0).
GT_FUNCTION(0x089098B8u, func_089098B8, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        func_08AF128C(game, word(game, self + 4u), x);
        const u32 second = word(game, self + 8u);
        if (second != 0u) func_08AF128C(game, second, x);
    }
    const u32 third = word(game, self + 12u);
    if (third != 0u) func_08AF128C(game, third, x);
}

GT_FUNCTION(0x08909998u, func_08909998, Void, (Game &game, u32 self, u32 a1)) {
    func_08AF2654(game, word(game, self), a1);
}

// func_089099A0(this) -> the u16 that this->ptr10 points to, or 0.
GT_FUNCTION(0x089099A0u, func_089099A0, Word, (Game &game, u32 a0)) {
    const u32 p = word(game, a0 + 0x10u);
    return p != 0u ? u16_at(game, p) : 0u;
}

GT_FUNCTION(0x089099ECu, func_089099EC, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, 0u);
    return func_089099B8(game, a0, a1);
}

GT_FUNCTION(0x089099F4u, func_089099F4, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0, 0u);
    func_089099B8(game, a0, a1);
}

GT_FUNCTION(0x08909A28u, func_08909A28, Word, (Game &game, u32 a0)) {
    const u32 p = word(game, a0 + 0x10u);
    return p != 0u ? p + 0x2u : 0u;
}

// func_08909A38(this) -> the address after the u16-counted array at this->ptr10 (count, then count
// halves), or NULL; func_08909A28(this) -> the array's first element (ptr10 + 2), or NULL.
GT_FUNCTION(0x08909A38u, func_08909A38, Word, (Game &game, u32 a0)) {
    const u32 p = word(game, a0 + 0x10u);
    return p != 0u ? p + (u16_at(game, p) << 1) + 0x2u : 0u;
}

// 0x08909AF0 (a1 = three floats): tail call func_08909A5C with them in $f12-$f14.
GT_FUNCTION(0x08909AF0u, func_08909AF0, Void, (Game &game, u32 a0, u32 floats)) {
    const float next_f0 = float_at(game, floats);
    const float next_f1 = float_at(game, floats + 4u);
    const float next_f2 = float_at(game, floats + 8u);
    func_08909A5C(game, a0, next_f0, next_f1, next_f2);
}

// func_08909B00(this, x) -> func_08909AF0(this, func_08AF26F0(x)).
GT_FUNCTION(0x08909B00u, func_08909B00, Void, (Game &game, u32 self, u32 a1)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        value = func_08AF26F0(game, a1);
    }
      // the tail call leaves it in v0
    func_08909AF0(game, self, value);
}

// func_08938EF0 with other constants:
GT_FUNCTION(0x08909C74u, func_08909C74, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 52u);
    const u32 next_a1 = a1 << (4);
    return answer + (next_a1);
}

// 0x08909C84 (a0 = object): v0 = (0x08909B60(a0) - word at +0x34) >> 4, logical — the number of 16-byte entries between two pointers.
GT_FUNCTION(0x08909C84u, func_08909C84, Word, (Game &game, u32 self, float f0, float f1, float f2)) {
    Frame frame(game, 0x10u);
    return (func_08909B60(game, self, f0, f1, f2) - word(game, self + 0x34u)) >> 4;
}

// func_08909CB4(header = a0): rebases the pointers of a block that was built at another address. delta = header - header[4]; header[4] = header; header[0x14] += delta (the table of count = (h[0x10] as u16) * (h[0x12] as u16) entries, signed count above zero);
// every non-zero table entry gets + delta and is the head of a zero-terminated chain of words that each get + delta too; then header[0x34] += delta and header[0x30] entries of 16 bytes each starting there have their first word += delta. v0 = the last value stored.
// Branches the routes do not take (checked against the asm by hand): a product <= 0 (no table), a zero table entry, an empty chain and a header[0x30] of zero; every compared case had a table with non-empty chains.
GT_FUNCTION(0x08909CB4u, func_08909CB4, Void, (Game &game, u32 header)) {
    u32 t1 = u16_at(game, header + 0x10u);
    u32 t0 = u16_at(game, header + 0x12u);
    const u32 old_base = word(game, header + 4u);
    u32 table = word(game, header + 0x14u);
    put(game, header + 4u, header);
    const u32 delta = header - old_base;
    table = delta + table;
    const u32 product = t1 * t0;
    put(game, header + 0x14u, table);  // the delay slot of the bgtz
    u32 v0;
    if (signed_of(product) > 0) {
        u32 index = 0u;
        for (;;) {
            const u32 entry = table + (index << 2);
            v0 = word(game, entry);
            if (v0 != 0u) {
                u32 chain = delta + v0;
                put(game, entry, chain);
                v0 = word(game, chain);
                if (v0 != 0u) {
                    do {
                        put(game, chain, delta + v0);
                        chain += 4u;
                        v0 = word(game, chain);
                    } while (v0 != 0u);
                }
                t1 = u16_at(game, header + 0x10u);
                t0 = u16_at(game, header + 0x12u);
            }
            ++index;
            if (!(signed_of(index) < signed_of(t0 * t1))) break;
            table = word(game, header + 0x14u);  // the delay slot of the bnel
        }
    }
    v0 = word(game, header + 0x34u);
    const u32 entries = word(game, header + 0x30u);
    v0 = delta + v0;
    put(game, header + 0x34u, v0);
    if (entries == 0u) {
        return;
    }
    u32 cursor = v0;
    for (u32 i = 1u;; ++i) {
        v0 = delta + word(game, cursor);
        put(game, cursor, v0);
        cursor += 0x10u;
        if (entries == i) break;
    }
}

GT_FUNCTION(0x0890AE5Cu, func_0890AE5C, Void, (Game &game, u32 a0)) {
    put(game, 0x08CE9F68u, a0);
}

// 0x0890AE68 (a0 = a word stored in the opposite byte order): v0 = 1 when its byteswap equals 0x08B29E88(0), else 0.
GT_FUNCTION(0x0890AE68u, func_0890AE68, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 stored = word(game, a0);
    const u32 answer = gt_game_crc32(game, 0u, a1, a2);
    return (__builtin_bswap32(stored) ^ answer) < 1u ? 1u : 0u;
}

GT_FUNCTION(0x0890AE9Cu, func_0890AE9C, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEA4u, func_0890AEA4, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEACu, func_0890AEAC, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEB4u, func_0890AEB4, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEBCu, func_0890AEBC, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEC4u, func_0890AEC4, Void, (Game &)) {
}

GT_FUNCTION(0x0890AECCu, func_0890AECC, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0u); result = answer;
    put8(game, answer + 4u, static_cast<u8>(a1));
    return result;
}

GT_FUNCTION(0x0890AED8u, func_0890AED8, Void, (Game &)) {
}

// func_0887C9D0 with other constants:
GT_FUNCTION(0x0890AEE0u, func_0890AEE0, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x0890AEF0u, func_0890AEF0, Void, (Game &)) {
}

GT_FUNCTION(0x0890AEF8u, func_0890AEF8, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF00u, func_0890AF00, Void, (Game &)) {
}

// func_08886FE8 with other constants:
GT_FUNCTION(0x0890AF08u, func_0890AF08, Void, (Game &game, u32, u32 a1)) {
    constexpr u32 kOne = 0x3F800000u;
    put(game, a1 + 0x8u, kOne);
    put(game, a1, kOne);
    put(game, a1 + 0x4u, kOne);
}

// func_0890AF20(-, vec3 *out): *out = {1, 1, 1}.
GT_FUNCTION(0x0890AF20u, func_0890AF20, Void, (Game &game, u32, u32 a1)) {
    constexpr u32 kOne = 0x3F800000u;
    put(game, a1 + 0x8u, kOne);
    put(game, a1, kOne);
    put(game, a1 + 0x4u, kOne);
}

GT_FUNCTION(0x0890AF38u, func_0890AF38, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF40u, func_0890AF40, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AF48u, func_0890AF48, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF50u, func_0890AF50, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF58u, func_0890AF58, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF60u, func_0890AF60, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF68u, func_0890AF68, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF70u, func_0890AF70, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF78u, func_0890AF78, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF80u, func_0890AF80, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AF88u, func_0890AF88, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AF90u, func_0890AF90, Void, (Game &)) {
}

GT_FUNCTION(0x0890AF98u, func_0890AF98, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFA0u, func_0890AFA0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFA8u, func_0890AFA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFB0u, func_0890AFB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890AFB8u, func_0890AFB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0890B004u, func_0890B004, Void, (Game &)) {
}

GT_FUNCTION(0x0890B00Cu, func_0890B00C, Void, (Game &)) {
}

GT_FUNCTION(0x0890B06Cu, func_0890B06C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    constexpr u32 kTable = 0x08CDD7E8u;
    constexpr u32 kEnd = kTable + 8u;
    put(game, frame.at(0x0u), a0);
    const u32 found = func_08BDA464(game, kTable, kEnd, frame.at(0x0u));
    return found != kEnd ? word(game, found + 4u) : 0xFFFFFFFFu;
}

GT_FUNCTION(0x0890B3D0u, func_0890B3D0, Void, (Game &game, u32 self)) {
    put8(game, self + 228u, 0u);
}

GT_FUNCTION(0x0890B3D8u, func_0890B3D8, Void, (Game &game, u32 self)) {
    put(game, self + 92u, 0u);
}

// 0x0890B428: address of element `index` (a1) of the 12-byte records at self + 0x44, or 0 when the signed index is
// not below the count at self + 0x5C.
GT_FUNCTION(0x0890B428u, func_0890B428, Word, (Game &game, u32 self, s32 index)) {
    u32 address = 0u;
    if (index < static_cast<s32>(word(game, self + 0x5Cu)))
        address = self + static_cast<u32>(index) * 12u + 0x44u;
    return address;
}

// 0x0890B454 (a0 = table, a1 = index): looked up entry's byte +8 (0x0890B428(a0, a1) gives it, 0 when out of range); 0 when null.
GT_FUNCTION(0x0890B454u, func_0890B454, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 found = func_0890B428(game, a0, a1);
    u32 value = 0u;
    if (found != 0u) value = u8_at(game, found + 8u);
    return value;
}

// Whether any of the 12-byte entries has its flag set.
GT_FUNCTION(0x0890B480u, func_0890B480, Word, (Game &game, u32 self)) {
    const s32 count = static_cast<s32>(word(game, self + 0x5Cu));
    u32 found = 0u;
    for (s32 i = 0; i < count; ++i) {
        if (u8_at(game, self + 0x4Cu + static_cast<u32>(i) * 0xCu) != 0u) {
            found = 1u;
            break;
        }
    }
    return found;
}

// func_089BD668 with other constants:
GT_FUNCTION(0x0890B4C8u, func_0890B4C8, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 found = func_0890B428(game, a0, a1);
    return found != 0u ? word(game, found + 0x0u) : 0u;
}

GT_FUNCTION(0x0890B4F4u, func_0890B4F4, Void, (Game &)) {
}

GT_FUNCTION(0x0890B4FCu, func_0890B4FC, Void, (Game &)) {
}

// func_08805510 with other constants:
GT_FUNCTION(0x0890B504u, func_0890B504, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08BDAE2C(game, 0x08CE9F74u, 0x08CA1738u);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08BDAEAC(game, 0x08CE9F74u);
    return 0xFFFFu;
}

// func_0890B56C(this): func_08AF1490 on the members at +0x20, +0x10 and +0x28.
GT_FUNCTION(0x0890B56Cu, func_0890B56C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AF1490(game, word(game, self + 0x20u));
        (void)func_08AF1490(game, word(game, self + 0x10u));
    }
    func_08AF1490(game, word(game, self + 0x28u));
}

// func_0890B5A0(this): func_0890B56C(this), then func_0890B3D8(this) (tail call).
GT_FUNCTION(0x0890B5A0u, func_0890B5A0, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0890B56C(game, a0);
    }
    func_0890B3D8(game, a0);
}

// Passes one of two members on, by the selector (0 or 5).
GT_FUNCTION(0x0890B5C8u, func_0890B5C8, Void, (Game &game, u32 self, u32 selector)) {
    if (selector == 0u) {
        func_08AF1490(game, word(game, self + 0x20u));
    } else if (selector == 5u) {
        func_08AF1490(game, word(game, self + 0x28u));
    }
}

// func_0890B5F0(this): func_08AF1DF0 on the members at +0x20, +0x10 and +0x28, then func_08AF2D20 on
// the one at +0x0.
GT_FUNCTION(0x0890B5F0u, func_0890B5F0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        for (const u32 member : {0x20u, 0x10u, 0x28u}) (void)func_08AF1DF0(game, word(game, self + member));
    }
    func_08AF2D20(game, word(game, self));
}

// 0x0890BCA8 (a0 = self, a1 = argument): copies the 0x30 bytes at frame+0x40 down to frame+0 (the last word from frame+0x70 to frame+0x30),
// after 0x08AF4DF4 filled frame+0x40; then 0x0890B92C on (self, frame, 0, 0).
GT_FUNCTION(0x0890BCA8u, func_0890BCA8, Word, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x90u);
    func_08AF4DF4(game, frame.at(0x40u), argument_value, 0u);
    u32 src = frame.at(0x40u);
    u32 dst = frame.at(0u);
    const u32 end = frame.at(0x70u);
    do {
        for (u32 k = 0u; k < 16u; k += 4u) put(game, dst + k, word(game, src + k));
        src += 0x10u;
        dst += 0x10u;
    } while (src != end);
    put(game, dst, word(game, src));
    return func_0890B92C(game, self, frame.at(0u), 0u);
}

} // namespace gt::game
