// Structured rewrites of functions from 08ADB508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ADB508 {

using namespace gt::game::structured;

// printf-style: formats (a0 = format, a1.. = arguments) into a 0x100-byte stack buffer with 0x08B373EC and prints it
// through 0x08ADBD84(buffer).
void func_08ADBE50(Runtime &rt, AllegrexContext &ctx) {
    const u32 format = argument(ctx, 0);
    GuestFrame frame(ctx, 0x130u);
    for (unsigned n = 1u; n < 8u; ++n) put(rt, frame.at(0x110u + n * 4u), argument(ctx, n));
    call(rt, ctx, 0x08B373ECu, {frame.at(0u), format, frame.at(0x114u), argument(ctx, 3)});
    call(rt, ctx, 0x08ADBD84u, {frame.at(0u)});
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

GT_DECOMP(0x08ADBE50u, gt::game::st_08ADB508::func_08ADBE50, gt::ReturnKind::Word);
GT_DECOMP(0x08ADDBE8u, gt::game::st_08ADB508::func_08ADDBE8, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF54Cu, gt::game::st_08ADB508::func_08ADF54C, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF670u, gt::game::st_08ADB508::func_08ADF670, gt::ReturnKind::Word);
GT_DECOMP(0x08ADF794u, gt::game::st_08ADB508::func_08ADF794, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFA18u, gt::game::st_08ADB508::func_08ADFA18, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFA70u, gt::game::st_08ADB508::func_08ADFA70, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFF20u, gt::game::st_08ADB508::func_08ADFF20, gt::ReturnKind::Word);
GT_DECOMP(0x08ADFFF4u, gt::game::st_08ADB508::func_08ADFFF4, gt::ReturnKind::Word);
