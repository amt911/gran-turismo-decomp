// Functions from 08898000 on, in address order.
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// func_088981E0(this) -> func_08898110(this + 0x20).
GT_FUNCTION(0x088981E0u, func_088981E0, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08898110(game, a0 + 0x20u, a1);
}

// 0x088981FC: a0 + 0x20 (addiu in the jal delay slot) is the callee's object; v0 = func_088977E4(a0 + 0x20).
GT_FUNCTION(0x088981FCu, func_088981FC, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    Frame frame(game, 0x10u);
    return func_088977E4(game, a0 + 0x20u, a1, a2, a3, a4, a5, a6, a7);
}

GT_FUNCTION(0x08898218u, func_08898218, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898220u, func_08898220, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898228u, func_08898228, Void, (Game &)) {
}

// func_08898230(...) -> func_088B13C4(...) rounded up to 16.
GT_FUNCTION(0x08898230u, func_08898230, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    return (func_088B13C4(game) + 15u) & ~15u;
}

GT_FUNCTION(0x08898254u, func_08898254, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    const u32 next_a0 = a0 + (0x20u);
    {
                     Frame frame(game, 0x10u);
                     {
                         const u32 result = func_08896FB8(game, next_a0);
                         answer = result;
                     }
                 }
    return answer + (0x80u);
}

// func_08898274(this): CarDriverParameter::is_human(&this->member20).
GT_FUNCTION(0x08898274u, func_08898274, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    CarDriverParameter_is_human(game, a0 + 0x20u);
}

GT_FUNCTION(0x08898290u, func_08898290, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898298u, func_08898298, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088982A0u, func_088982A0, Word, (Game &)) {
    return 0u;
}

// func_088982A8(this): func_08896FB8(&this->member20).
GT_FUNCTION(0x088982A8u, func_088982A8, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    func_08896FB8(game, a0 + 0x20u);
}

// func_088982C4(this): func_088F946C(this), vtable 0x08CC20A8, +0x30..+0x40 = 0, +0x30 = a new 16-byte object (vtable 0x08CC2220,
// +0xC = this), +0x38 = a new 20-byte table of four code pointers.
GT_FUNCTION(0x088982C4u, func_088982C4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_088F946C(game, self);
    put(game, self, 0x08CC20A8u);
    for (const u32 offset : {48u, 52u, 56u, 60u, 64u}) put(game, self + offset, 0u);
    const u32 first = static_cast<u32>(func_08B62344(game, 16u));
    put(game, first, 0x08CC2220u);
    put(game, first + 12u, self);
    put(game, first + 4u, 0u);
    put(game, first + 8u, 0u);
    put(game, self + 48u, first);
    const u32 second = static_cast<u32>(func_08B62344(game, 20u));
    put(game, second, 0x08CC32D0u);
    put(game, second + 4u, 0x08CC3300u);
    put(game, second + 8u, 0x08CC3318u);
    put(game, second + 12u, 0x08CC332Cu);
    put(game, second + 16u, 0u);
    put(game, self + 56u, second);
}

GT_FUNCTION(0x088984C4u, func_088984C4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_088F8CC0(game, a0, a1, a2);
}

GT_FUNCTION(0x088984CCu, func_088984CC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_088F8D0C(game, a0, a1, a2);
}

GT_FUNCTION(0x088984D4u, func_088984D4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088F8D58(game, a0, a1);
}

GT_FUNCTION(0x088984DCu, func_088984DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088F8DB4(game, a0, a1);
}

