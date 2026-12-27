// Functions from 089A8000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089A8864u, func_089A8864, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x28u;
    if (member == a1) return member;
    return gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089A8880u, func_089A8880, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x2Cu;
    if (member == a1) return member;
    return gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089A889Cu, func_089A889C, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 member = a0 + 0x30u;
    if (member == a1) return member;
    return gt_core_holder_reset(game, member, word(game, a1));
}

GT_FUNCTION(0x089A88B8u, func_089A88B8, Word, (Game &game)) {
    return word(game, 0x08CF49D4u);
}

GT_FUNCTION(0x089A88C4u, func_089A88C4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF49D4u, answer);
    return result;
}

GT_FUNCTION(0x089A88E8u, func_089A88E8, Word, (Game &game)) {
    put(game, 0x08CF49D4u, 0u);
    return ((0x08CF49D4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089A88F4u, func_089A88F4, Word, (Game &game)) {
    return func_089A88B8(game);
}

GT_FUNCTION(0x089A88FCu, func_089A88FC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089A8904u, func_089A8904, Void, (Game &)) {
}

GT_FUNCTION(0x089A8918u, func_089A8918, Void, (Game &)) {
}

GT_FUNCTION(0x089A8970u, func_089A8970, Void, (Game &)) {
}

// func_089A8978(a, b): func_0896D850(b, a).
GT_FUNCTION(0x089A8978u, func_089A8978, Void, (Game &game, u32 a, u32 a1)) {
    func_0896D850(game, a1, a);
}

GT_FUNCTION(0x089A8988u, func_089A8988, Word, (Game &game, u32 self)) {
    return word(game, self + 100u);
}

GT_FUNCTION(0x089A8990u, func_089A8990, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 100u, value);
}

GT_FUNCTION(0x089A8998u, func_089A8998, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 292u, value);
}

// func_089A89A0(this, owner): resets the link state (+0x118..+0x14C) and re-links this to owner
// (func_08968CCC) in stage 2 with the mode func_089A8988 had; owners flagged like func_08968CCC wants
// first get a stage-1 pass in mode 0.
GT_FUNCTION(0x089A89A0u, func_089A89A0, Void, (Game &game, u32 self, u32 owner)) {
    put8(game, self + 312u, 1u);
    put8(game, self + 280u, 0u);
    for (const u32 at : {284u, 316u, 320u, 324u, 332u, 328u}) put(game, self + at, 0u);
    {
        Frame frame(game, 0x10u);
        const u32 mode = func_089A8988(game, self);
        if ((word(game, owner + 0xE0u) & 0x8000u) != 0u || (word(game, owner + 0xE4u) & 64u) != 0u) {
            (void)func_089A8990(game, self, 0u);
            (void)func_089A8998(game, self, 1u);
            (void)func_08968CCC(game, owner, self);
        }
        (void)func_089A8990(game, self, mode);
        func_089A8998(game, self, 2u);
    }
    func_08968CCC(game, owner, self);
}

GT_FUNCTION(0x089A8A68u, func_089A8A68, Word, (Game &, u32 self)) {
    return self + 160u;
}

GT_FUNCTION(0x089A8A70u, func_089A8A70, Void, (Game &)) {
}

// Widens two boxes: the pointers a1 and a2 (each two floats after the 0x089A8A68 answer's +0 / +4 / +8 / +0xC words) take the maximum
// of their low / high parts and then the minimum of the sums, exactly as asm 089A8A78 does.
GT_FUNCTION(0x089A8A78u, func_089A8A78, Void, (Game &game, u32 a0, u32 low, u32 high)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        const u32 result = func_089A8A68(game, a0);
        answer = result;
    }
    const u32 source = answer;
    const float source0 = float_at(game, source);
    if (float_at(game, low) < source0) put_float(game, low, source0);
    const float source1 = float_at(game, source + 4u);
    if (float_at(game, high) < source1) put_float(game, high, source1);
    const float sum_low = float_at(game, source) + float_at(game, source + 8u);
    if (sum_low < float_at(game, low)) put_float(game, low, sum_low);
    const float sum_high = float_at(game, source + 4u) + float_at(game, source + 0xCu);
    if (sum_high < float_at(game, high)) put_float(game, high, sum_high);
}

GT_FUNCTION(0x089A8B18u, func_089A8B18, Void, (Game &)) {
}

GT_FUNCTION(0x089A8BD4u, func_089A8BD4, Word, (Game &, u32 self)) {
    return self + 160u;
}

// func_089A8C24(this): clears the state bytes and words it owns.
GT_FUNCTION(0x089A8C24u, func_089A8C24, Void, (Game &game, u32 self)) {
    put8(game, self + 0x151u, 0u);
    put8(game, self + 0x118u, 0u);
    put(game, self + 0x170u, 0u);
    put(game, self + 0x174u, 0u);
    put8(game, self + 0x152u, 0u);
    put8(game, self + 0x150u, 0u);
}

GT_FUNCTION(0x089A8C40u, func_089A8C40, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 delegate = word(game, self + 0x11Cu);
    if (delegate == 0u) return;
    // v0 holds the delegate's vtable at the jump (`lw v0, 0(v1)`): an empty virtual returns it, not self.
    answer = word(game, delegate);
    kept_r25 = word(game, answer + 0x24u);
    call_address(game, kept_r25, {delegate, self, a1});
}

// func_089A8C70(this) -> 1 when the flag byte at +0x60 is set and the index at +0x5C isn't negative.
GT_FUNCTION(0x089A8C70u, func_089A8C70, Word, (Game &game, u32 a0)) {
    u32 valid = 1u;
    if (u8_at(game, a0 + 0x60u) == 0u) {
        valid = 0u;
    } else if (static_cast<s32>(word(game, a0 + 0x5Cu)) < 0) {
        valid = 0u;
    }
    return valid;
}

// func_089A8C94(this) -> &this->items58[this->index5C] (stride 0x10).
GT_FUNCTION(0x089A8C94u, func_089A8C94, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x58u) + (word(game, a0 + 0x5Cu) << 4);
}

GT_FUNCTION(0x089A8CA8u, func_089A8CA8, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CB0u, func_089A8CB0, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CB8u, func_089A8CB8, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CC0u, func_089A8CC0, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CC8u, func_089A8CC8, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CD0u, func_089A8CD0, Void, (Game &)) {
}

GT_FUNCTION(0x089A8CD8u, func_089A8CD8, Void, (Game &)) {
}

// func_089A8CE0(this) -> whether the flag byte at +0x138 and the word at +0x13C are both set.
GT_FUNCTION(0x089A8CE0u, func_089A8CE0, Word, (Game &game, u32 a0)) {
    return (u8_at(game, a0 + 0x138u) != 0u && word(game, a0 + 0x13Cu) != 0u) ? 1u : 0u;
}

GT_FUNCTION(0x089A8D04u, func_089A8D04, Void, (Game &)) {
}

// func_089A8D0C / func_089A8C40(this, arg): the delegate at +0x64 / +0x11C, virtual +0x8 / +0x24.
GT_FUNCTION(0x089A8D0Cu, func_089A8D0C, Void, (Game &game, u32 self, u32 a1)) {
    u32 answer = 0u;
    u32 kept_r25 = 0u;
    const u32 delegate = word(game, self + 0x64u);
    if (delegate == 0u) return;
    // v0 holds the delegate's vtable at the jump (`lw v0, 0(v1)`): an empty virtual returns it, not self.
    answer = word(game, delegate);
    kept_r25 = word(game, answer + 0x8u);
    call_address(game, kept_r25, {delegate, self, a1});
}

