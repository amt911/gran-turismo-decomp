// Functions from 088D8000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088D.hpp"
#include "gt/types/088E.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08B3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x088D806Cu, func_088D806C, Void, (Game &game, u32 self)) {
    func_088FE2F4(game);
}

GT_FUNCTION(0x088D8074u, func_088D8074, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 second, u32 third)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08891080_2> object = word(game, self + 0x148u);
    if (object != 0u) call_pointer(game, object->f0->f8, {object, first, second, third});
    put(game, self + 0x708u, 0u);
    put(game, self + 0x70Cu, 0u);
}

GT_FUNCTION(0x088D80C0u, func_088D80C0, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    put(game, self + 0x710u, 0u);
    put(game, self + 0x714u, 0u);
}

// func_088D8154(this, ...) -> 1 after storing (func_088D5E80(this + 4)) at +0x6C0, func_088FE2B4(the member +0x14),
// func_08B28C74(this + 0x6CC), when func_088D9FAC(this) and func_089624FC(this + 0x6A4) are non-zero; else 0.
GT_FUNCTION(0x088D8154u, func_088D8154, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    if (func_088D9FAC(game, self) == 0u) return 0u;
    if (func_089624FC(game, self + 1700u) == 0u) return 0u;
    const u64 value = func_088D5E80(game, address_of(self->f4[0u]));
    put(game, self + 1728u, static_cast<u32>(value));
    put(game, self + 1732u, static_cast<u32>(value >> 32));
    (void)func_088FE2B4(game, word(game, self + 20u));
    (void)func_08B28C74(game, self + 1740u);
    return 1u;
}

GT_FUNCTION(0x088D81BCu, func_088D81BC, Void, (Game &)) {
}

GT_FUNCTION(0x088D8764u, func_088D8764, Word, (Game &game, Ptr<Object_088D81C4> self)) {
    return func_088D81C4(game, self);
}

// Calls func_088E5C1C on the object at +0x640 when there is one.
GT_FUNCTION(0x088D9C34u, func_088D9C34, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 value)) {
    const Ptr<Object_088DE24C_2> object = self->f5E8.f28.f2C.f4;
    if (object == 0u) return;
    func_088E5C1C(game, object, first, value);
}

GT_FUNCTION(0x088D9CC4u, func_088D9CC4, Word, (Game &)) {
    return 0u;
}

// func_088D9CCC(this) -> 1 when it is busy: either flag byte +0x5B6 / +0x5B7, func_088D9CC4(this),
// or func_088E77B4 of the child at +0x630.
GT_FUNCTION(0x088D9CCCu, func_088D9CCC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 child_busy = 0u;
    const Ptr<Object_088E7790> child = pointer_cast<Object_088E7790>(self->f5E8.f28.f20);
    if (child != 0u) child_busy = func_088E77B4(game, child);
    u32 busy = 1u;
    if (self->f5B6 == 0u && self->f5B7 == 0u &&
        func_088D9CC4(game) == 0u && child_busy == 0u) {
        busy = 0u;
    }
    return busy;
}

GT_FUNCTION(0x088D9D48u, func_088D9D48, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x088D9E58u, func_088D9E58, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return u8_at(game, self + 30u);
}

// func_088D9E60(this, x): +0x5C8 = x; when func_088D9E58(this) and x are non-zero: the virtual +0x34 of x with (x, func_088FE6A0(the member
// +0x14), func_088FE3A4(the member)) (tail call).
GT_FUNCTION(0x088D9E60u, func_088D9E60, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0888E77C_2> x)) {
    self->f5C8 = x;
    u32 first;
    u32 second;
    u32 target;
    {
        GT_FRAME(0x20u);
        if (func_088D9E58(game, self) == 0u) return;
        if (x == 0u) return;
        target = x->f0->f34;
        first = func_088FE6A0(game, word(game, self + 20u));
        second = func_088FE3A4(game, word(game, self + 20u));
    }
    call_address(game, target, {x, first, second});
}

GT_FUNCTION(0x088D9EF8u, func_088D9EF8, Word, (Game &game, Ptr<Object_088D9EF8> self)) {
    GT_FRAME(0x10u);
    {
        const Ptr<u32> member = self->f640;
        u32 result = 0u;
        if (member != 0u) result = func_088E511C(game, member);
        return result;
    }
}

GT_FUNCTION(0x088D9F2Cu, func_088D9F2C, Word, (Game &game, Ptr<Object_088D9F2C> self, Ptr<Object_088D4768_1> value)) {
    GT_FRAME(0x10u);
    {
        const Ptr<Object_088E7004> member = self->f640;
        u32 result = 0u;
        if (member != 0u) result = func_088E7004(game, member, value);
        return result;
    }
}

GT_FUNCTION(0x088D9F60u, func_088D9F60, Word, (Game &game, Ptr<Object_088D9F60> self)) {
    const Ptr<Object_088E50E8> member = self->f640;
    if (member == 0u) return 0u;
    return func_088E50E8(game, member);
}

GT_FUNCTION(0x088D9F80u, func_088D9F80, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->f59C;
}

// func_088D9FAC(this) -> the byte +0x5B5.
GT_FUNCTION(0x088D9FACu, func_088D9FAC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->f5B5;
}

