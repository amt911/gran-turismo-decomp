// Functions from 089D8000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x089D8374u, func_089D8374, Word, (Game &game)) {
    return word(game, 0x08CF5294u);
}

GT_FUNCTION(0x089D8380u, func_089D8380, Word, (Game &game)) {
    return func_089D8374(game);
}

GT_FUNCTION(0x089D8388u, func_089D8388, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5294u, answer);
    return result;
}

GT_FUNCTION(0x089D83ACu, func_089D83AC, Word, (Game &game)) {
    put(game, 0x08CF5294u, 0u);
    return ((0x08CF5294u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089D83B8u, func_089D83B8, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089D83F4u, func_089D83F4, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = u8_at(game, a0 + 0x8Cu);
    return float_at(game, a0 + (answer == 0u ? 0x84u : 0x88u));
}

GT_FUNCTION(0x089D8410u, func_089D8410, Float, (Game &game, u32 a0)) {
    u32 answer = 0u;
    answer = u8_at(game, a0 + 0x8Cu);
    return float_at(game, a0 + (answer == 0u ? 0x88u : 0x84u));
}

GT_FUNCTION(0x089D846Cu, func_089D846C, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 141u, value);
}

// Registers the two classes and seven members when phase is 1 and magic is 0xFFFF; otherwise returns 1 or 0xFFFF.
GT_FUNCTION(0x089D84E8u, func_089D84E8, Word, (Game &game, u32 phase, u32 magic)) {
    Frame frame(game, 0x50u);
    if (phase != 1u) return 1u;
    if (magic != 0xFFFFu) return 0xFFFFu;
    u32 result = func_08A92114(game, 0x08CF5280u, 0x08CA71C8u, 0xA8u, 0x089D8388u, 0x089D95C4u, 0x089D83ACu);
    result = func_0897D534(game, 0x08CF5270u, 0x08CA71C8u, 0x089D9060u, 0x089D8EF8u);
    struct Member {
        u32 destination;
        u32 name;
        u32 pair;
        u32 record_offset;
    };
    static constexpr Member members[] = {
        {0x08CF52FCu, 0x08CA71D8u, 0x08C8D1C8u, 0x30u}, {0x08CF52ECu, 0x08CA71E8u, 0x08C8D1C0u, 0x28u},
        {0x08CF52DCu, 0x08CA71FCu, 0x08C8D1B8u, 0x20u}, {0x08CF52CCu, 0x08CA7208u, 0x08C8D1B0u, 0x18u},
        {0x08CF52BCu, 0x08CA7214u, 0x08C8D1A8u, 0x10u}, {0x08CF52ACu, 0x08CA7220u, 0x08C8D1A0u, 0x8u},
        {0x08CF529Cu, 0x08CA7228u, 0x08C8D198u, 0x0u},
    };
    for (const Member &member : members) {
        const u32 record = frame.at(member.record_offset);
        put(game, record, word(game, member.pair));
        put(game, record + 4u, word(game, member.pair + 4u));
        result = func_08C045A0(game, member.destination, member.name, record);
    }
    return result;
}

// func_089D8738(this): +0x9C = +0x84 + +0x88 plus, for each of the virtual +0x1C8 parts, the three floats
// +0xC..+0x14 of virtual +0x1D4(i); then virtual +0x19C.
GT_FUNCTION(0x089D8738u, func_089D8738, Void, (Game &game, u32 self)) {
    put(game, self + 0x9Cu, std::bit_cast<u32>(float_at(game, self + 0x84u) + float_at(game, self + 0x88u)));
    {
        Frame frame(game, 0x20u);
        const auto count = static_cast<s32>(call_pointer(game, word(game, word(game, self) + 0x1C8u), {self}).v0);
        for (s32 i = 0; i < count; ++i) {
            const float total = float_at(game, self + 0x9Cu);
            const u32 part = call_pointer(game, word(game, word(game, self) + 0x1D4u), {self, static_cast<u32>(i)}).v0;
            const float sum = float_at(game, part + 0xCu) + float_at(game, part + 0x10u) + float_at(game, part + 0x14u);
            put(game, self + 0x9Cu, std::bit_cast<u32>(total + sum));
        }
    }
    call_address(game, word(game, word(game, self) + 0x19Cu), {self});
}

// func_089D87E0(this, float total): rescales the layout (+0x9C is the current total) to total >= 0 — the two
// extents (func_089D83F4 / func_089D8410 into func_089D842C / func_089D844C) and each item's (virtual +0x1D4
// of the count virtual +0x1C8) three sizes +0xC..+0x14; from an empty total the items share it evenly.
GT_FUNCTION(0x089D87E0u, func_089D87E0, Void, (Game &game, u32 self, float total)) {
    if (!(0.0f <= total)) return;
    Frame frame(game, 0x20u);
    const auto count = [&] { return call_pointer(game, word(game, word(game, self) + 456u), {self}).v0; };
    const auto item = [&](u32 i) { return call_pointer(game, word(game, word(game, self) + 468u), {self, i}).v0; };
    const float current = float_at(game, self + 156u);
    if (0.0f < current) {
        const float width = func_089D83F4(game, self);
        (void)func_089D842C(game, self, hot::psp_mul(total, width / current));
        const float height = func_089D8410(game, self);
        (void)func_089D844C(game, self, hot::psp_mul(total, height / float_at(game, self + 156u)));
        const auto n = static_cast<s32>(count());
        for (s32 i = 0; i < n; ++i) {
            const u32 entry = item(static_cast<u32>(i));
            const float a = float_at(game, entry + 12u), b = float_at(game, entry + 16u), c = float_at(game, entry + 20u);
            put_float(game, entry + 12u, hot::psp_mul(total, a / float_at(game, self + 156u)));
            put_float(game, entry + 16u, hot::psp_mul(total, b / float_at(game, self + 156u)));
            put_float(game, entry + 20u, hot::psp_mul(total, c / float_at(game, self + 156u)));
        }
    } else {
        (void)func_089D842C(game, self, 0.0f);
        (void)func_089D844C(game, self, 0.0f);
        const float share = total / static_cast<float>(static_cast<s32>(count()));
        const auto n = static_cast<s32>(count());
        for (s32 i = 0; i < n; ++i) {
            const u32 entry = item(static_cast<u32>(i));
            put_float(game, entry + 20u, share);
            put(game, entry + 12u, 0u);
            put(game, entry + 16u, 0u);
        }
    }
    put_float(game, self + 156u, total);
}

GT_FUNCTION(0x089D8974u, func_089D8974, Void, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A0F560(game, self, other);
        if (other == 0u) return;
        (void)func_08B855E0(game, self + 0x78u, other + 0x78u);
    }
    put8(game, self + 0x8Du, u8_at(game, other + 0x8Du));
    for (u32 offset = 0x7Cu; offset < 0x8Cu; offset += 4u) put(game, self + offset, word(game, other + offset));
    put8(game, self + 0x8Cu, u8_at(game, other + 0x8Cu));
}