// func_089A8DFC(this) -> the unsigned 64-bit count at +0x108 converted to float (func_08B6EE4C /
// func_08B6EF68), divided by 60.
GT_FUNCTION(0x089A8DFCu, func_089A8DFC, Float, (Game &game, u32 a0)) {
    const u32 low = word(game, a0 + 0x108u);
    const u32 high = word(game, a0 + 0x10Cu);
    Frame frame(game, 0x10u);
    float value;
    if (static_cast<s32>(func_08B6EE4C(game, low, high, 0u, 0u)) > 0) {
        value = func_08B6EF68(game, low, high);
    } else {
        const u32 half_low = (low & 1u) | (high << 31) | (low >> 1);
        value = func_08B6EF68(game, half_low, high >> 1);
        value = value + value;
    }
    return value / 60.0f;
}

GT_FUNCTION(0x089A8E8Cu, func_089A8E8C, Float, (Game &game, u32 self)) {
    return float_at(game, self + 272u);
}

GT_FUNCTION(0x089A8E94u, func_089A8E94, Float, (Game &game, u32 a0)) {
    return hot::psp_mul(float_at(game, a0 + 0x110u), 60.0f);
}

GT_FUNCTION(0x089A8EA8u, func_089A8EA8, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 96u);
}

// func_089A8EB0(this): when func_089A8EA8(this) allows it, pops the stack of 16-byte items
// (+0x58 items, +0x5C count): calls the virtual at +0x144 with the new top item, or the one at
// +0x140 when the stack became empty.
GT_FUNCTION(0x089A8EB0u, func_089A8EB0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    {
        Frame frame(game, 0x10u);
        if ((result = func_089A8EA8(game, self)) == 0u) return result;
    }
    const u32 count = word(game, self + 0x5Cu) - 1u;
    put(game, self + 0x5Cu, count);
    const u32 vtable = word(game, self);
    if (static_cast<s32>(count) >= 0) {
        return call_table(game, vtable, 0x144u, {self, word(game, self + 0x58u) + (count << 4)}).v0;
    } else {
        return call_table(game, vtable, 0x140u, {self}).v0;
    }
}

GT_FUNCTION(0x089A8F2Cu, func_089A8F2C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 96u, value);
}

GT_FUNCTION(0x089A8FF4u, func_089A8FF4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089A8FFCu, func_089A8FFC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x089A9004u, func_089A9004, Void, (Game &)) {
}

GT_FUNCTION(0x089A91BCu, func_089A91BC, Void, (Game &)) {
}

GT_FUNCTION(0x089A91C4u, func_089A91C4, Void, (Game &)) {
}

GT_FUNCTION(0x089A91CCu, func_089A91CC, Word, (Game &game, u32 self)) {
    return word(game, self + 292u);
}

GT_FUNCTION(0x089A930Cu, func_089A930C, Word, (Game &game, u32 self, u32 a1)) {
    return func_0897BB18(game, word(game, self + 20u), a1);
}

GT_FUNCTION(0x089A9314u, func_089A9314, Void, (Game &game, u32 self, u32 a1)) {
    func_0897C0E4(game, word(game, self + 20u), a1);
}

GT_FUNCTION(0x089A931Cu, func_089A931C, Void, (Game &game, u32 self, u32 a1)) {
    func_0897876C(game, word(game, self + 20u), a1);
}

GT_FUNCTION(0x089A9324u, func_089A9324, Void, (Game &game, u32 self, u32 a1)) {
    func_0897783C(game, word(game, self + 20u), a1);
}

// func_089A932C(self = a0, p = a1, q = a2): builds two arrays of 2-float points on the stack and hands them to self->vtable[0x10C](self, [0x08C8CC14], count, array1, array2, 0). With w = p[8] - p[0], n = trunc(w * 0.015625f) and n - 1 < 7 (unsigned; otherwise the call is self->vtable[0x10C](self, [0x08C8CC00], 2, p, q, 0) with a3 = the original a1),
// m = n + 1 and the steps dx = w / m, dy = (q[8] - q[0]) / m, the loop writes m + 1 rows: array1 (sp + 16 i) { x, p[0xC] } { x, p[4] } and array2 (sp + 0x90 + 16 i) { y, q[0xC] } { y, q[4] } with x = p[0] + i * dx and y = q[0] + i * dy (accumulated by repeated addition), count = 2 * (m + 1). v0 is the call's.
// (The original spins in two 18-iteration delay loops first; nothing depends on them.)
GT_FUNCTION(0x089A932Cu, func_089A932C, Void, (Game &game, u32 self, u32 p, u32 q)) {
    Frame frame(game, 0x130u);
    float f3 = float_at(game, p);
    const float width = float_at(game, p + 8u) - f3;
    const float scaled = hot::psp_mul(width, std::bit_cast<float>(0x3C800000u));
    const u32 n = truncated_word(scaled);
    const u32 m = n + 1u;
    if (!((n - 1u) < 7u)) {
          // v0 = the vtable, the slot's function sits in t2
        call_slot(game, self, 0x10Cu, {self, word(game, 0x08C8CC00u), 2u, p, q, 0u});
        return;
    }
    const float divisor = static_cast<float>(signed_of(m));
    float f2 = float_at(game, q);
    float f0 = float_at(game, q + 8u) - f2;
    const float f7 = float_at(game, p + 4u);
    const float f6 = float_at(game, p + 0xCu);
    const float f5 = width / divisor;
    f0 = f0 / divisor;
    const float f4 = float_at(game, q + 0xCu);
    const float f1 = float_at(game, q + 4u);
    u32 pairs = 0u;
    u32 t1 = 8u;
    u32 t2 = 0u;
    const u32 second = frame.at(0x90u);
    for (;;) {
        const u32 row = pairs << 3;
        ++t2;
        put_float(game, frame.at(row), f3);
        pairs += 2u;
        put_float(game, frame.at(row + 4u), f6);
        put_float(game, second + row, f2);
        put_float(game, second + row + 4u, f4);
        put_float(game, frame.at(t1), f3);
        f3 = f3 + f5;
        put_float(game, frame.at(t1 + 4u), f7);
        put_float(game, second + t1, f2);
        f2 = f2 + f0;
        t1 += 0x10u;
        put_float(game, second + t1 - 0x10u + 4u, f1);
        if (signed_of(m) < signed_of(t2)) break;
    }
    call_slot(game, self, 0x10Cu, {self, word(game, 0x08C8CC14u), pairs, frame.at(0u), second, 0u});
}

// func_089A9478(this, holder *h): func_08A4DB18(the global renderer, *h, &current entry + 0x10).
GT_FUNCTION(0x089A9478u, func_089A9478, Void, (Game &game, u32 a0, u32 a1)) {
    constexpr u32 kRenderer = 0x08CF68E8u;
    const u32 renderer = word(game, kRenderer);
    const u32 held = word(game, a1);
    u32 extra;
    {
        Frame frame(game, 0x10u);
        extra = func_089A8B20(game, a0);
    }
    func_08A4DB18(game, renderer, held, extra);
}

// func_089A94B8(this, v): the 4 words +0xA0.. copied from v unless v is that very block.
GT_FUNCTION(0x089A94B8u, func_089A94B8, Void, (Game &game, u32 a0, u32 source)) {
    const u32 block = a0 + 160u;
    if (block == source) return;
    const u32 w3 = word(game, source + 12u), w0 = word(game, source), w1 = word(game, source + 4u), w2 = word(game, source + 8u);
    put(game, block, w0);
    put(game, block + 12u, w3);
    put(game, block + 4u, w1);
    put(game, block + 8u, w2);
}