// Sizes rounded up to 16: func_088D9FD8 (func_088D2090()), func_088A1954 (func_0894D6C8()).
GT_FUNCTION(0x088D9FD8u, func_088D9FD8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    return (func_088D2090(game) + 15u) & ~15u;
}

// func_088D9FFC(this, n) -> n + func_088D9FD8() (after func_088D2320(the object +0x618, ...)).
GT_FUNCTION(0x088D9FFCu, func_088D9FFC, Word, (Game &game, Ptr<Object_088D9FFC> self, Ptr<Object_088D2320_1> n)) {
    GT_FRAME(0x10u);
    (void)func_088D2320(game, self->f618, n);
    return n + func_088D9FD8(game);
}

// func_088DA030(this, base) -> base + func_088D9FD8() after func_088D2098(this->+0x618).
GT_FUNCTION(0x088DA030u, func_088DA030, Word, (Game &game, Ptr<Object_088DA030> self, Ptr<Object_088D2098_1> base)) {
    GT_FRAME(0x10u);
    func_088D2098(game, self->f618, base);
    return base + func_088D9FD8(game);
}

// func_088DA064(this): the virtual +0x44 of the object +0x5CC when set (tail call).
GT_FUNCTION(0x088DA064u, func_088DA064, Void, (Game &game, Ptr<Object_088DA064> self, u32 sized)) {
    const u32 object = self->f5CC;
    if (object == 0u) return;
    call_slot(game, object, 68u, {object, sized});
}

// func_088DA0AC(_, x): func_088E43C0(x) (tail call).
GT_FUNCTION(0x088DA0ACu, func_088DA0AC, Void, (Game &game, Ptr<Object_08865F04_2>, u32 mode)) {
    func_088E43C0(game, mode);
}

GT_FUNCTION(0x088DA0B4u, func_088DA0B4, Word, (Game &)) {
    return 1u;
}

// func_088DA0BC(this) -> whether the byte at +0x30 isn't 3.
GT_FUNCTION(0x088DA0BCu, func_088DA0BC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return u8_at(game, self + 0x30u) != 3u ? 1u : 0u;
}

// func_088DA14C(this): +0xA8 = +0xAC = 0.
GT_FUNCTION(0x088DA14Cu, func_088DA14C, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    self->fA8 = 0u;
    self->fAC = 0u;
}

GT_FUNCTION(0x088DA160u, func_088DA160, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->f5A4;
}

GT_FUNCTION(0x088DA168u, func_088DA168, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->f5A0;
}

// func_088DA170(this, i) -> the halfword i of the table at +0x138 when 0 <= i < func_088D9F80(this), else -1.
GT_FUNCTION(0x088DA170u, func_088DA170, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    if (i < 0) return 0xFFFFFFFFu;
    u32 count;
    {
        GT_FRAME(0x10u);
        count = func_088D9F80(game, self);
    }
    const u32 value = index << 1;
    if (i < static_cast<s32>(count)) return u16_at(game, word(game, self + 0x138u) + value);
    return 0xFFFFFFFFu;
}

// func_088DA1C8(this, id) -> the position of `id` in the u16 list at this->+0x138 (of the slot
// count's length), or -1 (also for a negative or out-of-range id).
GT_FUNCTION(0x088DA1C8u, func_088DA1C8, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto id = static_cast<s32>(value);
    s32 position = -1;
    if (id >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (id < count) {
            const Ptr<Object_088DA1C8_list> list = word(game, self + 0x138u);
            for (s32 k = 0; k < count; ++k) {
                if (u32(list[k].f0) == static_cast<u32>(id)) {
                    position = k;
                    break;
                }
            }
        }
    }
    return static_cast<u32>(position);
}

// Stores a 64-bit value (a2 low, a3 high) when it is greater than zero.
GT_FUNCTION(0x088DA260u, func_088DA260, Void, (Game &game, Ptr<Object_088DA260> self, u32, u32 low, s32 high)) {
    if (high > 0 || (high == 0 && low != 0u)) {
        self->fA0 = low;
        self->fA4 = static_cast<u32>(high);
    }
}

// Adds a2 * 1000 (64 bits; the high word also takes scale_high * 1000) to the pair answered by 0x088D9C70 (v0 / v1) and stores the sum at
// +0x30 / +0x34 of the object at a0 + 0x130. A negative scale_high first takes a2 and scale_high from the object: +0x640 through 0x088E4EC0 when set,
// else +0xA0 / +0xA4. Answers the callee's v0 / v1.
GT_FUNCTION(0x088DA2F4u, func_088DA2F4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32, u32 scale, u32 scale_high)) {
    u32 extra = scale_high;
    GT_FRAME(0x10u);
    if (static_cast<s32>(scale_high) < 0) {
        const Ptr<Object_088DE24C_2> held = self->f5E8.f28.f2C.f4;
        if (held != 0u) {
            extra = 0u;
            scale = func_088E4EC0(game);
        } else {
            scale = self->fA0;
            extra = self->fA4;
        }
    }
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    const u64 both = func_088D9C70(game, self);
    const u32 base_low = static_cast<u32>(both);
    const u32 base_high = static_cast<u32>(both >> 32);
    const u64 product = static_cast<u64>(scale) * 1000u;
    const u32 low = base_low + static_cast<u32>(product);
    const u32 carry = low < base_low ? 1u : 0u;
    const u32 high = carry + base_high + static_cast<u32>(product >> 32) + 1000u * extra;
    object->f30 = low;
    object->f34 = high;
    return static_cast<u32>(both);
}