// 0x088984E4 (a0 = the object, a1 = a second argument, a2 = an 8-byte source, a3 = a byte): the bytes 3, 0, 6, 7 and 5 of the source and a3 are
// laid out in the 12-byte structure at sp as three four-byte groups — (source[3], source[3], source[3], 0), (source[0], source[0], source[0], 0)
// and (source[6], source[7], a3, source[5]) — and the object's virtual +0x14 is called with (object, a1, sp, a3).
GT_FUNCTION(0x088984E4u, func_088984E4, Word, (Game &game, u32 object, u32 second, u32 source, u32 alpha)) {
    Frame frame(game, 0x20u);
    // every byte is read before the first store, as the asm does
    const u32 byte3 = u8_at(game, source + 0x3u), byte0 = u8_at(game, source);
    const u32 byte5 = u8_at(game, source + 0x5u), byte6 = u8_at(game, source + 0x6u), byte7 = u8_at(game, source + 0x7u);
    const u32 built = frame.at(0u);
    for (unsigned group = 0; group < 2u; ++group) {
        const u32 base = built + 0x4u * group;
        const u32 value = group == 0u ? byte3 : byte0;
        put8(game, base + 0x0u, value);
        put8(game, base + 0x1u, value);
        put8(game, base + 0x2u, value);
        put8(game, base + 0x3u, 0u);
    }
    put8(game, built + 0x8u, byte6);
    put8(game, built + 0x9u, byte7);
    put8(game, built + 0xAu, alpha);
    put8(game, built + 0xBu, byte5);
    const u32 handler = word(game, word(game, object) + 0x14u);
    return call_pointer(game, handler, {object, second, built, alpha}).v0;
}

GT_FUNCTION(0x0889854Cu, func_0889854C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_088F8A14(game, a0, a1);
          answer = result;
      }
  }
    return (answer ^ 1u) == 0u ? 1u : 0u;
}

// 0x08898570 (a0 = object, a1, a2, a3): 0x088F8D58 makes the base whose +0x20 0x08897470 fills from a3; with an object
// at +0x40 and a non-null a3, a kind of 1 runs 0x0889854C and 0x088970E0 / 0x088984E4, anything else the object's
// virtual +0x14 with a zeroed three-word record at sp.
GT_FUNCTION(0x08898570u, func_08898570, Void, (Game &game, u32 self, u32 arg1, u32, u32 arg3)) {
    Frame frame(game, 0x30u);
    const u32 base = func_088F8D58(game, self, arg1);
    func_08897470(game, base + 0x20u, arg3);
    const u32 present = word(game, self + 0x40u);
    ;  // v1 still holds it on the early exits
    if (present == 0u || arg3 == 0u) return;
    const u32 kind = CarDriverParameter_type(game, arg3);
    if (kind == 1u) {
        const u32 record = func_0889854C(game, self, arg1);
        const u32 owner = word(game, self + 0x40u);
        const u32 value = func_088970E0(game, arg3);
        func_088984E4(game, owner, arg1, value, record);
        return;
    }
    const u32 object = word(game, self + 0x40u);
    put(game, frame.at(0u), 0u);
    put(game, frame.at(4u), 0u);
    put(game, frame.at(8u), 0u);
    const u32 vtable = word(game, object);
    const u32 target = word(game, vtable + 0x14u);
    call_address(game, target, {object, arg1, frame.at(0u), target});
}

// Sets the two words of the attached object, when there is one.
GT_FUNCTION(0x08898648u, func_08898648, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 attached = word(game, a0 + 0x30u);
    if (attached != 0u) {
        put(game, attached + 8u, a2);
        put(game, attached + 4u, a1);
    }
    return attached;
}

// func_08898664(this, x): +0x34 = x; x's +0x10 = +0x30 when x is set.
GT_FUNCTION(0x08898664u, func_08898664, Void, (Game &game, u32 self, u32 x)) {
    put(game, self + 52u, x);
    if (x != 0u) put(game, x + 16u, word(game, self + 48u));
}

GT_FUNCTION(0x0889867Cu, func_0889867C, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 60u, value);
}

GT_FUNCTION(0x08898684u, func_08898684, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 64u, value);
}

GT_FUNCTION(0x088987B4u, func_088987B4, Void, (Game &)) {
}

GT_FUNCTION(0x0889886Cu, func_0889886C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_088F927C(game, a0, a1);
}

// func_08898874() -> (func_088F8A9C() + 16 + func_088B1348(func_088B1340())) rounded up to 16.
GT_FUNCTION(0x08898874u, func_08898874, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 base = func_088F8A9C(game) + 16u;
    const u32 extra = func_088B1348(game, func_088B1340(game));
    return (base + extra + 15u) & ~15u;
}

// func_088988B4(self, base, third) -> base + func_08898874(third), after self->+0x40's virtual slot 0x44 runs with
// func_088F9420(self, base + 0x10).
GT_FUNCTION(0x088988B4u, func_088988B4, Void, (Game &game, u32 self, u32 base, u32 third)) {
    Frame frame(game, 0x10u);
    const u32 value = func_088F9420(game, self, base + 0x10u);
    const u32 object = word(game, self + 0x40u);
    call_virtual(game, object, 0x44u, {object, value});
    (void)(base + func_08898874(game));
}

