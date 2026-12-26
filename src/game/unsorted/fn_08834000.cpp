// Functions from 08834000 on, in address order.
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// 0x08834104 (a0 = output, a2 = selector, a3 = pointer to the source object): resolves an object, feeds the source's
// virtual slot 0x3C (or zero for selector <= 0) through 0x0885E22C and builds the output with 0x08A97A6C.
GT_FUNCTION(0x08834104u, MOrganizer_getDrivingLineDispFlag, Void, (Game &game, u32 out, u32 a1, u32 a2, u32 source)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    func_088297A8(game, sp + 4u, a1);
    const u32 object = word(game, sp + 4u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = func_088294D0(game, object);
    gt_core_holder_destroy(game, sp + 4u);
    u32 argument_value = 0u;
    if (static_cast<s32>(a2) > 0) {
        const u32 node = word(game, source);
        if (node == 0u) gt_core_null_object_check(game);
        argument_value = call_pointer(game, word(game, word(game, node) + 0x3Cu), {node}).v0;
    }
    const u32 value = func_0885E22C(game, first, argument_value);
    adhoc_new_bool_object(game, sp, value);
    if (out != sp) gt_core_holder_reset(game, out, word(game, sp));
    gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x088350A0u, func_088350A0, Word, (Game &game)) {
    return word(game, 0x08CE2BA8u);
}

GT_FUNCTION(0x088350ACu, func_088350AC, Word, (Game &game)) {
    return func_088350A0(game);
}

GT_FUNCTION(0x088350B4u, func_088350B4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2BA8u, answer);
    return result;
}

