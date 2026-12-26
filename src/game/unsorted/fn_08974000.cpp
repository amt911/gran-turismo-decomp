// Functions from 08974000 on, in address order.
#include "gt/functions/0897.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08974124u, func_08974124, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBA718u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08974134u, func_08974134, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBA718u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08974144u, func_08974144, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBA718u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089742A4u, func_089742A4, Word, (Game &game)) {
    return word(game, 0x08CF3FB8u);
}

GT_FUNCTION(0x089742B0u, func_089742B0, Word, (Game &game)) {
    return func_089742A4(game);
}

GT_FUNCTION(0x089742B8u, func_089742B8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF3FB8u, answer);
    return result;
}

GT_FUNCTION(0x089742DCu, func_089742DC, Word, (Game &game)) {
    put(game, 0x08CF3FB8u, 0u);
    return ((0x08CF3FB8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089742E8u, func_089742E8, Word, (Game &game, u32 self)) {
    u32 result;
    {
        Frame frame(game, 0x10u);
        result = func_08A105B8(game, self);
    }
    put(game, self + 0xB4u, 0u);
    return result;
}

// func_08965DA0 with other constants:
GT_FUNCTION(0x08974310u, func_08974310, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

GT_FUNCTION(0x0897434Cu, func_0897434C, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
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

// Module start (1, 0xFFFF): registers the class and its methods by name.
GT_FUNCTION(0x08974388u, func_08974388, Word, (Game &game, u32 initialise, u32 priority)) {
    const Frame frame(game, 0x50u);
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08A92114(game, 0x08CF3FA4u, 0x08CA2CACu, 0xB8u, 0x089742B8u, 0x0897596Cu, 0x089742DCu);
    func_0897D534(game, 0x08CF3F94u, 0x08CA2CACu, 0x089752F4u, 0x089752B0u);
    u32 first = word(game, 0x08C8BD44u);
    u32 second = word(game, 0x08C8BD44u + 0x4u);
    put(game, frame.at(0x20u), first);
    put(game, frame.at(0x24u), second);
    func_08BEC8CC(game, 0x08CF4000u, 0x08CA2CC0u, frame.at(0x20u));
    first = word(game, 0x08C8BD3Cu);
    second = word(game, 0x08C8BD3Cu + 0x4u);
    put(game, frame.at(0x18u), first);
    put(game, frame.at(0x1Cu), second);
    func_08BEC8CC(game, 0x08CF3FF0u, 0x08CA2CCCu, frame.at(0x18u));
    first = word(game, 0x08C8BD34u);
    second = word(game, 0x08C8BD34u + 0x4u);
    put(game, frame.at(0x10u), first);
    put(game, frame.at(0x14u), second);
    func_08BEC8CC(game, 0x08CF3FE0u, 0x08CA2CD8u, frame.at(0x10u));
    func_0897D534(game, 0x08CF3F84u, 0x08CA2CE0u, 0x08975250u, 0x0897520Cu);
    first = word(game, 0x08C8BD2Cu);
    second = word(game, 0x08C8BD2Cu + 0x4u);
    put(game, frame.at(0x8u), first);
    put(game, frame.at(0xCu), second);
    func_08BEC904(game, 0x08CF3FD0u, 0x08CA2CC0u, frame.at(0x8u));
    first = word(game, 0x08C8BD24u);
    second = word(game, 0x08C8BD24u + 0x4u);
    put(game, frame.at(0u), first);
    put(game, frame.at(0x4u), second);
    return func_08BEC904(game, 0x08CF3FC0u, 0x08CA2CCCu, frame.at(0u));
}

// Builds a temporary resource from the object at +0x78, and stores one of its values at +0xB4.
GT_FUNCTION(0x08974558u, func_08974558, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x40u);
    func_08A0FEC8(game, self, a1);
    func_08A5D438(game, frame.at(0x4u));
    const u32 object = func_08A0F8C8(game, self);
    const u32 table = word(game, object);
    const u32 made = call_pointer(game, word(game, table + 0x24u), {object}).v0;
    func_08A76724(game, frame.at(0x8u), self + 0x78u);
    func_08A7DA34(game, frame.at(0x0u), made, frame.at(0x4u), frame.at(0x8u));
    gt_core_holder_destroy(game, frame.at(0x0u));
    func_08A75A88(game, frame.at(0x8u));
    const u32 result = word(game, frame.at(0x4u));
    if (result != 0u) {
        const u32 resultTable = word(game, result);
        put(game, self + 0xB4u, call_pointer(game, word(game, resultTable + 0x24u), {result}).v0);
    }
    gt_core_holder_destroy(game, frame.at(0x4u));
}

GT_FUNCTION(0x08974788u, func_08974788, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xA8u) + a1 * 48u + 0x20u;
}

GT_FUNCTION(0x089747A4u, func_089747A4, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, a0 + 0xA8u) + a1 * 48u + 0x28u;
}

GT_FUNCTION(0x089747C0u, func_089747C0, Word, (Game &game, u32 self, u32 slot)) {
    u32 result = 0u;
    result = 0u;
    Frame frame(game, 0x10u);
    const u32 obj = word(game, slot);
    if (obj != 0u) {
        const u32 r = func_089742B0(game);
        if ((result = gt_game_isInstanceOf(game, obj, r)) != 0u) {
            gt_core_holder_reset(game, self, word(game, slot));
            return 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x0897482Cu, func_0897482C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089742B0(game);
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

GT_FUNCTION(0x089748D8u, func_089748D8, Void, (Game &game, u32 out, u32 source)) {
    func_089D8A60(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0897482C(game, out, source);
}

GT_FUNCTION(0x08974918u, func_08974918, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_089D8A60(game, self, 0x08CF6ED8u);
    }
    return func_0897482C(game, self, argument_value);
}

GT_FUNCTION(0x08974958u, func_08974958, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A70(game, a0, a1);
}

GT_FUNCTION(0x08974960u, func_08974960, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A70(game, a0, a1);
}

GT_FUNCTION(0x08974968u, func_08974968, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A60(game, a0, a1);
}

GT_FUNCTION(0x08974970u, func_08974970, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089D8A60(game, a0, a1);
}

// Passes element a1 (48 bytes) of the array at +0xA8 to 08BECA44; nothing for a negative index.
GT_FUNCTION(0x08974978u, func_08974978, Word, (Game &game, u32 self, u32 index)) {
    const u32 offset = index * 48u;
    if (static_cast<s32>(index) < 0) return self;
    return func_08BECA44(game, self + 0xA8u, word(game, self + 0xA8u) + offset);
}

// func_08974A14(self): nothing (v0 = 0) when the object o = self[0xB4] is null or func_089DA5C0(self, sp) answers 0. Otherwise the pair a = *func_089749A4(self) (two floats) scaled by 1.0f - sp[0] (func_08B4A560(sp + 0x2C; f12) on sp[0x2C] / sp[0x30]) and b = *func_08974718(self) scaled by sp[0] (func_08B4A560(sp + 0x24; f12)) are added into sp[0x34] / sp[0x38] with func_08B4AC0C(sp + 0x34, sp + 0x34, sp + 0x24). By self[0x7C] (v0 = 2 when it is none of 0, 1, 2): 0 calls the virtual slot 0x3C of o's table as slot(o, func_08A0F8C8(self), sp + 0x34); 1 gets the pair p = slot 0x38(sp + 0x14, o, func_08A0F8C8(self)), adds the sum with func_08B4AC0C(sp + 0x1C, sp + 0x1C, sp + 0x34) (p copied to sp[0x1C] / sp[0x20] first) and calls slot 0x3C(o, func_08A0F8C8(self), sp + 0x1C); 2 does the same with the buffers sp + 4 / sp + 0xC and func_08B4AC54 (a difference) instead of func_08B4AC0C.
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand and by an independent read-only review, branch targets and delay slots included): `if (object == 0u) return;`; `if (call_set(rt, ctx, 0x089DA5C0u, {self, frame.at(0u)}) == 0u) return;`; `if (kind == 1u || kind == 2u) {`; `const u32 buffer = frame.at(plus ? 0x1Cu : 0xCu);`; `const u32 scratch = frame.at(plus ? 0x14u : 4u);`; `(void)call_set(rt, ctx, plus ? 0x08B4AC0Cu : 0x08B4AC54u, {buffer, buffer, sum});`; `if (kind != 0u) return;`.
GT_FUNCTION(0x08974A14u, func_08974A14, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x60u);
    const u32 object = word(game, self + 0xB4u);
    if (object == 0u) return object;
    if ((result = func_089DA5C0(game, self, frame.at(0u))) == 0u) return result;
    const u32 sum = frame.at(0x34u);
    const u32 first = func_089749A4(game, self);
    put(game, frame.at(0x2Cu), word(game, first));
    const float rest = 1.0f - float_at(game, frame.at(0u));
    put(game, frame.at(0x30u), word(game, first + 4u));
    func_08B4A560(game, frame.at(0x2Cu), rest);
    const u32 second = func_08974718(game, self);
    put(game, frame.at(0x24u), word(game, second));
    const float share = float_at(game, frame.at(0u));
    put(game, frame.at(0x28u), word(game, second + 4u));
    func_08B4A560(game, frame.at(0x24u), share);
    put(game, frame.at(0x34u), word(game, frame.at(0x2Cu)));
    put(game, frame.at(0x38u), word(game, frame.at(0x30u)));
    func_08B4AC0C(game, sum, sum, frame.at(0x24u));
    const u32 kind = word(game, self + 0x7Cu);
    if (kind == 1u || kind == 2u) {
        const bool plus = kind == 1u;
        const u32 buffer = frame.at(plus ? 0x1Cu : 0xCu);
        const u32 scratch = frame.at(plus ? 0x14u : 4u);
        const u32 current = word(game, self + 0xB4u);
        const u32 setter = word(game, word(game, current) + 0x3Cu);
        const u32 slot = func_08A0F8C8(game, self);
        const u32 o = word(game, self + 0xB4u);
        const u32 getter = word(game, word(game, o) + 0x38u);
        const u32 id = func_08A0F8C8(game, self);
        call_address(game, getter, {scratch, o, id});
        put(game, buffer, word(game, scratch));
        put(game, buffer + 4u, word(game, scratch + 4u));
        call_address(game, plus ? 0x08B4AC0Cu : 0x08B4AC54u, {buffer, buffer, sum});
        return call_address(game, setter, {o, slot, buffer}).v0;
    }
    if (kind != 0u) return 2u;
    const u32 o = word(game, self + 0xB4u);
    const u32 setter = word(game, word(game, o) + 0x3Cu);
    const u32 slot = func_08A0F8C8(game, self);
    return call_address(game, setter, {o, slot, sum}).v0;
}

// func_08974D24(out, a, mode, value): the pair of the object func_089748D8 gives for a (func_089747A4(object,
// 0)) — read into out as a func_08BE90D8 value (mode 0) or set from value (func_08BE9098, func_08974698;
// mode 1).
GT_FUNCTION(0x08974D24u, func_08974D24, Void, (Game &game, u32 out, u32 a, u32 mode, u32 value)) {
    Frame frame(game, 0x30u);
    if (mode == 0u) {
        (void)func_089748D8(game, frame.at(4u), a);
        const u32 object = word(game, frame.at(4u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 pair = func_089747A4(game, object, 0u);
        put(game, frame.at(12u), word(game, pair));
        put(game, frame.at(16u), word(game, pair + 4u));
        (void)func_08BE90D8(game, frame.at(8u), frame.at(12u));
        if (out != frame.at(8u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(8u)));
        (void)gt_core_holder_destroy(game, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(4u));
    } else if (mode == 1u) {
        (void)func_08BE9098(game, frame.at(20u), value);
        (void)func_089748D8(game, frame.at(0u), a);
        const u32 object = word(game, frame.at(0u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)func_08974698(game, object, frame.at(20u));
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// Vtable store, a second vtable store at +0x38, a call with the two members at +0xA8/+0xAC and the frame,
// a call with the member at +0xA8 if it is not null, then a call with this.
GT_FUNCTION(0x08974F00u, func_08974F00, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 frame_base = frame.at(0u);
    const u32 a0 = word(game, self + 0xA8u);
    const u32 a1 = word(game, self + 0xACu);
    put(game, self, 0x08CCCF88u);
    put(game, self + 0x38u, 0x08CCD174u);
    func_08BE5BC0(game, a0, a1, frame_base);
    const u32 member = word(game, self + 0xA8u);
    if (member != 0u) gt_libc_free(game, member);
    return func_089D8D30(game, self);
}

// func_0896BA28 with other constants:
GT_FUNCTION(0x089751ACu, func_089751AC, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76A68u + 0x8u);
    func_08BE9B60(game, 0x08D76A68u, argument_value);
}

GT_FUNCTION(0x089751BCu, func_089751BC, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76A80u + 0x8u);
    func_08BE9B60(game, 0x08D76A80u, argument_value);
}

GT_FUNCTION(0x0897520Cu, func_0897520C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BECDA4(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x08975250u, func_08975250, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BECDA4(game);
    }
    func_08975088(game, object);
}

GT_FUNCTION(0x08975270u, func_08975270, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 record;
    {
        Frame frame(game, 0x10u);
        record = func_08BECE24(game);
    }
    result = record;
    if (word(game, record + 0x14u) == 0u) return func_089D8EB8(game, self);
    return result;
}

GT_FUNCTION(0x089752B0u, func_089752B0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BECE24(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

GT_FUNCTION(0x089752F4u, func_089752F4, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BECE24(game);
    }
    func_08974F64(game, object);
}

// Members assigned from another object's (+0xA8): func_0897557C (func_08BECF40), func_089A1934
// (func_08BF4CF0), func_089F951C (func_08C0CECC).
GT_FUNCTION(0x0897557Cu, func_0897557C, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089D8974(game, self, other);
    }
    if (other == 0u || self + 0xA8u == other + 0xA8u) return other + 0xA8u;
    return func_08BECF40(game, self + 0xA8u, other + 0xA8u);
}

// Like func_089756C0 for the pair at +0x20, with the neighbour types swapped.
GT_FUNCTION(0x089755D8u, func_089755D8, Word, (Game &game, u32 self, s32 index, u32 source)) {
    u32 result = 0u;
    const u32 offset = static_cast<u32>(index) * 0x30u;
    const u32 entry = word(game, self + 0xA8u) + offset;
    put(game, entry + 0x20u, word(game, source));
    put(game, entry + 0x24u, word(game, source + 4u));
    const s32 following = static_cast<s32>(static_cast<u32>(index) + 1u);
    u32 base = word(game, self + 0xA8u);
    const u32 type = word(game, offset + base + 8u);
    --index;
    if (type == 0u && index >= 0) {
        const u32 previous = base + static_cast<u32>(index) * 0x30u;
        if (word(game, previous + 8u) == 1u) {
            put(game, previous + 0x20u, word(game, source));
            put(game, previous + 0x24u, word(game, source + 4u));
        }
    }
    base = word(game, self + 0xA8u);
    result = offset + base;
    if (word(game, offset + base + 8u) != 1u) return result;
    const u32 end = word(game, self + 0xACu);
    const u32 next = base + static_cast<u32>(following) * 0x30u;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - base) >> 4) * 0xAAAAAAABu);
    result = 0xAAAAAAABu;
    if (following < count) {
        const u32 next_type = word(game, next + 8u);
        result = next_type;
        if (next_type == 0u) {
            put(game, next + 0x20u, word(game, source));
            put(game, next + 0x24u, word(game, source + 4u));
        }
    }
    return result;
}

// Stores a pair in entry `index` (0x30 bytes) and mirrors it to linked neighbours of another type.
GT_FUNCTION(0x089756C0u, func_089756C0, Word, (Game &game, u32 self, s32 index, u32 source)) {
    const u32 offset = static_cast<u32>(index) * 0x30u;
    const u32 entry = word(game, self + 0xA8u) + offset;
    put(game, entry + 0x28u, word(game, source));
    put(game, entry + 0x2Cu, word(game, source + 4u));
    const s32 following = static_cast<s32>(static_cast<u32>(index) + 1u);
    u32 base = word(game, self + 0xA8u);
    const u32 type = word(game, offset + base + 8u);
    --index;
    if (type == 1u && index >= 0) {
        const u32 previous = base + static_cast<u32>(index) * 0x30u;
        if (word(game, previous + 8u) == 0u) {
            put(game, previous + 0x28u, word(game, source));
            put(game, previous + 0x2Cu, word(game, source + 4u));
        }
    }
    base = word(game, self + 0xA8u);
    if (word(game, offset + base + 8u) != 0u) {
        return offset + base;
    }
    const u32 end = word(game, self + 0xACu);
    const u32 next = base + static_cast<u32>(following) * 0x30u;
    const s32 count = static_cast<s32>(static_cast<u32>(static_cast<s32>(end - base) >> 4) * 0xAAAAAAABu);
    if (following < count && word(game, next + 8u) == 1u) {
        put(game, next + 0x28u, word(game, source));
        put(game, next + 0x2Cu, word(game, source + 4u));
    }
    return 1u;
}

// func_08975A54 with other constants:
GT_FUNCTION(0x08975978u, func_08975978, Word, (Game &game, u32 owner)) {
    Frame frame(game, 0x60u);
    const u32 scratch = frame.at(0x4u);
    const u32 sub = owner + 0xA8u;
    func_089D8E2C(game, owner);
    put(game, owner, 0x08CCCF88u);
    put(game, owner + 0x38u, 0x08CCD174u);
    put(game, sub, 0u);
    put(game, sub + 0x4u, 0u);
    put(game, sub + 0x8u, 0u);
    const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0u));
    put(game, sub, block);
    put(game, sub + 0x4u, block);
    put(game, sub + 0x8u, block);
    func_089D76A8(game, scratch);
    put(game, frame.at(0x4u), 0x08CCDE00u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), 0u);
    func_08BE6674(game, block, 0u, scratch);
    put(game, frame.at(0x4u), 0x08CCDE00u);
    func_089D6684(game, scratch);
    const u32 value = word(game, sub);
    put(game, sub + 0x4u, value);
    put(game, owner + 0xB4u, 0u);
    return value;
}

