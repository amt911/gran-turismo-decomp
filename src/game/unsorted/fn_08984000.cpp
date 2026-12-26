// Functions from 08984000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// Stores f12 at index a1 of the float vector when it is inside.
GT_FUNCTION(0x08984178u, func_08984178, Void, (Game &game, u32 self, u32 index, float f0)) {
    const u32 begin = word(game, self + 0xCCu);
    const u32 end = word(game, self + 0xD0u);
    const bool inside = index < static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (inside) put_float(game, begin + (index << 2), f0);
}

// func_08984178 with other constants:
GT_FUNCTION(0x089841A4u, func_089841A4, Void, (Game &game, u32 self, u32 index, float f0)) {
    const u32 begin = word(game, self + 0xE4u);
    const u32 end = word(game, self + 0xE8u);
    const bool inside = index < static_cast<u32>(static_cast<s32>(end - begin) >> 2);
    if (inside) put_float(game, begin + (index << 2), f0);
}

GT_FUNCTION(0x089841D0u, func_089841D0, Void, (Game &game, u32 self, u32 source)) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    constexpr u32 kEndOfInput = 0xFFFFFFFFu;
    constexpr u32 kCloseBrace = 0x7Du;
    Frame frame(game, 0x30u);
    const u32 text = frame.at(4u);
    put(game, text, kEmptyStringRep + 0xCu);
    func_08987A74(game, source, text);
    u32 token = func_08987A74(game, source, text);
    while (token != kEndOfInput && token != kCloseBrace) {
        const u32 handler = word(game, self + 0xCu);
        const u32 handled = call_pointer(game, word(game, word(game, handler) + 8u), {handler, source, text}).v0;
        if (handled == 0u) (void)func_0898682C(game, source, 0u);
        token = func_08987A74(game, source, text);
    }
    const u32 chars = word(game, text);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        const s32 before = static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu));
        if (before <= 0) (void)func_08B8542C(game, rep);
    }
}

GT_FUNCTION(0x089842C4u, func_089842C4, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76AECu + 0x8u);
    func_08BE9B60(game, 0x08D76AECu, argument_value);
}

GT_FUNCTION(0x08984314u, func_08984314, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BEF7E8(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x0898447Cu, func_0898447C, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BEF7E8(game);
    }
    func_08984358(game, object);
}

// func_0898449C(this, const style *source) -> this: style assignment — three blocks (+0x10, +0x50, +0x80;
// func_089641C4 and their +0x10), the name +0x30, colours, sizes and flags, the two lists +0xCC / +0xE4
// (func_08BEF574).
GT_FUNCTION(0x0898449Cu, func_0898449C, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x20u);
    const auto block = [&](u32 at) {
        if (self + at == source + at) return;
        (void)func_089641C4(game, self + at, source + at);
        put(game, self + at + 16u, word(game, source + at + 16u));
    };
    block(16u);
    (void)func_08B855E0(game, self + 48u, source + 48u);
    for (u32 at = 52u; at <= 57u; ++at) put8(game, self + at, u8_at(game, source + at));
    for (const u32 at : {60u, 188u, 192u, 64u, 68u, 72u}) put(game, self + at, word(game, source + at));
    block(80u);
    put(game, self + 112u, word(game, source + 112u));
    block(128u);
    put(game, self + 160u, word(game, source + 160u));
    put(game, self + 164u, word(game, source + 164u));
    put8(game, self + 168u, u8_at(game, source + 168u));
    put(game, self + 200u, word(game, source + 200u));
    if (self + 204u != source + 204u) (void)func_08BEF574(game, self + 204u, source + 204u);
    put(game, self + 224u, word(game, source + 224u));
    if (self + 228u != source + 228u) (void)func_08BEF574(game, self + 228u, source + 228u);
    put8(game, self + 169u, u8_at(game, source + 169u));
}

