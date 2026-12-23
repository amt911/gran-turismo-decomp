// Structured rewrites of functions from 08ADB508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADB508 {

using namespace gt::game::structured;

// Registrar of one named record block: `self` (a4-aligned) must pass 0x08ADB314; takes the block whose word +8 is negative
// from 0x08D40648, fills it with the twelve records 0x08ADB33C returns for self, links it at the head of 0x08D40634 and
// runs 0x08ADDB18(self) / 0x08ADB938(self[8], found) / 0x08AE2088(1) when block[0x70] is set. v0 = self[8], or -1 on the
// two report paths.
void func_08ADB508(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    constexpr u32 kFile = 0x08C90D44u;
    constexpr u32 kList = 0x08D40634u;
    // The list at kList is circular through +0 and +4; the same unlink runs before and after the fill.
    const auto unlink = [&](u32 node) {
        const u32 next = word(rt, node);
        if (next == node) return;
        put(rt, next + 4u, word(rt, node + 4u));
        const u32 previous = word(rt, node + 4u);
        put(rt, node + 4u, node);
        put(rt, previous, next);
        put(rt, node, node);
    };
    if ((self & 0xFu) != 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x12Eu, 0x08C90DB0u, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (call(rt, ctx, 0x08ADB314u, {self}) == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), kFile, 0x136u, 0x08C90D94u, self});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08AEB808u);
    const u32 head = word(rt, 0x08D40648u);
    const u32 block = s32_at(rt, head + 8u) < 0 ? head : 0u;
    if (block != 0u) unlink(block);
    call(rt, ctx, 0x08AEB82Cu);
    if (block == 0u) {
        if ((word(rt, 0x08CDFB3Cu) & 2u) != 0u)
            call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB44u), kFile, 0x147u, 0x08C90D7Cu});
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    put(rt, block + 0xCu, 1u);
    put8(rt, block + 0x10u, 0u);
    put(rt, block + 0x14u, self);
    const u32 base = word(rt, self + 4u);
    put(rt, block + 0x18u, base != 0u ? self + base : 0u);
    const auto lookup = [&](u32 tag, u32 out) { return call(rt, ctx, 0x08ADB33Cu, {self, tag, out}); };
    const auto lookup_pair = [&](u32 record_offset, u32 value_offset, u32 tag) {
        const u32 record = lookup(tag, 0u);
        put(rt, block + record_offset, record);
        put(rt, block + value_offset, record != 0u ? word(rt, record + 4u) : 0u);
        return record;
    };
    lookup_pair(0x1Cu, 0x20u, 0x444E4752u);  // "RNGD"
    lookup_pair(0x24u, 0x30u, 0x45564157u);  // "WAVE"
    lookup_pair(0x2Cu, 0u, 0x52555357u);     // "WSUR": no +4 copy stored
    const u32 wave_record = lookup(0x4B524D57u, 0u);  // "WMRK": its +4 copy is not stored
    put(rt, block + 0x28u, wave_record);
    lookup_pair(0x34u, 0x38u, 0x44514553u);  // "SEQD"
    const u32 record = lookup(0x454D414Eu, frame.at(0u));  // "NAME"
    put(rt, block + 0x3Cu, record);
    const u32 field = record != 0u ? word(rt, record + 4u) : 0u;
    put(rt, block + 0x40u, field);
    put(rt, block + 0x44u, record != 0u ? (word(rt, record) & 1u) : 0u);
    put(rt, block + 0x48u, record != 0u && (word(rt, record) & 2u) != 0u ? record + (field << 3) + 8u : 0u);
    put(rt, block + 0x4Cu, record + word(rt, frame.at(0u)));
    // The ADSR lookup starts with a3 = the "WMRK" record still in the register (the callee does not read it).
    const u32 adsr = call(rt, ctx, 0x08ADB33Cu, {self, 0x52534441u, 0u, wave_record});
    put(rt, block + 0x50u, adsr);
    put(rt, block + 0x54u, adsr != 0u ? word(rt, adsr + 4u) : 0u);
    lookup_pair(0x58u, 0x5Cu, 0x53535542u);  // "BUSS"
    lookup_pair(0x60u, 0x64u, 0x50535542u);  // "BUSP"
    lookup_pair(0x68u, 0x6Cu, 0x464E4F43u);  // "CONF"
    lookup_pair(0x70u, 0x74u, 0x454E5554u);  // "TUNE"
    for (u32 offset = 0x78u; offset <= 0x88u; offset += 4u) put(rt, block + offset, 0u);
    call(rt, ctx, 0x08B36018u, {block + 0x8Cu, 0u, 0x10Cu});
    put(rt, block + 0x198u, 0u);
    const u32 repeated = u16_at(rt, block + 8u);
    for (u32 i = 0u; i < 4u; ++i) put16(rt, block + 0x19Cu + i * 2u, repeated);
    put16(rt, block + 0x12u, 0xFFFFu);
    put(rt, block + 0x1A4u, 0u);
    call(rt, ctx, 0x08AEB808u);
    unlink(block);
    const u32 first = word(rt, kList);
    put(rt, block + 4u, kList);
    put(rt, first + 4u, block);
    const u32 link = word(rt, block + 4u);
    put(rt, block, first);
    put(rt, link, block);
    call(rt, ctx, 0x08ADD5E0u, {block});
    call(rt, ctx, 0x08AEB82Cu);
    const u32 found = call(rt, ctx, 0x08ADDB18u, {self});
    if (found != 0u) call(rt, ctx, 0x08ADB938u, {word(rt, block + 8u), found});
    if (word(rt, block + 0x70u) != 0u) call(rt, ctx, 0x08AE2088u, {1u});
    give(ctx, word(rt, block + 8u));
}

