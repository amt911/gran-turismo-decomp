// Functions from 0889C000 on, in address order.
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

// True when flag bit 0 is set, or the two points at +0x60 and +0x6C are equal.
GT_FUNCTION(0x0889D240u, func_0889D240, Word, (Game &game, u32 self)) {
    u32 result = 1u;
    if ((word(game, self) & 1u) == 0u) {
        if (!(float_at(game, self + 0x60u) == float_at(game, self + 0x6Cu)) ||
            !(float_at(game, self + 0x64u) == float_at(game, self + 0x70u)) ||
            !(float_at(game, self + 0x68u) == float_at(game, self + 0x74u)))
            result = 0u;
    }
    return result;
}

GT_FUNCTION(0x0889D2A0u, func_0889D2A0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 2u);
}

// 0x0889D2A8: kind = 0x0889D2A0(a0); the jump table at 0x08C89C28 maps 0 -> 0, 16 and 17 -> 2, 32 and 33 -> 1, every other
// index below 0x22 -> 3 (and so does an index above); v0 = that.
GT_FUNCTION(0x0889D2A8u, func_0889D2A8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    const u32 kind = func_0889D2A0(game, a0);
    u32 result = 3u;
    if (kind < 0x22u) {
        if (kind == 0u) result = 0u;
        else if (kind == 16u || kind == 17u) result = 2u;
        else if (kind == 32u || kind == 33u) result = 1u;
    }
    return result;
}

// Copies an RGB triple from a0+0x64 into a1 with alpha 0.
GT_FUNCTION(0x0889D30Cu, func_0889D30C, Word, (Game &game, u32 self, u32 out)) {
    const u8 red = u8_at(game, self + 0x64u);
    put8(game, out, red);
    const u8 green = u8_at(game, self + 0x65u);
    put8(game, out + 1u, green);
    const u8 blue = u8_at(game, self + 0x66u);
    put8(game, out + 3u, 0u);
    put8(game, out + 2u, blue);
    return out;
}

GT_FUNCTION(0x0889D330u, func_0889D330, Void, (Game &)) {
}

// 0x0889D338 (a0 = object, a1 = delta, a2 = threshold): relocates the object's pointer fields — a non-zero field below the
// threshold is left alone, any other gets the delta added. +0x50 leads to a chain (its +0xEC, then that node's +8, +0x10,
// +0x18, +0x20), +0x9C and +0xA0 to counted arrays whose entries (and each entry's +4) are relocated the same way.
GT_FUNCTION(0x0889D338u, func_0889D338, Void, (Game &game, u32 object, u32 delta, u32 threshold)) {
    const auto relocate = [&](u32 base, u32 offset) {
        const u32 value = word(game, base + offset);
        if (value != 0u && !(value < threshold)) put(game, base + offset, delta + value);
    };
    for (const u32 offset : {0x1Cu, 0x24u, 0x2Cu, 0x34u, 0x3Cu, 0x44u, 0x4Cu}) relocate(object, offset);

    u32 node = word(game, object + 0x50u);
    if (node != 0u) {
        if (!(node < threshold)) {
            put(game, object + 0x50u, delta + node);
            node = delta + node;
        }
        u32 inner = word(game, node + 0xECu);
        if (inner != 0u) {
            if (!(inner < threshold)) {
                put(game, node + 0xECu, delta + inner);
                node = word(game, object + 0x50u);
            }
            u32 chain = word(game, node + 0xECu);
            for (const u32 offset : {0x08u, 0x10u, 0x18u}) {
                const u32 value = word(game, chain + offset);
                if (!(value < threshold)) {
                    put(game, chain + offset, delta + value);
                    node = word(game, object + 0x50u);
                    chain = word(game, node + 0xECu);
                }
            }
            const u32 last = word(game, chain + 0x20u);
            if (!(last < threshold)) put(game, chain + 0x20u, delta + last);
        }
    }

    relocate(object, 0x54u);
    relocate(object, 0x60u);

    const u32 table = word(game, object + 0x9Cu);
    if (table != 0u && !(table < threshold)) {
        put(game, object + 0x9Cu, delta + table);
        // The count is read again after every entry: a relocated word can be the count itself.
        bool more = signed_of(word(game, object + 0x98u)) > 0;
        for (u32 i = 0u; more; ++i) {
            const u32 slot = word(game, object + 0x9Cu) + i * 4u;
            const u32 value = word(game, slot);
            if (!(value < threshold)) put(game, slot, delta + value);
            const u32 entry = word(game, word(game, object + 0x9Cu) + i * 4u);
            const u32 field = word(game, entry + 4u);
            if (!(field < threshold)) put(game, entry + 4u, delta + field);
            more = static_cast<s32>(i + 1u) < signed_of(word(game, object + 0x98u));
        }
    }

    const u32 list = word(game, object + 0xA0u);
    if (list != 0u) {
        // Unlike +0x9C, a list below the threshold is not moved but is still walked.
        if (!(list < threshold)) put(game, object + 0xA0u, delta + list);
        u32 cursor = word(game, object + 0xA0u);
        const u32 head = word(game, cursor + 4u);
        if (!(head < threshold)) {
            put(game, cursor + 4u, delta + head);
            cursor = word(game, object + 0xA0u);
            bool more = signed_of(word(game, cursor)) > 0;
            for (u32 i = 0u; more; ++i) {
                const u32 slot = word(game, cursor + 4u) + i * 4u;
                const u32 value = word(game, slot);
                if (!(value < threshold)) {
                    put(game, slot, delta + value);
                    cursor = word(game, object + 0xA0u);
                }
                const u32 entry = word(game, word(game, cursor + 4u) + i * 4u);
                const u32 field = word(game, entry + 4u);
                if (!(field < threshold)) {
                    put(game, entry + 4u, delta + field);
                    cursor = word(game, object + 0xA0u);
                }
                more = static_cast<s32>(i + 1u) < signed_of(word(game, cursor));
            }
        }
    }
}