// func_089A9570(this): empties the list at +0x178 (func_08BF8B64) under kLock49DC.
GT_FUNCTION(0x089A9570u, func_089A9570, Void, (Game &game, u32 a0)) {
    u32 answer = 0u;
    constexpr u32 kLock49DC = 0x08CF49DCu;
    const u32 head = a0 + 0x178u;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kLock49DC);
        answer = word(game, head);
        if (answer != head) {
            func_08BF8B64(game, head);
            put(game, head, head);
            put(game, head + 0x4u, head);
        }
    }
    gt_libc_page_heap_heap_unlock(game, kLock49DC);
}

// func_089A95D0(node) -> the first node at or under node (children +0xF4, next func_08968A38, only while
// virtual +0x19C allows) with bit 24 of +0xE0 set, else 0.
GT_FUNCTION(0x089A95D0u, func_089A95D0, Word, (Game &game, u32 node)) {
    if ((word(game, node + 224u) & 0x1000000u) != 0u) {
        return node;
    }
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if (call_pointer(game, word(game, word(game, node) + 0x19Cu), {node}).v0 != 0u) {
        for (u32 child = word(game, node + 244u); child != 0u; child = func_08968A38(game, child)) {
            if (const u32 found = func_089A95D0(game, child); found != 0u) {
                result = found;
                break;
            }
        }
    }
    return result;
}

// func_089A9654(drawer, uv_source, colour_source, f12 = width, f13 = height, f14 = radius): draws a rectangle, rounded
// when radius > 0, through the drawer's slot 0x10C(drawer, mode, count, points, uvs or 0, colours or 0). The corner
// table (0x08CF4B08 -> 0x08CF4B0C: (0, 0), then func_08B662C4 / func_08B66524 of 0 .. 7 pi/16, then (0, 1)) is built
// once under the guard 0x08CF4AF8 (and a second, empty guard 0x08CF4B00). A rounded rectangle is four 10-point fans
// (corner centres inset by the radius, clamped to half the smaller side) plus the 14- or 6-point fill of the middle,
// each point's uv / colour sampled by func_089A900C / func_089A9064 at its position over the size (mode word
// 0x08C8CC10). A square one is a 6-point fan with the source's four uvs / colours (func_089641C4) around a sampled centre,
// or a 4-point strip (mode 0x08C8CC14) without colours.
GT_FUNCTION(0x089A9654u, func_089A9654, Void, (Game &game, u32 drawer, u32 uv_source, u32 colour_source, float width, float height, float radius)) {
    if (width <= 0.0f || height <= 0.0f) return;
    Frame frame(game, 0x260u);
    const auto sp = [&](std::uint32_t offset) { return frame.at(offset); };
    put(game, sp(0x1F4u), drawer);
    const auto f = [&](std::uint32_t address) { return float_at(game, address); };
    const auto draw = [&](std::uint32_t object, std::uint32_t mode, std::uint32_t count, std::uint32_t points,
                          std::uint32_t uvs, std::uint32_t colours) {
        call_virtual(game, object, 0x10Cu, {object, mode, count, points, uvs, colours});
    };
    const auto sample_uv = [&](std::uint32_t out, float x, float y) {
        func_089A900C(game, out, uv_source, x / width, y / height);
    };
    const auto sample_colour = [&](std::uint32_t out, float x, float y) {
        func_089A9064(game, out, colour_source, x / width, y / height);
    };
    const float half_width = psp_mul(width, 0.5f);
    const float half_height = psp_mul(height, 0.5f);
    if (!(0.0f < radius)) {
        if (colour_source != 0u) {
            const float fan[12] = {half_width, half_height, 0.0f, 0.0f, width, 0.0f, width, height, 0.0f, height, 0.0f, 0.0f};
            for (std::uint32_t k = 0u; k < 12u; ++k) put_float(game, sp(0xA0u + k * 4u), fan[k]);
            for (std::uint32_t k = 0u; k < 0x60u; k += 4u) put_float(game, sp(0x30u + k), 1.0f);
            if (uv_source != 0u) {
                sample_uv(sp(0u), f(sp(0xA0u)), f(sp(0xA4u)));
                for (std::uint32_t k = 0u; k < 0x20u; k += 4u) put_float(game, sp(8u + k), f(uv_source + k));
                put_float(game, sp(0x28u), f(uv_source));
                put_float(game, sp(0x2Cu), f(uv_source + 4u));
            }
            sample_colour(sp(0x30u), f(sp(0xA0u)), f(sp(0xA4u)));
            for (std::uint32_t k = 0u; k < 4u; ++k) func_089641C4(game, sp(0x40u + k * 0x10u), colour_source + k * 0x10u);
            func_089641C4(game, sp(0x80u), colour_source);
            draw(word(game, sp(0x1F4u)), word(game, 0x08C8CC10u), 6u, sp(0xA0u),
                 uv_source != 0u ? sp(0u) : 0u, sp(0x30u));
            return;
        }
        const float strip[8] = {0.0f, 0.0f, width, 0.0f, 0.0f, height, width, height};
        for (std::uint32_t k = 0u; k < 8u; ++k) put_float(game, sp(k * 4u), strip[k]);
        if (uv_source != 0u) {
            constexpr std::uint32_t kOrder[8] = {0u, 4u, 8u, 0xCu, 0x18u, 0x1Cu, 0x10u, 0x14u};
            for (std::uint32_t k = 0u; k < 8u; ++k) put_float(game, sp(0xA0u + k * 4u), f(uv_source + kOrder[k]));
            draw(word(game, sp(0x1F4u)), word(game, 0x08C8CC14u), 4u, sp(0u), sp(0xA0u), 0u);
        } else {
            draw(word(game, sp(0x1F4u)), word(game, 0x08C8CC14u), 4u, sp(0u), 0u, 0u);
        }
        return;
    }
    const float limit = half_width < half_height ? half_width : half_height;
    if (!(radius < limit)) radius = limit;
    const float inner_width = width - radius;
    const float inner_height = height - radius;
    if (static_cast<std::int8_t>(u8_at(game, 0x08CF4B00u)) == 0 && static_cast<u32>(func_08B6441C(game, 0x08CF4B00u)) != 0u) {
        func_08B64494(game, 0x08CF4B00u);
    }
    if (static_cast<std::int8_t>(u8_at(game, 0x08CF4AF8u)) == 0 && static_cast<u32>(func_08B6441C(game, 0x08CF4AF8u)) != 0u) {
        constexpr std::uint32_t kTable = 0x08CF4B0Cu;
        put_float(game, kTable + 4u, 0.0f);
        put_float(game, kTable, 0.0f);
        float angle = 0.0f;
        for (std::uint32_t entry = kTable + 8u; entry != kTable + 0x48u; entry += 8u) {
            const float second = func_08B66524(game, angle);
            const float first = func_08B662C4(game, angle);
            angle = angle + std::bit_cast<float>(0x3E490FD8u);
            put_float(game, entry, first);
            put_float(game, entry + 4u, second);
        }
        put_float(game, kTable + 0x4Cu, 1.0f);
        put(game, kTable + 0x48u, 0u);
        put(game, 0x08CF4B08u, kTable);
        func_08B64494(game, 0x08CF4AF8u);
    }
    put(game, sp(0x1F8u), sp(0x110u));
    put(game, sp(0x1FCu), word(game, 0x08C8CC10u));
    const std::uint32_t colours = sp(0x110u);
    for (std::uint32_t k = 0u; k < 0xE0u; k += 4u) put_float(game, colours + k, 1.0f);
    const float centres[8] = {radius, radius, inner_width, radius, inner_width, inner_height, radius, inner_height};
    for (std::uint32_t k = 0u; k < 8u; ++k) put_float(game, sp(k * 4u), centres[k]);
    const std::uint32_t points = sp(0x30u);
    const std::uint32_t uvs = sp(0xA0u);
    for (std::uint32_t corner = 0u; corner < 4u; ++corner) {
        const float cx = f(sp(corner * 8u));
        const float cy = f(sp(corner * 8u + 4u));
        const std::uint32_t colour_out = word(game, sp(0x1F8u));
        const std::uint32_t sign = 0x08CDE87Cu + corner * 8u;
        for (std::uint32_t i = 0u; i < 10u; ++i) {
            const std::uint32_t entry = word(game, 0x08CF4B08u) + i * 8u;
            const float x = psp_mul(psp_mul(radius, f(entry)), f(sign)) + cx;
            const float y = psp_mul(psp_mul(f(entry + 4u), radius), f(sign + 4u)) + cy;
            put_float(game, points + i * 8u, x);
            put_float(game, points + i * 8u + 4u, y);
            if (uv_source != 0u) sample_uv(uvs + i * 8u, x, y);
            if (colour_source != 0u) sample_colour(colour_out + i * 0x10u, f(points + i * 8u), f(points + i * 8u + 4u));
        }
        draw(word(game, sp(0x1F4u)), word(game, sp(0x1FCu)), 10u, points, uv_source != 0u ? uvs : 0u,
             colour_source != 0u ? word(game, sp(0x1F8u)) : 0u);
    }
    std::uint32_t count = 0u;
    std::vector<std::pair<std::uint32_t, float>> fill;
    if (radius < half_width) {
        if (radius < half_height) {
            count = 14u;
            fill = {{0x30, half_width}, {0x34, half_height}, {0x78, inner_width}, {0x94, inner_height}, {0x9C, radius},
                    {0x38, 0.0f}, {0x3C, radius}, {0x40, radius}, {0x44, radius}, {0x48, radius}, {0x4C, 0.0f},
                    {0x50, inner_width}, {0x54, 0.0f}, {0x58, inner_width}, {0x5C, radius}, {0x60, width}, {0x64, radius},
                    {0x68, width}, {0x6C, inner_height}, {0x70, inner_width}, {0x74, inner_height}, {0x7C, height},
                    {0x80, radius}, {0x84, height}, {0x88, radius}, {0x8C, inner_height}, {0x90, 0.0f}, {0x98, 0.0f}};
        } else {
            count = 6u;
            fill = {{0x30, half_width}, {0x34, half_height}, {0x48, inner_width}, {0x58, radius}, {0x38, radius},
                    {0x3C, 0.0f}, {0x40, inner_width}, {0x44, 0.0f}, {0x4C, height}, {0x50, radius}, {0x54, height},
                    {0x5C, 0.0f}};
        }
    } else if (radius < half_height) {
        count = 6u;
        fill = {{0x30, half_width}, {0x34, half_height}, {0x54, inner_height}, {0x5C, radius}, {0x38, 0.0f},
                {0x3C, radius}, {0x40, width}, {0x44, radius}, {0x48, width}, {0x4C, inner_height}, {0x50, 0.0f},
                {0x58, 0.0f}};
    }
    put(game, sp(0x1F0u), count);
    for (const auto &[offset, value] : fill) put_float(game, sp(offset), value);
    if ((uv_source != 0u || colour_source != 0u) && word(game, sp(0x1F0u)) > 0u) {
        std::uint32_t colour_out = word(game, sp(0x1F8u));
        std::uint32_t iteration = 0u;
        do {
            const std::uint32_t point_offset = points + iteration * 8u;
            if (uv_source != 0u) sample_uv(uvs + iteration * 8u, f(point_offset), f(point_offset + 4u));
            if (colour_source != 0u) sample_colour(colour_out, f(point_offset), f(point_offset + 4u));
            ++iteration;
            colour_out += 0x10u;
        } while (word(game, sp(0x1F0u)) != iteration);
    }
    const std::uint32_t fill_colours = colour_source != 0u ? word(game, sp(0x1F8u)) : 0u;
    put(game, sp(0x1F8u), fill_colours);
    draw(word(game, sp(0x1F4u)), word(game, 0x08C8CC10u), word(game, sp(0x1F0u)), points,
         uv_source != 0u ? uvs : 0u, fill_colours);
}

