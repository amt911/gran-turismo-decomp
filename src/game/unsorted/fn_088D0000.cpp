// Functions from 088D0000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// func_088D00B0(self, flag): a state step of an object whose word +0x98 is 2 (else v0 = 2, nothing done): e = func_088DCD28(
// self->+0, self->+0x10) (v0 = 0 and nothing else when 0), mode m = func_088CFC48(self); state word +0x12C (1 <-> 2, 0 -> 1, when m
// is 1 and byte +0x95 is 0); func_088CFEB0(self, e); the phase word +0x9C (0: func_088CF0EC and +0x9C = 1 when m != 0) selects
// the update of +0xB8 / +0xD0 / +0xD4 from func_088CF108 / 168 / B14 / EA60 / F2CC (float f20), +0x130 counts down and +0x134
// counts up to 0x79; in state 2 the words +0xA8 / +0xB0 / +0xDC are refreshed (func_088CFA28, 088CF2CC, 088CF6D8, 088CEF98).
// Then +0xE4 eases toward func_088CEF98(self) by 1/10 (0.1 x difference), func_088CF328 when m is 1; when func_088CFCD4 says so
// the object at +8 gets virtual slot 0xA8(+8, +4, frame{halfword +0x10}, 1, 0, 1) (byte +0x94 = 0), the height record at
// +0xA0..+0xA5 is refreshed from func_088CEF68 / 088984C4 / 08897014 when *flag is set, byte +0x94 moves +0xA8 to +0xAC, and
// with byte +0x95 set the state becomes 3 (+0x130 = 0x78, +0x134 = 0, +0x9C = 1, +0xE4 = 0, func_088CF7DC, func_088CF0EC,
// +0xB0 = +0xAC).
GT_FUNCTION(0x088D00B0u, func_088D00B0, Void, (Game &game, Ptr<Object_088CEA34> self, Ptr<u8> flag)) {
    Frame frame(game, 0x40u);
    if (self->f98 != 2u) return;
    const Ptr<Object_088CF168_1> e = func_088DCD28(game, self->f0, self->f10);
    if (e == 0u) return;
    const u32 m = func_088CFC48(game, self);
    if (m == 1u && self->f95 == 0u) {
        const u32 state = self->f12C;
        if (state == 1u) self->f12C = 2u;
        else if (state == 2u) self->f12C = 1u;
        else if (state == 0u) self->f12C = 1u;
    }
    func_088CFEB0(game, self, e);
    const u32 phase = self->f9C;
    bool main_pass = true;
    if (phase == 0u) {
        if (m == 0u) {
            main_pass = false;
        } else {
            func_088CF0EC(game, self);
            const u32 count = self->f9C;
            self->fB0 = 0u;
            self->f9C = count + 1u;
        }
    } else if (phase != 1u) {
        main_pass = false;
    }
    if (main_pass) {
        const u32 answer = func_088CF108(game, self);
        s32 level = 0;
        if (answer == 0u) level = 2;
        const s32 second_level = signed_of(func_088CF168(game, self, e));
        level = std::max(level, second_level);
        float f20;
        if (level == 0) {
            f20 = func_088CFB14(game, self, e);
            const u32 truncated = truncated_word(f20);
            const u32 current = self->fB8;
            self->fB8 = func_088CF2CC(game, self, current, truncated);
        } else {
            f20 = 0.0f;
            if (level == 2) {
                func_088CEA60(game, self);
                self->fB8 = 0u;
                self->fB4 = 0u;
                self->fD4 = f20;
                self->fD0 = f20;
            }
        }
        func_088CF2E0(game, self, f20);
        u32 active = self->f95;
        u32 amount;
        const auto own_count_down = [&]() { self->f130 -= 1u; };
        if (active == 0u) {
            amount = self->fB8;
            own_count_down();
        } else if (self->f12C == 1u || f20 <= 0.0f) {
            amount = self->fB8;
            own_count_down();
        } else {
            amount = self->fB8;
            if (signed_of(amount) <= 0) {
                own_count_down();
            } else if (signed_of(self->f130) >= 0) {
                own_count_down();
            } else {
                self->f12C = 1u;
            }
        }
        if (signed_of(amount) > 0 && f20 == 0.0f) {
            func_088CF9C4(game, self);
            func_088CEA60(game, self);
            active = self->f95;
        }
        const u32 mode = self->f12C;
        u32 marker = 0u;
        if (active == 0u) {
            self->f134 = 0u;
        } else if (mode != 1u) {
            self->f134 = 0u;
        } else {
            bool counting = signed_of(self->fB8) > 0 || !(f20 == 0.0f);
            bool advance = true;
            if (counting) {
                if (m != mode) {
                    self->f134 = 0u;
                    advance = false;
                }
            }
            if (advance) {
                const u32 ticks = self->f134 + 1u;
                self->f134 = ticks;
                if (!(signed_of(ticks) < 0x79) || m == 1u) {
                    self->f130 = 0x3Cu;
                    self->f12C = 2u;
                    marker = 1u;
                    self->f134 = 0u;
                }
            }
        }
        if (self->f12C == 2u && (m == 1u || marker != 0u)) {
            const u32 chosen = func_088CFA28(game, self);
            const u32 previous = self->fA8;
            self->fA8 = func_088CF2CC(game, self, previous, chosen);
            func_088CF6D8(game, self);
            self->fB0 = func_088CFA28(game, self);
            const float answer_2 = func_088CEF98(game, self);
            self->fDC = answer_2;
            func_088CEA60(game, self);
            if (self->f95 != 0u) func_088CF0EC(game, self);
            else self->f9C = 0u;
        }
    }
    float f20 = self->fE4;
    const float answer_3 = func_088CEF98(game, self);
    float difference = answer_3 - f20;
    difference = hot::psp_mul(difference, std::bit_cast<float>(0x3DCCCCCDu));
    f20 = f20 + difference;
    self->fE4 = f20;
    if (m == 1u) func_088CF328(game, self);
    if (func_088CFCD4(game, self) == 0u) return;
    const u32 id = self->f10;
    const u32 quiet = self->f94;
    put16(game, frame.at(0u), id);
    if (quiet == 0u) {
        const Ptr<Object_0888B208> owner = self->f8;
        call_virtual(game, owner, 0xA8u, {owner, self->f4, frame.at(0u), 1u, 0u, 1u});
    }
    if (*flag != 0u) {
        const u32 measure = func_088CEF68(game, self);
        if (!(signed_of(measure) < signed_of(self->fA0))) {
            const Ptr<Object_08865F04_2> root = self->f0;
            self->fA0 = measure;
            const Ptr<Object_08865F04_2> table = word(game, root + 0x14Cu);
            const u32 record = func_088984C4(game, table, self->f10, 0u);
            const u32 result = CarDriverParameter_physics_pro(game, record + 0x20u);
            const u32 active = self->f95;
            self->fA4 = result;
            self->fA5 = active;
        }
    }
    const u32 active = self->f95;
    if (self->f94 != 0u) {
        const u32 held = self->fA8;
        self->fA8 = 0u;
        self->fAC = held;
    }
    if ((active & 0xFFu) == 0u) {
        return;
    }
    self->f12C = 3u;
    self->f130 = 0x78u;
    self->f134 = 0u;
    func_088CF7DC(game, self);
    self->f9C = 1u;
    self->fE4 = 0.0f;
    func_088CF0EC(game, self);
    const u32 carried = self->fAC;
    self->fB0 = carried;
}

