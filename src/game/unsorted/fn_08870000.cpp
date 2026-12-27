// Functions from 08870000 on, in address order.
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08870210u, func_08870210, Void, (Game &)) {
}

GT_FUNCTION(0x088703ACu, func_088703AC, Word, (Game &game, u32 self)) {
    return word(game, self + 12u);
}

GT_FUNCTION(0x088703B4u, func_088703B4, Void, (Game &game, u32 self, u32 a1)) {
    func_08B4E9E0(game, word(game, self + 0x0000000Cu), a1);
}

GT_FUNCTION(0x088703BCu, func_088703BC, Float, (Game &game, u32 self)) {
    return float_at(game, word(game, self + 12u) + static_cast<std::uint32_t>(132));
}

GT_FUNCTION(0x088703C8u, func_088703C8, Word, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 12u);
    put_float(game, inner + 132u, value);
    return word(game, self + 12u);
}

// 0x088703D4 (a0 = this): when |*(body+0x84)| exceeds 0.000... (asm constant 0x3A83126F), 0x08B4F174 gets the scaled value
// and 0x08B4DBC4 the stack word; the body's +0x84 word is then zeroed (the body read again after the calls, and returned).
GT_FUNCTION(0x088703D4u, func_088703D4, Word, (Game &game, u32 self)) {
    const float epsilon = std::bit_cast<float>(0x3A83126Fu);
    const float scale = std::bit_cast<float>(0x3C8EFA35u);
    Frame frame(game, 0x50u);
    u32 body = word(game, self + 0xCu);
    const float value = float_at(game, body + 0x84u);
    if (epsilon < std::fabs(value)) {
        call_pointer(game, 0x08B4F174u, {frame.at(0)}, {hot::psp_mul(value, scale)});
        func_08B4DBC4(game, word(game, self + 0xCu), frame.at(0));
        body = word(game, self + 0xCu);
    }
    put(game, body + 0x84u, 0u);
    return body;
}

// 0x08870448 (a0 = object, f12-f14): stores the three floats at +0x30/+0x34/+0x38 of word(a0 + 0xC); v0 = it.
GT_FUNCTION(0x08870448u, func_08870448, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const u32 holder = word(game, a0 + 0xCu);
    put_float(game, holder + 0x30u, f0);
    put_float(game, holder + 0x34u, f1);
    put_float(game, holder + 0x38u, f2);
}

GT_FUNCTION(0x08870464u, func_08870464, Void, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 12u);
    put_float(game, inner + 48u, value);
}

GT_FUNCTION(0x08870470u, func_08870470, Void, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 12u);
    put_float(game, inner + 52u, value);
}

GT_FUNCTION(0x0887047Cu, func_0887047C, Void, (Game &game, u32 self, float value)) {
    const u32 inner = word(game, self + 12u);
    put_float(game, inner + 56u, value);
}

// Copies a vector into the object at a0+0xC (+0x30).
GT_FUNCTION(0x08870488u, func_08870488, Void, (Game &game, u32 self, u32 in)) {
    const u32 first = word(game, self + 0xCu);
    put(game, first + 0x30u, word(game, in));
    const u32 y = word(game, in + 4u);
    const u32 second = word(game, self + 0xCu);
    put(game, second + 0x34u, y);
    const u32 third = word(game, self + 0xCu);
    put(game, third + 0x38u, word(game, in + 8u));
}

// 0x088704B0 (a0 = object, a1 = destination): reads the pointer at +0xC, copies its four floats at +0x30..+0x3C into the
// frame, and calls 0x08B4B114(destination, source, x, y, z) -- that callee builds the matrix at a1 and never writes v0,
// so v0 stays the source pointer.
GT_FUNCTION(0x088704B0u, func_088704B0, Void, (Game &game, u32 a0, u32 destination)) {
    Frame frame(game, 0x20u);
    const u32 source = word(game, a0 + 0xCu);
    const float x = float_at(game, source + 0x30u);
    const float y = float_at(game, source + 0x34u);
    const float z = float_at(game, source + 0x38u);
    const float w = float_at(game, source + 0x3Cu);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(8u), z);
    put_float(game, frame.at(0xCu), w);
    func_08B4B114(game, destination, source, x, y, z);
}