// Forwarders: func_089D8A54(key) -> func_08A0FD20(key, the table at 0x08CF6ED8); func_0894E9B4(this, a)
// -> func_0894E87C(this, a, 0, 0.0); func_08B0EA48(a, b) -> func_08B112FC(b, a).
GT_FUNCTION(0x089D8A54u, func_089D8A54, Void, (Game &game, u32 a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; func_08A0FD20(game, a0, kLookupTable); }

GT_FUNCTION(0x089D8A60u, func_089D8A60, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

GT_FUNCTION(0x089D8A68u, func_089D8A68, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A0FD20(game, a0, a1);
}

GT_FUNCTION(0x089D8A70u, func_089D8A70, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x089D8A78u, func_089D8A78, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x089D8A80u, func_089D8A80, Word, (Game &game, u32 a0)) {
    return func_08A0FD20(game, a0, 0x08CF6ED8u);
}

// 0x089D8B38: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089D8A8C(a0, a1).
GT_FUNCTION(0x089D8B38u, func_089D8B38, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A0FD20(game, self, 0x08CF6ED8u);
    }
    return func_089D8A8C(game, self, other);
}

// 0x089D8B78: call 0x08A0FD20(a0, 0x08CF6ED8); tail 0x089D8A8C(a0, a1).
GT_FUNCTION(0x089D8B78u, func_089D8B78, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A0FD20(game, self, 0x08CF6ED8u);
    }
    return func_089D8A8C(game, self, other);
}

// 0x089D8C20 (a0 = the object): the vtables 0x08CBCDE0 at *this and 0x08CBCFCC at +0x38, the block at +0x78
// released, then 0x08A101F8(this) and 0x08A5BC54(this, 0xA8, 4).
GT_FUNCTION(0x089D8C20u, func_089D8C20, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBCDE0u);
    put(game, self + 0x38u, 0x08CBCFCCu);
    {
        const u32 block = word(game, self + 0x78u);
        const u32 inner = block - 0xCu;
        if (inner != 0x08D74FD0u) {
            const u32 reference = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(reference) <= 0) func_08B8542C(game, inner);
        }
    }
    func_08A101F8(game, self);
    func_08A5BC54(game, self);
}

