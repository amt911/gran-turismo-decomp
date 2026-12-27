// Functions from 08A4C000 on, in address order.
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A4C2ACu, pdistd_EncodeBase64, Void, (Game &game, u32 destination, s32 count, u32 source)) {
    Frame frame(game, 0x30u);
    if (count <= 0) return;  // v0 stays as the caller left it
    u32 object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 text = call_pointer(game, word(game, word(game, object) + 0xDCu), {object, 0u}).v0;
    object = word(game, source);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 length = call_pointer(game, word(game, word(game, object) + 0xD8u), {object}).v0;
    // one and a half times the length, never below 0x80
    const u32 scaled = ((length << 1) + length) >> 1;
    const u32 buffer = func_08B2B5E0(game, scaled < 0x80u ? 0x80u : scaled);
    const u32 written = func_08C1C8F0(game, frame.at(0x2u), buffer, text, length);
    if (static_cast<s32>(written) >= 0) {
        put8(game, buffer + written, 0u);
        func_08B85EB8(game, frame.at(0x4u), buffer, frame.at(0x1u));
        func_08A6D2D4(game, frame.at(0x8u), frame.at(0x4u));
        if (destination != frame.at(0x8u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x8u)));
        gt_core_holder_destroy(game, frame.at(0x8u));
        const u32 data = word(game, frame.at(0x4u));
        if (data - 0xCu != 0x08D74FD0u) {  // not the shared empty header
            if (static_cast<s32>(func_08B60804(game, data - 0x4u, 0xFFFFFFFFu)) <= 0)
                func_08B8542C(game, data - 0xCu);
        }
        put8(game, buffer + 0x0u, 0x21u);
        put8(game, buffer + 0x1u, 0u);
    }
    gt_libc_free(game, buffer);
}

GT_FUNCTION(0x08A4C538u, pdistd_CheckRights, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 value = func_08B1A7A4(game);
    adhoc_new_integer_object(game, temporary, value);
    if (self != temporary) gt_core_holder_reset(game, self, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// func_08A4C76C(target): the 64-bit result of func_08B2E05C() goes to func_08A83160(temp, a1, low, high); the value object
// goes to target.
GT_FUNCTION(0x08A4C76Cu, pdistd_GetSystemTimeMicroSecond, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u64 both = func_08B2E05C(game);
    func_08A83160(game, temporary, 0u, static_cast<u32>(both), static_cast<u32>(both >> 32));
    {
        if (target != temporary) gt_core_holder_reset(game, target, word(game, temporary));
        return gt_core_holder_destroy(game, temporary);
    }
}

GT_FUNCTION(0x08A4C7B8u, pdistd_GetHeapFreeSize, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 value = func_08B35444(game);
    func_08A5FA8C(game, frame.at(0u), value);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A4C800u, pdistd_GetHeapAllocateMax, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(0u);
    const u32 value = func_08B35418(game);
    func_08A5FA8C(game, temporary, value);
    if (self != temporary) gt_core_holder_reset(game, self, word(game, temporary));
    return gt_core_holder_destroy(game, temporary);
}

// func_08A4CCE8(-, i) -> table[i] for i 0..8, table[4] otherwise.
GT_FUNCTION(0x08A4CCE8u, func_08A4CCE8, Word, (Game &game, u32, u32 a1)) {
    constexpr u32 kSmallTable = 0x08C8E8A4u;
    const u32 i = a1 < 9u ? a1 : 4u;
    return word(game, kSmallTable + (i << 2));
}

GT_FUNCTION(0x08A4CD0Cu, func_08A4CD0C, Void, (Game &)) {
}

GT_FUNCTION(0x08A4CD14u, func_08A4CD14, Void, (Game &)) {
}

GT_FUNCTION(0x08A4CDD8u, func_08A4CDD8, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x00000078u);
    Frame frame(game, 0x10u);
    func_08A506B8(game, object, a1);
}

GT_FUNCTION(0x08A4CE38u, func_08A4CE38, Void, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        put(game, self + 0x3Cu, func_08A4CDF4(game, f0, f1, f2, f3));
    }
}

GT_FUNCTION(0x08A4CE60u, func_08A4CE60, Void, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        put(game, self + 0x40u, func_08A4CDF4(game, f0, f1, f2, f3));
    }
}

