// Functions from 088C4000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_088C4754(this, other): pairs two cars' states (+0x2C) — func_088C38AC, func_088C3D5C and, when only
// this one qualifies (func_088BBB98), func_088C41AC — then by their counts (func_088DA1C8 of +0xC/+0x10)
// func_088C3858 and, one apart, the other's +0x10 byte and func_088C3808's value into this's +0x24 record.
GT_FUNCTION(0x088C4754u, func_088C4754, Void, (Game &game, u32 self, u32 other)) {
    Frame frame(game, 0x20u);
    (void)func_088C38AC(game, word(game, self + 44u), word(game, other + 44u), word(game, self + 36u));
    const u32 qualifies = func_088BBB98(game, self);
    (void)func_088C3D5C(game, word(game, self + 44u), word(game, other + 44u), word(game, other + 16u), qualifies, word(game, self + 36u));
    if (qualifies != 0u && func_088BBB98(game, other) == 0u)
        (void)func_088C41AC(game, word(game, self + 44u), word(game, other + 44u), word(game, other + 16u), qualifies, word(game, self + 36u));
    const u32 mine = func_088DA1C8(game, word(game, self + 12u), word(game, self + 16u));
    const u32 theirs = func_088DA1C8(game, word(game, other + 12u), word(game, other + 16u));
    if (static_cast<s32>(theirs + 1u) < static_cast<s32>(mine + 1u))
        (void)func_088C3858(game, self, other);
    if (func_088DA1C8(game, word(game, other + 12u), word(game, other + 16u)) + 1u == mine + 2u) {
        const u32 record = word(game, self + 36u);
        put8(game, record + 161u, static_cast<u8>(static_cast<u8>(word(game, other + 16u))));
        put_float(game, record + 156u, func_088C3808(game, self, other));
    }
}

GT_FUNCTION(0x088C49F0u, func_088C49F0, Word, (Game &)) {
    return 0x08C89E64u;
}

GT_FUNCTION(0x088C49FCu, func_088C49FC, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 36u);
    return u8_at(game, kept_v1 + 164u);
}

// func_088C4A08() -> func_088C49FC(), at most 100 (unsigned).
GT_FUNCTION(0x088C4A08u, func_088C4A08, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 value = func_088C49FC(game, a0);
    return value < 101u ? value : 100u;
}

// Constants and small readers: func_088C4A30 (2.0), func_08A72780(stack, i) (&items[i]),
// func_089A8E94 (the float at +0x110 times 60).
GT_FUNCTION(0x088C4A30u, func_088C4A30, Float, (Game &)) {
    return 2.0f;
}

// 0x088C4B30 (a1 = value read as unsigned): 0x088C4AE0(...) gives a fraction that is subtracted from 1, and the product of
// that, the value converted to float (the original's fold-and-double sequence for a negative word) and -0.01 is returned
// plus 1.
GT_FUNCTION(0x088C4B30u, func_088C4B30, Float, (Game &game, u32 a0, u32 value)) {
    Frame frame(game, 0x10u);
    const float answer = func_088C4AE0(game, a0);
    const float scale = 1.0f - answer;
    float converted = static_cast<float>(static_cast<s32>(value));
    if (static_cast<s32>(value) < 0) {
        const u32 folded = (value >> 1) | (value & 1u);
        converted = 2.0f * static_cast<float>(static_cast<s32>(folded));
    }
    return (scale * converted) * -0.01f + 1.0f;
}

GT_FUNCTION(0x088C4BA4u, func_088C4BA4, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = word(game, a0 + 36u);
    put8(game, answer + 164u, static_cast<u8>(a1));
}

// func_088C4BB0(self): level = func_088C49FC(self) (an unsigned count, 0..100); p = self[0x24]; x = |self[8][0x10] + self[8][0x14]| (the sum of two floats, negated when below 0), frac = x - (float)trunc(x). When the halfword p[0x48] & 0x19F is set: a = func_088C4A40(self) and the level steps up (by one while below 100) when
// frac < a * ((float)(100 - level) * 0.01f); else a = func_088C4A90(self) and the level steps down (by one while above 0) when frac < a * ((float)level * 0.01f). A set byte p[0xF] or p[0x6D] then clears the level; the tail call func_088C4BA4(self, level) ends it.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088C4BB0u, func_088C4BB0, Void, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x20u);
    u32 level = func_088C49FC(game, self);
    const u32 track = word(game, self + 8u);
    float x = float_at(game, track + 0x10u) + float_at(game, track + 0x14u);
    const u32 p = word(game, self + 0x24u);
    if (x < 0.0f) x = -x;
    const float whole = static_cast<float>(signed_of(truncated_word(x)));
    const float frac = x - whole;
    const u32 flags = u16_at(game, p + 0x48u) & 0x19Fu;
    if (flags != 0u) {
        const float a = func_088C4A40(game, self);
        const float rest = static_cast<float>(0x64u - level);
        const float limit = hot::psp_mul(a, hot::psp_mul(rest, std::bit_cast<float>(0x3C23D70Au)));
        if (frac < limit) {
            if (level < 0x64u) ++level;
        }
    } else {
        const float a = func_088C4A90(game, self);
        const float have = static_cast<float>(level);
        const float limit = hot::psp_mul(a, hot::psp_mul(have, std::bit_cast<float>(0x3C23D70Au)));
        if (frac < limit) level -= (level != 0u) ? 1u : 0u;
    }
    if (u8_at(game, p + 0xFu) != 0u || u8_at(game, p + 0x6Du) != 0u) level = 0u;
    func_088C4BA4(game, self, level);
}

GT_FUNCTION(0x088C4D20u, func_088C4D20, Void, (Game &game, u32 a0)) {
    func_088C4BA4(game, a0, 0u);
}

// func_088C4D5C(this, x): with x: func_088FB028(the member +0x10) when set, then x's +0x10 = this + 4, +0x0 = the float the call left (0.0 without it), +0xC =
// this + 8, +0x8 = this.
GT_FUNCTION(0x088C4D5Cu, func_088C4D5C, Void, (Game &game, u32 self, u32 x)) {
    if (x == 0u) return;
    const u32 member = word(game, self + 16u);
    float f0 = 0.0f;
    if (member != 0u) {
        Frame frame(game, 0x10u);
        f0 = func_088FB028(game, member);
    }
    put(game, x + 16u, self + 4u);
    put(game, x, std::bit_cast<u32>(f0));
    put(game, x + 12u, self + 8u);
    put(game, x + 8u, self);
}

