// Structured rewrites of functions from 08ADB314 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D40.hpp"
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Returns p when it starts with the "SGXD" tag (0x44584753), otherwise 0 (also 0 for a null p).
GT_FUNCTION(0x08ADB314u, func_08ADB314, Word, (Game &game, Ptr<u32> p)) {
    Ptr<u32> answer = 0u;
    if (p != 0u && *p == 0x44584753u) answer = p;
    return answer;
}

// Walks the list at 0x08D40634 from its +4 node: while the node's +8 word is non-negative, calls 0x08ADBA04(node + 8).
// Returns 0, with v1 = the sign flag of the last node looked at.
GT_FUNCTION(0x08ADBAD0u, func_08ADBAD0, Void, (Game &game)) {
    constexpr u32 kHead = &g_08D40634;
    GT_FRAME(0x10u);
    for (;;) {
        const Ptr<Object_08ADBAD0_node> node = word(game, kHead + 4u);
        const bool negative = static_cast<s32>(node->f8) < 0;
        if (negative) break;
        func_08ADBA04(game, node->f8);
    }
}

// a0 = self, a1 = index. Looks up self's record 0x08C90E8C (0x08ADB278); when it has a table at +0x68 and the index is in
// 0 .. word(rec+0x6C)-1, answers word(rec+0x14) + word(table + 12*index + 0x10), or 0x08C90E14 when that word is 0; else 0.
GT_FUNCTION(0x08ADC0F8u, func_08ADC0F8, Word, (Game &game, u32 self, s32 index)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADC0F8_record> record = func_08ADB278(game, self, text_08C90E8C);
    Ptr<s8> answer = 0u;
    if (record != 0u) {
        const Ptr<Object_08ADC0F8_table> table = record->f68;
        if (table != 0u && index >= 0 && index <= signed_of(record->f6C - 1u)) {
            const u32 offset = table->f10[index].f0;
            answer = offset != 0u ? record->f14 + offset : table_08C90E14.address;
        }
    }
    return answer;
}

// a0 = self, a1 = selector, a2 = second, a3 = key. Attribute lookup in self's record 0x08C90EC4 (0x08ADB278), whose +0x14
// is a table base: selector 0/2 name a record (0x08ADBE98 / 0x08ADBFE0) whose +4 offset adds to the base (else 0x08C90E14);
// selector 1 walks 0x08ADBF4C's records (bytes +0x18/+0x19 range, +4 offset, +8 stride) for the first match of key; bad
// selectors return 0 and are reported through 0x08AD83B8 when bit 0 of 0x08CDFB3C is set.
GT_FUNCTION(0x08ADC348u, func_08ADC348, Word, (Game &game, u32 self, u32 selector, u32 second, u32 key)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08ADBF4C_2, local_0, 0u);
    const Ptr<Object_08ADC348_record> record = func_08ADB278(game, self, text_08C90EC4);
    Ptr<u8> answer = 0u;
    if (record == 0u) {
        return 0u;
    }
    if (record->f14 == 0u) {
        return 0u;
    }
    if (selector == 0u) {
        const Ptr<Object_08ADC348_named> named = func_08ADBE98(game, self, second, 0u);
        if (named != 0u) {
            const u32 offset = named->f4;
            answer = offset != 0u ? record->f14 + offset : table_08C90E14.address;
        }
    } else if (selector == 1u) {
        const Ptr<Object_08ADC348_cursor> table = func_08ADBF4C(game, self, second, &local_0);
        if (table == 0u) {
            return 0u;
        }
        const s32 count = signed_of(local_0.f0);
        if (count > 0) {
            u32 cursor = table;
            for (s32 index = 0; index < count; ++index) {
                const s32 low = s8_at(game, cursor + 0x18u);
                const s32 high = s8_at(game, cursor + 0x19u);
                if (!(signed_of(key) < low) && !(high < signed_of(key)) && word(game, cursor + 4u) != 0u) {
                    answer = record->f14 + word(game, cursor + 4u);
                    break;
                }
                cursor += word(game, cursor + 8u);
            }
        }
    } else if (selector == 2u) {
        const Ptr<Object_08ADC348_named_v2> named = func_08ADBFE0(game, self, second, key);
        if (named != 0u) {
            const u32 offset = named->f4;
            answer = offset != 0u ? record->f14 + offset : table_08C90E14.address;
        }
    } else if ((g_08CDFB3C->f0 & 1u) != 0u) {
        func_08AD83B8(game, g_08CDFB40->f0, text_08C90D44, 0x446u, text_08C90ED0, selector);
    }
    return answer;
}