// Sets up the object at a0 (vtables 0x08CCCF88 and 0x08CCD174, a 0x10-byte block from 0x08B35840 linked at +0xA8),
// calls 0x089D76A8 and 0x08BE6674 on it, then 0x089D6684 on the frame's cell; returns the +0xA8 value.
GT_FUNCTION(0x08975A54u, func_08975A54, Void, (Game &game, u32 owner)) {
    Frame frame(game, 0x60u);
    const u32 scratch = frame.at(0x4u);
    const u32 sub = owner + 0xA8u;
    func_089D8E2C(game, owner);
    put(game, owner, 0x08CCCF88u);
    put(game, owner + 0x38u, 0x08CCD174u);
    put(game, sub, 0u);
    put(game, sub + 0x4u, 0u);
    put(game, sub + 0x8u, 0u);
    const u32 block = static_cast<u32>(gt_libc_memalign(game, 0x10u, 0u));
    put(game, sub, block);
    put(game, sub + 0x4u, block);
    put(game, sub + 0x8u, block);
    func_089D76A8(game, scratch);
    put(game, frame.at(0x4u), 0x08CCDE00u);
    put(game, frame.at(0x24u), 0u);
    put(game, frame.at(0x28u), 0u);
    put(game, frame.at(0x2Cu), 0u);
    put(game, frame.at(0x30u), 0u);
    func_08BE6674(game, block, 0u, scratch);
    put(game, frame.at(0x4u), 0x08CCDE00u);
    func_089D6684(game, scratch);
    const u32 value = word(game, sub);
    put(game, sub + 0x4u, value);
    put(game, owner + 0xB4u, 0u);
}

