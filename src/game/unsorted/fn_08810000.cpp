// Functions from 08810000 on, in address order.
#include "gt/functions/0880.hpp"
#include "gt/functions/0881.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// func_08810010(self, object, value): nothing when object is 0. When func_089DDC94(object) is not 14: rec = self->+0x218
// (floats; entries of 16 bytes below it indexed by trunc(rec->+8)): object->+0xE8 = 6, func_089DE054(object, 14, index),
// func_089DE1BC(object, 14), then func_089DB078(object, 12; floats of entry +0x300..) and func_089DAEA0(object, 12; 0, 0,
// rec->+0 / 1.5 x entry +8, rec->+4 / 1.5 x entry +0x30C) and six more pairs (slots 10, 8 .. 0) of func_089DB078 (the four
// floats at 0x08CE29F0) and func_089DAEA0 with a running sum. Then (also for 14) the decimal digits of min(value,
// 9999999), least significant first, go to slots 0, 2 .. 12: func_089DB078(object, slot; the entry's floats from the digit's
// entry) - or the 0x08CE29F0 floats once the number ran out - and object->+0xE0 |= 0x4000.
GT_FUNCTION(0x08810010u, func_08810010, Void, (Game &game, u32 self, u32 object, u32 value)) {
    Frame frame(game, 0x40u);
    if (object == 0u) return;
    constexpr u32 kBlank = 0x08CE29F0u;
    const u32 entries = self + 0x218u;
    const auto entry_of = [&](u32 record, u32 index) { return record - ((index - 1u) << 4); };
    const auto blank = [&](u32 slot) {
        func_089DB078(game, object, slot,
                      float_at(game, kBlank), float_at(game, kBlank + 4u),
                      float_at(game, kBlank + 8u), float_at(game, kBlank + 0xCu));
    };
    if (func_089DDC94(game, object) != 14u) {
        u32 record = word(game, entries);
        const float quarter = float_at(game, record + 4u) / 1.5f;
        float width = float_at(game, record) / 1.5f;
        float offset = 0.0f;
        u32 index = truncated_word(float_at(game, record + 8u));
        const float unit = float_at(game, entry_of(record, index) + 0x30Cu);
        put(game, object + 0xE8u, 6u);
        const float height = psp_mul(quarter, unit);
        func_089DE054(game, object, 14u);
        func_089DE1BC(game, object, 14u);
        record = word(game, entries);
        index = truncated_word(float_at(game, record + 8u));
        const u32 base = entry_of(record, index) + 0x300u;
        func_089DB078(game, object, 12u,
                      float_at(game, base), float_at(game, base + 4u), 0.0f, 0.0f);
        width = psp_mul(width, float_at(game, base + 8u));
        func_089DAEA0(game, object, 12u, offset, 0.0f, width, height);
        offset += width;
        for (s32 slot = 10;;) {
            blank(static_cast<u32>(slot));
            func_089DAEA0(game, object, static_cast<u32>(slot), offset, 0.0f, width, height);
            slot -= 2;
            if (slot == -2) break;
            offset += width;
        }
    }
    s32 number = std::min(signed_of(value), 9999999);
    u32 slot = 0u;
    for (u32 digit_index = 0u; digit_index != 7u; ++digit_index, slot += 2u) {
        const s32 sign = number >> 31;
        const s32 quotient = static_cast<s32>((static_cast<s64>(number) * 0x66666667LL) >> 32 >> 2) - sign;
        if (digit_index == 0u || number > 0) {
            const u32 record = word(game, entries);
            const u32 index = truncated_word(float_at(game, record + 8u));
            const s32 digit = number - quotient * 10;
            const u32 entry = record + (static_cast<u32>(digit - (signed_of(index) - 1)) << 4) + 0x300u;
            func_089DB078(game, object, slot,
                          float_at(game, entry), float_at(game, entry + 4u),
                          float_at(game, entry + 8u), float_at(game, entry + 0xCu));
        } else {
            blank(slot);
        }
        number = quotient;
    }
    const u32 flags = word(game, object + 0xE0u) | 0x4000u;
    put(game, object + 0xE0u, flags);
}