// printf-style: formats (a0 = format, a1.. = arguments) into a 0x100-byte stack buffer with 0x08B373EC and prints it
// through 0x08ADBD84(buffer).
void func_08ADBE50(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    GuestFrame frame(ctx, 0x130u);
    for (unsigned n = 1u; n < 8u; ++n) put(rt, frame.at(0x110u + n * 4u), argument(ctx, n));
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x114u), argument(ctx, 3)});
    call(rt, ctx, 0x08ADBD84u, {frame.at(0u)});
}

// Two-level table lookup in the object 0x08ADB278(a0, 0x08C90E78) gives back: `row` indexes the table at obj+0x34 (count
// at +0x38), whose offset leads into the table at obj[0x14] (count at +4); `column` indexes that one. v0 is the base plus
// the second offset, or 0 when anything along the way is missing or out of range.
void func_08ADBFE0(Runtime &rt, AllegrexContext &ctx) {
    const s32 row = signed_of(argument(ctx, 1));
    const s32 column = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    const u32 object = call(rt, ctx, 0x08ADB278u, {argument(ctx, 0), 0x08C90E78u});
    if (object == 0u) { give(ctx, 0u); return; }
    const u32 table = word(rt, object + 0x34u);
    if (table == 0u) { give(ctx, 0u); return; }
    if (row < 0) { give(ctx, 0u); return; }
    if (s32_at(rt, object + 0x38u) - 1 < row) { give(ctx, 0u); return; }
    const u32 offset = word(rt, table + 8u + static_cast<u32>(row) * 4u);
    if (offset == 0u) { give(ctx, 0u); return; }
    const u32 base = word(rt, object + 0x14u);
    const u32 second = base + offset;
    if (column < 0) { give(ctx, 0u); return; }
    if (s32_at(rt, second + 4u) - 1 < column) { give(ctx, 0u); return; }
    const u32 inner = word(rt, second + 8u + static_cast<u32>(column) * 4u);
    if (inner == 0u) { give(ctx, 0u); return; }
    give(ctx, base + inner);
}