GT_FUNCTION(0x08975B30u, func_08975B30, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0xB8u, 0x4u);
    func_08975A54(game, object);
    put(game, frame.at(0u), object);
    func_089D8A60(game, out, frame.at(0u));
}

GT_FUNCTION(0x08975B80u, func_08975B80, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08975B30(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08975BC0u, func_08975BC0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0xB8u, 4u);
    func_08975A54(game, object);
    put(game, block, object);
    return func_089D8A60(game, out, block);
}

// 0x08975F1C (a0 = self, a1 = an object): fill a temporary request at +0xC..+0x18 (0x08D74FD0+0xC, -1, 0x08CCDA08, and an
// output slot) and hand it to the object's virtual at +8; then release the first temporary and 0x08974698(self, &output).
GT_FUNCTION(0x08975F1Cu, func_08975F1C, Word, (Game &game, u32 self, u32 object)) {
    Frame frame(game, 0x40u);
    const u32 out = frame.at(4u);
    put(game, frame.at(0x10u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0x14u), 0xFFFFFFFFu);
    put(game, frame.at(0xCu), 0x08CCDA08u);
    put(game, frame.at(0x18u), out);
    call_virtual(game, object, 8u, {object, frame.at(0xCu)});
    const u32 link = word(game, frame.at(0x10u));
    const u32 block = link - 0xCu;
    put(game, frame.at(0xCu), 0x08CCD990u);
    if (block != 0x08D74FD0u) {
        // The asm's delay slot passes v1 - 4 (the link word minus 4), not the block address.
        const u32 status = func_08B60804(game, link - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(status) <= 0) func_08B8542C(game, block);
    }
    return func_08974698(game, self, out);
}