// 0x089D8DB0 (a0 = this): the vtables at +0 and +0x38, the function table word at +0x78, the zeroed fields. v0 = 0x08D74FDC.
GT_FUNCTION(0x089D8DB0u, func_089D8DB0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A0FDD8(game, self);
    put(game, self, 0x08CBCDE0u);
    put(game, self + 0x38u, 0x08CBCFCCu);
    put(game, self + 0x78u, 0x08D74FDCu);
    put(game, self + 0xA4u, 0u);
    put(game, self + 0x7Cu, 0u);
    put(game, self + 0x80u, 0u);
    put(game, self + 0x84u, 0u);
    put(game, self + 0x88u, 0u);
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    put(game, self + 0x90u, 0u);
    put(game, self + 0x94u, 0u);
    put(game, self + 0x98u, 0u);
    put(game, self + 0x9Cu, 0u);
    put(game, self + 0xA0u, 0u);
    return 0x08D74FDCu;
}

// func_089D8E2C(this): base func_08A0FDD8, two vtables, an empty string at +0x78, the rest cleared;
// func_089D8974(this, other): func_08A0F560, then other's string (func_08B855E0) and fields +0x7C..+0x8D.
GT_FUNCTION(0x089D8E2Cu, func_089D8E2C, Void, (Game &game, u32 self)) {
    constexpr u32 kEmptyString = 0x08D74FDCu;
    {
        Frame frame(game, 0x10u);
        (void)func_08A0FDD8(game, self);
    }
    put(game, self, 0x08CBCDE0u);
    put(game, self + 0x38u, 0x08CBCFCCu);
    put(game, self + 0x78u, kEmptyString);
    put(game, self + 0xA4u, 0u);
    for (u32 offset = 0x7Cu; offset < 0x8Cu; offset += 4u) put(game, self + offset, 0u);
    put8(game, self + 0x8Cu, 0u);
    put8(game, self + 0x8Du, 0u);
    for (u32 offset = 0x90u; offset < 0xA4u; offset += 4u) put(game, self + offset, 0u);
}

GT_FUNCTION(0x089D8EA8u, func_089D8EA8, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76E2Cu + 0x8u);
    func_08BE9B60(game, 0x08D76E2Cu, argument_value);
}

GT_FUNCTION(0x089D8EF8u, func_089D8EF8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C04F64(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x089D9060u, func_089D9060, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C04F64(game);
    }
    func_089D8F3C(game, object);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x089D95D0u, func_089D95D0, Void, (Game &game, u32 self, u32 visitor)) {
    const Frame frame(game, 0x30u);
    const u32 table = word(game, visitor);
    put(game, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), 0x08CCD9C0u);
    put(game, frame.at(0x10u), self + 0x8Du);
    call_pointer(game, word(game, table + 0x8u), {visitor, frame.at(0x4u), self + 0x8Du, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, header);
}

// 0x089D9850 (a0 = destination object, a1 = pointer to the source object): builds a stack wrapper (vtable 0x08CCD9D8, the
// shared reference block, -1 at +0x10, its own address at +0x14) on the source's virtual +8, then runs 0x089D86E8 with the
// destination and the wrapper, releasing both reference blocks the way the smart-pointer temporaries are. v0 is the last
// release call's result, else the wrapper's first word.
GT_FUNCTION(0x089D9850u, func_089D9850, Void, (Game &game, u32 destination, u32 holder)) {
    constexpr u32 kEmptyBlock = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    const u32 wrapper = frame.at(4u);
    put(game, frame.at(0x10u), 0xFFFFFFFFu);
    put(game, frame.at(0x0Cu), kEmptyBlock + 0x0Cu);
    put(game, frame.at(4u), kEmptyBlock + 0x0Cu);
    put(game, frame.at(8u), 0x08CCD9D8u);
    put(game, frame.at(0x14u), wrapper);
    const u32 vtable = word(game, holder);  // asm: a2 = lw 0($a1); v0 = lw 8($a2)
    call_pointer(game, word(game, vtable + 8u), {holder, frame.at(8u)});
    put(game, frame.at(8u), 0x08CCD990u);
    const u32 first_block = word(game, frame.at(0x0Cu)) - 0x0Cu;
    if (first_block != kEmptyBlock) {
        const u32 count = func_08B60804(game, word(game, frame.at(0x0Cu)) - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, first_block);
    }
    func_089D86E8(game, destination, wrapper);
    const u32 second_block = word(game, frame.at(4u)) - 0x0Cu;
    if (second_block != kEmptyBlock) {
        const u32 count = func_08B60804(game, word(game, frame.at(4u)) - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, second_block);
    }
}

