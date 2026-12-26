// Functions from 08AD4000 on, in address order.
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08AE.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/vfpu.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_08A009BC with other constants:
GT_FUNCTION(0x08AD4004u, func_08AD4004, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x4u) | 0x8000u;
    put(game, a0 + 0x4u, flags);
    return flags;
}

GT_FUNCTION(0x08AD4014u, func_08AD4014, Word, (Game &game, u32 a0)) {
    return func_08AD4004(game, a0);
}

// func_08AD401C(this, a, b): byte +0x4 = b with the second byte of that word cleared, +0x14 = a, +0x1C = 0, the half
// +0x6 = 0xEFFF, +0x8 = +0xC = +0x10 = +0x18 = 0.
GT_FUNCTION(0x08AD401Cu, func_08AD401C, Void, (Game &game, u32 self, u32 a1, u32 a2)) {
    put8(game, self + 4u, a2 & 255u);
    const u32 head = word(game, self + 4u);
    put(game, self + 20u, a1);
    put(game, self + 4u, head & ~0xFF00u);
    put(game, self + 28u, 0u);
    put16(game, self + 6u, 0xEFFFu);
    put(game, self + 8u, 0u);
    put(game, self + 12u, 0u);
    put(game, self + 16u, 0u);
    put(game, self + 24u, 0u);
}

// func_08895F44 with other constants:
GT_FUNCTION(0x08AD406Cu, func_08AD406C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 value = word(game, a0 + 0x14u);
    return value == a1 ? 1u : 0u;
}

// func_08AD408C with other constants:
GT_FUNCTION(0x08AD407Cu, func_08AD407C, Word, (Game &game, u32 a0)) {
    constexpr u32 kVtable6D38 = 0x08CD6D38u;
    put(game, a0, kVtable6D38);
    return kVtable6D38;
}

// Constructors: func_08AD408C (vtable), func_08AB94C4 (vtable, cleared fields), func_089FB918 (the base
// constructor func_08A0D658, then vtables at +0x38 and +0x0).
GT_FUNCTION(0x08AD408Cu, func_08AD408C, Void, (Game &game, u32 a0)) {
    constexpr u32 kVtable6D38 = 0x08CD6D38u;
    put(game, a0, kVtable6D38);
}

GT_FUNCTION(0x08AD409Cu, func_08AD409C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6D70u);
    return 0x08CD6D70u;
}

GT_FUNCTION(0x08AD40ACu, func_08AD40AC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6D70u);
    return 0x08CD6D70u;
}

// func_08AD40BC(this): func_08AD43C0(this), vtable 0x08CD6DA8, +0x68 = -1, +0x70 = +0x64 = +0x6C = 0.
GT_FUNCTION(0x08AD40BCu, func_08AD40BC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AD43C0(game, self);
    }
    put(game, self, 0x08CD6DA8u);
    put(game, self + 104u, 0xFFFFFFFFu);
    put(game, self + 112u, 0u);
    put(game, self + 100u, 0u);
    put(game, self + 108u, 0u);
}

// 0x08AD4100: base constructor, vtable at +0, -1 at +0x68, zero at +0x70/+0x64/+0x6C; v0 = the vtable.
GT_FUNCTION(0x08AD4100u, func_08AD4100, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AD43C0(game, self);
    put(game, self, 0x08CD6DA8u);
    put(game, self + 0x68u, 0xFFFFFFFFu);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x64u, 0u);
    put(game, self + 0x6Cu, 0u);
    return 0x08CD6DA8u;
}

GT_FUNCTION(0x08AD4144u, func_08AD4144, Void, (Game &)) {
}

// 0x08AD414C: the same shape with vtable 0x08CD6DA8 and base destructor 0x08AD4430.
GT_FUNCTION(0x08AD414Cu, func_08AD414C, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6DA8u);
    func_08AD4430(game, a0);
}

GT_FUNCTION(0x08AD415Cu, func_08AD415C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6DA8u);
    func_08AD4430(game, self);
}

GT_FUNCTION(0x08AD416Cu, func_08AD416C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6DA8u);
    {
        Frame frame(game, 0x10u);
        func_08AD4430(game, self);
    }
    func_08B64654(game, self);
}

// Resets the three words at +0x68.
GT_FUNCTION(0x08AD41A0u, func_08AD41A0, Word, (Game &game, u32 self)) {
    put(game, self + 0x68u, 0xFFFFFFFFu);
    put(game, self + 0x70u, 0u);
    put(game, self + 0x6Cu, 0u);
    return 0xFFFFFFFFu;
}

// func_08AD41B4(self; f12 = dt): a timed state. s = self[0x64] (a record {halfword type, halfword percent, halfword next}): s == 0 or func_08B1A844(self) != 0 ends with the tail call of the virtual slot 0 of self's vtable (self). Otherwise t = self[0x70] + dt is stored back; length = (float)s[2] / 100.0f and the fraction f = length == 0 ? 0 : t / length, clamped to 1.0f (a2 = 1 when f >= 1.0f, else 0).
// By the type s[0] (0 .. 5; the jump table at 0x08C907E0): 1: self[0x68] = s[2] and the reset below; 2: self[0x6C] = f; 3: self[0x6C] = 1.0f; 4: self[0x6C] = 1.0f - f; 5: self[0x6C] = 0; 0 and other: nothing. The reset (types 1 and any with a2 = 1): self[0x70] = 0 and self[0x64] = (s[4] == 0 ? 0 : s + 4), the next record.
// v0 is what the asm leaves: the table slot address (0x08C907E0 + 4 * type) for types 0 .. 5, type * 4 above, the new self[0x64] after a reset.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08AD41B4u, func_08AD41B4, Word, (Game &game, u32 self, u32, u32, float dt)) {
    u32 result = 0u;
    const Frame original_frame(game, 0x20u);
    const u32 record = word(game, self + 0x64u);
    if (record == 0u || func_08B1A844(game) != 0u) {
        return call_address(game, word(game, word(game, self) + 0u), {self}).v0;
    }
    const float elapsed = float_at(game, self + 0x70u) + dt;
    put_float(game, self + 0x70u, elapsed);
    const u32 a1 = u16_at(game, record + 2u);
    const float length = static_cast<float>(signed_of(a1)) / std::bit_cast<float>(0x42C80000u);
    float f = 0.0f;
    if (!(length == 0.0f)) f = elapsed / length;
    bool done;
    if (std::bit_cast<float>(0x3F800000u) <= f) {
        done = true;
        f = 1.0f;
    } else {
        done = false;
    }
    const u32 type = u16_at(game, record);
    u32 v0 = type << 2u;
    bool reset = done;
    if (type < 6u) {
        v0 = 0x08C907E0u + 4u * type;
        switch (type) {
        case 1:
            put(game, self + 0x68u, a1);
            reset = true;
            break;
        case 2:
            put_float(game, self + 0x6Cu, f);
            break;
        case 3:
            put_float(game, self + 0x6Cu, 1.0f);
            break;
        case 4:
            put_float(game, self + 0x6Cu, 1.0f - f);
            break;
        case 5:
            put(game, self + 0x6Cu, 0u);
            break;
        default:
            break;
        }
    }
    result = v0;
    if (reset) {
        put(game, self + 0x70u, 0u);
        v0 = record + 4u;
        if (u16_at(game, record + 4u) == 0u) v0 = 0u;
        result = v0;
        put(game, self + 0x64u, v0);
    }
    return result;
}

GT_FUNCTION(0x08AD4304u, func_08AD4304, Void, (Game &)) {
}

// Keeps the pair's second word, hands the first to virtual +0x68 and finishes with virtual +0x58.
GT_FUNCTION(0x08AD4344u, func_08AD4344, Word, (Game &game, u32 self, u32 pair_value)) {
    u32 last = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 second = word(game, pair_value + 0x4u);
        const u32 table = word(game, self);
        put(game, self + 0x64u, second);
        const u32 method = word(game, table + 0x68u);
        call_pointer(game, method, {self, word(game, pair_value + 0x0u), method});
        const u32 vtable = word(game, self);
        low_word_before(game, vtable); low_word_before(game, vtable);
        last = word(game, vtable + 0x58u);
    }
    return call_address(game, last, {self}).v0;
}

// Calls 08AD023C on self, then sets self's vtable to 08CD6E20 and stores self at the global 08D404DC.
GT_FUNCTION(0x08AD43C0u, func_08AD43C0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08AD023C(game, self);
    }
    const u32 vtable = 0x08CD6E20u;
    put(game, self, vtable);
    put(game, 0x08D404DCu, self);
}

// 0x08AD43F8: base 0x08AD023C(this), vtable at this, the singleton slot at 0x08D404DC holds this; v0 = vtable.
GT_FUNCTION(0x08AD43F8u, func_08AD43F8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AD023C(game, self);
    put(game, self, 0x08CD6E20u);
    put(game, 0x08D404DCu, self);
    return 0x08CD6E20u;
}

GT_FUNCTION(0x08AD4430u, func_08AD4430, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6E20u);
    put(game, 0x08D404DCu, 0u);
    func_08ACFFC4(game, a0);
}

// func_08ABCF2C with other constants:
GT_FUNCTION(0x08AD4448u, func_08AD4448, Void, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6E20u);
    put(game, 0x08D404DCu, 0u);
    func_08ACFFC4(game, a0);
}

// func_08ABCF5C with other constants:
GT_FUNCTION(0x08AD4460u, func_08AD4460, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD6E20u);
        put(game, 0x08D404DCu, 0u);
        func_08ACFFC4(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AD449Cu, func_08AD449C, Void, (Game &)) {
}

GT_FUNCTION(0x08AD44A4u, func_08AD44A4, Void, (Game &)) {
}

GT_FUNCTION(0x08AD44ACu, func_08AD44AC, Void, (Game &)) {
}

