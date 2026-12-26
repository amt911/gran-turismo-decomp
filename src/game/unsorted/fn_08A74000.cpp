// Functions from 08A74000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A742F8u, func_08A742F8, Word, (Game &game, u32 result, u32 source)) {
    // Formats a field of `source` through a stream on the stack and assigns the text to `result`.
    Frame frame(game, 0x20u);
    const u32 stream = frame.at(4u);
    func_08AAB5DC(game, stream);
    func_08AAB800(game, stream, static_cast<u32>(s16_at(game, source + 0x14u)));
    const u32 text = func_08AAB540(game, stream);
    func_08B88F44(game, result, text);
    const u32 data = word(game, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, header);
    }
    return result;
}

GT_FUNCTION(0x08A74418u, func_08A74418, Void, (Game &game, u32 self)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08A5D6D0(game, self);
    (void)func_08A76AAC(game, frame.at(0u), kLookupTable);
    if (self + 0x14u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 0x14u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A744ACu, func_08A744AC, Void, (Game &game, u32 self, u32 a1, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A725A0(game, self, a1);
            put(game, self, 0x08CD3A18u);
        }
    }
    func_08A76ABC(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A744F0u, func_08A744F0, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A744AC(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A7263C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A74560u, func_08A74560, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7263C(game, a0, a1);
}

GT_FUNCTION(0x08A74568u, func_08A74568, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7263C(game, a0, a1);
}

GT_FUNCTION(0x08A74570u, func_08A74570, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7264C(game, a0, a1);
}

GT_FUNCTION(0x08A74578u, func_08A74578, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7264C(game, a0, a1);
}

// func_089F5948 with other constants:
GT_FUNCTION(0x08A74580u, func_08A74580, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A744AC(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A7263C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A745F0u, func_08A745F0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD3A18u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A72654(game, self + 0x0u);
}

GT_FUNCTION(0x08A74628u, func_08A74628, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3A18u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08A74660u, func_08A74660, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3A18u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x14u);
        func_08A72654(game, self);
    }
    if (true) func_08A5BC54(game, self);
    else func_08A5BB84(game, self);
}

// func_08A746A8(this, out): out = the value the +0x14 object's virtual +0x60 gives when its virtual +0x28
// holds, else the object itself.
GT_FUNCTION(0x08A746A8u, func_08A746A8, Void, (Game &game, u32 self, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = word(game, self + 0x14u);
    if (object != 0u && call_pointer(game, word(game, word(game, object) + 0x28u), {object}).v0 != 0u) {
        const u32 source = word(game, self + 0x14u);
        if (source == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, source) + 0x60u), {frame.at(0u), source});
        if (out != frame.at(0u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(0u)));
        gt_core_holder_destroy(game, frame.at(0u));
    } else if (self + 0x14u != out) {
        gt_core_holder_reset(game, out, word(game, self + 0x14u));
    }
}

