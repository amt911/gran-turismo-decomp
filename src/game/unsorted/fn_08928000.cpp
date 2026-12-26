// Functions from 08928000 on, in address order.
#include "gt/functions/088D.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x089280BC: the frame base goes in a1 (addu in the jal delay slot) as the callee's output buffer; v0 = its answer.
GT_FUNCTION(0x089280BCu, func_089280BC, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    func_089279B4(game, a0, frame.at(0u));
}

// func_08AF43B4 with other constants:
GT_FUNCTION(0x089280D8u, func_089280D8, Void, (Game &game, u32 self, u32 source)) {
    put(game, self + 0x00002108u, word(game, source));
    const u32 middle = word(game, source + 4u);
    put(game, self + 0x0000210Cu, middle);
    const u32 last = word(game, source + 8u);
    put(game, self + 0x00002110u, last);
}

GT_FUNCTION(0x089280F4u, func_089280F4, Float, (Game &game, u32 a0)) {
    float answer_2 = 0.0f;
    u32 answer = 0u;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_089277B4(game, a0);
          answer = result;
      }
  }
    kept_f2 = float_at(game, answer + 0x90u);
    kept_f1 = float_at(game, 0x08C8A884u);
    answer_2 = static_cast<float>(static_cast<s32>(bits_of(kept_f2)));
    return answer_2 / kept_f1;
}

GT_FUNCTION(0x08928154u, func_08928154, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_089277B4(game, a0);
          answer = result;
      }
  }
    return float_at(game, answer + 0x98u);
}

GT_FUNCTION(0x08928174u, func_08928174, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    {
      Frame frame(game, 0x10u);
      {
          const u32 result = func_089277B4(game, a0);
          answer = result;
      }
  }
    return float_at(game, answer + 0x9Cu);
}

// Copy the three floats at source+0x20E4 into dest and return dest (f0 gets the first).
GT_FUNCTION(0x08928194u, func_08928194, Word, (Game &game, u32 dest, u32 source)) {
    const float x = float_at(game, source + 0x20E4u);
    const float y = float_at(game, source + 0x20E8u);
    const float z = float_at(game, source + 0x20ECu);
    put(game, dest + 4u, bits_of(y));
    put(game, dest, bits_of(x));
    put(game, dest + 8u, bits_of(z));
    return dest;
}

// 0x089281B8: copy the four floats at source + 0x20F4 to dest; f0 ends as the fourth, f1 as the third.
GT_FUNCTION(0x089281B8u, func_089281B8, Void, (Game &game, u32 dest, u32 a1)) {
    const u32 source = a1 + 0x20F4u;
    for (u32 i = 0; i < 0x10u; i += 4u) {
        const float value = float_at(game, source + i);
        if (i == 8u) ;
        put(game, dest + i, bits_of(value));
    }
}

// 0x08928880 (a0 = source, a1 = destination): copy a batch of fields (two words, one virtual's word, two floats and
// another word) from the a0 object into a1, through the 0x0892xxxx accessors.
GT_FUNCTION(0x08928880u, func_08928880, Void, (Game &game, u32 self, u32 destination)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_089277B4(game, self);
    const u32 object = handle;  // s1 = v0 of the first call, taken in the delay slot of the second jal
    func_08926AB8(game, handle, destination + 0x5Cu);
    put(game, destination + 0x6Cu, func_0892795C(game, self));
    put(game, destination + 0x70u, word(game, self + 0x1FB0u));
    put(game, destination + 0x74u, call_pointer(game, word(game, word(game, object) + 8u), {object}).v0);
    put(game, destination + 0x78u, func_089279E0(game, self));
    put_float(game, destination + 0x7Cu, func_089280F4(game, self));
    put_float(game, destination + 0x80u, func_08928794(game, self));
    put(game, destination + 0x84u, func_08927904(game, self));
}

// func_08928920(this, a, b, c): bytes +0x1FBC.. = a, b, c, +0x1FC0 = whether any is set, the state words cleared, then +0x1FDC's flag word of the
// func_089273D8(this) record = 0 when func_089273B4(this) is non-zero, else 1; byte +0x1FC6 = 1, byte +0x2105 = 0.
GT_FUNCTION(0x08928920u, func_08928920, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    const u32 a = a1 & 255u;
    const u32 b = a2 & 255u;
    const u32 c = a3 & 255u;
    put8(game, self + 8124u, a);
    put8(game, self + 8125u, b);
    put8(game, self + 8126u, c);
    put(game, self + 8128u, (a | b | c) == 0u ? 0u : 1u);
    put(game, self + 8136u, 0u);
    put8(game, self + 8140u, 0u);
    put8(game, self + 8141u, 0u);
    put8(game, self + 8268u, 0u);
    put(game, self + 8272u, 0u);
    put8(game, self + 8276u, 0u);
    put(game, self + 8604u, 0u);
    put(game, self + 8608u, 0u);
    Frame frame(game, 0x10u);
    const u32 result = func_089273B4(game, self);
    const u32 record = func_089273D8(game, self);
    put(game, record + 8u, result != 0u ? 0u : 1u);
    put8(game, self + 8134u, 1u);
    put8(game, self + 8453u, 0u);
}

// func_08928A80(self, a, b): refreshes a scene object. self[0x1FC4] = 0, func_08925D10(self + 0x1FD4), func_08927F9C(self, a), func_089277E8(self, a), func_089283AC(self, a); then for k = 0..11: c = func_0892778C(self, k); c is skipped when it is the object func_08927120(self) or when the virtual slot 0x34 of c answers other than 1 (the slot is only asked for objects that are not the one func_08927120 gave); otherwise func_08926AE0(func_0892778C(self, k), a, b, self[0x1FB0]). func_089282E0(self); self[0x1FC4] = (self[0x1FC5] | func_08927120(self)[0xC0]) != 0 and self[0x1FC5] = 0. By self[0x1FB8]: 0xA copies the four floats func_0891A9E0(sp + 0x1C, self + 0x1B20) gives (x, y, z, w order sp[0x1C], sp[0x20], sp[0x24], sp[0x28]) to self + 0x20E4 and the four of func_0891A8C4(sp + 0xC, self + 0x1B20) to self + 0x20F4; other values: i = func_089275A8(self) and, when i >= 0, the object o = func_088DCD90(a, i) (not null: the four floats at virtual slot 0x38 of o are copied to self + 0x20E4) and self + 0x20F4 = (0, 0, 0, 1.0f). func_08928880(self, self + 0x2058); when self[0x1FC4] is set self[0x215C] = func_08927128(self); (sx, sy, sz) = func_089279B4(self, sp + 0x2C); when self[0x2114] is 0 or the three floats differ from self[0x2118 .. 0x2120] they replace them and self[0x2114] = (byte) func_088DB56C(a, self + 0x2124, (sx, sy, sz)).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (mode == 0xAu) {`; `if (signed_of(index) >= 0) {`; `if (o != 0u) {`; `if (byte_u(rt, self + 0x2114u) != 0u && x == float_at(rt, self + 0x2118u) && y == float_at(rt, self + 0x2118u + 4u) && z == flo...`.
GT_FUNCTION(0x08928A80u, func_08928A80, Void, (Game &game, u32 self, u32 a, u32 b)) {
    Frame frame(game, 0x60u);
    put8(game, self + 0x1FC4u, 0u);
    func_08925D10(game, self + 0x1FD4u);
    func_08927F9C(game, self, a);
    func_089277E8(game, self, a);
    func_089283AC(game, self, a);
    for (u32 k = 0u; k != 0xCu; ++k) {
        const u32 object = func_0892778C(game, self, k);
        const u32 current = func_08927120(game, self);
        if (current != object) {
            if (call_pointer(game, word(game, word(game, object) + 0x34u), {object}).v0 != 1u) continue;
        }
        const u32 target = func_0892778C(game, self, k);
        func_08926AE0(game, target, a, b, word(game, self + 0x1FB0u));
    }
    func_089282E0(game, self);
    const u32 scene = func_08927120(game, self);
    const u32 lit = u8_at(game, scene + 0xC0u);
    const u32 pending = u8_at(game, self + 0x1FC5u);
    const u32 mode = word(game, self + 0x1FB8u);
    put8(game, self + 0x1FC5u, 0u);
    put8(game, self + 0x1FC4u, (pending | lit) != 0u ? 1u : 0u);
    if (mode == 0xAu) {
        const u32 origin = self + 0x1B20u;
        func_0891A9E0(game, frame.at(0x1Cu), origin);
        const u32 f2 = word(game, frame.at(0x20u)), f3 = word(game, frame.at(0x24u)), f1 = word(game, frame.at(0x28u)), f0 = word(game, frame.at(0x1Cu));
        put(game, self + 0x20E4u, f0);
        put(game, self + 0x20E4u + 0xCu, f1);
        put(game, self + 0x20E4u + 4u, f2);
        put(game, self + 0x20E4u + 8u, f3);
        func_0891A8C4(game, frame.at(0xCu), origin);
        const u32 g2 = word(game, frame.at(0x10u)), g3 = word(game, frame.at(0x14u)), g1 = word(game, frame.at(0x18u)), g0 = word(game, frame.at(0xCu));
        put(game, self + 0x20F4u, g0);
        put(game, self + 0x20F4u + 0xCu, g1);
        put(game, self + 0x20F4u + 4u, g2);
        put(game, self + 0x20F4u + 8u, g3);
    } else {
        const u32 index = func_089275A8(game, self);
        if (signed_of(index) >= 0) {
            const u32 o = func_088DCD90(game, a, index);
            if (o != 0u) {
                const u32 floats = call_pointer(game, word(game, word(game, o) + 0x38u), {o}).v0;
                put(game, self + 0x20E4u, word(game, floats));
                put(game, self + 0x20E4u + 4u, word(game, floats + 4u));
                put(game, self + 0x20E4u + 8u, word(game, floats + 8u));
                put(game, self + 0x20E4u + 0xCu, word(game, floats + 0xCu));
            }
            put(game, self + 0x20F4u, 0u);
            put_float(game, self + 0x20F4u + 0xCu, 1.0f);
            put(game, self + 0x20F4u + 4u, 0u);
            put(game, self + 0x20F4u + 8u, 0u);
        }
    }
    func_08928880(game, self, self + 0x2058u);
    if (u8_at(game, self + 0x1FC4u) != 0u) put(game, self + 0x215Cu, func_08927128(game));
    func_089279B4(game, self, frame.at(0x2Cu));
    const float x = float_at(game, frame.at(0x2Cu)), y = float_at(game, frame.at(0x30u)), z = float_at(game, frame.at(0x34u));
    put(game, frame.at(0u), word(game, frame.at(0x2Cu)));
    put(game, frame.at(4u), word(game, frame.at(0x30u)));
    put(game, frame.at(8u), word(game, frame.at(0x34u)));
    if (u8_at(game, self + 0x2114u) != 0u && x == float_at(game, self + 0x2118u) && y == float_at(game, self + 0x2118u + 4u) && z == float_at(game, self + 0x2118u + 8u)) return;
    put(game, self + 0x2118u, word(game, frame.at(0u)));
    put(game, self + 0x2118u + 8u, word(game, frame.at(8u)));
    put(game, self + 0x2118u + 4u, word(game, frame.at(4u)));
    const u32 found = func_088DB56C(game, a, self + 0x2124u, frame.at(0u));
    put8(game, self + 0x2114u, found);
}