// func_089A9DDC(this, x): clears every slot equal to x in the vector at +0x12C; when it held something and
// is now all empty, func_08BF9054(vector, begin, end) empties it.
GT_FUNCTION(0x089A9DDCu, func_089A9DDC, Void, (Game &game, u32 a0, u32 x)) {
    const u32 vec = a0 + 0x12Cu;
    u32 begin = word(game, vec), end = word(game, vec + 0x4u);
    bool all_empty = begin != end;
    u32 i = 0;
    for (; i < static_cast<u32>(static_cast<s32>(end - begin) >> 2); ++i) {
        if (word(game, begin + (i << 2)) == x) {
            put(game, begin + (i << 2), 0u);
            end = word(game, vec + 0x4u);
            begin = word(game, vec);
        }
        if (word(game, begin + (i << 2)) != 0u) all_empty = false;
    }
    // func_08BF9054 is erase(vector, first, last): the original leaves begin / end in a1 / a2.
    if (all_empty) func_08BF9054(game, vec, begin, end);
}

// --- 0x089A9E58 ---------------------------------------------------------------------------------------------------
// (self = a0, pairs = a1, extra = a2, f12 = a scale): builds two point pairs and hands them to the virtual at vtable
// +0x10C of self. With a positive scale: the direction from pairs[0]/pairs[1] to pairs[2]/pairs[3] times the scale
// halved and divided by its length gives (step_x, step_y), and two steps along pairs (8 bytes each, two points per
// step: (x + step_y, y - step_x) then (x - step_y, y + step_x)) fill frame +0..+0x1F while extra's 16-byte records
// fill frame +0x20..+0x3F; the call gets (self, word 0x08C8CC14, 4, frame, extra ? frame + 0x20 : 0). Otherwise the
// frame gets extra's first and second records around pairs' two points and the call gets (self, word 0x08C8CC24, 2,
// frame + 0x20, extra ? frame : 0). v0 = that answer. The register spins before each block only spend time.
GT_FUNCTION(0x089A9E58u, func_089A9E58, Void, (Game &game, u32 self, u32 pairs, u32 extra, float scale)) {
    Frame frame(game, 0x50u);
    if (0.0f < scale) {
        const float first_x = float_at(game, pairs);
        const float first_y = float_at(game, pairs + 4u);
        const float delta_x = float_at(game, pairs + 8u) - first_x;
        const float delta_y = float_at(game, pairs + 0xCu) - first_y;
        const float factor = (scale * 0.5f) / std::sqrt(hot::psp_mul(delta_x, delta_x) + hot::psp_mul(delta_y, delta_y));
        const float step_x = hot::psp_mul(delta_x, factor);
        const float step_y = hot::psp_mul(delta_y, factor);
        for (u32 i = 0u; i != 4u; i += 2u) {
            const u32 slot = i << 3;
            const u32 next = (i + 1u) << 3;
            const u32 record = extra + i * 8u;  // extra + 0, then extra + 0x10
            if (extra != 0u) {
                put_float(game, frame.at(0x20u) + slot, float_at(game, record));
                put_float(game, frame.at(0x24u) + slot, float_at(game, record + 4u));
            }
            const float x = float_at(game, pairs + i * 4u);
            const float y = float_at(game, pairs + i * 4u + 4u);
            put_float(game, frame.at(0u) + slot, step_y + x);
            put_float(game, frame.at(4u) + slot, y - step_x);
            if (extra != 0u) {
                put_float(game, frame.at(0x20u) + next, float_at(game, record + 8u));
                put_float(game, frame.at(0x24u) + next, float_at(game, record + 0xCu));
            }
            put_float(game, frame.at(0u) + next, x - step_y);
            put_float(game, frame.at(4u) + next, step_x + y);
        }
        const u32 target = word(game, word(game, self) + 0x10Cu);
          // v0 holds the `lui` half when the `jalr` runs
        call_address(game, target, {self, word(game, 0x08C8CC14u), 4u, frame.at(0u), extra == 0u ? 0u : frame.at(0x20u), 0u});
    } else {
        if (extra != 0u) {
            put_float(game, frame.at(0u), float_at(game, extra));
            put_float(game, frame.at(4u), float_at(game, extra + 4u));
        }
        put_float(game, frame.at(0x20u), float_at(game, pairs));
        put_float(game, frame.at(0x24u), float_at(game, pairs + 4u));
        if (extra != 0u) {
            put_float(game, frame.at(8u), float_at(game, extra + 0x10u));
            put_float(game, frame.at(0xCu), float_at(game, extra + 0x14u));
        }
        put_float(game, frame.at(0x2Cu), float_at(game, pairs + 0xCu));
        put_float(game, frame.at(0x28u), float_at(game, pairs + 8u));
        const u32 target = word(game, word(game, self) + 0x10Cu);
          // v0 holds the `lui` half when the `jalr` runs
        call_address(game, target, {self, word(game, 0x08C8CC24u), 2u, frame.at(0x20u), extra == 0u ? 0u : frame.at(0u), 0u});
    }
}