GT_FUNCTION(0x088350D8u, func_088350D8, Word, (Game &game)) {
    put(game, 0x08CE2BA8u, 0u);
    return ((0x08CE2BA8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x088350E4u, func_088350E4, Void, (Game &game, u32 self, u32 value)) {
    put(game, self + 120u, value);
}

GT_FUNCTION(0x088350ECu, func_088350EC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FEC8(game, a0, a1);
}

// With flag 0x200 of +0x60, passes what 0x08A0F8C8 answers to 0x088350E4.
GT_FUNCTION(0x088350F4u, func_088350F4, Void, (Game &game, u32 self)) {
    u32 value = 0u;
    {
        Frame frame(game, 0x10u);
        const u32 flag = word(game, self + 0x60u) & 0x200u;
        if (flag == 0u) return;
        value = func_08A0F8C8(game, self);
    }
    func_088350E4(game, self, value);
}

GT_FUNCTION(0x08835140u, func_08835140, Void, (Game &)) {
}

GT_FUNCTION(0x08835148u, func_08835148, Void, (Game &)) {
}

// The flag byte at +0x81, inverted.
GT_FUNCTION(0x08835150u, func_08835150, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x81u) ^ 0x1u;
}

// Stores the inverted flag at +0x81.
GT_FUNCTION(0x0883515Cu, func_0883515C, Void, (Game &game, u32 a0, u32 a1)) {
    put8(game, a0 + 0x81u, static_cast<u8>(a1 ^ 0x1u));
}

GT_FUNCTION(0x088351BCu, func_088351BC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2B94u, 0x08C9B570u, 0x88u, 0x088350B4u, 0x08835928u, 0x088350D8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0883544Cu, func_0883544C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

GT_FUNCTION(0x08835454u, func_08835454, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

GT_FUNCTION(0x0883545Cu, func_0883545C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x08835464u, func_08835464, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x0883546Cu, func_0883546C, Void, (Game &game, u32 out, u32 source)) {
    func_08A0FD20(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08835334(game, out, source);
}

// Constructor: the parent takes this/a1/a2/a3; two vtable words at +0 and +0x38, +0x78 cleared, the block at +0x7C
// built with the global name, the float +0x84 set to 4.0 and the two bytes at +0x80/+0x81 cleared; v0 is the build's
// answer.
GT_FUNCTION(0x088354ECu, func_088354EC, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08A0FDD8(game, self);
    put(game, self, 0x08CBDDE8u);
    put(game, self + 0x38u, 0x08CBDFB4u);
    put(game, self + 0x78u, 0u);
    result = func_08829680(game, self + 0x7Cu, 0x08CF6ED8u);
    put_float(game, self + 0x84u, 4.0f);
    put8(game, self + 0x80u, 0u);
    put8(game, self + 0x81u, 0u);
    return result;
}

GT_FUNCTION(0x088356C0u, func_088356C0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x88u, 4u);
    func_08835550(game, block);
    put(game, frame.at(0u), block);
    return func_08A0FD20(game, self, frame.at(0u));
}

GT_FUNCTION(0x08835710u, func_08835710, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x88u, 0x4u);
    func_08835550(game, object);
    put(game, frame.at(0u), object);
    func_08A0FD20(game, out, frame.at(0u));
}

GT_FUNCTION(0x08835760u, func_08835760, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08835710(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08835934u, func_08835934, Word, (Game &game)) {
    return word(game, 0x08CE2BC4u);
}

GT_FUNCTION(0x08835940u, func_08835940, Word, (Game &game)) {
    return func_08835934(game);
}

GT_FUNCTION(0x08835948u, func_08835948, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2BC4u, answer);
    return result;
}

GT_FUNCTION(0x0883596Cu, func_0883596C, Word, (Game &game)) {
    put(game, 0x08CE2BC4u, 0u);
    return ((0x08CE2BC4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08835978u, func_08835978, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A76ACC(game, self);
            put(game, self, 0x08CBDCD8u);
        }
    }
    func_0890FA6C(game, self + 0x18u);
}

// 0x088359AC: 0x08A76ACC(a0), the vtable 0x08CBDCD8 at +0, then a tail call of 0x0890FA6C(a0 + 0x18).
GT_FUNCTION(0x088359ACu, func_088359AC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CBDCD8u);
    frame.close();
    return func_0890FA6C(game, self + 0x18u);
}

GT_FUNCTION(0x088359E0u, func_088359E0, Word, (Game &game)) {
    return func_0891179C(game);
}

GT_FUNCTION(0x088359E8u, func_088359E8, Void, (Game &game, u32 a0, u32 a1)) {
    // Static constructor for this unit (a0 == 1, a1 == 0xFFFF): registers its globals.
    if (a0 != 1u || a1 != 0xFFFFu) return;
    {
        Frame frame(game, 0x10u);
        func_08B2095C(game, 0x08CE2BDCu, 0x08C881BCu, 5u);
        func_08B2095C(game, 0x08CE2BD4u, 0x08C880FCu, 0x18u);
        func_08A92114(game, 0x08CE2BB0u, 0x08C9B780u, 0xC0u, 0x08835948u, 0x08836838u, 0x0883596Cu);
    }
    func_08B2095C(game, 0x08CE2BCCu, 0x08C880DCu, 4u);
}

GT_FUNCTION(0x08835AA0u, func_08835AA0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08835AA8u, func_08835AA8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08835AB0u, func_08835AB0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

// func_08835AB8(...): func_08A76AC4(...) (tail call).
GT_FUNCTION(0x08835AB8u, func_08835AB8, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08835AC0u, func_08835AC0, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08835940(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08835BD8u, func_08835BD8, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08835B2C(game, out, source);
}

// 0x08835C18: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08835B2C(a0, a1).
GT_FUNCTION(0x08835C18u, func_08835C18, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08835B2C(game, self, other);
}

// func_08835C58(this, _, n, x): with n > 0: a holder made by func_08835BD8; the byte +0x19 of its object = the virtual +0x30 of
// the object *x; released.
GT_FUNCTION(0x08835C58u, func_08835C58, Void, (Game &game, u32, u32 a1, u32 n, u32 x)) {
    if (static_cast<s32>(n) <= 0) return;
    Frame frame(game, 0x20u);
    (void)func_08835BD8(game, frame.at(0u), a1);
    const u32 holder_object = word(game, frame.at(0u));
    if (holder_object == 0u) (void)gt_core_null_object_check(game);
    const u32 object = word(game, x);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 result = call_pointer(game, word(game, word(game, object) + 48u), {object}).v0;
    put8(game, holder_object + 25u, result);
    (void)gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08835CE0u, func_08835CE0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0xC0u, 4u);
    func_08835978(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08835D30u, func_08835D30, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0xC0u, 0x4u);
    func_08835978(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08835D80u, func_08835D80, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBDCD8u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x08835D90u, func_08835D90, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBDCD8u);
    return func_08A780B0(game, self);
}

// func_08C2D80C with other constants:
GT_FUNCTION(0x08835DA0u, func_08835DA0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBDCD8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08835DDCu, func_08835DDC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08835D30(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08835F04u, func_08835F04, Void, (Game &game, u32 self, u32, u32 n, u32 x)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(n) > 0) {
        const u32 object = word(game, x);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, object) + 84u), {object}).f0;
        (void)func_08910C0C(game, value);
        return;
    }
    const float value = func_08910C18(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

GT_FUNCTION(0x08835F8Cu, func_08835F8C, Void, (Game &game, u32 self, u32, u32 n, u32 x)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(n) > 0) {
        const u32 object = word(game, x);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, object) + 84u), {object}).f0;
        (void)func_08910C24(game, value);
        return;
    }
    const float value = func_08910C30(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

GT_FUNCTION(0x08836014u, func_08836014, Void, (Game &game, u32 self, u32, u32 n, u32 x)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(n) > 0) {
        const u32 object = word(game, x);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, object) + 84u), {object}).f0;
        (void)func_08910C54(game, value);
        return;
    }
    const float value = func_08910C48(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

GT_FUNCTION(0x0883609Cu, func_0883609C, Void, (Game &game, u32 self, u32, u32 n, u32 x)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(n) > 0) {
        const u32 object = word(game, x);
        if (object == 0u) (void)gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, object) + 84u), {object}).f0;
        (void)func_08910C3C(game, value);
        return;
    }
    const float value = func_08910C60(game);
    (void)adhoc_new_float_object(game, frame.at(0u), value);
    {
        u32 source = frame.at(0u);
        if (self != source) (void)gt_core_holder_reset(game, self, word(game, source));
        (void)gt_core_holder_destroy(game, source);
    }
}