GT_FUNCTION(0x088D04F0u, func_088D04F0, Void, (Game &game, Ptr<Object_088D04F0> a0)) {
    a0->f4 = 0.0f;
    a0->f0 = 0.0f;
}

GT_FUNCTION(0x088D04FCu, func_088D04FC, Void, (Game &game, Ptr<Object_088D04FC> a0, Ptr<Object_088D04F0> a1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = a1->f4;
    kept_f1 = a1->f0;
    a0->f4 = bits_of(kept_f0);
    a0->f0 = bits_of(kept_f1);
}

// func_088D0514(table): clears the two 16-word arrays and resets the four records +0x80..+0x98
// (func_088D04F0).
GT_FUNCTION(0x088D0514u, func_088D0514, Void, (Game &game, Ptr<Object_088D0514> self)) {
    for (u32 i = 0u; i < 16u; ++i) {
        self->f0[i] = 0u;
        self->f40[i] = 0u;
    }
      // the loop pointer, then each call's result, as the original leaves v0
    {
        Frame frame(game, 0x10u);
        for (const u32 at : {128u, 136u, 144u}) func_088D04F0(game, self + at);
    }
    func_088D04F0(game, address_of(self->f98));
}

GT_FUNCTION(0x088D0570u, func_088D0570, Void, (Game &game, u32 a0)) {
    func_088D0514(game, a0);
}

GT_FUNCTION(0x088D0578u, func_088D0578, Void, (Game &game, u32 a0)) {
    func_088D0514(game, a0);
}

// func_088D0580(this, i, x): the float table at +0x0, entry i.
GT_FUNCTION(0x088D0580u, func_088D0580, Void, (Game &game, Ptr<u32> a0, u32 a1, float f0)) {
    a0[a1] = std::bit_cast<u32>(f0);
}

// func_088D05BC(this, a, b): the value of func_088DCD28(a, b)'s virtual +0x1C, offered (func_088D04FC) to
// the two maxima at +0x80 and +0x88 it exceeds, with func_088DA788(a, b)'s word beside it.
GT_FUNCTION(0x088D05BCu, func_088D05BC, Void, (Game &game, Ptr<Object_088D0514> self, Ptr<Object_08865F04_2> a, u32 b)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_088D05BC_object> object = func_088DCD28(game, a, b);
    const float value = call_pointer(game, object->f0->f1C, {object}).f0;
    put(game, frame.at(0u), std::bit_cast<u32>(value));
    const Ptr<u32> extra = func_088DA788(game, a, b);
    put(game, frame.at(4u), *extra);
    float current = float_at(game, frame.at(0u));
    if (float_of(self->f80.f0) < current) {
        (void)func_088D04FC(game, address_of(self->f80), frame.at(0u));
        current = float_at(game, frame.at(0u));
    }
    if (float_of(self->f88.f0) < current) (void)func_088D04FC(game, address_of(self->f88), frame.at(0u));
}

GT_FUNCTION(0x088D06A4u, func_088D06A4, Word, (Game &)) {
    return 464u;
}

// func_088D089C(this): +0x1C = +0x18 and +0x20 = +0x0.
GT_FUNCTION(0x088D089Cu, func_088D089C, Void, (Game &game, Ptr<Object_088D089C> self)) {
    self->f1C = self->f18;
    self->f20 = self->f0;
}

GT_FUNCTION(0x088D08B0u, func_088D08B0, Void, (Game &game, Ptr<Object_088D08B0> self)) {
    self->f24 = 0u;
}

// func_088D0918(this): the byte at +0x26 = 1 (v0 = 1).
GT_FUNCTION(0x088D0918u, func_088D0918, Void, (Game &game, Ptr<Object_088D0918> a0)) {
    a0->f26 = 1u;
}

// func_088D0924(this, value) -> the old value of +0x40, which moves to +0x44 (+0x40 = value).
GT_FUNCTION(0x088D0924u, func_088D0924, Void, (Game &game, Ptr<Object_088D0924> a0, u32 a1)) {
    const u32 old = a0->f40;
    a0->f40 = a1;
    a0->f44 = old;
}

// Records sample `value` (a2) in slot `index` (a1) of the table at self: slot + 0x100 = value, slot + 0xC0 = value - word(self + 0x70)
// (minus slot + 0xBC when index > 0). slot + 0x144 takes that delta when it is smaller (unsigned); v0 = 1 when it did.
GT_FUNCTION(0x088D0934u, func_088D0934, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 index, u32 value)) {
    u32 answer = 0u;
    const u32 sample = value - self->f70;
    self->f100[index] = value;
    self->fC0[index] = sample;
    u32 delta = sample;
    if (static_cast<s32>(index) > 0) delta = sample - self->f80[index + 15u];
    answer = delta < self->f144[index] ? 1u : 0u;
    if (answer != 0u) self->f144[index] = delta;
}

// Leaves.
GT_FUNCTION(0x088D0974u, func_088D0974, Word, (Game &, Ptr<Object_0888C228_1>, u32 a1, u32 a2)) {
    return a1 - a2;
}

GT_FUNCTION(0x088D097Cu, func_088D097C, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 extra = self->f70;
    self->f78 = func_088D0974(game, self, a1, extra);
}

// func_088D09A8(this, i) -> the difference of the words i and i-1 of the table at +0xBC (the first
// word alone for i = 0).
GT_FUNCTION(0x088D09A8u, func_088D09A8, Word, (Game &game, Ptr<Object_0888C228_1> self, u32 i)) {
    u32 kept_v1 = 0u;
    if (i == 0u) {
        return self->fC0[0u];
    }
    kept_v1 = self->f80[i + 15u];
    return self->fC0[i] - kept_v1;
}

// func_088D09CC(this) -> the word at +0x194 when the flag byte at +0x27 is set, else 0x481907FF.
GT_FUNCTION(0x088D09CCu, func_088D09CC, Word, (Game &game, Ptr<Object_0888C228_1> a0)) {
    return a0->f27 != 0u ? u32(a0->f194) : 0x481907FFu;
}

GT_FUNCTION(0x088D0A14u, func_088D0A14, Void, (Game &game, Ptr<Object_0888C228_1> self, Ptr<Object_08898918_1> a1)) {
    Frame frame(game, 0x10u);
    const float next_f0 = self->fC;
    const u32 previous = self->f2C;
    const u32 current = func_088FB1B4(game, a1, next_f0);
    self->f2C = current;
    if (previous != current) {
        self->f34 = 1u;
        self->f30 = previous;
    }
}