// func_089761DC(float out[2], holder) -> out: the held object's two components (its virtual +0x84(i), each
// read with the virtual +0x54).
GT_FUNCTION(0x089761DCu, func_089761DC, Void, (Game &game, u32 out, u32 holder)) {
    Frame frame(game, 0x40u);
    float parts[2];
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 slot = frame.at(4u - i * 4u);
        const u32 object = word(game, holder);
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)call_address(game, word(game, word(game, object) + 132u), {slot, object, i});
        const u32 part = word(game, slot);
        if (part == 0u) (void)gt_core_null_object_check(game);
        parts[i] = call_address(game, word(game, word(game, part) + 84u), {part}).f0;
    }
    put_float(game, out + 4u, parts[1]);
    put_float(game, out, parts[0]);
    (void)gt_core_holder_destroy(game, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
}

// func_089763C0(self = a0, stream = a1): compares the string at self + 4 with the literal D_08CA2E30 (both built by
// func_08B88F44 / func_08B85EB8, compared by func_08B36170 with the min length; the result falls back to the length
// difference when func_08B36170 answers 0), releases the two temporaries, and unless they differ parses three floats
// with func_08987A74 / func_08B77BF4 / func_08B71EC8, stopping at -1 or code 0x7D, and writes them to the block at
// self + 0xC. Return value left as the original leaves it.
GT_FUNCTION(0x089763C0u, func_089763C0, Void, (Game &game, u32 self, u32 stream)) {
    Frame frame(game, 0x60u);
    const u32 sp = frame.at(0u);
    constexpr u32 kEmptyRep = 0x08D74FD0u;

    func_08B88F44(game, sp + 0x08u, self + 0x04u);
    func_08B85EB8(game, sp + 0x04u, 0x08CA2E30u, sp + 0x03u);
    const u32 text_a = word(game, sp + 0x08u);
    const u32 text_b = word(game, sp + 0x04u);
    const u32 length_a = word(game, text_a - 0x0Cu);
    const u32 length_b = word(game, text_b - 0x0Cu);
    put(game, sp + 0x0Cu, length_a);
    put(game, sp + 0x10u, length_b);
    const u32 shorter = (length_b < length_a) ? length_b : length_a;
    const u32 compared = gt_libc_memcmp(game, text_a, text_b, shorter);
    s32 difference = static_cast<s32>(length_a - length_b);
    const u32 rep_b = text_b - 0x0Cu;
    // The comparison decides whenever it is not zero (the `movn` sits in a delay slot), the lengths otherwise.
    if (compared != 0u) difference = static_cast<s32>(compared);
    if (rep_b != kEmptyRep && signed_of(func_08B60804(game, text_b - 0x04u, 0xFFFFFFFFu)) <= 0) {
        func_08B8542C(game, rep_b);
    }
    const u32 rep_a = text_a - 0x0Cu;
    if (rep_a != kEmptyRep) {
        if (signed_of(func_08B60804(game, text_a - 0x04u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, rep_a);
    }
    if (difference != 0) return;

    put(game, sp + 0x14u, kEmptyRep + 0x0Cu);
    func_08987A74(game, stream, sp + 0x14u);
    constexpr u32 kDefaultTriple = 0x08C8BD90u;
    put(game, sp + 0x18u, word(game, kDefaultTriple + 0x00u));
    put(game, sp + 0x1Cu, word(game, kDefaultTriple + 0x04u));
    put(game, sp + 0x20u, word(game, kDefaultTriple + 0x08u));

    u32 slot = sp + 0x18u;
    const u32 slots_end = sp + 0x24u;
    for (;;) {
        const u32 code = func_08987A74(game, stream, sp + 0x14u);
        if (code == 0xFFFFFFFFu) {
            func_0898682C(game, stream, 1u);
            break;
        }
        if (code == 0x7Du) break;
        const u64 number = func_08B77BF4(game, word(game, sp + 0x14u));
        const float value = func_08B71EC8(game, static_cast<u32>(number), static_cast<u32>(number >> 32));
        put_float(game, slot, value);
        slot += 4u;
        if (slot == slots_end) {
            func_0898682C(game, stream, 1u);
            break;
        }
    }

    put_float(game, word(game, self + 0x0Cu), float_at(game, sp + 0x18u));
    put_float(game, word(game, self + 0x0Cu) + 0x04u, float_at(game, sp + 0x1Cu));
    put_float(game, word(game, self + 0x0Cu) + 0x08u, float_at(game, sp + 0x20u));

    const u32 parsed = word(game, sp + 0x14u);
    const u32 parsed_rep = parsed - 0x0Cu;
    if (parsed_rep != kEmptyRep) {
        if (signed_of(func_08B60804(game, parsed - 0x04u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, parsed_rep);
    }
}

GT_FUNCTION(0x089767ACu, func_089767AC, Word, (Game &game)) {
    return word(game, 0x08CF4028u);
}

GT_FUNCTION(0x089767B8u, func_089767B8, Word, (Game &game)) {
    return func_089767AC(game);
}

GT_FUNCTION(0x089767C0u, func_089767C0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4028u, answer);
    return result;
}

GT_FUNCTION(0x089767E4u, func_089767E4, Word, (Game &game)) {
    put(game, 0x08CF4028u, 0u);
    return ((0x08CF4028u + 0x8000u) & 0xFFFF0000u);
}

// 0x089767F0 (a0 = object): base constructor with (a0, 1), then +0x38 and +0 get their tables; v0 = the +0x38 one.
GT_FUNCTION(0x089767F0u, func_089767F0, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_08993DEC(game, self, 1u);
        put(game, self + 0x38u, 0x08CCCF68u);
        put(game, self + 0x0u, 0x08CCCD10u);
    }
    return 0x08CCCF68u;
}

GT_FUNCTION(0x08976830u, func_08976830, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_08993DEC(game, self, 1u);
        put(game, self + 0x38u, 0x08CCCF68u);
        put(game, self, 0x08CCCD10u);
    }
}

GT_FUNCTION(0x08976870u, func_08976870, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4014u, 0x08CA2E60u, 0x150u, 0x089767C0u, 0x08976CC4u, 0x089767E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089768CCu, func_089768CC, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_089767B8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x089769E4u, func_089769E4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993BF4(game, a0, a1);
}

GT_FUNCTION(0x089769ECu, func_089769EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993BF4(game, a0, a1);
}

GT_FUNCTION(0x089769F4u, func_089769F4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993C04(game, a0, a1);
}

GT_FUNCTION(0x089769FCu, func_089769FC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08993C04(game, a0, a1);
}

GT_FUNCTION(0x08976A04u, func_08976A04, Void, (Game &game, u32 out, u32 source)) {
    func_08993BF4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08976938(game, out, source);
}

// 0x08976A44: the 0x08CF6ED8 selection, then the assign tail.
GT_FUNCTION(0x08976A44u, func_08976A44, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_08993BF4(game, self, 0x08CF6ED8u);
    }
    return func_08976938(game, self, handle);
}