GT_FUNCTION(0x08A74974u, func_08A74974, Void, (Game &game, u32 self)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08A5D6D0(game, self);
    (void)func_08A90470(game, frame.at(0u), kLookupTable);
    if (self + 0x14u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 0x14u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A74A08u, func_08A74A08, Void, (Game &game, u32 self, u32 a1, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A80214(game, self, a1);
            put(game, self, 0x08CD3A58u);
        }
    }
    func_08A90480(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A74A4Cu, func_08A74A4C, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A74A08(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A802B4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A74C64u, func_08A74C64, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A802B4(game, a0, a1);
}

GT_FUNCTION(0x08A74C6Cu, func_08A74C6C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A802B4(game, a0, a1);
}

GT_FUNCTION(0x08A74C74u, func_08A74C74, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A802C4(game, a0, a1);
}

GT_FUNCTION(0x08A74C7Cu, func_08A74C7C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A802C4(game, a0, a1);
}

GT_FUNCTION(0x08A74C84u, func_08A74C84, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A74A08(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A802B4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A74DB4u, func_08A74DB4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD3A58u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A8036C(game, self + 0x0u);
}

GT_FUNCTION(0x08A74DECu, func_08A74DEC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3A58u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08A74E24u, func_08A74E24, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3A58u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x14u);
        func_08A8036C(game, self);
    }
    if (true) func_08A5BC54(game, self);
    else func_08A5BB84(game, self);
}

GT_FUNCTION(0x08A74E6Cu, func_08A74E6C, Void, (Game &game, u32 self)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    (void)func_08A5D6D0(game, self);
    (void)func_08A90470(game, frame.at(0u), kLookupTable);
    if (self + 0x14u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 0x14u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A74EBCu, func_08A74EBC, Void, (Game &game, u32 self, u32 a1, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A86BDC(game, self, a1);
            put(game, self, 0x08CD3AA0u);
        }
    }
    func_08A90480(game, self + 0x14u, argument_value);
}

GT_FUNCTION(0x08A74F00u, func_08A74F00, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A74EBC(game, object, x, y);
    put(game, frame.at(0u), object);
    func_08A86CF8(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A75084u, func_08A75084, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86CF8(game, a0, a1);
}

GT_FUNCTION(0x08A7508Cu, func_08A7508C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86CF8(game, a0, a1);
}

GT_FUNCTION(0x08A75094u, func_08A75094, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86D08(game, a0, a1);
}

GT_FUNCTION(0x08A7509Cu, func_08A7509C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A86D08(game, a0, a1);
}

GT_FUNCTION(0x08A750A4u, func_08A750A4, Void, (Game &game, u32 self, u32 holder, u32 third, u32 fourth)) {
    // Calls the object's handler with an empty string built on the stack.
    Frame frame(game, 0x30);
    const u32 object = word(game, holder);
    if (object == 0) gt_core_null_object_check(game);
    func_08A76AA0(game, frame.at(0));
    func_08A62DC8(game, object, self + 0x14, frame.at(0), third, fourth);
    gt_core_holder_destroy(game, frame.at(0));
}

// 0x08A75124 (a0 = self, a1, a2): allocate 0x18, constructor 0x08A74EBC, consumer 0x08A86CF8.
GT_FUNCTION(0x08A75124u, func_08A75124, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x18u, 4u);
    func_08A74EBC(game, block, a1, a2);
    put(game, sp, block);
    return func_08A86CF8(game, self, sp);
}

// func_08A75194(this, out, a, b): out = func_08A64008(object, this + 0x14, &fresh, a, b) for the object
// func_08A62AB8 gives.
GT_FUNCTION(0x08A75194u, func_08A75194, Void, (Game &game, u32 self, u32 out, u32 a, u32 b)) {
    Frame frame(game, 0x30u);
    (void)func_08A62AB8(game, frame.at(8u));
    const u32 object = word(game, frame.at(8u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A76AA0(game, frame.at(0u));
    (void)func_08A64008(game, frame.at(4u), object, self + 20u, frame.at(0u), a, b);
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(8u));
}

GT_FUNCTION(0x08A75264u, func_08A75264, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD3AA0u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A86D24(game, self + 0x0u);
}

GT_FUNCTION(0x08A7529Cu, func_08A7529C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD3AA0u);
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08A752D4u, func_08A752D4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3AA0u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x14u);
        func_08A86D24(game, self);
    }
    if (true) func_08A5BC54(game, self);
    else func_08A5BB84(game, self);
}

// func_08A75410(this, b, p) -> func_08A79DD4(*p, b, this + 0x14, this + 0x18) (func_08A5BB7C(message)
// when *p is null).
GT_FUNCTION(0x08A75410u, func_08A75410, Word, (Game &game, u32 self, u32 b, u32 a2)) {
    const u32 object = word(game, a2);
    if (object == 0u) {
        Frame frame(game, 0x10u);
        gt_core_null_object_check(game);
    }
    return func_08A79DD4(game, object, b, self + 0x14u, self + 0x18u);
}

// func_08A7546C(this, holder, x): func_08A7A0D8(the held object, this + 0x14, x).
GT_FUNCTION(0x08A7546Cu, func_08A7546C, Void, (Game &game, u32 self, u32 a1, u32 x)) {
    const u32 object = word(game, a1);
    {
        Frame frame(game, 0x10u);
        if (object == 0u) (void)gt_core_null_object_check(game);
    }
    func_08A7A0D8(game, object, self + 20u, x);
}

GT_FUNCTION(0x08A754C4u, func_08A754C4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A982BC(game, a0, a1);
}

GT_FUNCTION(0x08A754CCu, func_08A754CC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A982BC(game, a0, a1);
}

GT_FUNCTION(0x08A754D4u, func_08A754D4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A982CC(game, a0, a1);
}

GT_FUNCTION(0x08A754DCu, func_08A754DC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A982CC(game, a0, a1);
}

// Destructor: two members, then the base.
GT_FUNCTION(0x08A754E4u, func_08A754E4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CD3AE8u);
        gt_core_holder_destroy(game, self + 0x18u);
        func_08A69D68(game, self + 0x14u);
    }
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08A75524u, func_08A75524, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            put(game, self, 0x08CD3AE8u);
            gt_core_holder_destroy(game, self + 0x18u);
            func_08A69D68(game, self + 0x18u - 4u);
        }
    }
    return func_08A982D4(game, self);
}