// func_08AD454C(this): the 4 x 16 bytes from +0x9C cleared, func_08B36018(this, 0, 128), then +0x80 = 0x08AD45EC, +0xDC = 0, bytes
// +0x85 and +0x84 = 0, +0xE4 = +0xE0 = 0.
GT_FUNCTION(0x08AD454Cu, func_08AD454C, Void, (Game &game, u32 self)) {
    for (u32 offset = 0u; offset < 64u; offset += 4u) put(game, self + 156u + offset, 0u);
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_memset(game, self, 0u, 128u);
    }
    put(game, self + 220u, 0u);
    put(game, self + 128u, 0x08AD45ECu);
    put8(game, self + 133u, 0u);
    put(game, self + 228u, 0u);
    put(game, self + 224u, 0u);
    put8(game, self + 132u, 0u);
}

GT_FUNCTION(0x08AD45ECu, func_08AD45EC, Void, (Game &)) {
}

GT_FUNCTION(0x08AD45F4u, func_08AD45F4, Void, (Game &game, u32 self, u32 first, u32 second)) {
    constexpr u32 kAnimationTable = 0x08C907F8u;
    Frame frame(game, 0x50u);
    const u32 record = self + 0x9Cu + (static_cast<u32>(u8_at(game, self + 0x85u)) << 4);
    const u32 flags = u8_at(game, self + 0x84u);
    u32 mode = word(game, record) != 1u ? 0u : 2u;
    mode |= flags;
    if (static_cast<s32>(mode) >= 4) mode = 0u;
    mode <<= 2;
    for (u32 offset = 0u; offset <= 0x30u; offset += 4u) put(game, self + offset, 0u);
    const s32 steps = static_cast<s32>(word(game, record + 4u));
    const float angle = static_cast<float>(steps) * std::bit_cast<float>(0x40C90FDBu);
    const float scaled = angle * std::bit_cast<float>(0x37BE37C6u);
    const float squared = scaled * scaled;
    const float negative_half = scaled * -0.5f;
    const float half = scaled * 0.5f;
    const float root = std::sqrt(squared + 4.0f);
    const float cubic = scaled * half;
    const float turned = (cubic + negative_half * root) + 1.0f;
    put_float(game, self + 0x34u, turned);
    put_float(game, frame.at(0x14u), std::bit_cast<float>(0x39156593u));
    put_float(game, self + 0x38u, (1.0f - turned) * float_at(game, record + 0xCu));
    func_08AD7334(game, frame.at(0u));
    func_08AD791C(game, frame.at(0u), float_at(game, record + 0xCu), static_cast<float>(steps), 250.0f);
    // mtv zero,S012; lv.s S010,0xC(sp); lv.s S011,0x10(sp); vmov.s S013,S012; lv.s S000..S002 from sp+0/4/8; vmov.s S003,S012;
    // vneg.q C010,C010. The registers stay as the original leaves them: later graphics code reads them.
    vfpu::move_to(game.ctx, 0u, 65u);
    vfpu::load_scalar(game.rt, game.ctx, 1u, frame.at(0xCu));
    vfpu::load_scalar(game.rt, game.ctx, 33u, frame.at(0x10u));
    vfpu::unary(game.ctx, 0u, 97u, 65u, 1u);
    vfpu::load_scalar(game.rt, game.ctx, 0u, frame.at(0u));
    vfpu::load_scalar(game.rt, game.ctx, 32u, frame.at(4u));
    vfpu::load_scalar(game.rt, game.ctx, 64u, frame.at(8u));
    vfpu::unary(game.ctx, 0u, 96u, 65u, 1u);
    vfpu::unary(game.ctx, 2u, 1u, 1u, 4u);
    for (u32 offset = 0u; offset < 0x20u; offset += 4u) put(game, self + 0x40u + offset, 0u);  // C400 is zero here
    vfpu::store_quad(game.rt, game.ctx, 1u, self + 0x60u);
    vfpu::store_quad(game.rt, game.ctx, 0u, self + 0x70u);
    const u32 target = word(game, kAnimationTable + mode);
    put(game, self + 0x80u, target);
    call_pointer(game, target, {self, first, second});
}

// func_08AD479C(this, a, b): func_08B2E924(...), then func_08AD45F4(this, a, b) (tail call).
GT_FUNCTION(0x08AD479Cu, func_08AD479C, Void, (Game &game, u32 self, u32 a, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B2E924(game);
    }
    func_08AD45F4(game, self, a, b);
}

// Moves a2/4 packed points at a1 (four at a time, at least one block of five kept in flight) by the offset and scales at
// a0, in place; flushes past 0x2274.
GT_FUNCTION(0x08AD4B78u, func_08AD4B78, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    u32 result = 0u;
    bool flush = false;
    {
        const u32 self = a0;
        u32 data = a1;
        const u32 added = a2;
        const u32 previous = word(game, self + 0x30u);
        vfpu::vector_init(game.ctx, 3u, 4u, false);
        vfpu::load_quad(game.rt, game.ctx, 1u, self);
        put(game, self + 0x30u, previous + added);
        vfpu::load_quad(game.rt, game.ctx, 4u, data);
        vfpu::unpack_ints(game.ctx, 3u, 2u, 4u, 2u);
        vfpu::unary(game.ctx, 0u, 0u, 3u, 4u);
        vfpu::load_scalar(game.rt, game.ctx, 0u, self + 0x34u);
        vfpu::int_to_float(game.ctx, 2u, 2u, 31u, 4u);
        vfpu::load_scalar(game.rt, game.ctx, 3u, self + 0x38u);
        vfpu::unary(game.ctx, 0u, 11u, 0u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 4u, 68u, 2u);
        vfpu::unary(game.ctx, 0u, 13u, 3u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 1u, 2u, 1u, 2u);
        vfpu::load_quad(game.rt, game.ctx, 6u, data + 0x10u);
        vfpu::int_to_float(game.ctx, 4u, 4u, 31u, 4u);
        vfpu::load_quad(game.rt, game.ctx, 7u, data + 0x20u);
        vfpu::unpack_ints(game.ctx, 3u, 8u, 6u, 2u);
        vfpu::scale(game.ctx, 0u, 1u, 11u, 2u);
        const Frame frame(game, 0x20u);
        vfpu::int_to_float(game.ctx, 8u, 8u, 31u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 17u, frame.at(0x10u));
        vfpu::unpack_ints(game.ctx, 3u, 6u, 70u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 65u, 66u, 0u, 2u);
        vfpu::store_quad(game.rt, game.ctx, 16u, frame.at(0u));
        vfpu::int_to_float(game.ctx, 6u, 6u, 31u, 4u);
        vfpu::load_quad(game.rt, game.ctx, 5u, data + 0x30u);
        vfpu::unpack_ints(game.ctx, 3u, 9u, 7u, 2u);
        vfpu::scale(game.ctx, 2u, 65u, 11u, 2u);
        const s32 points = static_cast<s32>(added) >> 2;
        vfpu::scale(game.ctx, 1u, 1u, 13u, 4u);
        const s32 rest = points - 5;
        vfpu::int_to_float(game.ctx, 9u, 9u, 31u, 4u);
        vfpu::load_quad(game.rt, game.ctx, 15u, data + 0x40u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 2u, 4u, 2u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 10u, 1u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 7u, 71u, 2u);
        vfpu::unary(game.ctx, 0u, 0u, 2u, 4u);
        vfpu::scale(game.ctx, 2u, 2u, 11u, 2u);
        vfpu::int_to_float(game.ctx, 7u, 7u, 31u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 3u, 69u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 68u, 2u, 2u);
        vfpu::unpack_ints(game.ctx, 3u, 5u, 5u, 2u);
        vfpu::int_to_float(game.ctx, 14u, 3u, 31u, 4u);
        vfpu::scale(game.ctx, 1u, 64u, 11u, 2u);
        vfpu::scale(game.ctx, 0u, 0u, 13u, 4u);
        vfpu::int_to_float(game.ctx, 12u, 5u, 31u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 1u, 8u, 1u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 0u, 0u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 74u, 0u, 4u);
        vfpu::scale(game.ctx, 2u, 1u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 65u, 72u, 2u, 2u);
        vfpu::scale(game.ctx, 0u, 65u, 11u, 2u);
        vfpu::scale(game.ctx, 17u, 1u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 6u, 0u, 2u);
        vfpu::scale(game.ctx, 2u, 0u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 70u, 2u, 2u);
        vfpu::scale(game.ctx, 1u, 64u, 11u, 2u);
        vfpu::scale(game.ctx, 16u, 0u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 1u, 9u, 1u, 2u);
        vfpu::scale(game.ctx, 2u, 1u, 11u, 2u);
        vfpu::unary(game.ctx, 0u, 8u, 1u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 73u, 2u, 2u);
        vfpu::scale(game.ctx, 0u, 72u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 7u, 0u, 2u);
        vfpu::scale(game.ctx, 1u, 0u, 11u, 2u);
        vfpu::unary(game.ctx, 0u, 5u, 0u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 69u, 71u, 1u, 2u);
        vfpu::scale(game.ctx, 0u, 69u, 11u, 2u);
        if (rest > 0) {
            const s32 limit = points - 4;
            s32 done = 1;
            do {
                vfpu::float_to_int(game.ctx, 17u, 4u, 17u, 31u, 4u);
                vfpu::store_quad(game.rt, game.ctx, 10u, data);
                vfpu::scale(game.ctx, 17u, 8u, 13u, 4u);
                ++done;
                vfpu::binary(game.ctx, vfpu::Binary::Add, 8u, 12u, 0u, 2u);
                vfpu::float_to_int(game.ctx, 17u, 2u, 16u, 31u, 4u);
                vfpu::scale(game.ctx, 16u, 5u, 13u, 4u);
                vfpu::scale(game.ctx, 0u, 8u, 11u, 2u);
                vfpu::binary(game.ctx, vfpu::Binary::Add, 72u, 76u, 0u, 2u);
                vfpu::scale(game.ctx, 1u, 72u, 11u, 2u);
                vfpu::unpack_ints(game.ctx, 3u, 0u, 15u, 2u);
                vfpu::unpack_ints(game.ctx, 3u, 3u, 79u, 2u);
                vfpu::pack_ints(game.ctx, 3u, 10u, 4u, 4u);
                vfpu::binary(game.ctx, vfpu::Binary::Add, 5u, 14u, 1u, 2u);
                vfpu::load_quad(game.rt, game.ctx, 15u, data + 0x50u);
                vfpu::int_to_float(game.ctx, 12u, 0u, 31u, 4u);
                data += 0x10u;
                vfpu::pack_ints(game.ctx, 3u, 74u, 2u, 4u);
                vfpu::scale(game.ctx, 0u, 5u, 11u, 2u);
                vfpu::binary(game.ctx, vfpu::Binary::Add, 69u, 78u, 0u, 2u);
                vfpu::int_to_float(game.ctx, 14u, 3u, 31u, 4u);
                vfpu::scale(game.ctx, 0u, 69u, 11u, 2u);
            } while (limit != done);
        }
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 12u, 0u, 2u);
        vfpu::store_quad(game.rt, game.ctx, 10u, data);
        vfpu::float_to_int(game.ctx, 17u, 1u, 16u, 31u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 6u, 15u, 2u);
        vfpu::unary(game.ctx, 0u, 2u, 0u, 4u);
        vfpu::scale(game.ctx, 0u, 0u, 11u, 2u);
        vfpu::int_to_float(game.ctx, 6u, 6u, 31u, 4u);
        vfpu::unpack_ints(game.ctx, 3u, 7u, 79u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 66u, 76u, 0u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 0u, 17u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 0u, 0u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 64u, 1u, 4u);
        vfpu::scale(game.ctx, 4u, 66u, 11u, 2u);
        vfpu::store_quad(game.rt, game.ctx, 0u, data + 0x10u);
        vfpu::scale(game.ctx, 2u, 2u, 13u, 4u);
        vfpu::int_to_float(game.ctx, 7u, 7u, 31u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 4u, 14u, 4u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 2u, 2u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 2u, 2u, 4u);
        vfpu::scale(game.ctx, 3u, 8u, 13u, 4u);
        vfpu::unary(game.ctx, 0u, 1u, 4u, 4u);
        vfpu::scale(game.ctx, 4u, 4u, 11u, 2u);
        vfpu::scale(game.ctx, 5u, 5u, 13u, 4u);
        vfpu::float_to_int(game.ctx, 17u, 3u, 3u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 3u, 3u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 65u, 78u, 4u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 5u, 5u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 67u, 5u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 3u, data + 0x20u);
        vfpu::scale(game.ctx, 0u, 65u, 11u, 2u);
        vfpu::scale(game.ctx, 1u, 1u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 6u, 0u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 66u, 1u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 2u, data + 0x30u);
        vfpu::scale(game.ctx, 1u, 0u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 64u, 70u, 1u, 2u);
        vfpu::scale(game.ctx, 2u, 64u, 11u, 2u);
        vfpu::scale(game.ctx, 0u, 0u, 13u, 4u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 2u, 7u, 2u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 0u, 0u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 0u, 0u, 4u);
        vfpu::scale(game.ctx, 3u, 2u, 11u, 2u);
        vfpu::binary(game.ctx, vfpu::Binary::Add, 66u, 71u, 3u, 2u);
        vfpu::scale(game.ctx, 1u, 2u, 13u, 4u);
        vfpu::scale(game.ctx, 2u, 66u, 11u, 2u);
        vfpu::float_to_int(game.ctx, 17u, 1u, 1u, 31u, 4u);
        vfpu::pack_ints(game.ctx, 3u, 64u, 1u, 4u);
        vfpu::store_quad(game.rt, game.ctx, 0u, data + 0x40u);
        const u32 total = word(game, self + 0x30u);
        const u32 full = (static_cast<s32>(total) < 0x2274 ? 1u : 0u) ^ 1u;
        vfpu::store_quad(game.rt, game.ctx, 2u, self);
        vfpu::load_quad(game.rt, game.ctx, 17u, frame.at(0x10u));
        vfpu::load_quad(game.rt, game.ctx, 16u, frame.at(0u));
        result = full;
        flush = full != 0u;
    }
    if (flush) return static_cast<u32>(func_08AD47E4(game, a0));
    return result;
}