// func_088C4DBC(this, query) -> func_088FBA1C(+0x10, query + 8, location) for the query's location; an
// unset one (+0x4 not positive) is looked up first by func_088FAB84 at the point raised by 1000 (0 when
// that fails).
GT_FUNCTION(0x088C4DBCu, func_088C4DBC, Float, (Game &game, u32 self, u32 query)) {
    Frame frame(game, 0x60u);
    u32 low = word(game, query), high = word(game, query + 0x4u);
    if (static_cast<s32>(high) <= 0) {
        put(game, frame.at(72u), 0xFFFFFFFFu);
        put(game, frame.at(68u), 0u);
        put(game, frame.at(8u), word(game, query + 0x8u));
        put(game, frame.at(12u), std::bit_cast<u32>(float_at(game, query + 0xCu) + 1000.0f));
        put(game, frame.at(16u), word(game, query + 0x10u));
        if (func_088FAB84(game, word(game, self + 0x10u), frame.at(20u), frame.at(8u)) == 0u) {
            return 0.0f;
        }
        high = word(game, frame.at(72u));
        low = word(game, frame.at(68u));
    }
    put(game, frame.at(0u), low);
    put(game, frame.at(4u), high);
    return func_088FBA1C(game, word(game, self + 0x10u), query + 0x8u, frame.at(0u));
}

// func_088C4E68(this, a, float *out) -> y of func_088FAC80(&pair, the object at +0x10, a); x into *out.
GT_FUNCTION(0x088C4E68u, func_088C4E68, Float, (Game &game, u32 a0, u32 a1, u32 out, float f0)) {
    const u32 object = word(game, a0 + 0x10u);
    Frame frame(game, 0x20u);
    (void)func_088FAC80(game, frame.at(0u), object, a1, f0);
    if (out != 0u) put(game, out, word(game, frame.at(0u)));
    return float_at(game, frame.at(4u));
}

GT_FUNCTION(0x088C4EB0u, func_088C4EB0, Word, (Game &game, u32 self)) {
    return func_088FAF74(game, word(game, self + 0x00000010u));
}

GT_FUNCTION(0x088C4EB8u, func_088C4EB8, Word, (Game &game, u32 self, u32 index, u32 output)) {
    // Copies the indexed 4-float entry out; returns whether the index was valid.
    Frame frame(game, 0x10);
    const s32 count = static_cast<s32>(func_088FAF74(game, word(game, self + 0x10)));
    u32 found = 0;
    if (static_cast<s32>(index) >= 0 && static_cast<s32>(index) < count) {
        const u32 entry = func_088FAF9C(game, word(game, self + 0x10), index);
        found = 1;
        put(game, output, word(game, entry));
        put(game, output + 0x4, word(game, entry + 0x4));
        put(game, output + 0x8, word(game, entry + 0x8));
        put(game, output + 0xC, word(game, entry + 0xC));
    }
    return found;
}

// func_088C4F3C(this, x) -> func_088AEFD4(&local, x) on a local (func_088AFAF0 / func_088AFB14) holding
// the object at +0x10.
GT_FUNCTION(0x088C4F3Cu, func_088C4F3C, Word, (Game &game, u32 self, u32 x)) {
    Frame frame(game, 0x20u);
    (void)func_088AFAF0(game, frame.at(0u));
    put(game, frame.at(4u), word(game, self + 0x10u));
    const u32 result = func_088AEFD4(game, frame.at(0u), x);
    (void)func_088AFB14(game, frame.at(0u));
    return result;
}

GT_FUNCTION(0x088C4F94u, func_088C4F94, Word, (Game &game, u32 self)) {
    return func_088FAED4(game, word(game, self + 0x00000010u));
}

// The float of element a1 of the list at +0x10, or 0 when the index is out of range.
GT_FUNCTION(0x088C4F9Cu, func_088C4F9C, Float, (Game &game, u32 self, s32 index)) {
    bool inside = false;
    {
        Frame frame(game, 0x10u);
        const s32 count = static_cast<s32>(func_088FAED4(game, word(game, self + 0x10u)));
        inside = index >= 0 && index < count;
    }
    if (!inside) {
        return 0.0f;
    }
    return func_088FAEFC(game, word(game, self + 0x10u), static_cast<u32>(index));
}

// func_088C4FFC(this, i, out) -> 1 and the 3 floats of record i of the list func_088FAF3C(the member +0x10, i) copied to out when
// 0 <= i < func_088FAED4(member) and out is set; else 0.
GT_FUNCTION(0x088C4FFCu, func_088C4FFC, Word, (Game &game, u32 self, u32 index, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 count = func_088FAED4(game, word(game, self + 16u));
    if (static_cast<s32>(index) < 0 || !(static_cast<s32>(index) < static_cast<s32>(count))) return 0u;
    const u32 record = func_088FAF3C(game, word(game, self + 16u), index);
    if (record == 0u || out == 0u) return 0u;
    put(game, out, word(game, record));
    put(game, out + 4u, word(game, record + 4u));
    put(game, out + 8u, word(game, record + 8u));
    return 1u;
}

// func_088C50B8 with other constants:
GT_FUNCTION(0x088C50ACu, func_088C50AC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, a0 + 0x4u, 0u);
    put(game, a0, 0u);
    return func_088C5088(game, a0, a1, a2);
}

// func_088C50B8(this): clears the words at +0x4 and +0x0, then func_088C5088(this).
GT_FUNCTION(0x088C50B8u, func_088C50B8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, a0 + 0x4u, 0u);
    put(game, a0, 0u);
    func_088C5088(game, a0, a1, a2);
}

GT_FUNCTION(0x088C50C4u, func_088C50C4, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0x4u) + (a1 << 6);
}