// 0x0889D6B8 (a0 = object, a1 = argument): calls every (function, argument) pair of the 8-byte entries of the array at
// +0x28 of the object a0 points at — the count at +0x30 is re-read after each call and the array base too — then
// 0x08B3457C on it (a tail call).
GT_FUNCTION(0x0889D6B8u, func_0889D6B8, Word, (Game &game, u32 a0, u32 argument_value)) {
    const u32 self = word(game, a0);
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, self);
    for (u32 index = 0u; index < word(game, self + 0x30u); ++index) {
        const u32 slot = word(game, self + 0x28u) + (index << 3u);
        const u32 handler_argument = word(game, slot);
        const u32 handler = word(game, slot + 4u);
        low_word_before(game, slot); call_address(game, handler, {handler_argument, argument_value});
    }
    frame.close();
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self));
}

// func_0889D8A0(this, a, b): under the lock of the object +0x0: appends the pair (a, b) to its array (+0x28, count +0x30, capacity
// +0x2C) when there is room; the lock released (tail call).
GT_FUNCTION(0x0889D8A0u, func_0889D8A0, Void, (Game &game, u32 a0, u32 a, u32 b)) {
    const u32 object = word(game, a0);
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, object);
    }
    const u32 count = word(game, object + 48u), capacity = word(game, object + 44u);
    if (count < capacity) {
        put(game, object + 48u, count + 1u);
        const u32 slot = word(game, object + 40u) + (count << 3);
        put(game, slot + 4u, b);
        put(game, slot, a);
    }
    gt_libc_page_heap_heap_unlock(game, object);
}

GT_FUNCTION(0x0889DB2Cu, func_0889DB2C, Void, (Game &)) {
}

GT_FUNCTION(0x0889DB34u, func_0889DB34, Void, (Game &)) {
}

// func_0889DBAC(this, _, x): when the virtual +0x20 holds and x's virtual +0x30 doesn't, x's virtual +0x10
// fills +0x38 and +0x44 = func_08911290(this + 0x30); otherwise +0x38..+0x44 are cleared.
GT_FUNCTION(0x0889DBACu, func_0889DBAC, Void, (Game &game, u32 self, u32 a1, u32 x)) {
    Frame frame(game, 0x10u);
    bool fill = call_pointer(game, word(game, word(game, self) + 0x20u), {self, a1}).v0 != 0u;
    if (fill) fill = call_pointer(game, word(game, word(game, x) + 0x30u), {x}).v0 == 0u;
    if (fill) {
        (void)call_slot(game, x, 0x10u, {x, self + 0x38u});
        const float value = func_08911290(game, self + 0x30u);
        put(game, self + 0x44u, std::bit_cast<u32>(value));
    } else {
        for (const u32 offset : {0x38u, 0x40u, 0x3Cu, 0x44u}) put(game, self + offset, 0u);
    }
}

GT_FUNCTION(0x0889DD0Cu, func_0889DD0C, Word, (Game &, u32 self)) {
    return self + 4u;
}