// Runs 0x08927120 on the object (its result is the record), then 0x08928D44 on the object; the object's byte at +0x2107 picks the scale
// (9 times the first float, times 1/16 when set), and 0x08B4E360 runs on the object with the record's floats at +0x84 / +0x88 and 16/9 (or the scale).
// Returns the object.
GT_FUNCTION(0x08928D74u, func_08928D74, Void, (Game &game, u32 self, u32 object)) {
    float kept_f1 = 0.0f;
    Frame frame(game, 0x10u);
    const u32 record = func_08927120(game, object);
    const float answer = func_08928D44(game, object);
    const u32 flag = static_cast<u32>(u8_at(game, object + 0x2107u));
    kept_f1 = hot::psp_mul(answer, std::bit_cast<float>(0x41100000u));
    const float next_f0 = answer;
    const float next_f1 = std::bit_cast<float>(0x3FE38E39u);
    if (flag != 0u) {
        const float next_f0_2 = hot::psp_mul(kept_f1, std::bit_cast<float>(0x3D800000u));
        const float next_f3 = float_at(game, record + 0x88u);
        const float next_f2 = float_at(game, record + 0x84u);
        func_08B4E360(game, self, next_f0_2, next_f1, next_f2, next_f3);
    } else {
        const float next_f3_2 = float_at(game, record + 0x88u);
        const float next_f2_2 = float_at(game, record + 0x84u);
        const float next_f1_2 = std::bit_cast<float>(0x3FE38E39u);
        func_08B4E360(game, self, next_f0, next_f1_2, next_f2_2, next_f3_2);
    }
}

// func_08928E24(self): the constructor of a 0x21A0-byte scene object. Eight sub-objects get their own constructors in the order func_08924DB8(self), func_0891E0F8(self + 0x290), func_0891A088(self + 0x4E0), func_0891A484(self + 0x900), func_0891C4D8(self + 0xB00), func_0891C614(self + 0xD00), func_0891A088(self + 0xF00), func_08926D60(self + 0x1320) (word [0x1320] = 0x08CC5A28 after it), func_08926D60(self + 0x1520) ([0x1520] = 0x08CC59D0), func_08926D60(self + 0x1720) ([0x1720] = 0x08CC6020), func_08918F30(self + 0x1920), func_0891C428(self + 0x1B20), func_0891E220(self + 0x1D30), func_08925AF4(self + 0x1FD4), func_08925A90(self + 0x2010) ([0x2010] = 0x08CC5990, [0x2158] = -1, [0x2154] = 0), then [0x215C] = func_08927128() (a counter), the records at 0x2160 / 0x2174 (two small tables: [0x2160] = 0x08CC6200, [0x2164] = 0x08CC6288, [0x2168] = self, [0x216C] = 0x08CC62A0, [0x2170] = self, [0x2174] = 0x08CC5928, [0x2178] = self + 0x2160, [0x217C] = self + 0x2164), the pointers to the sub-objects at 0x1F70 .. 0x1FA4 and every other field of the object zeroed or set to its default (flags 1 / 3 / 2, the floats 11.0f and 50.0f at 0x20D4 / 0x20D8). v0 = 3.
// Branches the compared cases do not take: none (the coverage run of the fast gate ran every branch and region).
GT_FUNCTION(0x08928E24u, func_08928E24, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x40u);
    const u32 s7 = self + 0xD00u, s6 = self + 0x1320u, s5 = self + 0x1520u, s4 = self + 0x1720u, s3 = self + 0x1920u, s2 = self + 0x1B20u, s1 = self + 0x1D30u, s0 = self + 0xF00u;
    put(game, frame.at(0u), self + 0x290u);
    func_08924DB8(game, self);
    put(game, frame.at(4u), self + 0x4E0u);
    func_0891E0F8(game, word(game, frame.at(0u)));
    put(game, frame.at(8u), self + 0x900u);
    func_0891A088(game, word(game, frame.at(4u)));
    func_0891A484(game, word(game, frame.at(8u)));
    func_0891C4D8(game, self + 0xB00u);
    func_0891C614(game, s7);
    func_0891A088(game, s0);
    func_08926D60(game, s6);
    put(game, self + 0x1320u, 0x08CC5A28u);
    func_08926D60(game, s5);
    put(game, self + 0x1520u, 0x08CC59D0u);
    func_08926D60(game, s4);
    put(game, self + 0x1720u, 0x08CC6020u);
    func_08918F30(game, s3);
    func_0891C428(game, s2);
    func_0891E220(game, s1);
    func_08925AF4(game, self + 0x1FD4u);
    func_08925A90(game, self + 0x2010u);
    put(game, self + 0x2158u, 0xFFFFFFFFu);
    put(game, self + 0x2010u, 0x08CC5990u);
    put(game, self + 0x2154u, 0u);
    const u32 counter = func_08927128(game);
    const u32 a1 = self + 0x2160u;
    put(game, self + 0x215Cu, counter);
    put(game, a1 + 4u, 0x08CC6288u);
    put(game, self + 0x2160u, 0x08CC6200u);
    const u32 t1 = self + 0x2164u;
    const u32 a3 = self + 0x2174u;
    put(game, a1 + 8u, self);
    put(game, self + 0x216Cu, 0x08CC62A0u);
    put(game, self + 0x2170u, self);
    put(game, a3 + 8u, t1);
    put(game, a3 + 4u, a1);
    put(game, self + 0x2174u, 0x08CC5928u);
    put(game, self + 0x1F74u, word(game, frame.at(0u)));
    put(game, self + 0x1F78u, word(game, frame.at(8u)));
    put(game, self + 0x1F84u, s7);
    put(game, self + 0x1F7Cu, word(game, frame.at(4u)));
    put(game, self + 0x1F88u, s6);
    put(game, self + 0x1F8Cu, s5);
    put(game, self + 0x1F90u, s4);
    put(game, self + 0x1FA0u, s0);
    put(game, self + 0x1F94u, s3);
    put(game, self + 0x1F98u, s2);
    put(game, self + 0x1F9Cu, s1);
    put(game, self + 0x1F70u, self);
    put(game, self + 0x1F80u, s0);
    put(game, self + 0x1FA4u, self);
    put(game, self + 0x1FB4u, self);
    put(game, self + 0x1FB0u, 0u);
    put(game, self + 0x1FB8u, 0u);
    put8(game, self + 0x1FBCu, 0u);
    put8(game, self + 0x1FBDu, 0u);
    put8(game, self + 0x1FBEu, 0u);
    put(game, self + 0x1FC0u, 0u);
    put8(game, self + 0x1FC4u, 0u);
    put(game, self + 0x1FD0u, 2u);
    put8(game, self + 0x1FC5u, 0u);
    put8(game, self + 0x1FC6u, 0u);
    put8(game, self + 0x1FC7u, 1u);
    put8(game, self + 0x204Cu, 1u);
    put(game, self + 0x1FC8u, 0u);
    put8(game, self + 0x1FCCu, 0u);
    put8(game, self + 0x1FCDu, 0u);
    put8(game, self + 0x1FCEu, 1u);
    put8(game, self + 0x1FCFu, 0u);
    put(game, self + 0x2050u, 0u);
    put8(game, self + 0x2054u, 0u);
    put(game, self + 0x20B4u, 0u);
    const u32 t0 = self + 0x20B4u;
    put(game, t0 + 0xCu, 0u);
    put(game, t0 + 4u, 0u);
    put(game, t0 + 8u, 0u);
    const u32 a0 = self + 0x2058u;
    put_float(game, a0 + 0x7Cu, 11.0f);
    put_float(game, a0 + 0x80u, 50.0f);
    put(game, a0 + 0x84u, 3u);
    put(game, a0 + 0x88u, 0u);
    put(game, a0 + 0x6Cu, 0u);
    put(game, a0 + 0x70u, 0u);
    put(game, a0 + 0x74u, 0u);
    put(game, a0 + 0x78u, 0u);
    put8(game, self + 0x2104u, 0u);
    put8(game, self + 0x2105u, 0u);
    put8(game, self + 0x2106u, 0u);
    put8(game, self + 0x2107u, 0u);
    put8(game, self + 0x2114u, 0u);
    put(game, self + 0x2118u, 0u);
    const u32 t2 = self + 0x2118u;
    put(game, t2 + 8u, 0u);
    put(game, t2 + 4u, 0u);
    put8(game, self + 0x2180u, 0u);
    u32 t3 = self;
    for (u32 t4 = 0u; t4 != 2u; ++t4) {
        put(game, t3 + 0x2184u, 0u);
        put(game, t3 + 0x2188u, 0u);
        put(game, t3 + 0x218Cu, 0u);
        put(game, t3 + 0x2190u, 0u);
        t3 += 0x10u;
    }
    put(game, self + 0x2108u, 0u);
    put(game, self + 0x2110u, 0u);
    put(game, self + 0x210Cu, 0u);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08929104 (a0 = the object, "fp"): the big constructor. Runs the eighteen sub-initialisers, writes their vtable-like