// func_088DA424(this, i) -> func_088E85E8(&slot[i]) (no range check).
GT_FUNCTION(0x088DA424u, func_088DA424, Word, (Game &game, Ptr<Object_08865F04_2> owner, u32 index)) {
    GT_FRAME(0x10u);
    return func_088E85E8(game, address_of(owner->fC0->f0[index]));
}

// Forwarders: func_088DA458(this) -> func_088D60B4(this + 4); func_089CBFDC(this) -> String_assign(this
// + 0x10); func_08A02218(this): func_0896B0E4(this), then func_08A02110(this, 1).
GT_FUNCTION(0x088DA458u, func_088DA458, Word, (Game &game, Ptr<Object_08865F04_2> car)) {
    return func_088D60B4(game, address_of(car->f4[0u]));
}

GT_FUNCTION(0x088DA4B0u, func_088DA4B0, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return func_088FE2FC(game, word(game, self + 20u));
}

// func_088DA4C8(this, bit) -> bit `bit` of the byte +0xE of +0x130.
GT_FUNCTION(0x088DA4C8u, func_088DA4C8, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 bit_index)) {
    const u32 value = u8_at(game, word(game, self + 304u) + 14u);
    return (value >> (bit_index & 31u)) & 1u;
}

// func_088DA4DC(this, i) -> func_088E85C4(&slot[i]), or 9 out of range.
GT_FUNCTION(0x088DA4DCu, func_088DA4DC, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0) {
        s32 count;
        {
            GT_FRAME(0x10u);
            count = static_cast<s32>(func_088D9F80(game, self));
        }
        if (i < count) {
            return func_088E85C4(game, address_of(self->fC0->f0[i]));
        }
    }
    return 9u;
}

// func_088DA57C(object) -> tail jump to func_088D9BBC(object, 0, 0).
GT_FUNCTION(0x088DA57Cu, func_088DA57C, Void, (Game &game, Ptr<Object_08865F04_2> object)) {
    func_088D9BBC(game, object, 0u, 0u);
}

GT_FUNCTION(0x088DA588u, func_088DA588, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i < 0) return 0u;
    s32 count;
    {
        GT_FRAME(0x10u);
        count = static_cast<s32>(func_088D9F80(game, self));
    }
    if (i >= count) return 0u;
    const Ptr<Object_08865F04_2> object = word(game, self + 0x14Cu);
    if (object == 0u) return 0u;
    return func_088F8D58(game, object, value);
}

GT_FUNCTION(0x088DA660u, func_088DA660, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088F4A38> member = word(game, self + 340u);
    if (member == 0u) return 0u;
    return func_088F4A38(game, member);
}

GT_FUNCTION(0x088DA680u, func_088DA680, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088F4A38> member = word(game, self + 340u);
    if (member == 0u) return 0u;
    return func_088F4AAC(game, member);
}

GT_FUNCTION(0x088DA6A0u, func_088DA6A0, Word, (Game &)) {
    return 0u;
}

// When +0x134 holds an object, calls its vtable entry at +0x94 with the object, `first`, `second` and the low byte of `flag_word`.
GT_FUNCTION(0x088DA6A8u, func_088DA6A8, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 second, u32 flag_word)) {
    GT_FRAME(0x10u);
    const u32 flag = flag_word & 0xFFu;
    const Ptr<Object_0888B208> object = word(game, self + 0x134u);
    if (object != 0u) call_slot(game, object, 0x94u, {object, first, second, flag});
}

// func_088DA74C with other constants:
GT_FUNCTION(0x088DA6E0u, func_088DA6E0, Word, (Game &game, Ptr<Object_088DA6E0> self, u32 i)) {
    return func_088E8078(game, self->fC0 + i * 0x2F8u, 0u);
}

GT_FUNCTION(0x088DA704u, func_088DA704, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    func_088E8078(game, address_of(self->fC0->f0[i]), 1u);
}

// func_088DA704 with other constants:
GT_FUNCTION(0x088DA728u, func_088DA728, Word, (Game &game, Ptr<Object_088DA728> self, u32 i)) {
    return func_088E80C0(game, self->fC0 + i * 0x2F8u, 1u);
}

// func_088DA74C / func_088DA704(this, i) -> func_088E80C0 (entry, 0) / func_088E8078 (entry, 1) for entry
// i of the table at +0xC0.
GT_FUNCTION(0x088DA74Cu, func_088DA74C, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 i)) {
    func_088E80C0(game, address_of(self->fC0->f0[i]), 0u);
}

GT_FUNCTION(0x088DA770u, func_088DA770, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 second, Ptr<Object_08862C90> first)) {
    self->fC8.f28.f2C.f8.f0 = first;
    put(game, self + 280u, second);
}

GT_FUNCTION(0x088DA77Cu, func_088DA77C, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 second, Ptr<Object_08862C90> first)) {
    self->fC8.f28.f2C.f8.f4 = first;
    self->fC8.f28.f2C.f0 = second;
}