// Reads four floats of the object at a0+0xC (+0x30) into a1.
GT_FUNCTION(0x088704F4u, func_088704F4, Void, (Game &game, u32 a0, u32 out)) {
    const u32 object = word(game, a0 + 0xCu);
    put(game, out, word(game, object + 0x30u));
    put(game, out + 4u, word(game, object + 0x34u));
    put(game, out + 8u, word(game, object + 0x38u));
    put(game, out + 0xCu, word(game, object + 0x3Cu));
}

// 0x088711E8 (a0 = this): 0x0887E1E0(this) runs, vtable 0x08CBF948 at *this, then 0x08B62344(0xC0): +0x80 / +0x84
// zero, 0x08D752A4 at +0x88, +0x8C..+0x94 cleared, 0x08D752A4 at +0x8 of the three 0xC-byte records from +0x98,
// 0x08B4E648 on the object and on +0x40, the three byte heads at +0x98 cleared. *this + 0xC = the object and +0x10 gets
// the lazily-initialised static 0x08D75368 (guard 0x08D75360, vtable 0x08CBF970). v0 on the already-initialised paths
// is the relocated high half 0x08D70000 the `lui` left, otherwise 0x08B64494's answer.
GT_FUNCTION(0x088711E8u, func_088711E8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CBF948u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xC0u));
    put(game, object + 0x80u, 0u);
    put(game, object + 0x84u, 0u);
    put(game, object + 0x88u, 0x08D752A4u);
    put8(game, object + 0x8Cu, 0u);
    put(game, object + 0x90u, 0u);
    put(game, object + 0x94u, 0u);
    for (u32 index = 0u; index < 3u; ++index) put(game, object + 0x98u + index * 0xCu + 8u, 0x08D752A4u);
    func_08B4E648(game, object);
    func_08B4E648(game, object + 0x40u);
    for (u32 index = 0u; index < 3u; ++index) put8(game, object + 0x98u + index * 0xCu, 0u);
    put(game, self + 0xCu, object);
    u32 v0 = 0x08D70000u;
    if (u8_at(game, 0x08D75360u) == 0u && static_cast<u32>(func_08B6441C(game, 0x08D75360u)) != 0u) {
        put(game, 0x08D75368u, 0x08CBF970u);
        v0 = static_cast<u32>(func_08B64494(game, 0x08D75360u));
    }
    put(game, self + 0x10u, 0x08D75368u);
    return v0;
}

GT_FUNCTION(0x088712F4u, func_088712F4, Void, (Game &)) {
}

// func_0886B130 with other constants:
GT_FUNCTION(0x088712FCu, func_088712FC, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    float kept_f0 = 0.0f;
    const u32 base = word(game, a0 + 12u) + 0x4Cu;
    kept_f0 = float_at(game, base + 0x18u);
    put(game, base + 0xCu, 0u);
    put_float(game, base + 0x8u, kept_f0);
    put_float(game, base + 0x1Cu, f2);
    put_float(game, base + 0x10u, f0);
    put_float(game, base + 0x14u, f1);
    if (f1 <= f2) put_float(game, base + 0x18u, f0);
    const u32 flags = word(game, base + 0x20u) | 3u;
    put(game, base + 0x20u, flags);
    return flags;
}

// Sets a track's state depending on whether f15 is below f14: restart from f12 or stop at f13.
GT_FUNCTION(0x088714BCu, func_088714BC, Void, (Game &game, u32 self, float start, float value, float end, float limit)) {
    const bool running = limit < end;
    const u32 track = word(game, self + 0xCu) + 4u;
    const u32 flags = word(game, track + 0x20u);
    put_float(game, track + 0x8u, running ? start : value);
    put(game, track + 0xCu, 0u);
    const u32 first = word(game, track + 0x8u);
    const u32 second = word(game, track + 0xCu);
    put(game, track + 0x20u, flags & ~3u);
    put(game, track + 0x10u, first);
    put(game, track + 0x14u, second);
    put(game, track + 0x18u, first);
    put(game, track + 0x1Cu, second);
    if (running) {
        const u32 again = word(game, self + 0xCu) + 4u;
        const u32 new_flags = word(game, again + 0x20u);
        const float current = float_at(game, again + 0x18u);
        put_float(game, again + 0x1Cu, limit);
        put(game, again + 0x20u, new_flags | 3u);
        put_float(game, again + 0x8u, current);
        put_float(game, again + 0x10u, value);
        put_float(game, again + 0x14u, end);
        put(game, again + 0xCu, 0u);
    }
}