// 0x08984608 (a0 = object): the vtable, then the sub-objects at +0x10, +0x30, +0x50, +0x80 and the pointers at +0xCC / +0xE4.
// v0 on exit = the second allocation + 0x20 (stored at +0xE8 as well).
GT_FUNCTION(0x08984608u, func_08984608, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x80u);
    const u32 sp = frame.at(0u);
    put(game, self, 0x08CCE158u);
    func_08964224(game, sp + 0x30u, 0xFFD4D4D4u);
    func_0896418C(game, self + 0x10u, sp + 0x30u);
    put(game, self + 0x20u, 0xFFFFFFFFu);
    func_08B85EB8(game, self + 0x30u, 0x08CA38CCu, sp + 2u);
    put(game, self + 0x3Cu, 4u);
    put8(game, self + 0x34u, 1u);
    put8(game, self + 0x35u, 1u);
    put8(game, self + 0x38u, 1u);
    put_float(game, self + 0x40u, 1.0f);
    put_float(game, self + 0x44u, 1.0f);
    put8(game, self + 0x36u, 0u);
    put8(game, self + 0x37u, 0u);
    put8(game, self + 0x39u, 0u);
    put(game, self + 0x48u, 0u);
    func_08964224(game, sp + 0x20u, 0xFF000000u);
    func_0896418C(game, self + 0x50u, sp + 0x20u);
    put(game, self + 0x60u, 0xFFFFFFFFu);
    put(game, self + 0x70u, 0u);
    func_08964224(game, sp + 0x10u, 0xFF000000u);
    func_0896418C(game, self + 0x80u, sp + 0x10u);
    put(game, self + 0x90u, 0xFFFFFFFFu);
    put8(game, self + 0xA9u, 1u);
    put_float(game, self + 0xC0u, 1.0f);
    put8(game, self + 0xA8u, 1u);
    put_float(game, self + 0xBCu, 1.0f);
    put(game, self + 0xC8u, 0xFFFFFFFFu);
    put(game, self + 0xA0u, 0u);
    put(game, self + 0xA4u, 0u);
    put(game, self + 0xACu, 0u);
    put(game, self + 0xB0u, 0u);
    put(game, self + 0xB4u, 0u);
    put(game, self + 0xB8u, 0u);
    put8(game, self + 0xC4u, 0u);
    put(game, self + 0xCCu, 0u);
    put(game, self + 0xD0u, 0u);
    put(game, self + 0xD4u, 0u);
    put(game, sp + 8u, 0u);  // delay slot of the call below
    const u32 first = func_08A5BC20(game, 0x20u, 4u);
    put(game, self + 0xD4u, first + 0x20u);
    put(game, self + 0xCCu, first);
    put(game, self + 0xD0u, first);  // delay slot of the call below
    func_08BEF0EC(game, first, 8u, sp + 8u);
    put(game, self + 0xE4u, 0u);
    put(game, self + 0xD0u, word(game, self + 0xCCu) + 0x20u);
    put(game, self + 0xDCu, 0u);
    put(game, self + 0xE0u, 0xFFFFFFFFu);
    put(game, self + 0xD8u, 0u);
    put(game, self + 0xE8u, 0u);
    put(game, self + 0xECu, 0u);
    put(game, sp + 4u, 0u);  // delay slot of the call below
    const u32 second = func_08A5BC20(game, 0x20u, 4u);
    put(game, self + 0xE4u, second);
    put(game, self + 0xE8u, second);
    put(game, self + 0xECu, second + 0x20u);  // delay slot of the call below
    func_08BEF0EC(game, second, 8u, sp + 4u);
    const u32 result = word(game, self + 0xE4u) + 0x20u;
    put(game, self + 0xE8u, result);
    return result;
}