// func_089D9D2C(this) -> func_089D9B90(this) (0 when bit 19 of +0x60 is set); 1 unless bit 18 is set, in
// which case the virtual +0x1C4 (this, 1) runs first.
GT_FUNCTION(0x089D9D2Cu, func_089D9D2C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    u32 result = 0u;
    if ((word(game, self + 0x60u) & 0x80000u) == 0u) result = func_089D9B90(game, self, a1);
    if ((word(game, self + 0x60u) & 0x40000u) == 0u) {
        return 1u;
    }
    (void)call_address(game, word(game, word(game, self) + 0x1C4u), {self, 1u});
    return result;
}

// func_089D9E30(this): func_089D9B88(this, the float at +0x9C), then +0xA0 = the word at +0x80.
GT_FUNCTION(0x089D9E30u, func_089D9E30, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_089D9B88(game, self, float_at(game, self + 0x9Cu));
    }
    answer = word(game, self + 0x80u); result = answer;
    put(game, self + 0xA0u, answer);
    return result;
}

// Calls 089D9B88 with 0.0 and clears the word at +0xA0.
GT_FUNCTION(0x089D9E60u, func_089D9E60, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 result = func_089D9B88(game, self, 0.0f);
    put(game, self + 0xA0u, 0u);
    return result;
}

// 0x089D9F04 (a0 = object, a1 = index, a2 = extra): if byte(this + 0x8C) != 0: index = vcall_slot(0x1C8)(this) - index - 1;
// method = word(vtable + 0x1D4) (read before the test); r = method(this, index); tail call 0x089D7580(r, extra).
GT_FUNCTION(0x089D9F04u, func_089D9F04, Word, (Game &game, u32 self, u32 index, u32 extra)) {
    u32 result;
    {
        Frame frame(game, 0x20u);
        const u32 table = word(game, self);
        const u32 method = word(game, table + 0x1D4u);
        if (u8_at(game, self + 0x8Cu) != 0u) {
            const u32 count = call_address(game, word(game, table + 0x1C8u), {self}).v0;
            index = count - index - 1u;
        }
        result = call_address(game, method, {self, index}).v0;
    }
    return func_089D7580(game, result, extra);
}

GT_FUNCTION(0x089D9F7Cu, func_089D9F7C, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    u32 s0 = a2;
    u32 s1 = a1;
    Frame frame(game, 0x20u);
    const u32 vt = word(game, self);
    const u32 flag = u8_at(game, self + 0x8Cu);
    const u32 s3 = word(game, vt + 0x1D4u);
    if (flag != 0u) {
        s0 = (a2 < 1u) ? 1u : 0u;
        const u32 n = call_pointer(game, word(game, vt + 0x1C8u), {self, a1, a2, vt}).v0;
        s1 = n - a1 - 1u;
    }
    const u32 result = call_pointer(game, s3, {self, s1, a2, vt}).v0;
    put(game, result + 8u, s0);
    return result;
}

// func_089DA070(this, i, value): stores value into item i's +0xC (virtual +0x1D4) — counted from the end
// (virtual +0x1C8) into +0x10 when reversed (+0x8C) — then the virtual +0x198 refreshes this.
GT_FUNCTION(0x089DA070u, func_089DA070, Void, (Game &game, u32 self, u32 i, float value)) {
    {
        Frame frame(game, 0x20u);
        const u32 item_of = word(game, word(game, self) + 468u);
        if (u8_at(game, self + 140u) != 0u) {
            // `jalr v0` for the count (v0 = the target), `jalr s0` for the item (v0 = the count)
            const u32 count = call_pointer(game, word(game, word(game, self) + 456u), {self, i}).v0;
            put_float(game, call_address(game, item_of, {self, count - i - 1u}).v0 + 16u, value);
        } else {
            put_float(game, call_pointer(game, word(game, word(game, self) + 468u), {self, i}).v0 + 12u, value);
        }
    }
    call_address(game, word(game, word(game, self) + 408u), {self});
}