// The 0x2F8-byte slots at this->+0xC0:
// func_088DA788 / func_088DF13C(this, i) -> &slot[i] + 0x30 (two copies).
GT_FUNCTION(0x088DA788u, func_088DA788, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 slot_index)) {
    return (self->fC0 + slot_index * 0x2F8u) + 0x30u;
}

// Hands what func_088DA788 answers to func_088D06AC, with `keep` and the low byte of `flag_word`.
GT_FUNCTION(0x088DA7ACu, func_088DA7AC, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 first, u32 keep, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    Ptr<Object_0888C228_1> found = 0u;
    {
        GT_FRAME(0x10u);
        found = func_088DA788(game, self, first);
    }
    func_088D06AC(game, found, keep, flag);
}

GT_FUNCTION(0x088DA7E8u, func_088DA7E8, Word, (Game &game, Ptr<Object_088DA7E8> self)) {
    return func_088D1E14(game, self->f618);
}

// func_088DA7F0(this, i) -> &entry i (0x2F8 bytes, table at +0xC0) + 0x200.
GT_FUNCTION(0x088DA7F0u, func_088DA7F0, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 id)) {
    const u32 value = id * 0x2F8u;
    return self->fC0 + value + 0x200u;
}

// Field 0x4u of the object at +0x618.
GT_FUNCTION(0x088DA814u, func_088DA814, Word, (Game &game, Ptr<Object_088DA814> self)) {
    const Ptr<Object_088DA814_object> object = self->f618;
    return object->f4;
}

// func_088DA880(this) -> 1 + func_088FAE2C(func_088FE518(+0x14), 0) when func_088FE518(+0x14) holds, else 0.
GT_FUNCTION(0x088DA880u, func_088DA880, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088CEF14_4> object = word(game, self + 0x14u);
    if (object == 0u) return 0u;
    GT_FRAME(0x10u);
    if (func_088FE518(game, pointer_cast<Object_088FE518>(object)) == 0u) return 0u;
    const Ptr<Object_088FAE2C> found = func_088FE518(game, word(game, self + 0x14u));
    return func_088FAE2C(game, found, 0u) + 1u;
}

// func_088DA8DC(self, index): func_088E89CC hands back the 760-byte record at self->+0xC0 + 760*index, then the object
// func_088F8D58(self->+0x14C, index) is locked by func_088F8938, its first virtual slot is called with 0, and slot 0x1C is
// the tail call (0 as well).
GT_FUNCTION(0x088DA8DCu, func_088DA8DC, Word, (Game &game, Ptr<Object_088DA8DC> self, u32 index)) {
    GT_FRAME(0x10u);
    func_088E89CC(game, self->fC0 + index * 760u);
    const Ptr<Object_088F8938> object = func_088F8D58(game, self->f14C, index);
    func_088F8938(game, object);
    call_virtual(game, object, 0x10u, {object, 0u});
    frame.close();
    return call_address(game, object->f0->f1C, {object, 0u}).v0;
}

// func_088DAA40(this, i, x): func_088E8A24 on entry i of the 760-byte array +0xC0 with x (tail call).
GT_FUNCTION(0x088DAA40u, func_088DAA40, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index, u32 value)) {
    func_088E8A24(game, address_of(self->fC0->f0[index]), value);
}

GT_FUNCTION(0x088DAA84u, func_088DAA84, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return u8_at(game, self + 28u);
}

GT_FUNCTION(0x088DAA8Cu, func_088DAA8C, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return RaceParameter_racers_max(game, self + 0x4u);
}

GT_FUNCTION(0x088DAA94u, func_088DAA94, Word, (Game &game, Ptr<Object_088DAA94> self)) {
    return self->f5A8;
}

GT_FUNCTION(0x088DAA9Cu, func_088DAA9C, Word, (Game &game, Ptr<Object_088DAA9C> self)) {
    return self->f5AC;
}

// func_088DAAA4(this) -> func_088F8B18(the member +0x14C) (tail call), 0 without one.
GT_FUNCTION(0x088DAAA4u, func_088DAAA4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_08865F04_2> member = word(game, self + 332u);
    if (member == 0u) return 0u;
    return func_088F8B18(game, member);
}

GT_FUNCTION(0x088DAAC4u, func_088DAAC4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    const u32 high = object->f3C;
    return (object->f38 | high) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x088DAADCu, func_088DAADC, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    const u32 high = object->f44;
    return (object->f40 | high) != 0u ? 1u : 0u;
}

// func_088DAAF4(this) -> the 64-bit func_088D9C70(this) minus the start at +0x88 (0 when func_088DAA84
// fails or there is no start).
GT_FUNCTION(0x088DAAF4u, func_088DAAF4, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 low = 0u;
    u32 high = 0u;
    if (func_088DAA84(game, self) != 0u && (self->f88 | self->f8C) != 0u) {
        const u64 now = func_088D9C70(game, self);
        const u64 start = (static_cast<u64>(self->f8C) << 32) | self->f88;
        const u64 value = ((static_cast<u64>(static_cast<u32>(now >> 32)) << 32) | static_cast<u32>(now)) - start;
        low = static_cast<u32>(value);
        high = static_cast<u32>(value >> 32);
    }
    return pair(low, high);
}