// func_08A75564(this): deleting destructor (member +0x18 released, +0x14 via func_08A69D68,
// func_08A982D4, 28 bytes).
GT_FUNCTION(0x08A75564u, func_08A75564, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD3AE8u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 0x18u);
        (void)func_08A69D68(game, self + 0x14u);
        func_08A982D4(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A758BCu, func_08A758BC, Void, (Game &game, u32 self, u32 x, u32 y, u32 z)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 28u, 4u);
    (void)func_08A75738(game, object, x, y, z);
    put(game, frame.at(0u), object);
    func_08A982BC(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A7593Cu, func_08A7593C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 block = func_08A5BC20(game, 0x1Cu, 4u);
    func_08A75738(game, block, a1, a2, a3);
    put(game, frame.at(0u), block);
    return func_08A982BC(game, self, frame.at(0u));
}

// func_08A759BC(vector) -> the item count (4-byte items) minus one, at least 1.
GT_FUNCTION(0x08A759BCu, func_08A759BC, Word, (Game &game, u32 a0)) {
    const auto count = static_cast<s32>(word(game, a0 + 0x4u) - word(game, a0)) >> 2;
    return count < 2 ? 1u : static_cast<u32>(count - 1);
}

// func_08A759E0(holder *out, holder **array, i) -> out, after func_08A6972C(out, &(*array)[i]).
GT_FUNCTION(0x08A759E0u, func_08A759E0, Void, (Game &game, u32 out, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    (void)func_08A6972C(game, out, word(game, a1) + (a2 << 2));
}

// func_08A75A14(this, other) -> this, after copying the counted pointer at other's +0x4 minus 4
// (func_08A6972C).
GT_FUNCTION(0x08A75A14u, func_08A75A14, Void, (Game &game, u32 self, u32 a1)) {
    const u32 from = word(game, a1 + 0x4u) - 4u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A6972C(game, self, from);
    }
}

// func_088CE8A4 with other constants:
GT_FUNCTION(0x08A75A44u, func_08A75A44, Word, (Game &game, u32 a0)) {
    const u32 first = word(game, a0 + 0x4u);
    const u32 second = word(game, first + 0xFFFFFFFCu);
    return word(game, second + 0x4u);
}

// 0x08A75A54: func_08B88F44(a0, *(*(a1 + 4) - 4) + 4); v0 = a0.
GT_FUNCTION(0x08A75A54u, func_08A75A54, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 argument_value = word(game, word(game, a1 + 4u) - 4u) + 4u;
    func_08B88F44(game, self, argument_value);
    return self;
}

// func_08A75A88(vector): destroys the elements (func_08C24F04) and frees the storage.
GT_FUNCTION(0x08A75A88u, func_08A75A88, Void, (Game &game, u32 vec)) {
    Frame frame(game, 0x20u);
    (void)func_08C24F04(game, word(game, vec), word(game, vec + 0x4u));
    const u32 data = word(game, vec);
    if (data == 0u) return;
    const auto bytes = static_cast<u32>((static_cast<s32>(word(game, vec + 0x8u) - data) >> 2) << 2);
    func_08A5BC54(game, data);
}

// func_08A75BDC(vector *out, value): out = a one-element vector of values (func_08C251D0 fills it from
// a fresh func_08A696E4), its element then assigned value (kKeyCopy).
GT_FUNCTION(0x08A75BDCu, func_08A75BDC, Void, (Game &game, u32 out, u32 value)) {
    put(game, out + 0x0u, 0u);
    put(game, out + 0x4u, 0u);
    put(game, out + 0x8u, 0u);
    Frame frame(game, 0x30u);
    const u32 data = func_08A5BC20(game, 4u, 4u);
    put(game, out + 0x8u, data + 4u);
    put(game, out + 0x0u, data);
    put(game, out + 0x4u, data);
    (void)func_08A696E4(game, frame.at(4u));
    (void)func_08C251D0(game, data, 1u, frame.at(4u));
    (void)func_08A69D68(game, frame.at(4u));
    const u32 first = word(game, out);
    put(game, out + 0x4u, first + 4u);
    func_08A6A23C(game, first, value);
}