// Byte state machine on the object at a0: when the byte at +0x24 is set, the byte at +0x198 is copied to +0x199;
// if it was below 2 it becomes 0, otherwise it becomes 1. v0 = the old byte (1 in the second case); v1 = (old < 2).
GT_FUNCTION(0x088D0AD8u, func_088D0AD8, Void, (Game &game, Ptr<Object_0888C228_1> self)) {
    u32 answer = 0u;
    answer = self->f24;
    if (answer == 0u) return;
    const u32 state = self->f198;
    self->f199 = state;
    if (state < 2u) {
        self->f198 = 0u;
        return;
    }
    self->f198 = 1u;
}

// 0x088D0CCC (a0 = the output object, a1 = an index the first callee reads, a2 = a value): 0x088DCD28(a2, a1) names
// an object; its virtual at vtable +0x8C gives a count, and for every index below it the virtual at vtable +0x90
// runs: a non-zero answer increments the word at +0x5C of the output, a zero answer lowers the flag (s4) to 0. The
// byte at +0x5B becomes the flag, and v0 = the last virtual answer or the incremented counter.
GT_FUNCTION(0x088D0CCCu, func_088D0CCC, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 a1, Ptr<Object_08865F04_2> a2)) {
    u32 answer_3 = 0u;
    u32 answer_2 = 0u;
    Frame frame(game, 0x20u);
    const Ptr<Object_088D0CCC_object> object = func_088DCD28(game, a2, a1);
    u32 flag = 1u;
    answer_2 = call_pointer(game, object->f0->f8C, {object}).v0;
    if (static_cast<s32>(answer_2) > 0) {  // blez: the signed count
        const u32 count = answer_2;
        for (u32 index = 0u; index != count; ++index) {
            // the vtable word is reloaded every iteration (the loop's back-branch delay slot)
            const u32 answer = call_pointer(game, object->f0->f90, {object, index}).v0;
            if (answer != 0u) {
                answer_3 = self->f5C + 1u;
                self->f5C = answer_3;
            } else {
                flag = 0u;
            }
        }
    }
    self->f5B = static_cast<u8>(flag);
}

GT_FUNCTION(0x088D0D78u, func_088D0D78, Void, (Game &game, Ptr<Object_0888C228_1> self, u32 a1, Ptr<Object_08865F04_2> argument_value)) {
    Frame frame(game, 0x10u);
    self->f59 = self->f58;
    const Ptr<Object_088D0D78_object> object = func_088DCD28(game, argument_value, a1);
    if (object != 0u) self->f58 = call_pointer(game, object->f0->f20, {object}).v0;
}

// When *gate is set and self's measured value (+0x18, +0) reaches its limit (+0x1C, +0x20), converts up to four fixed-point values of
// source and marks self (+0x5A) and re-fills the slot (+0x184) for each one that hits while the slot holds 0x481907FF.
GT_FUNCTION(0x088D0DC4u, func_088D0DC4, Void, (Game &game, Ptr<Object_0888C228_1> self, u32, Ptr<Object_08865F04_2> source, Ptr<u8> gate, Ptr<Object_08898918_1> converter)) {
    const u32 enabled = *gate;
    Frame frame(game, 0x40u);
    if (enabled == 0u) return;

    float limit = static_cast<float>(signed_of(self->f1C));
    const float limit_scale = func_088FB028(game, pointer_cast<Object_088FB028>(converter));
    limit = psp_mul(limit, limit_scale);
    float measure = static_cast<float>(signed_of(self->f18));
    limit = limit + self->f20;
    const float measure_scale = func_088FB028(game, pointer_cast<Object_088FB028>(converter));
    measure = psp_mul(measure, measure_scale);
    measure = measure + self->f0;
    if (measure < limit) return;

    for (u32 index = 0u; index != 4u; ++index) {
        const u32 raw = func_088D6218(game, address_of(source->f4[0u]), index);
        const float value = static_cast<float>(signed_of(raw));
        if (value < 0.0f) continue;
        const float scaled = func_088FB0C8(game, converter, value);
        const u32 hit = func_088FB144(game, pointer_cast<Object_088FB144>(converter), scaled, self->f4, self->f0);
        if (signed_of(hit) <= 0) continue;
        const Ptr<Object_088D0DC4_slot> slot = address_of(self->f184[index]);
        if (slot->f0 != 0x481907FFu) continue;
        const float second = self->f4;
        const float first = self->f0;
        self->f5A = 1u;
        const float rescaled = func_088FB17C(game, converter, scaled, second, first);
        const u32 next = func_088D0C80(game, self, gate, rescaled);
        slot->f0 = next;
    }
}

// 0x088D0F38: descends a2's +0x14C object to its +0x40 object and calls that object's vtable entry at +0x1C; the
// result's own vtable entry at +0x28 is called and its result returned, 0 when either object or that result is null.
GT_FUNCTION(0x088D0F38u, func_088D0F38, Word, (Game &game, Ptr<Object_0888C228_1>, u32 a1, Ptr<Object_08865F04_2> a2)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    const Ptr<Object_08865F04_2> owner = word(game, a2 + 0x14Cu);
    if (owner != 0u) {
        const Ptr<Object_088984E4> object = word(game, owner + 0x40u);
        if (object != 0u) {
            const Ptr<Object_088D0F38_inner> inner = call_pointer(game, object->f0->f1C, {object, a1}).v0;
            if (inner != 0u) result = call_pointer(game, inner->f0->f28, {inner}).v0;
        }
    }
    return result;
}

// func_088D0F98(a, b, wrap) -> (whole steps, remainder) of b - a for (int, float) pairs, borrowing one
// `wrap` when the fraction has the other sign.
GT_FUNCTION(0x088D0F98u, func_088D0F98, DoubleWord, (Game &game, Ptr<Object_088D0F98> a, Ptr<Object_088D0F98_1> b, float f0)) {
    auto steps = static_cast<s32>(b->f0 - a->f0);
    float fraction = b->f4 - a->f4;
    if (steps > 0) {
        if (!(0.0f <= fraction)) {
            fraction = fraction + f0;
            --steps;
        }
    } else if (steps < 0) {
        if (0.0f < fraction) {
            fraction = fraction - f0;
            ++steps;
        }
    }
    return pair(static_cast<u32>(steps), std::bit_cast<u32>(fraction));
}

// func_088D09A8 with other constants:
GT_FUNCTION(0x088D1010u, func_088D1010, Word, (Game &game, Ptr<Object_088D1010> self, u32 i)) {
    u32 kept_v1 = 0u;
    if (i == 0u) {
        return word(game, self + 0x80u);
    }
    const u32 base = (i << 2) + self;
    kept_v1 = self->f7C[i];
    return word(game, base + 0x80u) - kept_v1;
}