// pointers, then fills the 0x1F70.. blocks: the member pointers of the five sub-objects, the flags, the two constants
// 11.0f / 50.0f of the block at +0x2058, and the two 16-byte zero records after +0x2184. v0 = 3 on exit (the `addiu
// v0, 3` before the writes); 2 is only the value stored at +0x1FD0. Frame 0x40.
GT_FUNCTION(0x08929104u, func_08929104, Word, (Game &game, u32 fp)) {
    Frame frame(game, 0x40u);
    const u32 a_290 = fp + 0x290u;

    func_08924DB8(game, fp);
    const u32 a_4e0 = fp + 0x4E0u;
    func_0891E0F8(game, a_290);
    const u32 a_900 = fp + 0x900u;
    func_0891A088(game, a_4e0);
    func_0891A484(game, a_900);
    func_0891C4D8(game, fp + 0xB00u);
    func_0891C614(game, fp + 0xD00u);
    func_0891A088(game, fp + 0xF00u);
    func_08926D60(game, fp + 0x1320u);
    put(game, fp + 0x1320u, 0x08CC5A28u);
    func_08926D60(game, fp + 0x1520u);
    put(game, fp + 0x1520u, 0x08CC59D0u);
    func_08926D60(game, fp + 0x1720u);
    put(game, fp + 0x1720u, 0x08CC6020u);
    func_08918F30(game, fp + 0x1920u);
    func_0891C428(game, fp + 0x1B20u);
    func_0891E220(game, fp + 0x1D30u);
    func_08925AF4(game, fp + 0x1FD4u);
    func_08925A90(game, fp + 0x2010u);
    put(game, fp + 0x2158u, 0xFFFFFFFFu);
    put(game, fp + 0x2010u, 0x08CC5990u);
    put(game, fp + 0x2154u, 0u);
    const u32 answer = func_08927128(game);
    put(game, fp + 0x215Cu, answer);

    put(game, fp + 0x2164u, 0x08CC6288u);
    put(game, fp + 0x2160u, 0x08CC6200u);
    put(game, fp + 0x2168u, fp);
    put(game, fp + 0x216Cu, 0x08CC62A0u);
    put(game, fp + 0x2170u, fp);
    put(game, fp + 0x217Cu, fp + 0x2164u);
    put(game, fp + 0x2178u, fp + 0x2160u);
    put(game, fp + 0x2174u, 0x08CC5928u);

    put(game, fp + 0x1F74u, a_290);
    put(game, fp + 0x1F78u, a_900);
    put(game, fp + 0x1F7Cu, a_4e0);
    put(game, fp + 0x1F84u, fp + 0xD00u);
    put(game, fp + 0x1F88u, fp + 0x1320u);
    put(game, fp + 0x1F8Cu, fp + 0x1520u);
    put(game, fp + 0x1F90u, fp + 0x1720u);
    put(game, fp + 0x1FA0u, fp + 0xF00u);
    put(game, fp + 0x1F94u, fp + 0x1920u);
    put(game, fp + 0x1F98u, fp + 0x1B20u);
    put(game, fp + 0x1F9Cu, fp + 0x1D30u);
    put(game, fp + 0x1F70u, fp);
    put(game, fp + 0x1F80u, fp + 0xF00u);
    put(game, fp + 0x1FA4u, fp);
    put(game, fp + 0x1FB4u, fp);
    put(game, fp + 0x1FB0u, 0u);
    put(game, fp + 0x1FB8u, 0u);
    put8(game, fp + 0x1FBCu, 0u);
    put8(game, fp + 0x1FBDu, 0u);
    put8(game, fp + 0x1FBEu, 0u);
    put(game, fp + 0x1FC0u, 0u);
    put8(game, fp + 0x1FC4u, 0u);
    put(game, fp + 0x1FD0u, 2u);
    put8(game, fp + 0x1FC5u, 0u);
    put8(game, fp + 0x1FC6u, 0u);
    put8(game, fp + 0x1FC7u, 1u);
    put8(game, fp + 0x204Cu, 1u);
    put(game, fp + 0x1FC8u, 0u);
    put8(game, fp + 0x1FCCu, 0u);
    put8(game, fp + 0x1FCDu, 0u);
    put8(game, fp + 0x1FCEu, 1u);
    put8(game, fp + 0x1FCFu, 0u);
    put(game, fp + 0x2050u, 0u);
    put8(game, fp + 0x2054u, 0u);
    put(game, fp + 0x20B4u, 0u);
    put(game, fp + 0x20C0u, 0u);
    put(game, fp + 0x20B8u, 0u);
    put(game, fp + 0x20BCu, 0u);

    const u32 block = fp + 0x2058u;
    put_float(game, block + 0x7Cu, 11.0f);
    put_float(game, block + 0x80u, 50.0f);
    put(game, block + 0x84u, 3u);
    put(game, block + 0x88u, 0u);
    put(game, block + 0x6Cu, 0u);
    put(game, block + 0x70u, 0u);
    put(game, block + 0x74u, 0u);
    put(game, block + 0x78u, 0u);

    put8(game, fp + 0x2104u, 0u);
    put8(game, fp + 0x2105u, 0u);
    put8(game, fp + 0x2106u, 0u);
    put8(game, fp + 0x2107u, 0u);
    put8(game, fp + 0x2114u, 0u);
    put(game, fp + 0x2118u, 0u);
    put(game, fp + 0x2120u, 0u);
    put(game, fp + 0x211Cu, 0u);
    put8(game, fp + 0x2180u, 0u);
    for (u32 base = fp; base != fp + 0x20u; base += 0x10u) {
        put(game, base + 0x2184u, 0u);
        put(game, base + 0x2188u, 0u);
        put(game, base + 0x218Cu, 0u);
        put(game, base + 0x2190u, 0u);
    }
    put(game, fp + 0x2108u, 0u);
    put(game, fp + 0x2110u, 0u);
    put(game, fp + 0x210Cu, 0u);

    return 3u;
}

// Zeroes the three words at a1.
GT_FUNCTION(0x089293E4u, func_089293E4, Void, (Game &game, u32, u32 out)) {
    put(game, out + 0x8u, 0u);
    put(game, out + 0x0u, 0u);
    put(game, out + 0x4u, 0u);
}

GT_FUNCTION(0x089293F4u, func_089293F4, Word, (Game &)) {
    return 0u;
}

// Field 0x215Cu of the object at +0x8.
GT_FUNCTION(0x089293FCu, func_089293FC, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    return word(game, object + 0x215Cu);
}