GT_FUNCTION(0x08976A84u, func_08976A84, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x150u, 4u);
    func_08976830(game, object);
    put(game, block, object);
    return func_08993BF4(game, out, block);
}

GT_FUNCTION(0x08976AD4u, func_08976AD4, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x150u, 0x4u);
    func_08976830(game, object);
    put(game, frame.at(0u), object);
    func_08993BF4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08976B24u, func_08976B24, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08976AD4(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08976B64u, func_08976B64, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CCCF68u);
    put(game, self, 0x08CCCD10u);
    return func_08993ECC(game, self);
}

// func_089FC750 with other constants:
GT_FUNCTION(0x08976B80u, func_08976B80, Word, (Game &game, u32 self)) {
    put(game, self + 56u, 0x08CCCF68u);
    put(game, self, 0x08CCCD10u);
    return func_08993ECC(game, self);
}

GT_FUNCTION(0x08976B9Cu, func_08976B9C, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CCCD10u);
        put(game, self + 0x38u, 0x08CCCF68u);
        func_08993ECC(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08976CD0u, func_08976CD0, Word, (Game &game)) {
    return word(game, 0x08CF4044u);
}

GT_FUNCTION(0x08976CDCu, func_08976CDC, Word, (Game &game)) {
    return func_08976CD0(game);
}

GT_FUNCTION(0x08976CE4u, func_08976CE4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4044u, answer);
    return result;
}

GT_FUNCTION(0x08976D08u, func_08976D08, Word, (Game &game)) {
    put(game, 0x08CF4044u, 0u);
    return ((0x08CF4044u + 0x8000u) & 0xFFFF0000u);
}

// 0x08976D14 (a0 = object): the 0x089767F0 shape with its own base and tables.
GT_FUNCTION(0x08976D14u, func_08976D14, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_089FE458(game, self, 1u);
        put(game, self + 0x38u, 0x08CCABF0u);
        put(game, self + 0x0u, 0x08CCA998u);
    }
    return 0x08CCABF0u;
}

GT_FUNCTION(0x08976D54u, func_08976D54, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    {
        const u32 self = a0;
        func_089FE458(game, self, 1u);
        put(game, self + 0x38u, 0x08CCABF0u);
        put(game, self, 0x08CCA998u);
    }
}

GT_FUNCTION(0x08976D94u, func_08976D94, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4030u, 0x08CA2ED0u, 0x140u, 0x08976CE4u, 0x089771E8u, 0x08976D08u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08976DF0u, func_08976DF0, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08976CDC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08976E5Cu, func_08976E5C, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08976CDC(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, word(game, source));
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, out, value);
    }
    gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08976F08u, func_08976F08, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8D8(game, a0, a1);
}

GT_FUNCTION(0x08976F10u, func_08976F10, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8D8(game, a0, a1);
}

GT_FUNCTION(0x08976F18u, func_08976F18, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8E8(game, a0, a1);
}

GT_FUNCTION(0x08976F20u, func_08976F20, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FE8E8(game, a0, a1);
}