GT_FUNCTION(0x08A4CEB4u, func_08A4CEB4, Void, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        put(game, self + 0x44u, func_08A4CDF4(game, f0, f1, f2, f3));
    }
}

GT_FUNCTION(0x08A4CF24u, func_08A4CF24, Void, (Game &game, u32 a0, float f0)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = float_at(game, a0 + 0x2Cu);
    kept_f2 = float_at(game, a0 + 0x4Cu);
    kept_f1 = float_at(game, a0 + 0x54u);
    kept_f0 = kept_f0 + f0;
    kept_f1 = kept_f1 - kept_f2;
    put(game, a0 + 0x2Cu, bits_of(kept_f0));
}

GT_FUNCTION(0x08A4CF58u, func_08A4CF58, Void, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x58u) & ~(1u << 8)) | (bit << 8);
    put(game, self + 0x58u, value);
}

GT_FUNCTION(0x08A4CF6Cu, func_08A4CF6C, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = word(game, a0 + 0x74u) + 1u;
    put(game, a0 + 0x74u, answer);
    func_08A50B8C(game, a0);
}

GT_FUNCTION(0x08A4CF7Cu, func_08A4CF7C, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    func_08A50CB0(game);
    answer = word(game, self + 0x74u) - 1u;
    put(game, self + 0x74u, answer);
}

// Updates the flag word (bits 9 and 11 off, 10 on) and clears two counters.
GT_FUNCTION(0x08A4CFACu, func_08A4CFAC, Word, (Game &game, u32 self)) {
    u32 flags = word(game, self + 0x58u);
    put(game, self + 0x64u, 0u);
    flags &= ~0x200u;
    flags |= 0x400u;
    flags &= ~0x800u;
    put(game, self + 0x58u, flags);
    put(game, self + 0x68u, 0u);
    return flags;
}