GT_FUNCTION(0x08929408u, func_08929408, Float, (Game &game, u32 self)) {
    return func_08928D44(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08929410u, func_08929410, Float, (Game &)) {
    return std::bit_cast<float>(0x3FE38E39u);
}

// Clears the two words of the second argument.
GT_FUNCTION(0x08929424u, func_08929424, Void, (Game &game, u32, u32 a1)) {
    put(game, a1 + 0x4u, 0x0u);
    put(game, a1, 0x0u);
}

GT_FUNCTION(0x08929430u, func_08929430, Float, (Game &game, u32 self)) {
    return func_089280F4(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08929438u, func_08929438, Float, (Game &game, u32 self)) {
    return func_08928124(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08929440u, func_08929440, Float, (Game &)) {
    return std::bit_cast<float>(0x3CBF258Cu);
}

GT_FUNCTION(0x08929454u, func_08929454, Float, (Game &game, u32 self)) {
    return func_08928154(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x0892945Cu, func_0892945C, Float, (Game &game, u32 self)) {
    return func_08928174(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08929464u, func_08929464, Float, (Game &game, u32 self)) {
    return func_08928794(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x0892946Cu, func_0892946C, Word, (Game &game, u32 self)) {
    // Merges a flag word from the object's source with two device checks into one button-like mask.
    Frame frame(game, 0x10u);
    const u32 flags = func_0892795C(game, word(game, self + 8u));
    const u32 device = word(game, self + 8u);
    const u32 high = (flags & 0x400u) != 0u ? 0x1000u : 0u;
    const u32 enabled = u8_at(game, device + 0x1FCEu);
    const u32 low = flags & 0x3FFu;
    const u32 extra = flags & 0x800u;
    const u32 extra_bit = extra != 0u ? 0x2000u : 0u;
    const u32 mask = (enabled != 0u ? 0x800u : 0u) | extra_bit | high | low;
    const u32 blocked = func_089277BC(game, device);
    const u32 ready = blocked != 0u ? 0u : 0x400u;
    const u32 top = (flags & 0x1000u) != 0u ? 0x4000u : 0u;
    return top | ready | mask;
}

// func_089294F8(this): the answer of func_089279E0(this[2]) is a small index; the jump table at 0x08C8A890 (read from the ELF) maps 0..5 to 0..5, anything
// else answers 0. v0 = the answer, v1 = the index.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an index of 6 or more (the `beqz` lands on the epilogue with v0 = 0 from its delay slot).
GT_FUNCTION(0x089294F8u, func_089294F8, Word, (Game &game, u32 a0)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        result = func_089279E0(game, word(game, a0 + 8u));
    }
    return result < 6u ? result : 0u;
}

GT_FUNCTION(0x0892956Cu, func_0892956C, Word, (Game &game, u32 self)) {
    return func_089275A8(game, word(game, self + 0x00000008u));
}

GT_FUNCTION(0x08929574u, func_08929574, Void, (Game &game, u32 self, u32 output)) {
    // Copies the object's scale to a vector: the uniform one when positive, else the three components.
    Frame frame(game, 0x10);
    const u32 found = func_089277B4(game, word(game, self + 0x8));
    const float uniform = float_at(game, found + 0xA4);
    if (0.0f < uniform) {
        put_float(game, output, uniform);
        put_float(game, output + 0x8, uniform);
        put_float(game, output + 0x4, uniform);
    } else {
        u32 source = word(game, self + 0x8);
        put(game, output, word(game, source + 0x2108));
        source = word(game, self + 0x8);
        put(game, output + 0x4, word(game, source + 0x210C));
        source = word(game, self + 0x8);
        put(game, output + 0x8, word(game, source + 0x2110));
    }
}

GT_FUNCTION(0x089295F0u, func_089295F0, Word, (Game &)) {
    return 0u;
}

// func_0887C9D0 with other constants:
GT_FUNCTION(0x089295F8u, func_089295F8, Float, (Game &)) {
    return 1.0f;
}

GT_FUNCTION(0x08929608u, func_08929608, Word, (Game &, u32 self)) {
    return self + 12u;
}

GT_FUNCTION(0x08929610u, func_08929610, Void, (Game &game, u32 self, u32 a1)) {
    func_089280D8(game, word(game, self + 0x00000008u), a1);
}

GT_FUNCTION(0x08929618u, func_08929618, Void, (Game &)) {
}

GT_FUNCTION(0x08929620u, func_08929620, Word, (Game &game, u32 self)) {
    const u32 inner = word(game, self + 4u);
    return u8_at(game, inner + 8468u);
}

// Whether both bits 0x18 of the flags are set.
GT_FUNCTION(0x0892962Cu, func_0892962C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return (word(game, object + 0x2134u) & 0x18u) == 0x18u ? 1u : 0u;
}

// Field 0x2130u of the object at +0x4.
GT_FUNCTION(0x08929644u, func_08929644, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x2130u);
}

// Field 0x2134u of the object at +0x4.
GT_FUNCTION(0x08929650u, func_08929650, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    return word(game, object + 0x2134u);
}

// func_088A02E4 with other constants:
GT_FUNCTION(0x0892965Cu, func_0892965C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x4u);
    const u32 flags = word(game, object + 0x2134u);
    return (flags >> 1u) & 0x1u;
}

// Tests the two mode bits.
GT_FUNCTION(0x0892966Cu, func_0892966C, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x4u);
    return (word(game, owner + 0x2134u) & 0x18u) == 0x8u ? 1u : 0u;
}

// Tests the two mode bits.
GT_FUNCTION(0x08929684u, func_08929684, Word, (Game &game, u32 a0)) {
    const u32 owner = word(game, a0 + 0x4u);
    return (word(game, owner + 0x2134u) & 0x18u) == 0x10u ? 1u : 0u;
}

GT_FUNCTION(0x0892969Cu, func_0892969C, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 record = func_089277B4(game, word(game, a0 + 0x8u));
    return float_at(game, record + 0x84u);
}

// func_089296BC / func_0892969C(this) -> the float at +0x88 / +0x84 of func_089277B4(this->ptr8).
GT_FUNCTION(0x089296BCu, func_089296BC, Float, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 record = func_089277B4(game, word(game, a0 + 0x8u));
    return float_at(game, record + 0x88u);
}

// func_089296DC(this) -> flags of the record func_089277B4 gives for +0x8: its +0xAC bits 14 (1), 13 (4),
// 8 (8), 9 (16) and 10 (32), and 2 unless its float +0xA4 is above 0.
GT_FUNCTION(0x089296DCu, func_089296DC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 bits = word(game, func_089277B4(game, word(game, self + 8u)) + 172u);
    u32 flags = (bits >> 14) & 1u;
    if ((bits & 0x2000u) != 0u) flags |= 4u;
    if ((bits & 0x100u) != 0u) flags |= 8u;
    if ((bits & 0x200u) != 0u) flags |= 16u;
    if ((bits & 0x400u) != 0u) flags |= 32u;
    const u32 record = func_089277B4(game, word(game, self + 8u));
    if (!(0.0f < float_at(game, record + 164u))) flags |= 2u;
    return flags;
}

// func_08929774(this, float out[4]): func_08927A0C(+0x8, &a), func_08B4F5E0(&b, &a), out = b.
GT_FUNCTION(0x08929774u, func_08929774, Void, (Game &game, u32 a0, u32 out)) {
    const u32 object = word(game, a0 + 0x8u);
    Frame frame(game, 0x60u);
    (void)func_08927A0C(game, object, frame.at(0x10u));
    func_08B4F5E0(game, frame.at(0u), frame.at(0x10u));
    for (u32 i = 0; i < 4u; ++i) put(game, out + 4u * i, word(game, frame.at(4u * i)));
}

// func_089297D8(this, vec3 *out): *out = the vector at +0x70 of func_089277B4(this->ptr8).
GT_FUNCTION(0x089297D8u, func_089297D8, Void, (Game &game, u32 a0, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 v = func_089277B4(game, word(game, a0 + 0x8u)) + 0x70u;
    for (u32 k = 0u; k < 3u; ++k) put(game, out + k * 4u, word(game, v + k * 4u));
}

GT_FUNCTION(0x0892981Cu, func_0892981C, Word, (Game &game, u32 a0, u32 destination)) {
    u32 result = 0u;
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    Frame frame(game, 0x20u);
    result = func_08928194(game, frame.at(0x0u), word(game, a0 + 8u));
    kept_f2 = float_at(game, frame.at(0x4u));
    kept_f1 = float_at(game, frame.at(0x8u));
    kept_f0 = float_at(game, frame.at(0x0u));
    put_float(game, destination + 4u, kept_f2);
    put_float(game, destination, kept_f0);
    put_float(game, destination + 8u, kept_f1);
    return result;
}

// func_08929864(this, vec3 *out): *out = func_089279B4(this->ptr8) (through a stack copy).
GT_FUNCTION(0x08929864u, func_08929864, Void, (Game &game, u32 a0, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 tmp = frame.at(0u);
    (void)func_089279B4(game, word(game, a0 + 0x8u), tmp);
    const u32 x = word(game, tmp), y = word(game, tmp + 4u), z = word(game, tmp + 8u);
    put(game, out + 0x4u, y);
    put(game, out, x);
    put(game, out + 0x8u, z);
}

GT_FUNCTION(0x089298C0u, func_089298C0, Void, (Game &game, u32 a0)) {
    func_089298A8(game, a0);
}

// func_0892991C with other constants:
GT_FUNCTION(0x089298C8u, func_089298C8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x20u, 0u);
        put(game, self + 0x24u, 0u);
        put(game, self + 0x28u, 0u);
        func_089298C0(game, self + 0x2Cu);
        put(game, self + 0x34u, 0u);
        put(game, self + 0x38u, 0u);
        func_0892B440(game, self);
    }
    func_089298A8(game, self + 0x2Cu);
}

GT_FUNCTION(0x0892991Cu, func_0892991C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x20u, 0u);
        put(game, self + 0x24u, 0u);
        put(game, self + 0x28u, 0u);
        func_089298C0(game, self + 0x2Cu);
        put(game, self + 0x34u, 0u);
        put(game, self + 0x38u, 0u);
        func_0892B440(game, self);
    }
    func_089298A8(game, self + 0x2Cu);
}

GT_FUNCTION(0x08929970u, func_08929970, Void, (Game &)) {
}

GT_FUNCTION(0x08929978u, func_08929978, Void, (Game &)) {
}

GT_FUNCTION(0x089299C0u, func_089299C0, Void, (Game &game, u32 a0)) {
    func_089298A8(game, a0);
}

GT_FUNCTION(0x089299C8u, func_089299C8, Float, (Game &game, u32 self)) {
    return float_at(game, self);
}

GT_FUNCTION(0x089299D0u, func_089299D0, Float, (Game &game, u32 self)) {
    return float_at(game, self + 4u);
}

// 0x089299D8: 0x08929DD0(a0) then the vtable 0x08CC62D0 at +0.
GT_FUNCTION(0x089299D8u, func_089299D8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08929DD0(game, self);
    put(game, self, 0x08CC62D0u);
    return 0x08CC62D0u;
}

GT_FUNCTION(0x08929A08u, func_08929A08, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08929DD0(game, self);
    put(game, self, 0x08CC62D0u);
}