// Digit display update: owner holds the table pointer at +0x224, target is the object (null does nothing), value the number
// (saturated to 99), limit the max (saturated to 99) and flag shows 0/1 for non-positive values. Splits both into tens and ones,
// switches the object's mode when it differs from the current one and draws the digit records at slots 0, 2, 6 and 8.
GT_FUNCTION(0x088103DCu, func_088103DC, Void, (Game &game, u32 owner, u32 target, u32 value, u32 limit_arg, u32 flag)) {
    Frame frame(game, 0x30u);
    if (target == 0u) return;
    const s32 number = signed_of(value);
    const s32 limit_in = signed_of(limit_arg);
    const u32 flag_byte = flag & 0xFFu;
    s32 tens;
    s32 ones;
    if (number >= 100) {
        tens = 9;
        ones = 9;
    } else if (number <= 0 && flag_byte != 0u) {
        tens = 0;
        ones = 1;
    } else {
        tens = number / 10;
        ones = number % 10;
    }
    const s32 limit = limit_in < 99 ? limit_in : 99;
    const u32 mode = limit < 1 ? 4u : 10u;
    const u32 table = owner + 0x224u;
    const u32 current = func_089DDC94(game, target);
    if (mode != current) {
        put(game, target + 0xE8u, 6u);
        func_089DE054(game, target, mode);
        func_089DE1BC(game, target, mode);
        if (limit > 0) {
            float x = func_0880E024(game, table, target, 0u, 0x30u, 0.0f, 0.0f) + 0.0f;
            x += func_0880E024(game, table, target, 2u, 0x30u, x, 0.0f);
            x += func_0880E024(game, table, target, 4u, 0x2Fu, x, 0.0f);
            x += func_0880E024(game, table, target, 6u, 0x30u, x, 0.0f);
            func_0880E024(game, table, target, 8u, 0x30u, x, 0.0f);
        } else {
            const float first = func_0880E024(game, table, target, 0u, 0x30u, 20.0f, 0.0f);
            func_0880E024(game, table, target, 2u, 0x30u, first + 20.0f, 0.0f);
        }
    }
    u32 record = 0x08CE29F0u;
    if (tens != 0) {
        const u32 base = word(game, table);
        const u32 first = truncated_word(float_at(game, base + 8u));
        const u32 offset = (static_cast<u32>(tens) - (first - 1u)) * 16u;
        record = base + 0x300u + offset;
    }
    func_089DB078(game, target, 0u, float_at(game, record), float_at(game, record + 4u),
                  float_at(game, record + 8u), float_at(game, record + 0xCu));
    const u32 low_base = word(game, table);
    const u32 low_first = truncated_word(float_at(game, low_base + 8u));
    const u32 low_offset = (static_cast<u32>(ones) - (low_first - 1u)) * 16u;
    const u32 low_record = low_base + low_offset + 0x300u;
    func_089DB078(game, target, 2u, float_at(game, low_record), float_at(game, low_record + 4u),
                  float_at(game, low_record + 8u), float_at(game, low_record + 0xCu));
    if (limit >= 10) {
        const u32 high_base = word(game, table);
        const u32 high_first = truncated_word(float_at(game, high_base + 8u));
        const u32 high_offset = (static_cast<u32>(limit / 10) - (high_first - 1u)) * 16u;
        const u32 high_record = high_base + high_offset + 0x300u;
        func_089DB078(game, target, 6u, float_at(game, high_record), float_at(game, high_record + 4u),
                      float_at(game, high_record + 8u), float_at(game, high_record + 0xCu));
        const u32 units_base = word(game, table);
        const u32 units_first = truncated_word(float_at(game, units_base + 8u));
        const u32 units_offset = (static_cast<u32>(limit % 10) - (units_first - 1u)) * 16u;
        const u32 units_record = units_base + units_offset + 0x300u;
        frame.close();
        return func_089DB078(game, target, 8u, float_at(game, units_record), float_at(game, units_record + 4u),
                             float_at(game, units_record + 8u), float_at(game, units_record + 0xCu));
    } else {
        if (limit <= 0) return;
        const u32 units_base = word(game, table);
        const u32 units_first = truncated_word(float_at(game, units_base + 8u));
        const u32 units_offset = (static_cast<u32>(limit) - (units_first - 1u)) * 16u;
        const u32 units_record = units_base + units_offset + 0x300u;
        func_089DB078(game, target, 6u, float_at(game, units_record), float_at(game, units_record + 4u),
                      float_at(game, units_record + 8u), float_at(game, units_record + 0xCu));
        const u32 blank = 0x08CE29F0u;
        frame.close();
        return func_089DB078(game, target, 8u, float_at(game, blank), float_at(game, blank + 4u),
                             float_at(game, blank + 8u), float_at(game, blank + 0xCu));
    }
}