// 0x089AA038: intersect two rectangles (the second one from 0x089A8B98), write the result through a1 and answer
// whether it has an area.
GT_FUNCTION(0x089AA038u, func_089AA038, Word, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    u32 result = 0u;
    if (func_089A8C70(game, self) != 0u) {
        const u32 first = func_089A8C94(game, self);
        const u32 second = func_089A8B98(game, self);
        const float other_x0 = float_at(game, second);
        const float own_x0 = float_at(game, first);
        const float left = (own_x0 < other_x0) ? other_x0 : own_x0;
        const float other_y0 = float_at(game, second + 4u);
        const float own_y0 = float_at(game, first + 4u);
        const float top = (own_y0 < other_y0) ? other_y0 : own_y0;
        float width = own_x0 + float_at(game, first + 8u);
        const float other_width = other_x0 + float_at(game, second + 8u);
        width = (width < other_width) ? width : other_width;
        float height = own_y0 + float_at(game, first + 0xCu);
        const float other_height = other_y0 + float_at(game, second + 0xCu);
        const float bottom = (height < other_height) ? height : other_height;
        // The width is shortened by `left` on both branches of the asm; only `bottom` is picked.
        width = width - left;
        height = bottom - top;
        if (width <= 0.0f || height <= 0.0f) {
            width = 0.0f;
            height = 0.0f;
        }
        put_float(game, frame.at(0), left);
        put_float(game, frame.at(4), top);
        put_float(game, frame.at(8), width);
        put_float(game, frame.at(0xCu), height);
        if (out != frame.at(0)) {
            put_float(game, out, left);
            put_float(game, out + 4u, top);
            put_float(game, out + 8u, width);
            put_float(game, out + 0xCu, height);
        }
        // `c.le.s` of the asm is false for a NaN, which therefore counts as an area.
        if (!(float_at(game, out + 8u) <= 0.0f)) result = !(float_at(game, out + 0xCu) <= 0.0f) ? 1u : 0u;
    } else {
        const u32 source = func_089A8B98(game, self);
        result = 1u;
        if (source != out) {
            const float at_c = float_at(game, source + 0xCu);
            const float at_0 = float_at(game, source);
            const float at_4 = float_at(game, source + 4u);
            const float at_8 = float_at(game, source + 8u);
            put_float(game, out + 0xCu, at_c);
            put_float(game, out, at_0);
            put_float(game, out + 4u, at_4);
            put_float(game, out + 8u, at_8);
        }
    }
    return result;
}

// Draws a sequence of point pairs on an object, using an optional handle record, value, and scale.
GT_FUNCTION(0x089AA334u, func_089AA334, Void, (Game &game, u32 object, u32 points, u32 count, u32 value, u32 handle_address, float scale)) {
    Frame frame(game, 0x80u);
    put(game, frame.at(0x34u), value);
    const u32 handle = word(game, handle_address);
    put(game, frame.at(0x30u), 0u);
    if (handle != 0u) {
        const u32 record = frame.at(0x10u);
        func_089E4BC4(game, handle, record, 0u);
        put8(game, object + 0x118u, 1u);
        put(game, frame.at(0x30u), record);
        put(game, object + 0x11Cu, word(game, handle_address));
    }
    call_virtual(game, object, 0x150u, {object});
    const s32 last = static_cast<s32>(count) - 1;
    if (last > 0) {
        s32 done = 0;
        do {
            u32 source = points;
            u32 target = frame.at(0u);
            for (u32 pair = 0u; pair != 2u; ++pair) {
                func_08B4AC54(game, target, source, word(game, frame.at(0x34u)));
                target += 8u;
                source += 8u;
            }
            done += 2;
            func_089A9E58(game, object, frame.at(0u), word(game, frame.at(0x30u)), scale);
            points += 0x10u;
        } while (done < last);
    }
    call_virtual(game, object, 0x154u, {object});
}

// func_089AA48C(this) -> this->ptr40 when it and its +4 word are set, else NULL; under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AA48Cu, func_089AA48C, Word, (Game &game, u32 self)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const u32 link = word(game, self + 0x40u);
    const u32 result = (link != 0u && word(game, link + 0x4u) != 0u) ? link : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return result;
}

GT_FUNCTION(0x089AA4E8u, func_089AA4E8, Word, (Game &game, u32 self)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const u32 link = word(game, self + 0x50u);
    const u32 result = (link != 0u && word(game, link + 0x4u) != 0u) ? link : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return result;
}

GT_FUNCTION(0x089AA544u, func_089AA544, Word, (Game &game, u32 self)) {
    constexpr u32 kLock4ACC = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4ACC);
    u32 object = word(game, self + 0x54u);
    if (object != 0u && word(game, object + 0x4u) == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4ACC);
    return object;
}

GT_FUNCTION(0x089AA5A0u, func_089AA5A0, Word, (Game &game, u32 self)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const u32 link = word(game, self + 0x44u);
    const u32 result = (link != 0u && word(game, link + 0x4u) != 0u) ? link : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return result;
}

// Live objects read under a mutex: func_089AA5FC (+0x48, kLock4ACC), func_08A7C230 (+0x1C, kLockF450).
GT_FUNCTION(0x089AA5FCu, func_089AA5FC, Word, (Game &game, u32 self)) {
    constexpr u32 kLock4ACC = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4ACC);
    u32 object = word(game, self + 0x48u);
    if (object != 0u && word(game, object + 0x4u) == 0u) object = 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4ACC);
    return object;
}

// func_089AA658(out, source) -> out, after func_089A6A68(out, &source->member68) under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AA658u, func_089AA658, Void, (Game &game, u32 out, u32 source)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    (void)func_089A6A68(game, out, source + 0x68u);
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
}