// The record X = word(a0+0xC)+4. When f14 < f13: f0 = the float at X+0x18, then f14 at X+0x1C, f12 at X+0x10, f13 at X+0x14, the word at
// X+0x20 with its low two bits set, f0 at X+8 and 0 at X+0xC (f0 is returned). Otherwise: f12 at X+8, 0 at X+0xC, the word at X+0x20 with its
// low two bits cleared, and the words at X+8 and X+0xC copied to X+0x10/X+0x14 and X+0x18/X+0x1C. v0 = X in both.
GT_FUNCTION(0x08871568u, func_08871568, Void, (Game &game, u32 a0, float f0, float f1, float f2)) {
    float kept_f0 = 0.0f;
const u32 record = word(game, a0 + 0xCu) + 4u;
u32 flags = word(game, record + 0x20u);
if (f2 < f1) {
    kept_f0 = float_at(game, record + 0x18u);
    put_float(game, record + 0x1Cu, f2);
    flags |= 3u;
    put_float(game, record + 0x10u, f0);
    put_float(game, record + 0x14u, f1);
    put(game, record + 0x20u, flags);
    put_float(game, record + 8u, kept_f0);
    put(game, record + 0xCu, 0u);
    return;
}
put_float(game, record + 8u, f0);
flags = (flags >> 2) << 2;
put(game, record + 0xCu, 0u);
const u32 low = word(game, record + 8u);
const u32 high = word(game, record + 0xCu);
put(game, record + 0x20u, flags);
put(game, record + 0x10u, low);
put(game, record + 0x14u, high);
put(game, record + 0x18u, low);
put(game, record + 0x1Cu, high);
}

GT_FUNCTION(0x088715D8u, func_088715D8, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    float kept_f0 = 0.0f;
    const u32 base = word(game, a0 + 12u) + 0x28u;
    kept_f0 = float_at(game, base + 0x18u);
    put(game, base + 0xCu, 0u);
    put_float(game, base + 0x8u, kept_f0);
    put_float(game, base + 0x1Cu, f2);
    put_float(game, base + 0x10u, f0);
    put_float(game, base + 0x14u, f1);
    if (f1 <= f2) put_float(game, base + 0x18u, f0);
    const u32 flags = word(game, base + 0x20u) | 3u;
    put(game, base + 0x20u, flags);
    return flags;
}