GT_FUNCTION(0x08898E5Cu, func_08898E5C, Void, (Game &)) {
}

GT_FUNCTION(0x08898E64u, func_08898E64, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CC2020u);
        func_088978B4(game, self + 0x20u);
        put(game, self, 0x08CC3E60u);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08898EA8u, func_08898EA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898EB0u, func_08898EB0, Void, (Game &)) {
}

GT_FUNCTION(0x08898EB8u, func_08898EB8, Void, (Game &)) {
}

GT_FUNCTION(0x08898EC0u, func_08898EC0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898EC8u, func_08898EC8, Void, (Game &)) {
}

GT_FUNCTION(0x08898ED0u, func_08898ED0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898ED8u, func_08898ED8, Void, (Game &)) {
}

GT_FUNCTION(0x08898EE0u, func_08898EE0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08898EE8u, func_08898EE8, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_088F8884(game, self);
    put(game, self, 0x08CC2020u);
    func_08897B8C(game, self + 0x20u);
    put(game, self, 0x08CC2190u);
    put8(game, self + 0x50u, 0u);
}

GT_FUNCTION(0x08898F78u, func_08898F78, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC2020u);
    {
        Frame frame(game, 0x10u);
        func_088978B4(game, self + 32u);
    }
    put(game, self, 0x08CC3E60u);
    return 0x08CC3E60u;
}

GT_FUNCTION(0x08898FB8u, func_08898FB8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC2020u);
    {
        Frame frame(game, 0x10u);
        func_088978B4(game, self + 32u);
    }
    put(game, self, 0x08CC3E60u);
    return 0x08CC3E60u;
}

// func_08898FF8(this, i) -> the state of entry i (func_088F8D58 on +0xC): 2 when its virtual +0x38 holds,
// 1 when +0x60 holds, the byte +0x8 is set or +0x74 holds, else 0.
GT_FUNCTION(0x08898FF8u, func_08898FF8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 list = word(game, a0 + 0xCu);
    if (list == 0u) return 0u;
    Frame frame(game, 0x10u);
    const u32 entry = func_088F8D58(game, list, a1);
    u32 result = 0u;
    if (entry != 0u) {
        if (call_pointer(game, word(game, word(game, entry) + 0x38u), {entry}).v0 != 0u) result = 2u;
        else if (call_pointer(game, word(game, word(game, entry) + 0x60u), {entry}).v0 != 0u || u8_at(game, entry + 0x8u) != 0u ||
                 call_pointer(game, word(game, word(game, entry) + 0x74u), {entry}).v0 != 0u)
            result = 1u;
    }
    return result;
}

// func_08899094(this, i, record *out) -> whether entry i was described: by its virtual +0x64(&r, i), the
// fill hook +0x4(i, &r, +0x8), or a default record (func_0892B440, kind 16, scale 4096); copied to out.
GT_FUNCTION(0x08899094u, func_08899094, Word, (Game &game, u32 self, u32 i, u32 out)) {
    Frame frame(game, 0x40u);
    const u32 entry = func_088F8D58(game, word(game, self + 0xCu), i);
    u32 result = 1u;
    if (entry != 0u) {
        result = call_pointer(game, word(game, word(game, entry) + 0x64u), {entry, frame.at(0u), i}).v0;
    } else if (const u32 fill = word(game, self + 0x4u); fill != 0u) {
        (void)call_pointer(game, fill, {i, frame.at(0u), word(game, self + 0x8u)});
    } else {
        (void)func_0892B440(game, frame.at(0u));
        put8(game, frame.at(0u), 16u);
        put16(game, frame.at(14u), 4096u);
    }
    (void)func_0892B5F4(game, frame.at(0u), out);
    return result;
}

// func_088993A0(this, i) -> 1 when this->ptrC exists and func_088F8D58(ptrC, i)'s byte at +9 is set.
GT_FUNCTION(0x088993A0u, func_088993A0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 owner = word(game, a0 + 0xCu);
    u32 result = 0u;
    if (owner != 0u) {
        Frame frame(game, 0x10u);
        const u32 picked = func_088F8D58(game, owner, a1);
        if (picked != 0u && u8_at(game, picked + 0x9u) != 0u) result = 1u;
    }
    return result;
}