// 0x08A75C80 (a0 = object, a1 = range pointer): resets the object, allocates the range size (rounded down to 4) through 0x08A5BC20,
// and fills it through 0x08C250A0 with a3 = the frame's scratch word; v0 = that result.
GT_FUNCTION(0x08A75C80u, func_08A75C80, Word, (Game &game, u32 object, u32 range)) {
    Frame frame(game, 0x20u);
    // The asm loads both range words before the first store (object+4 may alias range).
    u32 size = word(game, range + 4u) - word(game, range);
    size &= ~3u;
    put(game, object + 4u, 0u);
    put(game, object, 0u);
    put(game, object + 8u, 0u);
    const u32 begin = func_08A5BC20(game, size, 4u);
    const u32 end = begin + size;
    put(game, object, begin);
    put(game, object + 4u, begin);
    // Both range words are reloaded before the store of object+8 (the call's delay slot), which may alias them.
    const u32 last = word(game, range + 4u);
    const u32 first = word(game, range);
    put(game, object + 8u, end);
    const u32 result = func_08C250A0(game, first, last, begin);
    put(game, object + 4u, result);
    return result;
}

// Vector copy constructors: func_08A75D04(dst, src) (words, func_08C250A0), func_089FA280(dst, src)
// (32-byte elements via func_08B35840(16, n) and func_08C0D7F8, plus +0xC).
GT_FUNCTION(0x08A75D04u, func_08A75D04, Word, (Game &game, u32 dst, u32 src)) {
    u32 result = 0u;
    u32 answer = 0u;
    put(game, dst + 0x4u, 0u);
    put(game, dst, 0u);
    put(game, dst + 0x8u, 0u);
    const u32 bytes = (word(game, src + 0x4u) - word(game, src)) & ~3u;
    Frame frame(game, 0x20u);
    const u32 data = func_08A5BC20(game, bytes, 4u);
    put(game, dst, data);
    put(game, dst + 0x4u, data);
    put(game, dst + 0x8u, data + bytes);
    answer = func_08C250A0(game, word(game, src), word(game, src + 0x4u), data); result = answer;
    put(game, dst + 0x4u, answer);
    return result;
}

// 0x08A760B4 (a0 = a vector-owning object, a1 = the two-word source range): by element count (word +4 - word +0 over
// four) either reserve through 0x08C24FDC / 0x08C254A8 around a 0x08A696E4 / 0x08A69D68 temporary, or, for the count
// of two and up whose first word is not the global 0x08CF6FDC, the same with 0x08A696E4 / 0x08A69D68 once and then
// 0x08A6A23C per element; every path but the two small ones ends in 0x08A75DB8 on a0. A negative count returns 1.
GT_FUNCTION(0x08A760B4u, func_08A760B4, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, source);
    s32 count = static_cast<s32>(static_cast<s32>(word(game, source + 4u) - first) >> 2);

    if (count == 0) {
        const u32 temporary = frame.at(0xCu);
        func_08A696E4(game, temporary);
        const u32 end = word(game, self + 4u);
        const u32 begin = word(game, self);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        if (size < 2u) {
            func_08C254A8(game, self, end, 1u - size, temporary);
        } else {
            func_08C24FDC(game, self, begin + 4u, end);
        }
        func_08A69D68(game, temporary);
        func_08A6A23C(game, word(game, self), 0x08CF6FDCu);
        return;
    }
    if (count == 1) {
        const u32 temporary = frame.at(8u);
        func_08A696E4(game, temporary);
        const u32 end = word(game, self + 4u);
        const u32 begin = word(game, self);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        if (size < 2u) {
            func_08C254A8(game, self, end, 1u - size, temporary);
        } else {
            func_08C24FDC(game, self, begin + 4u, end);
        }
        func_08A69D68(game, temporary);
        func_08A6A23C(game, word(game, self), word(game, source));
        return;
    }
    if (count < 2) {
        return;
    }

    if (word(game, first) == word(game, 0x08CF6FDCu)) {
        const u32 temporary = frame.at(4u);
        func_08A696E4(game, temporary);
        const u32 end = word(game, self + 4u);
        const u32 begin = word(game, self);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        if (static_cast<u32>(count) < size) {
            func_08C24FDC(game, self, begin + static_cast<u32>(count) * 4u, end);
        } else {
            func_08C254A8(game, self, end, static_cast<u32>(count) - size, temporary);
        }
        count -= 1;
        func_08A69D68(game, temporary);
        for (u32 element = 0; element != static_cast<u32>(count); ++element) {
            func_08A6A23C(game, word(game, self) + element * 4u, word(game, source) + (element + 1u) * 4u);
        }
    } else {
        const u32 temporary = frame.at(0u);
        func_08A696E4(game, temporary);
        const u32 end = word(game, self + 4u);
        const u32 begin = word(game, self);
        const u32 size = static_cast<u32>(static_cast<s32>(end - begin) >> 2);
        const u32 next = static_cast<u32>(count) + 1u;
        if (next < size) {
            func_08C24FDC(game, self, begin + next * 4u, end);
        } else {
            func_08C254A8(game, self, end, next - size, temporary);
        }
        func_08A69D68(game, temporary);
        for (u32 element = 0; element < static_cast<u32>(count); ++element) {
            func_08A6A23C(game, word(game, self) + element * 4u, word(game, source) + element * 4u);
        }
    }
    func_08A75DB8(game, self);
}

