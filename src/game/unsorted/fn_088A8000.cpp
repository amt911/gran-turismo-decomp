// Functions from 088A8000 on, in address order.
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_088A81A0(this, source): moves the physics body of this's slot (+0x8 pool, index +0xC; func_08B03BB4 /
// func_08B03C78) to the source's pose — position, velocity and spin from its virtuals +0x10..+0x1C, the
// orientation from func_08B4BAA8 — through func_08AFEAB8, func_08AFEB98 and func_08AFFCF4.
GT_FUNCTION(0x088A81A0u, func_088A81A0, Void, (Game &game, u32 self, u32 source)) {
    if (source == 0u || word(game, self + 8u) == 0u || s16_at(game, self + 12u) < 0) return;
    Frame frame(game, 0x80u);
    const u32 position = frame.at(44u), matrix = frame.at(68u), velocity = frame.at(56u), spin = frame.at(32u);
    (void)call_address(game, word(game, word(game, source) + 16u), {source, position});
    (void)call_address(game, word(game, word(game, source) + 20u), {source, matrix});
    (void)call_address(game, word(game, word(game, source) + 24u), {source, velocity});
    (void)call_address(game, word(game, word(game, source) + 28u), {source, spin});
    (void)func_08B4BAA8(game, matrix, spin);
    const auto slot = static_cast<u32>(s16_at(game, self + 12u));
    const u32 body = func_08B03BB4(game, word(game, self + 8u), slot);
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(20u + i * 4u), word(game, position + i * 4u));
    put(game, frame.at(4u), matrix);
    (void)func_08AFEAB8(game, body, frame.at(20u), func_08BAE240(game, frame.at(4u)));
    for (u32 i = 0u; i < 3u; ++i) put(game, frame.at(8u + i * 4u), word(game, velocity + i * 4u));
    put(game, body + 60u, word(game, frame.at(12u)));
    put(game, body + 64u, word(game, frame.at(16u)));
    put(game, body + 56u, word(game, frame.at(8u)));
    put(game, frame.at(0u), spin);
    (void)func_08AFEB98(game, body, func_08BAE248(game, frame.at(0u)));
    (void)func_08AFFCF4(game, body);
    func_08B03C78(game, word(game, self + 8u), static_cast<u32>(s16_at(game, self + 12u)));
}

// func_088A82F8(this, source, a, b): with a, the source's pose (virtuals +0x10..+0x1C, orientation by
// func_08B4BAA8) becomes a new body in this's pool (+0x8, func_08B03BD0); its index goes to +0xC and the body
// (func_08B03BB4) is linked back (+0xDC) with flags 0x300.
GT_FUNCTION(0x088A82F8u, func_088A82F8, Void, (Game &game, u32 self, u32 source, u32 a, u32 b)) {
    if (a == 0u) return;
    Frame frame(game, 0x70u);
    const u32 position = frame.at(28u), matrix = frame.at(52u), velocity = frame.at(40u), spin = frame.at(16u);
    (void)call_address(game, word(game, word(game, source) + 16u), {source, position});
    (void)call_address(game, word(game, word(game, source) + 20u), {source, matrix});
    (void)call_address(game, word(game, word(game, source) + 24u), {source, velocity});
    (void)call_address(game, word(game, word(game, source) + 28u), {source, spin});
    (void)func_08B4BAA8(game, matrix, spin);
    put(game, frame.at(4u), b);
    put(game, frame.at(8u), 1u);
    put(game, frame.at(0u), 1u);
    const auto index = static_cast<s16>(func_08B03BD0(game, word(game, self + 8u), a, position, matrix, velocity, spin, 0u, 1u));
    put16(game, self + 12u, static_cast<u16>(index));
    if (index < 0) return;
    const u32 body = func_08B03BB4(game, word(game, self + 8u), static_cast<u32>(static_cast<s32>(index)));
    put(game, body + 220u, self);
    put16(game, body + 226u, static_cast<u16>(u16_at(game, body + 226u) | 0x300u));
}

// func_088A84B0(this, object): func_088CDCFC(this, object); slot 0x40 of `object` fills this + 0x9C, slot 0x44 fills this + 0x54, slot 0x3C answers a pointer p: with p func_088FA224(this + 0xAC, p), without it bit 0 of
// this[0x2B] is cleared; then this[0x2C] = slot 0x34 (float), this[0x2D] = slot 0x38 (float). v0 = the last call's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): slot 0x3C answering 0 (func_088FA224 is skipped and bit 0 of the word at this + 0xAC is cleared: `lw v0,0xAC(s1); ins v0,zero,0,1; sw`).
GT_FUNCTION(0x088A84B0u, func_088A84B0, Void, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x10u);
    func_088CDCFC(game, self, object);
    call_address(game, word(game, word(game, object) + 0x40u), {object, self + 0x9Cu});
    call_address(game, word(game, word(game, object) + 0x44u), {object, self + 0x54u});
    const u32 pointer = call_address(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    if (pointer != 0u) {
        func_088FA224(game, self + 0xACu, pointer);
    } else {
        put(game, self + 0xACu, word(game, self + 0xACu) & ~1u);
    }
    GuestResult result = call_address(game, word(game, word(game, object) + 0x34u), {object});
    put_float(game, self + 0xB0u, result.f0);
    result = call_address(game, word(game, word(game, object) + 0x38u), {object});
    put_float(game, self + 0xB4u, result.f0);
}

GT_FUNCTION(0x088A8568u, func_088A8568, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 8u);
    return u8_at(game, inner + 68u);
}

// func_0889FD68 with other constants:
GT_FUNCTION(0x088A8574u, func_088A8574, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0x48u);
    const float rightValue = float_at(game, right + 0x48u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A859Cu, func_088A859C, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0x4Cu);
    const float rightValue = float_at(game, right + 0x4Cu);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A85C4u, func_088A85C4, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0x50u);
    const float rightValue = float_at(game, right + 0x50u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A85ECu, func_088A85EC, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0xB0u);
    const float rightValue = float_at(game, right + 0xB0u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A8614u, func_088A8614, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x4u);
    const u32 right = word(game, self + 0x8u);
    const float rightWeight = float_at(game, self + 0x10u);
    const float leftValue = float_at(game, left + 0xB4u);
    const float rightValue = float_at(game, right + 0xB4u);
    const float leftWeight = float_at(game, self + 0xCu);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x088A863Cu, func_088A863C, Word, (Game &, u32 self)) {
    return self + 20u;
}

// Copies four words at +0x9C of the object at +8 to a1.
GT_FUNCTION(0x088A8644u, func_088A8644, Word, (Game &game, u32 a0, u32 destination)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 fourth = word(game, object + 0xA8u);
    const u32 first = word(game, object + 0x9Cu);
    const u32 second = word(game, object + 0xA0u);
    const u32 third = word(game, object + 0xA4u);
    put(game, destination + 0xCu, fourth);
    put(game, destination, first);
    put(game, destination + 0x4u, second);
    put(game, destination + 0x8u, third);
    return object;
}

// Copies the 0x48 bytes at +0x54 of the member at +8 to a1.
GT_FUNCTION(0x088A866Cu, func_088A866C, Void, (Game &game, u32 a0, u32 to)) {
    const u32 member = word(game, a0 + 0x8u);
    const u32 end = member + 0x94u;
    u32 from = member + 0x54u;
    do {
        const u32 a = word(game, from + 0x0u);
        const u32 b = word(game, from + 0x4u);
        const u32 c = word(game, from + 0x8u);
        const u32 d = word(game, from + 0xCu);
        put(game, to + 0x0u, a);
        put(game, to + 0x4u, b);
        put(game, to + 0x8u, c);
        put(game, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 high = word(game, from + 0x4u);
    const u32 low = word(game, from + 0x0u);
    put(game, to + 0x4u, high);
    put(game, to + 0x0u, low);
}

// func_088A8B64(this, float out[3]): the three blends of the source at +0xC with the bias at +0x34.
GT_FUNCTION(0x088A8B64u, func_088A8B64, Void, (Game &game, u32 self, u32 out)) {
    if (word(game, self + 0xCu) == 0u) return;
    Frame frame(game, 0x10u);
    constexpr u32 kComponents[] = {0x08956184u, 0x08956098u, 0x0895601Cu};
    for (u32 i = 0; i < 3u; ++i) {
        const float value = call_address(game, kComponents[i], {word(game, self + 0xCu)}, {float_at(game, self + 0x34u)}).f0;
        put(game, out + i * 4u, std::bit_cast<u32>(value));
    }
}

// func_088A8BE4(this, float plane[4]) -> whether the path (+0xC) is set: the plane at its distance +0x34 —
// normal from the bank, heading and pitch sines / cosines (func_08956338 / func_089563A0 / func_08956408
// through func_08B67C24), offset -(normal . position) (func_08955FB0 / func_08955F44 / func_08955ED8).
GT_FUNCTION(0x088A8BE4u, func_088A8BE4, Word, (Game &game, u32 self, u32 plane)) {
    if (word(game, self + 12u) == 0u) return 0u;
    Frame frame(game, 0x50u);
    const auto sample = [&](u32 function) {
        return call_address(game, function, {word(game, self + 12u)}, {float_at(game, self + 52u)}).f0;
    };
    for (const auto [function, at] : {std::pair{0x08956338u, 0u}, std::pair{0x089563A0u, 8u}, std::pair{0x08956408u, 16u}})
        (void)func_08B67C24(game, frame.at(at + 4u), frame.at(at), sample(function));
    const float s0 = float_at(game, frame.at(0u)), c0 = float_at(game, frame.at(4u));
    const float s1 = float_at(game, frame.at(8u)), c1 = float_at(game, frame.at(12u));
    const float s2 = float_at(game, frame.at(16u)), c2 = float_at(game, frame.at(20u));
    const float s1c0 = hot::psp_mul(s1, c0);
    const float nz = hot::psp_mul(s1c0, s2) - hot::psp_mul(c1, c2);
    const float nx = hot::psp_mul(s1c0, c2) + hot::psp_mul(c1, s2);
    const float ny = hot::psp_mul(s1, s0);
    put_float(game, plane + 8u, nz);
    put_float(game, plane + 4u, ny);
    put_float(game, plane, nx);
    const float px = sample(0x08955FB0u);
    const float y = float_at(game, plane + 4u);
    const float py = sample(0x08955F44u);
    const float x_term = hot::psp_mul(nx, px), y_term = hot::psp_mul(y, py);
    const float z = float_at(game, plane + 8u);
    const float z_term = hot::psp_mul(z, sample(0x08955ED8u));
    put_float(game, plane + 12u, -((x_term + y_term) + z_term));
    return 1u;
}

GT_FUNCTION(0x088A8D34u, func_088A8D34, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 56u, value);
}

GT_FUNCTION(0x088A8D3Cu, func_088A8D3C, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 56u);
}