// Looks the name (a1) up in the table a0 names (0x08ADB278(a0, 0)) and writes the matching text into the string at a2: a
// name below the first count is strcmp'd against entries 0x3C (count 0x40), a name below the second count (0x4C) is taken
// as is. Copies name+strlen+1 when word +0x44 is set and then word +0x48 when set. v0 = the guard for a rejected call,
// 0 for a missing table or entry, else the table or copied text.
void func_08ADD8D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table_id = argument(ctx, 0);
    u32 name = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    const u32 guard = (table_id >> 31u) | (name < 1u ? 1u : 0u);
    put(rt, output, 0u);
    if (guard != 0u) { give(ctx, guard); return; }
    const u32 table = call(rt, ctx, 0x08ADB278u, {table_id, 0u});
    if (table == 0u) { give(ctx, 0u); return; }
    const u32 entries = word(rt, table + 0x3Cu);
    if (entries == 0u) { give(ctx, 0u); return; }
    const s32 name_number = signed_of(name);
    const bool alternative_range = name_number < s32_at(rt, table + 0x3Cu) || name_number < s32_at(rt, table + 0x4Cu);
    if (!alternative_range) {
        // Not the alternative range: strcmp `name` against each entry 0x3C.
        const s32 count = s32_at(rt, table + 0x40u);
        s32 index = 0;
        for (;;) {
            if (index >= count) { give(ctx, 0u); return; }
            const u32 text = word(rt, entries + static_cast<u32>(index) * 8u + 0xCu);
            const u32 candidate = text != 0u ? word(rt, table + 0x14u) + text : 0x08C90E14u;
            if (call(rt, ctx, 0x08B35FD8u, {candidate, name}) == 0u) { name = candidate; break; }
            ++index;
        }
    }
    u32 copy_flag = word(rt, table + 0x44u);
    if (copy_flag != 0u) {
        u32 end = name;
        while (u8_at(rt, end) != 0u) ++end;
        copy_flag = call(rt, ctx, 0x08ADDBE8u, {output, end + 1u});
    }
    const u32 alternative = word(rt, table + 0x48u);
    if (alternative == 0u) { give(ctx, copy_flag); return; }  // v0 = 0, or the first call's answer
    call(rt, ctx, 0x08ADDBE8u, {output, alternative});
}

// Decodes the arithmetic-coded string at a1 into the length table at a0: bytes below 0x81 end a run; otherwise the low
// seven bits index the signed-byte pair at 0x08CDFB84 (destination, bit count) and the value after the byte is base-128
// digits up to a byte with the high bit set, or for kind 4 the run of non-negative bytes starting there (the cursor).
// Destination >= 0 sets bit 1<<count of the word before entry `destination` and stores the value at entry + count.
void func_08ADDBE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    u32 cursor = argument(ctx, 1);
    constexpr u32 kRecords = 0x08CDFB84u;
    u32 key = u8_at(rt, cursor);
    if (key < 0x81u) { give(ctx, 1u); return; }  // the sltiu test's 1
    for (;;) {
        const u32 index = key & 0x7Fu;
        ++cursor;
        u32 value = 0u;
        if (index == 4u) {
            value = cursor;
            while (s8_at(rt, cursor) >= 0) ++cursor;
        } else {
            u32 digit = u8_at(rt, cursor);
            while (s8_at(rt, cursor) >= 0) {
                ++cursor;
                const u32 next = u8_at(rt, cursor);
                value = (value << 7) | digit;
                digit = next;
            }
        }
        const u32 record = kRecords + index * 2u;
        const s32 destination = s8_at(rt, record);
        const s32 count = s8_at(rt, record + 1u);
        if (destination >= 0) {
            const u32 slot = table + static_cast<u32>(destination) * 4u;
            put(rt, slot - 4u, word(rt, slot - 4u) | (1u << (count & 31)));
            put(rt, table + static_cast<u32>(destination + count) * 4u, value);
        }
        key = u8_at(rt, cursor);
        if (key < 0x81u) { give(ctx, key); return; }
    }
}