// func_088993E4(this, i) -> the word at +0x10 of func_088F8D58(this->ptrC, i), or 0.
GT_FUNCTION(0x088993E4u, func_088993E4, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 picked = func_088F8D58(game, word(game, a0 + 0xCu), a1);
    return picked != 0u ? word(game, picked + 0x10u) : 0u;
}

// func_088994F8(this, i, src): a copy of the record src (func_0892B6B0) handed to the virtual +0x68 of
// func_088F8D58(+0xC, i).
GT_FUNCTION(0x088994F8u, func_088994F8, Void, (Game &game, u32 self, u32 i, u32 a2)) {
    if (word(game, self + 0xCu) == 0u) return;
    Frame frame(game, 0x20u);
    (void)func_0892B6B0(game, frame.at(0u), a2);
    const u32 target = func_088F8D58(game, word(game, self + 0xCu), i);
    if (target != 0u) call_address(game, word(game, word(game, target) + 0x68u), {target, frame.at(0u)});
}

// Through the object at +0x40 of the record at +0xC (its virtual +0x1C gives r): func_088995CC(this, _,
// x) -> r's virtual +0xC (r, x) when x; func_08899564 -> r's virtual +0x8 (r, x), else 0;
// func_08899410 -> r's virtual +0x10, else 0.0.
GT_FUNCTION(0x088995CCu, func_088995CC, Void, (Game &game, u32 a0, u32 a1, u32 x)) {
    u32 answer = 0u;
    const u32 object = word(game, word(game, a0 + 0xCu) + 0x40u);
    if (object == 0u || x == 0u) return;
    u32 r;
    {
        Frame frame(game, 0x10u);
        r = call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, a1}).v0;
    }
    if (r == 0u) return;
    answer = word(game, r);
    call_address(game, word(game, answer + 0xCu), {r, x});
}

// func_08906304 with other constants:
GT_FUNCTION(0x08899634u, func_08899634, Float, (Game &game, u32 a0, u32 a1)) {
    float answer_4 = 0.0f;
    float answer_3 = 0.0f;
    float answer_2 = 0.0f;
    float answer = 0.0f;
    float kept_f4 = 0.0f;
    float kept_f3 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = float_at(game, a1);
    kept_f3 = float_at(game, a1 + 4u);
    answer = float_at(game, a0);
    kept_f2 = float_at(game, a0 + 4u);
    kept_f4 = float_at(game, a1 + 8u);
    answer_2 = hot::psp_mul(answer, kept_f1);
    kept_f2 = hot::psp_mul(kept_f2, kept_f3);
    kept_f1 = float_at(game, a0 + 8u);
    kept_f3 = float_at(game, a0 + 0xCu);
    answer_3 = answer_2 + kept_f2;
    kept_f1 = hot::psp_mul(kept_f1, kept_f4);
    answer_4 = answer_3 + kept_f1;
    return answer_4 + kept_f3;
}

// Constructors that only set a vtable and one member +0x4: func_0889966C (0x08CC22B0), func_0889B088
// (0x08CC2288).
GT_FUNCTION(0x0889966Cu, func_0889966C, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC22B0u);
}

// func_08884B80 with other constants:
GT_FUNCTION(0x08899680u, func_08899680, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a1 + 0x74u);
    put(game, a0, value);
    return value;
}

GT_FUNCTION(0x088996C8u, func_088996C8, Void, (Game &)) {
}

GT_FUNCTION(0x088996D0u, func_088996D0, Void, (Game &)) {
}