GT_FUNCTION(0x08871794u, func_08871794, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_0887E1E0(game, self);
    put(game, self, 0x08CBF9A0u);
    const u32 o = static_cast<u32>(func_08B62344(game, 0x70u));
    put(game, o, 0u);
    put(game, o + 4u, 0x3F800000u);
    const u32 a2 = o + 4u;
    const u32 v3 = word(game, a2 + 0x20u);
    put(game, a2 + 8u, 0u);
    put(game, a2 + 0xCu, 0u);
    put(game, a2 + 0x20u, v3 & ~7u);
    put(game, a2 + 0x18u, 0u);
    put(game, a2 + 0x1Cu, 0u);
    put(game, a2 + 0x10u, 0u);
    put(game, a2 + 0x14u, 0u);
    put(game, a2 + 4u, 0x40000000u);
    put(game, o + 0x28u, 0u);
    const u32 a1 = o + 0x28u;
    const u32 v3a1 = word(game, a1 + 0x20u);
    put(game, a1 + 8u, 0u);
    put(game, a1 + 0xCu, 0u);
    put(game, a1 + 0x20u, v3a1 & ~7u);
    put(game, a1 + 0x18u, 0u);
    put(game, a1 + 0x10u, 0u);
    put(game, a1 + 0x1Cu, 0u);
    put(game, a1 + 0x14u, 0u);
    put(game, a1 + 4u, 0x3F800000u);
    put(game, o + 0x4Cu, 0u);
    const u32 a3 = o + 0x4Cu;
    const u32 v3a3 = word(game, a3 + 0x20u);
    put(game, a3 + 8u, 0u);
    put(game, a3 + 0xCu, 0u);
    put(game, a3 + 4u, 0x3F800000u);
    put(game, a3 + 0x18u, 0u);
    put(game, a3 + 0x1Cu, 0u);
    put(game, a3 + 0x20u, v3a3 & ~7u);
    put(game, a3 + 0x10u, 0u);
    put(game, a3 + 0x14u, 0u);
    put(game, a2 + 0x20u, word(game, a2 + 0x20u) | 4u);
    put(game, self + 0xCu, o);
    u32 v0 = static_cast<u32>(s8_at(game, 0x08D75370u));
    if (v0 == 0u) {
        v0 = static_cast<u32>(func_08B6441C(game, 0x08D75370u));
        if (v0 != 0u) {
            put(game, 0x08D7537Cu, 0x08CBF9C8u);
            v0 = static_cast<u32>(func_08B64494(game, 0x08D75370u));
        }
    }
    put(game, self + 0x10u, 0x08D7537Cu);
    return v0;
}

// Copy the three floats at source into the block at self+0x5C (offsets 0x18, 0x1C, 0x20; f0 gets the third).
GT_FUNCTION(0x088723B8u, func_088723B8, Void, (Game &game, u32 a0, u32 source)) {
    const u32 block = word(game, a0 + 0x5Cu);
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const u32 base = block + 0x18u;
    put(game, base, bits_of(x));
    put(game, base + 8u, bits_of(z));
    put(game, base + 4u, bits_of(y));
}

GT_FUNCTION(0x088723DCu, func_088723DC, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 92u);
    put(game, inner + 16u, value);
}

GT_FUNCTION(0x088723E8u, func_088723E8, Word, (Game &game, u32 self)) {
    return word(game, self + 92u) + 8u;
}

// Forwards the members at +0x5C and +8 and the address of +0xC.
GT_FUNCTION(0x08872470u, func_08872470, Void, (Game &game, u32 self)) {
    const u32 second = word(game, self + 0x8u);
    const u32 first = word(game, self + 0x5Cu);
    func_088723F4(game, first, second);
}

// func_08872484(out, obj): out = the matrix func_08AF432C builds from obj + 12; when bits 0 and 1 of the word at obj[23]'s +0x100 are both set it is
// multiplied (func_08B4E994) by the matrix at obj[23] + 0x130 and copied (func_08B4E734) to out. v0 = out.
// Branches the routes do not take (checked against the asm by hand): the multiplying path (both bits set): the matrix is built in the frame (+0), the
// product goes to +0x40, a2 = obj[23] + 0x130 is loaded after the first call and added in the delay slot of the second, the copy gets (out, frame + 0x40) and
// the function leaves through the `j` with v0 = out. The routes only reach the single call with the destination `out`.
GT_FUNCTION(0x08872484u, func_08872484, Word, (Game &game, u32 out, u32 obj)) {
    Frame frame(game, 0x90u);
    const u32 flags = word(game, word(game, obj + 0x5Cu) + 0x100u);
    if ((flags & 1u) != 0u && ((flags >> 1) & 1u) != 0u) {
        (void)func_08AF432C(game, frame.at(0u), obj + 0xCu);
        const u32 basis = word(game, obj + 0x5Cu) + 0x130u;
        (void)func_08B4E994(game, frame.at(0x40u), frame.at(0u), basis);
        (void)func_08B4E734(game, out, frame.at(0x40u));
    } else {
        (void)func_08AF432C(game, out, obj + 0xCu);
    }
    return out;
}