// Lays out `lines` lines of `text` with `printer`: each line is copied to the stack, measured, aligned by the low bits
// of +0x58 and, unless `measure_only`, drawn at `scale`; `color` and `style` go to the drawing calls.
GT_FUNCTION(0x08A4D0E8u, func_08A4D0E8, Void, (Game &game, u32 printer, u32 text, u32 color, u32 lines, u32 style, u32 measure_only, float scale)) {
    const s32 line_count = signed_of(lines);
    const u32 style_bits = style & 0xFFu;
    const u32 measure_flag = measure_only & 0xFFu;
    Frame frame(game, 0x60u);
    VariableFrame buffers(game, 0u);  // the line buffers, one below the other
    const SavedAndReloaded callers(game, frame,
                        {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                         {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    VisibleRegisters registers(game);
    save_floats(game, frame, 0x50u, 1u);  // the caller's f20
    const u32 locals = buffers.base();
    auto &context = (&game)->ctx;
    context.fpr[20] = scale;
    // Both stay in memory: the line buffers lie right below, and the original reloads them after each line.
    put(game, locals, static_cast<u32>(line_count));
    put(game, locals + 4u, measure_flag);
    if (line_count <= 0) {
        context.fpr[20] = float_at(game, locals + 0x50u);
        return;
    }
    // The callees see the caller's s-registers.
    registers.set(0, printer);
    registers.set(4, text);
    registers.set(6, style_bits);
    registers.set(7, color);
    registers.set(8, locals);
    u32 line = 0u;
    do {
        registers.set(5, line);
        u32 length = 0u;
        if (text != 0u) {
            const s32 first = s8_at(game, text);
            if (first != 0 && first != '\n') {
                u32 cursor = text + 1u;
                s32 character;
                do {
                    character = s8_at(game, cursor);
                    ++cursor;
                    ++length;
                } while (character != 0 && character != '\n');
            }
        }
        registers.set(1, length);
        registers.set(3, length);
        const u32 buffer = buffers.alloca_bytes(length + 1u, 0x1Eu, 4);
        func_08B7C830(game, buffer, text, length + 1u);
        put(game, printer + 0x28u, 0u);
        put8(game, buffer + length, 0u);
        text += length + 1u;
        registers.set(4, text);
        func_08A4CFCC(game, printer, buffer, color, style_bits, 1u);
        registers.set(2, buffer);
        const float width = float_at(game, printer + 0x28u);
        if (float_at(game, printer + 0x34u) < width) put_float(game, printer + 0x34u, width);
        const u32 alignment = u8_at(game, printer + 0x58u) & 3u;
        const float room = float_at(game, printer + 0x50u) - float_at(game, printer + 0x48u);
        if (alignment == 1u) {
            put_float(game, printer + 0x28u, (room - width) * 0.5f);
        } else if (alignment == 2u) {
            put_float(game, printer + 0x28u, room - width);
        }
        if (word(game, locals + 4u) == 0u) func_08A4CFCC(game, printer, buffer, color, style_bits, 0u);
        ++line;
        registers.set(5, line);
        func_08A4CF24(game, printer, scale);
    } while (word(game, locals) != line);
    context.fpr[20] = float_at(game, locals + 0x50u);
}

// 0x08A4D2D4: 0x08A50758(word(a0 + 0x78)).
GT_FUNCTION(0x08A4D2D4u, func_08A4D2D4, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    return func_08A50758(game, word(game, self + 0x78u), a1, a2);
}

GT_FUNCTION(0x08A4D2F0u, func_08A4D2F0, Void, (Game &game, u32 self, u32 a1)) {
    func_08A508E0(game, word(game, self + 120u), a1);
}

GT_FUNCTION(0x08A4D2F8u, func_08A4D2F8, Word, (Game &game, u32 a0)) {
    return func_08A503C8(game, word(game, a0 + 0x00000078u));
}

GT_FUNCTION(0x08A4D300u, func_08A4D300, Word, (Game &game, u32 self)) {
    return func_08A503E4(game, word(game, self + 0x00000078u));
}

// Static init/fini entry: registers only for (1, 0xFFFF).
GT_FUNCTION(0x08A4D3E0u, func_08A4D3E0, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    return func_08B2EDD4(game, 0x08CF68F0u, 0x08CAF140u);
}

// 0x08A4D420 (a0 = the object): resets its default fields: ints -1 at +0x3C and 0xFF000000 at +0x40 and +0x44; floats 1.0 at +0x20, +0x24, +0x7C and
// +0x80; 640.0 at +0x8, +0x18, +0x50; 480.0 at +0xC, +0x1C, +0x54; zero at the other float and word slots listed in the asm; and the flag word at
// +0x58 (its byte 0 cleared, bits 8-9 and 13 and 15 cleared, 0x1C00 set), which it answers.
GT_FUNCTION(0x08A4D420u, func_08A4D420, Void, (Game &game, u32 object)) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float width = 640.0f;
    const float height = 480.0f;
    put(game, object + 0x3Cu, 0xFFFFFFFFu);
    put(game, object + 0x44u, 0xFF000000u);
    put_float(game, object + 0x80u, one);
    put_float(game, object + 0x0u, zero);
    put_float(game, object + 0x4u, zero);
    put_float(game, object + 0x8u, width);
    put_float(game, object + 0xCu, height);
    put_float(game, object + 0x10u, zero);
    put_float(game, object + 0x14u, zero);
    put_float(game, object + 0x18u, width);
    put_float(game, object + 0x1Cu, height);
    put_float(game, object + 0x20u, one);
    put_float(game, object + 0x24u, one);
    for (u32 off = 0x28u; off <= 0x38u; off += 4u) put_float(game, object + off, zero);
    put(game, object + 0x40u, 0xFF000000u);
    for (u32 off = 0x5Cu; off <= 0x68u; off += 4u) put_float(game, object + off, zero);
    for (u32 off = 0x6Cu; off <= 0x78u; off += 4u) put(game, object + off, 0u);
    put_float(game, object + 0x7Cu, one);
    for (u32 off = 0x84u; off <= 0x90u; off += 4u) put(game, object + off, 0u);
    put16(game, object + 0x94u, 0u);
    put(game, object + 0x98u, 0u);
    put8(game, object + 0x58u, 0u);
    u32 flags = word(game, object + 0x58u);
    flags &= ~(0x3u << 8u);
    flags |= 0x1C00u;
    flags &= ~(1u << 13u);
    flags &= ~(1u << 15u);
    put(game, object + 0x58u, flags);
    put_float(game, object + 0x50u, width);
    put_float(game, object + 0x4Cu, zero);
    put_float(game, object + 0x54u, height);
    put(game, object + 0x9Cu, 0u);
    put_float(game, object + 0xA0u, zero);
    put(game, object + 0xA4u, 0u);
    put_float(game, object + 0x48u, zero);
}

// func_08A4D57C(dest = a0, text = a1): scans a zero-terminated string for '*' items. dest[0x20] / dest[0x24] start as 1.0f; each '*' is followed by a number (func_08A4CD7C(p, &n, p, 100) parses it into a stack word, default 100) and optionally ',' and a second number
// (default: the first); the two numbers times 0.01f (cvt.s.w then mul.s) become dest[0x20] and dest[0x24]; the scan goes on after the last number. Afterwards the text up to the first '*' (copied by func_08B79A88 into the stack buffer sp+8 and terminated there) goes to
// func_08A4CDD8(dest, buffer); text with no '*' goes to it whole; a prefix of 0x3F or more bytes is dropped and v0 = 0. a1 == 0 returns at once with v0 untouched.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand): a1 == 0; EVERY '*' path (the loop only ever saw text without '*': `c != '*'` was never false, so the number parsing, the ',' pair, the 0.01f scale stores, the prefix copy through func_08B79A88 and the 0x3F-byte limit never ran) -
// weakest proof of the batch. The only compared path is: dest[0x20] = dest[0x24] = 1.0f, scan to the terminator, func_08A4CDD8(dest, text).
GT_FUNCTION(0x08A4D57Cu, func_08A4D57C, Void, (Game &game, u32 dest, u32 text)) {
    if (text == 0u) return;
    Frame frame(game, 0x80u);
    const float scale = std::bit_cast<float>(0x3C23D70Au);
    put_float(game, dest + 0x20u, 1.0f);
    put_float(game, dest + 0x24u, 1.0f);
    u32 first_star = 0u;  // s0
    u32 p = text;         // v1
    for (;;) {
        const u32 c = static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, p))));
        const u32 next = p + 1u;  // a2
        if (c == 0u) break;
        if (c != 0x2Au) {
            p = next;
            continue;
        }
        put(game, frame.at(0u), 100u);
        if (first_star == 0u) first_star = p;  // movz in the jal's delay slot
        u32 position = func_08A4CD7C(game, next, frame.at(0u));
        u32 a3 = word(game, frame.at(0u));
        put(game, frame.at(4u), a3);
        if (static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, position)))) == 0x2Cu) {
            position = func_08A4CD7C(game, position + 1u, frame.at(4u));
            a3 = word(game, frame.at(0u));
        }
        const float x = hot::psp_mul(static_cast<float>(signed_of(a3)), scale);
        const float y = hot::psp_mul(static_cast<float>(signed_of(word(game, frame.at(4u)))), scale);
        put_float(game, dest + 0x20u, x);
        put_float(game, dest + 0x24u, y);
        p = position;
    }
    if (first_star == 0u) {
        func_08A4CDD8(game, dest, text);
        return;
    }
    const u32 length = first_star - text;
    if (!(signed_of(length) < 0x3F)) {
        return;
    }
    const u32 buffer = frame.at(8u);
    gt_libc_memcpy(game, buffer, text, length);
    put8(game, buffer + length, 0u);  // the delay slot of the jal below
    func_08A4CDD8(game, dest, buffer);
}