GT_FUNCTION(0x08929A38u, func_08929A38, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC62D0u);
    return func_08929DE0(game, self);
}

GT_FUNCTION(0x08929A48u, func_08929A48, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CC62D0u);
    return func_08929DE0(game, self);
}

GT_FUNCTION(0x08929A58u, func_08929A58, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC62D0u);
    {
        Frame frame(game, 0x10u);
        func_08929DE0(game, self);
    }
    func_08B64654(game, self);
}

// func_08B79788 with other constants:
GT_FUNCTION(0x08929A8Cu, func_08929A8C, Word, (Game &)) {
    return 0x08CF28F0u;
}

GT_FUNCTION(0x08929A98u, func_08929A98, Word, (Game &)) {
    return 1u;
}

// Address of a static object when the second argument is 0, else null.
GT_FUNCTION(0x08929AA0u, func_08929AA0, Word, (Game &, u32, u32 a1)) {
    return a1 != 0u ? 0u : 0x08CF28DCu;
}

// func_08929AA0 with other constants:
GT_FUNCTION(0x08929AB8u, func_08929AB8, Word, (Game &, u32, u32 a1)) {
    return a1 != 0u ? 0u : 0x08CF28DCu;
}

GT_FUNCTION(0x08929AD0u, func_08929AD0, Word, (Game &)) {
    return 0x08CF28D8u;
}

// --- 0x08929ADC (348 bytes): the one-time registration (a0 = 1) or release (a0 = 0) of the shared objects at
// 0x08CF28D0..0x08CF28F0, gated on a1 = 0xFFFF; a0 and a1 are plain enums, everything it touches is a global.
GT_FUNCTION(0x08929ADCu, func_08929ADC, Void, (Game &game, u32 mode, u32 selector)) {
    Frame frame(game, 0x30u);
    if (mode == 1u) {
        if (selector != 0xFFFFu) {
            return;
        }
        func_0892A794(game, 0x08CF28F0u, 0x08C8A8A8u);
        func_0892A794(game, 0x08CF28E4u, 0x08C8A8A8u);
        func_08929C8C(game, 0x08CF28DCu, 0x08CF28E4u);
        func_08929A08(game, 0x08CF28D8u);
        func_08929EF8(game, 0x08CF28D0u, 0x08CA1AACu, 0x08CF28D8u);
        const u32 previous = word(game, 0x08D76A14u);
        put(game, 0x08D76A14u, 0x08CF28C8u);
        put(game, 0x08CF28C8u, previous);
        put(game, 0x08CF28C8u + 4u, 0x08CF28D0u);
          // the `lui v0, 1` the asm leaves v0 with on this exit
        return;
    }
    if (mode != 0u) {
        return;
    }
    if (selector != 0xFFFFu) {
        return;
    }
    func_08929F0C(game);
    func_08929A48(game, 0x08CF28D8u);
    call_pointer(game, word(game, word(game, 0x08CF28DCu)), {0x08CF28DCu});
    func_08BDD878(game, word(game, 0x08CF28E4u), word(game, 0x08CF28F0u - 8u));
    if (word(game, 0x08CF28E4u) != 0u) gt_libc_free(game, word(game, 0x08CF28E4u));
    func_08BDD878(game, word(game, 0x08CF28F0u), word(game, 0x08CF28F0u + 4u));
    const u32 block = word(game, 0x08CF28F0u);
    if (block != 0u) gt_libc_free(game, block);
}

GT_FUNCTION(0x08929C50u, func_08929C50, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC62F8u);
    put(game, a0 + 4u, 0u);
    return 0x08CC62F8u;
}

GT_FUNCTION(0x08929C64u, func_08929C64, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC62F8u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x08929C78u, func_08929C78, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC62F8u);
    return 0x08CC62F8u;
}

GT_FUNCTION(0x08929C8Cu, func_08929C8C, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 4u, a1);
    put(game, a0, 0x08CC62F8u);
}

GT_FUNCTION(0x08929CA0u, func_08929CA0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC62F8u);
    return 0x08CC62F8u;
}

GT_FUNCTION(0x08929CB0u, func_08929CB0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC62F8u);
    return 0x08CC62F8u;
}

GT_FUNCTION(0x08929CC0u, func_08929CC0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC62F8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08929CD0u, func_08929CD0, Word, (Game &game, u32 self, u32 name, u32 source, u32 record)) {
    // Initialises the record in a3, registers it and tells the listener; returns the record.
    Frame frame(game, 0x20u);
    func_08929980(game, record);
    const u32 registry = word(game, self + 4u);
    if (registry != 0u) {
        const u32 text = func_08B21894(game, source);
        const u32 hash = func_08B214D8(game, text, 0u);
        put(game, record + 0x20u, (hash & 0x1FFu) | word(game, record + 0x20u));
        const u32 found = func_0892A1A0(game, registry, name);
        if (found != 0u) call_pointer(game, word(game, word(game, self) + 0xCu), {self, found + 4u, source, record});
    }
    return record;
}

GT_FUNCTION(0x08929D88u, func_08929D88, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6318u);
}

GT_FUNCTION(0x08929DD0u, func_08929DD0, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6318u);
}

GT_FUNCTION(0x08929DE0u, func_08929DE0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6318u);
    return 0x08CC6318u;
}

GT_FUNCTION(0x08929DF0u, func_08929DF0, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CC6318u);
    return 0x08CC6318u;
}

GT_FUNCTION(0x08929E00u, func_08929E00, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CC6318u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08929E10u, func_08929E10, Word, (Game &)) {
    return 0x08CF2900u;
}

GT_FUNCTION(0x08929E1Cu, func_08929E1C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08929E24u, func_08929E24, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08929E2Cu, func_08929E2C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08929E34u, func_08929E34, Word, (Game &)) {
    return 0x08CF2910u;
}

GT_FUNCTION(0x08929E40u, func_08929E40, Word, (Game &)) {
    return 0x08CF2910u;
}

// The vtable slot 0x10 / 0x18 pair: when slot 0x10 answers non-zero that answer is the result; else the object is
// handed on to slot 0x18 (a tail call through the vtable, read after the first call).
GT_FUNCTION(0x08929E4Cu, func_08929E4C, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = call_pointer(game, word(game, word(game, self) + 0x10u), {self}).v0;
    }
    if (result != 0u) {
        low_word_before(game, result); return result;
    }
    return call_address(game, word(game, word(game, self) + 0x18u), {self}).v0;
}

// Same as above with slots 0x14 / 0x1C.
GT_FUNCTION(0x08929E9Cu, func_08929E9C, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = call_pointer(game, word(game, word(game, self) + 0x14u), {self}).v0;
    }
    if (result != 0u) {
        low_word_before(game, result); return result;
    }
    return call_address(game, word(game, word(game, self) + 0x1Cu), {self}).v0;
}