// 0x088DAB68: 64-bit arithmetic over helper pairs. 0x088DAAF4 gives the operand; 0x08B6EE4C(x, 0, 0) decides the sign
// (v0 > 0 takes the operand, else x/2 with the low bit folded in through 0x08B6EE80 and 0x08B71328); then 0x08B71394
// with 0x40080000, 0x08B71720 with 0x40490000 and 0x08B6F1B8. v0/v1 = the last pair.
GT_FUNCTION(0x088DAB68u, func_088DAB68, Word, (Game &game, u32 a0_given)) {
    GT_FRAME(0x10u);
    GuestResult pair = call_address(game, 0x088DAAF4u, {a0_given});
    const u32 low = pair.v0;
    const u32 high = pair.v1;
    pair = call_address(game, 0x08B6EE4Cu, {low, high, 0u, 0u});
    const u32 folded = high << 31;
    u32 converted_low;
    u32 converted_high;
    if (static_cast<s32>(pair.v0) > 0) {
        pair = call_address(game, 0x08B6EE80u, {low, high});
        converted_low = pair.v0;
        converted_high = pair.v1;
    } else {
        const u32 half = (low >> 1) | folded;
        const u32 half_high = high >> 1;
        const u32 carry = low & 1u;
        pair = call_address(game, 0x08B6EE80u, {carry | half, half_high});
        pair = call_address(game, 0x08B71328u, {pair.v0, pair.v1, pair.v0, pair.v1});
        converted_low = pair.v0;
        converted_high = pair.v1;
    }
    pair = call_address(game, 0x08B71394u, {converted_low, converted_high, 0u, 0x40080000u});
    pair = call_address(game, 0x08B71720u, {pair.v0, pair.v1, 0u, 0x40490000u});
    pair = call_address(game, 0x08B6F1B8u, {pair.v0, pair.v1});
    const u32 result = pair.v0;
    high_word_before(game, pair.v1);
    return result;
}

GT_FUNCTION(0x088DACF8u, func_088DACF8, Word, (Game &game, Ptr<Object_088DACF8> self)) {
    return self->f3C;
}

GT_FUNCTION(0x088DAD00u, func_088DAD00, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> value)) {
    put(game, self + 60u, value);
}

// Field 0x14u of the object at +0x130.
GT_FUNCTION(0x088DAD08u, func_088DAD08, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> object = word(game, self + 0x130u);
    return object->f14;
}

GT_FUNCTION(0x088DAD94u, func_088DAD94, Word, (Game &game, Ptr<Object_088DAD94> self)) {
    return self->f44;
}

GT_FUNCTION(0x088DAD9Cu, func_088DAD9C, Void, (Game &game, Ptr<Object_088DAD9C> self, u32 value)) {
    self->f44 = value;
}

GT_FUNCTION(0x088DADA4u, func_088DADA4, Word, (Game &game, Ptr<Object_088DADA4> self)) {
    return self->f40;
}

GT_FUNCTION(0x088DADACu, func_088DADAC, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1> value)) {
    put(game, self + 64u, value);
}

// func_088DAE00(this, raw) -> a time in milliseconds: in mode 1 (race_parameter::complete_type on +0x4) minutes
// (race_parameter::race_limit_minute) * 60000 less func_088DAAF4, floored at 0; otherwise -1 for raw, else func_088DADB4 *
// 1000 (-1 when that overflows negative).
GT_FUNCTION(0x088DAE00u, func_088DAE00, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 raw_word)) {
    const u32 raw = raw_word & 0xFFu;
    GT_FRAME(0x10u);
    u32 result;
    if (RaceParameter_complete_type(game, self + 0x4u) == 1u) {
        const u32 minutes = RaceParameter_race_limit_minute(game, self + 0x4u);
        const u32 used = static_cast<u32>(func_088DAAF4(game, self));
        result = minutes * 60000u - used;
        if (static_cast<s32>(result) < 0) result = 0u;
    } else if (raw != 0u) {
        result = 0xFFFFFFFFu;
    } else {
        result = func_088DADB4(game, self) * 1000u;
        if (static_cast<s32>(result) < 0) result = 0xFFFFFFFFu;
    }
    return result;
}

GT_FUNCTION(0x088DAF70u, func_088DAF70, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_08865F04_2> value)) {
    put(game, self + 332u, value);
}

GT_FUNCTION(0x088DAF78u, func_088DAF78, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088DAF78_1> value)) {
    self->f5D4 = value;
}

GT_FUNCTION(0x088DAF80u, func_088DAF80, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0887ACD0_1> value)) {
    self->f5D0 = value;
}

GT_FUNCTION(0x088DAF88u, func_088DAF88, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return self->f5D0;
}

// func_088DAFBC(this, x): +0x134 = x; the virtual +0x8 of x (x, this) when x is set (tail call).
GT_FUNCTION(0x088DAFBCu, func_088DAFBC, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0888B208> x)) {
    put(game, self + 308u, x);
    if (x == 0u) return;
    call_slot(game, x, 8u, {x, self});
}