// Sets two floats and clears flag bit 8.
GT_FUNCTION(0x08A4D720u, func_08A4D720, Void, (Game &game, u32 self, float f0, float f1)) {
    const u32 flags = word(game, self + 0x58u) & ~0x100u;
    put_float(game, self + 0x28u, f0);
    put(game, self + 0x58u, flags);
    put_float(game, self + 0x2Cu, f1);
}

// func_08A4D738(this, a, b): +0x28 = a, +0x2C = the float at +0x24 × 11.5 + b, clearing bit 8 of +0x58.
GT_FUNCTION(0x08A4D738u, func_08A4D738, Void, (Game &game, u32 self, float f0, float f1)) {
    const float scaled = hot::psp_mul(float_at(game, self + 0x24u), 11.5f) + f1;
    const u32 flags = word(game, self + 0x58u) & ~0x100u;
    put(game, self + 0x28u, std::bit_cast<u32>(f0));
    put(game, self + 0x58u, flags);
    put(game, self + 0x2Cu, std::bit_cast<u32>(scaled));
}

// func_08A4DA48(this, a) -> the height func_08A4D79C(this, a, 0, 0, 1) measures into +0x28 (this's +0x3C kept),
// 0 for hidden items (+0x58 bit 9).
GT_FUNCTION(0x08A4DA48u, func_08A4DA48, Float, (Game &game, u32 self, u32 a1)) {
    float result = 0.0f;
    if ((word(game, self + 88u) & 512u) != 0u) {
        return 0.0f;
    }
    const u32 kept = word(game, self + 60u);
    put(game, self + 40u, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_08A4D79C(game, self, a1, 0u, 0u, 1u);
    }
    result = float_at(game, self + 40u);
    put(game, self + 60u, kept);
    return result;
}