// func_089AA6B0(this) -> the first element of the list +0x30..+0x34 (0 when empty), under kLock4AA4.
GT_FUNCTION(0x089AA6B0u, func_089AA6B0, Word, (Game &game, u32 self)) {
    constexpr u32 kLock4AA4 = 0x08CF4AA4u;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4AA4);
    const u32 first = word(game, self + 0x30u);
    const u32 result = first != word(game, self + 0x34u) ? word(game, first) : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4AA4);
    return result;
}

GT_FUNCTION(0x089AA910u, func_089AA910, Word, (Game &game, u32 self)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const u32 value = u8_at(game, self + 0xFCu);
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return value;
}

// func_089AA95C(this, float *a, float *b): *a, *b = the floats at +0xE4, +0xE8, under a lock.
GT_FUNCTION(0x089AA95Cu, func_089AA95C, Void, (Game &game, u32 self, u32 a, u32 b)) {
    constexpr u32 kPairLock = 0x08CF4A2Cu;
    {
        Frame frame(game, 0x20u);
        (void)gt_libc_page_heap_heap_lock(game, kPairLock);
    }
    put(game, a, word(game, self + 0xE4u));
    put(game, b, word(game, self + 0xE8u));
    gt_libc_page_heap_heap_unlock(game, kPairLock);
}

// func_089AAC8C(this) -> the topmost element of the stack (+0x24 bottom, +0x28 top) whose flags at
// +0x138 have 0x100 set, or NULL; under a lock.
GT_FUNCTION(0x089AAC8Cu, func_089AAC8C, Word, (Game &game, u32 self)) {
    constexpr u32 kStackLock = 0x08CF4A54u;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStackLock);
    const u32 bottom = word(game, self + 0x24u);
    u32 found = 0u;
    for (u32 top = word(game, self + 0x28u); top != bottom; top -= 4u) {
        const u32 element = word(game, top - 4u);
        if ((word(game, element + 0x138u) & 0x100u) != 0u) {
            found = element;
            break;
        }
    }
    (void)gt_libc_page_heap_heap_unlock(game, kStackLock);
    return found;
}

// func_089AAD34(self, obj): nothing happens when obj is null or func_089BD4DC(obj) differs from func_089AAC8C(self). changed = false; when the bit 0x1000000 of obj[0xE0] is set and func_08965CE0(obj) answers non-zero: the six words sp[8..0x18) are zeroed, func_08969B98(obj, sp + 8, sp + 0xC, sp + 0x10, sp + 0x14) fills the floats, sp[0x10] += sp[8], sp[0x14] += sp[0xC], the lock D_08CF4ACC (0x08CF4ACC) is taken (func_08B344E0)
// and the four floats self[0xC8..0xD4] take sp[8], sp[0xC], sp[0x10], sp[0x14] when any of them differs from its old value by more than 0.1f (changed = true); self[0xD8], self[0xDC], self[0xE0] take obj[0xD4], obj[0xD8], obj[0xDC] when different (changed = true); the lock is released (func_08B3457C). Then, when the bytes self[0xF8] and self[0xF9] are both zero or changed is false nothing more happens.
// Otherwise the other lock (0x08CF4A2C) is taken, p = (self[0xC8] + 1.0f, self[0xCC] + 1.0f) + ((self[0xD0] - 1.0f) - that, (self[0xD4] - 1.0f) - that) * (self[0xD8], self[0xDC]) goes to func_089A8A78(self, sp, sp + 4); self[0xE4] = sp[0] when self[0xF8] is set, self[0xE8] = sp[4] when self[0xF9] is set, self[0xEC] = self[0xE0], self[0xFA] = 1 and the lock is released.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (obj == 0u) return;`; `if (first != call_set(rt, ctx, 0x089AAC8Cu, {self})) return;`; `if ((word(rt, obj + 0xE0u) & 0x01000000u) != 0u && call_set(rt, ctx, 0x08965CE0u, {obj}) != 0u) {`; `const bool differs = tolerance < std::fabs(float_at(rt, box) - x) || tolerance < std::fabs(float_at(rt...`; `tolerance < std::fabs(float_at(rt, box + 8u) - float_at(rt, frame.at(0x10u))) || tolerance < std::fabs...`; `if (!(float_at(rt, self + 0xD8u) == float_at(rt, obj + 0xD4u))) {`; `if (!(float_at(rt, self + 0xDCu) == float_at(rt, obj + 0xD8u))) {`; `if (!(float_at(rt, self + 0xE0u) == float_at(rt, obj + 0xDCu))) {`; `if (byte_u(rt, self + 0xF8u) == 0u && byte_u(rt, self + 0xF9u) == 0u) return;`; `if (byte_u(rt, self + 0xF8u) != 0u) put(rt, self + 0xE4u, word(rt, frame.at(0u)));`; `if (byte_u(rt, self + 0xF9u) != 0u) put(rt, self + 0xE8u, word(rt, frame.at(4u)));`
GT_FUNCTION(0x089AAD34u, func_089AAD34, Void, (Game &game, u32 self, u32 obj)) {
    Frame frame(game, 0x40u);
    if (obj == 0u) return;
    const u32 first = func_089BD4DC(game, obj);
    if (first != func_089AAC8C(game, self)) return;
    bool changed = false;
    if ((word(game, obj + 0xE0u) & 0x01000000u) != 0u && func_08965CE0(game, obj) != 0u) {
        for (u32 offset = 8u; offset <= 0x14u; offset += 4u) put(game, frame.at(offset), 0u);
        func_08969B98(game, obj, frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u));
        const float f2 = float_at(game, frame.at(0x10u)) + float_at(game, frame.at(8u));
        const float f1 = float_at(game, frame.at(0x14u)) + float_at(game, frame.at(0xCu));
        put_float(game, frame.at(0x10u), f2);
        put_float(game, frame.at(0x14u), f1);
        gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
        const float tolerance = std::bit_cast<float>(0x3DCCCCCDu);
        const float x = float_at(game, frame.at(8u));
        const u32 box = self + 0xC8u;
        const bool differs = tolerance < std::fabs(float_at(game, box) - x) || tolerance < std::fabs(float_at(game, box + 4u) - float_at(game, frame.at(0xCu))) ||
                             tolerance < std::fabs(float_at(game, box + 8u) - float_at(game, frame.at(0x10u))) || tolerance < std::fabs(float_at(game, box + 0xCu) - float_at(game, frame.at(0x14u)));
        if (differs) {
            changed = true;
            put_float(game, box, x);
            put(game, box + 0xCu, word(game, frame.at(0x14u)));
            put(game, box + 4u, word(game, frame.at(0xCu)));
            put(game, box + 8u, word(game, frame.at(0x10u)));
        }
        if (!(float_at(game, self + 0xD8u) == float_at(game, obj + 0xD4u))) {
            put(game, self + 0xD8u, word(game, obj + 0xD4u));
            changed = true;
        }
        if (!(float_at(game, self + 0xDCu) == float_at(game, obj + 0xD8u))) {
            put(game, self + 0xDCu, word(game, obj + 0xD8u));
            changed = true;
        }
        if (!(float_at(game, self + 0xE0u) == float_at(game, obj + 0xDCu))) {
            put(game, self + 0xE0u, word(game, obj + 0xDCu));
            changed = true;
        }
        gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu);
    }
    if (u8_at(game, self + 0xF8u) == 0u && u8_at(game, self + 0xF9u) == 0u) return;
    if (!changed) return;
    const u32 lock = 0x08CF4A2Cu;
    gt_libc_page_heap_heap_lock(game, lock);
    const float x0 = float_at(game, self + 0xC8u) + 1.0f, y0 = float_at(game, self + 0xCCu) + 1.0f;
    const float x1 = float_at(game, self + 0xD0u) - 1.0f, y1 = float_at(game, self + 0xD4u) - 1.0f;
    const float wx = float_at(game, self + 0xD8u), wy = float_at(game, self + 0xDCu);
    put_float(game, frame.at(0u), x0 + hot::psp_mul(x1 - x0, wx));
    put_float(game, frame.at(4u), y0 + hot::psp_mul(y1 - y0, wy));  // the delay slot of the jal
    func_089A8A78(game, self, frame.at(0u), frame.at(4u));
    if (u8_at(game, self + 0xF8u) != 0u) put(game, self + 0xE4u, word(game, frame.at(0u)));
    if (u8_at(game, self + 0xF9u) != 0u) put(game, self + 0xE8u, word(game, frame.at(4u)));
    const u32 kept = word(game, self + 0xE0u);
    put8(game, self + 0xFAu, 1u);
    put(game, self + 0xECu, kept);  // the delay slot of the jal
    gt_libc_page_heap_heap_unlock(game, lock);
}