// Clears two 16-byte blocks of the member at +0x5C.
GT_FUNCTION(0x08872514u, func_08872514, Void, (Game &game, u32 self)) {
    const u32 first = word(game, self + 0x5Cu);
    put(game, first + 0x110u, 0u);
    put(game, first + 0x11Cu, 0u);
    put(game, first + 0x114u, 0u);
    put(game, first + 0x118u, 0u);
    const u32 second = word(game, self + 0x5Cu);
    put(game, second + 0x120u, 0u);
    put(game, second + 0x12Cu, 0u);
    put(game, second + 0x124u, 0u);
    put(game, second + 0x128u, 0u);
}

// 0x088725E4 (a0 = object, a1 = a flag, f12 / f13 = the low / high of a range, f14 = a value): the packet at +0x5C + 0x24
// takes 0 / 0 (or 1.0f / 0 with the flag clear) and its span keeps the previous coordinate; with the flag set the
// range goes into +0x10 / +0x14 / +0x1C, 1.0f into +0x10 and +0x18 (the latter only when low <= high) and +0x20 gets
// the low two bits set; tail call 0x08872548(+0x5C, a0 + 0xC).
GT_FUNCTION(0x088725E4u, func_088725E4, Void, (Game &game, u32 self, u32 a1, float low, float high, float value)) {
    const u32 flag = a1 & 0xFFu;
    const float one = 1.0f;
    if (flag != 0u) {
        const bool ordered = low <= high;
        const u32 packet = word(game, self + 0x5Cu) + 0x24u;
        const u32 flags = word(game, packet + 0x20u) & ~3u;
        put(game, packet + 8u, 0u);
        put(game, packet + 0xCu, 0u);
        const u32 x = word(game, packet + 8u);
        const u32 y = word(game, packet + 0xCu);
        put(game, packet + 0x20u, flags);
        put(game, packet + 0x10u, x);
        put(game, packet + 0x14u, y);
        put(game, packet + 0x18u, x);
        put(game, packet + 0x1Cu, y);
        put_float(game, word(game, self + 0x5Cu) + 0x28u, value);
        const u32 span = word(game, self + 0x5Cu) + 0x24u;
        const float previous = float_at(game, span + 0x18u);
        put(game, span + 0xCu, 0u);
        put_float(game, span + 8u, previous);
        put_float(game, span + 0x1Cu, high);
        put_float(game, span + 0x10u, one);
        put_float(game, span + 0x14u, low);
        if (ordered) put_float(game, span + 0x18u, one);
        put(game, span + 0x20u, word(game, span + 0x20u) | 3u);
    } else {
        const u32 packet = word(game, self + 0x5Cu) + 0x24u;
        const u32 flags = word(game, packet + 0x20u) & ~3u;
        put_float(game, packet + 8u, one);
        put(game, packet + 0xCu, 0u);
        const u32 x = word(game, packet + 8u);
        const u32 y = word(game, packet + 0xCu);
        put(game, packet + 0x20u, flags);
        put(game, packet + 0x10u, x);
        put(game, packet + 0x14u, y);
        put(game, packet + 0x18u, x);
        put(game, packet + 0x1Cu, y);
    }
    func_08872548(game, word(game, self + 0x5Cu), self + 0xCu);
}

// 0x088728B0: tail call func_08872834(word(a0 + 0x5C), a0 + 0xC).
GT_FUNCTION(0x088728B0u, func_088728B0, Void, (Game &game, u32 self)) {
    func_08872834(game, word(game, self + 0x5Cu), self + 0xCu);
}

