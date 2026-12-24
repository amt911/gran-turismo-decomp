// Structured rewrites of functions from 08ADB314 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADB314 {

using namespace gt::game::structured;

// Returns p when it starts with the "SGXD" tag (0x44584753), otherwise 0 (also 0 for a null p).
void func_08ADB314(Runtime &rt, AllegrexContext &ctx) {
    const u32 p = argument(ctx, 0);
    u32 answer = 0u;
    if (p != 0u && word(rt, p) == 0x44584753u) answer = p;
    give(ctx, answer);
}

// Walks the list at 0x08D40634 from its +4 node: while the node's +8 word is non-negative, calls 0x08ADBA04(node + 8).
// Returns 0, with v1 = the sign flag of the last node looked at.
void func_08ADBAD0(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kHead = 0x08D40634u;
    GuestFrame frame(ctx, 0x10u);
    for (;;) {
        const u32 node = word(rt, kHead + 4u);
        const bool negative = static_cast<s32>(word(rt, node + 8u)) < 0;
        give_pair(ctx, negative ? 0u : node, negative ? 1u : 0u);
        if (negative) break;
        call(rt, ctx, 0x08ADBA04u, {word(rt, node + 8u)});
    }
    give(ctx, 0u);
}

// a0 = self, a1 = index. Looks up self's record 0x08C90E8C (0x08ADB278); when it has a table at +0x68 and the index is in
// 0 .. word(rec+0x6C)-1, answers word(rec+0x14) + word(table + 12*index + 0x10), or 0x08C90E14 when that word is 0; else 0.
void func_08ADC0F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08ADB278u, {self, 0x08C90E8Cu});
    u32 answer = 0u;
    if (record != 0u) {
        const u32 table = word(rt, record + 0x68u);
        if (table != 0u && index >= 0 && index <= signed_of(word(rt, record + 0x6Cu) - 1u)) {
            const u32 offset = word(rt, table + static_cast<u32>(index) * 12u + 0x10u);
            answer = offset != 0u ? word(rt, record + 0x14u) + offset : 0x08C90E14u;
        }
    }
    give(ctx, answer);
}

// a0 = self, a1 = selector, a2 = second, a3 = key. Attribute lookup in self's record 0x08C90EC4 (0x08ADB278), whose +0x14
// is a table base: selector 0/2 name a record (0x08ADBE98 / 0x08ADBFE0) whose +4 offset adds to the base (else 0x08C90E14);
// selector 1 walks 0x08ADBF4C's records (bytes +0x18/+0x19 range, +4 offset, +8 stride) for the first match of key; bad
// selectors return 0 and are reported through 0x08AD83B8 when bit 0 of 0x08CDFB3C is set.
void func_08ADC348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 selector = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 key = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = call(rt, ctx, 0x08ADB278u, {self, 0x08C90EC4u});
    u32 answer = 0u;
    if (record == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    if (word(rt, record + 0x14u) == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    if (selector == 0u) {
        const u32 named = call(rt, ctx, 0x08ADBE98u, {self, second, 0u});
        if (named != 0u) {
            const u32 offset = word(rt, named + 4u);
            answer = offset != 0u ? word(rt, record + 0x14u) + offset : 0x08C90E14u;
        }
    } else if (selector == 1u) {
        const u32 table = call(rt, ctx, 0x08ADBF4Cu, {self, second, frame.at(0u)});
        if (table == 0u) {
            give_pair(ctx, 0u, 0u);
            return;
        }
        const s32 count = signed_of(word(rt, frame.at(0u)));
        if (count > 0) {
            u32 cursor = table;
            for (s32 index = 0; index < count; ++index) {
                const s32 low = s8_at(rt, cursor + 0x18u);
                const s32 high = s8_at(rt, cursor + 0x19u);
                if (!(signed_of(key) < low) && !(high < signed_of(key)) && word(rt, cursor + 4u) != 0u) {
                    answer = word(rt, record + 0x14u) + word(rt, cursor + 4u);
                    break;
                }
                cursor += word(rt, cursor + 8u);
            }
        }
    } else if (selector == 2u) {
        const u32 named = call(rt, ctx, 0x08ADBFE0u, {self, second, key});
        if (named != 0u) {
            const u32 offset = word(rt, named + 4u);
            answer = offset != 0u ? word(rt, record + 0x14u) + offset : 0x08C90E14u;
        }
    } else if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u) {
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90D44u, 0x446u, 0x08C90ED0u, selector});
    }
    give_pair(ctx, answer, answer);
}

// a0 = self, a1 = output pointer (may be 0), a2 = bit mask, a3 = selector. Looks up self's record (0x08ADB278) and walks the
// 8-byte entries at word(rec+0x3C), word(rec+0x40) of them; an entry whose word +8 >> 28 names a set bit of a2 counts, and
// when a1 is set writes word(rec+0x14) + word(entry+0xC) to the next output word. Returns the count (0 with no record/list).
void func_08ADC8DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 output = argument(ctx, 1);
    const u32 mask = argument(ctx, 2);
    const u32 selector = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08ADB278u, {self, selector});
    u32 hits = 0u;
    if (record != 0u) {
        const u32 entries = word(rt, record + 0x3Cu);
        if (entries != 0u) {
            const s32 bound = signed_of(word(rt, record + 0x40u));
            if (bound > 0) {
                u32 entry = entries;
                u32 out = output;
                for (s32 index = 0; index < bound; ++index) {
                    const u32 shift = word(rt, entry + 8u) >> 28;
                    if (((static_cast<s32>(mask) >> shift) & 1u) != 0u) {
                        ++hits;
                        if (output != 0u) put(rt, out, word(rt, record + 0x14u) + word(rt, entry + 0xCu));
                        out += 4u;
                    }
                    entry += 8u;
                }
            }
        }
    }
    give(ctx, hits);
}