GT_FUNCTION(0x088A8D44u, func_088A8D44, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 57u);
}

// func_088A8D4C(this, float a[3], float b[3]): b = (half of func_089552DC, func_089552E8, func_089552C8) and
// a = (-b[0], 0, -func_089552B4) for the object at +0xC.
GT_FUNCTION(0x088A8D4Cu, func_088A8D4C, Void, (Game &game, u32 self, u32 a, u32 b)) {
    if (word(game, self + 0xCu) == 0u) return;
    Frame frame(game, 0x10u);
    const auto get = [&](u32 getter) { return call_address(game, getter, {word(game, self + 0xCu)}).f0; };
    put(game, b, std::bit_cast<u32>(hot::psp_mul(get(0x089552DCu), 0.5f)));
    put(game, b + 0x4u, std::bit_cast<u32>(get(0x089552E8u)));
    put(game, b + 0x8u, std::bit_cast<u32>(get(0x089552C8u)));
    put(game, a + 0x4u, 0u);
    put(game, a, word(game, b) ^ 0x80000000u);
    put(game, a + 0x8u, std::bit_cast<u32>(get(0x089552B4u)) ^ 0x80000000u);
}

// func_088A8DE0(this) -> the virtual +0x84 of the object at +0x8.
GT_FUNCTION(0x088A8DE0u, func_088A8DE0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, word(game, object) + 0x84u), {object}).v0;
}

// func_088A8E08(o): the virtual +0x64 of the object at o + 8.
GT_FUNCTION(0x088A8E08u, func_088A8E08, Word, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0 + 8u);
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, word(game, inner) + 100u), {inner}).v0;
}

// func_088A8E30(this) -> the float at +0x30 (halved when func_08956530(the object at +0xC) holds), 0.0
// when inactive (+0x18) or without the object.
GT_FUNCTION(0x088A8E30u, func_088A8E30, Float, (Game &game, u32 self)) {
    u32 answer = 0u;
    if (u8_at(game, self + 0x18u) == 0u) return 0.0f;
    const u32 object = word(game, self + 0xCu);
    if (object == 0u) return 0.0f;
    float value = float_at(game, self + 0x30u);
    {
        Frame frame(game, 0x20u);
        answer = func_08956530(game, object);
    }
    if (answer != 0u) value = hot::psp_mul(value, 0.5f);
    return value;
}

GT_FUNCTION(0x088A8E88u, func_088A8E88, Word, (Game &)) {
    return 4u;
}

// func_0889FDF0 with other constants:
GT_FUNCTION(0x088A8E90u, func_088A8E90, Word, (Game &, u32 a0, u32 index)) {
    return (index << 5u) - (index << 2u) + a0 + 0xA4u;
}

// Address of element a1 (12 bytes each) of the array at +0x114.
GT_FUNCTION(0x088A8EA8u, func_088A8EA8, Word, (Game &, u32 a0, u32 index)) {
    return (index << 4u) - (index << 2u) + a0 + 0x114u;
}

GT_FUNCTION(0x088A8F2Cu, func_088A8F2C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 28u);
}

// func_088A8F34(this) -> 1.0 when this->ptrC exists and func_08955990 holds for it, else 0.0.
GT_FUNCTION(0x088A8F34u, func_088A8F34, Float, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0xCu);
    float result = 0.0f;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        result = func_08955990(game, owner) != 0u ? 1.0f : 0.0f;
    }
    return result;
}

// Element a1 of the float array at a0+0x20.
GT_FUNCTION(0x088A8FD0u, func_088A8FD0, Float, (Game &game, u32 a0, u32 a1)) {
    const u32 element = a0 + (a1 << 2u);
    return float_at(game, element + 0x20u);
}

GT_FUNCTION(0x088A8FE0u, func_088A8FE0, Word, (Game &)) {
    return 4u;
}

// func_088A8FE8(this) -> (float)func_08949E8C(the object at +0xC); 0.0 without one.
GT_FUNCTION(0x088A8FE8u, func_088A8FE8, Float, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) return 0.0f;
    Frame frame(game, 0x10u);
    const u32 value = func_08949E8C(game, object);
    return static_cast<float>(static_cast<s32>(value));
}

GT_FUNCTION(0x088A901Cu, func_088A901C, Word, (Game &game, u32 self)) {
    return word(game, self + 424u);
}

GT_FUNCTION(0x088A9024u, func_088A9024, Word, (Game &game, u32 self)) {
    return word(game, self + 428u);
}

// func_08B61534 with other constants:
GT_FUNCTION(0x088A904Cu, func_088A904C, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x1A0u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088A9058u, func_088A9058, Word, (Game &game, u32 self)) {
    return word(game, self + 420u);
}

GT_FUNCTION(0x088A9084u, func_088A9084, Word, (Game &)) {
    return 4u;
}

// Float forwarder for entry a1 through the object at +0xC; 0.0 without one.
GT_FUNCTION(0x088A908Cu, func_088A908C, Float, (Game &game, u32 self, u32 a1)) {
    const u32 entry = a1 + self;
    const u32 object = word(game, self + 0xCu);
    if (object != 0u) {
        const u32 id = static_cast<u32>(s8_at(game, entry + 0x14u));
        const float next_f0 = float_at(game, self + 0x34u);
        return func_08955A3C(game, object, id, next_f0);
    } else {
        return 0.0f;
    }
}

// Copies record a2 % 4 (24 bytes each, from +0x30, three words and a byte) to a1.
GT_FUNCTION(0x088A90B4u, func_088A90B4, Void, (Game &game, u32 self, u32 out, u32 a2)) {
    const u32 index = static_cast<u32>(static_cast<s32>(a2) % 4);
    const u32 record = self + (index << 5) - (index << 3) + 0x30u;
    const u32 body = record + 0xCu;
    const u32 a = word(game, record + 0xCu);
    const u32 c = word(game, body + 0x8u);
    const u32 b = word(game, body + 0x4u);
    put(game, out + 0x0u, a);
    put(game, out + 0x4u, b);
    put(game, out + 0x8u, c);
    const u8 flag = u8_at(game, body + 0xCu);
    put8(game, out + 0xCu, flag);
}

// func_088A9104(this, float out[6], i): copies the 24-byte entry i of the list +0x3C of the record
// func_088AA6D8 gives for the +0x270 of +0x8.
GT_FUNCTION(0x088A9104u, func_088A9104, Void, (Game &game, u32 self, u32 out, u32 i)) {
    Frame frame(game, 0x10u);
    const u32 record = func_088AA6D8(game, word(game, self + 8u) + 624u);
    const u32 entry = word(game, record + 60u) + 24u * i;
    for (u32 at = 0u; at < 24u; at += 4u) put(game, out + at, word(game, entry + at));
}

// func_088A922C(this) -> whether the object at +12 exists and func_08955428(it) holds.
// Branches the routes do not take (checked against the asm by hand): no object at +12 (0), the check holding (1).
GT_FUNCTION(0x088A922Cu, func_088A922C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 12u);
    u32 answer = 0u;
    if (object != 0u) {
        Frame frame(game, 0x10u);
        answer = func_08955428(game, object) != 0u ? 1u : 0u;
    }
    return answer;
}

// func_088A9410(this) -> func_088A6C54 of +0x10, 0 without one.
GT_FUNCTION(0x088A9410u, func_088A9410, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 16u);
    if (object == 0u) return 0u;
    Frame frame(game, 0x10u);
    return func_088A6C54(game, object);
}

GT_FUNCTION(0x088A9444u, func_088A9444, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 16u);
    if (member == 0u) return 0u;
    return CarParameter_color(game, member);
}

GT_FUNCTION(0x088A9488u, func_088A9488, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 16u);
    if (member == 0u) return 0u;
    return func_088A60A8(game, member);
}