// Leaf: cross product of the three-float vectors at a1 (a) and a2 (b) stored at a0: x = a.y*b.z - a.z*b.y, y = a.z*b.x - a.x*b.z,
// z = a.x*b.y - a.y*b.x, with the multiplications and subtractions as the single-precision ops of the asm (f0 = z on exit).
GT_FUNCTION(0x088996D8u, func_088996D8, Void, (Game &game, u32 out, u32 a, u32 b)) {
    const float ax = float_at(game, a);
    const float ay = float_at(game, a + 4u);
    const float az = float_at(game, a + 8u);
    const float bx = float_at(game, b);
    const float by = float_at(game, b + 4u);
    const float bz = float_at(game, b + 8u);
    const float x = hot::psp_mul(ay, bz) - hot::psp_mul(az, by);
    const float y = hot::psp_mul(az, bx) - hot::psp_mul(ax, bz);
    const float z = hot::psp_mul(ax, by) - hot::psp_mul(ay, bx);
    put_float(game, out, x);
    put_float(game, out + 4u, y);
    put_float(game, out + 8u, z);
}

GT_FUNCTION(0x08899AA0u, func_08899AA0, Void, (Game &)) {
}

GT_FUNCTION(0x08899AA8u, func_08899AA8, Void, (Game &)) {
}

GT_FUNCTION(0x08899B18u, func_08899B18, Word, (Game &)) {
    return 0u;
}

// Virtual call (slot +0x10) on the object at +0xB04 of the one at +4.
GT_FUNCTION(0x08899B20u, func_08899B20, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x4u);
    const u32 object = word(game, owner + 0xB04u);
    const u32 table = word(game, object);
    const u32 method = word(game, table + 0x10u);
    low_word_before(game, owner);
    return call_address(game, method, {object}).v0;
}

GT_FUNCTION(0x08899BB0u, func_08899BB0, Void, (Game &)) {
}

// func_08B57DE8 with other constants:
GT_FUNCTION(0x08899BB8u, func_08899BB8, Void, (Game &game, u32 a0)) {
    put(game, 0x08CDD090u, a0);
}

GT_FUNCTION(0x08899BC4u, func_08899BC4, Void, (Game &)) {
}

GT_FUNCTION(0x08899BCCu, func_08899BCC, Void, (Game &)) {
}

GT_FUNCTION(0x08899BD4u, func_08899BD4, Void, (Game &)) {
}

GT_FUNCTION(0x08899BDCu, func_08899BDC, Void, (Game &)) {
}

GT_FUNCTION(0x08899D58u, func_08899D58, Word, (Game &game, u32 self, u32 a1)) {
    return func_0889973C(game, word(game, self + 0x00000004u), a1);
}

GT_FUNCTION(0x08899D60u, func_08899D60, Word, (Game &game, u32 a0)) {
    u32 answer = 0u;
    u32 kept_v1 = 0u;
    answer = word(game, word(game, a0) + 0x58u);
    kept_v1 = 0u;
    if (answer != 0u) kept_v1 = word(game, answer + 0x10u);
    return kept_v1;
}

GT_FUNCTION(0x08899D7Cu, func_08899D7C, Void, (Game &)) {
}

// Static constructor entry: for (1, 0xFFFF) sets the four floats at 0x08CE2FE0.
GT_FUNCTION(0x08899DDCu, func_08899DDC, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase != 1u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    put_float(game, 0x08CE2FE0u + 0xCu, 1.0f);
    put_float(game, 0x08CE2FE0u, 5.0f);
    put(game, 0x08CE2FE0u + 0x4u, 0x3E19999Au);
    put_float(game, 0x08CE2FE0u + 0x8u, 1.0f);
    return 0xFFFFu;
}

// func_08899E34(holder) -> the byte at +0x70 of the object it points to.
GT_FUNCTION(0x08899E34u, func_08899E34, Word, (Game &game, u32 a0)) {
    return u8_at(game, word(game, a0) + 0x70u);
}

GT_FUNCTION(0x08899E44u, func_08899E44, Word, (Game &game, u32 self, u32 value)) {
    const u32 inner = word(game, self);
    put(game, inner + 2944u, value);
    return word(game, self);
}

GT_FUNCTION(0x08899E88u, func_08899E88, Float, (Game &game, u32 out, u32 a1)) {
    const u32 object = word(game, a1 + 0xB04u);
    const u32 table = word(game, object);
    Frame frame(game, 0x10u);
    const float result = call_pointer(game, word(game, table + 0x68u), {object, table}).f0;
    put(game, out, std::bit_cast<u32>(result));
    return result;
}

GT_FUNCTION(0x08899EC0u, func_08899EC0, Void, (Game &game, u32 self)) {
    put(game, self, 0u);
}