// func_088D176C(source = a0, dest = a1): 0x1CC bytes at source go to dest (16-byte turns of four loads and four stores up to 0x1C0, then three words; with swl/swr stores, i.e. byte-exact unaligned ones, when either address is not word aligned). v0 = dest + func_088D06A4() (a constant 0x1D0).
// Branches the routes do not take (checked against the asm by hand): the unaligned arm (the swl/swr stores); source and destination were always word aligned.
GT_FUNCTION(0x088D176Cu, func_088D176C, Word, (Game &game, Ptr<Object_088D176C> source, Ptr<Object_088A220C_2> dest)) {
    const Frame original_frame(game, 0x10u);
    const bool unaligned = ((source | dest) & 3u) != 0u;
    auto store = [&](Ptr<Object_088D176C_address_store> address, u32 value) {
        if (unaligned) {
            for (unsigned i = 0u; i < 4u; ++i) put8(game, address + i, static_cast<u8>(value >> (8u * i)));
        } else {
            address->f0 = value;
        }
    };
    for (u32 offset = 0u; offset < 0x1C0u; offset += 0x10u) {
        const u32 w0 = word(game, source + offset);
        const u32 w1 = word(game, source + offset + 4u);
        const u32 w2 = word(game, source + offset + 8u);
        const u32 w3 = word(game, source + offset + 0xCu);
        store(dest + offset, w0);
        store(dest + offset + 4u, w1);
        store(dest + offset + 8u, w2);
        store(dest + offset + 0xCu, w3);
    }
    const u32 t0 = source->f1C0;
    const u32 t1 = source->f1C4;
    const u32 t2 = source->f1C8;
    if (unaligned) {
        store(address_of(dest->f1C0), t0);
        store(address_of(dest->f1C4), t1);
        store(address_of(dest->f1C8), t2);
    } else {
        dest->f1C8.f0 = t2;
        dest->f1C0.f0 = t0;
        dest->f1C4.f0 = t1;
    }
    const u32 size = func_088D06A4(game);
    return dest + size;
}

// Resets the animation state at `self` (+0x19C..+0x1CC, +0x24/+0x34/+0x5A/+0x5B/+0x28/+0x5C) from `vector`, transforms a copy
// of it and runs the step functions; unless byte +0x27 or +0x25 is 1, ends with 0x088D10E4, 0x088D1034 and 0x088D0AD8.
GT_FUNCTION(0x088D1858u, func_088D1858, Void, (Game &game, Ptr<Object_0888C228_1> self, Ptr<Vector4> vector, Ptr<Object_088D1858_2> context, Ptr<Object_08898918_1> clock, Ptr<Object_08865F04_2> converter, u32 source)) {
    Frame frame(game, 0x50u);
    const Ptr<Vector4> from = address_of(self->f19C);
    const Ptr<Vector4> target = address_of(self->f1AC);
    const Ptr<Object_088D1858_result> result = address_of(self->f1BC);
    target->x = self->f19C.x;
    self->f10 = self->f14;
    self->f4 = self->f0;
    target->y = from->y;
    target->z = from->z;
    target->w = from->w;
    self->f24 = 0u;
    self->f34 = 0u;
    self->f28 = 0.0f;
    self->f5A = 0u;
    self->f5B = 0u;
    self->f5C = 0u;
    const u32 saved = self->f2C;
    from->x = vector->x;
    from->y = vector->y;
    put_float(game, frame.at(0x14u), vector->y);
    from->z = vector->z;
    put_float(game, frame.at(0x18u), vector->z);
    from->w = vector->w;
    put_float(game, frame.at(0x1Cu), vector->w);
    put_float(game, frame.at(0x10u), self->f19C.x);
    func_08B4A8D4(game, frame.at(0x10u), frame.at(0x10u), address_of(target->x));
    self->f1BC.f0 = float_at(game, frame.at(0x10u));
    result->f4 = float_at(game, frame.at(0x14u));
    result->f8 = float_at(game, frame.at(0x18u));
    result->fC = float_at(game, frame.at(0x1Cu));
    put_float(game, frame.at(0u), vector->x);
    put_float(game, frame.at(4u), vector->y);
    put_float(game, frame.at(8u), vector->z);
    put_float(game, frame.at(0xCu), vector->w);
    func_088D0B0C(game, self, frame.at(0u), clock);
    func_088D0A14(game, self, clock);
    func_088D0A60(game, self, clock);
    func_088D12AC(game, self, converter, source, clock);
    if (func_088D0AB4(game, self) != 0u) func_088DB0AC(game, converter, source);
    func_088D13E0(game, self, source, converter, clock);
    func_088D0D78(game, self, source, converter);
    func_088D0DC4(game, self, source, converter, address_of(context->f0[0u].f0), clock);
    func_088D0CCC(game, self, source, converter);
    if (self->f27 == 1u) return;
    if (self->f25 == 1u) return;
    func_088D10E4(game, self, address_of(context->f0[0u].f0), converter, source, static_cast<s32>(saved));
    func_088D1034(game, self, address_of(context->f0[0u].f0), clock, saved);
    func_088D0AD8(game, self);
}

// func_088D1A90(state): resets a race-state record — counters and flags cleared, +0x50 = 1, +0x8 = 1, the
// ready bytes +0x58 / +0x59 = 1, the sixteen best times (+0xC0) and four lap times (+0x184) = 0x481907FF
// ("no time"), their companions cleared.
GT_FUNCTION(0x088D1A90u, func_088D1A90, Void, (Game &game, Ptr<Object_0888C228_1> self)) {
    constexpr u32 kNoTime = 0x481907FFu;
    self->f50 = 1.0f;
    self->f59 = 1u;
    for (const u32 at : {0u, 4u}) put(game, self + at, 0u);
    self->f8 = 1u;
    for (const u32 at : {12u, 40u, 16u, 20u, 24u, 28u, 32u}) put(game, self + at, 0u);
    for (u32 at = 36u; at <= 39u; ++at) put8(game, self + at, 0u);
    self->f2C = 0u;
    self->f30 = 0u;
    self->f34 = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    self->f40 = 0u;
    self->f44 = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f54 = 0u;
    self->f58 = 1u;
    self->f5A = 0u;
    self->f5B = 0u;
    for (u32 at = 92u; at <= 116u; at += 4u) put(game, self + at, 0u);
    self->f78 = kNoTime;
    for (u32 i = 0u; i < 16u; ++i) {
        self->fC0[i] = kNoTime;
        self->f100[i] = 0u;
    }
    self->f140 = 0u;
    self->f194 = 0u;
    self->f198 = 0u;
    self->f199 = 0u;
    for (u32 at = 412u; at <= 456u; at += 4u) put(game, self + at, 0u);
    for (u32 i = 0u; i < 4u; ++i) self->f184[i].f0 = kNoTime;
}