// func_08984824(this): a constructor. this[0] = D_08CCE158; three color sub-objects at this + 0x10, 0x50 and 0x80 are built from temporaries (func_08964224(t, color) then func_0896418C(sub, t) with the colors 0xFFD4D4D4, 0xFF000000 and 0xFF000000; sub[0x10] = -1 after each copy); func_08B85EB8(this + 0x30, D_08CA38CC, sp + 2) makes a string; the fields this[0x34..0x39],
// this[0x3C], this[0x40], this[0x44], this[0x48], this[0x70], this[0xA0..0xC8] and this[0xCC..0xE0] take the constants the code stores (1.0f at 0x40, 0x44, 0xBC and 0xC0, 4 at 0x3C, -1 at 0xC8 and 0xE0); two blocks of 0x20 bytes (func_08A5BC20(0x20, 4)) are filled with func_08BEF0EC(block, 8, &0, sp + 1 / sp) and become {block, block + 0x20, block + 0x20} at this + 0xCC / 0xE4.
// $f20 is restored. v0 = this[0xE4] + 0x20.
GT_FUNCTION(0x08984824u, func_08984824, Void, (Game &game, u32 self)) {
    u32 answer = 0u;
    Frame frame(game, 0x80u);
    const float one = std::bit_cast<float>(0x3F800000u);
    const u32 first_sub = self + 0x10u, second_sub = self + 0x50u, third_sub = self + 0x80u, left = self + 0xCCu, right = self + 0xE4u;
    put(game, self, 0x08CCE158u);
    func_08964224(game, frame.at(0x30u), 0xFFD4D4D4u);
    func_0896418C(game, first_sub, frame.at(0x30u));
    put(game, first_sub + 0x10u, 0xFFFFFFFFu);
    func_08B85EB8(game, self + 0x30u, 0x08CA38CCu, frame.at(2u));
    put(game, self + 0x3Cu, 4u);
    put8(game, self + 0x34u, 1u);
    put8(game, self + 0x35u, 1u);
    put8(game, self + 0x38u, 1u);
    put_float(game, self + 0x40u, one);
    put_float(game, self + 0x44u, one);
    put8(game, self + 0x36u, 0u);
    put8(game, self + 0x37u, 0u);
    put8(game, self + 0x39u, 0u);
    put(game, self + 0x48u, 0u);  // the delay slot of the jal
    func_08964224(game, frame.at(0x20u), 0xFF000000u);
    func_0896418C(game, second_sub, frame.at(0x20u));
    put(game, second_sub + 0x10u, 0xFFFFFFFFu);
    put(game, self + 0x70u, 0u);  // the delay slot of the jal
    func_08964224(game, frame.at(0x10u), 0xFF000000u);
    func_0896418C(game, third_sub, frame.at(0x10u));
    put(game, third_sub + 0x10u, 0xFFFFFFFFu);
    put8(game, self + 0xA9u, 1u);
    put_float(game, self + 0xC0u, one);
    put8(game, self + 0xA8u, 1u);
    put_float(game, self + 0xBCu, one);
    put(game, self + 0xC8u, 0xFFFFFFFFu);
    for (const u32 offset : {0xA0u, 0xA4u, 0xACu, 0xB0u, 0xB4u, 0xB8u}) put(game, self + offset, 0u);
    put8(game, self + 0xC4u, 0u);
    put(game, left, 0u);
    put(game, left + 4u, 0u);
    put(game, left + 8u, 0u);
    put(game, frame.at(8u), 0u);  // the delay slot of the jal
    const u32 block = func_08A5BC20(game, 0x20u, 4u);
    put(game, left + 8u, block + 0x20u);
    put(game, left, block);
    put(game, left + 4u, block);  // the delay slot of the next jal
    func_08BEF0EC(game, block, 8u, frame.at(8u));
    put(game, right, 0u);
    put(game, left + 4u, word(game, left) + 0x20u);
    put(game, self + 0xDCu, 0u);
    put(game, self + 0xE0u, 0xFFFFFFFFu);
    put(game, self + 0xD8u, 0u);
    put(game, right + 4u, 0u);
    put(game, right + 8u, 0u);
    put(game, frame.at(4u), 0u);  // the delay slot of the jal
    const u32 second = func_08A5BC20(game, 0x20u, 4u);
    put(game, right, second);
    put(game, right + 4u, second);
    put(game, right + 8u, second + 0x20u);  // the delay slot of the next jal
    func_08BEF0EC(game, second, 8u, frame.at(4u));
    answer = word(game, right) + 0x20u;
    put(game, right + 4u, answer);
}

GT_FUNCTION(0x08985D14u, func_08985D14, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B7DF7C(game, a0, 0u, 0xAu);
    return static_cast<u32>(static_cast<s32>(static_cast<s8>(raw)));
}