GT_FUNCTION(0x088A94A8u, func_088A94A8, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 16u);
    if (member == 0u) return 0u;
    return func_088A60C8(game, member);
}

// func_088A94C8(this) -> 1 when this->ptr10 exists and func_088A5984 of it is 1.
GT_FUNCTION(0x088A94C8u, func_088A94C8, Word, (Game &game, u32 a0)) {
    const u32 p = word(game, a0 + 0x10u);
    u32 result = 0u;
    if (p != 0u) {
        Frame frame(game, 0x10u);
        result = func_088A5984(game, p) == 1u ? 1u : 0u;
    }
    return result;
}

// func_088A9524(this, float out[6]): func_0893AD80(the object at +0xC, &out[1..5]) into out[0].
GT_FUNCTION(0x088A9524u, func_088A9524, Word, (Game &game, u32 a0, u32 out)) {
    const u32 object = word(game, a0 + 0xCu);
    if (object == 0u) return object;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x0893AD80u, {object, out + 4u, out + 8u, out + 12u, out + 16u, out + 20u});
    }
    put(game, out, std::bit_cast<u32>(result.f0));
    return result.v0;
}

// func_088A9570(this, u8 *out) -> the virtual +0xBC of the object at +0x8, also stored as a byte at out.
GT_FUNCTION(0x088A9570u, func_088A9570, Word, (Game &game, u32 a0, u32 out)) {
    const u32 object = word(game, a0 + 0x8u);
    Frame frame(game, 0x10u);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0xBCu), {object}).v0;
    put8(game, out, static_cast<u8>(value));
    return value;
}

// func_088A964C(this): v0 = 0, or vtable[32] of the child this[2] called on it (a1 passed on) when it is set.
GT_FUNCTION(0x088A964Cu, func_088A964C, Word, (Game &game, u32 a0)) {
    const u32 child = word(game, a0 + 8u);
    if (child == 0u) return 0u;
    Frame frame(game, 0x10u);
    return call_pointer(game, word(game, word(game, child) + 32u), {child}).v0;
}

GT_FUNCTION(0x088A9680u, func_088A9680, Word, (Game &)) {
    return 1u;
}

// Float forwarder through the object at +8; 1.0 without one.
GT_FUNCTION(0x088A9688u, func_088A9688, Float, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x8u);
    if (object != 0u) return func_08956E84(game, word(game, object + 0xCu), word(game, self + 0x4u));
    return 1.0f;
}

// func_088A9688 with other constants:
GT_FUNCTION(0x088A96B0u, func_088A96B0, Float, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x8u);
    if (object != 0u) return func_08956E6C(game, word(game, object + 0xCu), word(game, self + 0x4u));
    return 1.0f;
}

// Forwards to the object held by +8 with the word at +4, or answers 0.0.
GT_FUNCTION(0x088A96D8u, func_088A96D8, Float, (Game &game, u32 self)) {
    const u32 holder = word(game, self + 0x8u);
    if (holder != 0u) return func_08956740(game, word(game, holder + 0xCu), word(game, self + 0x4u));
    return 0.0f;
}

// func_088A9730(this): func_08946C58(owner, +0x4, x) with x the float +0x54 of func_08955300(object,
// +0x4), for the object at +0xC of +0x8 and its owner at +0xC; 0.0 without +0x8.
GT_FUNCTION(0x088A9730u, func_088A9730, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 holder = word(game, a0 + 0x8u);
    if (holder == 0u) return 0.0f;
    const u32 second = word(game, a0 + 0x4u);
    const u32 object = word(game, holder + 0xCu);
    const u32 owner = word(game, object + 0xCu);
    {
        Frame frame(game, 0x10u);
        answer = func_08955300(game, object, second);
    }
    const float next_f0 = float_at(game, answer + 0x54u);
    return func_08946C58(game, owner, second, next_f0);
}

GT_FUNCTION(0x088A9798u, func_088A9798, Word, (Game &, u32 self)) {
    return self + 12u;
}

// func_088A97F8(this, float out[2]) -> func_0893A6BC / func_0893A764(the object at +0xC of +0x8, +0x4).
GT_FUNCTION(0x088A97F8u, func_088A97F8, Void, (Game &game, u32 self, u32 out)) {
    u32 answer = 0u;
    answer = word(game, self + 0x8u);
    if (answer == 0u) return;
    const u32 object = word(game, answer + 0xCu);
    Frame frame(game, 0x10u);
    GuestResult r = call_address(game, 0x0893A6BCu, {object, word(game, self + 0x4u)});
    put(game, out, std::bit_cast<u32>(r.f0));
    r = call_address(game, 0x0893A764u, {object, word(game, self + 0x4u)});
    put(game, out + 0x4u, std::bit_cast<u32>(r.f0));
}

// func_088A9858(this) -> -func_08955CC8(source->blend (+0xC), this->index (+4), source->bias (+0x34))
// for the source at +0x8; 0.0 without one.
GT_FUNCTION(0x088A9858u, func_088A9858, Float, (Game &game, u32 self)) {
    const u32 source = word(game, self + 0x8u);
    if (source == 0u) return 0.0f;
    Frame frame(game, 0x10u);
    const float value = func_08955CC8(game, word(game, source + 0xCu), word(game, self + 0x4u), float_at(game, source + 0x34u));
    return std::bit_cast<float>(std::bit_cast<u32>(value) ^ 0x80000000u);
}

// Float forwarder through the object at +8; 0.0 without one.
GT_FUNCTION(0x088A98FCu, func_088A98FC, Float, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x8u);
    if (object != 0u) {
        const u32 index = word(game, self + 0x4u);
        const float next_f0 = float_at(game, object + 0x34u);
        return func_08955D4C(game, word(game, object + 0xCu), index, next_f0);
    }
    return 0.0f;
}

// func_088A98FC with other constants:
GT_FUNCTION(0x088A9920u, func_088A9920, Float, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x8u);
    if (object != 0u) {
        const u32 index = word(game, self + 0x4u);
        const float next_f0 = float_at(game, object + 0x34u);
        return func_08955DD0(game, word(game, object + 0xCu), index, next_f0);
    }
    return 0.0f;
}

// func_088A9944(this, float out[3]): func_08955E54 / func_08956650 / func_089566F0 (owner +0xC, +0x4,
// the owner's float +0x34) for the object at +0x8, 0.0 without it.
GT_FUNCTION(0x088A9944u, func_088A9944, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x10u);
    u32 at = out;
    for (const u32 getter : {0x08955E54u, 0x08956650u, 0x089566F0u}) {
        float value = 0.0f;
        if (const u32 object = word(game, self + 0x8u); object != 0u)
            value = call_address(game, getter, {word(game, object + 0xCu), word(game, self + 0x4u)}, {float_at(game, object + 0x34u)}).f0;
        put(game, at, std::bit_cast<u32>(value));
        at += 4u;
    }
}

GT_FUNCTION(0x088A99E0u, func_088A99E0, Float, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0x8u);
    if (object != 0u) {
        const u32 index = word(game, self + 0x4u);
        const float next_f0 = float_at(game, object + 0x34u);
        return func_08955140(game, word(game, object + 0xCu), index, next_f0);
    }
    return 0.0f;
}

GT_FUNCTION(0x088A9A04u, func_088A9A04, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x088A9A0Cu, func_088A9A0C, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    const u32 current = word(game, self + 0xCu);
    result = current;
    if (current == 0u) {
        const u32 owner = word(game, self + 8u);
        if (owner != 0u) put(game, self + 0xCu, (result = func_0893C780(game, word(game, owner + 0xCu), word(game, self + 4u))));
    }
    return result;
}

// func_088A9A50(this) -> 1 with an object whose byte +0x2C is clear, else 0 (no object: 0).
// Branches the routes do not take (checked against the asm by hand): no object (0), byte +0x2C set (0).
GT_FUNCTION(0x088A9A50u, func_088A9A50, Word, (Game &game, u32 a0)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_088A9A0C(game, a0);
    }
    const bool answer = object != 0u && u8_at(game, object + 44u) == 0u;
    return answer ? 1u : 0u;
}

// func_088A9A88(this) -> the byte at +0x2D of func_088A9A0C(this)'s object, or 0.
GT_FUNCTION(0x088A9A88u, func_088A9A88, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 object = func_088A9A0C(game, a0);
    return object != 0u ? u8_at(game, object + 0x2Du) : 0u;
}

// Field 0x424u of the object at +0x8.
GT_FUNCTION(0x088A9B30u, func_088A9B30, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return word(game, object + 0x424u);
}

// Word a1 of the array at +0x41C of the object at +8.
GT_FUNCTION(0x088A9B3Cu, func_088A9B3C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, a0 + 0x8u);
    const u32 items = word(game, owner + 0x41Cu);
    return word(game, (a1 << 2u) + items);
}

GT_FUNCTION(0x088A9B54u, func_088A9B54, Float, (Game &game, u32 a0)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0 + 0xCu);
    if (answer != 0u) { answer_2 = word(game, answer + 12u);  return float_at(game, answer_2 + 0x1360u); }
    return 0.0f;
}