// func_088D1BD0(object = a0, vector = a1, a2, source = a3, t0, f12 = step): vector[1] += 3.0f; r = func_088FBA1C(source, vector, sp + 0xC) (the frame words at +0xC / +0x10 start as 0 / -1); when r >= 0 object[0] and object[1] = r (0.0f when r is not above zero), g = func_088FAFD8(source), and when func_088FB100(source, 0, f12 = object[0], f13 = g) is above zero the four words +0x10 .. +0x1C are 1. With step != 0: n = trunc(step / func_088FB028(source)) + (step > 0) goes to the four words, otherwise nothing (step == 0 leaves them); with byte t0 == 1 the four words are zeroed. Then v = func_088FB1B4(source, f12 = object[0]) goes to object[0x30] and [0x2C], func_088D201C(a2) to [0x70] and the four words +0x184 .. +0x190 become 0x481907FF (v0).
// Branches the routes do not take (checked against the asm by hand): step != 0 (the func_088FB028 division and the count) and mode == 1 (the four words zeroed); r < 0 (the object[0] block skipped).
GT_FUNCTION(0x088D1BD0u, func_088D1BD0, Word, (Game &game, Ptr<Object_0888C228_1> object, Ptr<Vector3> vector, u32 a2, Ptr<Object_08898918_1> source, u32 a4, float step)) {
    Frame frame(game, 0x50);
    const u32 mode = a4 & 0xFFu;
    vector->y += std::bit_cast<float>(0x40400000u);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), 0u);
    const float r = func_088FBA1C(game, source, vector, frame.at(0xCu));
    if (0.0f <= r) {
        const float clipped = (0.0f < r) ? r : 0.0f;
        object->f0 = clipped;
        object->f4 = clipped;
        const float f20 = object->f0;
        const float g = func_088FAFD8(game, source);
        const float h = func_088FB100(game, pointer_cast<Object_088FB100>(source), 0u, f20, g);
        if (0.0f < h) {
            object->f1C = 1u;
            object->f10 = 1u;
            object->f14 = 1u;
            object->f18 = 1u;
        }
    }
    if (!(step == 0.0f)) {
        const float scale = func_088FB028(game, pointer_cast<Object_088FB028>(source));
        const float quotient = step / scale;
        u32 count = truncated_word(quotient);
        if (0.0f < step) ++count;
        object->f10 = count;
        object->f1C = count;
        object->f18 = count;
        object->f14 = count;
    }
    if (mode == 1u) {
        object->f1C = 0u;
        object->f18 = 0u;
        object->f14 = 0u;
        object->f10 = 0u;
    }
    const u32 made = func_088FB1B4(game, source, object->f0);
    object->f30 = made;
    object->f2C = made;
    const u32 third = func_088D201C(game, a2);
    object->f70 = third;
    for (u32 i = 0u; i < 4u; ++i) object->f184[i].f0 = 0x481907FFu;
    return 0x481907FFu;
}

GT_FUNCTION(0x088D1D90u, func_088D1D90, Word, (Game &game, Ptr<Object_088D1D90> a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = 0xFFFFFFFFu;
    a0->f8 = kept_v1;
    a0->f4 = 0x481907FFu;
    a0->f0 = 0u;
    return 0x481907FFu;
}

// If the signed word at +8 of a0 is below a3, stores a3, a1 and a2 at +8, +0 and +4 and returns 0; otherwise returns -1 when that word differs from a3, else 1.
GT_FUNCTION(0x088D1DCCu, func_088D1DCC, Word, (Game &game, Ptr<Object_088D1D90> self, u32 a1, u32 a2, u32 a3)) {
    const u32 current = self->f8;
    if (static_cast<s32>(current) < static_cast<s32>(a3)) {
        self->f8 = a3;
        self->f0 = a1;
        self->f4 = a2;
        return 0u;
    }
    return (current ^ a3) != 0u ? 0xFFFFFFFFu : 1u;
}

GT_FUNCTION(0x088D1E04u, func_088D1E04, Void, (Game &)) {
}

GT_FUNCTION(0x088D1E0Cu, func_088D1E0C, Void, (Game &)) {
}

// func_088D1E14(this): func_088D1D90 on this + 0x22C, on the 16 12-byte entries from +0x238, and (tail call) on +0x2F8.
GT_FUNCTION(0x088D1E14u, func_088D1E14, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    {
        Frame frame(game, 0x20u);
        (void)func_088D1D90(game, address_of(self->f22C));
        for (u32 k = 0u; k < 16u; ++k) (void)func_088D1D90(game, address_of(self->f238[k]));
    }
    return func_088D1D90(game, address_of(self->f238[16u]));
}

GT_FUNCTION(0x088D1E78u, func_088D1E78, Void, (Game &)) {
}

// func_088D1E80(this): func_088D1D90 on the 16 entries of 12 bytes from +0xC and from +0x14C (the word at +0xCC + 4 i cleared), then on
// +0x20C, (+0x218 = 0) and +0x220 (tail call).
GT_FUNCTION(0x088D1E80u, func_088D1E80, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    {
        Frame frame(game, 0x20u);
        for (u32 k = 0u; k < 16u; ++k) {
            (void)func_088D1D90(game, address_of(self->fC[k]));
            self->fCC[k] = 0u;
            (void)func_088D1D90(game, address_of(self->f14C[k]));
        }
        (void)func_088D1D90(game, address_of(self->f14C[16u]));
        self->f218 = 0u;
    }
    return func_088D1D90(game, address_of(self->f220));
}

GT_FUNCTION(0x088D1F14u, func_088D1F14, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    self->f310 = 0u;
    self->f0[0u].f0 = 0u;
    for (const u32 offset : {4u, 772u, 776u, 780u}) put(game, self + offset, 0u);
    return func_088D1E80(game, self);
}

// func_088D1F30(this): func_088D1E14(this), func_088D1F14(this), +0x8 = 0; func_088D1F14(this): the members cleared (+0x310,
// byte +0x0, +0x4, +0x304, +0x308, +0x30C), then func_088D1E80(this) (tail call).
GT_FUNCTION(0x088D1F30u, func_088D1F30, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_088D1E14(game, self);
        (void)(result = func_088D1F14(game, self));
    }
    self->f0[0u].f8 = 0u;
    return result;
}

GT_FUNCTION(0x088D1F60u, func_088D1F60, Void, (Game &)) {
}

// func_088D1F68(counter, n): adds n to the word at +0x4 when the byte at +0x0 is set.
GT_FUNCTION(0x088D1F68u, func_088D1F68, Void, (Game &game, Ptr<Object_088D1858_2> counter, u32 a1)) {
    u32 answer = 0u;
    const u32 enabled = counter->f0[0u].f0;
    if (enabled == 0u) return;
    answer = counter->f0[0u].f4 + a1;
    counter->f0[0u].f4 = answer;
}