// Forwards to virtual +0x58 of the object at a1+0x134, if there is one.
GT_FUNCTION(0x088DAFECu, func_088DAFEC, Word, (Game &game, u32 self, Ptr<Object_088DAFEC_1> argument_value)) {
    const Ptr<Object_088DAFEC_object> object = argument_value->f134;
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_088DAFEC_table> table = object->f0;
    const u32 target = table->f58;
    low_word_before(game, table);
    return call_address(game, target, {object, argument_value + 0x4u, self}).v0;
}

// 0x088A5E5C: nine calls func_0892C4B8(a1, (*self)->+0x4C0, i, i + 0x64, -1), then a tail call on *self.
// 0x088DB018: a 64-bit difference: (a record's pair at +0x40/+0x44 of *(self+0x130)) - func_088D9C70(); v0:v1 = (-1,-1) for a
// zero pair, (low, high) when the high word is not negative, otherwise (0, 0).
GT_FUNCTION(0x088DB018u, func_088DB018, DoubleWord, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DC180> record = word(game, self + 0x130u);
    const u32 low = record->f40;
    const u32 high = record->f44;
    u32 result_low = 0xFFFFFFFFu;
    u32 result_high = 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    if ((low | high) != 0u) {
        const u64 now = func_088D9C70(game, self);
        const u32 difference_low = low - static_cast<u32>(now);
        const u32 borrow = low < difference_low ? 1u : 0u;
        const u32 difference_high = high - static_cast<u32>(now >> 32) - borrow;
        if (static_cast<s32>(difference_high) >= 0) {
            result_low = difference_low;
            result_high = difference_high;
        } else {
            result_low = 0u;
            result_high = 0u;
        }
    }
    return pair(result_low, result_high);
}

// func_088DB0AC(self, index): when self->+0x134 (an object) is set and the signed byte self->+(0x78 + index) is not -1,
// the object's virtual slot 0x44 runs with (object, self + 4, &index as a halfword, 1) and that byte becomes -1.
GT_FUNCTION(0x088DB0ACu, func_088DB0AC, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const Ptr<Object_0888B208> object = word(game, self + 0x134u);
    if (object == 0u) return;
    GT_FRAME(0x20u);
    const Ptr<u8> slot = address_of(self->f77[index + 1u]);
    const u32 answer = static_cast<u32>(static_cast<s32>(static_cast<s8>(*slot)));
    put16(game, frame.at(0u), index);
    if (answer == 0xFFFFFFFFu) return;
    const Ptr<Object_088DB0AC_table> table = object->f0;
    const u32 value = table->f44;
    call_address(game, value, {object, self + 4u, frame.at(0u), 1u});
    *slot = 0xFFu;
}

// func_088DB118(self, key) -> the index of key among the first func_088D9F80(self) signed halfwords at self->+0x140, or -1
// (also when key is negative or not below that count).
GT_FUNCTION(0x088DB118u, func_088DB118, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 key)) {
    if (signed_of(key) < 0) return 0xFFFFFFFFu;
    GT_FRAME(0x10u);
    const s32 count = signed_of(func_088D9F80(game, self));
    if (!(signed_of(key) < count)) return 0xFFFFFFFFu;
    const Ptr<u16> keys = word(game, self + 0x140u);
    for (s32 index = 0; index < count; ++index) {
        if (static_cast<u32>(static_cast<s32>(static_cast<s16>((keys[index])))) == key) {
            return static_cast<u32>(index);
        }
    }
    return 0xFFFFFFFFu;
}

// The halfword at (this->+0x140 + 2 * index) when index < func_088D9F80(this) (signed), else -1; index < 0 gives -1.
GT_FUNCTION(0x088DB1B0u, func_088DB1B0, Word, (Game &game, Ptr<Object_08865F04_2> self, s32 index)) {
    if (index < 0) {
        return 0xFFFFFFFFu;
    }
    GT_FRAME(0x10u);
    const s32 count = static_cast<s32>(func_088D9F80(game, self));
    u32 result = 0xFFFFFFFFu;
    if (index < count) {
        const Ptr<u16> at = word(game, self + 0x140u) + static_cast<u32>(index) * 2u;
        result = static_cast<u32>(s16(*at));
    }
    return result;
}

// func_088DB2C8(this, i) -> func_088D1F88(this->+0x618, i).
GT_FUNCTION(0x088DB2C8u, func_088DB2C8, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    GT_FRAME(0x10u);
    return func_088D1F88(game, pointer_cast<Object_088D1F88>(self->f5E8.f28.f8), value);
}

GT_FUNCTION(0x088DB348u, func_088DB348, Void, (Game &game, Ptr<Object_08865F04_2> self, s32 idx, u32 flag_word)) {
    const u32 flag = flag_word & 0xFFu;
    if (idx < 0) return;
    s32 limit = 0;
    {
        GT_FRAME(0x10u);
        limit = static_cast<s32>(func_088D9F80(game, self));
    }
    if (idx >= limit) {
        return;
    }
    const u32 scaled = (static_cast<u32>(idx) * 95u) << 3;
    func_088E7F48(game, self->fC0 + scaled, flag);
}