// Loads one car-like record (and up to eight sub-records) of a table from a data node, when its version is 4 or more.
// `version` must be at least 4; `node` is the data node.
GT_FUNCTION(0x08836844u, func_08836844, Void, (Game &game, u32, u32 version, u32 node)) {
    if (static_cast<s32>(version) < 4) return;
    Frame frame(game, 0xA0);
    const auto require = [&](u32 value) {
        if (value == 0u) gt_core_null_object_check(game);
    };

    const u32 tag = word(game, node + 4u);
    require(tag);
    const u32 expected = func_08A85454(game);
    if (gt_game_isInstanceOf(game, tag, expected) == 0u) return;

    u32 object = word(game, node);
    require(object);
    const u32 group = call_virtual(game, object, 0x3Cu, {object}).v0;
    object = word(game, node + 4u);
    require(object);
    const u32 slot = call_virtual(game, object, 0x3Cu, {object}).v0;

    const u32 root = frame.at(0x34);
    const u32 children = frame.at(0x38);
    const u32 field = frame.at(0x3C);
    func_08A76ABC(game, root, node + 8u);
    func_08A98674(game, children, node + 0xCu);
    u32 record = 0x08CEA190u + group * 0x798u + slot * 0x288u;
    func_08A76AA0(game, field);

    // Looks `name` up under the node of `parent` into `child`; true when it is there.
    const auto find = [&](u32 parent, u32 child, u32 key, u32 name) {
        const u32 owner = word(game, parent);
        require(owner);
        func_08A69B3C(game, key, name);
        const u32 found = func_08A774B0(game, owner, child, key);
        func_08A69D68(game, key);
        return found != 0u;
    };
    const auto integer_of = [&](u32 child) {
        const u32 value = word(game, child);
        require(value);
        return call_virtual(game, value, 0x3Cu, {value}).v0;
    };
    const auto float_of = [&](u32 value) {
        require(value);
        return call_virtual(game, value, 0x54u, {value}).f0;
    };

    if (find(root, field, frame.at(0x30), 0x08C9B990u)) {
        put8(game, record + 0xFu, integer_of(field));
    }
    if (find(root, field, frame.at(0x2C), 0x08C9B998u)) {
        const u32 value = word(game, field);
        require(value);
        const u32 text = frame.at(0x28);
        call_virtual(game, value, 0xCu, {text, value});
        func_08B7C830(game, record, word(game, text), 0xEu);
        const u32 characters = word(game, text);
        const u32 rep = characters - 0xCu;
        if (rep != 0x08D74FD0u) {
            const s32 left = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (left <= 0) func_08B8542C(game, rep);
        }
        put8(game, record + 0xEu, 0u);
    }
    if (find(root, field, frame.at(0x24), 0x08C9B9A0u)) put_float(game, record + 0x18u, float_of(word(game, field)));
    if (find(root, field, frame.at(0x20), 0x08C9B9A8u)) put_float(game, record + 0x1Cu, float_of(word(game, field)));

    u32 list = word(game, children);
    require(list);
    const s32 available = static_cast<s32>(word(game, list + 0x18u) - word(game, list + 0x14u)) >> 2;
    put(game, frame.at(0x18), 8u);
    put(game, frame.at(0x1C), static_cast<u32>(available));
    const s32 entries = available < 9 ? available : 8;
    put(game, frame.at(0x50), static_cast<u32>(entries));
    if (entries > 0) {
        record += 0x20u;
        const u32 child = frame.at(0x40);
        const u32 value = frame.at(0x44);
        const u32 points = frame.at(0x48);
        const u32 point = frame.at(0x4C);
        s32 index = 0;
        do {
            func_08A76ABC(game, child, word(game, word(game, children) + 0x14u) + static_cast<u32>(index) * 4u);
            func_08A76AA0(game, value);
            if (find(child, value, frame.at(0x14), 0x08C9B990u)) {
                put8(game, record + 0x46u, integer_of(value));
            }
            if (find(child, value, frame.at(0x10), 0x08C9B9B0u)) {
                put8(game, record + 0x47u, integer_of(value));
            }
            if (find(child, value, frame.at(0xC), 0x08C9B9BCu)) {
                put8(game, record + 0x48u, integer_of(value));
            }
            if (find(child, value, frame.at(0x8), 0x08C9B9C4u)) {
                put8(game, record + 0x49u, integer_of(value));
            }
            if (find(child, value, frame.at(0x4), 0x08C9B9CCu)) {
                // A table of pairs of floats, its size first.
                func_08A98674(game, points, value);
                const u32 table = word(game, points);
                require(table);
                const s32 size = static_cast<s32>(word(game, table + 0x18u) - word(game, table + 0x14u)) >> 2;
                put8(game, record + 0x44u, static_cast<u32>(size - 1));
                for (s32 at = 0;;) {
                    const u32 current = word(game, points);
                    require(current);
                    if (at >= static_cast<s32>(word(game, current + 0x18u) - word(game, current + 0x14u)) >> 2) break;
                    func_08A98674(game, point, word(game, word(game, points) + 0x14u) + static_cast<u32>(at) * 4u);
                    const float first = float_of(word(game, word(game, word(game, point) + 0x14u)));
                    const float second = float_of(word(game, word(game, word(game, point) + 0x14u) + 4u));
                    const u32 offset = static_cast<u32>(at) * 16u;
                    put_float(game, word(game, record + 0x40u) + offset, first);
                    ++at;
                    put_float(game, word(game, record + 0x40u) + offset + 4u, second);
                    gt_core_holder_destroy(game, point);
                }
                gt_core_holder_destroy(game, points);
            }
            func_08910864(game, record);
            gt_core_holder_destroy(game, value);
            gt_core_holder_destroy(game, child);
            ++index;
            record += 0x4Cu;
        } while (index != entries);
    }
    gt_core_holder_destroy(game, field);
    gt_core_holder_destroy(game, children);
    gt_core_holder_destroy(game, root);
}