// func_08A76724(this): clears +0x8, +0x0, +0x4, then func_08A76330(this).
GT_FUNCTION(0x08A76724u, func_08A76724, Void, (Game &game, u32 a0, u32 a1)) {
    for (const u32 offset : {0x8u, 0x0u, 0x4u}) put(game, a0 + offset, 0u);
    func_08A76330(game, a0, a1);
}

GT_FUNCTION(0x08A76734u, func_08A76734, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    func_08A76330(game, a0, a1);
}

GT_FUNCTION(0x08A76744u, func_08A76744, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    func_08A760B4(game, a0, a1);
}

GT_FUNCTION(0x08A76754u, func_08A76754, Void, (Game &game, u32 a0, u32 a1)) {
    put(game, a0 + 8u, 0u);
    put(game, a0, 0u);
    put(game, a0 + 4u, 0u);
    func_08A760B4(game, a0, a1);
}

GT_FUNCTION(0x08A76764u, func_08A76764, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = a0;
    put8(game, a0 + 4u, 1u);
    const u32 next_a0 = a0 + (8u);
    put(game, answer, 0u);
    func_08A68FD4(game, next_a0, a1);
}

GT_FUNCTION(0x08A768CCu, func_08A768CC, Void, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, self) + 1u;
    put(game, self, kept_v1);
}

GT_FUNCTION(0x08A768E0u, func_08A768E0, Void, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    kept_v1 = word(game, self) + 0xFFFFFFFFu;
    put(game, self, kept_v1);
}

// ---------------------------------------------------------------------------------------------------------------------
// 0x08A768F4 (a0 = object, a1 = string): walks the string and, per character, calls a handler with a class string
// (control characters 7..13 pick one of seven names, printable ones another, the rest a third).
GT_FUNCTION(0x08A768F4u, func_08A768F4, Void, (Game &game, u32 self, u32 str, u32, u32, u32, u32, u32, u32)) {
    Frame frame(game, 0x10u);
    (void)frame;
    // The strings for '\a' .. '\r', in the order the jump table at 0x08C8F014 picks them (not by address).
    static const u32 kControlNames[7] = {0x08CB0E10u, 0x08CB0E14u, 0x08CB0E24u, 0x08CB0E1Cu,
                                         0x08CB0E28u, 0x08CB0E18u, 0x08CB0E20u};
    for (;;) {
        const s32 c = s8_at(game, str);
        if (c == 0) break;
        const u32 control = static_cast<u32>(c - 7);
        if (control < 7u) {
             // v0 = the jump table slot when the handler runs
            func_08A7677C(game, self, kControlNames[control]);
        } else if (static_cast<u32>(c - 0x20) < 0x5Fu) {
            func_08A767EC(game, self, 0x08CB0E2Cu);
        } else {
            func_08A767EC(game, self, 0x08CB0E30u);
        }
        str += 1u;
    }
}

// func_08A76764 with other constants:
GT_FUNCTION(0x08A76A3Cu, func_08A76A3C, Word, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = a0;
    put8(game, a0 + 4u, 1u);
    const u32 next_a0 = a0 + (8u);
    put(game, answer, 0u);
    return func_08A68FD4(game, next_a0, a1);
}

// Marks the object and jumps to initialise the part at +8.
GT_FUNCTION(0x08A76A54u, func_08A76A54, Word, (Game &game, u32 self)) {
    put8(game, self + 4u, 1u);
    put(game, self, 0u);
    return func_08A68FE4(game, self + 8u, 0x08CF6ED8u);
}