// func_088A9B70(this, out): the virtual +0x50(this, out), then a snapshot of the car (+0xC) into out: +0x1B4,
// +0x1B8, the halves +0x1BC/+0x1BE, the values func_0893B2F8, func_0893B058, func_0893AF20 and
// func_0893AE60 give, and three of its record's (+0x8) fields scaled.
GT_FUNCTION(0x088A9B70u, func_088A9B70, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x30u);
    call_pointer(game, word(game, word(game, self) + 80u), {self, out});
    const u32 car = word(game, self + 12u);
    if (car == 0u) return;
    const u32 owner = word(game, car + 12u);
    const u32 record = word(game, car + 8u);
    put(game, out + 4u, word(game, self + 436u));
    put(game, out + 8u, word(game, self + 440u));
    put16(game, out + 12u, u16_at(game, self + 444u));
    put16(game, out + 14u, u16_at(game, self + 446u));
    put(game, out + 16u, word(game, owner + 5116u));
    put_float(game, out + 20u, func_0893B2F8(game, car, out + 24u));
    put_float(game, out + 28u, hot::psp_mul(static_cast<float>(static_cast<s32>(u8_at(game, record + 1846u))), 0.0078125f));
    put_float(game, out + 32u, hot::psp_mul(static_cast<float>(static_cast<s32>(u16_at(game, record + 1420u))),
                                       std::bit_cast<float>(0x392AAAABu)));
    put(game, out + 36u, word(game, record + 1440u));
    put_float(game, out + 40u, func_0893B058(game, car, out + 44u));
    put_float(game, out + 48u, func_0893AF20(game, car, frame.at(0u)));
    put_float(game, out + 52u, static_cast<float>(static_cast<s32>(u16_at(game, frame.at(0u)))));
    put_float(game, out + 56u, func_0893AE60(game, car, 0u, 0u, 0u, 0u));
}

// func_088A9D3C(this, out): this[2] is an object o (null: nothing happens, v0 = 0). With u = o[0xD] (a0) and the float o[0xD]... of the asm: a = func_08955E54(o[3], this[1]; f12 = o[0xD]), b = func_08956650(o[3], this[1];
// f12 = o[0xD]), c = func_089566F0(o[3], this[1]; f12 = o[0xD]) (the object is reloaded from this[2] before each call), the vector {a, b, c} is in the frame and func_08B4ACE0(&v, this[2] + 0x150, &v)
// transforms it in place; out[0..2] = the result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null this[2] (the `beqz` lands on the epilogue, v0 = 0).
GT_FUNCTION(0x088A9D3Cu, func_088A9D3C, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x30u);
    u32 object = word(game, self + 8u);
    if (object == 0u) return;
    const float a = func_08955E54(game, word(game, object + 0xCu), word(game, self + 4u), float_at(game, object + 0x34u));
    object = word(game, self + 8u);
    const float b = func_08956650(game, word(game, object + 0xCu), word(game, self + 4u), float_at(game, object + 0x34u));
    object = word(game, self + 8u);
    const float c = func_089566F0(game, word(game, object + 0xCu), word(game, self + 4u));
    put_float(game, frame.at(8u), c);
    put_float(game, frame.at(0u), a);
    put_float(game, frame.at(4u), b);
    func_08B4ACE0(game, frame.at(0u), word(game, self + 8u) + 0x150u, frame.at(0u));
    const float f2 = float_at(game, frame.at(4u)), f1 = float_at(game, frame.at(8u)), f0 = float_at(game, frame.at(0u));
    put_float(game, out + 4u, f2);
    put_float(game, out, f0);
    put_float(game, out + 8u, f1);
}

// 0x088A9DF8 (a0 = a lookup object, a1 = an index shifted by 5, a2 and a3 = two words for the first temporary): the
// table at +0x32C of the word at +8 of a0; 0x08BAD978(sp, entry) and 0x08BAD950(sp + 4, entry + 0x10) build on the
// stack, and v0 = the byte at +0x1C of the entry.
GT_FUNCTION(0x088A9DF8u, func_088A9DF8, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 index = a1 << 5;
    const u32 sp = frame.at(0u);
    put(game, sp, a2);
    put(game, sp + 4u, a3);
    const u32 entry = word(game, word(game, self + 8u) + 0x32Cu) + index;
    func_08BAD978(game, sp, entry);
    func_08BAD950(game, sp + 4u, entry + 0x10u);
    return u8_at(game, entry + 0x1Cu);
}

// func_088A9E48(this) -> {mean of func_08955BC0, mean of func_08955C44} over the four entries of the +0xC
// object (at time 0), packed as two floats; {1, 1} without it.
GT_FUNCTION(0x088A9E48u, func_088A9E48, DoubleWord, (Game &game, u32 self)) {
    float first = 1.0f, second = 1.0f;
    if (word(game, self + 0xCu) != 0u) {
        Frame frame(game, 0x40u);
        float sum_a = 0.0f, sum_b = 0.0f;
        for (u32 i = 0; i < 4u; ++i) {
            const float a = func_08955C44(game, word(game, self + 0xCu), i, 0.0f);
            sum_a = sum_a + a;
            const float b = func_08955BC0(game, word(game, self + 0xCu), i, 0.0f);
            sum_b = sum_b + b;
        }
        second = hot::psp_mul(sum_a, 0.25f);
        first = hot::psp_mul(sum_b, 0.25f);
    }
    return pair(std::bit_cast<u32>(first), std::bit_cast<u32>(second));
}

// func_088A9F10(this) -> max(0, 1 - max(0, func_08956104(+0xC, 0.0))) when active (+0x18), else 0.0.
GT_FUNCTION(0x088A9F10u, func_088A9F10, Float, (Game &game, u32 self)) {
    const u32 object = word(game, self + 0xCu);
    if (object == 0u || u8_at(game, self + 0x18u) == 0u) return 0.0f;
    Frame frame(game, 0x20u);
    const float r = func_08956104(game, object, 0.0f);
    const float clamped = 0.0f < r ? r : 0.0f;
    const float rest = 1.0f - clamped;
    return 0.0f < rest ? rest : 0.0f;
}

// func_088A9F98(this, float out[3]): a direction from two angles of the +0xC object's state (+0x8: angles
// +0x6FC / +0x700 through func_08B67C24's sine and cosine, weighted by +0x6F0 / +0x6F8, offset -+0x6F4).
GT_FUNCTION(0x088A9F98u, func_088A9F98, Void, (Game &game, u32 self, u32 out)) {
    const u32 object = word(game, self + 0xCu);
    if (object == 0u) return;
    const u32 state = word(game, object + 0x8u);
    const float first = float_at(game, state + 1788u), second = float_at(game, state + 1792u);
    const float c = float_at(game, state + 1784u), d = float_at(game, state + 1776u), e = float_at(game, state + 1780u);
    Frame frame(game, 0x30u);
    (void)func_08B67C24(game, frame.at(4u), frame.at(0u), first);
    (void)func_08B67C24(game, frame.at(12u), frame.at(8u), second);
    const float p0 = float_at(game, frame.at(0u)), p4 = float_at(game, frame.at(4u));
    const float p8 = float_at(game, frame.at(8u)), p12 = float_at(game, frame.at(12u));
    const float t3 = hot::psp_mul(p0, p8);
    const float t0 = hot::psp_mul(p0, p12);
    put(game, out + 0x8u, std::bit_cast<u32>(-e - hot::psp_mul(c, p4)));
    put(game, out + 0x4u, std::bit_cast<u32>(hot::psp_mul(d, p12) + hot::psp_mul(c, t3)));
    put(game, out + 0x0u, std::bit_cast<u32>(hot::psp_mul(d, p8) - hot::psp_mul(c, t0)));
}

// Number of 32-byte elements of the vector at +0x32C of the object at +8.
GT_FUNCTION(0x088AA05Cu, func_088AA05C, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x8u);
    const u32 begin = word(game, owner + 0x32Cu);
    const u32 end = word(game, owner + 0x330u);
    return static_cast<u32>(static_cast<s32>(end - begin) >> 5);
}

// func_088AA074(self = a0, out = a1): when self[8] (an object) is zero, v0 = 0 and nothing else happens. Otherwise three float getters of the same shape (func_08955CC8 / func_08955DD0 / func_08955D4C, a0 = obj[0xC], a1 = self[4], f12 = obj[0x34]) give
// s = f21, c = f20 and f14; func_08B4C804(&q, -s, c, f14) builds a quaternion on the stack, func_08B4B864(&q, self[8] + 0x190) combines it, func_08B4A744(&q) returns its squared length, and func_08B4A6A0(&q, 1.0f / sqrt(len)) scales it; the four floats
// go to out[4], out[0], out[0xC], out[8] (in that order). v0 is the last call's.
// Float argument registers of the callees were checked by hand: the three getters read f12, func_08B4C804 f12 / f13 / f14, func_08B4A6A0 f12.
// Branches the routes do not take (checked against the asm by hand): self[8] == 0 (the early return with v0 = 0).
GT_FUNCTION(0x088AA074u, func_088AA074, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x30u);
    u32 obj = word(game, self + 8u);
    if (obj == 0u) return;
    const u32 q = frame.at(0u);
    const float f21 = func_08955CC8(game, word(game, obj + 0xCu), word(game, self + 4u), float_at(game, obj + 0x34u));
    obj = word(game, self + 8u);
    const float f20 = func_08955DD0(game, word(game, obj + 0xCu), word(game, self + 4u), float_at(game, obj + 0x34u));
    obj = word(game, self + 8u);
    const float f14 = func_08955D4C(game, word(game, obj + 0xCu), word(game, self + 4u), float_at(game, obj + 0x34u));
    func_08B4C804(game, q, -f21, f20, f14);
    func_08B4B864(game, q, word(game, self + 8u) + 0x190u);
    const float length = func_08B4A744(game, q);
    const float scale = 1.0f / std::sqrt(length);
    func_08B4A6A0(game, q, scale);
    const u32 w1 = word(game, q + 4u);
    const u32 w2 = word(game, q + 8u);
    const u32 w3 = word(game, q + 0xCu);
    const u32 w0 = word(game, q);
    put(game, out + 4u, w1);
    put(game, out, w0);
    put(game, out + 0xCu, w3);
    put(game, out + 8u, w2);
}