GT_FUNCTION(0x08872940u, func_08872940, Word, (Game &game, u32 output, u32 self)) {
    Frame frame(game, 0x60u);
    const u32 found = func_0886B920(game, word(game, self + 8u), 0x08C9F8A0u, 0u);
    const u32 kind = word(game, word(game, self + 0x5Cu) + 0x10u);
    if (kind < 2u && found != 0u) {
        // The object's virtual at +0x28 (object, frame, name) leaves a vector in the frame at +0x30.
        const u32 function = word(game, word(game, found) + 0x28u);
        call_pointer(game, function, {found, frame.at(0u), 0x08C9F8A4u});
        const u32 x = word(game, frame.at(0x30u));
        const u32 y = word(game, frame.at(0x34u));
        const u32 z = word(game, frame.at(0x38u));
        put(game, output + 4u, y);
        put(game, output, x);
        put(game, output + 8u, z);
    } else if (kind == 2u || kind == 3u) {
        put(game, output + 8u, word(game, self + 0x34u));
        put(game, output, word(game, self + 0x2Cu));
        put(game, output + 4u, word(game, self + 0x30u));
        if (kind == 3u) {
            put(game, frame.at(8u), word(game, self + 0x28u));
            put(game, frame.at(4u), word(game, self + 0x24u));
            put(game, frame.at(0u), word(game, self + 0x20u));
            func_08B4AA68(game, output, output, frame.at(0u));
            const float scale = float_at(game, word(game, self + 0x5Cu) + 0x14u);
            const float squared = func_08B4A720(game, output);
            const float length = std::sqrt(squared);
            func_08B4A5E8(game, output, scale / length);
            func_08B4AA34(game, output, output, frame.at(0u));
        }
    } else {
        put(game, output, 0u);
        put(game, output + 4u, 0u);
        put(game, output + 8u, 0u);
    }
    func_08B4AA34(game, output, output, word(game, self + 0x5Cu) + 0x18u);
    return output;
}

// Clears bit 0 of the flags (+0x100) of the member at self+0x5C, scales the source's float answer (slot 0x1C) by 0x0886B0F8 and 60 and
// passes it on; when 0886B444(+8, 3) is zero and 0886A9A0(+4, 5) finds an object, applies its data and sets bit 0 again.
GT_FUNCTION(0x08872E18u, func_08872E18, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 block = self + 0xCu;
    const u32 member = word(game, self + 0x5Cu);
    put(game, member + 0x100u, word(game, member + 0x100u) & ~1u);
    float scale = call_virtual(game, source, 0x1Cu, {source}).f0;
    scale = scale * func_0886B0F8(game, word(game, self + 8u));
    func_088728C0(game, word(game, self + 0x5Cu), block);
    func_08872054(game, word(game, self + 0x5Cu), scale * 60.0f);
    if (func_0886B444(game, word(game, self + 8u), 3u) == 0u) {
        const u32 found = func_0886A9A0(game, word(game, self + 4u), 5u);
        if (found != 0u) {
            func_0886F8CC(game);
            func_0886F8E4(game);
            const u32 target = word(game, self + 0x5Cu);
            const u32 data = func_0886F8D4(game);
            func_08872AC8(game, target, block, data);
            const u32 flags = word(game, word(game, self + 0x5Cu) + 0x100u) | 1u;
            put(game, word(game, self + 0x5Cu) + 0x100u, flags);
        }
    }
    frame.close();
    func_0890AEBC(game);
}

// Prints three vectors of an object (at +0x20, +0x2C, +0x38) and then the float at +0x10 to `target`, each float turned into a double.
GT_FUNCTION(0x08872F28u, func_08872F28, Void, (Game &game, u32 object, u32 target)) {
    Frame frame(game, 0x40u);
    float last = 0.0f;
    const auto print_vector = [&](u32 vector, u32 format, bool read_last) {
        const u64 x = func_08B70F28(game, float_at(game, vector));
        const u64 y = func_08B70F28(game, float_at(game, vector + 4u));
        const u64 z = func_08B70F28(game, float_at(game, vector + 8u));
        if (read_last) last = float_at(game, object + 0x10u);
        func_08B96B54(game, target, format, static_cast<u32>(x), static_cast<u32>(x >> 32), static_cast<u32>(y), static_cast<u32>(y >> 32),
                      static_cast<u32>(z), static_cast<u32>(z >> 32));
    };
    print_vector(object + 0x20u, 0x08C9F8F4u, true);
    print_vector(object + 0x2Cu, 0x08C9F910u, false);
    print_vector(object + 0x38u, 0x08C9F92Cu, false);
    const u64 value = func_08B70F28(game, last);
    frame.close();
    func_08B96B54(game, target, 0x08C9F948u, static_cast<u32>(value), static_cast<u32>(value >> 32));
}