// Marks +4 as 1, clears +0 and tail-calls func_08A68FE4 on the sub-object at +8.
GT_FUNCTION(0x08A76A74u, func_08A76A74, Word, (Game &game, u32 self)) {
    put8(game, self + 0x4u, 1u);
    put(game, self, 0u);
    return func_08A68FE4(game, self + 0x8u, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A76A94u, func_08A76A94, Word, (Game &game)) {
    return word(game, 0x08CFF40Cu);
}

// func_08A76AA0(key): func_08A5BAB8(key, the table at 0x08CF6ED8).
GT_FUNCTION(0x08A76AA0u, func_08A76AA0, Word, (Game &game, u32 a0)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u; return gt_core_holder_copy_2(game, a0, kLookupTable); }

GT_FUNCTION(0x08A76AACu, func_08A76AAC, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A76AB4u, func_08A76AB4, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A76ABCu, func_08A76ABC, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08A76AC4u, func_08A76AC4, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

// func_08A76ACC(list): an empty list, then the derived vtable and +0xC/+0x10 cleared.
GT_FUNCTION(0x08A76ACCu, func_08A76ACC, Void, (Game &game, u32 self)) {
    constexpr u32 kListVtable2 = 0x08CD3C58u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A5B828(game, self);
    }
    put(game, self, kListVtable2);
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0u);
}

// Calls 08A5B828 on self, then sets self's vtable to 08CD3C58 and clears the words at +0x0C and +0x10.
GT_FUNCTION(0x08A76B04u, func_08A76B04, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    {
        func_08A5B828(game, self);
    }
    const u32 vtable = 0x08CD3C58u;
    put(game, self, vtable);
    put(game, self + 0x10u, 0u);
    put(game, self + 0xCu, 0u);
}

GT_FUNCTION(0x08A76B3Cu, func_08A76B3C, Word, (Game &game, u32 a0)) {
    return gt_core_holder_copy_2(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A76B48u, Object_dump, Void, (Game &)) {
}

GT_FUNCTION(0x08A76B50u, func_08A76B50, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CFF40Cu, answer);
    return result;
}

GT_FUNCTION(0x08A76B74u, func_08A76B74, Word, (Game &game)) {
    put(game, 0x08CFF40Cu, 0u);
    return ((0x08CFF40Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A76B80u, func_08A76B80, Void, (Game &)) {
}

GT_FUNCTION(0x08A76B88u, func_08A76B88, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A76BB0u, func_08A76BB0, Void, (Game &)) {
}

GT_FUNCTION(0x08A76BB8u, func_08A76BB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76BC0u, func_08A76BC0, Void, (Game &)) {
}

GT_FUNCTION(0x08A76BC8u, func_08A76BC8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A76BF0u, func_08A76BF0, Void, (Game &)) {
}

GT_FUNCTION(0x08A76BF8u, func_08A76BF8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A76C20u, func_08A76C20, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76C28u, func_08A76C28, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76C30u, func_08A76C30, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A76C58u, func_08A76C58, Void, (Game &)) {
}

GT_FUNCTION(0x08A76C60u, func_08A76C60, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A76C88u, func_08A76C88, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08A84EE8(game, self, 0x08CF6ED8u);
        return self;
    }
}

GT_FUNCTION(0x08A76CB8u, func_08A76CB8, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08A84EE8(game, self, 0x08CF6ED8u);
        return self;
    }
}

GT_FUNCTION(0x08A76CE8u, func_08A76CE8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76CF0u, func_08A76CF0, Void, (Game &)) {
}

GT_FUNCTION(0x08A76CF8u, func_08A76CF8, Void, (Game &)) {
}

GT_FUNCTION(0x08A76D68u, func_08A76D68, Void, (Game &)) {
}

GT_FUNCTION(0x08A76D70u, func_08A76D70, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76AA0(game, self);
    return self;
}

GT_FUNCTION(0x08A76D98u, func_08A76D98, Void, (Game &)) {
}

GT_FUNCTION(0x08A76DA0u, func_08A76DA0, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08A76DA8u, func_08A76DA8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DB0u, func_08A76DB0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DB8u, func_08A76DB8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DC0u, func_08A76DC0, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DC8u, func_08A76DC8, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08A76DD4u, func_08A76DD4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DDCu, func_08A76DDC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DE4u, func_08A76DE4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08A76DECu, func_08A76DEC, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08A76DF8u, func_08A76DF8, Float, (Game &)) {
    return 0.0f;
}

GT_FUNCTION(0x08A76E00u, func_08A76E00, DoubleWord, (Game &)) {
    return pair(0u, 0u);
}

GT_FUNCTION(0x08A76E0Cu, func_08A76E0C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08A6972C(game, self, 0x08CF6FDCu);
        return self;
    }
}

// func_08A76E3C(object, a, b): the object's class (its virtual +0x24), then that class's virtual
// +0x10C (class, a, b).
GT_FUNCTION(0x08A76E3Cu, func_08A76E3C, Word, (Game &game, u32 object, u32 a, u32 b)) {
    u32 cls;
    {
        Frame frame(game, 0x10u);
        cls = call_pointer(game, word(game, word(game, object) + 0x24u), {object}).v0;
    }
    return call_address(game, word(game, word(game, cls) + 0x10Cu), {cls, a, b}).v0;
}