// func_088AA15C(this) -> the word at +0x38 of func_088AA6D8(&this->ptr8->member270), or 0.
GT_FUNCTION(0x088AA15Cu, func_088AA15C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 member = func_088AA6D8(game, word(game, a0 + 0x8u) + 0x270u);
    return member != 0u ? word(game, member + 0x38u) : 0u;
}

// func_088AA18C(this, float out[4]): the rotation func_08B4CBDC builds from three angles of the +0xC
// object at time +0x34 (func_08956200, func_089562D0 and the negated func_08956268); nothing without it.
GT_FUNCTION(0x088AA18Cu, func_088AA18C, Void, (Game &game, u32 self, u32 out)) {
    const u32 object = word(game, self + 0xCu);
    if (object == 0u) return;
    Frame frame(game, 0x30u);
    const float a = func_08956200(game, object, float_at(game, self + 0x34u));
    const float b = func_089562D0(game, word(game, self + 0xCu), float_at(game, self + 0x34u));
    const float c = func_08956268(game, word(game, self + 0xCu), float_at(game, self + 0x34u));
    func_08B4CBDC(game, frame.at(0u), a, b, -c);
    for (u32 i = 0; i < 16u; i += 4u) put(game, out + i, word(game, frame.at(i)));
}

// func_088AA230(self, f12 = dt): when self[0xC] is null only self[0x38] = 0 happens. Otherwise the virtual slot 0x10 of self fills the vector sp[4..0xC], slot 0x14 (self, self + 0x190) runs, func_08B4B114(self + 0x190, self + 0x150; f12..f14 = the vector) and func_0893C320(self[0xC], self + 0x1A0, + 0x1A4, + 0x1A8, + 0x1AC). With the byte self[0x1B0] == 0 or the byte self[0x38] != 0 func_0894CA04(self[0xC][0xC] + 0x170, sp + 0x10, 0) fills a record that is copied to self[0x1B4] / [0x1B8] (floats), self[0x1BC] / [0x1BE] (halfwords) and self[0x1B0] = 1.
// level = func_0895711C(self[0xC], sp) with sp[0] = 0 (f0): v1 = (0.1f < level), the byte self[0x9C] = v1 and s4 = v1 && the old self[0x9C] was 0 && !(level < func_08B1EFF8(func_08B1ED60(self + 0xA0))). For the four particles k at self + 0x30 + 0x18 * k: an active one (byte +0x20) integrates c = p[0xC] + p[0x1C] * dt, byte +0x18 = (not (0.0f < old p[0xC]) and 0.0f < c), p[0xC] = c, and when 1.0f < c is deactivated (byte +0x20 = 0, word +0xC = 0); an inactive one with s4 set is activated (byte +0x20 = 1) from four draws r = func_08B1EFF8(func_08B1ED60(self + 0xA0)):
// p[0x1C] = 1.0f / (r1 * 0.1f + 0.1f), p[0xC] = -p[0x1C] * (r2 * 0x3CA3D70A + 0x3C23D70A), p[0x14] = r3 * 360.0f, p[0x10] = r4 * 0x3ECCCCCD + 0x3F4CCCCD. Finally self[0x38] = 0.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, self + 0xCu) == 0u) {`; `if (byte_u(rt, self + 0x1B0u) == 0u || byte_u(rt, self + 0x38u) != 0u) {`; `if (std::bit_cast<float>(0x3DCCCCCDu) < level) {`; `if (spawn) {`; `if (byte_u(rt, p + 0x20u) != 0u) {`; `if (0.0f < old || c <= 0.0f) active = 0u;`; `if (1.0f < c) {`; `} else if (spawn) {`
GT_FUNCTION(0x088AA230u, func_088AA230, Void, (Game &game, u32 self, float dt)) {
    Frame frame(game, 0x140u);
    if (word(game, self + 0xCu) == 0u) {
        put8(game, self + 0x38u, 0u);
        return;
    }
    const u32 block = self + 0x190u;
    call_pointer(game, word(game, word(game, self) + 0x10u), {self, frame.at(4u)});
    call_pointer(game, word(game, word(game, self) + 0x14u), {self, block});
    func_08B4B114(game, block, self + 0x150u, float_at(game, frame.at(4u)), float_at(game, frame.at(8u)), float_at(game, frame.at(0xCu)));
    func_0893C320(game, word(game, self + 0xCu), self + 0x1A0u, self + 0x1A4u, self + 0x1A8u, self + 0x1ACu);
    if (u8_at(game, self + 0x1B0u) == 0u || u8_at(game, self + 0x38u) != 0u) {
        const u32 owner = word(game, self + 0xCu);
        func_0894CA04(game, word(game, owner + 0xCu) + 0x170u, frame.at(0x10u), 0u);
        const u32 half_a = u16_at(game, frame.at(0x18u)), half_b = u16_at(game, frame.at(0x1Au));
        put16(game, self + 0x1BCu, half_a);
        put(game, self + 0x1B4u, word(game, frame.at(0x10u)));
        put(game, self + 0x1B8u, word(game, frame.at(0x14u)));
        put16(game, self + 0x1BEu, half_b);
        put8(game, self + 0x1B0u, 1u);
    }
    put(game, frame.at(0u), 0u);  // the delay slot of the jal
    const float level = func_0895711C(game, word(game, self + 0xCu), frame.at(0u));
    const u32 generator = self + 0xA0u;
    const auto draw = [&]() {
        const u32 state = func_08B1ED60(game, generator);
        return func_08B1EFF8(game, state);
    };
    u32 entered;
    bool spawn;
    if (std::bit_cast<float>(0x3DCCCCCDu) < level) {
        entered = 1u;
        spawn = u8_at(game, self + 0x9Cu) == 0u;
    } else {
        entered = 0u;
        spawn = false;
    }
    put8(game, self + 0x9Cu, entered);
    if (spawn) {
        const u32 state = func_08B1ED60(game, generator);
        const float other = func_08B1EFF8(game, state);
        spawn = !(level < other);
    }
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);
    for (u32 k = 0u; k != 4u; ++k) {
        const u32 p = self + 0x30u + 0x18u * k;
        if (u8_at(game, p + 0x20u) != 0u) {
            const float old = float_at(game, p + 0xCu);
            const float c = old + hot::psp_mul(float_at(game, p + 0x1Cu), dt);
            u32 active = 1u;
            if (0.0f < old || c <= 0.0f) active = 0u;
            put8(game, p + 0x18u, active);
            put_float(game, p + 0xCu, c);
            if (1.0f < c) {
                put8(game, p + 0x20u, 0u);
                put(game, p + 0xCu, 0u);
            }
        } else if (spawn) {
            put8(game, p + 0x20u, 1u);
            const float r1 = draw();
            put_float(game, p + 0x1Cu, 1.0f / (hot::psp_mul(r1, tenth) + tenth));
            const float r2 = draw();
            const float speed = -float_at(game, p + 0x1Cu);
            put_float(game, p + 0xCu, hot::psp_mul(hot::psp_mul(r2, std::bit_cast<float>(0x3CA3D70Au)) + std::bit_cast<float>(0x3C23D70Au), speed));
            const float r3 = draw();
            put_float(game, p + 0x14u, hot::psp_mul(r3, std::bit_cast<float>(0x43B40000u)));
            const float r4 = draw();
            put_float(game, p + 0x10u, hot::psp_mul(r4, std::bit_cast<float>(0x3ECCCCCDu)) + std::bit_cast<float>(0x3F4CCCCDu));
        }
    }
    put8(game, self + 0x38u, 0u);
}

GT_FUNCTION(0x088AA6C8u, func_088AA6C8, Word, (Game &game, u32 a0)) {
    const u32 inner = word(game, a0);
    return word(game, inner + 0x4Cu) != 0u ? 1u : 0u;
}

// func_088AA6D8(holder) -> the word at +0x10 of the object's +0x4C member, or 0.
GT_FUNCTION(0x088AA6D8u, func_088AA6D8, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, word(game, a0) + 0x4Cu);
    return member != 0u ? word(game, member + 0x10u) : 0u;
}

// Two calls to the lookup at the global 0x089624EC (first with this->+0x10 of the object at *this), then the
// answer's field 0x68 compared with the second call's result: v0 = !(equal), or 0 when the answer is null.
GT_FUNCTION(0x088AA6F4u, func_088AA6F4, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 holder = word(game, a0);
    const u32 found = func_089624EC(game, holder + 0x10u);
    const u32 answer = word(game, found);
    u32 v0 = 1u;
    if (answer != 0u) {
        const u32 second = func_08B2D1A8(game, answer + 0x8u);
        v0 = ((second ^ word(game, answer + 0x68u)) == 0u) ? 1u : 0u;
    }
    return v0 ^ 1u;
}