GT_FUNCTION(0x08929EECu, func_08929EEC, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

GT_FUNCTION(0x08929EF8u, func_08929EF8, Void, (Game &game, u32 self, u32 second, u32 first)) {
    put(game, self + 4u, first);
    put(game, self, second);
}

GT_FUNCTION(0x08929F04u, func_08929F04, Void, (Game &)) {
}

GT_FUNCTION(0x08929F0Cu, func_08929F0C, Void, (Game &)) {
}

// func_0892A07C(...) -> func_08929FD8(...), or the default at 0x08CF290C when it returns null.
GT_FUNCTION(0x0892A07Cu, func_0892A07C, Word, (Game &game, u32 a0)) {
    constexpr u32 kFallback290C = 0x08CF290Cu;
    Frame frame(game, 0x10u);
    const u32 found = func_08929FD8(game, a0);
    return found != 0u ? found : kFallback290C;
}

// func_0892A14C with other constants:
GT_FUNCTION(0x0892A0A4u, func_0892A0A4, Word, (Game &game, u32 a0, u32 key)) {
    const u32 end = word(game, a0 + 4u);
    u32 found = 0u;
    for (u32 entry = word(game, a0); entry != end; entry += 0x1Cu)
        if (word(game, entry) == key) {
            found = entry;
            break;
        }
    return found;
}

// func_0892A1A0 with other constants:
GT_FUNCTION(0x0892A0F8u, func_0892A0F8, Word, (Game &game, u32 a0, u32 key)) {
    const u32 end = word(game, a0 + 4u);
    u32 found = 0u;
    for (u32 entry = word(game, a0); entry != end; entry += 0x10u)
        if (u16_at(game, entry) == key) {
            found = entry;
            break;
        }
    return found;
}

GT_FUNCTION(0x0892A14Cu, func_0892A14C, Word, (Game &game, u32 a0, u32 key)) {
    const u32 end = word(game, a0 + 4u);
    u32 found = 0u;
    for (u32 entry = word(game, a0); entry != end; entry += 0x1Cu)
        if (word(game, entry) == key) {
            found = entry;
            break;
        }
    return found;
}

GT_FUNCTION(0x0892A1A0u, func_0892A1A0, Word, (Game &game, u32 a0, u32 key)) {
    const u32 end = word(game, a0 + 4u);
    u32 found = 0u;
    for (u32 entry = word(game, a0); entry != end; entry += 0x10u)
        if (u16_at(game, entry) == key) {
            found = entry;
            break;
        }
    return found;
}

// func_0892A794 with other constants:
GT_FUNCTION(0x0892A2B0u, func_0892A2B0, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A1F4(game, a0, a1);
}

// -------------------------------------------------------------------------------------------------------------------------
// -------------------------------------------------------------------------------------------------------------------------
// 0x0892A2C0 (a0 = a byte vector {begin, end}, a1 = a {count, source} pair): makes room for `count` two-byte records
// through 0x08BDDBA0 (append at begin + 2*count) when the vector has that many, else through 0x08BDE864 (grow by
// count - room, with a zero pair on the stack), then copies `count` two-byte records from the source to the vector's
// new begin. v0 = 0.
GT_FUNCTION(0x0892A2C0u, func_0892A2C0, Word, (Game &game, u32 self, u32 pair_value)) {
    const u32 begin = word(game, self);
    const u32 end = word(game, self + 4u);
    const u32 count = word(game, pair_value);
    const u32 room = static_cast<u32>(static_cast<s32>((end - begin)) >> 1);  // the record count the vector holds: (end - begin) >> 1
    Frame frame(game, 0x20u);
    put16(game, frame.at(0u), 0u);  // the filler record pair_value, stored in the `beqz` delay slot on both paths
    if (count < room) {
        func_08BDDBA0(game, self, begin + count * 2u, end);
    } else {
        func_08BDE864(game, self, end, count - room, frame.at(0u));
    }
    if (word(game, pair_value) != 0u) {
        u32 position = 0u;
        u32 written = 0u;
        do {
            written += 1u;
            const u32 from = word(game, pair_value + 4u) + position;
            const u32 to = word(game, self) + position;
            put8(game, to, u8_at(game, from));
            put8(game, to + 1u, u8_at(game, from + 1u));
            position += 2u;
        } while (written < word(game, pair_value));
    }
    return 0u;
}

// 0x0892A37C (a0 = target, a1 = source): *a0 = word(a1); 0x0892A1F4(a0 + 4, word(a1 + 4)); the word(a1 + 8) is read
// after that call and handed to the tail call 0x0892A2C0(a0 + 0x10, it).
GT_FUNCTION(0x0892A37Cu, func_0892A37C, Void, (Game &game, u32 self, u32 source)) {
    put(game, self, word(game, source));
    {
        Frame frame(game, 0x10u);
        func_0892A1F4(game, self + 4u, word(game, source + 4u));
    }
    func_0892A2C0(game, self + 0x10u, word(game, source + 8u));
}

GT_FUNCTION(0x0892A3C4u, func_0892A3C4, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A2C0(game, a0, a1);
}

GT_FUNCTION(0x0892A3D4u, func_0892A3D4, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A3E4u, func_0892A3E4, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A3F4u, func_0892A3F4, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A2C0(game, a0, a1);
}

GT_FUNCTION(0x0892A404u, func_0892A404, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A414u, func_0892A414, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

// 0x0892A58C (a0 = a destination record, a1 = a source record): the halfword at a1 + 0 goes to a0 + 0, then
// 0x0892A454(a0 + 4, *(a1 + 4)); v0 is the original a0 and v1 the halfword.
GT_FUNCTION(0x0892A58Cu, func_0892A58C, Word, (Game &game, u32 destination, u32 source)) {
    const u32 half = u16_at(game, source);
    put16(game, destination, static_cast<u16>(half));
    return func_0892A454(game, destination + 4u, word(game, source + 4u));
}

GT_FUNCTION(0x0892A5A4u, func_0892A5A4, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A454(game, a0, a1);
}

GT_FUNCTION(0x0892A5E4u, func_0892A5E4, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A1F4(game, a0, a1);
}

GT_FUNCTION(0x0892A5F4u, func_0892A5F4, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A604u, func_0892A604, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A68Cu, func_0892A68C, Void, (Game &game, u32 first)) {
    (void)first;
    put16(game, first, 0u);
    func_0892A604(game, first + 4u);
}

// 0892A698: sets up a range of 16-byte elements from a list header and calls the element helpers.
GT_FUNCTION(0x0892A698u, func_0892A698, Word, (Game &game, u32 self, u32 list)) {
    Frame frame(game, 0x40u);
    const u32 sp = frame.at(0u);
    const u32 s3 = sp + 4u;
    const u32 want = word(game, list);
    func_0892A68C(game, s3);
    const u32 begin = word(game, self);
    const u32 end = word(game, self + 4u);
    const u32 count = static_cast<u32>(static_cast<s32>(end - begin) >> 4);
    if (want < count) {
        func_08BDFA4C(game, self, begin + (want << 4), end);
    } else {
        func_08BDFB84(game, self, end, want - count, s3);
    }
    func_08BDD7D8(game, word(game, sp + 8u), word(game, sp + 0xCu));
    const u32 p8 = word(game, sp + 8u);
    if (p8 != 0u) gt_libc_free(game, p8);
    const u32 n = word(game, list);
    if (n != 0u) {
        u32 i = 0u;
        do {
            const u32 base = word(game, list + 4u);
            const u32 a2v = word(game, self);
            const u32 a1v = word(game, base + (i << 2));
            func_0892A58C(game, a2v + (i << 4), a1v);
            ++i;
        } while (i < word(game, list));
    }
    return 0u;
}

GT_FUNCTION(0x0892A794u, func_0892A794, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    func_0892A698(game, a0, a1);
}

// func_0892A68C with other constants:
GT_FUNCTION(0x0892A7A4u, func_0892A7A4, Void, (Game &game, u32 first)) {
    (void)first;
    put16(game, first, 0u);
    func_0892A604(game, first + 4u);
}

GT_FUNCTION(0x0892A7B0u, func_0892A7B0, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A454(game, a0, a1);
}

GT_FUNCTION(0x0892A7C0u, func_0892A7C0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A7D0u, func_0892A7D0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 8u, 0u);
    put(game, a0 + 0u, 0u);
    put(game, a0 + 4u, 0u);
}

GT_FUNCTION(0x0892A7E0u, func_0892A7E0, Word, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    return func_0892A698(game, a0, a1);
}

// Builds a descriptor on the stack and registers it for the object's id; returns the object.
GT_FUNCTION(0x0892A7F0u, func_0892A7F0, Word, (Game &game, u32, u32 owner, u32 source, u32 object)) {
    Frame frame(game, 0x200u);
    func_08929980(game, object);
    const u32 info = func_08B21894(game, source);
    const u32 bits = func_08B214D8(game, info, 0u);
    put(game, object + 0x20u, (bits & 0x1FFu) | word(game, object + 0x20u));
    const u32 scratch = frame.at(0xF0u);
    const u32 key = u16_at(game, source + 2u);
    func_08B20A78(game, scratch, source);
    const u32 descriptor = frame.at(0u);
    u32 from = scratch;
    u32 to = descriptor;
    const u32 limit = frame.at(0x1D0u);
    do {
        const u32 word0 = word(game, from);
        const u32 word1 = word(game, from + 4u);
        const u32 word2 = word(game, from + 8u);
        const u32 word3 = word(game, from + 0xCu);
        put(game, to, word0);
        put(game, to + 4u, word1);
        put(game, to + 8u, word2);
        put(game, to + 0xCu, word3);
        from += 0x10u;
        to += 0x10u;
    } while (from != limit);
    const u32 tail0 = word(game, from);
    const u32 tail1 = word(game, from + 4u);
    const u32 tail2 = word(game, from + 8u);
    put(game, to, tail0);
    put(game, to + 8u, tail2);
    put(game, to + 4u, tail1);
    put8(game, to + 0xCu, u8_at(game, from + 0xCu));
    func_0892A978(game, descriptor);
    const u32 entry = func_0892A14C(game, owner, key);
    if (entry != 0u) {
        const u32 name = func_08B21C64(game, descriptor);
        func_0892AD90(game, entry + 0x10u, name, object);
        func_0892B268(game, entry + 4u, frame.at(4u), object);
    }
    const u32 flags = u8_at(game, object + 7u);
    if ((flags & 6u) == 6u) put8(game, object + 7u, static_cast<u8>(flags & ~6u));
    return object;
}

// 0x0892A92C: round the signed value a0 to a multiple of 4 (adding 2 or -2 before the shift) and clamp it to
// [-0x2000, 0x2000].
GT_FUNCTION(0x0892A92Cu, func_0892A92C, Word, (Game &, s32 value)) {
    u32 rounded = static_cast<u32>(static_cast<s32>((static_cast<u32>(value < 0 ? value - 2 : value + 2))) >> 2u);
    if (static_cast<s32>(rounded) < -0x2000) rounded = 0xFFFFE000u;
    if (static_cast<s32>(rounded) >= 0x2000) rounded = 0x2000u;
    return rounded;
}

GT_FUNCTION(0x0892A978u, func_0892A978, Void, (Game &game, u32 a0)) {
    func_08B21C64(game, a0);
}

// Records a looked-up handle with its kind (kinds 2 and 3 only when the lookup succeeds).
GT_FUNCTION(0x0892A980u, func_0892A980, Void, (Game &game, u32 slot, u32 name, u32 kind)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_0892A92C(game, name);
    if (kind - 2u < 2u && handle == 0u) {
        return;
    }
    const u32 flags = u8_at(game, slot);
    put16(game, slot + 0x4u, static_cast<u16>(handle));
    put8(game, slot + 0x1u, static_cast<u8>(kind));
    put8(game, slot, static_cast<u8>(flags | 1u));
}

GT_FUNCTION(0x0892A9E4u, func_0892A9E4, Void, (Game &game, u32 self, u32 a1, u32 flags)) {
    Frame frame(game, 0x10u);
    const u32 handle = func_0892A958(game, a1);
    if (handle != 0u) {
        put16(game, self + 8u, handle);
        const u32 value = ((u8_at(game, self) | 2u) & ~0x60u) | flags;
        put8(game, self, value);
    }
}

GT_FUNCTION(0x0892AA38u, func_0892AA38, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 half = func_0892A958(game, a1);
        if (half != 0u) {
            const u32 flags = u8_at(game, self) | 0x4u;
            put16(game, self + 0xAu, half);
            put8(game, self, flags);
        }
    }
}