// Grows the bounds and the sum at a0 with the packed pairs at a1 (a2 halfwords); flushes past 0x2274.
GT_FUNCTION(0x08AD4DF4u, func_08AD4DF4, Word, (Game &game, u32 self, u32 data, u32 added)) {
    const u32 previous = word(game, self + 0x30u);
    vfpu::vector_init(game.ctx, 6u, 4u, false);
    const u32 total = previous + added;
    put(game, self + 0x30u, total);
    vfpu::unary(game.ctx, 0u, 0u, 6u, 4u);
    const s32 count = (static_cast<s32>(added) >> 1) - 1;
    vfpu::load_scalar(game.rt, game.ctx, 0u, data);
    vfpu::load_scalar(game.rt, game.ctx, 32u, data + 4u);
    vfpu::unpack_ints(game.ctx, 3u, 0u, 0u, 2u);
    vfpu::unary(game.ctx, 0u, 5u, 6u, 4u);
    vfpu::unary(game.ctx, 0u, 4u, 6u, 4u);
    vfpu::int_to_float(game.ctx, 2u, 0u, 31u, 4u);
    if (count > 0) {
        u32 cursor = data;
        for (s32 i = 0; i != count;) {
            vfpu::load_scalar(game.rt, game.ctx, 0u, cursor + 8u);
            vfpu::load_scalar(game.rt, game.ctx, 32u, cursor + 0xCu);
            cursor += 8u;
            vfpu::binary(game.ctx, vfpu::Binary::Mul, 1u, 2u, 2u, 4u);
            vfpu::unpack_ints(game.ctx, 3u, 0u, 0u, 2u);
            vfpu::prefix(game.ctx, 0u, 0xFE4u);
            vfpu::min_max(game.ctx, 4u, 2u, 4u, 4u, true);
            vfpu::int_to_float(game.ctx, 2u, 0u, 31u, 4u);
            ++i;
            vfpu::binary(game.ctx, vfpu::Binary::Add, 5u, 5u, 1u, 4u);
        }
    }
    vfpu::binary(game.ctx, vfpu::Binary::Mul, 0u, 2u, 2u, 4u);
    vfpu::load_quad(game.rt, game.ctx, 3u, self + 0x20u);
    vfpu::prefix(game.ctx, 0u, 0xFE4u);
    vfpu::min_max(game.ctx, 1u, 2u, 4u, 4u, true);
    vfpu::load_quad(game.rt, game.ctx, 2u, self + 0x10u);
    const u32 below = static_cast<s32>(total) < 0x2274 ? 1u : 0u;
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 5u, 0u, 4u);
    const u32 full = below ^ 1u;
    vfpu::min_max(game.ctx, 1u, 1u, 2u, 4u, true);
    vfpu::binary(game.ctx, vfpu::Binary::Add, 0u, 0u, 3u, 4u);
    vfpu::store_quad(game.rt, game.ctx, 1u, self + 0x10u);
    vfpu::store_quad(game.rt, game.ctx, 0u, self + 0x20u);
    if (count > 0) ;
    if (full != 0u) {
        vfpu::store_quad(game.rt, game.ctx, 6u, self);
        return static_cast<u32>(func_08AD47E4(game, self));
    }
    return full;
}

GT_FUNCTION(0x08AD4EA4u, func_08AD4EA4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    for (u32 p = self + 0x9Cu, i = 0u; i < 4u; ++i, p += 0x10u) {
        put(game, p, 0u);
        put(game, p + 4u, 0u);
        put(game, p + 8u, 0u);
        put(game, p + 0xCu, 0u);
    }
    gt_libc_memset(game, self, 0u, 0x80u);
    put(game, self + 0xDCu, 0u);
    put(game, self + 0x80u, 0x08AD45ECu);
    put8(game, self + 0x85u, 0u);
    put(game, self + 0xE4u, 0u);
    put(game, self + 0xE0u, 0u);
    put8(game, self + 0x84u, 0u);
    return 0x08AD45ECu;
}

// func_08AD4F1C(i): selects i (byte +0x85 of the state at 0x08CFFE40, func_08AD44B4), then
// func_08AB9894(handle) when func_08AB983C() isn't already entry i's handle (68-byte entries at 0x08D404E4).
GT_FUNCTION(0x08AD4F1Cu, func_08AD4F1C, Void, (Game &game, u32 i)) {
    put8(game, 0x08CFFE40u + 0x85u, static_cast<u8>(i));
    u32 current;
    {
        Frame frame(game, 0x10u);
        (void)func_08AD44B4(game, 0x08CFFE40u);
        current = func_08AB983C(game);
    }
    const u32 handle = word(game, 0x08D404E4u + i * 68u);
    if (current != handle) func_08AB9894(game, handle);
}

// func_08AD4F8C(x, name) -> the slot (two of 8 bytes at 0x08D40588) func_08B20A54 maps name to in the table
// 0x08D40580, filled with (x, index); 0 when out of range.
GT_FUNCTION(0x08AD4F8Cu, func_08AD4F8C, Word, (Game &game, u32 x, u32 a1)) {
    u32 index;
    {
        Frame frame(game, 0x10u);
        index = func_08B20A54(game, 0x08D40580u, a1, 0xFFFFFFFFu);
    }
    if (!(index < 2u)) return 0u;
    const u32 slot = 0x08D40588u + (index << 3);
    put(game, slot, x);
    put(game, slot + 4u, index);
    return slot;
}

// func_08AD52AC(this, void *out) -> whether this's format (+0x4) is known: 0 copies the 20-byte header at
// 0x08D4056C, 1 the 136-byte one at 0x08D404E4.
GT_FUNCTION(0x08AD52ACu, func_08AD52AC, Word, (Game &game, u32 a0, u32 out)) {
    const u32 format = word(game, a0 + 4u);
    u32 source, size;
    if (format == 0u) {
        source = 0x08D4056Cu;
        size = 20u;
    } else if (format == 1u) {
        source = 0x08D404E4u;
        size = 136u;
    } else {
        return 0u;
    }
    for (u32 i = 0u; i < size; i += 4u) put(game, out + i, word(game, source + i));
    return 1u;
}