// func_088D1F88(this, i) -> bit i of the mask at +8 for i 0..3, else 0.
GT_FUNCTION(0x088D1F88u, func_088D1F88, Word, (Game &game, Ptr<Object_088D1F88> a0, u32 a1)) {
    const auto i = static_cast<s32>(a1);
    return (i >= 0 && i < 4) ? (a0->f8[i >> 5] >> (i & 31)) & 1u : 0u;
}

// func_088D1FBC(this, bit, on): the bit set +0x8 — `on` sets bit (only 0..3), otherwise it is cleared.
GT_FUNCTION(0x088D1FBCu, func_088D1FBC, Void, (Game &game, Ptr<Object_088D1858_2> self, u32 bit, u32 a2)) {
    const Ptr<u32> at = self + 8u + 4u * static_cast<u32>(static_cast<s32>(bit) >> 5);
    if ((a2 & 255u) == 0u) {
        *at &= ~(1u << (bit & 31u));
        return;
    }
    if (static_cast<s32>(bit) < 0 || static_cast<s32>(bit) >= 4) return;
    *at |= (1u << bit);
}

// 0x088D201C (a0 = object): the word at +4 counts hundredths of a second; /100 and then /60 split it into minutes and a
// remainder, and v0 returns minutes*1000 + (remainder*1000)/60.
GT_FUNCTION(0x088D201Cu, func_088D201C, Word, (Game &game, Ptr<Object_088D201C> a0)) {
    const u32 hundredths_of_second = a0->f4;
    const u32 hundredths = static_cast<u32>((static_cast<u64>(hundredths_of_second) * 0x51EB851Fu) >> 32) >> 4;
    const u32 minutes = static_cast<u32>((static_cast<u64>(hundredths) * 0x88888889u) >> 32) >> 5;
    const u32 remainder = hundredths - minutes * 60u;
    const u32 remainder_ms =
        static_cast<u32>((static_cast<u64>(remainder * 1000u) * 0x88888889u) >> 32) >> 5;
    return minutes * 1000u + remainder_ms;
}

// func_088D2090() -> 501.
GT_FUNCTION(0x088D2090u, func_088D2090, Word, (Game &)) {
    return 501u;
}

// func_088D26B4(this, x, i) -> the edge of input i: func_088D26A0 on its 12-byte state (+0xC + 12 i) feeds
// the held counter +0xCC + 4 i (counting up while pressed) and the latch +0x10C; 1 on a fresh press, -1 while
// held or latched, 0 when released; then func_088D1DAC(+0x14C + 12 i, x).
GT_FUNCTION(0x088D26B4u, func_088D26B4, Word, (Game &game, Ptr<Object_088D1858_2> self, Ptr<Object_088D1D90> x, u32 i)) {
    Frame frame(game, 0x20u);
    const u32 state = func_088D26A0(game, address_of(self->fC[i]), x);
    u32 result = 0u;
    if (state == 0u) {
        self->f10C[i] = 0u;
        self->fCC[i] = 0u;
    } else if (state == 1u) {
        result = self->fCC[i] + 1u;
        self->fCC[i] = result;
    } else if (self->fCC[i] != 0u || self->f10C[i] != 0u) {
        result = 0xFFFFFFFFu;
    } else {
        result = 1u;
        self->f10C[i] = 1u;
    }
    (void)func_088D1DAC(game, address_of(self->f14C[i]), x);
    return result;
}

// func_088D2774(this, x) -> the lap step: func_088D26A0 of +0x20C gives 1 (count +0x218 up, returned), 0
// (both counters reset, 0) or else -1 — 1 the first time +0x21C is set; then x goes to +0x220
// (func_088D1DAC).
GT_FUNCTION(0x088D2774u, func_088D2774, Word, (Game &game, Ptr<Object_088D1858_2> self, Ptr<Object_088D1D90> x)) {
    Frame frame(game, 0x10u);
    const u32 state = func_088D26A0(game, address_of(self->f14C[16u]), x);
    u32 step = 0u;
    if (state == 0u) {
        self->f218 = 0u;
        self->f21C = 0u;
    } else if (state == 1u) {
        step = self->f218 + 1u;
        self->f218 = step;
    } else {
        step = 0xFFFFFFFFu;
        if (self->f218 == 0u && self->f21C == 0u) {
            step = 1u;
            self->f21C = 1u;
        }
    }
    (void)func_088D1DAC(game, address_of(self->f220), x);
    return step;
}

// func_088D2808(this, list, const entry *e, i) -> whether i is in range of the slots +0x22C: then the slot
// list +0x2F8 and the slot get e (func_088D1DAC), and each listed car (func_088DA880 count, func_088DF13C)
// its entry +0x80 + 4i into 12-byte records from +0x238.
GT_FUNCTION(0x088D2808u, func_088D2808, Void, (Game &game, Ptr<Object_088D2808> self, Ptr<Object_08865F04_2> list, Ptr<Object_088D2808_2> entry, u32 i)) {
    const Ptr<Object_088D1D90> slots = address_of(self->f22C);
    if (!(i < slots->f4)) return;
    Frame frame(game, 0x40u);
    (void)func_088D1DAC(game, address_of(self->f2F8), slots);
    put(game, frame.at(12u), entry->f0);
    put(game, frame.at(16u), i);
    put(game, frame.at(20u), entry->f8);
    (void)func_088D1DAC(game, slots, frame.at(12u));
    Ptr<Object_088D1D90> record = address_of(self->f238);
    for (u32 k = 0u; !(static_cast<s32>(func_088DA880(game, list)) < static_cast<s32>(k)); ++k, ++record) {
        const u32 car = entry->f0;
        const Ptr<Object_088D2808_table> table = func_088DF13C(game, list, car);
        put(game, frame.at(0u), car);
        put(game, frame.at(4u), table->f80[k]);
        put(game, frame.at(8u), entry->f8);
        (void)func_088D1DAC(game, record, frame.at(0u));
    }
}

// 0x088D2904 (a0 = self): clears self+8, runs 0x088D1D90 on the 16 twelve-byte slots from +0xC, on the 16 from +0x14C,
// on +0x20C, +0x220, +0x22C, on the 16 from +0x238 and on +0x2F8, then tail-calls 0x088D1F30(self).
GT_FUNCTION(0x088D2904u, func_088D2904, Word, (Game &game, Ptr<Object_088D1858_2> self)) {
    Frame frame(game, 0x10u);
    self->f0[0u].f8 = 0u;
    for (u32 i = 0; i < 16u; ++i) func_088D1D90(game, address_of(self->fC[i]));
    for (u32 i = 0; i < 16u; ++i) func_088D1D90(game, address_of(self->f14C[i]));
    func_088D1D90(game, address_of(self->f14C[16u]));
    func_088D1D90(game, address_of(self->f220));
    func_088D1D90(game, address_of(self->f22C));
    for (u32 i = 0; i < 16u; ++i) func_088D1D90(game, address_of(self->f238[i]));
    func_088D1D90(game, address_of(self->f238[16u]));
    frame.close();
    return func_088D1F30(game, self);
}

