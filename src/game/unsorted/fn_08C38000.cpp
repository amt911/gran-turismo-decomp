// Functions from 08C38000 on, in address order.
#include "gt/types/08AB.hpp"
#include "gt/types/08C3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08C387A8u, func_08C387A8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C387B8u, func_08C387B8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C388FCu, func_08C388FC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C388FC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C9030Cu + 4u);
    const u32 static_lo = word(game, 0x08C9030Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C387F4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C38944u, func_08C38944, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38954u, func_08C38954, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C38A98u, func_08C38A98, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C38A98_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90314u + 4u);
    const u32 static_lo = word(game, 0x08C90314u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C38990(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C38AE0u, func_08C38AE0, Word, (Game &game, Ptr<Object_08C37DC4> self)) {
    self->f0 = 0x08CD4580u;
    return func_08A8036C(game, address_of(self->f0));
}

GT_FUNCTION(0x08C38AF0u, func_08C38AF0, Void, (Game &game, Ptr<Object_08C37DC4> self)) {
    self->f0 = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C38C34u, func_08C38C34, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C38C34_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C9031Cu + 4u);
    const u32 static_lo = word(game, 0x08C9031Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C38B2C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C38C7Cu, func_08C38C7C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38C8Cu, func_08C38C8C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C38DD0u, func_08C38DD0, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C38DD0_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90324u + 4u);
    const u32 static_lo = word(game, 0x08C90324u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C38CC8(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C38E18u, func_08C38E18, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38E28u, func_08C38E28, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C38F6Cu, func_08C38F6C, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C38F6C_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C9032Cu + 4u);
    const u32 static_lo = word(game, 0x08C9032Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C38E64(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C38FB4u, func_08C38FB4, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C38FC4u, func_08C38FC4, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C39108u, func_08C39108, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C39108_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90334u + 4u);
    const u32 static_lo = word(game, 0x08C90334u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C39000(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C39150u, func_08C39150, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C39160u, func_08C39160, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C392A4u, func_08C392A4, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C392A4_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C9033Cu + 4u);
    const u32 static_lo = word(game, 0x08C9033Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3919C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C392ECu, func_08C392EC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C392FCu, func_08C392FC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C39440u, func_08C39440, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C39440_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90344u + 4u);
    const u32 static_lo = word(game, 0x08C90344u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C39338(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C39488u, func_08C39488, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C39498u, func_08C39498, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C395DCu, func_08C395DC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C395DC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C9034Cu + 4u);
    const u32 static_lo = word(game, 0x08C9034Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C394D4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C39624u, func_08C39624, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C39634u, func_08C39634, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C39778u, func_08C39778, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C39778_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90354u + 4u);
    const u32 static_lo = word(game, 0x08C90354u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C39670(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C397C0u, func_08C397C0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C397D0u, func_08C397D0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C39914u, func_08C39914, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C39914_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C9035Cu + 4u);
    const u32 static_lo = word(game, 0x08C9035Cu);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3980C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3995Cu, func_08C3995C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3996Cu, func_08C3996C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C39AB0u, func_08C39AB0, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C39AB0_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90364u + 4u);
    const u32 static_lo = word(game, 0x08C90364u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C399A8(game, a0, a1, frame.at(0u), frame.at(8u));
}

// Reads a 4-byte word through the object's vtable slot 0x108 and assembles it (helper read_four_bytes).
GT_FUNCTION(0x08C39BB4u, func_08C39BB4, Word, (Game &game, Ptr<Object_08AB5F54> self)) {
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 read_count = call_pointer(game, self->f0->f108, {self, buffer, 4u}).v0;
    u32 value = 0u;
    if (read_count == 4u) {
        const bool reversed = self->f24 != 0u;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 shift = (reversed ? 3u - index : index) * 8u;
            value |= static_cast<u32>(u8_at(game, buffer + index)) << shift;
        }
    }
    return value;
}

// Same as func_08C39BB4 (helper read_four_bytes).
GT_FUNCTION(0x08C39D94u, func_08C39D94, Word, (Game &game, Ptr<Object_08AB5F9C> self)) {
    Frame frame(game, 0x20u);
    const u32 buffer = frame.at(0u);
    const u32 read_count = call_pointer(game, self->f0->f108, {self, buffer, 4u}).v0;
    u32 value = 0u;
    if (read_count == 4u) {
        const bool reversed = self->f24 != 0u;
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 shift = (reversed ? 3u - index : index) * 8u;
            value |= static_cast<u32>(u8_at(game, buffer + index)) << shift;
        }
    }
    return value;
}

GT_FUNCTION(0x08C39EB8u, func_08C39EB8, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39EC4u, func_08C39EC4, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39ECCu, func_08C39ECC, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39ED8u, func_08C39ED8, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39EE0u, func_08C39EE0, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39EECu, func_08C39EEC, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39EF4u, func_08C39EF4, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F00u, func_08C39F00, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F08u, func_08C39F08, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F14u, func_08C39F14, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F1Cu, func_08C39F1C, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F28u, func_08C39F28, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F30u, func_08C39F30, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F3Cu, func_08C39F3C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F44u, func_08C39F44, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F50u, func_08C39F50, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F58u, func_08C39F58, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F64u, func_08C39F64, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F6Cu, func_08C39F6C, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F78u, func_08C39F78, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C39F80u, func_08C39F80, Word, (Game &)) {
    return 0x08C903CCu;
}

GT_FUNCTION(0x08C39F8Cu, func_08C39F8C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08C3A060u, func_08C3A060, DoubleWord, (Game &game, Ptr<Object_08C3A060> a0)) {
    Frame frame(game, 0x10u);
    u32 first = a0->f0;
    u32 second = a0->f4;
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

// 0x08C3A1A4 (a0 = object, a1 = the output, a2 = a pointer to a base, a3 unused): two indexed lookups through the
// size/pointer pairs at a0+0x14/+0x18 and a0+0x1C/+0x20 (an odd size selects the word at [at + pointer]), then
// func_08C3141C builds a temporary at sp; the temporary is assigned to a1 when a1 is not sp and released with
// func_08A5B9EC. v0 = that last answer.
GT_FUNCTION(0x08C3A1A4u, func_08C3A1A4, Word, (Game &game, Ptr<Object_08C3A1A4> self, u32 out, Ptr<Object_08C3A1A4_2> a2)) {
    Frame frame(game, 0x20u);
    const u32 base = a2->f0;
    const u32 size1 = self->f18;
    const u32 value1 = self->f14;
    const Ptr<Object_08C3A1A4_at1> at1 = base + static_cast<u32>(static_cast<s32>(size1) >> 1);
    high_word_before(game, size1 & 1u);
    const u32 target1 = (size1 & 1u) != 0u ? word(game, at1->f0 + value1) : value1;
    const u32 first = call_pointer(game, target1, {at1, value1}).v0;
    const u32 size2 = self->f20;
    const u32 inner2 = self->f1C;
    const Ptr<Object_08C3A1A4_at2> at2 = first + static_cast<u32>(static_cast<s32>(size2) >> 1);
    high_word_before(game, (size2 & 1u) != 0u ? inner2 : static_cast<u32>(static_cast<s32>(size2) >> 1));
    const u32 target2 = (size2 & 1u) != 0u ? word(game, at2->f0 + inner2) : inner2;
    const GuestResult second = call_pointer(game, target2, {at2, first});
    func_08C3141C(game, frame.at(0u), first, second.v0, second.v1);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C3A8DCu, func_08C3A8DC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3A8ECu, func_08C3A8EC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3AA30u, func_08C3AA30, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3AA30_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C903F8u + 4u);
    const u32 static_lo = word(game, 0x08C903F8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3A928(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3AA78u, func_08C3AA78, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3AA88u, func_08C3AA88, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3ABCCu, func_08C3ABCC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3ABCC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90400u + 4u);
    const u32 static_lo = word(game, 0x08C90400u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3AAC4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3AC14u, func_08C3AC14, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3AC24u, func_08C3AC24, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3AD68u, func_08C3AD68, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3AD68_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90408u + 4u);
    const u32 static_lo = word(game, 0x08C90408u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3AC60(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3ADB0u, func_08C3ADB0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3ADC0u, func_08C3ADC0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3AF04u, func_08C3AF04, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3AF04_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90410u + 4u);
    const u32 static_lo = word(game, 0x08C90410u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3ADFC(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3AF4Cu, func_08C3AF4C, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3AF5Cu, func_08C3AF5C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3B0A0u, func_08C3B0A0, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3B0A0_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90418u + 4u);
    const u32 static_lo = word(game, 0x08C90418u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3AF98(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3B0E8u, func_08C3B0E8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B0F8u, func_08C3B0F8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3B23Cu, func_08C3B23C, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3B23C_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90420u + 4u);
    const u32 static_lo = word(game, 0x08C90420u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3B134(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3B284u, func_08C3B284, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B294u, func_08C3B294, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3B3D8u, func_08C3B3D8, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3B3D8_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90428u + 4u);
    const u32 static_lo = word(game, 0x08C90428u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3B2D0(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3B420u, func_08C3B420, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B430u, func_08C3B430, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3B574u, func_08C3B574, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3B574_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90430u + 4u);
    const u32 static_lo = word(game, 0x08C90430u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3B46C(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3B5BCu, func_08C3B5BC, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B5CCu, func_08C3B5CC, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3B710u, func_08C3B710, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3B710_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90438u + 4u);
    const u32 static_lo = word(game, 0x08C90438u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3B608(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3B758u, func_08C3B758, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B768u, func_08C3B768, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3B8ACu, func_08C3B8AC, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3B8AC_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90440u + 4u);
    const u32 static_lo = word(game, 0x08C90440u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3B7A4(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3B8F4u, func_08C3B8F4, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08C3B904u, func_08C3B904, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD4580u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C3BA48u, func_08C3BA48, Void, (Game &game, Ptr<Object_08808D54> a0, Ptr<u8> a1, Ptr<Object_08C3BA48_2> source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = source->f4;
    const u32 arg_lo = source->f0;
    const u32 static_hi = word(game, 0x08C90448u + 4u);
    const u32 static_lo = word(game, 0x08C90448u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08C3B940(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08C3BA90u, func_08C3BA90, Word, (Game &)) {
    return 0x08C904B0u;
}

GT_FUNCTION(0x08C3BA9Cu, func_08C3BA9C, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C3BAA4u, func_08C3BAA4, Word, (Game &)) {
    return 0x08C904B0u;
}

GT_FUNCTION(0x08C3BAB0u, func_08C3BAB0, Word, (Game &)) {
    return 24u;
}

GT_FUNCTION(0x08C3BAB8u, func_08C3BAB8, Word, (Game &)) {
    return 0x08C904B0u;
}

GT_FUNCTION(0x08C3BAC4u, func_08C3BAC4, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C3BD78u, func_08C3BD78, Word, (Game &game, Ptr<Object_08AB7190> self)) {
    self->f0 = 0x08CD5E30u;
    {
        Frame frame(game, 0x10u);
        gt_core_holder_destroy(game, address_of(self->fC));
    }
    return func_08A5BB5C(game, address_of(self->f0));
}

} // namespace gt::game