// func_089AB008(this, x): under the lock 0x08CF4ACC, the entry func_089AAC8C gives (if any) takes x
// (func_089A301C).
GT_FUNCTION(0x089AB008u, func_089AB008, Void, (Game &game, u32 self, u32 x)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, 0x08CF4ACCu);
        const u32 entry = func_089AAC8C(game, self);
        if (entry != 0u) (void)func_089A301C(game, entry, x);
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF4ACCu);
}

// func_089AB068(this) -> func_089A3130(func_089AAC8C(this)) (0 without one), under kLock4ACC.
GT_FUNCTION(0x089AB068u, func_089AB068, Word, (Game &game, u32 self)) {
    constexpr u32 kLock4ACC = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kLock4ACC);
    const u32 found = func_089AAC8C(game, self);
    const u32 result = found != 0u ? func_089A3130(game, found) : 0u;
    (void)gt_libc_page_heap_heap_unlock(game, kLock4ACC);
    return result;
}

// func_089AB0C8(this) -> the word at +0xC4; func_089AA910(this) -> the byte at +0xFC; both read
// under the lock at 0x08CF4ACC (taken and released around the read).
GT_FUNCTION(0x089AB0C8u, func_089AB0C8, Word, (Game &game, u32 self)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    const u32 value = word(game, self + 0xC4u);
    (void)gt_libc_page_heap_heap_unlock(game, kStateLock);
    return value;
}

// func_089AB114(this, object): under kStateLock, the selected object (+0xC4) moves to object — the old one
// loses bit 19 of +0xE0, the new one loses bit 14 and gains bit 19.
GT_FUNCTION(0x089AB114u, func_089AB114, Void, (Game &game, u32 self, u32 object)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kStateLock);
    }
    if (const u32 old = word(game, self + 196u); old != 0u) put(game, old + 224u, word(game, old + 224u) & ~0x80000u);
    put(game, self + 196u, object);
    if (object != 0u) {
        put(game, object + 224u, word(game, object + 224u) & ~0x4000u);
        const u32 now = word(game, self + 196u);
        put(game, now + 224u, word(game, now + 224u) | 0x80000u);
    }
    gt_libc_page_heap_heap_unlock(game, kStateLock);
}

// func_089AB194(this, holder *pending, const holder *next): under the lock at 0x08CF49DC, a pending
// object is queued on +0x178 (a 12-byte node, func_089FE2F0 / func_08B5C078); then pending = next.
GT_FUNCTION(0x089AB194u, func_089AB194, Void, (Game &game, u32 self, u32 pending, u32 next)) {
    {
        Frame frame(game, 0x20u);
        (void)gt_libc_page_heap_heap_lock(game, 0x08CF49DCu);
        if (word(game, pending) != 0u) {
            const u32 node = func_08A5BC20(game, 12u, 4u);
            if (node + 8u != 0u) (void)func_089FE2F0(game, node + 8u, pending);
            (void)func_08B5C078(game, node, self + 0x178u);
        }
        if (pending != next) (void)gt_core_holder_reset(game, pending, word(game, next));
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF49DCu);
}

GT_FUNCTION(0x089AB23Cu, func_089AB23C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x089AB244u, func_089AB244, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x089AB24Cu, func_089AB24C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x089AB254u, func_089AB254, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x089AB25Cu, func_089AB25C, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x089AB268u, func_089AB268, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

// func_089AB274(this): func_089A7414(this->ptr68, this) if set, under the lock at 0x08CF4ACC.
GT_FUNCTION(0x089AB274u, func_089AB274, Word, (Game &game, u32 self)) {
    constexpr u32 kStateLock = 0x08CF4ACCu;
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, kStateLock);
        const u32 target = word(game, self + 0x68u);
        if (target != 0u) (void)func_089A7414(game, target, self);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, kStateLock));
}

GT_FUNCTION(0x089AB2C4u, func_089AB2C4, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089A88F4(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x089AB370u, func_089AB370, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089AB2C4(game, out, source);
}

GT_FUNCTION(0x089AB3B0u, MRenderContext_closeOSKeyboard, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
        u32 slot = frame.at(0x0u);
        func_089AB370(game, slot, a1);
        if (word(game, slot) == 0u) gt_core_null_object_check(game);
        return gt_core_holder_destroy(game, slot);
    }
}