// func_08A76E88(this) -> whether the word at +0x10 is set.
GT_FUNCTION(0x08A76E88u, func_08A76E88, Word, (Game &game, u32 a0)) {
    return word(game, a0 + 0x10u) != 0u ? 1u : 0u;
}

// func_08C5A5B4 with other constants:
GT_FUNCTION(0x08A76EF0u, func_08A76EF0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 table = word(game, a1);
    const u32 target = word(game, table + 0xCu);
    Frame frame(game, 0x10u);
    low_word_before(game, table);
    const GuestResult result = call_address(game, target, {self});
    return self;
}

GT_FUNCTION(0x08A76F94u, func_08A76F94, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CFF3F8u, 0x08CB0E40u, 0x14u, 0x08A76B50u, 0x08A7AD80u, 0x08A76B74u);
    }
    return 0xFFFFu;
}

// func_08B85348 with other constants:
GT_FUNCTION(0x08A76FF0u, func_08A76FF0, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), a1);
    func_08A76AAC(game, self, frame.at(0u));
    return self;
}

// func_08A77020(out, object) -> out: when the object's virtual +0x78 holds, a new 20-byte holder of it
// (vtable 0x08CD22B8) handed to func_08A851CC; else the virtual +0xA8(out, object) when +0x90 holds, the
// virtual +0xB0(out, object, 0, 0) when +0xAC holds, the null value otherwise.
GT_FUNCTION(0x08A77020u, func_08A77020, Word, (Game &game, u32 out, u32 object)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x20u);
    const u32 vtable = word(game, object);
    if (call_pointer(game, word(game, vtable + 120u), {object, object}).v0 != 0u) {
        const u32 holder = static_cast<u32>(func_08B62344(game, 20u));
        put(game, holder, 0x08CD1F30u);
        (void)func_08A76AA0(game, holder + 4u);
        put(game, holder, 0x08CD22B8u);
        put(game, frame.at(0u), object);
        (void)func_08A76AAC(game, holder + 8u, frame.at(0u));
        put8(game, holder + 12u, 0u);
        put(game, holder + 16u, 0u);
        (void)func_08A851CC(game, out, holder);
    } else if (call_pointer(game, word(game, word(game, object) + 144u), {object}).v0 != 0u) {
        call_pointer(game, word(game, word(game, object) + 168u), {out, object});
    } else if (call_pointer(game, word(game, word(game, object) + 172u), {object, object}).v0 != 0u) {
        call_pointer(game, word(game, word(game, object) + 176u), {out, object, 0u, 0u});
    } else {
        (void)func_08A84EE8(game, out, kNullValue);
    }
    return out;
}

// func_08A77148(this, holder *out, const args *list): for a non-empty list, out = this's virtual +0x18 of
// the first argument (func_08A759E0); then each further argument, while out holds something, goes through
// out's member lookup (virtual +0x1C into a key, func_08A7C28C) and the found member's virtual +0x10C.
GT_FUNCTION(0x08A77148u, func_08A77148, Void, (Game &game, u32 self, u32 out, u32 list)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x50u);
    const auto n = static_cast<s32>(func_08A759BC(game, list));
    if (n <= 0) return;
    const u32 first = word(game, word(game, self) + 24u);
    (void)func_08A759E0(game, frame.at(8u), list, 0u);
    (void)call_address(game, first, {self, out, frame.at(8u)});
    (void)func_08A69D68(game, frame.at(8u));
    if (word(game, out) == 0u) return;
    const u32 member = frame.at(12u), key = frame.at(16u), scratch = frame.at(4u);
    (void)func_08A76AB4(game, member, kNullValue);
    (void)func_08A76AA0(game, key);
    for (s32 i = 1; i < n; ++i) {
        const u32 object = word(game, out);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 lookup = word(game, word(game, object) + 28u);
        (void)func_08A76AA0(game, scratch);
        (void)call_address(game, lookup, {object, key, scratch});
        (void)gt_core_holder_destroy(game, scratch);
        (void)func_08A7C28C(game, member, key);
        const u32 found = word(game, member);
        if (found == 0u) (void)gt_core_null_object_check(game);
        const u32 apply = word(game, word(game, found) + 268u);
        (void)func_08A759E0(game, frame.at(0u), list, static_cast<u32>(i));
        (void)call_address(game, apply, {found, out, frame.at(0u)});
        (void)func_08A69D68(game, frame.at(0u));
        if (word(game, out) == 0u) break;
    }
    (void)gt_core_holder_destroy(game, key);
    gt_core_holder_destroy(game, member);
}