// func_088AA744(this) -> *this + 0x5C when its byte at +0x2DC is set, else 0.
GT_FUNCTION(0x088AA744u, func_088AA744, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    const u32 object = word(game, a0);
    kept_v1 = u8_at(game, object + 0x2DCu);
    return kept_v1 != 0u ? object + 0x5Cu : 0u;
}

// func_088AA758(this) -> the word at +0x8 of the object at +0x54 of *this, 0 without one.
GT_FUNCTION(0x088AA758u, func_088AA758, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    const u32 object = word(game, word(game, a0) + 0x54u);
    kept_v1 = object != 0u ? word(game, object + 0x8u) : 0u;
    return kept_v1;
}

GT_FUNCTION(0x088AAAE0u, func_088AAAE0, Void, (Game &game, u32 self, u32 a1, float f0, float f1, float f2, float f3)) {
    func_088AA774(game, word(game, self), a1, f0, f1, f2, f3);
}

// 0x088AAE08 (a0 = self, a1 = second, a2 = third): fills a 0x20-byte local (0x088A6088, 0x088A0DD4), runs 0x08BAC9EC on the
// object's +0x4C, and when it produced an object decrements the counters at +4 and +8 (stopping at one the first time) and
// runs its virtuals +8 and +0xC. v0 = 0 without an object, 1 when a counter was not the last, else the last virtual's.
GT_FUNCTION(0x088AAE08u, func_088AAE08, Void, (Game &game, u32 self, u32 second, u32 third)) {
    Frame frame(game, 0x40u);
    const u32 local = frame.at(8u);
    const u32 value = func_088A6088(game, third);
    func_088A0DD4(game, 0xAu, 0u, value, local, 0x20u);
    const u32 owner = word(game, self);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    func_08BAC9EC(game, owner + 0x4Cu, owner, local, 0x08CA097Cu, second, 0x08BAC228u, 0x10u, frame.at(0u));
    const u32 object = word(game, frame.at(4u));
    if (object == 0u) return;  // v0 = the call's result, as the original leaves it
    const u32 old = word(game, object + 4u);
    put(game, object + 4u, old - 1u);
    if (old != 1u) {
        return;
    }
    call_pointer(game, word(game, word(game, object) + 8u), {object});
    const u32 old_second = word(game, object + 8u);
    put(game, object + 8u, old_second - 1u);
    if (old_second != 1u) {
        return;
    }
    call_pointer(game, word(game, word(game, object) + 0x0Cu), {object});
}

GT_FUNCTION(0x088AB024u, func_088AB024, Void, (Game &game, u32 self)) {
    func_088AAF00(game, word(game, self));
}

// The parent takes this/a1/a2/a3; the words at +0 and +4..+0x1C are cleared, the block at +0x20 is built, +0x48 set to
// -1, the byte at +0x2DC cleared and the words +0x4C..+0x58 cleared; v0 is -1.
GT_FUNCTION(0x088AB18Cu, func_088AB18C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0u);
    for (u32 offset = 0x4u; offset <= 0x1Cu; offset += 4u) put(game, self + offset, 0u);
    func_08B28DCC(game, self + 0x20u);
    put(game, self + 0x48u, 0xFFFFFFFFu);
    put8(game, self + 0x2DCu, 0u);
    for (u32 offset = 0x4Cu; offset <= 0x58u; offset += 4u) put(game, self + offset, 0u);
    return 0xFFFFFFFFu;
}

// Same shape as guarded_singleton, written out: the asm's `lui $v0/$v1, 0xA` (relocated, high half of
// 0x08D75Fxx) is the value both registers keep, so v0 on the guard-set path is 0x08D70000, not the raw 0x08D70000.
GT_FUNCTION(0x088AB2F0u, func_088AB2F0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = static_cast<u32>(func_08B62344(game, 0x02E0u));
    func_088AB1F0(game, obj);
    put(game, self, obj);
    result = 0x08D70000u;
    const u32 guard = 0x08D75F38u;
    const u32 slot = 0x08D75F40u;
    if (s8_at(game, guard) == 0) {
        answer = static_cast<u32>(func_08B6441C(game, guard)); result = answer;
        if (answer != 0u) {
            put(game, slot, 0x08CC2EA8u);
            result = static_cast<u32>(func_08B64494(game, guard));
        }
    }
    put(game, self + 4u, slot);
    return result;
}