// Forwards to 0x08ADC8DC(a0, a1, 0x40, 0x08C90F28) and returns its result.
void func_08ADC9AC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ADC8DCu, {argument(ctx, 0), argument(ctx, 1), 0x40u, 0x08C90F28u});
}

// a0 = self, a1 = index, a2 = output pointer. Looks up self's record 0x08C90FD0 (0x08ADB278); when it has a table at +0x28
// and the index is in 0 .. word(rec+0x30)-1, stores word(table + 8*index + 8) at *a2 and answers word(rec+0x14) +
// word(table + 8*index + 0xC); otherwise answers 0.
void func_08ADCEC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const s32 index = signed_of(argument(ctx, 1));
    const u32 out = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = call(rt, ctx, 0x08ADB278u, {self, 0x08C90FD0u});
    u32 answer = 0u;
    if (record != 0u) {
        const u32 table = word(rt, record + 0x28u);
        if (table != 0u && index >= 0 && index <= signed_of(word(rt, record + 0x30u) - 1u)) {
            const u32 entry = table + static_cast<u32>(index) * 8u;
            put(rt, out, word(rt, entry + 8u));
            answer = word(rt, record + 0x14u) + word(rt, entry + 0xCu);
        }
    }
    give(ctx, answer);
}

// a0 = self. Drops the counter at 0x08D40640 when self->+0x78 is set; when self->+0x70 is set drops 0x08D40648 and calls
// 0x08ADD504(self); then, unless 0x08D40640 or 0x08D40644 is positive, calls 0x08ADEB40(0).
void func_08ADD674(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kCounters = 0x08D40628u;
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x78u) != 0u) put(rt, kCounters + 0x40u, word(rt, kCounters + 0x40u) - 1u);
    if (word(rt, self + 0x70u) != 0u) {
        put(rt, kCounters + 0x48u, word(rt, kCounters + 0x48u) - 1u);
        call(rt, ctx, 0x08ADD504u, {self});
    }
    const u32 first = word(rt, kCounters + 0x40u);
    if (static_cast<s32>(first) > 0) {
        give(ctx, first);
        return;
    }
    const u32 second = word(rt, kCounters + 0x44u);
    if (static_cast<s32>(second) > 0) {
        give(ctx, second);
        return;
    }
    call(rt, ctx, 0x08ADEB40u, {0u});
}

// a0 = self, f12 = addend. Calls 0x08AE0968(halfword at +0xEA) and tests bit 1 of the answer: with the byte at +0xE8 set
// and the bit set it adds addend to the float at +0xFC and clears the byte; with the byte clear and the bit clear it sets the
// byte. v0 = v1 = 1 when it did one of those, else 0.
void func_08ADE52C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float addend = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AE0968u, {static_cast<u32>(s16_at(rt, self + 0xEAu))});
    const bool armed = u8_at(rt, self + 0xE8u) != 0u;
    const bool bit = (given(ctx) & 2u) != 0u;
    u32 result = 0u;
    if (armed) {
        if (bit) {
            put_float(rt, self + 0xFCu, float_at(rt, self + 0xFCu) + addend);
            put8(rt, self + 0xE8u, 0u);
            result = 1u;
        }
    } else if (!bit) {
        put8(rt, self + 0xE8u, 1u);
        result = 1u;
    }
    give_pair(ctx, result, result);
}

// Calls 0x08ADFB98(0) and returns its result.
void func_08ADFC40(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08ADFB98u, {0u});
}

// a0 = pointer table, a1 = count, a2 = argument. For count entries (when positive) calls 0x08ADFCEC(*table[i], a2).
void func_08ADFD8C(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 arg = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (count <= 0) return;
    u32 cursor = table;
    for (s32 index = 0; index < count; ++index) {
        call(rt, ctx, 0x08ADFCECu, {word(rt, cursor), arg});
        cursor += 4u;
    }
}

} // namespace st_08ADB314
} // namespace gt::game

GT_DECOMP(0x08ADB314u, gt::game::st_08ADB314::func_08ADB314, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBAD0u, gt::game::st_08ADB314::func_08ADBAD0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC0F8u, gt::game::st_08ADB314::func_08ADC0F8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC348u, gt::game::st_08ADB314::func_08ADC348, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC8DCu, gt::game::st_08ADB314::func_08ADC8DC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADC9ACu, gt::game::st_08ADB314::func_08ADC9AC, gt::ReturnKind::Word);
GT_DECOMP(0x08ADCEC4u, gt::game::st_08ADB314::func_08ADCEC4, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD674u, gt::game::st_08ADB314::func_08ADD674, gt::ReturnKind::Word);
GT_DECOMP(0x08ADE52Cu, gt::game::st_08ADB314::func_08ADE52C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFC40u, gt::game::st_08ADB314::func_08ADFC40, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFD8Cu, gt::game::st_08ADB314::func_08ADFD8C, gt::ReturnKind::Word);