// func_0889DD14(this) -> 1 when this->ptr24's word at +0x2C is 0 and the byte at +0x70 of the object
// held at +0x28 is set.
GT_FUNCTION(0x0889DD14u, func_0889DD14, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    if (word(game, word(game, self + 0x24u) + 0x2Cu) == 0u) {
        Frame frame(game, 0x10u);
        result = func_08899E34(game, self + 0x28u) != 0u ? 1u : 0u;
    }
    return result;
}

// func_088A3710 with other constants:
GT_FUNCTION(0x0889DD54u, func_0889DD54, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08899E44(game, a0 + 0x28u, a1);
}

GT_FUNCTION(0x0889DD5Cu, func_0889DD5C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0889DD64u, func_0889DD64, Word, (Game &game, u32 a0)) {
    return func_08899D60(game, a0 + 40u);
}

GT_FUNCTION(0x0889DD6Cu, func_0889DD6C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x0889DD74u, func_0889DD74, Word, (Game &game, u32 a0)) {
    return func_08913524(game, a0 + 0x30u);
}

// The member at a0+0x3698, or null when its word at +8 is zero.
GT_FUNCTION(0x0889DD7Cu, func_0889DD7C, Word, (Game &game, u32 a0)) {
    const u32 member = a0 + 0x3698u;
    const u32 content = word(game, member + 0x8u);
    return content != 0u ? member : 0u;
}

GT_FUNCTION(0x0889DD8Cu, func_0889DD8C, Void, (Game &)) {
}

GT_FUNCTION(0x0889DD94u, func_0889DD94, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_0889DB3C(game, a0 + 0x4u, a1, a2);
}

GT_FUNCTION(0x0889DD9Cu, func_0889DD9C, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    func_0889DBAC(game, a0 + 0x4u, a1, a2);
}

// func_08BAE05C with other constants:
GT_FUNCTION(0x0889DDB4u, func_0889DDB4, Word, (Game &game, u32 a0)) {
    const u32 next_a0 = a0 + (4u);
    {
                  Frame frame(game, 0x10u);
                  {
                      const u32 result = func_0889DD14(game, next_a0);
                      return result;
                  }
              }
}

GT_FUNCTION(0x0889DDD0u, func_0889DDD0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_0889DD54(game, a0 + 0x4u, a1);
}

GT_FUNCTION(0x0889DDD8u, func_0889DDD8, Word, (Game &game, u32)) {
    return func_0889DD5C(game);
}

// func_0888EB6C with other constants:
GT_FUNCTION(0x0889DDE0u, func_0889DDE0, Word, (Game &game, u32 a0)) {
    return func_0889DD74(game, a0 + 0x4u);
}

// func_08926AB8 with other constants:
GT_FUNCTION(0x0889DDE8u, func_0889DDE8, Void, (Game &game, u32 a0, u32 dest)) {
    const u32 source = a0 + 0x38u;
    const float x = float_at(game, source);
    const float y = float_at(game, source + 4u);
    const float z = float_at(game, source + 8u);
    const float w = float_at(game, source + 0xCu);
    put(game, dest, bits_of(x));
    put(game, dest + 4u, bits_of(y));
    put(game, dest + 8u, bits_of(z));
    put(game, dest + 0xCu, bits_of(w));
}

GT_FUNCTION(0x0889DE10u, func_0889DE10, Void, (Game &game, u32 a0, u32 a1)) {
    func_0889DDE8(game, a0 + 0x4u, a1);
}

// func_0889DE18(this): func_0889B5E8(+0x28), then func_08911780(+0x30).
GT_FUNCTION(0x0889DE18u, func_0889DE18, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_0889B5E8(game, self + 40u);
    }
    return func_08911780(game, self + 48u);
}