GT_FUNCTION(0x08AD5358u, func_08AD5358, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 handle = word(game, self + 0x10u);
    if (static_cast<s32>(handle) >= 0) {
        func_08ADBA04(game, handle);
        put(game, self + 0x10u, 0xFFFFFFFFu);
    }
}

GT_FUNCTION(0x08AD53D8u, func_08AD53D8, Void, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    put(game, self, 0x08CD6E90u);
    {
        Frame frame(game, 0x10u);
        func_08AD5394(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AD540Cu, func_08AD540C, Void, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    put(game, self, 0x08CD6E90u);
    func_08AD5394(game, self);
}

GT_FUNCTION(0x08AD541Cu, func_08AD541C, Void, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    put(game, self, 0x08CD6E90u);
    func_08AD5394(game, self);
}

// func_08AD542C(this): func_08AD5358(this), then +0x10 = func_08ADB508(the member +0x4, 0).
GT_FUNCTION(0x08AD542Cu, func_08AD542C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    (void)func_08AD5358(game, self);
    put(game, self + 16u, func_08ADB508(game, word(game, self + 4u)));
}

// 0x08AD5524: copies the pair at a1 into this+4/+8, clears the byte at +0xC, returns 1 (after 0x08AD5394(this)).
GT_FUNCTION(0x08AD5524u, func_08AD5524, Word, (Game &game, u32 self, u32 src)) {
    Frame frame(game, 0x10u);
    func_08AD5394(game, self);
    const u32 first = word(game, src);
    const u32 second = word(game, src + 4u);
    put8(game, self + 0xCu, 0u);
    put(game, self + 4u, first);
    put(game, self + 8u, second);
    return 1u;
}

// func_08AD5590 with other constants:
GT_FUNCTION(0x08AD556Cu, func_08AD556C, Void, (Game &game, u32 self)) {
    put(game, self + 16u, 0xFFFFFFFFu);
    put(game, self, 0x08CD6E90u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put8(game, self + 12u, 0u);
}

// func_08AD5590(this): vtable 0x08CD6E90, +0x10 = -1, +0x4 = +0x8 = 0, byte +0xC = 0.
GT_FUNCTION(0x08AD5590u, func_08AD5590, Void, (Game &game, u32 self)) {
    put(game, self + 16u, 0xFFFFFFFFu);
    put(game, self, 0x08CD6E90u);
    put(game, self + 4u, 0u);
    put(game, self + 8u, 0u);
    put8(game, self + 12u, 0u);
}

// func_08AD55EC with other constants:
GT_FUNCTION(0x08AD55B4u, func_08AD55B4, Word, (Game &game, u32 self)) {
    const u32 one = std::bit_cast<u32>(1.0f);
    put(game, self + 0x10u, 0xFFFFFFFFu);
    put(game, self + 0x20u, one);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x0u, 0u);
    put(game, self + 0x4u, 0xFFFFFFFFu);
    for (const u32 offset : {0x8u, 0xCu, 0x14u}) put(game, self + offset, 0u);
    put(game, self + 0x18u, one);
    put(game, self + 0x1Cu, one);
    return 0xFFFFFFFFu;
}

// func_08AD55EC(this): defaults (-1 at +0x10 and +0x4, 1.0 at +0x18, +0x1C and +0x20, zero elsewhere).
GT_FUNCTION(0x08AD55ECu, func_08AD55EC, Word, (Game &game, u32 self)) {
    const u32 one = std::bit_cast<u32>(1.0f);
    put(game, self + 0x10u, 0xFFFFFFFFu);
    put(game, self + 0x20u, one);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x0u, 0u);
    put(game, self + 0x4u, 0xFFFFFFFFu);
    for (const u32 offset : {0x8u, 0xCu, 0x14u}) put(game, self + offset, 0u);
    put(game, self + 0x18u, one);
    put(game, self + 0x1Cu, one);
    return 0xFFFFFFFFu;
}

// func_08AD5624(this) -> bit 1 of func_08AE0968(the handle at +0x10), 0 for a negative handle;
// func_08AC9470(-, obj) -> that for the object at obj's +0x4, as a byte.
GT_FUNCTION(0x08AD5624u, func_08AD5624, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    const u32 handle = word(game, a0 + 0x10u);
    u32 result = 0u;
    if (static_cast<s32>(handle) >= 0) {
        Frame frame(game, 0x10u);
        result = (func_08AE0968(game, handle) >> 1) & 1u;
    }
    return result;
}

// func_08AD5658(this, flag): func_08ADF7F8(the handle at +0x10, !flag) and forgets the handle (-1).
GT_FUNCTION(0x08AD5658u, func_08AD5658, Word, (Game &game, u32 self, u32 a1)) {
    const u32 inverted = (a1 & 0xFFu) ^ 1u;
    const u32 handle = word(game, self + 0x10u);
    if (static_cast<s32>(handle) < 0) return handle;
    {
        Frame frame(game, 0x10u);
        (void)func_08ADF7F8(game, handle, inverted);
    }
    put(game, self + 0x10u, 0xFFFFFFFFu);
    return 0xFFFFFFFFu;
}

// Forwarders: func_08AD569C(a) -> func_08AD5658(a, 1); func_089CBFD4(this) -> func_08B855E0(this + 0xC);
// func_08969160(key) -> func_089BAC44(key, the table at 0x08CF6ED8).
GT_FUNCTION(0x08AD569Cu, func_08AD569C, Void, (Game &game, u32 a0)) {
    func_08AD5658(game, a0, 1u);
}

// func_0898930C with other constants:
GT_FUNCTION(0x08AD56A4u, func_08AD56A4, Word, (Game &game, u32 a0, u32, u32, u32, u32, u32, u32, u32)) {
    return func_08AD5658(game, a0, 1u);
}

// func_08AD572C(this, keep): an audible request (+0x1C nonzero) of kind +0x0 resolves its sound — kind 0
// func_08ADF258(+0x4, +0xC, keep), 1 func_08ADF39C(+0x4, +0x8, +0xC, keep), 2 func_08ADF460(...) — into
// +0x10, played by func_08AD56AC when found; +0x10 = -1 afterwards unless keep's bit 0 is set.
GT_FUNCTION(0x08AD572Cu, func_08AD572C, Void, (Game &game, u32 self, u32 keep)) {
    if (float_at(game, self + 28u) == 0.0f) return;
    Frame frame(game, 0x10u);
    switch (word(game, self)) {
    case 0u: put(game, self + 16u, func_08ADF258(game, word(game, self + 4u), word(game, self + 12u), keep)); break;
    case 1u:
        put(game, self + 16u, func_08ADF39C(game, word(game, self + 4u), word(game, self + 8u), word(game, self + 12u), keep));
        break;
    case 2u:
        put(game, self + 16u, func_08ADF460(game, word(game, self + 4u), word(game, self + 8u), word(game, self + 12u), keep));
        break;
    default: break;
    }
    if (static_cast<s32>(word(game, self + 16u)) >= 0) (void)func_08AD56AC(game, self);
    if ((keep & 1u) == 0u) put(game, self + 16u, 0xFFFFFFFFu);
}

// Picks the handler by the counter at +0x10 and the float at +0x1C.
GT_FUNCTION(0x08AD57F8u, func_08AD57F8, Void, (Game &game, u32 self, u32, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const u32 count = word(game, self + 0x10u);
    u32 handler = 0x08AD572Cu;
    if (static_cast<s32>(count) >= 0) {
        handler = float_at(game, self + 0x1Cu) == 0.0f ? 0x08AD5658u : 0x08AD56ACu;
    }
    call_address(game, handler, {self, 1u, a2, a3, a4, a5, a6, a7});
}

GT_FUNCTION(0x08AD589Cu, func_08AD589C, Void, (Game &game, u32 self, u32, u32, u32, u32, u32, u32, u32)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CD6EA0u);
            func_08AD5834(game, self);
            func_08AD7DF8(game, self);
        }
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AD58D8u, func_08AD58D8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD6EA0u);
    {
        Frame frame(game, 0x10u);
        func_08AD5834(game, self);
    }
    return func_08AD7DF8(game, self);
}

// Stores f12 into slot `index` (below 2) of the float array at +0x104.
GT_FUNCTION(0x08AD5990u, func_08AD5990, Word, (Game &game, u32 a0, u32 index, float f0)) {
    const u32 entry = index * 4u + a0;
    if (static_cast<s32>(index) < 2) put_float(game, entry + 0x104u, f0);
    return entry;
}

// Whether two slots hold the same byte (same index: yes; a negative one: no).
GT_FUNCTION(0x08AD59ACu, func_08AD59AC, Word, (Game &game, u32 self, u32 first, u32 second)) {
    u32 same = 1u;
    if (first != second) {
        same = 0u;
        if (static_cast<s32>(first) >= 0 && static_cast<s32>(second) >= 0) {
            const u8 a = u8_at(game, first + self + 0x64u);
            const u8 b = u8_at(game, second + self + 0x64u);
            same = a == b ? 1u : 0u;
        }
    }
    return same;
}

// Writes to *a1 the word the signed slot table at +0x64 selects for a2.
GT_FUNCTION(0x08AD59E4u, func_08AD59E4, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const s32 slot = s8_at(game, a2 + self + 0x64u);
    const u32 destination = word(game, a1);
    const u32 entry = static_cast<u32>(slot) * 4u + self;
    const u32 value = word(game, entry + 0x84u);
    put(game, destination, value);
    return entry;
}