GT_FUNCTION(0x088DB4A8u, func_088DB4A8, Void, (Game &game, Ptr<Object_08865F04_2> self, u32 argument_value)) {
    GT_FRAME(0x10u);
    const Ptr<Object_088DE24C_2> listener = self->f5E8.f28.f2C.f4;
    if (listener != 0u && func_088E50F4(game, pointer_cast<u32>(listener)) != 0u) {
        const Ptr<Object_088DC180> owner = word(game, self + 0x130u);
        owner->f1A = argument_value;
    }
}

// func_088DB4F8(this): this->+0x90 = func_08B1C490() (64 bits).
GT_FUNCTION(0x088DB4F8u, func_088DB4F8, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    const u64 value = func_08B1C490(game);
    self->f90 = static_cast<u32>(value);
    self->f94 = static_cast<u32>(value >> 32);
}

// ---- 0x088DB524: v0 = 0x088D9E58(this) != 0 && this->+0x5B8 == 0 && this->+0x25 == 0 (beql sets v1 = 1
// only on the zero byte). ----
GT_FUNCTION(0x088DB524u, func_088DB524, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    u32 result = 0u;
    if (func_088D9E58(game, self) != 0u
        && self->f5B8 == 0u
        && u8_at(game, self + 0x25u) == 0u) {
        result = 1u;
    }
    return result;
}

// func_088DB56C(this, a, b) -> func_088FAB84(found, a, b) for found = func_088FE518(+0x14), 0 without.
GT_FUNCTION(0x088DB56Cu, func_088DB56C, Word, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088D2D10_1> a, Ptr<Vector3> b)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08898918_1> found = func_088FE518(game, word(game, self + 0x14u));
    return found != 0u ? func_088FAB84(game, found, a, b) : 0u;
}

GT_FUNCTION(0x088DB5C4u, func_088DB5C4, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    return func_088FE518(game, word(game, self + 20u));
}

GT_FUNCTION(0x088DB5CCu, func_088DB5CC, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_088DB5CC_1> value)) {
    self->f5CC = value;
}

// func_088DB5D4(this, i) -> 1 when slot i is in range, holds something (+0xC), is of type 1 (+4)
// and func_088E85E8(slot) holds; else 0.
GT_FUNCTION(0x088DB5D4u, func_088DB5D4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    u32 result = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) {
            const Ptr<Object_088E7E94> slot_at = address_of(self->fC0->f0[i]);
            if (slot_at->fC != 0u && slot_at->f4 == 1u)
                result = func_088E85E8(game, slot_at) != 0u ? 1u : 0u;
        }
    }
    return result;
}

// Entry lookups by index (0 <= i < func_088D9F80(this)): func_088DB67C -> func_088E8474(entry i, 760
// bytes, of +0xC0); func_088DA588 -> func_088F8D58(the object at +0x14C, i). 0 otherwise.
GT_FUNCTION(0x088DB67Cu, func_088DB67C, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 index)) {
    const auto i = static_cast<s32>(index);
    if (i < 0) return 0u;
    GT_FRAME(0x10u);
    const auto count = static_cast<s32>(func_088D9F80(game, self));
    if (i >= count) return 0u;
    return func_088E8474(game, address_of(self->fC0->f0[index]));
}

// func_088DB6E4(this, i) -> func_088E7F14(&slot[i]), or -1 when i is out of range.
GT_FUNCTION(0x088DB6E4u, func_088DB6E4, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    if (i >= 0) {
        s32 count;
        {
            GT_FRAME(0x10u);
            count = static_cast<s32>(func_088D9F80(game, self));
        }
        if (i < count) {
            return func_088E7F14(game, address_of(self->fC0->f0[i]));
        }
    }
    return 0xFFFFFFFFu;
}

// func_088DB758(this, i) -> &slot[i] + 0x2E8 after linking it to (i, this, this->+0x5CC); 0 out of range.
GT_FUNCTION(0x088DB758u, func_088DB758, Word, (Game &game, Ptr<Object_08865F04_2> self, u32 value)) {
    const auto i = static_cast<s32>(value);
    Ptr<Object_088E70B0> link = 0u;
    if (i >= 0) {
        GT_FRAME(0x10u);
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (i < count) {
            link = address_of(self->fC0->f0[i].f2E8);
            (void)func_088E70B0(game, link, static_cast<u32>(i), self, self->f5CC);
        }
    }
    return link;
}

GT_FUNCTION(0x088DB7D8u, func_088DB7D8, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    const Ptr<Object_088DAF78_1> member = self->f5D4;
    if (member == 0u) return 0u;
    return func_088F9C78(game, member);
}

GT_FUNCTION(0x088DB7F8u, func_088DB7F8, Void, (Game &game, Ptr<Object_088DB7F8> self, u32 value)) {
    self->f58C = value;
}

GT_FUNCTION(0x088DB800u, func_088DB800, Word, (Game &game, Ptr<Object_088DB800> self)) {
    return self->f58C;
}

GT_FUNCTION(0x088DB808u, func_088DB808, Word, (Game &game, Ptr<Object_088DB808> self)) {
    return self->f590;
}