// Stores the float in a child picked by index (or the default one), then calls the method at +0x198.
GT_FUNCTION(0x089DA100u, func_089DA100, Word, (Game &game, u32 self, u32 index, float amount)) {
    u32 answer = 0u;
    u32 method = 0u;
    {
        const Frame frame(game, 0x20u);
        if (u8_at(game, self + 0x8Cu) != 0u) {
            const u32 table = word(game, self);
            const u32 counter = word(game, table + 0x1C8u);
            const u32 picker = word(game, table + 0x1D4u);
            const u32 count = call_pointer(game, counter, {self, index}).v0;
            low_word_before(game, count - index); const u32 child = call_address(game, picker, {self, count - index - 1u}).v0;
            put_float(game, child + 0xCu, amount);
        } else {
            const u32 child = call_pointer(game, word(game, word(game, self) + 0x1D4u), {self, index}).v0;
            put_float(game, child + 0x10u, amount);
        }
        low_word_before(game, word(game, self)); answer = word(game, self); low_word_before(game, answer);
        method = word(game, answer + 0x198u);
    }
    return call_address(game, method, {self}).v0;
}

GT_FUNCTION(0x089DA190u, func_089DA190, Word, (Game &game, u32 self, u32 index, float value)) {
    // Sets the float at +0x14 of the indexed item (counted from the end when flagged), then notifies.
    Frame frame(game, 0x20);
    const u32 table = word(game, self);
    const u32 flag = u8_at(game, self + 0x8C);
    const u32 get_item = word(game, table + 0x1D4);
    if (flag != 0) {
        const u32 count = call_pointer(game, word(game, table + 0x1C8), {self, index}).v0;
        index = count - index - 1;
    }
    const u32 item = call_pointer(game, get_item, {self, index}).v0;
    put_float(game, item + 0x14, value);
    const u32 current = word(game, self);
    low_word_before(game, current);
    frame.close();
    return call_address(game, word(game, current + 0x198), {self}).v0;
}

// A virtual call on this (slot +0x1C8) when the flag byte at +0x8C is set: the count becomes result - count - 1.
// Then the call through slot +0x1D0 with this and the count; v0 = word 4 of its result.
GT_FUNCTION(0x089DA284u, func_089DA284, Word, (Game &game, u32 self, u32 count)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, self);
    const u32 final_fn = word(game, table + 0x1D0u);
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 pre = word(game, table + 0x1C8u);
        const u32 n = call_address(game, pre, {self}).v0;
        count = n - count - 1u;
    }
    const u32 result = call_address(game, final_fn, {self, count}).v0;
    return word(game, result + 4u);
}