// self, second, b, c, flag: checks the virtual +0x20 on self, +0x60/+0x5C on c and +0x30 on b;
// unless the direct path is taken, builds an identity transform and calls 0x0889DEE4(b, ...); ends with 0x0889A968.
GT_FUNCTION(0x0889E01Cu, func_0889E01C, Void, (Game &game, u32 self, u32 second, u32 b, u32 c, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    Frame frame(game, 0x60u);
    if (call_virtual(game, self, 0x20u, {self}).v0 == 0u) return;
    const u32 kind_code = call_virtual(game, c, 0x60u, {c}).v0;
    const u32 flags = call_virtual(game, c, 0x5Cu, {c}).v0;
    const u32 mode_word = call_virtual(game, b, 0x30u, {b}).v0;
    if (mode_word != 0u && (flags & 0x800u) == 0u) return;
    u32 pass_flag = 1u;
    if (flag != 0u) pass_flag = flags & 1u;
    u32 flag_out = 0u;
    if ((flags & 0x400u) != 0u && flag != 0u) {
        if (kind_code == 1u && call_virtual(game, b, 0xFCu, {b}).v0 != 0u) flag_out = 1u;
    } else {
        call_virtual(game, c, 0x10u, {c, frame.at(0x18u)});
        bool bright = false;
        if (kind_code == 1u) bright = mode_word != 0u || call_virtual(game, b, 0x34u, {b}).v0 == 0u;
        float near_value, mid_value, low_value;
        if (bright) {
            near_value = float_of(0x40200000u);
            mid_value = float_of(0x3D4CCCCDu);
            low_value = 1.0f;
        } else {
            near_value = mid_value = low_value = float_of(0x3E4CCCCDu);
        }
        float floor_value = 0.0f;
        if (flag == 0u) floor_value = float_of(0x3DCCCCCDu);
        put(game, frame.at(0xCu), word(game, frame.at(0x18u)));
        put(game, frame.at(0x14u), word(game, frame.at(0x20u)));
        put(game, frame.at(0x10u), word(game, frame.at(0x1Cu)));
        const float x = low_value < floor_value ? floor_value : low_value;
        const float y = mid_value < floor_value ? floor_value : mid_value;
        if (!(near_value < floor_value)) floor_value = near_value;
        put_float(game, frame.at(0u), x);
        put_float(game, frame.at(4u), y);
        put_float(game, frame.at(8u), floor_value);
        const u32 result = func_0889DEE4(game, b, frame.at(0xCu), frame.at(0u));
        pass_flag = (result ^ 1u) & pass_flag;
        if (flag != 0u && kind_code == 1u && call_virtual(game, b, 0xFCu, {b}).v0 != 0u) flag_out = 1u;
    }
    func_0889A968(game, self + 0x28u, second, b, flag_out, flag, (flags >> 4u) & 1u, pass_flag);
}

// Fills self from the getters of source (virtual slots) after func_088CDC48: id pair, floats, halves, packed flags,
// vector pair, counted arrays, sub-object blocks, and with extended the 24-bit field, byte and name (func_08B7C830).
GT_FUNCTION(0x0889F3A8u, func_0889F3A8, Void, (Game &game, u32 self, u32 source, u32 extended)) {
    extended &= 0xFFu;
    Frame frame(game, 0x70u);
    func_088CDC48(game, self, source);
    const auto get = [&](u32 slot) { return call_virtual(game, source, slot, {source}); };
    const auto get_table = [&](u32 slot) { return call_virtual(game, source, slot, {source, word(game, source)}); };
    const auto method = [&](u32 object, u32 slot, std::initializer_list<u32> arguments) {
        return call_virtual(game, object, slot, arguments);
    };
    const auto insert = [&](u32 address, u32 value, unsigned position, unsigned size) {
        const u32 mask = (size == 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << position;
        put(game, address, (word(game, address) & ~mask) | ((value << position) & mask));
    };
    const auto field = [&](u32 address, unsigned position, unsigned size) {
        return (word(game, address) >> position) & ((1u << size) - 1u);
    };
    const GuestResult id = get(0x54u);
    put(game, self + 0x50u, id.v0);
    put(game, self + 0x54u, id.v1);
    constexpr u32 kFloats[][2] = {{0x58u, 0x58u}, {0x5Cu, 0x5Cu}, {0x60u, 0x60u}, {0x64u, 0x64u}, {0x68u, 0x68u},
                                  {0x6Cu, 0x6Cu}, {0x70u, 0x70u}, {0x7Cu, 0x74u}, {0x90u, 0x78u}, {0xE0u, 0x7Cu},
                                  {0xE4u, 0x80u}, {0xE8u, 0x84u}, {0xECu, 0x88u}};
    for (const auto &entry : kFloats) put_float(game, self + entry[1], get(entry[0]).f0);
    put16(game, self + 0xAB4u, get(0x80u).v0);
    put16(game, self + 0xAB6u, get(0x84u).v0);
    const u32 flags = self + 0xAB8u;
    const u32 counts = self + 0xABCu;
    insert(flags, get(0x98u).v0, 0u, 10u);
    insert(flags, get_table(0x94u).v0, 25u, 1u);
    insert(flags, get_table(0xB4u).v0, 10u, 4u);
    insert(flags, get_table(0xB8u).v0, 14u, 7u);
    insert(flags, get_table(0xBCu).v0, 21u, 4u);
    for (unsigned bit = 26u; bit < 32u; ++bit) insert(flags, get_table(0xC0u + (bit - 26u) * 4u).v0, bit, 1u);
    insert(counts, get_table(0xD8u).v0, 0u, 1u);
    insert(counts, get_table(0xDCu).v0, 1u, 1u);
    insert(counts, get_table(0xFCu).v0, 2u, 1u);
    put_float(game, self + 0x8Cu, get(0xF0u).f0);
    method(source, 0x2Cu, {source, frame.at(0x30u), frame.at(0x3Cu)});
    put_float(game, self + 0x98u, float_at(game, frame.at(0x3Cu)));
    put_float(game, self + 0x94u, float_at(game, frame.at(0x44u)));
    put_float(game, self + 0x90u, -float_at(game, frame.at(0x38u)));
    put_float(game, self + 0x9Cu, float_at(game, frame.at(0x40u)));
    put(game, frame.at(0x2Cu), 4u);
    const u32 count78 = get(0x78u).v0;
    const u32 limit78 = word(game, frame.at(0x2Cu));
    put(game, frame.at(0x28u), count78);
    const bool less78 = signed_of(count78) < signed_of(limit78);
    const u32 ptr78 = frame.at(less78 ? 0x28u : 0x2Cu);
    insert(counts, less78 ? count78 : limit78, 3u, 3u);
    for (u32 index = 0u; index < field(counts, 3u, 3u); ++index) {
        put_float(game, self + 0xB8u + index * 4u, method(source, 0x74u, {source, index}).f0);
    }
    put(game, frame.at(0x24u), 4u);
    const u32 countA0 = call_virtual(game, source, 0xA0u, {source, ptr78}).v0;
    const u32 limitA0 = word(game, frame.at(0x24u));
    put(game, frame.at(0x20u), countA0);
    const bool lessA0 = signed_of(countA0) < signed_of(limitA0);
    const u32 ptrA0 = frame.at(lessA0 ? 0x20u : 0x24u);
    insert(counts, lessA0 ? countA0 : limitA0, 6u, 3u);
    for (u32 index = 0u; index < field(counts, 6u, 3u); ++index) {
        put_float(game, self + 0xC8u + index * 4u, method(source, 0x9Cu, {source, index}).f0);
    }
    put(game, frame.at(0x1Cu), 4u);
    const u32 countAC = call_virtual(game, source, 0xACu, {source, ptrA0}).v0;
    const u32 limitAC = word(game, frame.at(0x1Cu));
    put(game, frame.at(0x18u), countAC);
    const bool lessAC = signed_of(countAC) < signed_of(limitAC);
    const u32 ptrAC = frame.at(lessAC ? 0x18u : 0x1Cu);
    insert(counts, lessAC ? countAC : limitAC, 9u, 4u);
    for (u32 index = 0u; index < field(counts, 9u, 4u); ++index) {
        method(source, 0xA8u, {source, self + 0x138u + index * 0x10u, index});
    }
    put(game, frame.at(0x14u), 4u);
    const u32 count3C = call_virtual(game, source, 0x3Cu, {source, ptrAC}).v0;
    const u32 limit3C = word(game, frame.at(0x14u));
    put(game, frame.at(0x10u), count3C);
    const bool less3C = signed_of(count3C) < signed_of(limit3C);
    const u32 ptr3C = frame.at(less3C ? 0x10u : 0x14u);
    insert(counts, less3C ? count3C : limit3C, 13u, 3u);
    for (u32 index = 0u; index < field(counts, 13u, 3u); ++index) {
        const u32 part = method(source, 0x40u, {source, index}).v0;
        if (part != 0u) func_088A84B0(game, self + 0x178u + index * 0xB8u, part);
        const u32 shape = method(source, 0x44u, {source, index}).v0;
        if (shape != 0u) func_088CDD7C(game, self + 0x458u + index * 0x24u, shape);
        put_float(game, self + 0x4E8u + index * 4u, method(source, 0xA4u, {source, index}).f0);
    }
    put(game, frame.at(0xCu), 0x20u);
    const u32 countF4 = call_virtual(game, source, 0xF4u, {source, ptr3C}).v0;
    const u32 limitF4 = word(game, frame.at(0xCu));
    put(game, frame.at(0x8u), countF4);
    const bool lessF4 = signed_of(countF4) < signed_of(limitF4);
    const u32 ptrF4 = frame.at(lessF4 ? 0x8u : 0xCu);
    insert(counts, lessF4 ? countF4 : limitF4, 16u, 6u);
    for (u32 index = 0u; index < field(counts, 16u, 6u); ++index) {
        const u32 entry = self + 0x4F0u + index * 0x20u;
        put8(game, entry + 0x24u, method(source, 0xF8u, {source, index, entry + 8u, entry + 0x18u}).v0);
    }
    const u32 sub = source + 4u;
    put(game, frame.at(0x4u), 8u);
    const u32 countSub = method(sub, 8u, {sub, ptrF4}).v0;
    const u32 limitSub = word(game, frame.at(0x4u));
    put(game, frame.at(0x0u), countSub);
    const bool lessSub = signed_of(countSub) < signed_of(limitSub);
    insert(counts, lessSub ? countSub : limitSub, 22u, 4u);
    for (u32 index = 0u; index < field(counts, 22u, 4u); ++index) {
        const u32 block = method(sub, 0xCu, {sub, index}).v0;
        const u32 to = self + 0x8F8u + index * 0x30u;
        for (u32 offset = 0u; offset < 0x30u; ++offset) put8(game, to + offset, u8_at(game, block + offset));
    }
    put8(game, self + 0xAC0u, get(0x100u).v0);
    method(source, 0x8Cu, {source, self + 0xA0u});
    method(source, 0x110u, {source, self + 0xA78u, word(game, source)});
    if (extended == 0u) return;
    insert(self + 0xAC0u, get(0x108u).v0, 8u, 24u);
    put8(game, self + 0xAC4u, get_table(0x10Cu).v0);
    const u32 name = get(0x104u).v0;
    func_08B7C830(game, self + 0xAC5u, name, 0x10u);
}

// Whether either object (+8, +0xC) has bit 0 of its flags (+0x48).
GT_FUNCTION(0x0889FC80u, func_0889FC80, Word, (Game &game, u32 self)) {
    u32 object = word(game, self + 0x8u);
    u32 result = 0u;
    if ((word(game, object + 0x48u) & 1u) != 0u) {
        result = 1u;
    } else {
        object = word(game, self + 0xCu);
        if ((word(game, object + 0x48u) & 1u) != 0u) result = 1u;
    }
    return result;
}

// Whether either object (+8, +0xC) has bit 1 of its flags (+0x48).
GT_FUNCTION(0x0889FCB4u, func_0889FCB4, Word, (Game &game, u32 self)) {
    u32 object = word(game, self + 0x8u);
    u32 result = 0u;
    if (((word(game, object + 0x48u) >> 1) & 1u) != 0u) {
        result = 1u;
    } else {
        object = word(game, self + 0xCu);
        if (((word(game, object + 0x48u) >> 1) & 1u) != 0u) result = 1u;
    }
    return result;
}

// Gives the negated view axis in a1 and the position (with a zero middle) in a2.
GT_FUNCTION(0x0889FCE8u, func_0889FCE8, Void, (Game &game, u32 self, u32 axis, u32 position)) {
    put(game, axis + 0x0u, word(game, word(game, self + 0x8u) + 0x98u) ^ 0x80000000u);
    put(game, axis + 0x4u, word(game, word(game, self + 0x8u) + 0x9Cu) ^ 0x80000000u);
    put(game, axis + 0x8u, word(game, word(game, self + 0x8u) + 0x90u) ^ 0x80000000u);
    const u32 x = word(game, word(game, self + 0x8u) + 0x98u);
    put(game, position + 0x4u, 0u);
    put(game, position + 0x0u, x);
    const u32 object = word(game, self + 0x8u);
    const u32 z = word(game, object + 0x94u);
    put(game, position + 0x8u, z);
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x0889FD38u, func_0889FD38, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0x48u);
    return (flags >> 2u) & 0x1u;
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x0889FD48u, func_0889FD48, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0x48u);
    return (flags >> 3u) & 0x1u;
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x0889FD58u, func_0889FD58, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0x48u);
    return (flags >> 4u) & 0x1u;
}