// func_08A4DB18(renderer, a, extra): func_08A4D79C(renderer, a, 0, 0, 0) with `extra` in +0x6C
// for the duration of the call.
GT_FUNCTION(0x08A4DB18u, func_08A4DB18, Void, (Game &game, u32 renderer, u32 a1, u32 a2)) {
    put(game, renderer + 0x6Cu, a2);
    {
        Frame frame(game, 0x10u);
        (void)func_08A4D79C(game, renderer, a1, 0u, 0u, 0u);
    }
    put(game, renderer + 0x6Cu, 0u);
}

// func_08A4D420 with other constants:
GT_FUNCTION(0x08A4DBA4u, func_08A4DBA4, Word, (Game &game, u32 object)) {
    const float zero = 0.0f;
    const float one = 1.0f;
    const float width = 640.0f;
    const float height = 480.0f;
    put(game, object + 0x3Cu, 0xFFFFFFFFu);
    put(game, object + 0x44u, 0xFF000000u);
    put_float(game, object + 0x80u, one);
    put_float(game, object + 0x0u, zero);
    put_float(game, object + 0x4u, zero);
    put_float(game, object + 0x8u, width);
    put_float(game, object + 0xCu, height);
    put_float(game, object + 0x10u, zero);
    put_float(game, object + 0x14u, zero);
    put_float(game, object + 0x18u, width);
    put_float(game, object + 0x1Cu, height);
    put_float(game, object + 0x20u, one);
    put_float(game, object + 0x24u, one);
    for (u32 off = 0x28u; off <= 0x38u; off += 4u) put_float(game, object + off, zero);
    put(game, object + 0x40u, 0xFF000000u);
    for (u32 off = 0x5Cu; off <= 0x68u; off += 4u) put_float(game, object + off, zero);
    for (u32 off = 0x6Cu; off <= 0x78u; off += 4u) put(game, object + off, 0u);
    put_float(game, object + 0x7Cu, one);
    for (u32 off = 0x84u; off <= 0x90u; off += 4u) put(game, object + off, 0u);
    put16(game, object + 0x94u, 0u);
    put(game, object + 0x98u, 0u);
    put8(game, object + 0x58u, 0u);
    u32 flags = word(game, object + 0x58u);
    flags &= ~(0x3u << 8u);
    flags |= 0x1C00u;
    flags &= ~(1u << 13u);
    flags &= ~(1u << 15u);
    put(game, object + 0x58u, flags);
    put_float(game, object + 0x50u, width);
    put_float(game, object + 0x4Cu, zero);
    put_float(game, object + 0x54u, height);
    put(game, object + 0x9Cu, 0u);
    put_float(game, object + 0xA0u, zero);
    put(game, object + 0xA4u, 0u);
    put_float(game, object + 0x48u, zero);
    return flags;
}

GT_FUNCTION(0x08A4DD0Cu, func_08A4DD0C, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 8u);
    kept_v1 = word(game, answer + 0x1Cu);
    kept_v1 = u16_at(game, kept_v1 + 0xCu);
    return static_cast<float>(static_cast<s32>(kept_v1));
}