GT_FUNCTION(0x08899EC8u, func_08899EC8, Float, (Game &game, u32 out, u32 a1)) {
    const u32 object = word(game, a1 + 0xB04u);
    const u32 table = word(game, object);
    Frame frame(game, 0x10u);
    const float result = call_pointer(game, word(game, table + 0x7Cu), {object, table}).f0;
    put(game, out, std::bit_cast<u32>(result));
    return result;
}

GT_FUNCTION(0x08899F00u, func_08899F00, Float, (Game &game, u32 out, u32 a1)) {
    const u32 object = word(game, a1 + 0xB04u);
    const u32 table = word(game, object);
    Frame frame(game, 0x10u);
    const float result = call_pointer(game, word(game, table + 0x90u), {object, table}).f0;
    put(game, out, std::bit_cast<u32>(result));
    return result;
}

GT_FUNCTION(0x08899F38u, func_08899F38, Float, (Game &game, u32 out, u32 a1)) {
    const u32 object = word(game, a1 + 0xB04u);
    const u32 table = word(game, object);
    Frame frame(game, 0x10u);
    const float result = call_pointer(game, word(game, table + 0x5Cu), {object, table}).f0;
    put(game, out, std::bit_cast<u32>(result));
    return result;
}

GT_FUNCTION(0x08899F70u, func_08899F70, Float, (Game &game, u32 out, u32 a1)) {
    const u32 object = word(game, a1 + 0xB04u);
    const u32 table = word(game, object);
    Frame frame(game, 0x10u);
    const float result = call_pointer(game, word(game, table + 0x60u), {object, table}).f0;
    put(game, out, std::bit_cast<u32>(result));
    return result;
}

GT_FUNCTION(0x08899FE4u, func_08899FE4, Float, (Game &game, u32 out, u32 a1)) {
    const u32 object = word(game, a1 + 0xB04u);
    const u32 table = word(game, object);
    Frame frame(game, 0x10u);
    const float result = call_pointer(game, word(game, table + 0x68u), {object, table}).f0;
    put(game, out, std::bit_cast<u32>(result));
    return result;
}

// func_089063A8 with other constants:
GT_FUNCTION(0x0889A090u, func_0889A090, Word, (Game &game, u32 a0, u32 kind, u32 a2)) {
    const u32 entry = word(game, a0 + 0x30u) + ((a2 << 6) - (a2 << 4));
    if (kind == 2u) {
        return (u16_at(game, entry + 0x2Eu) & 0x4u) == 0u ? 1u : 0u;
    } else if (kind == 1u) {
        return (u16_at(game, entry + 0x2Eu) & 0x8u) == 0u ? 1u : 0u;
    } else {
        return 1u;
    }
}

GT_FUNCTION(0x0889A0F4u, func_0889A0F4, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a1 + 0xB00u);
    put(game, a0, value);
    return value;
}

// 0x0889A2A4 (a0 = this): 0x08B569A0() starts it. Two passes (index 0 / 1) each take the object at this + 0x40 (the
// second at this + 0x50); when it and its +0x68 answer, 0x08AF8904(*(+0x68), +0x68) runs and two 0xD4-byte rows from
// this + 0x70 + pass * 0x1A8: the object at +0xB04 is asked through +0x40 with 2 * pass + row, and when the row's
// +0xD8 byte is set and the answer's +0x24 virtual is nonzero, 0x08B568DC(row + 0x14) and
// 0x08AF9E88(*(+0x68), row, +0x68, 0) run. 0x08AF8434(*(+0x68)) closes each pass; 0x08B56940() is the tail call.
GT_FUNCTION(0x0889A2A4u, func_0889A2A4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x30u);
        func_08B569A0(game);
        for (u32 pass = 0u; pass != 2u; ++pass) {
            const u32 object = word(game, self + (pass != 0u ? 0x10u : 0u) + 0x40u);
            if (object == 0u) continue;
            const u32 state = word(game, object + 0x68u);
            if (state == 0u) continue;
            func_08AF8904(game, word(game, state), state);
            const u32 row_base = self + pass * 0x1A8u + 0x70u;
            for (u32 row = 0u; row != 2u; ++row) {
                const u32 holder = word(game, self + 0xB04u);
                const u32 answer = call_pointer(game, word(game, word(game, holder) + 0x40u), {holder, pass * 2u + row}).v0;
                const u32 at = row_base + row * 0xD4u;
                if (u8_at(game, at + 0xD8u) == 0u) continue;
                if (call_pointer(game, word(game, word(game, answer) + 0x24u), {answer}).v0 == 0u) continue;
                func_08B568DC(game, at + 0x14u);
                func_08AF9E88(game, word(game, state), row, state, 0u);
            }
            func_08AF8434(game, word(game, state));
        }
    }
    return func_08B56940(game);
}