// Weighted sum of one field of the two objects at +8 and +0xC.
GT_FUNCTION(0x0889FD68u, func_0889FD68, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x44u);
    const float rightValue = float_at(game, right + 0x44u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightValue, rightWeight);
    const float leftTerm = hot::psp_mul(leftValue, leftWeight);
    return leftTerm + rightTerm;
}

// func_0889FD90() -> the pair (1.0f, 1.0f) through the stack.
GT_FUNCTION(0x0889FD90u, func_0889FD90, DoubleWord, (Game &)) {
    return pair(std::bit_cast<u32>(1.0f), std::bit_cast<u32>(1.0f));
}

// Bit field of a word in the object at a0+0xC.
GT_FUNCTION(0x0889FDB4u, func_0889FDB4, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0xCu);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 22u) & 0xfu;
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x0889FDE0u, func_0889FDE0, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 13u) & 0x7u;
}

// Address of element a1 (28 bytes each) of the array at +0x18.
GT_FUNCTION(0x0889FDF0u, func_0889FDF0, Word, (Game &, u32 a0, u32 index)) {
    return (index << 5u) - (index << 2u) + a0 + 0x18u;
}

// Address of element a1 (20 bytes each) of the array at +0x88.
GT_FUNCTION(0x0889FE08u, func_0889FE08, Word, (Game &, u32 a0, u32 index)) {
    return (index << 2u) + (index << 4u) + a0 + 0x88u;
}