// Lays out a lap time (milliseconds) as glyphs of the font self+0x224 in the text object (nothing when text is null):
// rebuilds the layout (20 slots with a sign column, else 18) when the window's slot count differs, then draws the
// digits with 0x089DB078 (seven dashes past 336 hours) and ends in the tail call 0x089DB5CC.
GT_FUNCTION(0x08811684u, func_08811684, Void, (Game &game, u32 self, u32 text, u32 time_arg, u32 unsigned_tail, u32 signed_tail, u32 sign_mode)) {
    const s32 time = static_cast<s32>(time_arg);
    if (text == 0u) return;
    Frame frame(game, 0x50u);
    put(game, frame.at(0u), unsigned_tail);
    const u32 slots = sign_mode != 0u ? 0x14u : 0x12u;
    const s32 rest = std::max(time, -time);  // INT32_MIN stays INT32_MIN, as `max`
    const u32 font = self + 0x224u;
    if (func_089DDC94(game, text) != slots) {
        put(game, text + 0xE8u, 6u);
        func_089DE054(game, text, slots);
        func_089DE1BC(game, text, slots);
        float x = func_0880E024(game, font, text, 0xCu, 0x30u, 0.0f, 0.0f) + 0.0f;
        x += func_0880E024(game, font, text, 0xAu, 0x30u, x, 0.0f);
        x += func_0880E024(game, font, text, 0xEu, 0x27u, x, 0.0f);
        x += func_0880E024(game, font, text, 8u, 0x30u, x, 0.0f);
        x += func_0880E024(game, font, text, 6u, 0x30u, x, 0.0f);
        x += func_0880E024(game, font, text, 0x10u, 0x2Eu, x, 0.0f);
        x += func_0880E024(game, font, text, 4u, 0x30u, x, 0.0f);
        const float last = x + func_0880E024(game, font, text, 2u, 0x30u, x, 0.0f);
        func_0880E024(game, font, text, 0u, 0x30u, last, 0.0f);
        if (sign_mode == 1u) {
            func_0880E024(game, font, text, 0x12u, 0x2Du, 0.0f, 0.0f);
        } else if (sign_mode == 2u) {
            func_0880E024(game, font, text, 0x12u, 0x2Au, -19.0f, 0.5f);
        }
        put(game, text + 0xE0u, word(game, text + 0xE0u) | 0x4000u);
    }
    const auto first_code = [&] { return truncated_word(float_at(game, word(game, font) + 8u)); };
    const auto record_of = [&](u32 code, u32 first) { return word(game, font) + (code - (first - 1u)) * 16u; };
    const auto glyph = [&](u32 slot, u32 record) {
        func_089DB078(game, text, slot, float_at(game, record), float_at(game, record + 4u),
                      float_at(game, record + 8u), float_at(game, record + 0xCu));
    };
    u32 tail;
    if (static_cast<s32>(0x481907FEu) < rest) {
        for (u32 slot = 0u; slot != 0xEu; slot += 2u) {
            const u32 first = first_code();
            glyph(slot, record_of(0x2Du, first));
        }
        tail = word(game, self + 0x23Cu);
    } else {
        s32 value = rest;
        s32 digit;
        if (static_cast<s32>(0x005B8D7Fu) < value) {
            value = 0x927BF;
            digit = 9;
        } else {
            digit = value % 10;
            value /= 10;
        }
        float sign_x = -8.0f;
        {
            const u32 first = first_code();
            const u32 base = record_of(static_cast<u32>(digit), first);
            glyph(0u, base + 0x300u);
        }
        {
            const u32 first = first_code();
            const s32 next = value / 10;
            const u32 base = record_of(static_cast<u32>(value - next * 10), first);
            glyph(2u, base + 0x300u);
            value = next;
        }
        {
            const u32 first = first_code();
            const s32 next = value / 10;
            const u32 base = record_of(static_cast<u32>(value - next * 10), first);
            glyph(4u, base + 0x300u);
            value = next;
        }
        {
            const u32 first = first_code();
            const s32 next = value / 10;
            const u32 base = record_of(static_cast<u32>(value - next * 10), first);
            glyph(6u, base + 0x300u);
            value = next;
        }
        {
            const u32 first = first_code();
            const s32 next = value / 6;
            const u32 base = record_of(static_cast<u32>(value - next * 6), first);
            glyph(8u, base + 0x300u);
            value = next;
        }
        {
            const u32 first = first_code();
            const s32 next = value / 10;
            const u32 base = record_of(static_cast<u32>(value - next * 10), first);
            glyph(0xAu, base + 0x300u);
            value = next;
        }
        if (value == 0) sign_x = 2.0f;
        {
            const s32 tens = value % 10;
            u32 record = 0x08CE29F0u;
            if (tens != 0) record = record_of(static_cast<u32>(tens), first_code()) + 0x300u;
            glyph(0xCu, record);
        }
        if (sign_mode == 1u) {
            const u32 first = first_code();
            const u32 base = record_of(time < 0 ? 0x2Du : 0x2Bu, first);
            glyph(0x12u, base);
            func_089DAEA0(game, text, 0x12u, sign_x, 0.0f, 9.0f, 16.0f);
        }
        tail = time < 0 ? signed_tail : word(game, frame.at(0u));
    }
    frame.close();
    return func_089DB5CC(game, text, tail);
}