GT_FUNCTION(0x0892AA78u, func_0892AA78, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    const u32 force = a2 & 0xFFu;
    const u32 handle = func_0892A958(game, a1);
    if (force != 0u || handle != 0u) {
        put16(game, self + 0x10u, handle);
        const u32 value = u8_at(game, self + 0x14u) | 1u;
        put8(game, self + 0x14u, value);
    }
}

GT_FUNCTION(0x0892AACCu, func_0892AACC, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 half = func_0892A958(game, a1);
        if (half != 0u) {
            const u32 flags = u8_at(game, self) | 0x10u;
            put16(game, self + 0xEu, half);
            put8(game, self, flags);
        }
    }
}

GT_FUNCTION(0x0892AB0Cu, func_0892AB0C, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        const u32 half = func_0892A958(game, a1);
        if (half != 0u) {
            const u32 flags = u8_at(game, self) | 0x8u;
            put16(game, self + 0xCu, half);
            put8(game, self, flags);
        }
    }
}

GT_FUNCTION(0x0892AB4Cu, func_0892AB4C, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = u8_at(game, a0 + 0x14u);
    put8(game, a0 + 6u, a1);
    answer_2 = answer | (2u);
    put8(game, a0 + 0x14u, answer_2);
}

// Stores the second byte of the value at +0x12.
GT_FUNCTION(0x0892AB60u, func_0892AB60, Void, (Game &game, u32 a0, u32 a1)) {
    const s32 high = static_cast<s32>(a1) >> 8;
    put8(game, a0 + 0x12u, static_cast<u8>(high));
}

// func_0892AB60 with other constants:
GT_FUNCTION(0x0892AB6Cu, func_0892AB6C, Void, (Game &game, u32 a0, u32 a1)) {
    const s32 high = static_cast<s32>(a1) >> 8;
    put8(game, a0 + 0x13u, static_cast<u8>(high));
}

// 0x0892B180: walks the 16-bit records between the two words at a1 (+0 cursor, +4 end): each record's two bytes feed two
// calls; returns the end word.
GT_FUNCTION(0x0892B180u, func_0892B180, Word, (Game &game, u32 a0, u32 list, u32 a2, u32 a3)) {
    Frame frame(game, 0x20u);
    const u32 a1 = func_08B21894(game, a2);
    const u32 s3 = func_0892B0A0(game, list, a1);
    u32 cursor = word(game, list);
    if (cursor != word(game, list + 4u)) {
        do {
            const u32 b1 = u8_at(game, cursor + 1u);
            const u32 b0 = u8_at(game, cursor);
            const u32 res = func_08B21590(game, a2 + 4u, b1);
            func_0892AE14(game, s3, a0, a3, b0, res, 0u);
            cursor += 2u;
        } while (word(game, list + 4u) != cursor);
    }
    return word(game, list + 4u);
}

// 0x0892B268 (a0 = vector of byte pairs (begin, end), a1, a2 = parameters): stores 0.1f at (a2 + 0x2C) + 4; when a pair of type 0x10
// has a later pair with the same value class (0x0892B240) and a non-zero type, stores 0.5f there instead; then calls
// 0x0892AE14 once per pair with a block of (2, 0x20) on the frame, the pair's index (0x08B21590) looking up a halfword in one of two
// tables (type 1 reads the signed table negated, unless the halfword at a2 + 4 is set, which skips the call).
// v0 = a2 + 0x2C for an empty vector, else the end word read last.
GT_FUNCTION(0x0892B268u, func_0892B268, Void, (Game &game, u32 self, u32 source, u32 parameters)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x50u);
    const u32 extra = parameters + 0x2Cu;
    put(game, frame.at(0x10u), extra);
    put(game, frame.at(0x14u), source);
    put(game, extra + 4u, 0x3DCCCCCDu);
    u32 begin = word(game, self);
    u32 end = word(game, self + 4u);
    if (begin != end) {
        bool found = false;
        u32 outer = begin;
        do {
            if (u8_at(game, outer) == 0x10u) {
                const u32 kind = u8_at(game, outer + 1u);
                const s32 class_of_kind = static_cast<s32>(func_0892B240(game, kind));
                if (class_of_kind >= 0) {
                    u32 inner = begin;
                    do {
                        const u32 other_kind = u8_at(game, inner + 1u);
                        const u32 flag = u8_at(game, inner);
                        inner += 2u;
                        if (kind != other_kind) {
                            const s32 other_class = static_cast<s32>(func_0892B240(game, other_kind));
                            if (class_of_kind == other_class && flag != 0u) {
                                answer = word(game, frame.at(0x10u));   // re-read: a callee may have changed the slot
                                put(game, answer + 4u, 0x3F000000u);
                                begin = word(game, self);
                                end = word(game, self + 4u);
                                found = true;
                                break;
                            }
                        }
                    } while (inner != end);
                    if (found) break;
                }
            }
            outer += 2u;
        } while (outer != end);
    }
    if (begin == end) return;
    u32 cursor = begin;
    do {
        put(game, frame.at(0u), 2u);
        put(game, frame.at(4u), 0x20u);
        const u32 kind = u8_at(game, cursor + 1u);
        const u32 type = u8_at(game, cursor);
        const u32 index = func_08B21590(game, word(game, frame.at(0x14u)), kind);
        u32 amount = 0u;
        bool run = true;
        if (type != 1u) {
            amount = u16_at(game, 0x08CC6538u + index * 2u);
        } else if (s16_at(game, parameters + 4u) != 0) {
            run = false;
        } else {
            amount = 0u - static_cast<u32>(s16_at(game, 0x08CC6338u + index * 2u));
        }
        if (run) func_0892AE14(game, 0u, frame.at(0u), parameters, type, amount, 0u);
        cursor += 2u;
        answer_2 = word(game, self + 4u);
    } while (cursor != answer_2);
}

GT_FUNCTION(0x0892B410u, func_0892B410, Word, (Game &game, u32 a0, u32 a1)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, a0);
    put(game, a0, a1);
    answer_2 = ~answer & a1; result = answer_2;
    put(game, a0 + 4u, answer_2);
    return result;
}

GT_FUNCTION(0x0892B428u, func_0892B428, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 mask = 1u << (a1 & 31u);
    return (word(game, a0 + 4u) & mask) != 0u ? 1u : 0u;
}

// func_0892B440(state): clears a 32-byte input state (bytes, halves).
GT_FUNCTION(0x0892B440u, func_0892B440, Void, (Game &game, u32 state)) {
    for (const u32 at : {22u, 0u, 31u, 1u, 2u, 3u}) put8(game, state + at, 0u);
    put16(game, state + 4u, 0u);
    put8(game, state + 6u, 0u);
    put8(game, state + 7u, 0u);
    for (u32 at = 8u; at <= 16u; at += 2u) put16(game, state + at, 0u);
    for (u32 at = 18u; at <= 21u; ++at) put8(game, state + at, 0u);
    for (u32 at = 23u; at <= 30u; ++at) put8(game, state + at, 0u);
}

// func_0892B4B0(dst, src) -> dst, after copying 32 bytes (words when both are aligned, halfwords else).
GT_FUNCTION(0x0892B4B0u, func_0892B4B0, Void, (Game &game, u32 dst, u32 src)) {
    if (((src | dst) & 3u) == 0u) {
        for (u32 i = 0; i < 32u; i += 4u) put(game, dst + i, word(game, src + i));
    } else {
        for (u32 i = 0; i < 32u; i += 2u) put16(game, dst + i, u16_at(game, src + i));
    }
}

// func_0892B538(a, b) -> whether the 32 bytes at a and b are equal (func_08B36170(a, b, 32) == 0).
GT_FUNCTION(0x0892B538u, func_0892B538, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    return gt_libc_memcmp(game, a0, a1, 32u) == 0u ? 1u : 0u;
}