GT_FUNCTION(0x08A4DD24u, func_08A4DD24, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, a0 + 8u);
    kept_v1 = word(game, answer + 0x1Cu);
    kept_v1 = u16_at(game, kept_v1 + 0xEu);
    return static_cast<float>(static_cast<s32>(kept_v1));
}

GT_FUNCTION(0x08A4DF18u, func_08A4DF18, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD1EF8u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08A4DF28u, func_08A4DF28, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD1EF8u);
    return gt_libc_sink_destroy(game, self);
}

GT_FUNCTION(0x08A4DF38u, func_08A4DF38, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD1EF8u);
    {
        Frame frame(game, 0x10u);
        gt_libc_sink_destroy(game, self);
    }
    func_08B64654(game, self);
}

// word(self) read before 0x08B1AC1C and again after it; the difference goes to *out (v1), v0 the callee's.
GT_FUNCTION(0x08A4DF6Cu, func_08A4DF6C, Word, (Game &game, u32 self, u32 out)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 before = word(game, self);
    result = func_08B1AC1C(game, self);
    const u32 difference = word(game, self) - before;
    put(game, out, difference);
    return result;
}

// Orders two halfword ranges: -1 before, 1 after, 0 overlapping.
GT_FUNCTION(0x08A4F4A8u, func_08A4F4A8, Word, (Game &game, u32 left, u32 right)) {
    const s32 left_end = static_cast<s32>(u16_at(game, left + 0x2u)) - 1;
    const s32 right_start = static_cast<s32>(u16_at(game, right));
    s32 order = -1;
    if (!(left_end < right_start)) {
        const s32 right_end = static_cast<s32>(u16_at(game, right + 0x2u)) - 1;
        const s32 left_start = static_cast<s32>(u16_at(game, left));
        order = right_end < left_start ? 1 : 0;
    }
    return static_cast<u32>(order);
}

// 0x08A4F51C (a0 = a small id): a 6-byte record is built on the stack: half at +0 = a0, half at +2 = a0 + 1, half at +4 =
// the half at 0x08CDF640 (the word at 0x08CDF63C is stored over the first four bytes before the halves), and it goes to
// 0x08B77C14(sp, 0x08CDF570, word(0x08CDF56C), 6, 0x08A4F4A8). v0 = 1 when that answered non-zero, else 0.
GT_FUNCTION(0x08A4F51Cu, func_08A4F51C, Word, (Game &game, u32 id)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, 0x08CDF63Cu);
    const u32 extra = u16_at(game, 0x08CDF63Cu + 4u);
    const u32 other = word(game, 0x08CDF56Cu);
    put(game, frame.at(0u), table);
    put16(game, frame.at(4u), extra);
    put16(game, frame.at(2u), id + 1u);
    put16(game, frame.at(0u), id);
    const u32 result = gt_libc_bsearch(game, frame.at(0u), 0x08CDF570u, other, 6u, 0x08A4F4A8u);
    return result != 0u ? 1u : 0u;
}

// Sums, over the entries of the table at 0x08CDF572 (six bytes each, count word at 0x08CDF56C), the difference between each halfword and the one before it.
GT_FUNCTION(0x08A4F580u, func_08A4F580, Word, (Game &game)) {
    const s32 count = static_cast<s32>(word(game, 0x08CDF56Cu));
    u32 sum = 0u;
    for (s32 i = 0; i < count; ++i) {
        const u32 entry = 0x08CDF572u + static_cast<u32>(i) * 6u;
        const u32 current = u16_at(game, entry);
        const u32 previous = u16_at(game, entry - 2u);
        sum += current - previous;
    }
    return sum;
}

GT_FUNCTION(0x08A4F6ECu, func_08A4F6EC, Void, (Game &game, u32 self)) {
    u32 next;
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 0xCu);
        if (first != 0u) func_08B61FC0(game, first);
        next = word(game, self + 8u);
    }
    if (next != 0u) gt_libc_free(game, next);
}

GT_FUNCTION(0x08A4F73Cu, func_08A4F73C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = u16_at(game, a1 + 2u);
    kept_v1 = word(game, a0 + 0xCu);
    return kept_v1 + (answer << 3);
}