// func_08910C0C with other constants:
GT_FUNCTION(0x088AB38Cu, func_088AB38C, Void, (Game &game, float f0)) {
    put(game, 0x08CDD110u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x088AB398u, func_088AB398, Void, (Game &game, float f0)) {
    put(game, 0x08CE301Cu, std::bit_cast<u32>(f0));
}

// func_08910C18 with other constants:
GT_FUNCTION(0x088AB3A4u, func_088AB3A4, Float, (Game &game)) {
    return float_at(game, 0x08CDD110u);
}

GT_FUNCTION(0x088AB3B0u, func_088AB3B0, Float, (Game &game)) {
    return float_at(game, 0x08CE301Cu);
}

// Copies one global float to its neighbour.
GT_FUNCTION(0x088AB3BCu, func_088AB3BC, Word, (Game &game)) {
    const float value = float_at(game, 0x08CDD110u);
    put_float(game, 0x08CDD10Cu, value);
    return 0x08CE0000u;
}

// func_088AB3BC with other constants:
GT_FUNCTION(0x088AB3D0u, func_088AB3D0, Word, (Game &game)) {
    const float value = float_at(game, 0x08CE301Cu);
    put_float(game, 0x08CDD10Cu, value);
    return 0x08CE0000u;
}

GT_FUNCTION(0x088AB3E4u, func_088AB3E4, Void, (Game &game, float f0)) {
    put(game, 0x08CDD108u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x088AB3F0u, func_088AB3F0, Float, (Game &game)) {
    return float_at(game, 0x08CDD108u);
}

GT_FUNCTION(0x088AB3FCu, func_088AB3FC, Void, (Game &game, float f0)) {
    put(game, 0x08CDD104u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x088AB408u, func_088AB408, Float, (Game &game)) {
    return float_at(game, 0x08CDD104u);
}

GT_FUNCTION(0x088AB414u, func_088AB414, Void, (Game &game, float f0)) {
    put(game, 0x08CDD100u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x088AB420u, func_088AB420, Float, (Game &game)) {
    return float_at(game, 0x08CDD100u);
}

GT_FUNCTION(0x088AB42Cu, func_088AB42C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2ED8u);
    return 0x08CC2ED8u;
}

GT_FUNCTION(0x088AB43Cu, func_088AB43C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC2ED8u);
    return 0x08CC2ED8u;
}

GT_FUNCTION(0x088AB44Cu, func_088AB44C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2ED8u);
    func_08B64654(game, self);
}

// func_088AB45C(this): resets the contact state — +0x3C8 = 2, ids +0x3CC / +0x3D0 = -1, counters cleared and
// the flag bytes +0x438..+0x43F cleared.
GT_FUNCTION(0x088AB45Cu, func_088AB45C, Void, (Game &game, u32 self)) {
    put(game, self + 968u, std::bit_cast<u32>(2.0f));
    put(game, self + 976u, 0xFFFFFFFFu);
    put8(game, self + 1080u, 0u);
    put(game, self + 972u, 0xFFFFFFFFu);
    for (const u32 at : {980u, 1004u, 984u, 988u, 1000u}) put(game, self + at, 0u);
    for (const u32 at : {1081u, 1082u, 1084u, 1085u, 1087u}) put8(game, self + at, 0u);
}

// Bit lookup for a pair of records: a0 is self and a1 the owner (or 0). For a1 == 0, self's byte +0x43A selects the
// table at 0x08C89D08 with bit word +0x3E8, else +0x43B selects 0x08C89CF8 with +0x3DC. For a1 != 0, self's +0x439 with
// owner == self's +0x3D4 selects 0x08C89CF8 with self's +0x3CC; else the owner's +0x439 with self == owner's +0x3D4
// selects 0x08C89D08 with the owner's +0x3D0. A miss returns 0; otherwise the word at table + a2 * 4 is tested at the bit
// named by the selected word, and v0 is 1 when that bit is set.
GT_FUNCTION(0x088AB4A4u, func_088AB4A4, Word, (Game &game, u32 self, u32 owner, u32 index)) {
    bool hit = true;
    u32 table = 0u;
    u32 bit = 0u;
    if (owner == 0u) {
        if (u8_at(game, self + 0x43Au) != 0u) {
            bit = word(game, self + 0x3E8u);
            table = 0x08C89D08u;
        } else if (u8_at(game, self + 0x43Bu) != 0u) {
            bit = word(game, self + 0x3DCu);
            table = 0x08C89CF8u;
        } else {
            hit = false;
        }
    } else if (u8_at(game, self + 0x439u) != 0u && owner == word(game, self + 0x3D4u)) {
        bit = word(game, self + 0x3CCu);
        table = 0x08C89CF8u;
    } else if (u8_at(game, owner + 0x439u) != 0u && word(game, owner + 0x3D4u) == self) {
        bit = word(game, owner + 0x3D0u);
        table = 0x08C89D08u;
    } else {
        hit = false;
    }
    if (!hit) {
        return 0u;
    }
    const u32 flags = word(game, table + (index << 2u));
    return (flags & (1u << (bit & 31u))) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088AB560u, func_088AB560, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088AB4A4(game, a0, a1, 0u);
}

GT_FUNCTION(0x088AB57Cu, func_088AB57C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088AB4A4(game, a0, a1, 1u);
}

GT_FUNCTION(0x088AB598u, func_088AB598, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088AB4A4(game, a0, a1, 2u);
}

// func_088AB5B4(a, b) -> func_088AB4A4(a, b, 3).
GT_FUNCTION(0x088AB5B4u, func_088AB5B4, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return func_088AB4A4(game, a0, a1, 3u);
}

// func_088AB6C4(this, a, b, c): the wheels' bounding box (their +0x18 / +0x1C and +0x7C / +0x80), y negated,
// handed with (b, c, +0x10, a) to func_088AB5D0(&box, 0x088AC1D4, this).
GT_FUNCTION(0x088AB6C4u, func_088AB6C4, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    float max_x = float_at(game, self + 124u), min_x = max_x;
    float max_y = float_at(game, self + 128u), min_y = max_y;
    u32 entry = self + 100u;
    for (int i = 0; i < 8; ++i, entry += 68u) {
        const float x = float_at(game, entry + 24u);
        if (x < min_x) min_x = x;
        if (max_x < x) max_x = x;
        const float y = float_at(game, entry + 28u);
        if (y < min_y) min_y = y;
        if (max_y < y) max_y = y;
    }
    Frame frame(game, 0x30u);
    const u32 box = frame.at(0u);
    const u32 values[8] = {std::bit_cast<u32>(min_x), std::bit_cast<u32>(-max_y),
                                     std::bit_cast<u32>(max_x), std::bit_cast<u32>(-min_y),
                                     a2, a3, word(game, self + 16u), a1};
    for (u32 i = 0; i < 8u; ++i) put(game, box + 4u * i, values[i]);
    func_088AB5D0(game, box, 0x088AC1D4u, self);
}

// func_088AB798(this, pose, fresh): rotates the eight wheel offsets (68-byte entries from +0x60, x +0x4,
// y +0x8) by the pose angle (+0x10, func_08B67C24) and places them at the pose (+0x4, +0x8) — into
// +0x14 / +0x18 when fresh, else +0x1C / +0x20.
GT_FUNCTION(0x088AB798u, func_088AB798, Void, (Game &game, u32 self, u32 pose, u32 a2)) {
    const bool fresh = (a2 & 0xFFu) != 0u;
    Frame frame(game, 0x20u);
    (void)func_08B67C24(game, frame.at(0u), frame.at(4u), float_at(game, pose + 16u));
    const float py = float_at(game, pose + 8u), px = float_at(game, pose + 4u);
    const float s = float_at(game, frame.at(4u)), c = float_at(game, frame.at(0u));
    u32 entry = self + 96u;
    for (int i = 0; i < 8; ++i, entry += 68u) {
        const float x = float_at(game, entry + 4u), y = float_at(game, entry + 8u);
        const float ny = py + (hot::psp_mul(x, c) + hot::psp_mul(y, s));
        const float nx = px + (hot::psp_mul(x, s) - hot::psp_mul(y, c));
        put(game, entry + (fresh ? 24u : 32u), std::bit_cast<u32>(ny));
        put(game, entry + (fresh ? 20u : 28u), std::bit_cast<u32>(nx));
    }
}

// func_088AB868(float out[2], a, const float v[2]): out = (v[1], -v[0]), then func_08B4AD90(out, a, out)
// (tail call).
GT_FUNCTION(0x088AB868u, func_088AB868, Void, (Game &game, u32 out, u32 a1, u32 v)) {
    const u32 x = word(game, v), y = word(game, v + 4u);
    put(game, out, y);
    put(game, out + 4u, x ^ 0x80000000u);
    func_08B4AD90(game, out, a1, out);
}

// func_088AB884(self, a1, a2, a3): eight entries of 0x44 bytes at self + 0x64 (two points {x, y} at +0x10 and +0x18) and eight of 0x28 bytes at self + 0x284 are reset (entry byte +0x24 = 0, float +0x28 = 2.0f; second list byte +0x1D = 0, float +0x20 = 2.0f) while the bounding box of the sixteen points is taken, starting from the point {self[0x74], self[0x78]}. The block sp = {min x, -max y, max x, -min y, a2, a3, self[0x10], a1} is given to
// func_088AB5D0(sp, 0x088ABD7C (the callback), self), which may set the entries' bytes and floats. Then the best (smallest) float is searched: for i = 0..7 an entry whose byte +0x24 is set and whose word +0x20 is zero offers its float +0x28, a second-list entry whose byte +0x1D is set offers its float +0x20 (as index i + 8); the first offer is taken when it is below 2.0f, later ones when they are strictly below the best.
// No offer: v0 = 0. Otherwise self[0x3C8] = self[4] + best * (self[0x18] - self[4]) and v0 = 1 with: an index j below 8 sets self[0x3E8] = j, self[0x43A] = 1, self[0x3EC] = self[0x98 + 0x44 * j], self[0x3E0] / self[0x3E4] = the floats at self + 0x90 + 0x44 * j and + 4, and the byte self[0x43C] = 1 (j < 4) or self[0x43D] = 1; an index j - 8 = k below 3 or in 4..6 sets self[0x43B] = 1, self[0x3DC] = k, self[0x43C] = 1 (k < 3) and self[0x43D] = 1 (k - 4 unsigned below 3).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (byte_u(rt, entry + 0x24u) != 0u && word(rt, entry + 0x20u) == 0u) {`; `if (offer < best) {`; `if (byte_u(rt, other + 0x1Du) != 0u) {`; `if (index < 0) {`; `if (index < 8) {`; `if (index < 4) put8(rt, self + 0x43Cu, 1u);`; `if (signed_of(k) < 3) put8(rt, self + 0x43Cu, 1u);`; `if (word(rt, self + 0x3DCu) - 4u < 3u) put8(rt, self + 0x43Du, 1u);`
GT_FUNCTION(0x088AB884u, func_088AB884, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x40u);
    const u32 entries = self + 0x64u, others = self + 0x284u;
    float min_x = float_at(game, self + 0x74u), max_x = min_x;
    float min_y = float_at(game, self + 0x78u), max_y = min_y;
    const float two = 2.0f;
    for (u32 i = 0u; i != 8u; ++i) {
        const u32 entry = entries + 0x44u * i, other = others + 0x28u * i;
        for (u32 point = entry + 0x10u; point <= entry + 0x18u; point += 8u) {
            const float x = float_at(game, point), y = float_at(game, point + 4u);
            if (x < min_x) min_x = x;
            if (max_x < x) max_x = x;
            if (y < min_y) min_y = y;
            if (max_y < y) max_y = y;
        }
        put8(game, entry + 0x24u, 0u);
        put_float(game, entry + 0x28u, two);
        put8(game, other + 0x1Du, 0u);
        put_float(game, other + 0x20u, two);
    }
    put_float(game, frame.at(0x18u), float_at(game, self + 0x10u));
    put_float(game, frame.at(0u), min_x);
    put_float(game, frame.at(4u), -max_y);
    put_float(game, frame.at(8u), max_x);
    put_float(game, frame.at(0xCu), -min_y);
    put(game, frame.at(0x10u), a2);
    put(game, frame.at(0x14u), a3);
    put(game, frame.at(0x1Cu), a1);  // the delay slot of the jal
    func_088AB5D0(game, frame.at(0u), 0x088ABD7Cu, self);
    float best = two;
    s32 index = -1;
    for (u32 i = 0u; i != 8u; ++i) {
        const u32 entry = entries + 0x44u * i, other = others + 0x28u * i;
        if (u8_at(game, entry + 0x24u) != 0u && word(game, entry + 0x20u) == 0u) {
            const float offer = float_at(game, entry + 0x28u);
            if (offer < best) {
                best = offer;
                index = static_cast<s32>(i);
            }
        }
        if (u8_at(game, other + 0x1Du) != 0u) {
            const float offer = float_at(game, other + 0x20u);
            if (offer < best) {
                best = offer;
                index = static_cast<s32>(i + 8u);
            }
        }
    }
    if (index < 0) {
        return 0u;
    }
    const float from = float_at(game, self + 4u);
    put_float(game, self + 0x3C8u, from + hot::psp_mul(best, float_at(game, self + 0x18u) - from));
    if (index < 8) {
        const u32 base = static_cast<u32>(index) * 0x44u;
        put(game, self + 0x3E8u, static_cast<u32>(index));
        put8(game, self + 0x43Au, 1u);
        put(game, self + 0x3ECu, word(game, self + base + 0x98u));
        put(game, self + 0x3E0u, word(game, self + base + 0x80u + 0x10u));
        put(game, self + 0x3E4u, word(game, self + base + 0x80u + 0x14u));
        if (index < 4) put8(game, self + 0x43Cu, 1u);
        else put8(game, self + 0x43Du, 1u);
        return 1u;
    }
    const u32 k = static_cast<u32>(index) - 8u;
    put8(game, self + 0x43Bu, 1u);
    put(game, self + 0x3DCu, k);
    if (signed_of(k) < 3) put8(game, self + 0x43Cu, 1u);
    if (word(game, self + 0x3DCu) - 4u < 3u) put8(game, self + 0x43Du, 1u);
    return 1u;
}