// a0 >= 0 calls 0x08ADC4E0(a0, a1, sp+4, sp+8, sp+0xC); a0 < 0 calls 0x08ADC764(a1, sp) (which fills the three slots).
// When that succeeds the slots go to 0x08ADEBA0(sp+4, a0, sp+8, sp+0xC, a2, a1) and its answer is returned; otherwise the
// flag at 0x08CDFB3C bit 0 reports through 0x08AD83B8 and the answer is -2.
void func_08ADF54C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(0u), first);
    u32 status;
    if (signed_of(first) < 0) status = call(rt, ctx, 0x08ADC764u, {second, frame.at(0u)});
    else status = call(rt, ctx, 0x08ADC4E0u, {first, second, frame.at(4u), frame.at(8u), frame.at(0xCu)});
    if (status != 0u) {
        give(ctx, status);  // the callee may return its v0 untouched
        call(rt, ctx, 0x08ADEBA0u,
             {word(rt, frame.at(4u)), word(rt, frame.at(0u)), word(rt, frame.at(8u)), word(rt, frame.at(0xCu)), third, second});
        return;
    }
    if ((word(rt, 0x08CDFB3Cu) & 1u) != 0u)
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0x49Du, 0x08C91114u, second});
    give(ctx, 0xFFFFFFFEu);
}

// (self, flag, f12 = float): with 0 < f12 runs 0x08AE0EB0(self, 0, 1). Otherwise 0x08AD97CC() decides whether to mark; if
// not, 0x08AEB954() and 0x08AD9798() must differ, else a negative halfword +0x22 ends through 0x08ADE0E4(self, flag) and
// a non-negative one marks. Marking sets bit 0x10 (when flag is set) and bit 2 of the two bytes at +0x8A under
// 0x08AEB808 / 0x08AEB82C.
void func_08ADF670(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = argument(ctx, 1);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (0.0f < value) {
        call(rt, ctx, 0x08AE0EB0u, {self, 0u, 1u});
        return;
    }
    const s32 field = s16_at(rt, self + 0x22u);
    if (field >= 0) call(rt, ctx, 0x08ADAFACu, {static_cast<u32>(field), 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u});
    bool marks = call(rt, ctx, 0x08AD97CCu) != 0u;
    if (!marks) {
        const u32 first = call(rt, ctx, 0x08AEB954u);
        const u32 second = call(rt, ctx, 0x08AD9798u);
        if (first != second) marks = true;
        else if (s16_at(rt, self + 0x22u) >= 0) marks = true;
        else {
            call(rt, ctx, 0x08ADE0E4u, {self, flag});
            return;  // v0 = the halfword the test left
        }
    }
    const u32 bits = self + 0x8Au;
    if (flag != 0u && (u8_at(rt, bits + 1u) & 0x10u) == 0u) {
        call(rt, ctx, 0x08AEB808u);
        put8(rt, self + 0x8Au, u8_at(rt, self + 0x8Au) | 0x10u);
        put8(rt, bits + 1u, u8_at(rt, bits + 1u) | 0x10u);
        call(rt, ctx, 0x08AEB82Cu);
    }
    if ((u8_at(rt, bits + 1u) & 2u) == 0u) {
        call(rt, ctx, 0x08AEB808u);
        put8(rt, self + 0x8Au, u8_at(rt, self + 0x8Au) | 2u);
        put8(rt, bits + 1u, u8_at(rt, bits + 1u) | 2u);
        call(rt, ctx, 0x08AEB82Cu);
    } else {
        give(ctx, 2u);  // the tested bit, left in v0
    }
}