GT_FUNCTION(0x08985D38u, func_08985D38, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B7E4CC(game, a0, 0u, 0xAu);
    return raw & 0xFFu;
}

GT_FUNCTION(0x08985D5Cu, func_08985D5C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B7DF7C(game, a0, 0u, 0xAu);
    return static_cast<u32>(static_cast<s32>(static_cast<s16>(raw)));
}

GT_FUNCTION(0x08985D80u, func_08985D80, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 raw = func_08B7E4CC(game, a0, 0u, 0xAu);
    return raw & 0xFFFFu;
}

GT_FUNCTION(0x08985DA4u, func_08985DA4, Word, (Game &game, u32 a0)) {
    return func_08B7DF7C(game, a0, 0u, 0xAu);
}

GT_FUNCTION(0x08985DB0u, func_08985DB0, Word, (Game &game, u32 a0)) {
    return func_08B7E4CC(game, a0, 0u, 0xAu);
}

GT_FUNCTION(0x08985DBCu, func_08985DBC, DoubleWord, (Game &game, u32 a0)) {
    return func_08B7DFC8(game, a0, 0u, 0xAu);
}

GT_FUNCTION(0x08985DC8u, func_08985DC8, DoubleWord, (Game &game, u32 a0)) {
    return func_08B7E518(game, a0, 0u, 0xAu);
}

// Formats the object's 64-bit value.
GT_FUNCTION(0x08985DE4u, func_08985DE4, Word, (Game &game, u32 object, float f0)) {
    u64 both = 0u;
    u32 low = 0u;
    u32 high = 0u;
    {
        const Frame frame(game, 0x10u);
        low = static_cast<u32>(both = func_08B70F28(game, f0));
        high = static_cast<u32>(both >> 32);
    }
    return func_089EC820(game, object, 0x08CA38E4u, low, high);
}

// func_08985E1C (204 bytes): quoted-string writer. Emits '"', then each byte of the string object
// at *a1 (length at -0xC) with '"' and '\' escaped, then '"'. Tail-calls the last emit.
GT_FUNCTION(0x08985E1Cu, func_08985E1C, Word, (Game &game, u32 sink, u32 a1)) {
    {
        Frame frame(game, 0x20u);
        const u32 holder = a1;
        func_089EC7BC(game, sink, 0x22u);
        u32 data = word(game, holder);
        const s32 count = static_cast<s32>(word(game, data - 0xCu));
        if (count > 0) {
            s32 i = 0;
            for (;;) {
                if (s8_at(game, data + static_cast<u32>(i)) == 0x22) {
                    func_089EC7BC(game, sink, 0x5Cu);
                    data = word(game, holder);
                }
                if (s8_at(game, data + static_cast<u32>(i)) == 0x5C) {
                    func_089EC7BC(game, sink, 0x5Cu);
                    data = word(game, holder);
                }
                const u32 out = static_cast<u32>(s8_at(game, data + static_cast<u32>(i)));
                ++i;
                func_089EC7BC(game, sink, out);
                if (count == i) break;
                data = word(game, holder);
            }
        }
    }
    // The epilogue pops the frame, then the closing quote is a tail call (`j`, with the sp restore in its delay slot).
    return func_089EC7BC(game, sink, 0x22u);
}

// func_08985F2C(this, holder): constructor — base func_089ECAE0, vtable 0x08CCE1A8, an empty string +0x30,
// +0x34 cleared.
GT_FUNCTION(0x08985F2Cu, func_08985F2C, Void, (Game &game, u32 self, u32 a1)) {
    constexpr u32 kEmptyString = 0x08D74FDCu;
    {
        Frame frame(game, 0x10u);
        (void)func_089ECAE0(game, self, a1);
    }
    put(game, self, 0x08CCE1A8u);
    put(game, self + 48u, kEmptyString);
    put(game, self + 52u, 0u);
}