// 0x0892B558 (a0 = a record): clears the frame bytes +0x16..+0x1F and +3, has 0x08948B54(sp) fill the frame, then copies the
// eight bytes at sp + 0x16 to the record's +0x16, the frame bytes +0x1E and +0x1F to +0x1E and +0x1F and the frame byte +3 to
// +3; v0 ends at the record + 0x16.
GT_FUNCTION(0x0892B558u, func_0892B558, Void, (Game &game, u32 record, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    for (u32 offset = 0x16u; offset <= 0x1Fu; ++offset) put8(game, frame.at(offset), 0u);
    put8(game, frame.at(3u), 0u);
    func_08948B54(game, frame.at(0u), a1, a2);
    const u32 data = frame.at(0x16u);
    const u32 first = u8_at(game, data) | (u8_at(game, data + 1u) << 8) | (u8_at(game, data + 2u) << 16) | (u8_at(game, data + 3u) << 24);
    const u32 second =
        u8_at(game, data + 4u) | (u8_at(game, data + 5u) << 8) | (u8_at(game, data + 6u) << 16) | (u8_at(game, data + 7u) << 24);
    const u32 flag = u8_at(game, frame.at(3u));
    const u32 second_last = u8_at(game, frame.at(0x1Eu));
    const u32 last = u8_at(game, frame.at(0x1Fu));
    put8(game, record + 0x16u, first);
    put8(game, record + 0x17u, first >> 8);
    put8(game, record + 0x18u, first >> 16);
    put8(game, record + 0x19u, first >> 24);
    put8(game, record + 0x1Au, second);
    put8(game, record + 0x1Bu, second >> 8);
    put8(game, record + 0x1Cu, second >> 16);
    put8(game, record + 0x1Du, second >> 24);
    put8(game, record + 3u, flag);
    put8(game, record + 0x1Fu, last);
    put8(game, record + 0x1Eu, second_last);
}

// func_0892B5F4(source, dest): copies a 32-byte record.
GT_FUNCTION(0x0892B5F4u, func_0892B5F4, Void, (Game &game, u32 source, u32 dest)) {
    for (u32 i = 0; i < 32u; ++i) put8(game, dest + i, static_cast<u8>(u8_at(game, source + i)));
}

// func_0892B6B0(dst, src): copies the 12-byte record (bit 0 of the first byte only) and unpacks bits
// 1..5 of its first halfword into byte 12.
GT_FUNCTION(0x0892B6B0u, func_0892B6B0, Void, (Game &game, u32 dst, u32 src)) {
    u32 answer = 0u;
    put8(game, dst, u8_at(game, src) & 1u);
    put8(game, dst + 1u, u8_at(game, src + 1u));
    put16(game, dst + 2u, u16_at(game, src + 2u));
    put16(game, dst + 4u, u16_at(game, src + 4u));
    for (u32 i = 6u; i < 12u; ++i) put8(game, dst + i, u8_at(game, src + i));
    answer = (u16_at(game, src) >> 1) & 0x1Fu;
    put8(game, dst + 12u, static_cast<u8>(answer));
}

GT_FUNCTION(0x0892B714u, func_0892B714, Word, (Game &game, u32 a0)) {
    return func_08B20CAC(game, a0);
}

GT_FUNCTION(0x0892B71Cu, func_0892B71C, Word, (Game &game, u32 a0)) {
    return func_08B20CAC(game, a0);
}

// 0x0892B724: initializes self — stores a1 at +8 and +0x10, a2 at +0xC, and clears +0, +4 and +0x14..+0x17.
GT_FUNCTION(0x0892B724u, func_0892B724, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put(game, self + 0xCu, a2);
    put(game, self + 0x10u, a1);
    put8(game, self + 0x17u, 0u);
    put8(game, self + 4u, 0u);
    put(game, self + 8u, a1);
    put(game, self, 0u);
    put8(game, self + 0x14u, 0u);
    put8(game, self + 0x15u, 0u);
    put8(game, self + 0x16u, 0u);
}

GT_FUNCTION(0x0892B74Cu, func_0892B74C, Void, (Game &game, u32 first)) {
    (void)first;
    func_0892B724(game, first, 1u, 7u);
}

GT_FUNCTION(0x0892B758u, func_0892B758, Void, (Game &game, u32 a0)) {
    func_0892B74C(game, a0);
}

GT_FUNCTION(0x0892B760u, func_0892B760, Void, (Game &game, u32 a0)) {
    func_0892B74C(game, a0);
}

GT_FUNCTION(0x0892B768u, func_0892B768, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 4u);
}

GT_FUNCTION(0x0892B770u, func_0892B770, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 4u, value);
}

GT_FUNCTION(0x0892B7D0u, func_0892B7D0, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    answer = u8_at(game, self + 4u) ^ 1u;
    put8(game, self + 4u, answer);
}

GT_FUNCTION(0x0892B7E0u, func_0892B7E0, Word, (Game &game, u32 self)) {
    return word(game, self + 16u);
}

GT_FUNCTION(0x0892B8F0u, func_0892B8F0, Word, (Game &game, u32 a0)) {
    const u32 value = u8_at(game, a0 + 0x08CF2948u);
    return false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

GT_FUNCTION(0x0892B904u, func_0892B904, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a0 + 0x08CF2948u, a1);
}

GT_FUNCTION(0x0892B918u, func_0892B918, Word, (Game &game, u32 a0)) {
    const u32 value = u8_at(game, a0 + 0x08CDDDA4u);
    return true ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

GT_FUNCTION(0x0892B92Cu, func_0892B92C, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a0 + 0x08CDDDA4u, a1);
}

GT_FUNCTION(0x0892B940u, func_0892B940, Word, (Game &game, u32 a0)) {
    const u32 value = u8_at(game, a0 + 0x08CDDD9Cu);
    return false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(value))) : value;
}

GT_FUNCTION(0x0892B954u, func_0892B954, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a0 + 0x08CDDD9Cu, a1);
}

GT_FUNCTION(0x0892B968u, func_0892B968, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x260u) + 0x90u;
}

// 0x0892B9DC (a0 = object, a1 = an argument): 0x08B2235C(a1, a0); the object at +0x2C, when there is one, takes the
// virtual at +0xC with (it, word(a0 + 0x260) + 0x40); last, the word at +0x260 of a0 becomes zero (v0 = it).
GT_FUNCTION(0x0892B9DCu, func_0892B9DC, Void, (Game &game, u32 self, u32 argument_value)) {
    Frame frame(game, 0x10u);
    func_08B2235C(game, argument_value, self);
    const u32 object = word(game, self + 0x2Cu);
    if (object != 0u) call_pointer(game, word(game, word(game, object) + 0xCu), {object, word(game, self + 0x260u) + 0x40u});
    const u32 slot = word(game, self + 0x260u);
    put(game, slot, 0u);
}

// func_0892BAA8(this, other, a, b): func_0892BA30(this, a, b), func_08B221B4(other, this), func_0892B74C(the object
// +0x260 + 0x78), then +0x90 = +0x94 = 0 on that object.
GT_FUNCTION(0x0892BAA8u, func_0892BAA8, Void, (Game &game, u32 self, u32 other, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    (void)func_0892BA30(game, self, a2, a3);
    (void)func_08B221B4(game, other, self);
    (void)func_0892B74C(game, word(game, self + 608u) + 120u);
    const u32 object = word(game, self + 608u);
    put(game, object + 144u, 0u);
    put(game, object + 148u, 0u);
}

GT_FUNCTION(0x0892BB04u, func_0892BB04, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 608u);
    return word(game, kept_v1 + 152u);
}

GT_FUNCTION(0x0892BB10u, func_0892BB10, Word, (Game &game, u32 self)) {
    return word(game, self + 608u) + 4u;
}

// func_0892BB1C(this, x): the virtual +0x10 of the object behind +0x260 (object, the halfword at +0x2 of
// +0x60, x, &its +0x5C), then +0x6C = that +0x5C.
GT_FUNCTION(0x0892BB1Cu, func_0892BB1C, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    const u32 holder = word(game, self + 0x260u);
    const u32 object = word(game, holder);
    if (object == 0u) return;
    {
        Frame frame(game, 0x10u);
        (void)call_address(game, word(game, word(game, object) + 0x10u), {object, u16_at(game, word(game, self + 0x60u) + 0x2u), a1, holder + 0x5Cu});
    }
    answer = word(game, self + 0x260u) + 0x5Cu;
    put(game, self + 0x6Cu, answer);
}

GT_FUNCTION(0x0892BB78u, func_0892BB78, Word, (Game &game, u32 self)) {
    return word(game, self + 608u) + static_cast<std::uint32_t>(120);
}

GT_FUNCTION(0x0892BB84u, func_0892BB84, Word, (Game &game, u32 self)) {
    return word(game, self + 608u) + static_cast<std::uint32_t>(120);
}

GT_FUNCTION(0x0892BB90u, func_0892BB90, Word, (Game &game, u32 self)) {
    return word(game, self + 608u) + static_cast<std::uint32_t>(144);
}

// func_0892BCC0(this): func_08B22694(this); s = this[0x98]; its first word is an object that, when set, has its virtual slot 2 run as (object, 1, this[0x18],
// s + 4); then func_0892B7E8(this[0x98] + 0x78, s + 4, s + 4) and the tail call func_0892B410(this[0x98] + 0x90, (s + 4)[0xE]). A null object leaves v0 = 0.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): a null object (the `beqz` lands on the epilogue with v0 = 0; its delay slot only sets a0).
GT_FUNCTION(0x0892BCC0u, func_0892BCC0, Word, (Game &game, u32 self)) {
    u32 tail_first, tail_second;
    {
        Frame frame(game, 0x10u);
        func_08B22694(game, self);
        const u32 state = word(game, self + 0x260u);
        const u32 block = state + 4u;
        const u32 object = word(game, state);
        if (object == 0u) {
            low_word_before(game, 0u); return 0u;
        }
        const u32 slot = word(game, word(game, object) + 8u);
        call_pointer(game, slot, {object, 1u, word(game, self + 0x60u), block});
        func_0892B7E8(game, word(game, self + 0x260u) + 0x78u, block, block);
        tail_first = word(game, self + 0x260u) + 0x90u;
        tail_second = word(game, block + 0x38u);
    }
    return func_0892B410(game, tail_first, tail_second);
}

// func_0892BF64 with other constants:
GT_FUNCTION(0x0892BF4Cu, func_0892BF4C, Void, (Game &game, u32 self)) {
    put(game, self + 0x10u, 0u);
    put8(game, self, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
}

// func_0892BF64(this): clears the byte at +0x0 and the words at +0x4..+0x10.
GT_FUNCTION(0x0892BF64u, func_0892BF64, Void, (Game &game, u32 self)) {
    put(game, self + 0x10u, 0u);
    put8(game, self, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
}

} // namespace gt::game
