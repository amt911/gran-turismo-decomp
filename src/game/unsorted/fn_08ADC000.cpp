// Functions from 08ADC000 on, in address order.
#include "gt/types/08AD.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Looks the name up through func_08ADB278; a found object's word at +0x14 plus the argument, unless either is zero.
GT_FUNCTION(0x08ADC17Cu, func_08ADC17C, Word, (Game &game, u32 self, u32 arg, u32, u32, u32, u32, u32, u32)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08ADC17C_found> found = func_08ADB278(game, self, 0x08C90E98u);
        if (found != 0u) {
            const u32 value = found->f14;
            if (value != 0u && arg != 0u) result = value + arg;
        }
    }
    return result;
}

// func_08ADC1CC(x) -> whether the record func_08ADB278(x, 0) was idle (signed byte +0x10 clear); then one
// more at its +0x198, inside func_08AEB808 / func_08AEB82C.
GT_FUNCTION(0x08ADC1CCu, func_08ADC1CC, Word, (Game &game, u32 x)) {
    Frame frame(game, 0x10u);
    (void)func_08AEB808(game);
    const Ptr<Object_08ADC1CC_record> record = func_08ADB278(game, x, 0u);
    u32 result = 0u;
    if (record != 0u && record->f10 == 0u) {
        record->f198 += 1u;
        result = 1u;
    }
    (void)func_08AEB82C(game);
    return result;
}

// func_08ADC230(x): one less at +0x198 of record func_08ADB278(x, 0), inside func_08AEB808 / func_08AEB82C.
GT_FUNCTION(0x08ADC230u, func_08ADC230, Word, (Game &game, u32 x)) {
    Frame frame(game, 0x10u);
    (void)func_08AEB808(game);
    const Ptr<Object_08ADC230_record> record = func_08ADB278(game, x, 0u);
    if (record != 0u) record->f198 -= 1u;
    return func_08AEB82C(game);
}

// Looks the name `key` up in the sorted table of `owner` (8-byte entries, binary search); returns 1 when it was found and known.
// Types 3-6 store 0 / 0x10 / 0x11 / 0x12 in out_type and the halfword +0 in out_index; types 1-2 store the type in out_type,
// the low 12 bits of the halfword +2 in out_index and the halfword +0 in out_value. A null or empty key returns 0 at once.
GT_FUNCTION(0x08ADC4E0u, func_08ADC4E0, Word, (Game &game, u32 owner, Ptr<u8> key, Ptr<u32> out_type, u32 out_index, u32 out_value)) {
    Frame frame(game, 0x40u);
    put(game, frame.at(4u), out_index);
    put(game, frame.at(8u), out_value);
    put(game, frame.at(0u), owner);
    put(game, frame.at(0xCu), 0u);  // the answer
    if (key == 0u || *key == 0u) return 0u;
    const auto finish = [&]() {
        func_08ADC230(game, word(game, frame.at(0u)));
        return word(game, frame.at(0xCu));
    };
    if (func_08ADC1CC(game, owner) == 0u) return finish();
    const Ptr<Object_08ADC4E0_block> block = func_08ADB278(game, word(game, frame.at(0u)), 0x08C90EECu);
    if (block == 0u || block->f3C == 0u) return finish();
    if (out_type != 0u) *out_type = 0xFFFFFFFFu;
    // The two other outputs live in the frame, where the callees may change them: read them again at every use.
    if (word(game, frame.at(4u)) != 0u) put(game, word(game, frame.at(4u)), 0u);
    if (word(game, frame.at(8u)) != 0u) put(game, word(game, frame.at(8u)), 0u);
    s32 high = signed_of(block->f40 - 1u);
    if (high < 0) return finish();
    s32 low = 0;
    u32 middle = 0u;
    Ptr<Object_08ADC4E0_entry_field> entry_field = 0u;
    for (;;) {
        middle = static_cast<u32>(low) + static_cast<u32>(signed_of(static_cast<u32>(high) - static_cast<u32>(low)) >> 1);
        entry_field = address_of(block->f3C->f0[middle + 1u]);
        const s32 order = signed_of(gt_libc_strcmp(game, block->f14 + entry_field->f4, key));
        if (order > 0) {
            high = signed_of(middle - 1u);
        } else {
            low = signed_of(middle + 1u);
            if (order == 0) break;
        }
        if (high < low) return finish();
    }
    Ptr<Object_08ADC4E0_entry_field> field = entry_field;
    u32 kind = field->f0 >> 28;
    if (kind == 0u) {
        bool found = false;
        if (static_cast<s32>(middle) > 0) {
            const Ptr<Object_08ADC4E0_entry_field> previous = address_of(block->f3C->f0[middle]);
            if (gt_libc_strcmp(game, block->f14 + previous->f4, key) == 0u) {
                field = previous;
                kind = field->f0 >> 28;
                found = true;
            }
        }
        if (!found) {
            if (!(static_cast<s32>(middle) < signed_of(block->f40 - 1u))) return finish();
            field = address_of(block->f3C->f0[middle + 2u]);
            if (gt_libc_strcmp(game, block->f14 + field->f4, key) != 0u) return finish();
            kind = field->f0 >> 28;
        }
    }
    if (kind >= 7u) return finish();
    if (kind == 1u || kind == 2u) {
        if (out_type != 0u) *out_type = kind == 1u ? 1u : 2u;
        if (word(game, frame.at(4u)) != 0u) put(game, word(game, frame.at(4u)), static_cast<u32>(s16_at(game, field + 2u)) & 0xFFFu);
        if (word(game, frame.at(8u)) != 0u) put(game, word(game, frame.at(8u)), u16_at(game, field));
        put(game, frame.at(0xCu), 1u);
    } else if (kind >= 3u && kind <= 6u) {
        if (out_type != 0u) *out_type = kind == 3u ? 0u : 0xCu + kind;
        if (word(game, frame.at(4u)) != 0u) put(game, word(game, frame.at(4u)), u16_at(game, field));
        put(game, frame.at(0xCu), 1u);
    }
    return finish();
}