// func_088ABB20(this): constructor — vtable 0x08CC2ED8, +0x3C4 = 1.0, +0x3C8 = 2.0, other members and bytes cleared,
// func_08B36018(+0x4, 189, 72) and func_08B36018(+0x4C, 189, 72) (tail call).
GT_FUNCTION(0x088ABB20u, func_088ABB20, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC2ED8u);
    put(game, self + 964u, 0x3F800000u);
    put(game, self + 968u, 0x40000000u);
    for (const u32 offset : {972u, 980u, 984u, 988u, 1000u, 1004u, 1016u, 1020u, 1048u}) put(game, self + offset, 0u);
    for (const u32 offset : {1080u, 1081u, 1082u, 1083u, 1084u, 1085u, 1087u}) put8(game, self + offset, 0u);
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_memset(game, self + 4u, 189u, 72u);
    }
    gt_libc_memset(game, self + 76u, 189u, 72u);
}

// 0x088ABBE4 (a0 = this): constructor. Floats 1.0 / 2.0 at +0x3C4 / +0x3C8, zeroed fields up to +0x43F; memset(this + 4, 0xBD, 0x48)
// then a tail call of memset(this + 0x4C, 0xBD, 0x48). (Two empty counting loops of the original are not reproduced.)
GT_FUNCTION(0x088ABBE4u, func_088ABBE4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC2ED8u);
        put_float(game, self + 0x3C4u, 1.0f);
        put_float(game, self + 0x3C8u, 2.0f);
        put(game, self + 0x3CCu, 0u);
        put(game, self + 0x3D4u, 0u);
        put(game, self + 0x3D8u, 0u);
        put(game, self + 0x3DCu, 0u);
        put(game, self + 0x3E8u, 0u);
        put(game, self + 0x3ECu, 0u);
        put(game, self + 0x3F8u, 0u);
        put(game, self + 0x3FCu, 0u);
        put(game, self + 0x418u, 0u);
        for (u32 offset = 0x438u; offset <= 0x43Du; ++offset) put8(game, self + offset, 0u);
        put8(game, self + 0x43Fu, 0u);
        gt_libc_memset(game, self + 4u, 0xBDu, 0x48u);
    }
    return gt_libc_memset(game, self + 0x4Cu, 0xBDu, 0x48u);
}

// func_088ABCA8(this, const pose *p): takes a pose — scale +0x18 = 1, position, heading and velocity
// (+0x8..+0x14, +0x3C..+0x48, +0x434); the wheel positions are rotated into place (func_088AB798) the first
// time (+0x438), else carried over; the contact flags +0x431, +0x43C, +0x43D, +0x43F cleared.
GT_FUNCTION(0x088ABCA8u, func_088ABCA8, Void, (Game &game, u32 self, u32 pose)) {
    put(game, self + 24u, std::bit_cast<u32>(1.0f));
    put(game, self + 4u, 0u);
    const u32 placed = u8_at(game, self + 1080u);
    constexpr u32 kMoves[][2] = {{12u, 4u}, {8u, 0u}, {16u, 8u}, {20u, 32u}, {64u, 16u},
                                           {60u, 12u}, {68u, 20u}, {72u, 44u}, {1076u, 56u}};
    for (const auto &move : kMoves) put(game, self + move[0], word(game, pose + move[1]));
    if (placed != 0u) {
        u32 entry = self + 112u;
        for (int i = 0; i < 8; ++i, entry += 68u) {
            const u32 x = word(game, entry + 12u), y = word(game, entry + 16u);
            put(game, entry + 4u, x);
            put(game, entry + 8u, y);
        }
    } else {
        Frame frame(game, 0x10u);
        (void)func_088AB798(game, self, self + 4u, 1u);
        put8(game, self + 1080u, 1u);
    }
    put8(game, self + 1087u, 0u);
    put8(game, self + 1084u, 0u);
    put8(game, self + 1085u, 0u);
    put8(game, self + 1081u, 0u);
}

// Tests a moving point against the eight-sided outline: records the earliest edge crossing in the
// eight segments and, when the body asks for it, in the eight corner slots.
GT_FUNCTION(0x088ABD7Cu, func_088ABD7C, Void, (Game &game, u32 body, u32 outline)) {
    const s32 link = s16_at(game, body + 0xCu);
    u32 previous = body + 0x10u;
    if (link < 0) previous += static_cast<u32>(link) << 4;
    const float old_y = float_at(game, previous + 8u);
    const float new_y = float_at(game, body + 8u);
    const float old_x = float_at(game, previous);
    const float from_y = -old_y;
    const float to_y = -new_y;
    const float to_x = float_at(game, body);
    const float move_x = old_x - to_x;
    const float move_y = from_y - to_y;
    const float length = std::sqrt(hot::psp_mul(move_x, move_x) + hot::psp_mul(move_y, move_y));
    u32 segment = outline + 0x64u;
    for (u32 index = 0u; index < 8u; ++index, segment += 0x44u) {
        if (word(game, segment + 0x20u) != 0u) continue;
        const float bx = float_at(game, segment + 0x18u);
        const float by = float_at(game, segment + 0x1Cu);
        const float side_end = hot::psp_mul(move_x, by - to_y) - hot::psp_mul(move_y, bx - to_x);
        if (0.0f <= side_end) continue;
        const float ax = float_at(game, segment + 0x10u);
        const float ay = float_at(game, segment + 0x14u);
        const float rel_x = ax - to_x;
        const float rel_y = ay - to_y;
        const float side_start = hot::psp_mul(move_x, rel_y) - hot::psp_mul(move_y, rel_x);
        if (side_start <= 0.0f) continue;
        const float edge_x = bx - ax;
        const float edge_y = by - ay;
        if (hot::psp_mul(rel_y, edge_x) - hot::psp_mul(rel_x, edge_y) < 0.0f) continue;
        const float at_old = hot::psp_mul(edge_x, ay - from_y) - hot::psp_mul(edge_y, ax - old_x);
        if (0.0f < at_old) continue;
        const float span = side_start - side_end;
        float fraction = 1.0f;
        if (span != 0.0f) fraction = side_start / span;
        if (!(fraction < float_at(game, segment + 0x28u))) continue;
        put_float(game, segment + 0x28u, fraction);
        put8(game, segment + 0x24u, 1u);
        put(game, segment + 0x34u, body);
        if (length == 0.0f) {
            put_float(game, segment + 0x30u, 0.0f);
            put_float(game, segment + 0x2Cu, 1.0f);
        } else {
            put_float(game, segment + 0x2Cu, move_x / length);
            put_float(game, segment + 0x30u, move_y / length);
        }
    }
    if ((u16_at(game, body + 0xEu) & 1u) == 0u) {
        return;
    }
    u32 corner = outline + 0x64u;
    u32 last = outline + 0x240u;
    for (u32 index = 7u; index != 15u; ++index, last = corner, corner += 0x44u) {
        const float px = float_at(game, last + 0x18u);
        const float py = float_at(game, last + 0x1Cu);
        const float cx = float_at(game, corner + 0x18u);
        const float cy = float_at(game, corner + 0x1Cu);
        const float side_end = hot::psp_mul(cx - px, to_y - py) - hot::psp_mul(cy - py, to_x - px);
        if (side_end <= 0.0f) continue;
        const float qy = float_at(game, last + 0x14u);
        const float qx = float_at(game, last + 0x10u);
        const float dx = float_at(game, corner + 0x10u);
        const float dy = float_at(game, corner + 0x14u);
        const float point_x = to_x - qx;
        const float far_x = dx - qx;
        const float far_y = dy - qy;
        const float point_y = to_y - qy;
        const float side_far = hot::psp_mul(far_x, point_y) - hot::psp_mul(far_y, point_x);
        if (0.0f <= side_far) continue;
        const float near_x = px - qx;
        const float near_y = py - qy;
        const float top_x = cx - dx;
        const float top_y = cy - dy;
        const float first = hot::psp_mul(far_y, near_x) - hot::psp_mul(far_x, near_y);
        const float side_left = hot::psp_mul(point_y, near_x) - hot::psp_mul(point_x, near_y);
        const float side_right = hot::psp_mul(top_x, to_y - dy) - hot::psp_mul(top_y, to_x - dx);
        if (first < 0.0f) {
            if (0.0f < side_left) continue;
            if (0.0f < side_right) continue;
        }
        const float turn = hot::psp_mul(far_y, top_x) - hot::psp_mul(far_x, top_y);
        if (turn < 0.0f) {
            if (side_left < 0.0f) continue;
            if (side_right < 0.0f) continue;
        } else if (side_left < 0.0f) {
            continue;
        }
        if (0.0f < side_right) continue;
        const float span = side_far - side_end;
        float fraction = 1.0f;
        if (span != 0.0f) fraction = side_far / span;
        const u32 slot = outline + 0x284u + (index & 7u) * 40u;
        if (fraction < float_at(game, slot + 0x20u)) {
            put_float(game, slot + 0x20u, fraction);
            put(game, slot + 0x24u, body);
            put8(game, slot + 0x1Du, 1u);
        }
    }
    // The loop leaves the pointer to the last segment it looked at.
}

} // namespace gt::game