// 0x089AB444: 0x089AB370(scope), member at +0x14, 0x089D5B30(message) as the value, 0x08978D3C(member, value).
GT_FUNCTION(0x089AB444u, MRenderContext_flushKeyEvent, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_089AB370(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, object + 0x14u);
    const u32 value = func_089D5B30(game);
    func_08978D3C(game, member, value);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x089AB49C: the same with 0x08965418 as the getter and 0x0897BB18 as the action.
GT_FUNCTION(0x089AB49Cu, MRenderContext_filterWidgetEvent, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_089AB370(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, object + 0x14u);
    const u32 value = func_08965418(game);
    func_0897BB18(game, member, value);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x089AB4F4: the same with 0x08965418 as the getter and 0x08978D3C as the action.
GT_FUNCTION(0x089AB4F4u, MRenderContext_flushWidgetEvent, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    func_089AB370(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 member = word(game, object + 0x14u);
    const u32 value = func_08965418(game);
    func_08978D3C(game, member, value);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Walks the object at self through func_089AA658 / func_089A717C / func_089A7120 and finishes with func_089A6A7C or
// func_089A6A68, then func_08A5B9EC on the stack buffer; answers self.
GT_FUNCTION(0x089AB6D8u, func_089AB6D8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    func_089AA658(game, sp, a1);
    u32 object = word(game, sp);
    if (object == 0u) {
        gt_core_null_object_check(game);
    }
    const u32 first = func_089A717C(game, object);
    object = word(game, sp);
    bool second_ok = false;
    if (first != 0u) {
        if (object == 0u) {
            gt_core_null_object_check(game);
        }
        const u32 second = func_089A7120(game, object);
        second_ok = (second != 0u);
    }
    if (second_ok) {
        func_089A6A68(game, self, sp);
    } else {
        func_089A6A7C(game, self);
    }
    gt_core_holder_destroy(game, sp);
    return self;
}

// 0x089ABA7C (a1 = the key, a2 = the count, a3 = the source): with a positive count 0x089A354C(sp + 4, source, count)
// makes a value and its word is read in the destroy call's delay slot; 0x089AB370(sp, key) then makes the record at
// sp (asserted at 0x08CA50C4) and 0x089AAB80(record, value) gets it, then sp is destroyed.
GT_FUNCTION(0x089ABA7Cu, MRenderContext_setMousePositionOnFocus, Word, (Game &game, u32, u32 key, s32 count, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 temporary = frame.at(4u);
    u32 value = 0u;
    if (count > 0) {
        func_089A354C(game, temporary, source);
        value = word(game, temporary);
        gt_core_holder_destroy(game, temporary);
    }
    func_089AB370(game, frame.at(0u), key);
    const u32 record = word(game, frame.at(0u));
    if (record == 0u) gt_core_null_object_check(game);
    func_089AAB80(game, record, value);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_089ABB0C(this, const char *name) -> the style this's sheet (+0xB8) has for name (func_08A69B3C /
// func_08A7BFD0 into the context func_089A5CF0 gives), 0 without a sheet.
GT_FUNCTION(0x089ABB0Cu, func_089ABB0C, Word, (Game &game, u32 self, u32 name)) {
    if (word(game, self + 184u) == 0u) return 0u;
    Frame frame(game, 0x30u);
    (void)func_089A5CF0(game, frame.at(4u));
    const u32 sheet = word(game, self + 184u);
    if (sheet == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A69B3C(game, frame.at(0u), name);
    (void)func_08A7BFD0(game, sheet, frame.at(4u), frame.at(0u));
    (void)func_08A69D68(game, frame.at(0u));
    const u32 style = word(game, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    return style;
}

// func_089ABBB0(self): marks the children c of the list self[0x12C .. 0x130) that lie inside the rectangle (x, y, w, h) = (r4, r1, r2, r3)
// with r1 = func_089A8B50(self), r2 = func_089A8B68(self), r3 = func_089A8B80(self), r4 = func_089A8B38(self) (stored as sp[0] = r4, sp[4] =
// r1, sp[8] = r2, sp[0xC] = r3). Each child (when not null) gives a box (x0, y0, w0, h0) = func_08969B98(c, sp + 0x10, sp + 0x14, sp + 0x18,
// sp + 0x1C); it is outside when x0 + w0 < r4, r4 + r2 < x0, y0 + h0 < r1 or r3 + r1 < y0 (bit 8 of c[0xE4] cleared) and inside otherwise (bit
// 8 set, remembered). When one child was inside: the virtual slot 0x118 of self (self, sp, 0); then every child whose bit 8 is set has its box
// read again and slot 0x118 (self, sp + 0x10, 1) runs.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an
// independent read-only review, branch targets and delay slots included): `if (cursor == word(rt, list + 4u)) return;`; `if (cursor == end)
// return;`; `if (child != 0u) {`; `const bool outside = (x0 + float_at(rt, frame.at(0x18u)) < r4) || (right < x0) || (y0 + float_at(rt,
// frame.at(0x1Cu)) < r1) || ...`; `if (outside) {`; `while (cursor != end);`; `if (!any) return;`; `if (cursor == last) return;`; `if (child
// != 0u && (word(rt, child + 0xE4u) & 0x100u) != 0u) {`; `while (cursor != last);`. The v0 of the four early exits (list empty, range empty,
// nothing inside, a child that is null or has bit 8 clear in the second walk) was fixed after an independent review (it is the value the asm
// leaves, not the last callee's).
GT_FUNCTION(0x089ABBB0u, func_089ABBB0, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x60u);
    const u32 list = self + 0x12Cu;
    u32 cursor = word(game, list);
    if (cursor == word(game, list + 4u)) {
        return cursor;  // the asm has loaded v0 = list end (equal to the begin here) for the compare
    }
    const float r1 = func_089A8B50(game, self);
    const float r2 = func_089A8B68(game, self);
    const float r3 = func_089A8B80(game, self);
    const float r4 = func_089A8B38(game, self);
    const u32 end = word(game, self + 0x130u);
    const float right = r4 + r2;
    const float bottom = r3 + r1;
    put_float(game, frame.at(0u), r4);
    put_float(game, frame.at(4u), r1);
    put_float(game, frame.at(8u), r2);
    put_float(game, frame.at(0xCu), r3);
    put(game, frame.at(0x10u), 0u);
    put(game, frame.at(0x14u), 0u);
    put(game, frame.at(0x18u), 0u);
    put(game, frame.at(0x1Cu), 0u);
    if (cursor == end) {
        return cursor;  // 089ABC30: v0 = s0 before the beq
    }
    bool any = false;
    do {
        const u32 child = word(game, cursor);
        if (child != 0u) {
            func_08969B98(game, child, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu));
            const float x0 = float_at(game, frame.at(0x10u));
            const float y0 = float_at(game, frame.at(0x14u));
            const bool outside = (x0 + float_at(game, frame.at(0x18u)) < r4) || (right < x0) ||
                                 (y0 + float_at(game, frame.at(0x1Cu)) < r1) || (bottom < y0);
            const u32 again = word(game, cursor);  // lw v1, 0(s0): the element is read again after the call
            const u32 flags = word(game, again + 0xE4u);
            if (outside) {
                put(game, again + 0xE4u, flags & ~0x100u);
            } else {
                any = true;
                put(game, again + 0xE4u, flags | 0x100u);
            }
        }
        cursor += 4u;
    } while (cursor != end);
    if (!any) {
        return cursor;  // the delay slot of the loop branch: v0 = s0 = end
    }
    result = call_pointer(game, word(game, word(game, self) + 0x118u), {self, frame.at(0u), 0u}).v0;
    cursor = word(game, list);
    const u32 last = word(game, self + 0x130u);
    if (cursor == last) return result;
    do {
        const u32 child = word(game, cursor);
        cursor += 4u;
        result = child;  // lw v0, 0(a0)
        if (child != 0u) {
            answer = word(game, child + 0xE4u) & 0x100u; result = answer;  // lw v0, 0xE4(v0); andi v0, v0, 0x100
            if (answer != 0u) {
                func_08969B98(game, child, frame.at(0x10u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu));
                result = call_pointer(game, word(game, word(game, self) + 0x118u), {self, frame.at(0x10u), 1u}).v0;
            }
        }
    } while (cursor != last);
    return result;
}

// func_089ABF68(this): a local holder h is filled by func_089AA658(&h, this); its object o = h[0] (null: the assert func_08A5BB7C(0x08CA50AC), the code goes on with the null object) must answer
// func_089A717C(o) non-zero, and then func_089A7120(o) zero: only then a second holder g (frame[0]) is filled by func_089A6A58(&g, 0x08CF6ED8), handed to func_089ABDCC(this, &g) and released.
// h is released last. v0 = that release's.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): null objects (the `bnez` skips the assert func_08A5BB7C(0x08CA50AC); the code goes on with the null object) and func_089A7120 answering 0 (the second holder: func_089A6A58, func_089ABDCC and its release). The compared cases take func_089A7120 non-zero.
GT_FUNCTION(0x089ABF68u, func_089ABF68, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    func_089AA658(game, frame.at(4u), self);
    u32 object = word(game, frame.at(4u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    if (func_089A717C(game, object) != 0u) {
        object = word(game, frame.at(4u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        if (func_089A7120(game, object) == 0u) {
            func_089A6A58(game, frame.at(0u), 0x08CF6ED8u);
            func_089ABDCC(game, self, frame.at(0u));
            gt_core_holder_destroy(game, frame.at(0u));
        }
    }
    gt_core_holder_destroy(game, frame.at(4u));
}

} // namespace gt::game