// 0x08873260 (a0 = this, a1 = a flag byte, a2 = a name): bit 3 of the command block's +0x100 word comes from the flag's
// low bit and the four words at +0x120 are cleared. An empty name goes through the local at sp+4 (0x08B958A8 into
// block+0x10C, released by 0x08B60804 / 0x08B93554); a name goes through 0x08B35F60 and 0x08B945C4(block+0x10C, name,
// index). With the flag set, 0x08AF43D0(this + 0xC, block + 0x120) finishes. v0 = the last call's (nothing is set when
// neither branch calls).
GT_FUNCTION(0x08873260u, func_08873260, Void, (Game &game, u32 self, u32 a1, u32 name)) {
    const u32 flag = a1 & 0xFFu;
    Frame frame(game, 0x30u);
    const u32 first_block = word(game, self + 0x5Cu);
    put(game, first_block + 0x100u, (word(game, first_block + 0x100u) & ~8u) | ((flag & 1u) << 3u));
    const u32 command = word(game, self + 0x5Cu) + 0x120u;
    put(game, command, 0u);
    put(game, command + 0xCu, 0u);
    put(game, command + 4u, 0u);
    put(game, command + 8u, 0u);
    if (name == 0u || s8_at(game, name) == 0) {
        const u32 local = frame.at(4u);
        put(game, local, 0x08D75298u + 0xCu);
        func_08B958A8(game, local, word(game, self + 0x5Cu) + 0x10Cu);
        const u32 value = word(game, local);
        const u32 inner = value - 0xCu;
        if (inner != 0x08D75298u) {
            const u32 released = func_08B60804(game, value - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(released) <= 0) func_08B93554(game, inner);
        }
    } else {
        const u32 index = gt_libc_strlen(game, name);
        func_08B945C4(game, word(game, self + 0x5Cu) + 0x10Cu, name, index);
    }
    if (flag != 0u) func_08AF43D0(game, self + 0xCu, word(game, self + 0x5Cu) + 0x120u);
}

// 0x0887336C (a0 = object): a destructor. It stamps 0x08CBFA2C at +0xC and 0x08CBFA00 at +0, releases the object at +0x60
// through its vtable slot 0 (the string at +0x5C goes as a1; both words are cleared), re-stamps +0xC with 0x08CD7310 and
// runs 0x08AF484C(+0xC), then leaves 0x08CBF428 in both +0 and v0.
GT_FUNCTION(0x0887336Cu, func_0887336C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self + 0xCu, 0x08CBFA2Cu);
    put(game, self, 0x08CBFA00u);
    const u32 member = word(game, self + 0x5Cu + 4u);  // s1 + 4: s1 is the object's +0x5C
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, word(game, self + 0x5Cu)});
        put(game, self + 0x5Cu + 4u, 0u);
        put(game, self + 0x5Cu, 0u);
    }
    put(game, self + 0xCu, 0x08CD7310u);
    func_08AF484C(game, self + 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// 0x088733F4 (a0 = an object): resets the vtable words (+0 and +0xC), releases the member at +0x5C + 4 through its virtual
// slot 0, clears both members, then 0x08AF484C(+0xC) and the final vtable word 0x08CBF428 (also v0).
GT_FUNCTION(0x088733F4u, func_088733F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self + 0xCu, 0x08CBFA2Cu);
    put(game, self, 0x08CBFA00u);
    const u32 member = word(game, self + 0x5Cu + 4u);
    if (member != 0u) {
        call_virtual(game, member, 0u, {member, word(game, self + 0x5Cu)});
        put(game, self + 0x5Cu + 4u, 0u);
        put(game, self + 0x5Cu, 0u);
    }
    put(game, self + 0xCu, 0x08CD7310u);
    func_08AF484C(game, self + 0xCu);
    put(game, self, 0x08CBF428u);
    return 0x08CBF428u;
}