// func_08AD5A04(this, i): channel i's voice (+0x4 + 16 i, its handle +0x4) gets its scaled settings —
// func_08AE0520 / func_08AE0620 from the gain +0x10 + 16 i times +0x104 / +0x108, the hook at 0x08CDFA84
// with +0x30 / 4, func_08AE06B8 with +0xC + 16 i times +0x38; nothing for a negative handle.
GT_FUNCTION(0x08AD5A04u, func_08AD5A04, Void, (Game &game, u32 self, u32 a1, u32, u32, u32, u32, u32, u32)) {
    const u32 entry = self + (a1 << 4);
    const u32 voice = word(game, entry + 0x4u);
    const u32 handle = word(game, voice + 0x4u);
    if (static_cast<s32>(handle) < 0) return;
    const float gain = float_at(game, entry + 0x10u);
    {
        Frame frame(game, 0x20u);
        (void)func_08AE0520(game, handle, hot::psp_mul(gain, float_at(game, self + 0x104u)));
        (void)func_08AE0620(game, handle, hot::psp_mul(gain, float_at(game, self + 0x108u)));
        const u32 hook = word(game, 0x08CDFA84u);
        (void)call_address(game, hook, {handle}, {hot::psp_mul(float_at(game, self + 0x30u), 0.25f)});
    }
    const float next_f0 = hot::psp_mul(float_at(game, entry + 0xCu), float_at(game, self + 0x38u));
    func_08AE06B8(game, handle, next_f0);
}

// Takes the entry's pending id (leaving -1) and releases it when it was one.
GT_FUNCTION(0x08AD5B4Cu, func_08AD5B4C, Word, (Game &game, u32 a0, u32 a1, u32, u32, u32, u32, u32, u32)) {
    const u32 entry = a0 + (a1 << 4);
    const u32 holder = word(game, entry + 0x4u);
    const u32 id = word(game, holder + 0x4u);
    put(game, holder + 0x4u, 0xFFFFFFFFu);
    if (static_cast<s32>(id) < 0) return 0xFFFFFFFFu;
    return func_08ADF7F8(game, id, 1u);
}

// 0x08AD5C34 (a0 = object): the constructor: 0x08AD7CC0 runs, the vtable 0x08CD6EA0 goes at +0, 0x08C3E0BC(+0x48, a0)
// links the object, +0x10C is cleared, two pairs of -1 with their own addresses at +4 / +0x14, 32 zero bytes from +0x64
// with -1 words from +0x84, the float 1.0f at +0x104 and a zero at +0x108. v0 = a0 + 0x80 (the asm's last addiu).
GT_FUNCTION(0x08AD5C34u, func_08AD5C34, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08AD7CC0(game, self);
    put(game, self, 0x08CD6EA0u);
    func_08C3E0BC(game, self + 0x48u, self);
    put8(game, self + 0x10Cu, 0u);
    for (u32 i = 0u; i < 2u; ++i) {
        put(game, self + 0x54u + i * 8u, 0xFFFFFFFFu);
        put(game, self + 0x58u + i * 8u, 0xFFFFFFFFu);
        put(game, self + 4u + i * 0x10u, self + 0x54u + i * 8u);
    }
    for (u32 i = 0u; i < 0x20u; ++i) {
        put8(game, self + 0x64u + i, 0u);
        put(game, self + 0x84u + i * 4u, 0xFFFFFFFFu);
    }
    put(game, self + 0x104u, 0x3F800000u);
    put(game, self + 0x108u, 0u);
    return self + 4u * 0x20u;
}

// func_08AD5DFC(this): once (+0x10C), func_08AD828C(this), then func_08B1F9B4(kRegistry0598, this + 0x48);
// func_08AD5940(this): the reverse — func_08B1FA64(kRegistry0598, this + 0x48), then func_08AD8294(this).
GT_FUNCTION(0x08AD5DFCu, func_08AD5DFC, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    constexpr u32 kRegistry0598 = 0x08D40598u;
    answer = u8_at(game, self + 0x10Cu);
    if (answer != 0u) return;
    put8(game, self + 0x10Cu, 1u);
    {
        Frame frame(game, 0x10u);
        func_08AD828C(game);
    }
    func_08B1F9B4(game, kRegistry0598, self + 0x48u);
}

// func_08ABA200 with other constants:
GT_FUNCTION(0x08AD5E4Cu, func_08AD5E4C, Word, (Game &game, u32 phase, u32 priority)) {
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08C3E08C(game, 0x08D40598u);
        return 0xFFFFu;
    }
    if (phase != 0u || priority != 0xFFFFu) return 0xFFFFu;
    put(game, 0x08D40598u, 0x08CD6ED8u);
    return func_08B1F878(game, 0x08D40598u);
}

GT_FUNCTION(0x08AD5EB0u, func_08AD5EB0, Void, (Game &game, u32 a0)) {
    put(game, a0 + 4u, 0u);
    put(game, a0 + 0u, 0u);
}

GT_FUNCTION(0x08AD5EBCu, func_08AD5EBC, Void, (Game &game, u32 a0)) {
    put(game, a0 + 0x4u, 0u);
    put(game, a0, 0u);
}

GT_FUNCTION(0x08AD5EC8u, func_08AD5EC8, Void, (Game &game)) {
    func_08AB9CB0(game);
}

GT_FUNCTION(0x08AD5ED0u, func_08AD5ED0, Void, (Game &game)) {
    func_08AB9CFC(game);
}

// func_08AD5ED8(-, obj, x) -> the virtual +0x30 (obj, x), 0 for a null obj.
GT_FUNCTION(0x08AD5ED8u, func_08AD5ED8, Word, (Game &game, u32, u32 object, u32 x)) {
    u32 result = 0u;
    if (object != 0u) {
        Frame frame(game, 0x10u);
        result = call_pointer(game, word(game, word(game, object) + 0x30u), {object, x}).v0;
    }
    return result;
}

GT_FUNCTION(0x08AD5F10u, func_08AD5F10, Float, (Game &)) {
    return 0.0f;
}

// func_08AD5F18(this): releases the object at +0x28 with func_08ABBF28 inside func_08AB9CB0 /
// func_08AB9CFC, and clears it.
GT_FUNCTION(0x08AD5F18u, func_08AD5F18, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    answer = word(game, self + 0x28u);
    if (answer == 0u) return;
    {
        Frame frame(game, 0x10u);
        (void)func_08AB9CB0(game);
        (void)func_08ABBF28(game, word(game, self + 0x28u));
        func_08AB9CFC(game);
    }
    put(game, self + 0x28u, 0u);
}

GT_FUNCTION(0x08AD5F5Cu, func_08AD5F5C, Void, (Game &)) {
}

// Stores the float at +0x30 when a1 is null, then continues with the member at +0x28.
GT_FUNCTION(0x08AD5F64u, func_08AD5F64, Void, (Game &game, u32 self, u32 a1, float f0)) {
    if (a1 == 0u) put_float(game, self + 0x30u, f0);
    func_08ABC034(game, word(game, self + 0x28u), a1);
}

// Product of the floats at +0xC and +0x30.
GT_FUNCTION(0x08AD5F74u, func_08AD5F74, Float, (Game &game, u32 a0)) {
    const float factor = float_at(game, a0 + 0x30u);
    const float value = float_at(game, a0 + 0xCu);
    return hot::psp_mul(value, factor);
}

// func_08AD5F74 with other constants:
GT_FUNCTION(0x08AD5F84u, func_08AD5F84, Float, (Game &game, u32 a0)) {
    const float factor = float_at(game, a0 + 0x30u);
    const float value = float_at(game, a0 + 0xCu);
    return hot::psp_mul(value, factor);
}

// func_08AD5F94(this, volume): plays the voice (+0x28) once — unless already started (+0x20) or, when it
// loops (+0x21) and was set up (+0x1D), func_08ABC138 reports it gone (then +0x20 = 1): volume (+0xC times
// volume), pitch (+0x10 x +0x14), pan (+0x18, byte +0x1C / 127) and func_08ABC1A8.
GT_FUNCTION(0x08AD5F94u, func_08AD5F94, Void, (Game &game, u32 self, float volume)) {
    u32 answer = 0u;
    u32 voice;
    {
        Frame frame(game, 0x20u);
        if (u8_at(game, self + 33u) != 0u && u8_at(game, self + 29u) != 0u &&
            func_08ABC138(game, word(game, self + 40u)) == 0u) {
            put8(game, self + 32u, 1u);
            return;
        }
        answer = u8_at(game, self + 32u);
        if (answer != 0u) return;
        const float gain = float_at(game, self + 12u);
        put8(game, self + 29u, 1u);
        (void)func_08ABBFAC(game, word(game, self + 40u), hot::psp_mul(gain, volume));
        (void)func_08ABBF80(game, word(game, self + 40u), hot::psp_mul(float_at(game, self + 16u), float_at(game, self + 20u)));
        const float pan = hot::psp_mul(static_cast<float>(s8_at(game, self + 28u)), std::bit_cast<float>(0x3C010204u));
        (void)func_08ABBF54(game, word(game, self + 40u), float_at(game, self + 24u), pan);
        voice = word(game, self + 40u);
    }
    func_08ABC1A8(game, voice);
}

// Clears two state bytes and releases the member at +0x28.
GT_FUNCTION(0x08AD6068u, func_08AD6068, Void, (Game &game, u32 self)) {
    const u32 member = word(game, self + 0x28u);
    put8(game, self + 0x1Du, 0u);
    put8(game, self + 0x20u, 0u);
    func_08ABBEF8(game, member, 0u);
}

// Raises the flag at +0x20 when +0x21 is set, then hands the object at +0x28 on.
GT_FUNCTION(0x08AD6080u, func_08AD6080, Void, (Game &game, u32 self)) {
    const bool pending = u8_at(game, self + 0x21u) != 0u;
    if (pending) put8(game, self + 0x20u, 1u);
    func_08ABBEF8(game, word(game, self + 0x28u), 1u);
}

GT_FUNCTION(0x08AD609Cu, func_08AD609C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_08ABC138(game, word(game, self + 0x28u));
}

GT_FUNCTION(0x08AD60B8u, func_08AD60B8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6F68u);
    func_08B64654(game, self);
}