// 0x089DA2EC: count_then_call with the final call 0x089D7640.
GT_FUNCTION(0x089DA2ECu, func_089DA2EC, Word, (Game &game, u32 self, u32 other, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 vtable = word(game, other);
    const u32 slot = word(game, vtable + 0x1D0u);
    if (u8_at(game, other + 0x8Cu) != 0u) {
        const u32 r = call_address(game, word(game, vtable + 0x1C8u), {other, other}).v0;
        count = r - count - 1u;
    }
    const u32 result = call_address(game, slot, {other, count}).v0;
    func_089D7640(game, self, result);
    return self;
}

// 0x089DA3E4: count_then_call with the final call 0x089D75D8.
GT_FUNCTION(0x089DA3E4u, func_089DA3E4, Word, (Game &game, u32 self, u32 other, u32 count)) {
    Frame frame(game, 0x20u);
    const u32 vtable = word(game, other);
    const u32 slot = word(game, vtable + 0x1D0u);
    if (u8_at(game, other + 0x8Cu) != 0u) {
        const u32 r = call_address(game, word(game, vtable + 0x1C8u), {other, other}).v0;
        count = r - count - 1u;
    }
    const u32 result = call_address(game, slot, {other, count}).v0;
    func_089D75D8(game, self, result);
    return self;
}

// func_089DA468(this, i) -> the edge of part i (virtual +0x1D0): its +0xC, or for a reversed list (+0x8C) the
// +0x10 of part (count (virtual +0x1C8) - i - 1).
GT_FUNCTION(0x089DA468u, func_089DA468, Float, (Game &game, u32 self, u32 i)) {
    Frame frame(game, 0x10u);
    const u32 part_of = word(game, word(game, self) + 0x1D0u);
    if (u8_at(game, self + 140u) != 0u) {
        const u32 count = call_pointer(game, word(game, word(game, self) + 0x1C8u), {self}).v0;
        low_word_before(game, count - i);
        return float_at(game, call_address(game, part_of, {self, count - i - 1u}).v0 + 16u);
    } else {
          // an empty method hands its own address back
        return float_at(game, call_pointer(game, part_of, {self, i}).v0 + 12u);
    }
}

// func_089DA5C0(self = a0, out = a1): answers 1 and stores a fraction through `out`, or 0 (nothing stored). Not applicable (v0 = 0) when self[0xA4] >= self->vtable[0x1C8](self) (signed), when self[0x90] + 1/120 (0x3C088889) is below func_089D83F4(self)'s float, or when self[0x9C] - func_089D8410(self) is below self[0x90] - 1/120.
// Otherwise s0 = self[0xA4], f20 = self[0x94], f22 = self[0x98], f23 = func_089DA558(self, s0) and the offset f20 = (self[0x90] - f20) - func_089DA468(self, s0) when func_089DA370(self, s0) is 0, else (f22 - self[0x90]) - func_089DA4E0(self, s0). *out = 0.0f when f20 < 0 or f23 <= 0; 1.0f when f23 < f20; else
// (the byte self[0x8C] != 0 first turns s0 into self->vtable[0x1C8](self) - s0 - 1) r = self->vtable[0x1D0](self, s0) (the slot is read before the 0x1C8 call) and *out = func_089D7294(r; f12 = f20 / f23)'s float result.
// Branches the routes do not take (from `tools.decomp_gate coverage`, checked against the asm by hand and by an independent read-only review): `if (!(signed_of(s0) < signed_of(limit))) {`; `if (f20 < ctx.fpr[0]) {`; `if (f1 < f2) {`; `if (f23 < f20) {`; `if (!(0.0f < f23)) {`.
GT_FUNCTION(0x089DA5C0u, func_089DA5C0, Word, (Game &game, u32 self, u32 out)) {
    const Frame original_frame(game, 0x30u);
    u32 s0 = word(game, self + 0xA4u);
    const u32 limit = call_virtual(game, self, 0x1C8u, {self}).v0;
    if (!(signed_of(s0) < signed_of(limit))) {
        return 0u;
    }
    const float f21 = float_at(game, self + 0x90u);
    const float step = std::bit_cast<float>(0x3C088889u);
    float f20 = f21 + step;
    const float answer = func_089D83F4(game, self);
    if (f20 < answer) {
        return 0u;
    }
    const float answer_2 = func_089D8410(game, self);
    {
        const float f1 = float_at(game, self + 0x9Cu) - answer_2;
        const float f2 = f21 - step;
        if (f1 < f2) {
            return 0u;
        }
    }
    s0 = word(game, self + 0xA4u);
    f20 = float_at(game, self + 0x94u);
    const float f22 = float_at(game, self + 0x98u);
    const float answer_3 = func_089DA558(game, self, s0);
    const float f23 = answer_3;
    const u32 flag = func_089DA370(game, self, s0);
    if (flag == 0u) {
        const float answer_4 = func_089DA468(game, self, s0);
        f20 = (f21 - f20) - answer_4;
    } else {
        const float answer_5 = func_089DA4E0(game, self, s0);
        f20 = (f22 - f21) - answer_5;
    }
    if (f20 < 0.0f) {
        put_float(game, out, 0.0f);
        return 1u;
    }
    if (f23 < f20) {
        put_float(game, out, 1.0f);
        return 1u;
    }
    if (!(0.0f < f23)) {
        put_float(game, out, 0.0f);
        return 1u;
    }
    const u32 slot_1d0 = word(game, word(game, self) + 0x1D0u);
    if (u8_at(game, self + 0x8Cu) != 0u) {
        const u32 count = call_virtual(game, self, 0x1C8u, {self}).v0;
        s0 = (count - s0) - 1u;
    }
    const u32 r = call_address(game, slot_1d0, {self, s0}).v0;
    const float answer_6 = func_089D7294(game, r, f20 / f23);
    put_float(game, out, answer_6);
    return 1u;
}

GT_FUNCTION(0x089DA8B0u, func_089DA8B0, Word, (Game &game)) {
    return word(game, 0x08CF5330u);
}

GT_FUNCTION(0x089DA8BCu, func_089DA8BC, Word, (Game &game)) {
    return func_089DA8B0(game);
}

GT_FUNCTION(0x089DA8C4u, func_089DA8C4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF5330u, answer);
    return result;
}