// 0x08A4F784 (a0 = descriptor, a1 = command block, a2 = 16-bit selector): 0x08A4F5C0 answers a 48-bit key (v0 and v1), the
// import 0x08C7ACB0 fills the record at frame+0x20, the descriptor's table of `count`-byte entries gets entry `key high` cleared,
// 0x08C7ACA8 is issued, and the record's bytes are stored in the 8-byte slot `key high` of the descriptor's second table.
// v0 = the record's word at +0x30 (frame+0x50), v1 = the slot.
GT_FUNCTION(0x08A4F784u, func_08A4F784, Void, (Game &game, u32 descriptor, u32 block, u32 selector)) {
    Frame frame(game, 0x90u);
    const u32 masked = selector & 0xFFFFu;
    const u64 key = func_08A4F5C0(game, selector);
    put16(game, frame.at(0x64u), static_cast<u32>(key >> 32));
    const u32 key_tail = u16_at(game, frame.at(0x64u));
    put(game, frame.at(0u), static_cast<u32>(key));
    put(game, frame.at(0x60u), static_cast<u32>(key));
    put16(game, frame.at(4u), key_tail);
    call_address(game, 0x08C7ACB0u, {block, masked, frame.at(0x20u), static_cast<u32>(key)});

    const u32 entries = word(game, descriptor + 8u);
    const u32 entry_size = u16_at(game, descriptor + 0x12u);
    const u32 index = u16_at(game, frame.at(2u));
    const u32 flags = u8_at(game, descriptor + 4u);
    const u32 kind = u8_at(game, descriptor + 5u);
    put16(game, frame.at(0x16u), kind);
    const u32 entry = entries + index * entry_size;
    put(game, frame.at(0x1Cu), entry);
    put16(game, frame.at(0x18u), flags >> 1);  // ext 1..7 of a byte
    put16(game, frame.at(0x14u), flags);
    put(game, frame.at(8u), 0u);
    put16(game, frame.at(0x1Au), 0u);
    put(game, frame.at(0xCu), 0u);
    put(game, frame.at(0x10u), 0u);
    gt_libc_memset(game, entry, 0u, entry_size);
    const u32 flags_after = u8_at(game, descriptor + 4u);
    const u32 kind_after = u8_at(game, descriptor + 5u);
    call_address(game, 0x08C7ACA8u, {block, masked, frame.at(8u), 0u, 0u, flags_after, kind_after});

    const u32 slot = word(game, descriptor + 0xCu) + (index << 3);
    put8(game, slot, word(game, frame.at(0x28u)));
    put8(game, slot + 1u, word(game, frame.at(0x2Cu)));
    put8(game, slot + 2u, word(game, frame.at(0x20u)));
    put8(game, slot + 3u, word(game, frame.at(0x24u)));
    const u32 answer = word(game, frame.at(0x50u));
    put16(game, slot + 6u, masked);
    put16(game, slot + 4u, answer);
    high_word_before(game, slot);
}

// 0x08A4FB80 (a0 = object): looks up a record, fills the four bytes at +4..+7 and the half at +0x12; v0 = 1 on
// success, 0 when either lookup fails.
GT_FUNCTION(0x08A4FB80u, func_08A4FB80, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x120u);
    const u32 sp = frame.at(0u);
    const u32 found = func_08A4F8B4(game, self, a1, a2);
    if (found == 0u) {
        return 0u;
    }
    const u32 rejected = call_address(game, 0x08C7AC78u, {found, sp}).v0;
    if (rejected != 0u) {
        return 0u;
    }
    func_08A4F76C(game, self, found);
    const u32 trunc0 = truncated_word(float_at(game, sp + 0x30u));
    const float negated = -float_at(game, sp + 0x34u);
    const u32 half50 = u16_at(game, sp + 0x50u);
    const u32 trunc1 = truncated_word(negated);
    const u32 byte52 = u16_at(game, sp + 0x52u);
    u32 aligned = half50 & 0xFFu;
    const u32 misaligned = aligned & 3u;
    put8(game, self + 6u, static_cast<u8>(trunc0 + 1u));
    put8(game, self + 5u, static_cast<u8>(byte52));
    put8(game, self + 4u, static_cast<u8>(half50));
    put8(game, self + 7u, static_cast<u8>(trunc1 + 1u));
    if (misaligned != 0u) {
        do {
            aligned = (aligned + 1u) & 0xFFu;
        } while ((aligned & 3u) != 0u);
        put8(game, self + 4u, static_cast<u8>(aligned));
    }
    const u32 width = u8_at(game, self + 5u);
    const u32 packed = (((aligned >> 1) * width) + 0xFu) & ~0xFu;
    put16(game, self + 0x12u, static_cast<u16>(packed));
    return 1u;
}