// func_088DB8DC(this): for each entry i of the func_088D9F80(this) 760-byte entries of the array +0xC0 for which func_088E85E8(entry) is
// non-zero: the virtual +0x38 of the object +0x148 with (object, i).
GT_FUNCTION(0x088DB8DCu, func_088DB8DC, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x10u);
    for (s32 i = 0;; ++i) {
        const auto count = static_cast<s32>(func_088D9F80(game, self));
        if (!(i < count)) return;
        const Ptr<Object_088E7E94> entry = address_of(self->fC0->f0[i]);
        if (func_088E85E8(game, entry) != 0u) {
            const Ptr<Object_08891080_2> object = word(game, self + 328u);
            call_pointer(game, object->f0->f38, {object, static_cast<u32>(i)});
        }
    }
}

// func_088DBB10(this, u64 now): every listed slot (indices: u16 at +0x138, count func_088DA160) whose
// timer byte (+0x78 + index) is set and expires — +0x88 (64-bit) + byte x 1000 — before now is cleared
// (-1) and collected; the collected indices go to the owner's (+0x134) virtual +0x44(this + 4, list, n).
GT_FUNCTION(0x088DBB10u, func_088DBB10, Void, (Game &game, Ptr<Object_08865F04_2> self, Ptr<Object_0889867C_1>, u32 now_low, u32 now_high)) {
    const u64 now = (static_cast<u64>(now_high) << 32) | now_low;
    const Ptr<Object_0888B208> owner = word(game, self + 308u);
    if (owner == 0u) return;
    GT_FRAME(0x40u);
    u32 collected = 0u;
    for (s32 i = 0; i < static_cast<s32>(func_088DA160(game, self)); ++i) {
        const u32 index = u16_at(game, word(game, self + 312u) + static_cast<u32>(i) * 2u);
        const Ptr<s8> timer = index + self + 120u;
        const auto delay = s32(*timer);
        if (delay == -1) continue;
        const u64 start = (static_cast<u64>(self->f8C) << 32) | self->f88;
        const u64 expiry = start + static_cast<u64>(static_cast<s64>(delay) * 1000);
        if (expiry < now) {
            *timer = 0xFFu;
            put16(game, frame.at(collected * 2u), static_cast<u16>(index));
            ++collected;
        }
    }
    if (static_cast<s32>(collected) > 0)
        (void)call_slot(game, owner, 68u, {owner, self + 4u, frame.at(0u), collected});
}

// Two passes over the entries of `self`; the first classifies them into a byte array on the frame,
// the second gives each marked entry a slot in the table at this + 0x130.
GT_FUNCTION(0x088DBC40u, func_088DBC40, Void, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x40u);
    const u32 count_first = func_088D9F80(game, self);
    const u32 limit = func_088DAA8C(game, self);
    if (!(static_cast<s32>(limit) < static_cast<s32>(count_first))) return;
    u32 index = 0u;
    u32 stride = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(index) < static_cast<s32>(count))) break;
        put8(game, frame.at(index), 0u);
        const u32 kind = func_088E4754(game, self->f5E8.f28.f2C.f4, index);
        if (kind == 2u) {
            func_088DB3CC(game, self, index);
        } else if (kind == 3u) {
            const u64 result = func_088E472C(game, self->f5E8.f28.f2C.f4, index);
            const u32 low = static_cast<u32>(result);
            const u32 high = static_cast<u32>(result >> 32);
            self->f58[index].f0 = low;
            self->f58[index].f4 = high;
            if (low != 0xFFFFFFFFu || high != 0xFFFFFFFFu) {
                const Ptr<Object_088E7E94> entry = self->fC0 + stride;
                const u32 value = func_088E4744(game, self->f5E8.f28.f2C.f4, index);
                func_088E7EBC(game, entry, value);
            }
        } else if (kind == 1u) {
            put8(game, frame.at(index), kind);
        }
        ++index;
        stride += 0x2F8u;
    }
    const u32 slots = func_088DAA8C(game, self);
    const u64 pair = func_088D9C70(game, self);
    u32 j = 0u;
    stride = 0u;
    for (;;) {
        const u32 count = func_088D9F80(game, self);
        if (!(static_cast<s32>(j) < static_cast<s32>(count))) break;
        if (u8_at(game, frame.at(j)) != 0u) {
            const u32 found = func_088E7F14(game, self->fC0 + stride);
            u32 low = static_cast<u32>(pair);
            u32 high = static_cast<u32>(pair >> 32);
            u32 slot_arg = found;
            if (found == 0xFFFFFFFFu) {
                low = 0xFFFFFFFFu;
                high = 0xFFFFFFFFu;
                slot_arg = 0xFFFFFFFFu;
                if (static_cast<s32>(slots) > 0) {
                    const Ptr<Object_088DC180> table = word(game, self + 0x130u);
                    for (u32 k = 0; k != slots; ++k) {
                        if (static_cast<std::int8_t>(table->f50[k]) == -1) {
                            table->f50[k] = j;
                            low = static_cast<u32>(pair);
                            high = static_cast<u32>(pair >> 32);
                            slot_arg = k;
                            break;
                        }
                    }
                }
            }
            func_088E5234(game, self->f5E8.f28.f2C.f4, j, slot_arg, 0u, low, high);
            self->f58[j].f0 = low;
            self->f58[j].f4 = high;
        }
        ++j;
        stride += 0x2F8u;
    }
}

} // namespace gt::game