// Formats a name from two objects' strings and a measured value into the output string (only when the count is 2 or more).
GT_FUNCTION(0x0883712Cu, func_0883712C, Void, (Game &game, u32 out, s32 count, u32 pair_value)) {
    Frame frame(game, 0x30u);
    if (count < 2) return;
    u32 object = word(game, pair_value);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0xCu), {frame.at(0x8u), object});
    const u32 key = func_08B20A54(game, 0x08CE2BDCu, word(game, frame.at(0x8u)), 0xFFFFFFFFu);
    object = word(game, pair_value + 0x4u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 label = frame.at(0x4u);
    call_pointer(game, word(game, word(game, object) + 0xCu), {frame.at(0xCu), object});
    const u32 name = func_08B20A54(game, 0x08CE2BD4u, word(game, frame.at(0xCu)), 0xFFFFFFFFu);
    const float value = func_08910838(game, key, name);
    adhoc_new_float_object(game, label, value);
    const u32 text = word(game, frame.at(0x4u));
    if (out != label) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, label);
    const u32 second = word(game, frame.at(0xCu));
    if (second - 0xCu != 0x08D74FD0u) {
        const u32 refs = func_08B60804(game, second - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(refs) <= 0) func_08B8542C(game, second - 0xCu);
    }
    const u32 first = word(game, frame.at(0x8u));
    if (first - 0xCu != 0x08D74FD0u) {
        const u32 refs = func_08B60804(game, first - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(refs) <= 0) func_08B8542C(game, first - 0xCu);
    }
}