// Weighted sum of one field of the two objects at +8 and +0xC.
GT_FUNCTION(0x0889FE30u, func_0889FE30, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x58u);
    const float rightValue = float_at(game, right + 0x58u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// func_0889FE30 with other constants:
GT_FUNCTION(0x0889FE58u, func_0889FE58, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x5Cu);
    const float rightValue = float_at(game, right + 0x5Cu);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FE80u, func_0889FE80, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x60u);
    const float rightValue = float_at(game, right + 0x60u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FEA8u, func_0889FEA8, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x64u);
    const float rightValue = float_at(game, right + 0x64u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FED0u, func_0889FED0, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x68u);
    const float rightValue = float_at(game, right + 0x68u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FEF8u, func_0889FEF8, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x6Cu);
    const float rightValue = float_at(game, right + 0x6Cu);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = (std::isnan(rightWeight) ? std::bit_cast<float>(std::bit_cast<u32>(rightWeight) | 0x00400000u) : hot::psp_mul(rightWeight, rightValue));
    const float leftTerm = (std::isnan(leftWeight) ? std::bit_cast<float>(std::bit_cast<u32>(leftWeight) | 0x00400000u) : hot::psp_mul(leftWeight, leftValue));
    return std::isnan(leftTerm) ? leftTerm : leftTerm + rightTerm;
}