// 08873634: constructor. Sets the vtables, builds a 0x170-byte object, installs it at self+0x5C,
// runs the once-only init of the shared table at 0x08D75398, then tail-calls 08872548(object, self+0xC).
GT_FUNCTION(0x08873634u, func_08873634, Word, (Game &game, u32 self)) {
    const u32 member = self + 0x0Cu;
    const u32 slot = self + 0x5Cu;
    {
    // The frame lives until the tail call's delay slot restores sp (asm: addiu $sp in the j delay slot),
    // so 08872548 runs with the caller's sp, not this function's.
    Frame frame(game, 0x20u);

    func_0887E1E0(game, self);
    func_08AF464C(game, member);
    put(game, self, 0x08CBFA00u);
    put(game, self + 0x0Cu, 0x08CBFA2Cu);
    const u32 obj = static_cast<u32>(func_08B62344(game, 0x170u));
    put(game, obj, 0u);
    put(game, obj + 4u, 0u);
    func_0890B2F4(game, obj + 8u);

    const u32 v3 = obj + 0x24u;
    const u32 table_flag = 0x08D75398u;
    const u32 vt_b = 0x08D753ACu;
    const u32 name_a1 = 0x08D75298u + 0xCu;

    put_float(game, obj + 0x14u, std::bit_cast<float>(0x40400000u));
    put(game, obj + 0x10u, 0u);
    put(game, v3, 0u);
    put_float(game, v3 + 8u, std::bit_cast<float>(0x3F800000u));
    put(game, v3 + 0xCu, 0u);
    const u32 f_a2 = word(game, v3 + 8u);
    const u32 f_a3 = word(game, v3 + 0xCu);
    put(game, v3 + 0x20u, (word(game, v3 + 0x20u) >> 3) << 3);
    put(game, v3 + 0x10u, f_a2);
    put(game, v3 + 0x14u, f_a3);
    put_float(game, v3 + 4u, std::bit_cast<float>(0x3F800000u));
    put(game, v3 + 0x18u, f_a2);
    put(game, v3 + 0x1Cu, f_a3);
    put(game, obj + 0x100u, (word(game, obj + 0x100u) >> 4) << 4);
    put(game, obj + 0x10Cu, name_a1);
    put(game, obj + 0x104u, name_a1);
    put(game, obj + 0x108u, name_a1);
    put8(game, obj + 0x74u, 0u);
    put(game, obj + 0x18u, 0u);
    put(game, obj + 0x18u + 8u, 0u);
    put(game, obj + 0x18u + 4u, 0u);
    put(game, v3 + 0x20u, word(game, v3 + 0x20u) | 4u);
    put(game, slot, obj);

    if (s8_at(game, table_flag) == 0) {
        if (static_cast<u32>(func_08B6441C(game, table_flag)) != 0) {
            put(game, vt_b, 0x08CBFA60u);
            func_08B64494(game, table_flag);
        }
    }
    put(game, slot + 4u, vt_b);

    call_pointer(game, 0x08AF4468u, {member}, {std::bit_cast<float>(0x3F800000u)});
    call_pointer(game, 0x08AF4470u, {member}, {std::bit_cast<float>(0x43480000u)});
    call_pointer(game, 0x08AF4460u, {member}, {std::bit_cast<float>(0x3FE1E1E2u)});
    }

    return func_08872548(game, word(game, slot), member);
}

GT_FUNCTION(0x088738DCu, func_088738DC, Void, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 12u);
    put(game, inner + 8u, value);
}

GT_FUNCTION(0x088738E8u, func_088738E8, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    return func_088737EC(game, word(game, self + 0x0000000Cu), a1, a2);
}

// Leaf: stores `value` at +4 of the object at +0xC of `self` and returns that object (read before the store).
GT_FUNCTION(0x088738F0u, func_088738F0, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self + 12u);
    put(game, inner + 4u, value);
    return inner;
}

GT_FUNCTION(0x08873E94u, func_08873E94, Word, (Game &game, u32 a0, float f0)) {
    return func_08873ADC(game, word(game, a0 + 0xCu), word(game, a0 + 8u), f0);
}

} // namespace gt::game