// func_088C50D4(table, start = a1; f12 = x, f13 = w): a search in the table whose count is table[0] and whose rows (64 bytes each, base table[4], read by the leaf func_088C50C4(table, i) = base + 64 i, inlined here) hold a float at +0x14; half = w * 0.5f. The answer is an index (the leaf's calls change no memory).
// start > 0 and start < count - 1: x >= row(start) gives start + 1; x < row(start - 1) gives start - 1; else start. start >= count - 1: x >= row(count - 1) or x < half gives 0; x < row(count - 2) gives start - 1; else start.
// start < 0: the first row i (from 0, up to the count) with x < row(i), else 0 (0 for an empty table). start == 0: half <= x: x <= half gives 0, else row(count - 1) <= x gives 0 and otherwise count - 1; half > x: x < row(0) gives 0 else 1.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088C50D4u, func_088C50D4, Word, (Game &game, u32 table, u32 start, float x, float f1)) {
    const Frame original_frame(game, 0x20u);
    const float half = hot::psp_mul(f1, std::bit_cast<float>(0x3F000000u));
    const u32 count = word(game, table);
    const auto row = [&](u32 index) { return float_at(game, word(game, table + 4u) + (index << 6u) + 0x14u); };
    u32 result;
    if (signed_of(start) > 0) {
        const u32 last = count - 1u;
        if (signed_of(start) < signed_of(last)) {
            if (row(start) <= x) {
                result = start + 1u;
            } else if (x < row(start - 1u)) {
                result = start - 1u;
            } else {
                result = start;
            }
        } else if (row(last) <= x) {
            result = 0u;
        } else if (x < half) {
            result = 0u;
        } else if (x < row(count - 2u)) {
            result = start - 1u;
        } else {
            result = start;
        }
    } else if (start != 0u) {
        result = 0u;
        if (signed_of(count) > 0) {
            for (u32 i = 0u;;) {
                if (x < row(i)) {
                    result = i;
                    break;
                }
                ++i;
                if (i == count) break;
            }
        }
    } else if (half <= x) {
        if (x <= half) {
            result = 0u;
        } else {
            result = row(count - 1u) <= x ? 0u : count - 1u;
        }
    } else {
        result = x < row(0u) ? 0u : 1u;
    }
    return result;
}

// func_088C5324(this, i) -> the index after i (wrapping at the count +0x0), skipping one more when the
// entry after a -127 marker (func_088C50C4's byte +0x2) is itself a marker; i itself unless it is one.
GT_FUNCTION(0x088C5324u, func_088C5324, Word, (Game &game, u32 self, u32 a1)) {
    auto i = static_cast<s32>(a1);
    Frame frame(game, 0x10u);
    auto marker = [&](s32 index) {
        const u32 entry = func_088C50C4(game, self, static_cast<u32>(index));
        return s8_at(game, entry + 0x2u);
    };
    auto wrap = [](s32 index, s32 count) { return index < count ? index : index - count; };
    const s32 first = marker(i);
    if (first < -126) {
        const auto count = static_cast<s32>(word(game, self));
        i = wrap(i + 1, count);
        if (first == -127 && marker(i) < -126) i = wrap(i + 1, count);
    }
    return static_cast<u32>(i);
}

GT_FUNCTION(0x088C53C8u, func_088C53C8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 object = static_cast<u32>(func_08B62344(game, 8u));
    (void)func_088C63FC(game, object);
    return object;
}

GT_FUNCTION(0x088C53FCu, func_088C53FC, Void, (Game &game, u32, u32 object)) {
    if (object == 0u) return;
    const u32 handler = word(game, word(game, object) + 4u);
    call_address(game, handler, {object});
}

// 0x088C541C: element `a1` of the array at a0 + 0x10 (count at a0 + 0xC); 0 when the array is missing, a1 is
// negative or past the count.
GT_FUNCTION(0x088C541Cu, func_088C541C, Word, (Game &game, u32 self, s32 index)) {
    const u32 array = word(game, self + 0x10u);
    u32 value = 0u;
    if (array != 0u && index >= 0 && index < static_cast<s32>(word(game, self + 0xCu))) {
        value = word(game, array + (static_cast<u32>(index) << 2));
    }
    return value;
}

// 0x088C544C: element `a1` of the array at a0 + 0x10 (count at a0 + 0xC); 0 when the array is missing, a1 is
// negative or past the count.
GT_FUNCTION(0x088C544Cu, func_088C544C, Word, (Game &game, u32 self, s32 index)) {
    const u32 array = word(game, self + 0x10u);
    u32 value = 0u;
    if (array != 0u && index >= 0 && index < static_cast<s32>(word(game, self + 0xCu))) {
        value = word(game, array + (static_cast<u32>(index) << 2));
    }
    return value;
}

GT_FUNCTION(0x088C557Cu, func_088C557C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_088C54AC(game, a0, a2 + 1u, a1);
}

GT_FUNCTION(0x088C55A0u, func_088C55A0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_088C54AC(game, a0, a2 + 4u, a1);
}

GT_FUNCTION(0x088C5658u, func_088C5658, Word, (Game &game, u32 a0, u32 a1, u32 destination)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    put(game, destination, func_088C547C(game, a0, a1));
    put(game, destination + 4u, (result = func_088C5494(game, a0, a1)));
    return result;
}

GT_FUNCTION(0x088C56A8u, func_088C56A8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC3348u);
        const u32 member = word(game, self + 4u);
        if (member != 0u) {
            put(game, member, 0x08CC33A8u);
            func_08B64654(game, member);
        }
        put(game, self, 0x08CC33C0u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x088C5700u, func_088C5700, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 20u);
}

GT_FUNCTION(0x088C570Cu, func_088C570C, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 4u) + static_cast<std::uint32_t>(8));
}

// func_088C5718(this) -> whether func_088C541C(this->ptr4) is non-zero.
GT_FUNCTION(0x088C5718u, func_088C5718, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088C541C(game, word(game, a0 + 0x4u), a1) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088C5738u, func_088C5738, Word, (Game &game, u32 self)) {
    return word(game, self + 4u);
}

// Field 0x4u of the object at +0x4.
GT_FUNCTION(0x088C5740u, func_088C5740, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x4u);
}