GT_FUNCTION(0x0889FF20u, func_0889FF20, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x70u);
    const float rightValue = float_at(game, right + 0x70u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// Weighted sum (+0x10, +0x14) of float a1 of the two tables at +8 and +0xC.
GT_FUNCTION(0x0889FF48u, func_0889FF48, Float, (Game &game, u32 self, u32 a1)) {
    const u32 offset = a1 << 2;
    const u32 first = word(game, self + 0x8u) + offset;
    const u32 second = word(game, self + 0xCu) + offset;
    const float a = float_at(game, first + 0xB8u);
    const float second_weight = float_at(game, self + 0x14u);
    const float b = float_at(game, second + 0xB8u);
    const float first_weight = float_at(game, self + 0x10u);
    const float weighted = hot::psp_mul(second_weight, b);
    return hot::psp_mul(first_weight, a) + weighted;
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x0889FF7Cu, func_0889FF7C, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 3u) & 0x7u;
}

GT_FUNCTION(0x0889FF8Cu, func_0889FF8C, Float, (Game &game, u32 self)) {
    const u32 left = word(game, self + 0x8u);
    const u32 right = word(game, self + 0xCu);
    const float rightWeight = float_at(game, self + 0x14u);
    const float leftValue = float_at(game, left + 0x74u);
    const float rightValue = float_at(game, right + 0x74u);
    const float leftWeight = float_at(game, self + 0x10u);
    const float rightTerm = hot::psp_mul(rightWeight, rightValue);
    const float leftTerm = hot::psp_mul(leftWeight, leftValue);
    return leftTerm + rightTerm;
}

// func_089316D0 with other constants:
GT_FUNCTION(0x0889FFB4u, func_0889FFB4, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 12u);
    return u16_at(game, kept_v1 + 0xAB4u);
}

GT_FUNCTION(0x0889FFC0u, func_0889FFC0, Word, (Game &game, u32 a0)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, a0 + 12u);
    return u16_at(game, kept_v1 + 0xAB6u);
}