// func_088D29B0(this): +0x8 = 0; func_088D1D90 on the 16 entries from +0xC, from +0x14C, +0x20C, +0x220, +0x22C, the 16 from +0x238, +0x2F8; then
// func_088D1F30(this) (tail call).
GT_FUNCTION(0x088D29B0u, func_088D29B0, Void, (Game &game, Ptr<Object_088D1858_2> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0[0u].f8 = 0u;
        for (u32 k = 0u; k < 16u; ++k) (void)func_088D1D90(game, address_of(self->fC[k]));
        for (u32 k = 0u; k < 16u; ++k) (void)func_088D1D90(game, address_of(self->f14C[k]));
        for (const u32 offset : {524u, 544u, 556u}) (void)func_088D1D90(game, self + offset);
        for (u32 k = 0u; k < 16u; ++k) (void)func_088D1D90(game, address_of(self->f238[k]));
        (void)func_088D1D90(game, address_of(self->f238[16u]));
    }
    func_088D1F30(game, self);
}

GT_FUNCTION(0x088D2A5Cu, func_088D2A5C, Void, (Game &game, Ptr<Object_088D2A5C> self, u32 second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

GT_FUNCTION(0x088D2A68u, func_088D2A68, Void, (Game &game, Ptr<Object_088D2A68> self, Ptr<Object_08865F04_2> second, u32 first)) {
    self->f4 = first;
    self->f0 = second;
}

// func_088D2A74(_, k) -> whether k is 1, 3, 4 or 6.
GT_FUNCTION(0x088D2A74u, func_088D2A74, Word, (Game &, Ptr<Object_088D2A74>, u32 k)) {
    return (k == 1u || k == 3u || k == 4u || k == 6u) ? 1u : 0u;
}

// func_088D2AB0(-, kind) -> 0 for kinds 1, 3, 6 and 9, else 1.
GT_FUNCTION(0x088D2AB0u, func_088D2AB0, Word, (Game &, Ptr<Object_088D2A74>, u32 kind)) {
    return (kind == 1u || kind == 3u || kind == 6u || kind == 9u) ? 0u : 1u;
}

// func_088D2AEC(_, i) -> whether the word +0x14 of the 24-byte entry i of the table at 0x08CDD244 is 0.
GT_FUNCTION(0x088D2AECu, func_088D2AEC, Word, (Game &game, Ptr<Object_088D2A74>, u32 a1)) {
    return word(game, 0x08CDD244u + a1 * 24u + 20u) == 0u ? 1u : 0u;
}

// func_088D2B10(_, i) -> whether the word +0x4 of entry i of the table kEventTable is 0.
GT_FUNCTION(0x088D2B10u, func_088D2B10, Word, (Game &game, Ptr<Object_088D2A74>, u32 a1)) {
    constexpr u32 kEventTable = 0x08CDD244u;
    return word(game, kEventTable + 24u * a1 + 4u) == 0u ? 1u : 0u;
}

GT_FUNCTION(0x088D2BB8u, func_088D2BB8, Void, (Game &game, Ptr<Object_088D2BB8> self, u32 value)) {
    self->f0 = value;
}

GT_FUNCTION(0x088D2BC0u, func_088D2BC0, Void, (Game &game, Ptr<Object_088D2BC0> self, Ptr<Object_08865F04_2> value)) {
    self->f0 = value;
}

GT_FUNCTION(0x088D2C28u, func_088D2C28, Float, (Game &game, Ptr<Object_088C9544_1> self)) {
    return func_088DA460(game, self->f0);
}

GT_FUNCTION(0x088D2D08u, func_088D2D08, Float, (Game &game, u32 a0, u32 a1, float f0)) {
    return func_088D2C8C(game, a0, a1, f0);
}

// func_088D2D10(this) -> func_088DB56C(*this).
GT_FUNCTION(0x088D2D10u, func_088D2D10, Word, (Game &game, Ptr<Object_088D2D10> a0, Ptr<Object_088D2D10_1> a1, Ptr<Vector3> a2)) {
    Frame frame(game, 0x10u);
    return func_088DB56C(game, a0->f0, a1, a2);
}

// Wraps the angle f12 by whole turns.
GT_FUNCTION(0x088D2D88u, func_088D2D88, Float, (Game &, float angle)) {
    const float two_pi = std::bit_cast<float>(0x40C90FDBu);
    const float turns = (std::fabs(angle) + std::bit_cast<float>(0x40490FDBu)) / two_pi;
    const s32 whole = turns < 2147483648.0f ? gt::trunc_word(turns) : 0x7FFFFFFF;
    const float step = angle < 0.0f ? two_pi : std::bit_cast<float>(0xC0C90FDBu);
    return angle + hot::psp_mul(step, static_cast<float>(whole));
}

// 0x088D2DE0 (f12 = angle): wraps the angle into [-pi, pi) by +-2pi (f0 = the result); outside [-3pi, 3pi] it tail-calls the
// modulo function 0x088D2D88 with f12 unchanged. v0 unused.
GT_FUNCTION(0x088D2DE0u, func_088D2DE0, Float, (Game &game, float value)) {
    const float pi = float_of(0x40490FDBu);
    const float neg_pi = float_of(0xC0490FDBu);
    const float two_pi = float_of(0x40C90FDBu);
    const float three_pi = float_of(0x4116CBE4u);
    const float neg_three_pi = float_of(0xC116CBE4u);
    if (value < neg_pi) {
        const float shifted = value + two_pi;
        if (value < neg_three_pi) {
            return func_088D2D88(game, value);
        }
        return shifted;
    }
    if (pi <= value) {
        const float shifted = value - two_pi;
        if (three_pi < value) {
            return func_088D2D88(game, value);
        }
        return shifted;
    }
    return value;
}

// func_088D2F9C with other constants:
GT_FUNCTION(0x088D2F70u, func_088D2F70, Word, (Game &game, Ptr<Object_088D2F70> self)) {
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x14u, 0x10u}) put(game, self + offset, 0u);
    self->f20 = 0u;
    self->f18 = 0u;
    self->f1C = 0u;
    return self + 0xCu;
}

GT_FUNCTION(0x088D2F9Cu, func_088D2F9C, Void, (Game &game, Ptr<Object_088D2F9C> self)) {
    for (const u32 offset : {0x0u, 0x4u, 0x8u, 0xCu, 0x14u, 0x10u}) put(game, self + offset, 0u);
    self->f20 = 0u;
    self->f18 = 0.0f;
    self->f1C = 0u;
}