// Whether the chosen count of an entry is positive.
GT_FUNCTION(0x08ADC868u, func_08ADC868, Word, (Game &game, u32 self, s32 which, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADC868_found> found = func_08ADB278(game, self, 0x08C90F14u);
    u32 result = 0u;
    if (found != 0u) {
        if (which == 1) {
            result = 0 < static_cast<s32>(found->f20) ? 1u : 0u;
        } else if (which == 2) {
            result = 0 < static_cast<s32>(found->f38) ? 1u : 0u;
        } else if (which == 0) {
            result = 0 < static_cast<s32>(found->f30) ? 1u : 0u;
        }
    }
    return result;
}

// func_08ADC988(a, b) -> func_08ADC8DC(a, b, 14, the table at 0x08C90F1C).
GT_FUNCTION(0x08ADC988u, func_08ADC988, Word, (Game &game, u32 a0, Ptr<u32> a1)) {
    Frame frame(game, 0x10u);
    return func_08ADC8DC(game, a0, a1, 14u, 0x08C90F1Cu);
}

GT_FUNCTION(0x08ADCA00u, func_08ADCA00, Word, (Game &game, u32 self, s32 index, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADCA00_r> r = func_08ADB278(game, self, 0x08C90F44u);
    u32 ret = 0u;
    if (r != 0u) {
        const Ptr<Object_08ADCA00_entry> table = r->f24;
        if (table != 0u && index >= 0) {
            const s32 limit = static_cast<s32>(r->f30 - 1u);  // addiu wraps
            if (!(limit < index)) {
                const Ptr<Object_08ADCA00_entry> entry = table + static_cast<u32>(index) * 56u;
                ret = (~entry->f2C) >> 31;
            }
        }
    }
    return ret;
}

// 0x08ADCA78 (a0 = lookup object, a1 = signed index, a2 = output): 0x08ADB278(a0, 0x08C90F50) answers an object whose
// +0x24 is the table (0x38-byte entries) and +0x30 the count; a null object, empty table, negative index or index past
// count - 1 answers 0. With a null output the answer is 1; otherwise the entry (+8) is copied into nine words: two
// signed bytes from +0x10 / +0x11, the word +0x14, the two spans +0x2C - +0x24 (the first one -1 when +0x2C is
// negative, and then +0xC from +0x28 instead of +0x30), +0x18, +0x1C, +0x38, and +0x34 scaled by the signed byte
// +0x11 unless +0x10 is 4 or 6.
GT_FUNCTION(0x08ADCA78u, func_08ADCA78, Word, (Game &game, u32 a0, u32 index, Ptr<Object_08ADCA78_2> out, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADCA78_found> found = func_08ADB278(game, a0, 0x08C90F50u);
    if (found == 0u) {
        return 0u;
    }
    const Ptr<Object_08ADCA78_entry> table = found->f24;
    if (table == 0u || static_cast<s32>(index) < 0) {
        return 0u;
    }
    if (static_cast<s32>(found->f30 - 1u) < static_cast<s32>(index)) {
        return 0u;
    }
    const Ptr<Object_08ADCA78_entry> entry = table + static_cast<u32>(index) * 0x38u;
    if (out == 0u) {
        return 1u;
    }
    const Ptr<Object_08ADCA78_at_> at = address_of(entry->f8);
    const s32 kind = at->f8;
    out->f0 = static_cast<u32>(kind);
    out->f4 = static_cast<u32>(at->f9);
    out->f8 = at->fC;
    const s32 span = static_cast<s32>(at->f24);
    if (span < 0) {
        out->f10 = 0xFFFFFFFFu;
        out->fC = at->f20 - at->f1C;
    } else {
        out->f10 = static_cast<u32>(span) - at->f1C;
        out->fC = at->f28 - at->f1C;
    }
    out->f14 = at->f10;
    out->f18 = at->f14;
    out->f1C = at->f30;
    u32 scaled = at->f2C;
    if (kind != 4 && kind != 6) {
        // `mult` / `mflo`: the low 32 bits of the signed product, without C++ signed-overflow UB.
        const auto product = static_cast<s64>(static_cast<s32>(scaled)) * at->f9;
        scaled = static_cast<u32>(static_cast<u64>(product) & 0xFFFFFFFFu);
    }
    out->f20 = scaled;
    return 1u;
}

// The word at +4 of the record an indexed entry points to; the count for a negative index, else 0.
GT_FUNCTION(0x08ADCB94u, func_08ADCB94, Word, (Game &game, u32 self, s32 index, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const Ptr<Object_08ADBFE0_object> object = func_08ADB278(game, self, 0x08C90F5Cu);
    u32 result = 0u;
    if (object != 0u) {
        const Ptr<Object_08ADBFE0_table> entries = object->f34;
        if (entries != 0u) {
            const s32 count = static_cast<s32>(object->f38);
            if (index < count) {
                if (index < 0) {
                    result = static_cast<u32>(count);
                } else {
                    const u32 offset = entries->f8[index];
                    if (offset != 0u) result = word(game, object->f14 + offset + 0x4u);
                }
            }
        }
    }
    return result;
}

// 0x08ADCC14: flag lookup: obj = find(a0, key); two tables inside it are indexed by a1 then a2; returns the low bit of the
// final entry, or 0 when any index or entry is out of range.
GT_FUNCTION(0x08ADCC14u, func_08ADCC14, Word, (Game &game, u32 a0, s32 index1, s32 index2, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADBFE0_object> obj = func_08ADB278(game, a0, 0x08C90F68u);
    u32 result = 0u;
    do {
        if (obj == 0u) break;
        const Ptr<Object_08ADBFE0_table> table = obj->f34;
        if (table == 0u) break;
        if (index1 < 0) break;
        if (static_cast<s32>(obj->f38) - 1 < index1) break;
        const u32 entry1 = table->f8[index1];
        if (entry1 == 0u) break;
        const u32 base = obj->f14;
        if (index2 < 0) break;
        const Ptr<Object_08ADCC14_cell> cell = base + entry1;
        if (static_cast<s32>(cell->f4) - 1 < index2) break;
        const u32 entry2 = cell->f8[index2];
        if (entry2 != 0u) result = word(game, base + entry2) & 1u;
    } while (false);
    return result;
}

// Sets the halfword at +0x12 when the value is in -1..31, else reports it.
GT_FUNCTION(0x08ADCCD4u, func_08ADCCD4, Void, (Game &game, u32 self, u32 value, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    const Ptr<Object_08ADCCD4_object> object = func_08ADB278(game, self, 0x08C90F74u);
    const bool valid = value + 1u < 0x21u;
    if (object == 0u) return;
    if (valid) {
        object->f12 = static_cast<u16>(value);
        return;
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) == 0u) return;
    func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90D44u, 0x5CEu, 0x08C90F80u, value);
}

GT_FUNCTION(0x08ADCD54u, func_08ADCD54, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADCD54_found> found = func_08ADB278(game, a0, 0x08C90F9Cu);
    s32 value = -1;
    if (found != 0u) value = static_cast<s16>(found->f12);
    return static_cast<u32>(value);
}

// 0x08ADCD84 (a0 = index, a1 = table index): the table at 0x08ADB278(a0, 0x08C90FA8); v0 = the word at +8 of entry
// `a1` (8 bytes each) of its +0x28 array, when the array exists and 0 <= a1 <= count-1 (signed), else 0.
GT_FUNCTION(0x08ADCD84u, func_08ADCD84, Word, (Game &game, u32 a0, u32 index, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADCD84_table> table = func_08ADB278(game, a0, 0x08C90FA8u);
    u32 value = 0u;
    if (table != 0u) {
        const Ptr<Object_08ADCD84_entries> entries = table->f28;
        if (entries != 0u && static_cast<s32>(index) >= 0) {
            const u32 last = table->f30 - 1u;
            if (!(static_cast<s32>(last) < static_cast<s32>(index))) value = entries->f8[index].f0;
        }
    }
    return value;
}

// 0x08ADCDE8 (a0 = self, a1 = row, a2 = column, a3 = three-word out or 0): a name lookup (a1 = 0x08C90FBC); the
// lookup's +0x28 is the row table (8-byte rows, +8 = cell count, +0xC = byte offset), its +0x14 the cell base and the
// cells 12 bytes each. v0 = 1 when a cell was copied out, else 0; a null out still answers 1.
GT_FUNCTION(0x08ADCDE8u, func_08ADCDE8, Word, (Game &game, u32 a0, s32 row, s32 column, Ptr<Object_08ADCDE8_3> out, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADCDE8_found> found = func_08ADB278(game, a0, 0x08C90FBCu);
    u32 answer = 0u;
    if (found != 0u) {
        const Ptr<Object_08ADCDE8_table> table = found->f28;
        if (table != 0u && row >= 0 && !(static_cast<s32>(found->f30 - 1u) < row)) {
            if (column >= 0) {
                if (!(static_cast<s32>(table->f8[row].f0 - 1u) < column)) {
                    const u32 base = found->f14;
                    const Ptr<Object_08ADCDE8_cell> cell = base + table->f8[row].f4 + static_cast<u32>(column) * 12u;
                    if (out != 0u) {
                        out->f0 = base + cell->f0;
                        out->f4 = cell->f4;
                        out->f8 = cell->f8;
                    }
                    answer = 1u;
                }
            }
        }
    }
    return answer;
}

GT_FUNCTION(0x08ADD2ACu, func_08ADD2AC, Void, (Game &game, Ptr<Object_08ADD2AC> self)) {
    for (const u32 offset : {0x10u, 0u, 4u, 8u, 0xCu}) put(game, self + offset, 0u);
}

// 0x08ADD41C
GT_FUNCTION(0x08ADD41Cu, func_08ADD41C, Void, (Game &game, Ptr<Object_08ADD2C4_1> self)) {
    Ptr<Object_08ADD41C_answer_2> answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x30u);
    constexpr u32 kTable = 0x08D40628u;
    const Ptr<Object_08ADD2AC> lock = address_of(self->f78);
    func_08ADD2AC(game, lock);
    const Ptr<u8> name = self->f18;
    if (name == 0u) return;
    answer = static_cast<u32>(static_cast<s8>(*name));
    if (answer == 0u) return;
    Frame list(game, (((word(game, kTable + 8u) << 2) + 0xFu) & ~0xFu));
    const u32 count = func_08ADB39C(game, list.at(0x0u));
    if (static_cast<s32>(count) <= 0) return;
    u32 cursor = list.at(0x0u);
    for (u32 left = count; left != 0u; --left, cursor += 4u) {
        const Ptr<Object_08ADD2C4_1> entry = word(game, cursor);
        answer_2 = entry->f70;
        if (answer_2 != 0u) {
            const u32 added = func_08ADD2C4(game, lock, entry, self->f18);
            put(game, kTable + 0x40u, word(game, kTable + 0x40u) + added);
        }
    }
}

// 0x08ADD504
GT_FUNCTION(0x08ADD504u, func_08ADD504, Void, (Game &game)) {
    Ptr<Object_08ADD41C_answer_2> answer = 0u;
    Frame frame(game, 0x30u);
    constexpr u32 kTable = 0x08D40628u;
    constexpr u32 kLock = 0x08D40654u;
    func_08ADD2AC(game, kLock);
    const u32 capacity = word(game, kTable + 8u);
    put(game, kTable + 0x40u, 0u);
    put(game, kTable + 0x44u, 0u);
    Frame list(game, (((capacity << 2) + 0xFu) & ~0xFu));
    const u32 count = func_08ADB39C(game, list.at(0x0u));
    if (static_cast<s32>(count) <= 0) return;
    u32 cursor = list.at(0x0u);
    for (u32 left = count; left != 0u; --left, cursor += 4u) {
        const Ptr<Object_08ADD2C4_1> entry = word(game, cursor);
        func_08ADD41C(game, entry);
        answer = entry->f70;
        if (answer != 0u) {
            const u32 added = func_08ADD2C4(game, kLock, entry, 0x08C90E14u);
            put(game, kTable + 0x44u, word(game, kTable + 0x44u) + added);
        }
    }
}

// func_08ADD5E0(this): a pending this (+0x70) is flushed first (func_08ADD504, counted at 0x08D40670);
// then func_08ADD41C(this) while that count is positive and func_08ADEB40(1) when either queue
// (0x08D40668 / 0x08D4066C) has work.
GT_FUNCTION(0x08ADD5E0u, func_08ADD5E0, Void, (Game &game, Ptr<Object_08ADD2C4_1> self)) {
    constexpr u32 kState = 0x08D40628u;
    Frame frame(game, 0x10u);
    if (self->f70 != 0u) {
        (void)func_08ADD504(game);
        put(game, kState + 72u, word(game, kState + 72u) + 1u);
    }
    if (static_cast<s32>(word(game, kState + 72u)) > 0) (void)func_08ADD41C(game, self);
    if (static_cast<s32>(word(game, kState + 64u)) > 0 || static_cast<s32>(word(game, kState + 68u)) > 0)
        func_08ADEB40(game, 1u);
}

// 0x08ADD800 (a0 key, a1 value): a byte from a table of ids, found by string. A key >= 0 with a non-empty per-record
// table (the count at 0x08D4062C + 0x40, i.e. 0x08D40668) looks the id up in 0x08ADB278's record; the record's list at
// +0x78 is searched by 0x08ADD6FC(record + 0x78, value, &out0, &out1) whose first word is the byte offset and whose
// second word is -1 when nothing matched. With no record, or with no match, the same search runs on the shared table
// 0x08D40628's list at +0x2C when its count (+0x44) is positive. A match returns the byte at offset + out0; otherwise
// the byte 0x80 when out1 is negative, else out1 itself.
GT_FUNCTION(0x08ADD800u, func_08ADD800, Word, (Game &game, u32 key, Ptr<u8> value)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08ADD800_table> table = 0x08D40628u;
    put(game, frame.at(4u), 0xFFFFFFFFu);
    u32 offset = 0u;
    bool found = false;
    if (static_cast<s32>(key) >= 0 && static_cast<s32>(table->f40) > 0) {
        const Ptr<Object_08ADD800_record> record = func_08ADB278(game, key, 0u);
        if (record != 0u) {
            offset = func_08ADD6FC(game, address_of(record->f78), value, frame.at(0u), frame.at(4u));
            found = offset != 0u;
        }
    }
    if (!found && static_cast<s32>(table->f44) > 0) {
        offset = func_08ADD6FC(game, address_of(table->f2C), value, frame.at(0u), frame.at(4u));
        found = offset != 0u;
    }
    u32 result;
    if (found) {
        result = u8_at(game, offset + word(game, frame.at(0u)));
    } else {
        const u32 fallback = word(game, frame.at(4u));
        result = static_cast<s32>(fallback) < 0 ? 0x80u : fallback;
    }
    return result;
}

// Looks name up in table table_id (func_08ADB278) and copies its text into the string at output: a name in [word +0x3C, word +0x4C)
// is used as is, others are strcmp'd against the word +0x40 entries. Copies name+strlen+1 if word +0x44, then word +0x48.
GT_FUNCTION(0x08ADD8D8u, func_08ADD8D8, Void, (Game &game, u32 table_id, Ptr<u8> name, Ptr<u32> output)) {
    Frame frame(game, 0x20u);
    const u32 guard = (table_id >> 31u) | (name < 1u ? 1u : 0u);
    *output = 0u;
    if (guard != 0u) return;
    const Ptr<Object_08ADC4E0_block> table = func_08ADB278(game, table_id, 0u);
    if (table == 0u) return;
    if (table->f3C == 0u) return;
    const s32 name_number = signed_of(name);
    // Names from the first count up to the second one are used as they are; the others are searched.
    const bool direct = name_number >= s32_at(game, table + 0x3Cu) && name_number < table->f4C;
    if (!direct) {
        s32 count = signed_of(table->f40);
        s32 index = 0;
        bool matched = false;
        while (!matched && index < count) {
            const Ptr<Object_08ADC8DC_entries> entries = table->f3C;
            const u32 text = entries->f0[index + 1u].f4;
            const Ptr<u8> candidate = text != 0u ? table->f14 + text : 0x08C90E14u;
            const u32 compared = gt_libc_strcmp(game, candidate, name);
            count = signed_of(table->f40);
            if (compared == 0u) {
                name = candidate;
                matched = true;
            } else {
                ++index;
            }
        }
        if (index >= count) return;
    }
    if (table->f44 != 0u) {
        u32 end = name;
        while (*Ptr<u8>{end} != 0u) ++end;
        func_08ADDBE8(game, output, end + 1u);
    }
    const Ptr<u8> alternative = table->f48;
    if (alternative == 0u) return;
    func_08ADDBE8(game, output, alternative);
}

// The looked-up value when its flag bit is set, else a default string.
GT_FUNCTION(0x08ADDA2Cu, func_08ADDA2C, Word, (Game &game, u32 a0, Ptr<u8> a1, u32, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x30u);
    func_08ADD8D8(game, a0, a1, frame.at(0x0u));
    const u32 flag = word(game, frame.at(0x0u)) & 1u;
    const u32 value = word(game, frame.at(0x4u));
    return flag != 0u ? value : 0x08C90E14u;
}

// 0x08ADDA60: 0x08ADD8D8(a0, a1, out) fills out; returns (out[0] & 2) ? out[8] : -1.
GT_FUNCTION(0x08ADDA60u, func_08ADDA60, Word, (Game &game, u32 a0, Ptr<u8> a1, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    const u32 out = frame.at(0u);
    func_08ADD8D8(game, a0, a1, out);
    const u32 flags = word(game, out);
    const u32 value = word(game, out + 8u);
    return (flags & 2u) != 0u ? value : 0xFFFFFFFFu;
}

// 0x08ADDA90: 0x08ADD8D8(a0, a1, out) fills out; returns (out[0] & 0x20) ? out[0x18] : 0.
GT_FUNCTION(0x08ADDA90u, func_08ADDA90, Word, (Game &game, u32 a0, Ptr<u8> a1, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x30u);
    const u32 out = frame.at(0u);
    func_08ADD8D8(game, a0, a1, out);
    const u32 flags = word(game, out);
    const u32 value = word(game, out + 0x18u);
    return (flags & 0x20u) != 0u ? value : 0u;
}

// 0x08ADDABC (a0 = tagged record): v0 = 0x08ADB314(a0)'s word +8, -1 when the tag does not match.
GT_FUNCTION(0x08ADDABCu, func_08ADDABC, Word, (Game &game, Ptr<u32> a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADDABC_found> found = func_08ADB314(game, a0);
    u32 value = 0xFFFFFFFFu;
    if (found != 0u) value = found->f8;
    return value;
}

// 0x08ADDAE8 (a0 = tagged record): v0 = 0x08ADB314(a0)'s word +0xC with bit 31 cleared, -1 when the tag does not match.
GT_FUNCTION(0x08ADDAE8u, func_08ADDAE8, Word, (Game &game, Ptr<u32> a0)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADDAE8_found> found = func_08ADB314(game, a0);
    u32 value = 0xFFFFFFFFu;
    if (found != 0u) value = found->fC & 0x7FFFFFFFu;
    return value;
}

// func_08ADDB18(this) -> this + the offset at +0x8 of record func_08ADB314(this) when its +0xC is
// negative, else 0.
GT_FUNCTION(0x08ADDB18u, func_08ADDB18, Word, (Game &game, Ptr<u32> self)) {
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08ADB314(game, self);
    }
    Ptr<u8> result = 0u;
    if (record != 0u && static_cast<s32>(Ptr<Object_08ADDB18_record>(record)->fC) < 0) result = self + Ptr<Object_08ADDB18_record>(record)->f8;
    return result;
}

GT_FUNCTION(0x08ADDB60u, func_08ADDB60, Word, (Game &game)) {
    return word(game, 0x08D40630u);
}

GT_FUNCTION(0x08ADDB6Cu, func_08ADDB6C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AEB808(game);
    const u32 result = func_08AD8C5C(game, 0x08D40644u, 0u);
    func_08AEB82C(game);
    return result;
}

// Two calls (the second's result is dropped); v0 is the first call's result, the one made with 0x08D40634 as a0.
GT_FUNCTION(0x08ADDBA8u, func_08ADDBA8, Word, (Game &game, Ptr<u32> self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        func_08AEB808(game);
        result = func_08AD8C5C(game, 0x08D40634u, self);
        func_08AEB82C(game);
    }
    return result;
}

// func_08ADE1C8(): for each live record from the list at 0x08D4067C (+0x4 next, live when +0x8 is
// non-negative): merge its pending fields (func_08AD8DB4), fold the pending float and flags, inside
// func_08AEB808 / func_08AEB82C.
GT_FUNCTION(0x08ADE1C8u, func_08ADE1C8, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    (void)func_08AEB808(game);
    Ptr<Object_08ADE1C8_next> record = word(game, 0x08D4067Cu);
    if (static_cast<s32>(record->f8) < 0) record = 0u;
    while (record != 0u) {
        (void)func_08AD8DB4(game, address_of(record->f56), address_of(record->f3C));
        const float sum = record->fF8 + record->fF4;
        record->f8C = static_cast<u8>(record->f8C | record->f8A);
        record->f8D = record->f8B;
        record->fF8 = sum;
        record->f3C = 0u;
        record->f8A = 0u;
        record->fF4 = 0.0f;
        Ptr<Object_08ADE1C8_next> next = record->f4;
        if (static_cast<s32>(next->f8) < 0) next = 0u;
        record = next;
    }
    func_08AEB82C(game);
}

// 0x08ADE2B4: walks the list from the root word at 0x08D4067C (a node is kept while its +8 word is non-negative; links at +4). A node
// whose byte at +0x8B has bit 1 clear is stored at a0 (advancing 4 bytes), unless a1 is zero and its signed byte at +0xE9 is positive.
// Returns the number stored.
GT_FUNCTION(0x08ADE2B4u, func_08ADE2B4, Word, (Game &game, Ptr<u32> out, u32 wanted)) {
    const Ptr<Object_08ADE2B4_link> root = word(game, 0x08D4067Cu);
    Ptr<Object_08ADE2B4_link> node = static_cast<s32>(root->f8) < 0 ? nullptr : root;
    u32 count = 0u;
    while (node != 0u) {
        if ((node->f8B & 2u) == 0u) {
            bool store = true;
            if (wanted == 0u && static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(node->fE9)))) > 0) store = false;
            if (store) {
                *out = node;
                count += 1u;
                ++out;
            }
        }
        const Ptr<Object_08ADE2B4_link> link = node->f4;
        node = static_cast<s32>(link->f8) < 0 ? nullptr : link;
    }
    return count;
}

// func_08ADF258(a, b, c) -> func_08ADEBA0(0, a, b, 0, c, 0) when func_08ADBE98(a, b, 0) finds the entry;
// else -2, reported through func_08AD83B8 (source 0x08C90FE4, line 1107) when bit 0 of 0x08CDFB3C is set.
GT_FUNCTION(0x08ADF258u, func_08ADF258, Word, (Game &game, u32 a, u32 b, u32 c)) {
    Frame frame(game, 0x10u);
    if (func_08ADBE98(game, a, b, 0u) != 0u) {
        return func_08ADEBA0(game, 0u, a, b, 0u, c, 0u);
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        (void)func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 1107u, 0x08C91080u, a, b);
    return 0xFFFFFFFEu;
}

// Posts a request for slot 1..16 of a device; -4 for a slot out of range.
GT_FUNCTION(0x08ADF304u, func_08ADF304, Word, (Game &game, u32 device, u32 slot, u32 data, u32 size)) {
    const Frame frame(game, 0x10u);
    const u32 packed = (device << 16) | slot;
    if (slot - 1u < 0x10u) {
        return func_08ADEBA0(game, 0x3u, 0xFFFFFFFFu, packed, data, size, 0x08C91098u);
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 0x460u, 0x08C910A8u, slot);
    return 0xFFFFFFFCu;
}

// func_08ADF460(a, b, c, d) -> func_08ADEBA0(2, a, b, c, d, 0) when func_08ADBFE0(a, b, c, d) finds the entry;
// else -2, reported through func_08AD83B8 (source 0x08C90FE4, line 1148) when bit 0 of 0x08CDFB3C is set.
GT_FUNCTION(0x08ADF460u, func_08ADF460, Word, (Game &game, u32 a, u32 b, u32 c, u32 d)) {
    Frame frame(game, 0x20u);
    if (func_08ADBFE0(game, a, b, c) != 0u) {
        return func_08ADEBA0(game, 2u, a, b, c, d, 0u);
    }
    if ((word(game, 0x08CDFB3Cu) & 1u) != 0u)
        (void)func_08AD83B8(game, word(game, 0x08CDFB40u), 0x08C90FE4u, 1148u, 0x08C910E8u, a, b, c);
    return 0xFFFFFFFEu;
}

// Forwards three arguments with a fixed id and name.
GT_FUNCTION(0x08ADF518u, func_08ADF518, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32)) {
    const Frame frame(game, 0x10u);
    return func_08ADEBA0(game, 0x4u, 0xFFFFFFFFu, a0, a1, a2, 0x08C91108u);
}

// 0x08ADF83C (a0, f12): found = 0x08ADDD88(a0, 0x08C91130, f12); when it is non-null, 0x08ADF670(found, 0, f12);
// v0 = the second call's result, or 0 when the lookup found nothing. f20 holds f12 across the first call.
GT_FUNCTION(0x08ADF83Cu, func_08ADF83C, Word, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32, float argument_value)) {
    Ptr<Object_08ADDF88> result = 0u;
    {
        Frame frame(game, 0x20u);
        const Ptr<Object_08ADDF88> found = func_08ADDD88(game, self, 0x08C91130u);
        result = found;
        if (found != 0u) {
            result = func_08ADF670(game, found, 0u, argument_value);
        }
    }
    return result;
}

GT_FUNCTION(0x08ADF880u, func_08ADF880, Void, (Game &game, u32 object, u32 argument_value, float scale)) {
    Frame frame(game, 0x30u);
    {
        func_08AEB808(game);
    }
    const u32 scratch_bytes = (word(game, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
    Frame scratch(game, scratch_bytes);
    const u32 result = func_08ADE328(game, scratch.at(0u), object, 1u);
    {
        func_08AEB82C(game);
    }
    func_08ADF794(game, scratch.at(0u), result, argument_value, scale);
}

// Clears the pointer word at 0x08CFFCB0 and passes its old value on, if it was set.
// f12 = 0.0 for the callee.
GT_FUNCTION(0x08ADF910u, func_08ADF910, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08ADF880(game, a0, a1, 0.0f);
}

GT_FUNCTION(0x08ADF930u, func_08ADF930, Void, (Game &game, u32 a0, float f0)) {
    Frame frame(game, 0x10u);
    func_08ADF880(game, a0, 0u, f0);
}

GT_FUNCTION(0x08ADF94Cu, func_08ADF94C, Void, (Game &game, Ptr<s8> object, u32 argument_value, float scale)) {
    Frame frame(game, 0x30u);
    {
        func_08AEB808(game);
    }
    const u32 scratch_bytes = (word(game, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
    Frame scratch(game, scratch_bytes);
    const u32 result = func_08ADE3A8(game, scratch.at(0u), object, 1u);
    {
        func_08AEB82C(game);
    }
    func_08ADF794(game, scratch.at(0u), result, argument_value, scale);
}

GT_FUNCTION(0x08ADF9DCu, func_08ADF9DC, Void, (Game &game, Ptr<s8> a0, u32 a1)) {
    const float next_f0 = 0.0f;
    {
                          Frame frame(game, 0x10u);
                          {
                              func_08ADF94C(game, a0, a1, next_f0);
                          }
                      }
}

GT_FUNCTION(0x08ADF9FCu, func_08ADF9FC, Void, (Game &game, Ptr<s8> a0, float f0)) {
    Frame frame(game, 0x10u);
    func_08ADF94C(game, a0, 0u, f0);
}

GT_FUNCTION(0x08ADFACCu, func_08ADFACC, Void, (Game &game, u32 object, u32 argument_value, float scale)) {
    Frame frame(game, 0x30u);
    {
        func_08AEB808(game);
    }
    const u32 scratch_bytes = (word(game, 0x08D4069Cu) * 4u + 0xFu) & ~0xFu;
    Frame scratch(game, scratch_bytes);
    const u32 result = func_08ADE4AC(game, scratch.at(0u), object, 1u);
    {
        func_08AEB82C(game);
    }
    func_08ADF794(game, scratch.at(0u), result, argument_value, scale);
}

GT_FUNCTION(0x08ADFB5Cu, func_08ADFB5C, Void, (Game &game, u32 a0, u32 a1)) {
    const float next_f0 = 0.0f;
    {
                          Frame frame(game, 0x10u);
                          {
                              func_08ADFACC(game, a0, a1, next_f0);
                          }
                      }
}

GT_FUNCTION(0x08ADFB7Cu, func_08ADFB7C, Void, (Game &game, u32 a0, float f0)) {
    Frame frame(game, 0x10u);
    func_08ADFACC(game, a0, 0u, f0);
}

GT_FUNCTION(0x08ADFC20u, func_08ADFC20, Void, (Game &game, u32 a0)) {
    const float next_f0 = 0.0f;
    {
                          Frame frame(game, 0x10u);
                          {
                              func_08ADFB98(game, a0, next_f0);
                          }
                      }
}

GT_FUNCTION(0x08ADFC5Cu, func_08ADFC5C, Word, (Game &, u32 a0)) {
    return a0 << 5;
}

// 0x08ADFC64 (a0 = the object): func_08ADDCD4(a0, 0x08C9113C) answers a record; a null one leaves v0 = 0. When bit 3
// of its byte at +0x8B is clear: func_08AEB808, bit 3 set in the bytes at +0x8A and +0x8B, func_08AEB82C. Then
// func_08AEB808, bit 3 set in the word at +0xC, func_08AEB82C.
GT_FUNCTION(0x08ADFC64u, func_08ADFC64, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ADDF88> record = func_08ADDCD4(game, a0, 0x08C9113Cu);
    if (record == 0u) return record;
    const Ptr<Object_08ADF670_bits> flags = record + 0x8Au;
    if ((flags->f1 & 8u) == 0u) {
        func_08AEB808(game);
        flags->f0 |= 8u;
        flags->f1 |= 8u;
        func_08AEB82C(game);
    }
    func_08AEB808(game);
    record->fC |= 8u;
    return func_08AEB82C(game);
}

} // namespace gt::game