// func_08AD5F18 with other constants:
GT_FUNCTION(0x08AD60C8u, func_08AD60C8, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    answer = word(game, self + 0x24u);
    if (answer == 0u) return;
    {
        Frame frame(game, 0x10u);
        (void)func_08AB9CB0(game);
        (void)func_08ABB5F0(game, word(game, self + 0x24u));
        func_08AB9CFC(game);
    }
    put(game, self + 0x24u, 0u);
}

// Whether the pair matches the one kept at +0x28/+0x2C (only when +0x24 is set).
GT_FUNCTION(0x08AD610Cu, func_08AD610C, Word, (Game &game, u32 self, u32 key)) {
    u32 found = 0u;
    if (word(game, self + 0x24u) != 0u && word(game, self + 0x28u) == word(game, key) &&
        word(game, self + 0x2Cu) == word(game, key + 0x4u)) {
        found = 1u;
    }
    return found;
}

// func_08AD5F64 with other constants:
GT_FUNCTION(0x08AD6180u, func_08AD6180, Void, (Game &game, u32 self, u32 a1, float f0)) {
    if (a1 == 0u) put_float(game, self + 0x30u, f0);
    func_08ABB788(game, word(game, self + 0x24u), a1);
}

GT_FUNCTION(0x08AD6190u, func_08AD6190, Float, (Game &game, u32 a0)) {
    const float factor = float_at(game, a0 + 0x30u);
    const float value = float_at(game, a0 + 0xCu);
    return hot::psp_mul(value, factor);
}

GT_FUNCTION(0x08AD61A0u, func_08AD61A0, Float, (Game &game, u32 a0)) {
    const float factor = float_at(game, a0 + 0x30u);
    const float value = float_at(game, a0 + 0xCu);
    return hot::psp_mul(value, factor);
}

// func_08AD6294(this): once (+0x1D), func_08ABB678(the object at +0x24) between func_08AB9CB0 /
// func_08AB9CFC.
GT_FUNCTION(0x08AD6294u, func_08AD6294, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    answer = u8_at(game, self + 0x1Du);
    if (answer == 0u) return;
    put8(game, self + 0x1Du, 0u);
    {
        Frame frame(game, 0x10u);
        (void)func_08AB9CB0(game);
        func_08ABB678(game, word(game, self + 0x24u));
    }
    func_08AB9CFC(game);
}

GT_FUNCTION(0x08AD62ECu, func_08AD62EC, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x1Du) != 0u ? 1u : 0u;
}

// Whether the key matches the entry at +0x2C/+0x24 (only when +0x28 is set).
GT_FUNCTION(0x08AD62F8u, func_08AD62F8, Word, (Game &game, u32 self, u32 key)) {
    u32 found = 0u;
    if (word(game, self + 0x28u) != 0u && word(game, self + 0x2Cu) == word(game, key)) {
        const u32 number = (word(game, key + 0x4u) >> 1) & 0xFFFFu;
        if (u16_at(game, self + 0x24u) == number) found = 1u;
    }
    return found;
}

// func_08AD6398(this, x): x's virtuals +0x1C, +0x2C and +0x0, then func_08AD6334(this + 0x8, x).
GT_FUNCTION(0x08AD6398u, func_08AD6398, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        for (const u32 slot : {0x1Cu, 0x2Cu, 0x0u}) call_pointer(game, word(game, word(game, x) + slot), {x});
    }
    func_08AD6334(game, self + 0x8u, x);
}

// func_08AD6458(this, const pair *source) -> whether an unbound this (+0x24 null) bound the source's even-sized
// buffer: +0x24 = func_08ABB550(data, source) (sized by func_08ABB61C), +0x28 / +0x2C = data / size, +0x22 = 2.
GT_FUNCTION(0x08AD6458u, func_08AD6458, Word, (Game &game, u32 self, u32 source)) {
    if (word(game, self + 36u) != 0u || word(game, source) == 0u || ((word(game, source + 4u) ^ 1u) & 1u) == 0u) return 0u;
    Frame frame(game, 0x10u);
    const u32 bound = func_08ABB550(game, word(game, source));
    if (bound == 0u) {
        return 0u;
    }
    (void)func_08ABB61C(game, bound, word(game, source + 4u));
    put(game, self + 36u, bound);
    put(game, self + 40u, word(game, source));
    put8(game, self + 34u, 2u);
    put(game, self + 44u, word(game, source + 4u));
    return 1u;
}

// func_08AD6570(this, const pair *source) -> whether an unbound this (+0x28 null) bound the source's
// buffer: +0x28 = func_08ABBE00(data, size / 2), +0x2C = data, +0x22 = 1, +0x24 = size / 2.
GT_FUNCTION(0x08AD6570u, func_08AD6570, Word, (Game &game, u32 self, u32 source)) {
    if (word(game, self + 0x28u) != 0u || word(game, source) == 0u) return 0u;
    Frame frame(game, 0x10u);
    const u32 bound = func_08ABBE00(game, word(game, source), word(game, source + 0x4u) >> 1);
    if (bound == 0u) {
        return 0u;
    }
    put(game, self + 0x28u, bound);
    put(game, self + 0x2Cu, word(game, source));
    put8(game, self + 0x22u, 1u);
    put16(game, self + 0x24u, static_cast<u16>(word(game, source + 0x4u) >> 1));
    return 1u;
}

// func_08AD6600(_, out, _, key) -> whether func_08ABC430(key, &low, &high) found it; out = {low,
// high * 2 + 1}.
GT_FUNCTION(0x08AD6600u, func_08AD6600, Word, (Game &game, u32, u32 out, u32, u32 a3)) {
    put(game, out, 0u);
    Frame frame(game, 0x20u);
    u32 result = 0u;
    if (func_08ABC430(game, a3, frame.at(0u), frame.at(4u)) != 0u) {
        put(game, out + 0x4u, (word(game, frame.at(4u)) << 1) | 1u);
        put(game, out, word(game, frame.at(0u)));
        result = 1u;
    }
    return result;
}

// func_08AD665C(this, volume): refreshes the voices — the active set +0x40 recomputed into +0x90 against
// +0x60 / +0x80 (func_08B2AABC / func_08B2ACDC); voices in +0x80 get their virtual +0x1C, those in +0x90 +0x20,
// those in +0x60 +0x18(volume x +0x0); then +0x40 = +0x60 (members by func_08B2A868, voices func_08C3DCC4).
GT_FUNCTION(0x08AD665Cu, func_08AD665C, Void, (Game &game, u32 self, float volume)) {
    const u32 active = self + 64u, playing = self + 96u, stopping = self + 128u, changed = self + 144u;
    {
        Frame frame(game, 0x30u);
        (void)func_08B2AABC(game, changed, active);
        (void)func_08B2ACDC(game, changed, playing);
        (void)func_08B2ACDC(game, changed, stopping);
        const auto each = [&](u32 set, u32 offset, bool with_volume, float scaled) {
            for (auto i = static_cast<s32>(func_08B2A868(game, set, 0u)); i >= 0;
                 i = static_cast<s32>(func_08B2A868(game, set, static_cast<u32>(i) + 1u))) {
                const u32 voice = func_08C3DCC4(game, self + 8u, static_cast<u32>(i));
                if (with_volume) (void)call_pointer(game, word(game, word(game, voice) + offset), {voice}, {scaled});
                else (void)call_pointer(game, word(game, word(game, voice) + offset), {voice});
            }
        };
        each(stopping, 28u, false, 0.0f);
        each(changed, 32u, false, 0.0f);
        const float scaled = hot::psp_mul(float_at(game, self), volume);
        each(playing, 24u, true, scaled);
    }
    func_08B2AABC(game, active, playing);
}

// 0x08AD67E0 (a0 = self, a1 = byte count, a2 = element count, a3): aligned size = (a1 + 3) & ~3, product = a2 * size.
// Tail-calls 0x08B2B760 with (self, r3, product, size).
GT_FUNCTION(0x08AD67E0u, func_08AD67E0, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    const u32 aligned = (a1 + 3u) & ~3u;
    const u32 product = a2 * aligned;
    u32 r3 = 0u;
    {
        Frame frame(game, 0x20u);
        func_08C3E138(game, self);
        func_08B2AE10(game, self + 0x1Cu, a2);
        r3 = func_08B2B5E0(game, product);
    }
    return func_08B2B760(game, self, r3, product, aligned);
}

// ---- 0x08AD68C8: 0x08B35254(0x08B2B6F4(this)); when this->+0x20, 0x08B64654(it); tail 0x08C3E128(this). ----
GT_FUNCTION(0x08AD68C8u, func_08AD68C8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08B2B6F4(game, self);
    gt_libc_free(game, list);
    const u32 object = word(game, self + 0x20u);
    if (object != 0u) func_08B64654(game, object);
    frame.close();
    return func_08C3E128(game, self);
}

GT_FUNCTION(0x08AD6A00u, func_08AD6A00, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_08C3E4E8(game, a0, a1, a2);
}

GT_FUNCTION(0x08AD6C94u, func_08AD6C94, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6F68u);
    return 0x08CD6F68u;
}

GT_FUNCTION(0x08AD6CA4u, func_08AD6CA4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6F68u);
    return 0x08CD6F68u;
}

GT_FUNCTION(0x08AD6CB4u, func_08AD6CB4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6F68u);
    func_08B64654(game, self);
}