// 0x08985F70: the release_inner_block shape with link 0x30, vtable 0x08CCE1A8, finish 0x089ECC78.
GT_FUNCTION(0x08985F70u, func_08985F70, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 inner = word(game, self + 0x30u);
    const u32 block = inner - 0xCu;
    put(game, self, 0x08CCE1A8u);
    if (block != 0x08D74FD0u) {
        const s32 status = static_cast<s32>(func_08B60804(game, inner - 4u, 0xFFFFFFFFu));
        if (status <= 0) func_08B8542C(game, block);
    }
    func_089ECC78(game, self);
}

// func_0898682C(this, n): a token counter over func_089865DC(this): for n == 0 it first reads up to the token 123, then (n = 1) both paths count
// 123 up and 125 down until the counter is no longer positive.
GT_FUNCTION(0x0898682Cu, func_0898682C, Void, (Game &game, u32 self, s32 depth)) {
    Frame frame(game, 0x10u);
    if (depth == 0) {
        while (func_089865DC(game, self) != 123u) {
        }
        depth = 1;
    } else if (depth <= 0) {
        return;
    }
    do {
        const u32 token = func_089865DC(game, self);
        if (token == 123u)
            ++depth;
        else
            depth -= token == 125u ? 1 : 0;
    } while (depth > 0);
}

// func_08987A74(this) -> this->+0x34 = func_089868A8(this), returned too: v0 is left holding it, and
// func_08987A9C reads it as the token (registered Void before; nested verification caught the lost v0).
GT_FUNCTION(0x08987A74u, func_08987A74, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 state = func_089868A8(game, self, a1);
    put(game, self + 0x34u, state);
    return state;
}

// The two list walkers: a node-removal loop over the sentinel at 0x08D74FD0.
GT_FUNCTION(0x08987BE0u, func_08987BE0, Word, (Game &game, u32 self, u32 out)) {
    const u32 head = 0x08D74FD0u;
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    u32 result = 0u;
    put(game, sp + 4u, head + 0xCu);
    const u32 code = func_08987A74(game, self, sp + 4u);
    if (code == 0x101u) {
        result = 1u;
        const u32 made = func_08B77BFC(game, word(game, sp + 4u));
        put(game, out, made);
    }
    const u32 cur = word(game, sp + 4u);
    const u32 node = cur - 0xCu;
    if (node != head) {
        const s32 left = static_cast<s32>(func_08B60804(game, cur - 4u, 0xFFFFFFFFu));
        if (left <= 0) {
            func_08B8542C(game, node);
        }
    }
    return result;
}

GT_FUNCTION(0x08987C7Cu, func_08987C7C, Word, (Game &game, u32 stream, u32 out)) {
    constexpr u32 kEmptyStringRep = 0x08D74FD0u;
    constexpr u32 kNumberToken = 0x101u;
    Frame frame(game, 0x20u);
    const u32 text = frame.at(4u);
    put(game, text, kEmptyStringRep + 0xCu);
    const u32 token = func_08987A74(game, stream, text);
    u32 is_number = 0u;
    if (token == kNumberToken) {
        is_number = 1u;
        const u64 number = func_08B77BF4(game, word(game, text));
        const float narrowed = func_08B71EC8(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
        put(game, out, std::bit_cast<u32>(narrowed));
    }
    const u32 chars = word(game, text);
    const u32 rep = chars - 0xCu;
    if (rep != kEmptyStringRep) {
        const s32 old = static_cast<s32>(func_08B60804(game, chars - 4u, 0xFFFFFFFFu));
        if (old <= 0) func_08B8542C(game, rep);
    }
    return is_number;
}

GT_FUNCTION(0x08987D24u, func_08987D24, Word, (Game &game, u32 self, u32 arg)) {
    const u32 head = 0x08D74FD0u;
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    put(game, sp + 4u, head + 0xCu);
    const u32 code = func_08987A74(game, self, sp + 4u);
    u32 result = 0u;
    if (code == 0x102u) {
        result = 1u;
        func_08B855E0(game, arg, sp + 4u);
    }
    const u32 cur = word(game, sp + 4u);
    const u32 node = cur - 0xCu;
    if (node != head) {
        const s32 left = static_cast<s32>(func_08B60804(game, cur - 4u, 0xFFFFFFFFu));
        if (left <= 0) {
            func_08B8542C(game, node);
        }
    }
    return result;
}

} // namespace gt::game