GT_FUNCTION(0x088C574Cu, func_088C574C, Word, (Game &game, u32 self, u32 a1)) {
    return func_088C547C(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x088C5754u, func_088C5754, Word, (Game &game, u32 self, u32 a1)) {
    return func_088C5494(game, word(game, self + 0x00000004u), a1);
}

// func_088C57BC with other constants:
GT_FUNCTION(0x088C575Cu, func_088C575C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    Frame frame(game, 0x10u);
    return func_088C557C(game, object, a1, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088C577Cu, func_088C577C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    Frame frame(game, 0x10u);
    return func_088C557C(game, object, a1, 0u);
}

GT_FUNCTION(0x088C579Cu, func_088C579C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088C557C(game, word(game, a0 + 4u), a1, 1u);
}

GT_FUNCTION(0x088C57BCu, func_088C57BC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    Frame frame(game, 0x10u);
    return func_088C55A0(game, object, a1, 0xFFFFFFFFu);
}

GT_FUNCTION(0x088C57DCu, func_088C57DC, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x4u);
    Frame frame(game, 0x10u);
    return func_088C55A0(game, object, a1, 0u);
}

GT_FUNCTION(0x088C57FCu, func_088C57FC, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088C55A0(game, word(game, a0 + 4u), a1, 1u);
}

GT_FUNCTION(0x088C581Cu, func_088C581C, Word, (Game &game, u32 self)) {
    return func_088C55C4(game, word(game, self + 0x00000004u));
}

GT_FUNCTION(0x088C5824u, func_088C5824, Float, (Game &game, u32 self, u32 a1)) {
    return func_088C55FC(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x088C582Cu, func_088C582C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    return func_088C5658(game, word(game, self + 0x00000004u), a1, a2);
}

GT_FUNCTION(0x088C6304u, func_088C6304, Word, (Game &game, u32 self, u32 source)) {
    float kept_f0 = 0.0f;
    Frame frame(game, 0x10u);
    put(game, self + 4u, word(game, source + 8u));
    kept_f0 = float_at(game, source);
    put_float(game, self + 8u, kept_f0);
    const u32 result = func_088C5BF0(game, self, word(game, source + 4u), word(game, source + 0xCu), word(game, source + 0x10u));
    put8(game, self + 0x14u, result);
    return result;
}

GT_FUNCTION(0x088C634Cu, func_088C634C, Word, (Game &game, u32 self, u32 a1)) {
    return func_088C6304(game, word(game, self + 0x00000004u), a1);
}

// func_088C63A8 with other constants:
GT_FUNCTION(0x088C6354u, func_088C6354, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC3348u);
    const u32 child = word(game, self + 4u);
    if (child != 0u) {
        put(game, child, 0x08CC33A8u);
        func_08B64654(game, child);
    }
    put(game, self, 0x08CC33C0u);
    return 0x08CC33C0u;
}

// Stores the vtable 0x08CC3348 at *this, then (if +4 is set) the child gets vtable 0x08CC33A8 and func_08B64654 on it;
// finally *this gets the vtable 0x08CC33C0, which is the result.
GT_FUNCTION(0x088C63A8u, func_088C63A8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC3348u);
    const u32 child = word(game, self + 4u);
    if (child != 0u) {
        put(game, child, 0x08CC33A8u);
        func_08B64654(game, child);
    }
    put(game, self, 0x08CC33C0u);
    return 0x08CC33C0u;
}

GT_FUNCTION(0x088C63FCu, func_088C63FC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CC3348u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x18u));
    put(game, block, 0x08CC3420u);
    for (const u32 offset : {4u, 8u, 0xCu, 0x10u}) put(game, block + offset, 0u);
    put8(game, block + 0x14u, 0u);
    put(game, self + 4u, block);
}

// 0x088C64AC (a0 = path, a1 = target, a2 = out point (2 floats + 1), a3 = out angle, f12 = t): interpolates along a straight segment
// (byte at +0 clear) or an arc (the else branch: radius +0x18, angle +0x24) towards the target; writes the point to a2 and the heading to a3.
GT_FUNCTION(0x088C64ACu, func_088C64AC, Void, (Game &game, u32 path, u32 target, u32 out_point, u32 out_angle, float t)) {
    u32 answer = 0u;
    Frame frame(game, 0x60u);
    float x0 = float_at(game, path + 4u);
    float y0 = float_at(game, path + 8u);
    float x1 = float_at(game, target + 4u);
    float y1 = float_at(game, target + 8u);
    answer = u8_at(game, path);
    if (answer == 0u) {
        if (out_point != 0u) {
            const float dx = x1 - x0;
            const float dy = y1 - y0;
            put_float(game, out_point, x0 + hot::psp_mul(t, dx));
            put_float(game, out_point + 4u, y0 + hot::psp_mul(t, dy));
        }
        if (out_angle != 0u) {
            const float r = func_08B4A430(game, -(x1 - x0), y1 - y0);
            put_float(game, out_angle, r);
        }
    } else {
        const float start_angle = float_at(game, path + 0x24u); // f28
        func_08B498AC(game, frame.at(0u), frame.at(4u), start_angle);
        const float sine = float_at(game, frame.at(0u));
        const float radius = float_at(game, path + 0x18u); // f24
        const float cosine = float_at(game, frame.at(4u));
        const float negated = -sine;
        put_float(game, frame.at(0u), negated);
        const float center_x = x0 - hot::psp_mul(radius, cosine); // f27
        const float center_y = y0 + hot::psp_mul(negated, radius); // f26
        float from_angle = func_08B4A430(game, center_x - x0, y0 - center_y); // f21
        float to_angle = func_08B4A430(game, center_x - x1, y1 - center_y); // f1
        // The first result is moved into f21 in the delay slot of the second call; f1 takes the second.
        if (0.0f < radius) {
            if (to_angle < from_angle) to_angle = to_angle + std::bit_cast<float>(0x40C90FDBu);
        } else {
            if (from_angle < to_angle) from_angle = from_angle + std::bit_cast<float>(0x40C90FDBu);
        }
        to_angle = to_angle - from_angle;
        if (out_point != 0u) {
            float sweep = radius;
            const float heading = from_angle + hot::psp_mul(t, to_angle);
            if (radius < 0.0f) sweep = -radius;
            func_08B498AC(game, frame.at(8u), frame.at(0xCu), heading);
            const float sin2 = float_at(game, frame.at(8u));
            const float cos2 = float_at(game, frame.at(0xCu));
            put_float(game, out_point, center_x - hot::psp_mul(sweep, sin2));
            put_float(game, out_point + 4u, center_y + hot::psp_mul(sweep, cos2));
        }
        if (out_angle != 0u) {
            put_float(game, out_angle, start_angle);
            if (!(radius == 0.0f)) {
                float turn = hot::psp_mul(t, float_at(game, path + 0x2Cu));
                turn = turn / radius;
                put_float(game, out_angle, start_angle + turn);
            }
        }
    }
    if (out_point != 0u) {
        const float z0 = float_at(game, path + 0xCu);
        const float z1 = float_at(game, target + 0xCu);
        put_float(game, out_point + 8u, z0 + hot::psp_mul(z1 - z0, t));
    }
}