// func_08AD6D8C(this, request) -> the voice func_08AD63FC takes from the pool +0x8, prepared
// (func_08AD6C34 / func_08AD6D28 by bit 0 of the request's +0x4) and started (virtual +0x28); one that
// fails is released (func_08AD6398) and 0 returned. Either way it is linked (func_08C3E24C) into the
// lists +0x40 / +0x50 (func_08B2A934); a started one gets the virtual +0xC(0) at volume 1.
GT_FUNCTION(0x08AD6D8Cu, func_08AD6D8C, Word, (Game &game, u32 self, u32 request)) {
    const u32 pool = self + 8u;
    Frame frame(game, 0x20u);
    const u32 voice = func_08AD63FC(game, pool);
    if (voice == 0u) return voice;
    (void)call_address(game, (word(game, request + 4u) & 1u) != 0u ? 0x08AD6C34u : 0x08AD6D28u, {voice});
    u32 started = voice;
    if (call_pointer(game, word(game, word(game, voice) + 40u), {voice, request}).v0 == 0u) {
        started = 0u;
        (void)func_08AD6398(game, self, voice);
    }
    const u32 link = func_08C3E24C(game, pool, voice);
    (void)func_08B2A934(game, self + 64u, link, 0u);
    (void)func_08B2A934(game, self + 80u, link, 0u);
    if (started != 0u) (void)call_address(game, word(game, word(game, started) + 12u), {started, 0u}, {1.0f});
    return started;
}

GT_FUNCTION(0x08AD6E9Cu, func_08AD6E9C, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6F68u);
    return 0x08CD6F68u;
}

GT_FUNCTION(0x08AD6EACu, func_08AD6EAC, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6F68u);
    return 0x08CD6F68u;
}

// func_08AD6EBC(self) -> v0 = self + 0x60: builds bit sets. A set is a pair {.., data pointer at +4} whose bit i is the word (i >> 5) of the data at bit mask 1 << (~i & 31) (the most significant bit first); self + 0x24 is the set walked by func_08B2A868(set, from) (the next index at or after `from`, negative when none). func_08B2AB4C(self + 0x40, self + 0x24) runs, then the sets self + 0x80 and self + 0x70 are cleared (func_08B2A8E0). cursor = self[0x34] (the output array of 8-byte entries {index, float}).
// For every index i of self + 0x24: o = func_08C3DCC4(self + 8, i); the byte o[0x1E] sets bit i of self + 0x80; with o[0x1F]: w = o[8]; with the byte o[0x21] set: o[0x1E] clears bit i of the set self + 0x50, else the bit is set when w == 0.0f or the byte o[0x20] is set; func_08B2A908(self + 0x50, i) non-zero gives w = 0, else w = FLT_MAX (0x7F7FFFFF) when the byte o[0x1D] is set and w + w otherwise, and bit i of self + 0x70 is set; with o[0x21] clear, w = o[8] * 0x3F35C28F when the byte o[0x1D] is zero.
// A positive w pushes {i, w} at cursor (cursor += 8). Then end = min(cursor, self[0x34] + 8 * halfword self[6]) (unsigned), func_08AD6A00(self[0x34], end, cursor) (a forwarder to func_08C3E4E8(first, middle, last)), the set self + 0x60 is cleared and, with budget = the byte self[6], the entries from the re-read self[0x34] below end set their bit in self + 0x60 while budget >= the byte func_08C3DCC4(self + 8, index)[0x22] (budget -= it, kept to 8 bits). func_08B2ACDC(self + 0x70, self + 0x60) and func_08B2ABE4(self + 0x50, self + 0x70) end.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (byte_u(rt, o + 0x1Eu) != 0u) set_bit(sorted, index);`; `if (byte_u(rt, o + 0x21u) != 0u) {`; `if (byte_u(rt, o + 0x1Eu) != 0u) {`; `} else if (original == 0.0f || byte_u(rt, o + 0x20u) != 0u) {`; `if (call_set(rt, ctx, 0x08B2A908u, {keep, index}) != 0u) {`; `if (byte_u(rt, o + 0x1Du) == 0u) w = original + original;`; `if (0.0f < w) {`; `} while (entry < end);`
GT_FUNCTION(0x08AD6EBCu, func_08AD6EBC, Word, (Game &game, u32 self)) {
    const Frame original_frame(game, 0x60u);
    const u32 walked = self + 0x24u, keep = self + 0x50u, found = self + 0x70u, chosen = self + 0x60u, sorted = self + 0x80u, objects = self + 8u;
    const auto bit_address = [&](u32 set, u32 index) { return word(game, set + 4u) + ((index >> 5u) << 2u); };
    const auto bit_mask = [](u32 index) { return 1u << ((~index) & 31u); };
    const auto set_bit = [&](u32 set, u32 index) {
        const u32 address = bit_address(set, index);
        put(game, address, word(game, address) | bit_mask(index));
    };
    func_08B2AB4C(game, self + 0x40u, walked);
    func_08B2A8E0(game, sorted);
    func_08B2A8E0(game, found);
    const u32 begin = word(game, self + 0x34u);
    u32 cursor = begin;
    s32 s1 = signed_of(func_08B2A868(game, walked, 0u));
    while (s1 >= 0) {
        const u32 index = static_cast<u32>(s1);
        const u32 o = func_08C3DCC4(game, objects, index);
        if (u8_at(game, o + 0x1Eu) != 0u) set_bit(sorted, index);
        if (u8_at(game, o + 0x1Fu) != 0u) {
            const float original = float_at(game, o + 8u);
            float w = original;
            if (u8_at(game, o + 0x21u) != 0u) {
                if (u8_at(game, o + 0x1Eu) != 0u) {
                    const u32 address = bit_address(keep, index);
                    put(game, address, word(game, address) & ~bit_mask(index));
                } else if (original == 0.0f || u8_at(game, o + 0x20u) != 0u) {
                    set_bit(keep, index);
                }
                if (func_08B2A908(game, keep, index) != 0u) {
                    w = 0.0f;
                } else {
                    w = std::bit_cast<float>(0x7F7FFFFFu);
                    if (u8_at(game, o + 0x1Du) == 0u) w = original + original;
                    set_bit(found, index);
                }
            } else if (u8_at(game, o + 0x1Du) == 0u) {
                w = hot::psp_mul(original, std::bit_cast<float>(0x3F35C28Fu));
            }
            if (0.0f < w) {
                put(game, cursor, index);
                put(game, cursor + 4u, std::bit_cast<u32>(w) | (index >> 31u));
                cursor += 8u;
            }
        }
        s1 = signed_of(func_08B2A868(game, walked, index + 1u));
    }
    const u32 limit = begin + (u16_at(game, self + 6u) << 3u);
    const u32 end = cursor < limit ? cursor : limit;
    func_08AD6A00(game, begin, end, cursor);  // the forwarder jumps to func_08C3E4E8(first, middle, last): a2 is the cursor the asm still holds
    func_08B2A8E0(game, chosen);
    u32 budget = u8_at(game, self + 6u);
    u32 entry = word(game, self + 0x34u);
    if (entry < end) {
        do {
            const u32 index = word(game, entry);
            const u32 o = func_08C3DCC4(game, objects, index);
            const u32 cost = u8_at(game, o + 0x22u);
            const bool short_of_budget = budget < cost;
            budget = (budget - cost) & 0xFFu;
            if (short_of_budget) break;
            set_bit(chosen, index);
            entry += 8u;
        } while (entry < end);
    }
    func_08B2ACDC(game, found, chosen);
    func_08B2ABE4(game, keep, found);
    return chosen;
}

GT_FUNCTION(0x08AD7334u, func_08AD7334, Void, (Game &game, u32 a0)) {
    func_08AD7314(game, a0);
}

// Sets the float and clears the four words after it.
GT_FUNCTION(0x08AD733Cu, func_08AD733C, Void, (Game &game, u32 self, float f0)) {
    put_float(game, self, f0);
    put(game, self + 0x10u, 0u);
    put(game, self + 0x4u, 0u);
    put(game, self + 0x8u, 0u);
    put(game, self + 0xCu, 0u);
}

GT_FUNCTION(0x08AD7354u, func_08AD7354, Void, (Game &game, u32 a0, float f0)) {
    func_08AD733C(game, a0, f0);
}

// Scales the second float argument by the field at +0x14 and forwards.
GT_FUNCTION(0x08AD7460u, func_08AD7460, Word, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    float kept_f0 = 0.0f;
    kept_f0 = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(kept_f0, f1);
    return func_08AD735C(game, a0, f0, next_f1, f2, f3);
}

// Builds the five projection terms from a scale and the sine and cosine of an angle.
GT_FUNCTION(0x08AD746Cu, func_08AD746C, Word, (Game &game, u32 out, float scale, float next_f0)) {
    u32 result = 0u;
    const Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), next_f0);
    const float first = float_at(game, frame.at(0x0u));
    const float second = float_at(game, frame.at(0x4u));
    const float denominator = (first + second) + 1.0f;
    const float difference = (first - second) + 1.0f;
    const float inverse = 1.0f / denominator;
    scale = hot::psp_mul(scale, inverse);
    const float side = hot::psp_mul(first, scale);
    put_float(game, out + 0x10u, hot::psp_mul(inverse, 0.0f));
    put_float(game, out + 0x4u, side);
    put_float(game, out + 0x8u, hot::psp_mul(scale, 0.0f));
    put_float(game, out + 0xCu, hot::psp_mul(difference, inverse));
    put_float(game, out + 0x0u, side);
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD746C.
GT_FUNCTION(0x08AD74F8u, func_08AD74F8, Word, (Game &game, u32 a0, float f0, float f1)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD746C(game, a0, f0, next_f1);
}

// Builds the five projection terms from a scale and the sine and cosine of an angle.
GT_FUNCTION(0x08AD7504u, func_08AD7504, Word, (Game &game, u32 out, float scale, float next_f0)) {
    u32 result = 0u;
    const Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), next_f0);
    const float second = float_at(game, frame.at(0x4u));
    const float first = float_at(game, frame.at(0x0u));
    const float side = second + 1.0f;
    const float denominator = (second + first) + 1.0f;
    const float difference = (first - second) + 1.0f;
    const float negated = -side;
    const float inverse = 1.0f / denominator;
    scale = hot::psp_mul(scale, inverse);
    put_float(game, out + 0x10u, hot::psp_mul(inverse, 0.0f));
    put_float(game, out + 0x0u, hot::psp_mul(side, scale));
    put_float(game, out + 0x4u, hot::psp_mul(negated, scale));
    put_float(game, out + 0x8u, hot::psp_mul(scale, 0.0f));
    put_float(game, out + 0xCu, hot::psp_mul(difference, inverse));
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7504.
GT_FUNCTION(0x08AD759Cu, func_08AD759C, Word, (Game &game, u32 a0, float f0, float f1)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD7504(game, a0, f0, next_f1);
}