// Locals at +4 (built by func_08A9411C(it, a1)), +0xC (func_08AA9960(it, &+4)) and +8 (a string from func_08A76AAC with
// self at +0); func_08AAB0B4(&+0xC, &+8), then the locals are torn down in reverse.
GT_FUNCTION(0x08A773B8u, func_08A773B8, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x80u);
    const u32 holder = frame.at(4u), text = frame.at(8u), list = frame.at(0xCu);
    func_08A9411C(game, holder, a1);
    func_08AA9960(game, list, holder);
    put(game, frame.at(0u), self);
    func_08A76AAC(game, text, frame.at(0u));
    func_08AAB0B4(game, list, text);
    gt_core_holder_destroy(game, text);
    func_08AA96B4(game, list);
    return gt_core_holder_destroy(game, holder);
}

// func_08A77444(out, x) -> out = func_08A923F4(out, x's virtual +0x24), then *out's virtual +0x1C (x).
GT_FUNCTION(0x08A77444u, func_08A77444, Void, (Game &game, u32 out, u32 x)) {
    Frame frame(game, 0x10u);
    const u32 value = call_pointer(game, word(game, word(game, x) + 0x24u), {x}).v0;
    (void)func_08A923F4(game, out, value);
    if (const u32 object = word(game, out); object != 0u) (void)call_address(game, word(game, word(game, object) + 0x1Cu), {object, x});
}

// func_08A774B0(this, out, key) -> whether this's virtual +0x18 finds an object for key: then its virtual
// +0x1C(out, &value-of-this).
GT_FUNCTION(0x08A774B0u, func_08A774B0, Word, (Game &game, u32 self, u32 out, u32 key)) {
    Frame frame(game, 0x30u);
    (void)func_08A5D438(game, frame.at(4u));
    (void)call_address(game, word(game, word(game, self) + 0x18u), {self, frame.at(4u), key});
    u32 found = 0u;
    if (word(game, frame.at(4u)) != 0u) {
        put(game, frame.at(0u), self);
        (void)func_08A76AAC(game, frame.at(8u), frame.at(0u));
        const u32 object = word(game, frame.at(4u));
        found = 1u;
        if (object == 0u) (void)gt_core_null_object_check(game);
        call_pointer(game, word(game, word(game, object) + 0x1Cu), {object, out, frame.at(8u)});
        (void)gt_core_holder_destroy(game, frame.at(8u));
    }
    (void)gt_core_holder_destroy(game, frame.at(4u));
    return found;
}

// Calls 0x08A5D438 on a word at sp + 4 (the object's a1 as a1), then the virtual method at +0x18 of the object with (object,
// sp + 4, a1). When the word at sp + 4 is then non-zero it calls 0x08A76AAC on (sp + 8, sp), and 0x08A5BB7C when the handle it
// reads back is null; the handle's virtual method at +0x20 runs with (handle, sp + 8, a2), then 0x08A5B9EC on sp + 8. v0 is 1
// when that block ran, 0 otherwise. 0x08A5B9EC then runs on sp + 4.
GT_FUNCTION(0x08A7761Cu, func_08A7761C, Void, (Game &game, u32 object, u32 owner, u32 limit)) {
    Frame frame(game, 0x30u);
    const u32 out = frame.at(4u);
    const u32 cell = frame.at(8u);
    func_08A5D438(game, out);
    call_address(game, word(game, word(game, object) + 0x18u), {object, out, owner});
    if (word(game, out) != 0u) {
        put(game, frame.at(0u), object);
        func_08A76AAC(game, cell, frame.at(0u));
        const u32 handle = word(game, out);
        if (handle == 0u) gt_core_null_object_check(game);
        call_address(game, word(game, word(game, handle) + 0x20u), {handle, cell, limit});
        gt_core_holder_destroy(game, cell);
    }
    gt_core_holder_destroy(game, out);
}

// func_08A77CEC(this, p, c, d): a value built by func_08A77C54(this, &v, the table at 0x08CF6F34, c, d)
// handed to func_08A61584(*p, &v).
GT_FUNCTION(0x08A77CECu, func_08A77CEC, Void, (Game &game, u32 self, u32 p, u32 c, u32 d)) {
    Frame frame(game, 0x30u);
    (void)func_08A76AA0(game, frame.at(0u));
    (void)func_08A77C54(game, self, frame.at(0u), 0x08CF6F34u, c, d);
    const u32 object = word(game, p);
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A61584(game, object, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