GT_FUNCTION(0x088C686Cu, func_088C686C, Word, (Game &game, u32, u32 provider, u32 request)) {
    Frame frame(game, 0x40u);
    const u32 iterator = frame.at(8u);
    if ((word(game, request) & 2u) != 0u) {
        put(game, request + 0x20u, 0xFFFFFFFFu);
        put(game, request + 0x24u, 0xFFFFFFFFu);
        put(game, request + 0x18u, 0xFFFFFFFFu);
        put(game, request + 0x1Cu, 0xFFFFFFFFu);
    }
    const u32 table = word(game, provider);
    const float length = call_pointer(game, word(game, table + 0x14u), {provider}).f0;
    float position = std::bit_cast<float>(word(game, (request + 0x10u))) + std::bit_cast<float>(word(game, (request + 0x14u)));
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    if (position < length * 0.5f) position = position + length;
    func_088C50B8(game, iterator, provider, word(game, request + 8u));
    const u32 count = word(game, frame.at(8u));
    const u32 first_point = func_088C50C4(game, iterator, 0u);
    if (position < std::bit_cast<float>(word(game, (first_point + 0x14u)))) {
        return 0xFFFFFFFFu;
    }
    const u32 last = count - 1u;
    const u32 last_point = func_088C50C4(game, iterator, last);
    if (std::bit_cast<float>(word(game, (last_point + 0x14u))) <= position) {
        return 0xFFFFFFFFu;
    }
    float ratio = 0.0f;
    u32 index = 0u;
    u32 next_index = 0u;
    if (static_cast<s32>(last) > 0) {
        u32 probe = 0u;
        for (;;) {
            const u32 here = func_088C50C4(game, iterator, probe);
            next_index = probe + 1u;
            const u32 there = func_088C50C4(game, iterator, next_index);
            const float here_key = std::bit_cast<float>(word(game, (here + 0x14u)));
            if (here_key <= position) {
                const float there_key = std::bit_cast<float>(word(game, (there + 0x14u)));
                if (position < there_key) {
                    ratio = (position - here_key) / (there_key - here_key);
                    index = probe;
                    break;
                }
            }
            if (last == next_index) {
                index = probe;
                break;
            }
            probe = next_index;
        }
    }
    const u32 a = func_088C50C4(game, iterator, index);
    const u32 b = func_088C50C4(game, iterator, next_index);
    u32 flags = word(game, request);
    if ((flags & 1u) != 0u) {
        const float a4 = std::bit_cast<float>(word(game, (a + 4u)));
        const float a8 = std::bit_cast<float>(word(game, (a + 8u)));
        const float d8 = std::bit_cast<float>(word(game, (b + 8u))) - a8;
        const float d4 = std::bit_cast<float>(word(game, (b + 4u))) - a4;
        const float s8 = ratio * d8;
        const float s4 = ratio * d4;
        put(game, request + 0x2Cu, std::bit_cast<u32>(a8 + s8));
        put(game, request + 0x28u, std::bit_cast<u32>(a4 + s4));
        const float ac = std::bit_cast<float>(word(game, (a + 0xCu)));
        const float dc = std::bit_cast<float>(word(game, (b + 0xCu))) - ac;
        put(game, request + 0x30u, std::bit_cast<u32>(ac + ratio * dc));
    }
    if ((flags & 4u) != 0u) {
        const float dx = std::bit_cast<float>(word(game, (b + 4u))) - std::bit_cast<float>(word(game, (a + 4u)));
        const float dy = std::bit_cast<float>(word(game, (b + 8u))) - std::bit_cast<float>(word(game, (a + 8u)));
        const float angle = func_08B4A430(game, -dx, dy);
        func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
        const float sine = std::bit_cast<float>(word(game, (frame.at(0u))));
        const float cosine = std::bit_cast<float>(word(game, (frame.at(4u))));
        flags = word(game, request);
        put(game, request + 0x38u, std::bit_cast<u32>(cosine));
        put(game, request + 0x34u, std::bit_cast<u32>(-sine));
        put(game, request + 0x3Cu, 0u);
    }
    if ((flags & 2u) != 0u) {
        put(game, request + 0x18u, word(game, a + 0x38u));
        put(game, request + 0x1Cu, word(game, a + 0x3Cu));
        put(game, request + 0x20u, word(game, b + 0x38u));
        put(game, request + 0x24u, word(game, b + 0x3Cu));
    }
    return index;
}

// 0x088C6CB8 (a0 = a record: word +0 the element count, +4 the array of 0x40-byte elements whose float at +0x14 is
// ordered, 0x088C50C4(elements, index) answering an element; a1 = the start index, a2 / a3 = two output words, f12 =
// the value being located): with fewer than 2 elements it tail-calls 0x088C6B34 with the same arguments (f12 too).
// Otherwise, when the second-to-last element's value is not above the last's, a value below the first element answers
// (last, 0) type 1, one not below element count-2 answers (count-2, 0) type 2, and the spiral (offsets 0, +1, -2,
// +3, ... around a1) answers (predecessor, element) type 3 for the element whose predecessor is above the value and
// which is not; count+1 steps without one answer 0. v0 = the type, or the tail callee's answer.
GT_FUNCTION(0x088C6CB8u, func_088C6CB8, Word, (Game &game, u32 self, u32 start, u32 low_out, u32 high_out, float value)) {
    Frame frame(game, 0x40u);
    const u32 count = word(game, self);
    if (static_cast<s32>(count) < 2) {
        frame.close();
        return func_088C6B34(game, self, start, low_out, high_out, value);
    }
    const u32 last = func_088C50C4(game, self, count - 1u);
    const float last_value = float_at(game, last + 0x14u);
    const u32 second_last = func_088C50C4(game, self, count - 2u);
    if (!(float_at(game, second_last + 0x14u) <= last_value)) {
        const u32 first = func_088C50C4(game, self, 0u);
        if (value < float_at(game, first + 0x14u)) {
            put(game, high_out, count - 1u);
            put(game, low_out, 0u);
            return 1u;
        }
        const u32 wrap_element = func_088C50C4(game, self, count - 2u);
        if (float_at(game, wrap_element + 0x14u) <= value) {
            put(game, high_out, count - 2u);
            put(game, low_out, 0u);
            return 2u;
        }
        s32 position = static_cast<s32>(start);
        u32 step = 0u;
        for (;;) {
            u32 offset = 0u - step;  // negu
            if ((step & 1u) != 0u) offset = step;
            position = static_cast<s32>(static_cast<u32>(position) + offset);
            step += 1u;
            u32 wrapped = static_cast<u32>(position);
            if (position < 0) {
                wrapped = count + static_cast<u32>(position);
            } else if (!(position < static_cast<s32>(count))) {
                wrapped = static_cast<u32>(position) - count;
            }
            u32 previous = wrapped - 1u;  // the beqz delay slot computes it either way
            if (static_cast<s32>(previous) < 0) previous += count;
            if (wrapped != 0u) {
                const u32 before = func_088C50C4(game, self, previous);
                if (!(value < float_at(game, before + 0x14u))) {
                    const u32 current = func_088C50C4(game, self, wrapped);
                    if (!(float_at(game, current + 0x14u) <= value)) {  // bc1fl: taken when the compare is false
                        put(game, high_out, previous);
                        put(game, low_out, wrapped);
                        return 3u;
                    }
                }
            }
            if (static_cast<s32>(count) < static_cast<s32>(step)) {
                return 0u;
            }
        }
    }
    frame.close();
    return func_088C6B34(game, self, start, low_out, high_out, value);
}