// func_08A4FCBC (a0 = object, a1 read by func_08B93CD8): func_08B93CD8(object, a1, &frame[0]) fills object+0 and the
// bytes / words at +4..+0xC are cleared; then func_08A4F580() takes no argument and returns a total that becomes the
// half at +0x10 (the half at +0x12 is zeroed) and stays in v0.
GT_FUNCTION(0x08A4FCBCu, func_08A4FCBC, Word, (Game &game, u32 self, u32 inherited)) {
    Frame frame(game, 0x20u);
    func_08B93CD8(game, self, inherited, frame.at(0u));
    put8(game, self + 4u, 0u);
    put8(game, self + 5u, 0u);
    put8(game, self + 6u, 0u);
    put8(game, self + 7u, 0u);
    put(game, self + 8u, 0u);
    put(game, self + 0xCu, 0u);
    const u32 total = func_08A4F580(game);
    put16(game, self + 0x10u, total);
    put16(game, self + 0x12u, 0u);
    return total;
}

// The name string of an error or status code.
GT_FUNCTION(0x08A4FDB0u, func_08A4FDB0, Word, (Game &, u32 a0)) {
    u32 name;
    switch (a0) {
    case 0x00000000u: name = 0x08CAF21Cu; break;
    case 0x80460001u: name = 0x08CAF230u; break;
    case 0x80460002u: name = 0x08CAF248u; break;
    case 0x80460003u: name = 0x08CAF25Cu; break;
    case 0x80460004u: name = 0x08CAF270u; break;
    case 0x80460005u: name = 0x08CAF284u; break;
    case 0x80460006u: name = 0x08CAF29Cu; break;
    case 0x80460007u: name = 0x08CAF2B4u; break;
    case 0x80460008u: name = 0x08CAF2CCu; break;
    case 0x80460009u: name = 0x08CAF2E4u; break;
    case 0x8046000Au: name = 0x08CAF300u; break;
    case 0x8046000Bu: name = 0x08CAF31Cu; break;
    case 0x8046000Cu: name = 0x08CAF33Cu; break;
    case 0x8046000Du: name = 0x08CAF354u; break;
    case 0x8046000Eu: name = 0x08CAF36Cu; break;
    case 0x8046FFFFu: name = 0x08CAF1FCu; break;
    default: name = 0x08CAF214u; break;
    }
    return name;
}

// func_08837498 with other constants:
GT_FUNCTION(0x08A4FF18u, func_08A4FF18, Word, (Game &game, u32, u32 a1)) {
    return static_cast<u32>(gt_libc_malloc(game, a1));
}

GT_FUNCTION(0x08A4FF20u, func_08A4FF20, Void, (Game &game, u32, u32 a1)) {
    gt_libc_free(game, a1);
}

// Runs the lookup into a result record and returns a new three-word node from it, or an error code.
GT_FUNCTION(0x08A4FF28u, func_08A4FF28, Word, (Game &game, u32, u32 query, u32 status)) {
    Frame frame(game, 0x90u);
    func_08B10204(game, frame.at(0x40u), query, 1u);
    for (u32 offset = 0u; offset < 0x3Cu; offset += 4u) put(game, frame.at(offset), word(game, frame.at(0x40u + offset)));
    if (word(game, frame.at(0x0u)) != 0u) {
        put(game, status, 0x80460005u);
        return 0u;
    }
    const u32 node = static_cast<u32>(func_08B62344(game, 0xCu));
    put(game, node, 0u);
    put(game, node + 0x8u, 0u);
    put(game, node + 0x4u, 0u);
    put(game, node, word(game, frame.at(0x20u)));
    put(game, node + 0x8u, word(game, frame.at(0x10u)));
    put(game, status, 0u);
    return node;
}

} // namespace gt::game