GT_FUNCTION(0x08AD75A8u, func_08AD75A8, Word, (Game &game, u32 out, float scale, float angle, float divisor)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
    const float half_sine = hot::psp_mul(float_at(game, frame.at(0u)), 0.5f);
    const float cosine = float_at(game, frame.at(4u));
    const float complement = 1.0f - cosine;
    const float ratio = half_sine / divisor;
    const float doubled = hot::psp_mul(cosine, -2.0f);
    const float half_complement = hot::psp_mul(complement, 0.5f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    const float edge = hot::psp_mul(half_complement, scale);
    put_float(game, out + 0x10u, hot::psp_mul(difference, inverse));
    put_float(game, out + 0x4u, hot::psp_mul(complement, scale));
    put_float(game, out + 0x8u, edge);
    put_float(game, out + 0xCu, hot::psp_mul(doubled, inverse));
    put_float(game, out + 0x0u, edge);
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD75A8.
GT_FUNCTION(0x08AD7658u, func_08AD7658, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD75A8(game, a0, f0, next_f1, f2);
}

GT_FUNCTION(0x08AD7664u, func_08AD7664, Word, (Game &game, u32 out, float scale, float angle, float divisor)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
    const float half_sine = hot::psp_mul(float_at(game, frame.at(0u)), 0.5f);
    const float cosine = float_at(game, frame.at(4u));
    const float ratio = half_sine / divisor;
    const float negated_sum = -1.0f - cosine;
    const float doubled = hot::psp_mul(cosine, -2.0f);
    const float half_sum = hot::psp_mul(negated_sum, -0.5f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    const float edge = hot::psp_mul(half_sum, scale);
    put_float(game, out + 0x10u, hot::psp_mul(difference, inverse));
    put_float(game, out + 0x4u, hot::psp_mul(negated_sum, scale));
    put_float(game, out + 0x8u, edge);
    put_float(game, out + 0xCu, hot::psp_mul(doubled, inverse));
    put_float(game, out + 0x0u, edge);
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7664.
GT_FUNCTION(0x08AD7724u, func_08AD7724, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD7664(game, a0, f0, next_f1, f2);
}

GT_FUNCTION(0x08AD7730u, func_08AD7730, Word, (Game &game, u32 out, float scale, float angle, float divisor)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
    const float ratio = hot::psp_mul(float_at(game, frame.at(0u)), 0.5f) / divisor;
    const float doubled = hot::psp_mul(float_at(game, frame.at(4u)), -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float negated = -ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    put_float(game, out + 0x10u, hot::psp_mul(difference, inverse));
    put_float(game, out + 0x0u, hot::psp_mul(ratio, scale));
    put_float(game, out + 0x4u, hot::psp_mul(scale, 0.0f));
    put_float(game, out + 0x8u, hot::psp_mul(negated, scale));
    put_float(game, out + 0xCu, hot::psp_mul(doubled, inverse));
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7730.
GT_FUNCTION(0x08AD77E4u, func_08AD77E4, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD7730(game, a0, f0, next_f1, f2);
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD77F0.
GT_FUNCTION(0x08AD792Cu, func_08AD792C, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD77F0(game, a0, f0, next_f1, f2);
}

// Builds the five projection terms from a scale, an angle and an aspect divisor.
GT_FUNCTION(0x08AD7938u, func_08AD7938, Word, (Game &game, u32 out, float scale, float next_f0, float divisor)) {
    u32 result = 0u;
    const Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0x0u), frame.at(0x4u), next_f0);
    const float ratio = hot::psp_mul(float_at(game, frame.at(0x0u)), 0.5f) / divisor;
    const float doubled = hot::psp_mul(float_at(game, frame.at(0x4u)), -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    put_float(game, out + 0x10u, hot::psp_mul(difference, inverse));
    put_float(game, out + 0x4u, hot::psp_mul(doubled, scale));
    put_float(game, out + 0x8u, scale);
    put_float(game, out + 0xCu, hot::psp_mul(doubled, inverse));
    put_float(game, out + 0x0u, scale);
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7938.
GT_FUNCTION(0x08AD79DCu, func_08AD79DC, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD7938(game, a0, f0, next_f1, f2);
}

// Five matrix terms from an angle, a scale and a divisor.
GT_FUNCTION(0x08AD79E8u, func_08AD79E8, Word, (Game &game, u32 out, float scale, float angle, float divisor)) {
    u32 result = 0u;
    Frame frame(game, 0x30u);
    result = func_08B498AC(game, frame.at(0u), frame.at(4u), angle);
    const float ratio = hot::psp_mul(float_at(game, frame.at(0u)), 0.5f) / divisor;
    const float doubled = hot::psp_mul(float_at(game, frame.at(4u)), -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = hot::psp_mul(scale, inverse);
    put_float(game, out + 0x10u, hot::psp_mul(difference, inverse));
    put_float(game, out + 0x0u, hot::psp_mul(difference, scale));
    put_float(game, out + 0x4u, hot::psp_mul(doubled, scale));
    put_float(game, out + 0x8u, hot::psp_mul(sum, scale));
    put_float(game, out + 0xCu, hot::psp_mul(doubled, inverse));
    return result;
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD79E8.
GT_FUNCTION(0x08AD7A94u, func_08AD7A94, Word, (Game &game, u32 a0, float f0, float f1, float f2)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD79E8(game, a0, f0, next_f1, f2);
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7AA0.
GT_FUNCTION(0x08AD7B84u, func_08AD7B84, Word, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD7AA0(game, a0, f0, next_f1, f2, f3);
}

// Scales f13 by the float at self+0x14 and tail-calls 0x08AD7B90.
GT_FUNCTION(0x08AD7C94u, func_08AD7C94, Word, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    const float scale = float_at(game, a0 + 0x14u);
    const float next_f1 = hot::psp_mul(scale, f1);
    return func_08AD7B90(game, a0, f0, next_f1, f2, f3);
}

GT_FUNCTION(0x08AD7CC0u, func_08AD7CC0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CD6FC8u);
    put(game, self + 0x2Cu, 0xC8u);
    put_float(game, self + 0x38u, 1.0f);
    put(game, self + 0x24u, 0u);
    put(game, self + 0x28u, 0u);
    put(game, self + 0x30u, 0u);
    put_float(game, self + 0x34u, 1.0f);
    put(game, self + 0x3Cu, 0u);
    put(game, self + 0x40u, 0u);
    put8(game, self + 0x44u, 0u);
    for (u32 entry = 0; entry < 2u; ++entry) {
        const u32 sub_object = self + 4u + entry * 0x10u;
        func_08AD7CA0(game, sub_object);
        put(game, sub_object, 0u);
    }
}

GT_FUNCTION(0x08AD7DF8u, func_08AD7DF8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6FC8u);
    return 0x08CD6FC8u;
}

GT_FUNCTION(0x08AD7E08u, func_08AD7E08, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD6FC8u);
    return 0x08CD6FC8u;
}

GT_FUNCTION(0x08AD7E18u, func_08AD7E18, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD6FC8u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08AD7EB0u, func_08AD7EB0, Void, (Game &game, u32 object, u32 side, s32 value)) {
    const u32 own = object + side * 16u + 4u;
    const u32 other_side = object + (1u - side) * 16u;
    const s32 own_index = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (own + 5u))))));
    const s32 other_index = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, (other_side + 9u))))));
    const u32 table = word(game, object + 0x24u);
    const u32 other_record = table + (static_cast<u32>(other_index) << 4);
    const u32 record = table + (static_cast<u32>(own_index) << 4);
    const float half_pi = std::bit_cast<float>(0x3FC90FDBu);
    float f6 = half_pi;
    float f3 = 0.0f;
    bool have_ratio = false;
    float ratio = 0.0f;
    if (other_index < 0) {
        f3 = hot::psp_mul(f6, f6);
    } else {
        const s32 own_h2 = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 2u))))));
        if (value < own_h2) {
            const s32 other_h4 = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (other_record + 4u))))));
            ratio = static_cast<float>(value - other_h4) / static_cast<float>(own_h2 - other_h4);
            have_ratio = true;
        } else {
            const s32 own_h4 = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 4u))))));
            f3 = hot::psp_mul(f6, f6);
            if (own_h4 < value) {
                const s32 other_h2 = static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (other_record + 2u))))));
                ratio = static_cast<float>(other_h2 - value) / static_cast<float>(other_h2 - own_h4);
                have_ratio = true;
            }
        }
        if (have_ratio) {
            f6 = hot::psp_mul(ratio, half_pi);
            if (!(0.0f < ratio)) {
                put_float(game, own + 0xCu, 0.0f);
                return;
            }
            f3 = hot::psp_mul(f6, f6);
        }
    }
    const float scale_input = float_at(game, object + 0x3Cu);
    const float f4_raw = static_cast<float>(static_cast<s32>(static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, (record + 6u)))))));
    float f0 = hot::psp_mul(f3, std::bit_cast<float>(0x362E9C4Au));
    f0 = f0 - std::bit_cast<float>(0x394FB221u);
    float f4 = hot::psp_mul(f4_raw, std::bit_cast<float>(0x38800000u));
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 + std::bit_cast<float>(0x3C08873Eu);
    f4 = hot::psp_mul(f4, scale_input);
    f0 = hot::psp_mul(f3, f0);
    f0 = f0 - std::bit_cast<float>(0x3E2AAAA4u);
    f3 = hot::psp_mul(f3, f0);
    f3 = f3 + 1.0f;
    f3 = hot::psp_mul(f6, f3);
    f3 = hot::psp_mul(f3, f4);
    put_float(game, own + 0xCu, std::fabs(f3));
}

} // namespace gt::game