// func_08811D30(a0, a1, count, pair): nothing when count < 2. Otherwise o = the word of a value object func_0880F0C0
// fills (func_08A5BB7C(0x08C986F4) when 0) gives r = o->+0xE8; the virtual slot 0x3C of pair->+0 and pair->+4
// (func_08A5BB7C(0x08C986DC) when an object is 0) give x and y; func_08811684(r, r->+0x54, x, t, t, 0) when x and
// func_08811684(r, r->+0x58, y, t + 0x40, t + 0x60, 1) when y, with t = r->+0x23C.
GT_FUNCTION(0x08811D30u, func_08811D30, Void, (Game &game, u32, u32 a1, u32 a2, u32 pair)) {
    if (signed_of(a2) < 2) return;
    Frame frame(game, 0x30u);
    const u32 source = frame.at(0u);
    func_0880F0C0(game, source, a1);
    const u32 owner = word(game, source);
    if (owner == 0u) gt_core_null_object_check(game);
    u32 object = word(game, pair);
    const u32 record = word(game, owner + 0xE8u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = word(game, pair + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 second = call_virtual(game, object, 0x3Cu, {object}).v0;
    if (first != 0u) {
        const u32 table = word(game, record + 0x23Cu);
        func_08811684(game, record, word(game, record + 0x54u), first, table, table, 0u);
    }
    if (second != 0u) {
        const u32 table = word(game, record + 0x23Cu);
        func_08811684(game, record, word(game, record + 0x58u), second, table + 0x40u, table + 0x60u, 1u);
    }
    gt_core_holder_destroy(game, source);
}

// Lays out one key of an on-screen keyboard on the window self[0x48] (nothing when null): prepares the window (4 slots)
// when needed, draws the two halves of the key record self[0x23C] into the colour copy on the frame (alpha 0 when
// index < 0, else dimmed by self[0x10] when dim != 0; 1.0f or 0.5f when flag == 0) and the key's glyph.
GT_FUNCTION(0x08812A8Cu, func_08812A8C, Void, (Game &game, u32 self, u32 key, u32 flag, u32 index, u32 dim)) {
    Frame frame(game, 0x40u);
    const u32 window = word(game, self + 0x48u);
    if (window == 0u) return;
    const u32 list = self + 0x21Cu;
    if (func_089DDC94(game, window) != 4u) {
        put(game, window + 0xE8u, 6u);
        func_089DCCD0(game, window, 4u);
        func_089DE054(game, window, 4u);
        func_089DE1BC(game, window, 4u);
        func_0880E024(game, list, window, 0u, 0x30u, 7.0f, 8.0f);
        func_089DB204(game, window, 1u, word(game, self + 0x23Cu) + 0x40u);
        func_0880E024(game, list, window, 2u, 0x30u, 31.0f, 8.0f);
        func_089DB204(game, window, 3u, word(game, self + 0x23Cu) + 0x20u);
    }
    const u32 colour = frame.at(0u);
    func_0896418C(game, colour, word(game, self + 0x23Cu) + 0x40u);
    const auto glyph = [&](u32 table, u32 entry_index, u32 slot) {
        const u32 rows = truncated_word(float_at(game, table + 8u));
        const u32 record = table + (entry_index - (rows - 1u)) * 16u + 0x300u;
        func_089DB078(game, window, slot, float_at(game, record), float_at(game, record + 4u), float_at(game, record + 8u),
                      float_at(game, record + 0xCu));
    };
    if (static_cast<s32>(index) < 0) {
        put(game, colour + 0xCu, 0u);
    } else {
        if (dim != 0u) {
            const u32 scaled = (word(game, self + 0x10u) << 4u) & 0xFFu;
            put_float(game, colour + 0xCu, static_cast<float>(static_cast<s32>(scaled)) / 255.0f);
        }
        glyph(word(game, list), index, 0u);
    }
    func_089DB204(game, window, 1u, colour);
    u32 selected;
    if (key == 0x4Eu) selected = 0xBu;
    else if (key == 0x52u) selected = 0xCu;
    else if (key == 0x44u) selected = 0xAu;
    else selected = key - 0x30u;
    func_089641C4(game, colour, word(game, self + 0x23Cu) + 0x20u);
    put_float(game, colour + 0xCu, flag != 0u ? 1.0f : 0.5f);
    glyph(word(game, list), selected, 2u);
    func_089DB204(game, window, 3u, colour);
}

// The clock window at self[0x40] (nothing when null): prepares it unless func_089DDC94 gives 0xE, then draws the two halfwords of the
// record from func_08C7B018 (at +6 and +8, the first taken modulo 12 with its own marker row) as digits from the table at self[0x220].
GT_FUNCTION(0x08812CECu, func_08812CEC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 window = word(game, self + 0x40u);
    if (window == 0u) return;
    const u32 list = self + 0x220u;
    if (func_089DDC94(game, window) != 0xEu) {
        put(game, window + 0xE8u, 6u);
        func_089DE054(game, window, 0xEu);
        func_089DE1BC(game, window, 0xEu);
        const auto glyph = [&](float at, u32 slot, u32 code) { return func_0880E024(game, list, window, slot, code, at, 0.0f); };
        float x = glyph(0.0f, 0u, 0x41u) + 1.0f;
        x = x + 0.0f;
        x = x + (glyph(x, 2u, 0x4Du) + 3.0f);
        x = x + (glyph(x, 4u, 0x30u) + 1.0f);
        x = x + glyph(x, 6u, 0x30u);
        x = x + glyph(x, 8u, 0x3Au);
        x = x + (glyph(x, 0xAu, 0x30u) + 1.0f);
        glyph(x, 0xCu, 0x30u);
    }
    call_address(game, 0x08C7B018u, {frame.at(0u)});
    u32 hours = u16_at(game, frame.at(6u));
    const u32 minutes = u16_at(game, frame.at(8u));
    u32 marker = 0x41u;
    if (hours >= 0xCu) {
        hours -= 0xCu;
        marker = 0x50u;
    }
    // Draws the table row of a character code at a position of the window; the table's float at +8 is its first code.
    const auto draw = [&](u32 position, u32 code, u32 offset) {
        const u32 table = word(game, list);
        const u32 first_code = truncated_word(float_at(game, table + 8u));
        const u32 row = table + ((code + 1u - first_code) << 4) + offset;
        func_089DB078(game, window, position, float_at(game, row), float_at(game, row + 4u), float_at(game, row + 8u), float_at(game, row + 0xCu));
    };
    draw(0u, marker, 0u);
    draw(4u, hours / 10u, 0x300u);
    draw(6u, hours % 10u, 0x300u);
    draw(0xAu, minutes / 10u, 0x300u);
    draw(0xCu, minutes % 10u, 0x300u);
}

// func_08813044(self, q): draws a number as eight digits on the window w = self[0xA8] (nothing when null). When func_089DDC94(w) answers other than 0x10 the window is prepared: w[0xE8] = 6, func_089DE054(w, 0x10), func_089DE1BC(w, 0x10) and, for s = 0xE, 0xC, ... 0: f20 += func_0880E024(self + 0x220, w, s, 0x30; f12 = f20, f13 = 0.0f) + 1.0f (the sum is not used afterwards).
// n = the entry self[0x280 + 4 * i] for the first i in 0..3 whose halfword q[0x558 + 2 * i] equals func_08893684(self[4], 0) (0 when none). When n equals self[0x27C] nothing is drawn; otherwise table = self[0x220] and row(d) = table + ((d - (trunc(table[8]) - 1)) << 4) with the four floats at row + 0x300: func_089DB078(w, 0, row(n % 10) floats) draws the lowest digit, then seven times (index 2, 4, .. 0xE) n = n / 10 and func_089DB078(w, index, the floats of row(n % 10), or of the static record D_08CE29F0 (0x08CE29F0) when n is 0).
// self[0x27C] = n at its last value (the quotient left after the loop, as the asm stores s0).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (window == 0u) return;`; `for (u32 i = 0u; i != 4u; ++i) {`; `if (n != word(rt, self + 0x27Cu)) {`
GT_FUNCTION(0x08813044u, func_08813044, Void, (Game &game, u32 self, u32 q)) {
    const Frame original_frame(game, 0x40u);
    const u32 window = word(game, self + 0xA8u);
    if (window == 0u) return;
    const u32 list = self + 0x220u;
    if (func_089DDC94(game, window) != 0x10u) {
        put(game, window + 0xE8u, 6u);
        func_089DE054(game, window, 0x10u);
        float sum = 0.0f;
        func_089DE1BC(game, window, 0x10u);
        for (u32 s = 0xEu; s != 0xFFFFFFFEu; s -= 2u) {
            const float ret = func_0880E024(game, list, window, s, 0x30u, sum, 0.0f);
            sum = sum + (ret + 1.0f);
        }
    }
    const u32 wanted = func_08893684(game, word(game, self + 4u), 0u);
    u32 n = 0u;
    for (u32 i = 0u; i != 4u; ++i) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, q + 0x558u + 2u * i)))) == wanted) {
            n = word(game, self + 0x280u + 4u * i);
            break;
        }
    }
      // the lw v0 of the compare: the v0 the equal case leaves
    if (n != word(game, self + 0x27Cu)) {
        const auto row_of = [&](u32 table, u32 digit) {
            const s32 rows = static_cast<s32>(truncated_word(float_at(game, table + 8u)));
            return table + ((digit - static_cast<u32>(rows - 1)) << 4u) + 0x300u;
        };
        const u32 table = word(game, list);
        const u32 first = row_of(table, n % 10u);
        func_089DB078(game, window, 0u, float_at(game, first), float_at(game, first + 4u), float_at(game, first + 8u), float_at(game, first + 0xCu));
        for (u32 index = 2u; index != 0x10u; index += 2u) {
            n = n / 10u;
            u32 record;
            if (n == 0u) record = 0x08CE29F0u;
            else record = row_of(word(game, list), n % 10u);
            func_089DB078(game, window, index, float_at(game, record), float_at(game, record + 4u), float_at(game, record + 8u), float_at(game, record + 0xCu));
        }
    }
    put(game, self + 0x27Cu, n);
}

} // namespace gt::game