GT_FUNCTION(0x08976F28u, func_08976F28, Void, (Game &game, u32 out, u32 source)) {
    func_089FE8D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08976E5C(game, out, source);
}

GT_FUNCTION(0x08976F68u, func_08976F68, Void, (Game &game, u32 out, u32 source)) {
    func_089FE8D8(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08976E5C(game, out, source);
}

GT_FUNCTION(0x08976FA8u, func_08976FA8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x140u, 4u);
    func_08976D54(game, object);
    put(game, block, object);
    return func_089FE8D8(game, out, block);
}

GT_FUNCTION(0x08976FF8u, func_08976FF8, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x140u, 0x4u);
    func_08976D54(game, object);
    put(game, frame.at(0u), object);
    func_089FE8D8(game, out, frame.at(0u));
}

GT_FUNCTION(0x08977048u, func_08977048, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08976FF8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x08977088u, func_08977088, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CCABF0u);
    put(game, self, 0x08CCA998u);
    return func_089FE990(game, self);
}

GT_FUNCTION(0x089770A4u, func_089770A4, Word, (Game &game, u32 self)) {
    put(game, self + 56u, 0x08CCABF0u);
    put(game, self, 0x08CCA998u);
    return func_089FE990(game, self);
}

GT_FUNCTION(0x089770C0u, func_089770C0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CCA998u);
        put(game, self + 0x38u, 0x08CCABF0u);
        func_089FE990(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x0897721Cu, func_0897721C, Word, (Game &game)) {
    return word(game, 0x08CF4060u);
}

GT_FUNCTION(0x08977228u, func_08977228, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4060u, answer);
    return result;
}

GT_FUNCTION(0x0897724Cu, func_0897724C, Word, (Game &game)) {
    put(game, 0x08CF4060u, 0u);
    return ((0x08CF4060u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08977258u, func_08977258, Word, (Game &game)) {
    return func_0897721C(game);
}

GT_FUNCTION(0x08977260u, func_08977260, Word, (Game &game, u32 self)) {
    return word(game, self + 384u);
}

GT_FUNCTION(0x08977268u, func_08977268, Void, (Game &)) {
}

// func_08977270(this, i) -> the word i of the array at +0x8C.
GT_FUNCTION(0x08977270u, func_08977270, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, (a1 << 2) + a0 + 0x8Cu);
}

GT_FUNCTION(0x08977280u, func_08977280, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, (a1 << 2) + a0 + 0x90u);
}

GT_FUNCTION(0x089772B8u, MUpdateContext_createRenderContext, Void, (Game &)) {
}

GT_FUNCTION(0x089772C0u, func_089772C0, Void, (Game &game, u32 a0, u32 a1, float f0, float f1)) {
    put(game, a0 + 0x1C0u, bits_of(f1));
    put(game, a0 + 0x1B8u, a1);
    put(game, a0 + 0x1BCu, bits_of(f0));
}

GT_FUNCTION(0x089772D0u, MUpdateContext_getPortBlockWindowEvent, Void, (Game &)) {
}

GT_FUNCTION(0x089772D8u, MUpdateContext_setPortBlockWindowEvent, Void, (Game &)) {
}

GT_FUNCTION(0x089772E0u, func_089772E0, Void, (Game &game, u32 a0, float f0, float f1, float f2, float f3)) {
    put(game, a0 + 0x1D4u, bits_of(f3));
    put(game, a0 + 0x1C8u, bits_of(f0));
    put(game, a0 + 0x1CCu, bits_of(f1));
    put(game, a0 + 0x1D0u, bits_of(f2));
}

GT_FUNCTION(0x08977318u, func_08977318, Void, (Game &game, u32 a0)) {
    func_08B28C44(game, a0 + 72u);
}

// Keeps the current values as previous ones, then vtable slot 0x10C.
GT_FUNCTION(0x08977320u, func_08977320, Word, (Game &game, u32 self)) {
    put(game, self + 0x90u, word(game, self + 0x8Cu));
    for (u32 i = 0u; i < 22u; ++i) put(game, self + 0xECu + i * 4u, word(game, self + 0x94u + i * 4u));
    const u32 table = word(game, self);
    low_word_before(game, table);
    return call_address(game, word(game, table + 0x10Cu), {self, 22u}).v0;
}

// func_08977358(this, i, value): the word i of the array at +0x8C = value.
GT_FUNCTION(0x08977358u, func_08977358, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, (a1 << 2) + a0 + 0x8Cu, a2);
}

// func_08977368(table, row, column, value in $f12): table->cells[row][column] = value
// (rows of 22 floats from +0x94).
GT_FUNCTION(0x08977368u, func_08977368, Word, (Game &game, u32 a0, u32 a1, u32 a2, float f0)) {
    const u32 cell = ((a1 * 22u + a2) << 2) + a0;
    put(game, cell + 0x94u, std::bit_cast<u32>(f0));
    return cell;
}

// func_08977390(this, i): clears entry i's bytes at +0x14A and +0x14B and its halfword at +0x156
// (entries of 2 bytes).
GT_FUNCTION(0x08977390u, func_08977390, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 base = (a1 << 1) + a0;
    put8(game, base + 0x14Bu, 0u);
    put16(game, base + 0x156u, 0u);
    put8(game, base + 0x14Au, 0u);
}

// func_089773A8(this, row, column) -> the signed byte grid[row][column] (rows of 2 at +0x154);
// func_08977280(this, i) -> the word table[i] at +0x90.
GT_FUNCTION(0x089773A8u, func_089773A8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    const u32 address = (a1 << 1) + a0 + a2 + 0x154u;
    return static_cast<u32>(s8_at(game, address));
}