// Bit field of a word in the object at a0+0x8.
GT_FUNCTION(0x0889FFCCu, func_0889FFCC, Word, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 0x8u);
    const u32 flags = word(game, object + 0xABCu);
    return (flags >> 26u) & 0x7u;
}

GT_FUNCTION(0x0889FFDCu, func_0889FFDC, Void, (Game &game, u32 self, u32 out)) {
    // Weighted sum of two six-float records into a1.
    const u32 a = word(game, self + 8u);
    const u32 b = word(game, self + 0xCu);
    const float wb = float_at(game, self + 0x14u);
    const float wa = float_at(game, self + 0x10u);
    // every product before the sums, as the original: with two NaNs the first operand's stays
    const float a0 = (std::isnan(wa) ? std::bit_cast<float>(std::bit_cast<u32>(wa) | 0x00400000u) : hot::psp_mul(wa, float_at(game, a + 0xA0u)));
    const float b0 = (std::isnan(wb) ? std::bit_cast<float>(std::bit_cast<u32>(wb) | 0x00400000u) : hot::psp_mul(wb, float_at(game, b + 0xA0u)));
    const float a5 = (std::isnan(wa) ? std::bit_cast<float>(std::bit_cast<u32>(wa) | 0x00400000u) : hot::psp_mul(wa, float_at(game, a + 0xA0u + 0x14u)));
    const float b5 = (std::isnan(wb) ? std::bit_cast<float>(std::bit_cast<u32>(wb) | 0x00400000u) : hot::psp_mul(wb, float_at(game, b + 0xA0u + 0x14u)));
    const float a1 = (std::isnan(wa) ? std::bit_cast<float>(std::bit_cast<u32>(wa) | 0x00400000u) : hot::psp_mul(wa, float_at(game, a + 0xA0u + 4u)));
    const float b1 = (std::isnan(wb) ? std::bit_cast<float>(std::bit_cast<u32>(wb) | 0x00400000u) : hot::psp_mul(wb, float_at(game, b + 0xA0u + 4u)));
    const float a2 = (std::isnan(wa) ? std::bit_cast<float>(std::bit_cast<u32>(wa) | 0x00400000u) : hot::psp_mul(wa, float_at(game, a + 0xA0u + 8u)));
    const float b2 = (std::isnan(wb) ? std::bit_cast<float>(std::bit_cast<u32>(wb) | 0x00400000u) : hot::psp_mul(wb, float_at(game, b + 0xA0u + 8u)));
    const float a3 = (std::isnan(wa) ? std::bit_cast<float>(std::bit_cast<u32>(wa) | 0x00400000u) : hot::psp_mul(wa, float_at(game, a + 0xA0u + 0xCu)));
    const float b3 = (std::isnan(wb) ? std::bit_cast<float>(std::bit_cast<u32>(wb) | 0x00400000u) : hot::psp_mul(wb, float_at(game, b + 0xA0u + 0xCu)));
    const float a4 = (std::isnan(wa) ? std::bit_cast<float>(std::bit_cast<u32>(wa) | 0x00400000u) : hot::psp_mul(wa, float_at(game, a + 0xA0u + 0x10u)));
    const float b4 = (std::isnan(wb) ? std::bit_cast<float>(std::bit_cast<u32>(wb) | 0x00400000u) : hot::psp_mul(wb, float_at(game, b + 0xA0u + 0x10u)));
    const float v0 = (std::isnan(a0) ? std::bit_cast<float>(std::bit_cast<u32>(a0) | 0x00400000u) : a0 + b0);
    const float v1 = (std::isnan(a1) ? std::bit_cast<float>(std::bit_cast<u32>(a1) | 0x00400000u) : a1 + b1);
    const float v2 = (std::isnan(a2) ? std::bit_cast<float>(std::bit_cast<u32>(a2) | 0x00400000u) : a2 + b2);
    const float v3 = (std::isnan(a3) ? std::bit_cast<float>(std::bit_cast<u32>(a3) | 0x00400000u) : a3 + b3);
    const float v4 = (std::isnan(a4) ? std::bit_cast<float>(std::bit_cast<u32>(a4) | 0x00400000u) : a4 + b4);
    const float v5 = (std::isnan(a5) ? std::bit_cast<float>(std::bit_cast<u32>(a5) | 0x00400000u) : a5 + b5);
    put_float(game, out, v0);
    put_float(game, out + 0x14u, v5);
    put_float(game, out + 4u, v1);
    put_float(game, out + 8u, v2);
    put_float(game, out + 0xCu, v3);
    put_float(game, out + 0x10u, v4);
}

} // namespace gt::game