GT_FUNCTION(0x089DA8E8u, func_089DA8E8, Word, (Game &game)) {
    put(game, 0x08CF5330u, 0u);
    return ((0x08CF5330u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089DA8F4u, func_089DA8F4, Word, (Game &, u32 self)) {
    return self + 400u;
}

GT_FUNCTION(0x089DA8FCu, func_089DA8FC, Word, (Game &, u32 self)) {
    return self + 336u;
}

GT_FUNCTION(0x089DA904u, func_089DA904, Word, (Game &, u32 self)) {
    return self + 368u;
}

GT_FUNCTION(0x089DA950u, func_089DA950, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot); low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment); low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

GT_FUNCTION(0x089DA98Cu, func_089DA98C, Word, (Game &, u32 self)) {
    return self + 308u;
}

// func_089DAEA0(this, i, x, y, dx, dy): writes the point pair (x, y), (x + dx, y + dy) at i of the current
// buffer (bit 7 of +0x140 picks +0xEC or +0xF8).
GT_FUNCTION(0x089DAEA0u, func_089DAEA0, Void, (Game &game, u32 self, u32 i, float f0, float f1, float f2, float f3)) {
    const auto buffer = [&] { return word(game, self + 0xECu + ((word(game, self + 0x140u) >> 7) & 1u) * 12u); };
    const float x0 = f0 + 0.0f;
    const float y0 = f1 + 0.0f;
    u32 at = buffer() + (i << 3);
    put(game, at + 0x4u, std::bit_cast<u32>(y0));
    put(game, at, std::bit_cast<u32>(x0));
    const float x1 = f0 + f2;
    const float y1 = f1 + f3;
    at = buffer() + ((i + 1u) << 3);
    put(game, at + 0x4u, std::bit_cast<u32>(y1));
    put(game, at, std::bit_cast<u32>(x1));
}

// The object's size as two floats.
GT_FUNCTION(0x089DB230u, func_089DB230, Void, (Game &game, u32 self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    const u32 info = word(game, self + 0x13Cu);
    if (info != 0u) {
        put_float(game, first, static_cast<float>(s16_at(game, info + 0x12u)));
        const u32 again = word(game, self + 0x13Cu);
        if (again == 0u) gt_core_null_object_check(game);
        put_float(game, second, static_cast<float>(s16_at(game, again + 0x14u)));
    }
}

GT_FUNCTION(0x089DB308u, func_089DB308, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089DA8BC(game);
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

GT_FUNCTION(0x089DB3B4u, func_089DB3B4, Void, (Game &game, u32 out, u32 source)) {
    func_08969190(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089DB308(game, out, source);
}

// 0x089D8B78: no class-name constant — the base constructor and the tail call both get the caller's a1.
GT_FUNCTION(0x089DB3F4u, func_089DB3F4, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_08969190(game, self, 0x08CF6ED8u);
    }
    return func_089DB308(game, self, name);
}

GT_FUNCTION(0x089DB434u, func_089DB434, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969180(game, a0, a1);
}

GT_FUNCTION(0x089DB43Cu, func_089DB43C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969180(game, a0, a1);
}

GT_FUNCTION(0x089DB444u, func_089DB444, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969190(game, a0, a1);
}

GT_FUNCTION(0x089DB44Cu, func_089DB44C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08969190(game, a0, a1);
}

// Sequences: func_089DB55C(this): func_0896B0E4(this), then func_089DB454(this, 1); func_08999F68(this):
// func_08A009BC(this), then func_08999CB4(this, 0); func_08954870(this): func_089547A0(this), then
// func_0895469C(this).
GT_FUNCTION(0x089DB55Cu, func_089DB55C, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0896B0E4(game, self, a1);
    }
    return func_089DB454(game, self, 1u);
}

GT_FUNCTION(0x089DB73Cu, func_089DB73C, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76E54u + 0x8u);
    func_08BE9B60(game, 0x08D76E54u, argument_value);
}

GT_FUNCTION(0x089DB78Cu, func_089DB78C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08C07064(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

// Script registration of a class: names `object` through its virtual setter, replaces the weak handle at +0x38, then registers
// the class members and methods on `object`. Returns what the last registration leaves.
GT_FUNCTION(0x089DB7D0u, func_089DB7D0, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x70u);
    const u32 name = frame.at(4u);
    const u32 set_name = word(game, word(game, object) + 0x108u);
    func_08B85EB8(game, name, 0x08CA752Cu, frame.at(1u));
    call_address(game, set_name, {object, name});

    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, representation);
    }

    const u32 handle = func_08965B18(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const u32 previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    // Copies one word of the constant member descriptors into the frame.
    const auto copy = [&](u32 offset, u32 source) { put(game, frame.at(offset), word(game, source)); };

    func_08B8850C(game, object, 0x08CF6F14u, 0x089DE970u);
    copy(0x58u, 0x08C8D3F4u);
    copy(0x5Cu, 0x08C8D3F8u);
    copy(0x50u, 0x08C8D3ECu);
    copy(0x54u, 0x08C8D3F0u);
    func_08C06ED8(game, object, 0x08CA7440u, frame.at(0x58u), frame.at(0x50u));
    func_08B878E8(game, object, 0x08CA7538u, 0x089DC10Cu, 0x089DC10Cu);
    func_08B878E8(game, object, 0x08CA7544u, 0x089DF050u, 0x089DF050u);
    func_08B878E8(game, object, 0x08CA754Cu, 0x089DE5C0u, 0x089DE5C0u);
    func_08B878E8(game, object, 0x08CA7558u, 0x089DD580u, 0x089DD580u);
    copy(0x48u, 0x08C8D3E4u);
    copy(0x4Cu, 0x08C8D3E8u);
    copy(0x40u, 0x08C8D3DCu);
    copy(0x44u, 0x08C8D3E0u);
    func_08C06D5C(game, object, 0x08CA74B4u, frame.at(0x48u), frame.at(0x40u));
    func_08B878E8(game, object, 0x08CA74BCu, 0x089DC2C0u, 0x089DC2C0u);
    func_08B878E8(game, object, 0x08CA7474u, 0x089DC564u, 0x089DC564u);
    copy(0x38u, 0x08C8D3D4u);
    copy(0x3Cu, 0x08C8D3D8u);
    copy(0x30u, 0x08C8D3CCu);
    copy(0x34u, 0x08C8D3D0u);
    func_08C06D5C(game, object, 0x08CA7490u, frame.at(0x38u), frame.at(0x30u));
    func_08B878E8(game, object, 0x08CA7480u, 0x089DC808u, 0x089DC808u);
    copy(0x28u, 0x08C8D3C4u);
    copy(0x2Cu, 0x08C8D3C8u);
    copy(0x20u, 0x08C8D3BCu);
    copy(0x24u, 0x08C8D3C0u);
    func_08C06BE0(game, object, 0x08CA749Cu, frame.at(0x28u), frame.at(0x20u));
    copy(0x14u, 0x08C8D3B0u);
    copy(0x18u, 0x08C8D3B4u);
    copy(0x1Cu, 0x08C8D3B8u);
    copy(0x10u, 0x08C8D3ACu);
    func_08C06BE0(game, object, 0x08CA74A8u, frame.at(0x18u), frame.at(0x10u));
    copy(0x8u, 0x08C8D3A4u);
    copy(0xCu, 0x08C8D3A8u);
    func_08C06A78(game, object, 0x08CA7560u, frame.at(0x8u));
    func_08B87108(game, object, 0x08CA7568u, 0x089DEFBCu);
    func_08B87108(game, object, 0x08CA7570u, 0x089DEF28u);
    func_08B87108(game, object, 0x08CA7578u, 0x089DD4ECu);
    return func_08B87108(game, object, 0x08CA7580u, 0x089DEE70u);
}

// Destructor: releases the strings and the two ranges of records, then the base and the memory.
GT_FUNCTION(0x089DBB68u, func_089DBB68, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    put(game, self, 0x08CBC738u);
    put(game, self + 0x38u, 0x08CBC970u);
    gt_core_holder_destroy(game, self + 0x13Cu);
    gt_core_holder_destroy(game, self + 0x138u);
    const u32 data = word(game, self + 0x134u);
    if (data - 0xCu != 0x08D74FD0u) {
        if (s32(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, data - 0xCu);
    }
    const u32 first = self + 0x11Cu;
    if (first != 0u) {
        u32 record = self + 0x134u;
        if (first != record) {
            do {
                record -= 0xCu;
                func_08C06684(game, word(game, record), word(game, record + 4u));
                const u32 buffer = word(game, record);
                if (buffer != 0u) gt_libc_free(game, buffer);
            } while (first != record);
        }
    }
    const u32 second = self + 0x104u;
    if (second != 0u && second != first) {
        u32 record = first;
        do {
            record -= 0xCu;
            func_08BF0BF0(game, word(game, record), word(game, record + 4u));
            const u32 buffer = word(game, record);
            if (buffer != 0u) gt_libc_free(game, buffer);
        } while (second != record);
    }
    const u32 third = self + 0xECu;
    if (third != 0u) {
        u32 record = second;
        while (record != third) {
            record -= 0xCu;
            func_08BF0BF0(game, word(game, record), word(game, record + 4u));
            const u32 buffer = word(game, record);
            if (buffer != 0u) gt_libc_free(game, buffer);
        }
    }
    func_0896BC0C(game, self);
    func_08A5BC54(game, self);
}

} // namespace gt::game