// func_088D2FC8(dest, source) -> dest: copies a contact record (six words, +0x18, +0x1C and byte +0x20).
GT_FUNCTION(0x088D2FC8u, func_088D2FC8, Void, (Game &game, Ptr<Object_088D2FC8> dest, Ptr<Object_088D2FC8> source)) {
    for (u32 at = 0; at < 24u; at += 4u) put(game, dest + at, word(game, source + at));
    const u32 flag = source->f20;
    const u32 a = source->f18;
    const u32 b = source->f1C;
    dest->f20 = static_cast<u8>(flag);
    dest->f18 = a;
    dest->f1C = b;
}

// func_088D3020(this, a, i): event i of kEventTable — flag 1 sets the byte at the object's (+0x0) +0x618;
// kind 2, when race_parameter::race_type(object + 0x4, a) agrees, gives func_088DA788(object, a)'s +0x4C = 180.
GT_FUNCTION(0x088D3020u, func_088D3020, Void, (Game &game, Ptr<Object_088D2A74> self, u32 a, u32 a2)) {
    constexpr u32 kEventTable = 0x08CDD244u;
    const Ptr<Object_088D3020_entry> entry = kEventTable + 24u * a2;
    const Ptr<Object_08865F04_2> object = self->f0;
    const u32 flag = entry->f10;
    if (flag == 1u) put8(game, object->f5E8.f28.f8, flag);
    if (entry->f8 != 2u) return;
    Frame frame(game, 0x10u);
    if (RaceParameter_race_type(game, object + 4u) == 0u) return;
    Ptr<Object_088D3020_given>(func_088DA788(game, self->f0, a))->f4C = 180u;
}

// func_088D32E0(out, holder, a2, f12) -> out: a position, zero unless o = holder->+0->+0x14C's virtual slot 0x2C gives a
// model m, m's slot 0x1C gives a node n and func_088DB5C4(holder->+0) agrees. Then n's slot 8 (n, m, &query) answers a
// query {1, 0, a2, 0, f12, 0} in the frame with a point p (at query + 0x28): out = (p.x, p.y + 5, -p.z), which
// func_088FAB84(func_088DB5C4(holder->+0), &tmp, out) converts into the frame copy that becomes out.
GT_FUNCTION(0x088D32E0u, func_088D32E0, Void, (Game &game, Ptr<Object_088D32E0> out, Ptr<Object_088C9544_1> holder, u32 third, float value)) {
    Frame frame(game, 0xC0u);
    out->f0.x = 0.0f;
    out->f0.y = 0.0f;
    out->f0.z = 0.0f;
    const Ptr<Object_08865F04_2> owner = word(game, holder->f0 + 0x14Cu);
    const u32 model = call_virtual(game, owner, 0x2Cu, {owner}).v0;
    if (model == 0u) {
        return;
    }
    const u32 node = call_virtual(game, model, 0x1Cu, {model}).v0;
    if (node == 0u || func_088DB5C4(game, holder->f0) == 0u) {
        return;
    }
    const u32 query = frame.at(0x38u);
    put(game, query, 1u);
    put(game, query + 8u, third);
    put_float(game, query + 0x10u, value);
    put(game, query + 4u, 0u);
    put(game, query + 0xCu, 0u);
    put(game, query + 0x14u, 0u);
    call_virtual(game, node, 8u, {node, model, query});
    const float y = float_at(game, frame.at(0x68u)) + 5.0f;
    out->f0.y = y;
    bits(out->f0.x) = word(game, frame.at(0x60u));
    out->f0.z = -float_at(game, frame.at(0x64u));
    put(game, frame.at(0x34u), 0xFFFFFFFFu);
    put(game, frame.at(0x30u), 0u);
    const Ptr<Object_08898918_1> context = func_088DB5C4(game, holder->f0);
    func_088FAB84(game, context, frame.at(0u), address_of(out->f0));
    const u32 z = word(game, frame.at(8u));
    const u32 x = word(game, frame.at(0u));
    const u32 y2 = word(game, frame.at(4u));
    bits(out->f0.z) = z;
    bits(out->f0.y) = y2;
    bits(out->f0.x) = x;
}

// func_088D3E98(out, obj, a2, a3): func_088D2F9C(out, obj, a2, a3); n = a3 < 0 ? a2 : a2 - a3; k = obj[0][0x61C]; r = func_088D2B34(obj). Without r: f1 = 20.0f and f2 = -400.0f (0xC3C80000). With it, by func_088D62FC(obj[0] + 4) (asked once, and again unless the first answer is 1):
// answer 1 or 2: f1 = 0.0f, f2 = (float)(-10 * r[0x19]); other: f1 = (float)r[0x25], f2 = (float)(-10 * r[0x23]); f2 == 0 becomes -400.0f and f1 == 0 becomes 20.0f. out[0x18] = v = f2 - f1 * (float)n, then func_088D2BC8(k; f12 = v) gives a float w; func_088D390C(k, out, out + 0xC, 6; f12 = w, f13 = 0.0f); out[0x1C] = func_088D30B0(obj), out[0x20] = 1 (byte); v0 = out.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x088D3E98u, func_088D3E98, Void, (Game &game, Ptr<Object_088D2F9C> out, Ptr<Object_088D2A74> obj, u32 arg2, u32 arg3)) {
    const Frame original_frame(game, 0x20u);
    func_088D2F9C(game, out);
    const Ptr<Object_08865F04_2> header = obj->f0;
    const u32 count = signed_of(arg3) < 0 ? arg2 : arg2 - arg3;
    const Ptr<Object_088C9544_1> owner = pointer_cast<Object_088C9544_1>(header->f5E8.f28.fC);
    const Ptr<Object_088D2B34_result> record = func_088D2B34(game, obj);
    float f1;
    float f2 = std::bit_cast<float>(0xC3C80000u);
    if (record == 0u) {
        f1 = std::bit_cast<float>(0x41A00000u);
    } else {
        bool near_first = RaceParameter_race_type(game, obj->f0 + 4u) == 1u;
        if (!near_first) near_first = RaceParameter_race_type(game, obj->f0 + 4u) == 2u;
        if (near_first) {
            const u32 v = record->f19;
            f1 = 0.0f;
            f2 = static_cast<float>(signed_of(0u - (v * 10u)));
        } else {
            const u32 v = record->f23;
            const u32 u = record->f25;
            f1 = static_cast<float>(signed_of(u));
            f2 = static_cast<float>(signed_of(0u - (v * 10u)));
        }
        if (f2 == 0.0f) f2 = std::bit_cast<float>(0xC3C80000u);
        if (f1 == 0.0f) f1 = std::bit_cast<float>(0x41A00000u);
    }
    const float value = f2 - hot::psp_mul(f1, static_cast<float>(signed_of(count)));
    out->f18 = value;
    const float w = func_088D2BC8(game, owner, value);
    func_088D390C(game, owner, out, address_of(out->fC), 6u, w, 0.0f);
    out->f1C = func_088D30B0(game, obj);
    out->f20 = 1u;
}

} // namespace gt::game