GT_FUNCTION(0x088C6EB4u, func_088C6EB4, Word, (Game &game, u32, u32 provider, u32 request)) {
    constexpr u32 kFindBracketLoop = 0x088C6CB8u;
    constexpr u32 kFindBracket = 0x088C6B34u;
    Frame frame(game, 0x50u);
    const u32 iterator = frame.at(0x14u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    if ((word(game, request) & 2u) != 0u) {
        put(game, request + 0x20u, 0xFFFFFFFFu);
        put(game, request + 0x24u, 0xFFFFFFFFu);
        put(game, request + 0x18u, 0xFFFFFFFFu);
        put(game, request + 0x1Cu, 0xFFFFFFFFu);
    }
    const u32 table = word(game, provider);
    const float length = call_pointer(game, word(game, table + 0x14u), {provider}).f0;
    float position = std::bit_cast<float>(word(game, (request + 0x10u))) + std::bit_cast<float>(word(game, (request + 0x14u)));
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    func_088C50B8(game, iterator, provider, word(game, request + 8u));
    const u32 finder = (word(game, request) & 0x40u) != 0u ? kFindBracketLoop : kFindBracket;
    const u32 bracket = call_address(game, finder, {iterator, word(game, request + 0xCu), frame.at(0u), frame.at(4u)}, {position}).v0;
    const u32 first = func_088C50C4(game, iterator, word(game, frame.at(4u)));
    const u32 second = func_088C50C4(game, iterator, word(game, frame.at(0u)));
    u32 flags = word(game, request);
    if ((flags & 5u) != 0u) {
        float numerator;
        float span;
        if (bracket == 2u) {
            const float second_key = std::bit_cast<float>(word(game, (second + 0x14u)));
            const float first_key = std::bit_cast<float>(word(game, (first + 0x14u)));
            const float far_key = length + second_key;
            numerator = position - first_key;
            span = far_key - first_key;
        } else if (bracket == 3u) {
            const float first_key = std::bit_cast<float>(word(game, (first + 0x14u)));
            const float second_key = std::bit_cast<float>(word(game, (second + 0x14u)));
            numerator = position - first_key;
            span = second_key - first_key;
        } else if (bracket != 1u) {
            return 0xFFFFFFFFu;
        } else {
            const float second_key = std::bit_cast<float>(word(game, (second + 0x14u)));
            const float first_key = std::bit_cast<float>(word(game, (first + 0x14u)));
            const float wrapped = position + length;
            const float far_key = length + second_key;
            numerator = wrapped - first_key;
            span = far_key - first_key;
        }
        const float ratio = numerator / span;
        const float refined = func_088C66E4(game, provider, first, second, position, ratio, span);
        flags = word(game, request);
        const u32 out_position = (flags & 1u) != 0u ? request + 0x28u : 0u;
        const u32 out_direction = (flags & 4u) != 0u ? frame.at(8u) : 0u;
        func_088C64AC(game, first, second, out_position, out_direction, refined);
        flags = word(game, request);
        if ((flags & 4u) != 0u) {
            func_08B498AC(game, frame.at(0xCu), frame.at(0x10u), std::bit_cast<float>(word(game, (frame.at(8u)))));
            const float sine = std::bit_cast<float>(word(game, (frame.at(0xCu))));
            const float cosine = std::bit_cast<float>(word(game, (frame.at(0x10u))));
            flags = word(game, request);
            put(game, request + 0x38u, std::bit_cast<u32>(cosine));
            put(game, request + 0x34u, std::bit_cast<u32>(-sine));
            put(game, request + 0x3Cu, 0u);
        }
    }
    if ((flags & 2u) != 0u) {
        put(game, request + 0x18u, word(game, first + 0x38u));
        put(game, request + 0x1Cu, word(game, first + 0x3Cu));
        put(game, request + 0x20u, word(game, second + 0x38u));
        put(game, request + 0x24u, word(game, second + 0x3Cu));
    }
    return word(game, frame.at(4u));
}

GT_FUNCTION(0x088C711Cu, func_088C711C, Word, (Game &game, u32, u32 provider, u32 request)) {
    constexpr u32 kFindBracketLoop = 0x088C6CB8u;
    constexpr u32 kFindBracket = 0x088C6B34u;
    Frame frame(game, 0x50u);
    const u32 iterator = frame.at(0x14u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    if ((word(game, request) & 2u) != 0u) {
        put(game, request + 0x20u, 0xFFFFFFFFu);
        put(game, request + 0x24u, 0xFFFFFFFFu);
        put(game, request + 0x18u, 0xFFFFFFFFu);
        put(game, request + 0x1Cu, 0xFFFFFFFFu);
    }
    const u32 table = word(game, provider);
    const float length = call_address(game, word(game, table + 0x14u), {provider}).f0;
    float position = std::bit_cast<float>(word(game, (request + 0x10u)));
    if (position < 0.0f) position = position + length;
    else if (length <= position) position = position - length;
    func_088C50B8(game, iterator, provider, word(game, request + 8u));
    const u32 finder = (word(game, request) & 0x40u) != 0u ? kFindBracketLoop : kFindBracket;
    const u32 bracket = call_address(game, finder, {iterator, word(game, request + 0xCu), frame.at(0u), frame.at(4u)}, {position}).v0;
    u32 first = func_088C50C4(game, iterator, word(game, frame.at(4u)));
    u32 second = func_088C50C4(game, iterator, word(game, frame.at(0u)));
    float numerator;
    float span;
    if (bracket == 2u) {
        const float far_key = length + std::bit_cast<float>(word(game, (second + 0x14u)));
        const float first_key = std::bit_cast<float>(word(game, (first + 0x14u)));
        numerator = position - first_key;
        span = far_key - first_key;
    } else if (bracket == 3u) {
        const float first_key = std::bit_cast<float>(word(game, (first + 0x14u)));
        const float second_key = std::bit_cast<float>(word(game, (second + 0x14u)));
        numerator = position - first_key;
        span = second_key - first_key;
    } else if (bracket == 1u) {
        const float second_key = std::bit_cast<float>(word(game, (second + 0x14u)));
        numerator = (position + length) - std::bit_cast<float>(word(game, (first + 0x14u)));
        span = (length + second_key) - std::bit_cast<float>(word(game, (first + 0x14u)));
    } else {
        return 0xFFFFFFFFu;
    }
    if (!(0.0f < span)) {
        return 0xFFFFFFFFu;
    }
    const float ratio = numerator / span;
    const float refined = func_088C66E4(game, provider, first, second, position, ratio, span);
    const float scaled = span * refined;
    const float first_weight = std::bit_cast<float>(word(game, (first + 0x2Cu)));
    float remaining = std::bit_cast<float>(word(game, (request + 0x14u)));
    float spent = first_weight * (span - scaled);
    spent = spent / span;
    float step;
    u32 from = first;
    u32 to = second;
    if (remaining <= spent) {
        step = scaled + (span * remaining) / first_weight;
    } else {
        u32 index = word(game, frame.at(0u));
        float weight = spent;
        u32 count = 0u;
        u32 next = second;
        for (;;) {
            put(game, frame.at(4u), index);
            index += 1u;
            const s32 points = static_cast<s32>(word(game, frame.at(0x14u)));
            remaining = remaining - weight;
            put(game, frame.at(0u), index);
            if (!(static_cast<s32>(index) < points)) {
                put(game, frame.at(0u), 0u);
                index = 0u;
            }
            next = func_088C50C4(game, iterator, index);
            const u32 stored = word(game, frame.at(0u));
            if (stored != 0u) {
                span = std::bit_cast<float>(word(game, (next + 0x14u))) - std::bit_cast<float>(word(game, (second + 0x14u)));
            } else {
                span = (length + std::bit_cast<float>(word(game, (next + 0x14u)))) - std::bit_cast<float>(word(game, (second + 0x14u)));
            }
            index = stored;
            count += 1u;
            if (count == 1000u) {
                from = second;
                to = next;
                step = 0.0f;
                break;
            }
            weight = std::bit_cast<float>(word(game, (second + 0x2Cu)));
            if (remaining <= weight) {
                from = second;
                to = next;
                step = 0.0f + (span * remaining) / weight;
                break;
            }
            second = next;
        }
    }
    u32 flags = word(game, request);
    if ((flags & 5u) != 0u) {
        const float interp = step / span;
        const u32 out_position = (flags & 1u) != 0u ? request + 0x28u : 0u;
        const u32 out_direction = (flags & 4u) != 0u ? frame.at(8u) : 0u;
        func_088C64AC(game, from, to, out_position, out_direction, interp);
        flags = word(game, request);
        if ((flags & 4u) != 0u) {
            func_08B498AC(game, frame.at(0xCu), frame.at(0x10u), std::bit_cast<float>(word(game, (frame.at(8u)))));
            const float sine = std::bit_cast<float>(word(game, (frame.at(0xCu))));
            const float cosine = std::bit_cast<float>(word(game, (frame.at(0x10u))));
            flags = word(game, request);
            put(game, request + 0x38u, std::bit_cast<u32>(cosine));
            put(game, request + 0x34u, std::bit_cast<u32>(-sine));
            put(game, request + 0x3Cu, 0u);
        }
    }
    if ((flags & 2u) != 0u) {
        put(game, request + 0x18u, word(game, from + 0x38u));
        put(game, request + 0x1Cu, word(game, from + 0x3Cu));
        put(game, request + 0x20u, word(game, to + 0x38u));
        put(game, request + 0x24u, word(game, to + 0x3Cu));
    }
    return word(game, frame.at(4u));
}

// func_088C7474(this, source, request *r) -> whether the request was handled: its flags (+0x0) mark the
// slot (+0x50, 0x20) and clear the result (+0x4C, 0x10); kinds 0 / 1 / 2 (+0x4) run func_088C6EB4 /
// func_088C711C / func_088C686C, and with flag 0x10 a non-negative answer becomes the result (func_088C50B8
// with +0x8, func_088C50C4). 0 for no source, an inactive one (virtual +0x8), no flags or another kind.
GT_FUNCTION(0x088C7474u, func_088C7474, Word, (Game &game, u32 self, u32 source, u32 request)) {
    u32 result = 0u;
    if (source == 0u) return 0u;
    Frame frame(game, 0x30u);
    if ((result = call_pointer(game, word(game, word(game, source) + 8u), {source}).v0) == 0u) return result;
    low_word_before(game, 0u);   // the answer is v1 (`move v0, v1` at the end): 0 on the early exits below
    u32 flags = word(game, request);
    if (flags == 0u) return 0u;
    if ((flags & 32u) != 0u) put(game, request + 80u, 1u);
    if ((flags & 16u) != 0u) put(game, request + 76u, 0u);
    auto answer = static_cast<s32>(-1);
    if ((flags & 23u) != 0u) {
        const u32 kind = word(game, request + 4u);
        u32 handler;
        if (kind == 1u) handler = 0x088C711Cu;
        else if (kind == 2u) handler = 0x088C686Cu;
        else if (kind == 0u) handler = 0x088C6EB4u;
        else return 0u;
        answer = static_cast<s32>(call_address(game, handler, {self, source, request}).v0);
        flags = word(game, request);
    }
    if ((flags & 16u) == 0u) return 1u;
    put(game, request + 76u, 0u);
    if (answer < 0) return 1u;
    (void)func_088C50B8(game, frame.at(0u), source, word(game, request + 8u));
    put(game, request + 76u, func_088C50C4(game, frame.at(0u), static_cast<u32>(answer)));
    return 1u;
}

GT_FUNCTION(0x088C7684u, func_088C7684, Word, (Game &game, u32 self, u32 row)) {
    // First of the up to eight choices of row a1 that the object accepts, else -1.
    if (row >= 0xAu) row = 6u;
    Frame frame(game, 0x20u);
    u32 entry = 0x08CDD1B8u + (row << 3);
    for (u32 count = 0u; count != 8u; ++count) {
        const u32 choice = static_cast<u32>(s8_at(game, entry));
        ++entry;
        if (choice == 0xFFFFFFFFu) break;
        if (call_pointer(game, word(game, word(game, self) + 0x18u), {self, choice}).v0 != 0u) {
            return choice;
        }
    }
    return 0xFFFFFFFFu;
}

// func_088C7734(this, kind) -> the gear mode this accepts (virtual +0x18): for kind 1, 6 when allowed; for
// kinds 1 and 6, 2 when allowed; else -1.
GT_FUNCTION(0x088C7734u, func_088C7734, Word, (Game &game, u32 self, u32 kind)) {
    if (kind != 1u && kind != 6u) return 0xFFFFFFFFu;
    Frame frame(game, 0x10u);
    if (kind == 1u && call_pointer(game, word(game, word(game, self) + 24u), {self, 6u}).v0 != 0u) {
        return 6u;
    }
    const bool allows_two = call_pointer(game, word(game, word(game, self) + 24u), {self, 2u}).v0 != 0u;
    return allows_two ? 2u : 0xFFFFFFFFu;
}

// func_088C77B4(this, kind): gear_mode for kind 2 with 1 as the fallback mode.
GT_FUNCTION(0x088C77B4u, func_088C77B4, Word, (Game &game, u32 self, u32 kind)) {
    if (kind != 2u && kind != 6u) return 0xFFFFFFFFu;
    Frame frame(game, 0x10u);
    if (kind == 2u && call_pointer(game, word(game, word(game, self) + 24u), {self, 6u}).v0 != 0u) {
        low_word_before(game, 6u); return 6u;
    }
    if (call_pointer(game, word(game, word(game, self) + 24u), {self, 1u}).v0 != 0u) return 1u;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x088C7834u, func_088C7834, Void, (Game &game, u32 self)) {
    put8(game, self + 8u, 0u);
    put(game, self + 4u, 0u);
    put(game, self, 0u);
}

GT_FUNCTION(0x088C7844u, func_088C7844, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    put(game, self, 0u);
    if (source != 0u) {
        put(game, self, source);
        put(game, self + 0xCu, func_08AF6EA8(game, source, 0x08CA0A60u));
        put(game, self + 0x10u, func_08AF6EA8(game, word(game, self), 0x08CA0A70u));
    }
}

GT_FUNCTION(0x088C789Cu, func_088C789C, Void, (Game &)) {
}

// Sets the global flag.
GT_FUNCTION(0x088C78A4u, func_088C78A4, Void, (Game &game)) {
    put(game, 0x08CDD208u, 1u);
}

GT_FUNCTION(0x088C78B4u, func_088C78B4, Void, (Game &game)) {
    func_088C7834(game, 0x08CE30D4u);
}

// Toggles a global flag.
GT_FUNCTION(0x088C78C0u, func_088C78C0, Word, (Game &game)) {
    const u32 flag = 1u - word(game, 0x08CDD208u);
    put(game, 0x08CDD208u, flag);
    return flag;
}

// func_088C97A4 with other constants:
GT_FUNCTION(0x088C78D8u, func_088C78D8, Void, (Game &game, u32, u32, u32 a2)) {
    put(game, 0x08CDD208u, a2 & 255u);
}

// func_088C97B4 with other constants:
GT_FUNCTION(0x088C78E8u, func_088C78E8, Word, (Game &game)) {
    return word(game, 0x08CDD208u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088C78F8u, func_088C78F8, Void, (Game &)) {
}

GT_FUNCTION(0x088C7900u, func_088C7900, Void, (Game &)) {
}

GT_FUNCTION(0x088C7908u, func_088C7908, Void, (Game &game, u32, u32 a1)) {
    func_088C7844(game, 0x08CE30D4u, a1);
}

GT_FUNCTION(0x088C7914u, func_088C7914, Void, (Game &game, float f0)) {
    put(game, 0x08CE30E8u, std::bit_cast<u32>(f0));
}

// 0x088C7920: copies the 3-float vector at source into dest and sets dest.w = 1.0f (f0 = 1.0f).
GT_FUNCTION(0x088C7920u, func_088C7920, Void, (Game &game, u32 source, u32 dest)) {
    float kept_f0 = 0.0f;
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    kept_f0 = 1.0f;
    put(game, dest + 0xCu, bits_of(kept_f0));
    put(game, dest, bits_of(x));
    put(game, dest + 4u, bits_of(y));
    put(game, dest + 8u, bits_of(z));
}

GT_FUNCTION(0x088C7F64u, func_088C7F64, Word, (Game &game)) {
    u32 kept_v1 = 0u;
    kept_v1 = static_cast<u32>(s8_at(game, 0x08CE3BB0u));
    if (kept_v1 == 0u) {
        Frame frame(game, 0x10u);
        if (static_cast<u32>(func_08B6441C(game, 0x08CE3BB0u)) != 0u) {
            if (false) put8(game, 0x08CE3BB8u + 0x4u, static_cast<u8>(0u));
            else put(game, 0x08CE3BB8u + 0x4u, 0u);
            put(game, 0x08CE3BB8u, 0x08CC3438u);
            (void)func_08B64494(game, 0x08CE3BB0u);
            (void)func_08B77B1C(game, 0x088C8940u);
        }
    }
    return 0x08CE3BB8u;
}

// Static-backed setups: func_088C7FD8 (func_088C7908), func_088CA5BC (func_088C97D0).
GT_FUNCTION(0x088C7FD8u, func_088C7FD8, Void, (Game &game, u32 self, u32 arg)) {
    {
        Frame frame(game, 0x20u);
        if (s8_at(game, 0x08CE3BA8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08CE3BA8u)) != 0u) {
            put(game, 0x08CE3BC0u, 0x08CC3468u);
            (void)func_08B64494(game, 0x08CE3BA8u);
            (void)func_08B77B1C(game, 0x088C8954u);
        }
        func_088C7908(game, self, word(game, arg + 0x1Cu));
    }
    func_08AF1DC8(game, word(game, arg + 0x4u), 0x08CE3BC0u, 0x10000u);
}

} // namespace gt::game