// a0 = self, a1 = output pointer (may be 0), a2 = bit mask, a3 = selector. Looks up self's record (0x08ADB278) and walks the
// 8-byte entries at word(rec+0x3C), word(rec+0x40) of them; an entry whose word +8 >> 28 names a set bit of a2 counts, and
// when a1 is set writes word(rec+0x14) + word(entry+0xC) to the next output word. Returns the count (0 with no record/list).
GT_FUNCTION(0x08ADC8DCu, func_08ADC8DC, Word, (Game &game, u32 self, Ptr<u32> output, u32 mask, u32 selector)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADC4E0_block> record = func_08ADB278(game, self, selector);
    u32 hits = 0u;
    if (record != 0u) {
        const Ptr<Object_08ADC8DC_entries> entries = record->f3C;
        if (entries != 0u) {
            const s32 bound = signed_of(record->f40);
            if (bound > 0) {
                u32 entry = entries;
                Ptr<u32> out = output;
                for (s32 index = 0; index < bound; ++index) {
                    const u32 shift = word(game, entry + 8u) >> 28;
                    if (((static_cast<s32>(mask) >> shift) & 1u) != 0u) {
                        ++hits;
                        if (output != 0u) *out = record->f14 + word(game, entry + 0xCu);
                        ++out;
                    }
                    entry += 8u;
                }
            }
        }
    }
    return hits;
}

// Forwards to 0x08ADC8DC(self, output, 0x40, 0x08C90F28) and returns its result.
GT_FUNCTION(0x08ADC9ACu, func_08ADC9AC, Word, (Game &game, u32 self, Ptr<u32> output, u32, u32, u32, u32, u32, u32)) {
    GT_FRAME(0x10u);
    return func_08ADC8DC(game, self, output, 0x40u, text_08C90F28);
}

// a0 = self, a1 = index, a2 = output pointer. Looks up self's record 0x08C90FD0 (0x08ADB278); when it has a table at +0x28
// and the index is in 0 .. word(rec+0x30)-1, stores word(table + 8*index + 8) at *a2 and answers word(rec+0x14) +
// word(table + 8*index + 0xC); otherwise answers 0.
GT_FUNCTION(0x08ADCEC4u, func_08ADCEC4, Word, (Game &game, u32 self, s32 index, Ptr<u32> out)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ADCDE8_found> record = func_08ADB278(game, self, text_08C90FD0);
    u32 answer = 0u;
    if (record != 0u) {
        const Ptr<Object_08ADCDE8_table> table = record->f28;
        if (table != 0u && index >= 0 && index <= signed_of(record->f30 - 1u)) {
            *out = table->f8[index].f0;
            answer = record->f14 + table->f8[index].f4;
        }
    }
    return answer;
}

// a0 = self. Drops the counter at 0x08D40640 when self->+0x78 is set; when self->+0x70 is set drops 0x08D40648 and calls
// 0x08ADD504(self); then, unless 0x08D40640 or 0x08D40644 is positive, calls 0x08ADEB40(0).
GT_FUNCTION(0x08ADD674u, func_08ADD674, Void, (Game &game, Ptr<Object_08ADD674> self, Ptr<Object_08ADD674>, Ptr<Object_08ADD674>, Ptr<Object_08ADD674>)) {
    constexpr u32 kCounters = &g_08D40628;
    GT_FRAME(0x10u);
    if (self->f78 != 0u) put(game, kCounters + 0x40u, word(game, kCounters + 0x40u) - 1u);
    if (self->f70 != 0u) {
        put(game, kCounters + 0x48u, word(game, kCounters + 0x48u) - 1u);
        func_08ADD504(game);
    }
    const u32 first = word(game, kCounters + 0x40u);
    if (static_cast<s32>(first) > 0) {
        return;
    }
    const u32 second = word(game, kCounters + 0x44u);
    if (static_cast<s32>(second) > 0) {
        return;
    }
    func_08ADEB40(game, 0u);
}

// a0 = self, f12 = addend. Calls 0x08AE0968(halfword at +0xEA) and tests bit 1 of the answer: with the byte at +0xE8 set
// and the bit set it adds addend to the float at +0xFC and clears the byte; with the byte clear and the bit clear it sets the
// byte. v0 = v1 = 1 when it did one of those, else 0.
GT_FUNCTION(0x08ADE52Cu, func_08ADE52C, Word, (Game &game, Ptr<Object_08ADDF88> self, float addend)) {
    GT_FRAME(0x20u);
    const u32 answer = func_08AE0968(game, static_cast<u32>(self->fEA));
    const bool armed = u8(self->fE8) != 0u;
    const bool bit = (answer & 2u) != 0u;
    u32 result = 0u;
    if (armed) {
        if (bit) {
            self->fFC += addend;
            self->fE8 = 0u;
            result = 1u;
        }
    } else if (!bit) {
        self->fE8 = 1u;
        result = 1u;
    }
    return result;
}

// Calls 0x08ADFB98(0) and returns its result.
GT_FUNCTION(0x08ADFC40u, func_08ADFC40, Void, (Game &game, float amount)) {
    GT_FRAME(0x10u);
    func_08ADFB98(game, 0u, amount);
}

// a0 = pointer table, a1 = count, a2 = argument. For count entries (when positive) calls 0x08ADFCEC(*table[i], a2).
GT_FUNCTION(0x08ADFD8Cu, func_08ADFD8C, Void, (Game &game, Ptr<u32> table, s32 count, u32 arg)) {
    GT_FRAME(0x10u);
    if (count <= 0) return;
    Ptr<u32> cursor = table;
    for (s32 index = 0; index < count; ++index) {
        func_08ADFCEC(game, *cursor, arg);
        ++cursor;
    }
}

} // namespace gt::game