// 0x089773D0: bump the four counters selected by the bit mask, decay the others, then hand a direction to 0x089AAA94.
// The v0 left in the register by the decay loop is the answer when the mask is empty (sext8(last byte - 3)).
GT_FUNCTION(0x089773D0u, func_089773D0, Word, (Game &game, u32 self, u32 index, u32 out)) {
    Frame frame(game, 0x10u);
    const u32 shifted = index << 2;
    const u32 selected = func_08977270(game, self, index);
    const u32 base = shifted + self;
    u32 cursor = base + 0x158u;
    u32 flags = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        if ((selected & word(game, 0x08CDE7A8u + 4u * i)) != 0u) {
            flags |= 1u << i;
            const s32 grown = static_cast<s8>(static_cast<u8>(u8_at(game, cursor) + 1u));
            put8(game, cursor, grown < 0x1F ? static_cast<u32>(grown) : 0x1Eu);
        }
        cursor += 1u;
    }
    u32 at = base + 0x158u;
    u32 leftover = 0u;
    for (u32 i = 0u; i < 4u; ++i) {
        leftover = 0u;
        if (((flags >> i) & 1u) == 0u) {
            const s32 shrunk = static_cast<s8>(static_cast<u8>(u8_at(game, at) - 3u));
            leftover = static_cast<u32>(shrunk);
            put8(game, at, shrunk >= 0 ? static_cast<u32>(shrunk) : 0u);
        }
        at += 1u;
    }
    if (flags == 0u) {
        return leftover;
    }
    const float second_x = static_cast<float>(s8_at(game, base + 0x15Au));
    const float second_y = static_cast<float>(s8_at(game, base + 0x159u));
    const float first_x = static_cast<float>(s8_at(game, base + 0x158u));
    const float first_y = static_cast<float>(s8_at(game, base + 0x15Bu));
    float dx = (second_y - first_x) / 30.0f;
    float dy = (first_y - second_x) / 30.0f;
    const float length = std::sqrt(dx * dx + dy * dy);
    if (1.0f < length) {
        dy = dy / length;
        dx = dx / length;
    }
    const float next_f0 = dx * 10.0f;
    const float next_f1 = dy * 10.0f;
    frame.close();
    return func_089AAA94(game, out, next_f0, next_f1);
}

// func_08977558(this, i): the halfword +0x156 + 2 * i = 1.
GT_FUNCTION(0x08977558u, func_08977558, Void, (Game &game, u32 a0, u32 a1)) {
    put16(game, a0 + a1 * 2u + 342u, 1u);
}

GT_FUNCTION(0x089775B8u, func_089775B8, Word, (Game &game, u32 a0, u32 a1)) {
    return word(game, (a1 << 2) + a0 + 0x15Cu);
}

GT_FUNCTION(0x089775C8u, func_089775C8, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    put(game, (a1 << 2) + a0 + 0x15Cu, a2);
}

GT_FUNCTION(0x08977650u, func_08977650, Word, (Game &game, u32 self)) {
    return word(game, self + 384u);
}

GT_FUNCTION(0x08977674u, func_08977674, Void, (Game &)) {
}

// func_0897783C(this, holder): unless this is closed (+0x1B4) or busy (+0x88), a held object whose virtual
// +0x10C allows gets the next id (counter at 0x08CF4070, into its +0x14) and is queued on +0x18
// (func_089FD5AC) under the lock at +0x20.
GT_FUNCTION(0x0897783Cu, func_0897783C, Void, (Game &game, u32 self, u32 holder)) {
    if (u8_at(game, self + 0x1B4u) != 0u || u8_at(game, self + 0x88u) != 0u) return;
    {
        Frame frame(game, 0x20u);
        const u32 object = word(game, holder);
        if (object == 0u) (void)gt_core_null_object_check(game);
        if (call_pointer(game, word(game, word(game, object) + 0x10Cu), {object}).v0 == 0u) return;
        const u32 id = word(game, 0x08CF4070u);
        put(game, 0x08CF4070u, id + 1u);
        put(game, word(game, holder) + 0x14u, id);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        func_089FD5AC(game, self + 0x18u, holder);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x20u);
}

// func_08977904(self, a1 = pair, a2 = side, a3 = steps): f20 = func_089771F4(self, pair, side ? 0 : 2) and f12 = func_089771F4(self, pair, side ? 1 : 3); the length L = sqrt(f20^2 + f12^2), both divided by L when L > 0.
// angle = func_08B66FBC(f12, f13 = f20) * 180 / 3.14159274 + 180 + (8 / steps) * 22.5, divided by (8 / steps) * 45 and truncated; the answer is (8 / steps) * that when steps != that, else 0. The float at self + ((pair * 2 + side) * 4) + 0x14C is replaced by L; when L > 0.5f: an old value below 0.5f runs func_08977390(self, pair) and sets the byte self[pair * 2 + side + 0x14A] = 1; otherwise a non-zero byte b there steps to (b + 1) & 0xFF (wrapping to the halfword self[0x174] when it
// reaches self[0x174] + self[0x176]), the answer being -1 when b differs from self[0x174]. L <= 0.5f clears the byte and the answer is -1. v0 = the answer.
// Branches the compared cases do not take (checked against the asm by hand, branch targets and delay slots included): see the PR.
GT_FUNCTION(0x08977904u, func_08977904, Word, (Game &game, u32 self, u32 pair, u32 side, u32 steps)) {
    const Frame original_frame(game, 0x30u);
    const float answer = func_089771F4(game, self, pair, side != 0u ? 0u : 2u);
    float f20 = answer;
    const float answer_2 = func_089771F4(game, self, pair, side != 0u ? 1u : 3u);
    float f12 = answer_2;
    float f0 = hot::psp_mul(f20, f20);
    const float f1 = hot::psp_mul(f12, f12);
    f0 = f0 + f1;
    const float f21 = std::sqrt(f0);
    if (0.0f < f21) {
        f20 = f20 / f21;
        f12 = f12 / f21;
    }
    const u32 quotient = steps == 0u ? 0xFFFFFFFFu : static_cast<u32>(8 / signed_of(steps));
    u32 result = 0u;
    f0 = func_08B66FBC(game, f12, f20);
    f0 = hot::psp_mul(f0, std::bit_cast<float>(0x43340000u));
    f0 = f0 / std::bit_cast<float>(0x40490FDBu);
    const float f3 = static_cast<float>(signed_of(quotient));
    float f1b = hot::psp_mul(f3, std::bit_cast<float>(0x41B40000u));
    f0 = f0 + std::bit_cast<float>(0x43340000u);
    const float f3b = hot::psp_mul(f3, std::bit_cast<float>(0x42340000u));
    f0 = f0 + f1b;
    f0 = f0 / f3b;
    const u32 step_index = truncated_word(f0);
    if (steps != step_index) result = quotient * step_index;
    const u32 half = pair << 1u;
    const u32 cell = self + ((half + side) << 2u);
    const float old = float_at(game, cell + 0x14Cu);
    put_float(game, cell + 0x14Cu, f21);
    const u32 flag = self + half + side;
    if (std::bit_cast<float>(0x3F000000u) < f21) {
        if (old < std::bit_cast<float>(0x3F000000u)) {
            func_08977390(game, self, pair);
            put8(game, flag + 0x14Au, 1u);
        } else {
            const u32 current = u8_at(game, flag + 0x14Au);
            if (current != 0u) {
                const u32 base = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x174u))));
                const u32 span = static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, self + 0x176u))));
                const u32 next = (current + 1u) & 0xFFu;
                if ((current ^ base) != 0u) result = 0xFFFFFFFFu;
                if (signed_of(next) < signed_of(base + span)) {
                    put8(game, flag + 0x14Au, next);
                } else {
                    put8(game, flag + 0x14Au, base);
                }
            }
        }
    } else {
        put8(game, flag + 0x14Au, 0u);
        result = 0xFFFFFFFFu;
    }
    return result;
}