// For each of the a1 words at a0: 0x08ADF670(word, a2, f12 = the entry float, kept for every call).
void func_08ADF794(Runtime &rt, AllegrexContext &ctx) {
    const u32 list = argument(ctx, 0);
    const s32 count = signed_of(argument(ctx, 1));
    const u32 extra = argument(ctx, 2);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    for (s32 index = 0; index < count; ++index)
        call_full(rt, ctx, 0x08ADF670u, {word(rt, list + static_cast<u32>(index) * 4u), extra}, {value});
}

// Spills a2..t3 to sp+0x418, formats with 0x08B373EC(sp, a0, sp+0x418) and passes the text to 0x08ADF94C(sp, a1, f12 = 0.0).
void func_08ADFA18(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const u32 argument_one = argument(ctx, 1);
    GuestFrame frame(ctx, 0x430u);
    for (unsigned n = 2u; n < 8u; ++n) put(rt, frame.at(0x410u + n * 4u), argument(ctx, n));
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x418u)});
    call_full(rt, ctx, 0x08ADF94Cu, {frame.at(0u), argument_one}, {0.0f});
}

// Spills a1..t3 to sp+0x424, formats with 0x08B373EC(sp, a0, sp+0x424) and passes the text to 0x08ADF94C(sp, 0, f12 = the
// entry float).
void func_08ADFA70(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const float value = float_argument(ctx, 0);
    GuestFrame frame(ctx, 0x440u);
    for (unsigned n = 1u; n < 8u; ++n) put(rt, frame.at(0x420u + n * 4u), argument(ctx, n));
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x424u)});
    call_full(rt, ctx, 0x08ADF94Cu, {frame.at(0u), 0u}, {value});
}

// Formats (a0 = format, a1 = destination, a2..t3 = arguments) into a stack buffer with 0x08B373EC and hands it to
// 0x08ADFEA0(buffer, destination); v0 is that call's answer.
void func_08ADFF20(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    const u32 destination = argument(ctx, 1);
    GuestFrame frame(ctx, 0x430u);
    for (unsigned n = 2u; n < 8u; ++n) put(rt, frame.at(0x410u + n * 4u), argument(ctx, n));
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x418u)});
    call(rt, ctx, 0x08ADFEA0u, {frame.at(0u), destination});
}

// Builds a stack array of (word at 0x08D4069C) words rounded up to 16 bytes, fills it with 0x08ADE2B4(buffer, 0) (which
// returns the count) and hands buffer, count, self to 0x08ADFD8C, all under 0x08AEB808 / 0x08AEB82C.
void func_08ADFFF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestVarFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08AEB808u);
    const u32 buffer = frame.alloca_bytes(word(rt, 0x08D4069Cu) * 4u, 0xFu, 4);
    const u32 count = call(rt, ctx, 0x08ADE2B4u, {buffer, 0u});
    call(rt, ctx, 0x08AEB82Cu);
    call(rt, ctx, 0x08ADFD8Cu, {buffer, count, self});
}

} // namespace st_08ADB508
} // namespace gt::game

GT_DECOMP(0x08ADB508u, gt::game::st_08ADB508::func_08ADB508, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBE50u, gt::game::st_08ADB508::func_08ADBE50, gt::ReturnKind::Word);
GT_DECOMP(0x08ADBFE0u, gt::game::st_08ADB508::func_08ADBFE0, gt::ReturnKind::Word);
GT_DECOMP(0x08ADD8D8u, gt::game::st_08ADB508::func_08ADD8D8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDBE8u, gt::game::st_08ADB508::func_08ADDBE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF54Cu, gt::game::st_08ADB508::func_08ADF54C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF670u, gt::game::st_08ADB508::func_08ADF670, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF794u, gt::game::st_08ADB508::func_08ADF794, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFA18u, gt::game::st_08ADB508::func_08ADFA18, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFA70u, gt::game::st_08ADB508::func_08ADFA70, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFF20u, gt::game::st_08ADB508::func_08ADFF20, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFFF4u, gt::game::st_08ADB508::func_08ADFFF4, gt::ReturnKind::Word);