// func_0889A3C0(this): draws the four layers (212-byte records from +0x70) the model (+0x30's +0x68) has
// visible (+0xD9 of each, the layer's virtual +0x24): blend (func_08B587D0 of +0xD4), texture
// (func_08B568DC), current layer +0xB0C, func_08AF9E88 — between func_08AF8904 and func_08AF8434, with the
// GU state saved (func_08B569A0 / func_08B56940) and the blend restored.
GT_FUNCTION(0x0889A3C0u, func_0889A3C0, Void, (Game &game, u32 self)) {
    const u32 owner = word(game, self + 48u);
    if (owner == 0u) return;
    const u32 model = word(game, owner + 104u);
    if (model == 0u) return;
    u32 blend;
    {
        Frame frame(game, 0x20u);
        (void)func_08B569A0(game);
        blend = func_08B587EC(game);
        (void)func_08AF8904(game, word(game, model), model);
        for (u32 layer = 0u, record = self + 112u; layer < 4u; ++layer, record += 212u) {
            const u32 source = word(game, self + 2820u);
            const u32 item = call_pointer(game, word(game, word(game, source) + 64u), {source, layer}).v0;
            if (u8_at(game, record + 217u) == 0u) continue;
            if (call_pointer(game, word(game, word(game, item) + 36u), {item}).v0 == 0u) continue;
            if (const u32 mode = word(game, record + 212u); static_cast<s32>(mode) >= 0)
                (void)func_08B587D0(game, mode);
            (void)func_08B568DC(game, record + 84u);
            put(game, self + 2844u, layer);
            (void)func_08AF9E88(game, word(game, model), layer, model, 0u);
        }
        (void)func_08AF8434(game, word(game, model));
        (void)func_08B587D0(game, blend);
    }
    func_08B56940(game);
}

// x = (float +8) * 6: func_08B53844 gets its fraction (x minus its truncation) in f12, and the truncation is returned.
GT_FUNCTION(0x0889A57Cu, func_0889A57C, Word, (Game &game, u32 a0)) {
    const Frame original_frame(game, 0x20u);
    const float six = std::bit_cast<float>(0x40C00000u);
    const float scaled = hot::psp_mul(float_at(game, a0 + 8u), six);
    const u32 whole = truncated_word(scaled);
    const float fraction = scaled - static_cast<float>(static_cast<s32>(whole));
    func_08B53844(game, fraction);
    return whole;
}

// func_0889AB24(this, x, t): func_0889AA94(this's +0x0, x, t) when func_08899E34(this, x) holds.
GT_FUNCTION(0x0889AB24u, func_0889AB24, Void, (Game &game, u32 self, u32 x, float t)) {
    u32 answer = 0u;
    {
        Frame frame(game, 0x20u);
        answer = func_08899E34(game, self);
        if (answer == 0u) return;
    }
    func_0889AA94(game, word(game, self), x, t);
}

GT_FUNCTION(0x0889B074u, func_0889B074, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC2288u);
    return 0x08CC2288u;
}

GT_FUNCTION(0x0889B088u, func_0889B088, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC2288u);
}

GT_FUNCTION(0x0889B09Cu, func_0889B09C, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC22B0u);
    return 0x08CC22B0u;
}

// func_0889B5E8(holder) -> 1: the object it holds (+0x0) is prepared (func_0889B4A8, func_0889A100) and
// flagged ready (+0x70).
GT_FUNCTION(0x0889B5E8u, func_0889B5E8, Void, (Game &game, u32 holder)) {
    Frame frame(game, 0x10u);
    (void)func_0889B4A8(game, word(game, holder));
    (void)func_0889A100(game, word(game, holder));
    put8(game, word(game, holder) + 112u, 1u);
}

} // namespace gt::game