GT_FUNCTION(0x08977ADCu, func_08977ADC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08977AE4u, func_08977AE4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08977AECu, func_08977AEC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08977AF4u, func_08977AF4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08977AFCu, func_08977AFC, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08977B08u, func_08977B08, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

// 0x08977B14 (a0 = an object with its mode at +0x178, a1 = a second object, a2 / a3 = the two float outputs): the steering
// factor: the two axle angles from 0x08977290 / 0x089771F1, the magnitude's cubed falloff against the weight at 0x08CDE764,
// the per-mode adjustment (0: a decay of the value at 0x08CF4078, 1: the maximum at 0x08CF4074 and the flag byte at
// 0x08CDE7B8, 2: dropped when the axes did not move, 3: kept unless bit 0x400), then the clamped, normalised pair.
GT_FUNCTION(0x08977B14u, func_08977B14, Void, (Game &game, u32 self, u32 other, u32 out_a, u32 out_b)) {
    Frame frame(game, 0x30u);
    const auto measure = [&](u32 target, u32 which) { return call_address(game, target, {self, other, which}).f0; };
    const float previous_a = measure(0x08977290u, 2u);
    const float previous_b = measure(0x08977290u, 3u);
    const float axle_a = measure(0x089771F4u, 2u);
    const float axle_b = measure(0x089771F4u, 3u);
    const u32 flags = func_08977270(game, self, other);
    const float magnitude = std::sqrt(hot::psp_mul(axle_a, axle_a) + hot::psp_mul(axle_b, axle_b));
    const float weight = hot::psp_mul(float_at(game, 0x08CDE764u), 5.0f) / 640.0f;
    float factor = hot::psp_mul(hot::psp_mul(magnitude, hot::psp_mul(magnitude, magnitude)), weight - 1.0f) + 1.0f;
    const float low = -0.2890625f;
    if (low < axle_a && axle_a < 0.2890625f && low < axle_b && axle_b < 0.2890625f) {
        const u32 mode = word(game, self + 0x178u);
        const float moved_a = std::fabs(axle_a - previous_a);
        const float moved_b = std::fabs(axle_b - previous_b);
        if (mode == 0u) {
            if (0.015625f <= moved_a || 0.015625f <= moved_b) {
                put_float(game, 0x08CF4078u, 1.0f);
            } else {
                put_float(game, 0x08CF4078u, float_at(game, 0x08CF4078u) - 0.1f);
            }
            const float decay = float_at(game, 0x08CF4078u);
            if (decay < 0.0f) {
                put_float(game, 0x08CF4078u, 0.0f);
                factor = hot::psp_mul(factor, 0.0f);
            } else {
                factor = hot::psp_mul(factor, decay);
            }
        } else if (mode == 1u) {
            if (0.015625f <= moved_a || 0.015625f <= moved_b) {
                const float top = float_at(game, 0x08CF4074u);
                if (magnitude < top) {
                    put8(game, 0x08CDE7B8u, 1u);
                } else if (top < magnitude) {
                    put8(game, 0x08CDE7B8u, 0u);
                }
                put_float(game, 0x08CF4074u, magnitude);
            }
            if (static_cast<u8>(u8_at(game, 0x08CDE7B8u)) != 0u) factor = 0.0f;
        } else if (mode == 2u) {
            if (moved_a < 0.015625f && moved_b < 0.015625f) factor = 0.0f;
        } else if (mode == 3u) {
            if ((flags & 0x400u) == 0u) factor = 0.0f;
        }
    }
    if (factor < 0.0f) factor = 0.0f;
    if (weight < factor) factor = weight;
    float x = axle_a;
    float y = axle_b;
    if (0.0f < magnitude) {
        y = axle_b / magnitude;
        x = axle_a / magnitude;
    }
    put_float(game, out_a, hot::psp_mul(x, factor));
    put_float(game, out_b, hot::psp_mul(y, factor));
}

// func_08977E1C(this): +0x1B5 = whether the list at +0x18 is non-empty (under the mutex at +0x20),
// then func_08B28C74(this + 0x48).
GT_FUNCTION(0x08977E1Cu, func_08977E1C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0x20u);
        put8(game, self + 0x1B5u, word(game, self + 0x18u) != self + 0x18u ? 1u : 0u);
        gt_libc_page_heap_heap_unlock(game, self + 0x20u);
    }
    return func_08B28C74(game, self + 0x48u);
}

// func_08B17444 with other constants:
GT_FUNCTION(0x08977E70u, func_08977E70, Word, (Game &game, u32 a0)) {
    put8(game, a0 + 0x88u, 0x1u);
    return func_08977E1C(game, a0);
}

// Resets the object's list head after stopping its member, under the lock at +0x20.
GT_FUNCTION(0x08977E7Cu, func_08977E7C, Word, (Game &game, u32 self)) {
    const u32 lock = self + 0x20u;
    {
        Frame frame(game, 0x10u);
        const u32 member = word(game, self + 0x180u);
        const u32 head = self + 0x18u;
        call_pointer(game, word(game, word(game, member) + 0x190u), {member});
        gt_core_object_release(game, word(game, self + 0x180u));
        gt_libc_page_heap_heap_lock(game, lock);
        func_08BEDD64(game, head);
        put(game, self + 0x18u, head);
        put(game, head + 0x4u, head);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, lock));
}

GT_FUNCTION(0x08977F54u, func_08977F54, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08977258(game);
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

} // namespace gt::game