GT_FUNCTION(0x088373F4u, func_088373F4, Word, (Game &game)) {
    return word(game, 0x08CE2BF8u);
}

GT_FUNCTION(0x08837400u, func_08837400, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CE2BF8u, answer);
    return result;
}

GT_FUNCTION(0x08837424u, func_08837424, Word, (Game &game)) {
    put(game, 0x08CE2BF8u, 0u);
    return ((0x08CE2BF8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08837430u, func_08837430, Word, (Game &game)) {
    return func_088373F4(game);
}

GT_FUNCTION(0x08837438u, func_08837438, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CBDBC8u);
    return 0x08CBDBC8u;
}

GT_FUNCTION(0x08837468u, func_08837468, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CBDBC8u);
}

GT_FUNCTION(0x08837498u, func_08837498, Word, (Game &game, u32, u32 a1)) {
    return func_0892A07C(game, a1);
}

GT_FUNCTION(0x088374A0u, func_088374A0, Word, (Game &game, u32, u32 a1)) {
    return func_0892A07C(game, a1);
}

GT_FUNCTION(0x0883750Cu, func_0883750C, Word, (Game &game)) {
    return word(game, 0x08CDF7C4u);
}

GT_FUNCTION(0x08837518u, func_08837518, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CE2BE4u, 0x08C9BA20u, 0x14u, 0x08837400u, 0x08837DA4u, 0x08837424u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08837574u, func_08837574, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08837430(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x088377E4u, func_088377E4, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08837430(game);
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

GT_FUNCTION(0x08837890u, func_08837890, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08837898u, func_08837898, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x088378A0u, func_088378A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x088378A8u, func_088378A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x088378B0u, func_088378B0, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_088377E4(game, out, source);
}

GT_FUNCTION(0x088378F0u, func_088378F0, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_088377E4(game, out, source);
}

GT_FUNCTION(0x08837930u, func_08837930, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 block = func_08A5BC20(game, 0x14u, 4u);
    func_08837468(game, block);
    put(game, frame.at(0u), block);
    return func_08A76AB4(game, self, frame.at(0u));
}

GT_FUNCTION(0x08837980u, func_08837980, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x14u, 0x4u);
    func_08837468(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x088379D0u, func_088379D0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBDBC8u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x088379E0u, func_088379E0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBDBC8u);
    return func_08A780B0(game, self);
}

GT_FUNCTION(0x088379F0u, func_088379F0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBDBC8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08837A2Cu, func_08837A2C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08837980(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08837A6Cu, MController_getVibration, Void, (Game &game, u32 self, u32 count, u32 list)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(game, list);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    const u32 converted = func_0892B8F0(game, value);
    adhoc_new_integer_object(game, frame.at(0u), converted);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08837AECu, MController_getFFBlevel, Void, (Game &game, u32 self, u32 count, u32 list)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(game, list);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    const u32 converted = func_0892B918(game, value);
    adhoc_new_integer_object(game, frame.at(0u), converted);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// `count > 0`: the virtual at +0x3C of the object at *list (klass 0x08C9BA2C) gives a value that 0x0892B940 converts, stored into
// the scratch string (0x08A85B1C), copied into `self` (0x08A5BAD8) when that is not the scratch, and the scratch is released.
GT_FUNCTION(0x08837B6Cu, MController_getFFBassist, Void, (Game &game, u32 self, u32 count, u32 list)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(game, list);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 0x3Cu), {object}).v0;
    const u32 converted = func_0892B940(game, value);
    adhoc_new_integer_object(game, frame.at(0u), converted);
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
