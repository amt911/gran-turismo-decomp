// Functions from 08A54000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Applies the object of `holder` to `container`. An object whose slot 0x90 is zero only forwards two of its values to the virtual at
// +0xE0 of `parameter` (if slot 0xD4 says so); otherwise its tree is walked with an iterator and each entry found in the container gets one.
GT_FUNCTION(0x08A543C8u, func_08A543C8, Word, (Game &game, u32 container, u32 parameter, u32 holder)) {
    Frame frame(game, 0x50u);
    const auto checked = [&](u32 pointer) {
        if (pointer == 0u) gt_core_null_object_check(game);
        return pointer;
    };
    const u32 object = checked(word(game, holder));
    if (call_virtual(game, object, 0x90u, {object}).v0 == 0u) {
        u32 current = checked(word(game, holder));
        if (call_virtual(game, current, 0xD4u, {current}).v0 == 0u) return 0u;
        const u32 method = word(game, word(game, parameter) + 0xE0u);
        current = checked(word(game, holder));
        const u32 middle = call_virtual(game, current, 0xDCu, {current, 0u}).v0;
        current = checked(word(game, holder));
        const u32 last = call_virtual(game, current, 0xD8u, {current}).v0;
        low_word_before(game, last);
        return call_address(game, method, {parameter, 0u, middle, last}).v0;
    }
    // This call is compiled with the table left in v0 and the target in v1.
    const u32 walked = word(game, holder);
    const u32 walked_table = word(game, walked);
    const u32 begin = word(game, walked_table + 0xA8u);
    low_word_before(game, walked_table);
    high_word_before(game, begin);
    call_address(game, begin, {frame.at(8u), walked});
    for (;;) {
        u32 iterator = word(game, frame.at(8u));
        if (iterator == 0u) gt_core_null_object_check(game);
        const u32 cursor = word(game, iterator + 0x14u);
        if (call_virtual(game, cursor, 8u, {cursor}).v0 == 0u) break;
        const u32 advanced = word(game, iterator + 0x14u);
        call_virtual(game, advanced, 0xCu, {advanced});
        iterator = checked(word(game, frame.at(8u)));
        func_08A76ABC(game, frame.at(0xCu), word(game, iterator + 0x14u) + 4u);
        const u32 first = checked(word(game, frame.at(0xCu)));
        call_virtual(game, first, 0x84u, {frame.at(4u), first, 0u});
        const u32 second = checked(word(game, frame.at(4u)));
        call_virtual(game, second, 0x5Cu, {frame.at(0x10u), second, 0u});
        gt_core_holder_destroy(game, frame.at(4u));
        const u32 third = checked(word(game, frame.at(0xCu)));
        call_virtual(game, third, 0x84u, {frame.at(0x14u), third, 1u});
        const u32 found = func_08C1D1AC(game, container + 0x38u, frame.at(0x10u));
        if (found != container + 0x3Cu) {
            const u32 entry = checked(word(game, found + 0x14u));
            const u32 offset = word(game, entry + 0x10u);
            u32 address;
            if (word(game, parameter + 0x1Cu) != 0u) {
                address = word(game, parameter + 0x1Cu) + offset;
            } else {
                const u32 base = checked(word(game, parameter + 0x18u));
                address = word(game, base + 0xCu) + offset;
            }
            const u32 key = checked(word(game, found + 0x14u));
            func_08A57B54(game, frame.at(0u), key + 0xCu, parameter + 0x18u, address);
            const u32 value = checked(word(game, frame.at(0u)));
            call_virtual(game, value, 0xF4u, {value, frame.at(0x14u)});
            gt_core_holder_destroy(game, frame.at(0u));
        }
        gt_core_holder_destroy(game, frame.at(0x14u));
        func_08A69D68(game, frame.at(0x10u));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }
    return gt_core_holder_destroy(game, frame.at(8u));
}

// *result (built empty by func_08A76AA0) = func_08A57B54 over the entry the map at a1 + 0x38 finds for a3
// (func_08C1D1AC; the end is a1 + 0x3C, then nothing more): the entry's object +0x14 (func_08A5BB7C reports
// 0x08CAF594 when null), its word +0x10 plus a base (a2's word +0x1C, or else the word +0xC of the object at a2 + 0x18,
// 0x08CAF540 reported when null), and a2 + 0x18. Returns result.
GT_FUNCTION(0x08A54A58u, func_08A54A58, Word, (Game &game, u32 result, u32 owner, u32 source, u32 key)) {
    Frame frame(game, 0x30u);
    func_08A76AA0(game, result);
    const u32 found = func_08C1D1AC(game, owner + 0x38u, key);
    if (found == owner + 0x3Cu) {
        return result;
    }
    const auto object_at = [&](u32 slot) {
        const u32 object = word(game, slot);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    const u32 offset = word(game, object_at(found + 0x14u) + 0x10u);
    u32 base = word(game, source + 0x1Cu);
    if (base == 0u) {
        const u32 holder = word(game, source + 0x18u);
        if (holder == 0u) gt_core_null_object_check(game);
        base = word(game, holder + 0xCu);
    }
    const u32 object = object_at(found + 0x14u);
    func_08A57B54(game, frame.at(0u), object + 0xCu, source + 0x18u, base + offset);
    {
        u32 local = frame.at(0u);
        if (result != local) gt_core_holder_reset(game, result, word(game, local));
        gt_core_holder_destroy(game, local);
    }
    return result;
}

// 0x08A54ED4 (a0 = this, a2 = a pointer): 0x08A52660(this), vtable 0x08CB75B8, the block at +0x38 is initialised (both its
// ends point at self + 0x3C), +0x50 = a2, +0x54 = -1, byte +0x58 = 0. v0 = -1.
GT_FUNCTION(0x08A54ED4u, func_08A54ED4, Word, (Game &game, u32 self, u32 a1, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A52660(game, self, a1);
    put(game, self, 0x08CB75B8u);
    const u32 block = self + 0x38u;
    const u32 storage = self + 0x3Cu;
    put(game, block + 0x10u, storage);
    put(game, block + 0x14u, 0u);
    put(game, block + 4u, 0u);
    put(game, block + 8u, 0u);
    put(game, block + 0xCu, storage);
    put(game, self + 0x50u, source);
    put(game, self + 0x54u, 0xFFFFFFFFu);
    put8(game, self + 0x58u, 0u);
    return 0xFFFFFFFFu;
}

// func_08A54F3C(this, a, b): constructor — base func_08A52660(this, a), vtable 0x08CB75B8, an empty tree at
// +0x38, +0x50 = b, +0x54 = -1, +0x58 cleared.
GT_FUNCTION(0x08A54F3Cu, func_08A54F3C, Void, (Game &game, u32 self, u32 a1, u32 b)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A52660(game, self, a1);
    }
    put(game, self, 0x08CB75B8u);
    put(game, self + 72u, self + 60u);
    put(game, self + 76u, 0u);
    put(game, self + 60u, 0u);
    put(game, self + 64u, 0u);
    put(game, self + 68u, self + 60u);
    put(game, self + 80u, b);
    put(game, self + 84u, 0xFFFFFFFFu);
    put8(game, self + 88u, 0u);
}

// func_08A54FA4(holder *out): out = func_08A52AB0 of a new 92-byte func_08A54F3C(a copy of the name
// 0x08CF6FDC, -1).
GT_FUNCTION(0x08A54FA4u, func_08A54FA4, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x30u);
    (void)func_08A6972C(game, frame.at(8u), 0x08CF6FDCu);
    (void)func_08A6972C(game, frame.at(0u), frame.at(8u));
    const u32 object = func_08A5BC20(game, 92u, 4u);
    (void)func_08A54F3C(game, object, frame.at(0u), 0xFFFFFFFFu);
    put(game, frame.at(4u), object);
    (void)func_08A52AB0(game, frame.at(12u), frame.at(4u));
    (void)func_08A69D68(game, frame.at(0u));
    if (out != frame.at(12u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(12u)));
    (void)gt_core_holder_destroy(game, frame.at(12u));
    func_08A69D68(game, frame.at(8u));
}

// vtable 0x08CB75B8, the member at +0x38 built by 0x08C1D728 from its own +8, vtable 0x08CB7440, then a tail call to
// 0x08A7D4E4(self).
GT_FUNCTION(0x08A550A0u, func_08A550A0, Word, (Game &game, u32 self)) {
    constexpr u32 kVtable = 0x08CB75B8u;
    constexpr u32 kBaseVtable = 0x08CB7440u;
    {
        Frame frame(game, 0x10u);
        put(game, self, kVtable);
        func_08C1D728(game, self + 0x38u, word(game, self + 0x38u + 8u));
        put(game, self, kBaseVtable);
    }
    return func_08A7D4E4(game, self);
}

GT_FUNCTION(0x08A550E8u, func_08A550E8, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB75B8u);
        func_08C1D728(game, self + 0x38u, word(game, self + 0x40u));
        put(game, self, 0x08CB7440u);
        func_08A7D4E4(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A55140u, func_08A55140, Word, (Game &game)) {
    return word(game, 0x08CF6DE8u);
}

GT_FUNCTION(0x08A5514Cu, func_08A5514C, Word, (Game &game)) {
    return func_08A55140(game);
}

GT_FUNCTION(0x08A55154u, func_08A55154, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6DE8u, answer);
    return result;
}

GT_FUNCTION(0x08A55178u, func_08A55178, Word, (Game &game)) {
    put(game, 0x08CF6DE8u, 0u);
    return ((0x08CF6DE8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A55184u, func_08A55184, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6DD4u, 0x08CAF614u, 0x3Cu, 0x08A55154u, 0x08A5586Cu, 0x08A55178u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A551E0u, func_08A551E0, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A5514C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A5524Cu, func_08A5524C, Word, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08A5514C(game);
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

GT_FUNCTION(0x08A552F8u, func_08A552F8, Void, (Game &game, u32 out, u32 source)) {
    func_08A52AB0(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A5524C(game, out, source);
}

GT_FUNCTION(0x08A55378u, func_08A55378, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A55380u, func_08A55380, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A55388u, func_08A55388, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A55390u, func_08A55390, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A55398u, func_08A55398, Void, (Game &game, u32, u32 a1, u32 count, u32 argument_value)) {
    // With exactly one argument_value, stores its virtual +0x3C value in the current object.
    Frame frame(game, 0x20);
    if (count != 1) return;
    func_08A552F8(game, frame.at(0), a1);
    const u32 current = word(game, frame.at(0));
    if (current == 0) gt_core_null_object_check(game);
    const u32 object = word(game, argument_value);
    if (object == 0) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    put(game, current + 0x38, call_pointer(game, word(game, table + 0x3C), {object}).v0);
    gt_core_holder_destroy(game, frame.at(0));
}

// func_08A555F0(holder *out): out = func_08A52AB0 of a new 60-byte node (base func_08A52660 with the symbol
// of 0x08CAF654, vtable 0x08CB8288, +0x38 cleared).
GT_FUNCTION(0x08A555F0u, func_08A555F0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 node = func_08A5BC20(game, 60u, 4u);
    (void)func_08A69B3C(game, frame.at(0u), 0x08CAF654u);
    (void)func_08A52660(game, node, frame.at(0u));
    (void)func_08A69D68(game, frame.at(0u));
    put(game, node, 0x08CB8288u);
    put(game, node + 56u, 0u);
    put(game, frame.at(4u), node);
    (void)func_08A52AB0(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
}

GT_FUNCTION(0x08A55878u, func_08A55878, Word, (Game &game)) {
    return word(game, 0x08CF6E04u);
}

GT_FUNCTION(0x08A55884u, func_08A55884, Word, (Game &game)) {
    return func_08A55878(game);
}

GT_FUNCTION(0x08A5588Cu, func_08A5588C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6E04u, answer);
    return result;
}

GT_FUNCTION(0x08A558B0u, func_08A558B0, Word, (Game &game)) {
    put(game, 0x08CF6E04u, 0u);
    return ((0x08CF6E04u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A558BCu, func_08A558BC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6DF0u, 0x08CAF6D8u, 0x38u, 0x08A5588Cu, 0x08A55C98u, 0x08A558B0u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A55918u, func_08A55918, Word, (Game &game, u32 out, u32 source)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, source);
    if (object == 0u) return 0u;
    const u32 type = func_08A55884(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, word(game, source));
    return 1u;
}

GT_FUNCTION(0x08A55A30u, func_08A55A30, Word, (Game &game, u32 self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A52AB0(game, self, 0x08CF6ED8u);
    }
    return func_08A55984(game, self, argument_value);
}

GT_FUNCTION(0x08A55AB0u, func_08A55AB0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A55AB8u, func_08A55AB8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AA0(game, a0, a1);
}

GT_FUNCTION(0x08A55AC0u, func_08A55AC0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A55AC8u, func_08A55AC8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A52AB0(game, a0, a1);
}

GT_FUNCTION(0x08A55AD0u, func_08A55AD0, Word, (Game &game, u32 output, u32, u32 field)) {
    // Builds the formatted text of the field's value and assigns it to the output string.
    Frame frame(game, 0x20);
    u32 value = word(game, field + 0x1C);
    if (value == 0) {
        const u32 node = word(game, field + 0x18);
        if (node == 0) gt_core_null_object_check(game);
        value = word(game, node + 0xC);
    }
    func_08A7334C(game, frame.at(0), static_cast<u32>(s16_at(game, value)));
    func_08A76ABC(game, output, frame.at(0));
    gt_core_holder_destroy(game, frame.at(0));
    return output;
}

GT_FUNCTION(0x08A55CA4u, func_08A55CA4, Word, (Game &game, u32 out)) {
    // Creates a named 0x38-byte object and returns it through a smart pointer assigned to a0.
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x38u, 4u);
    func_08A69B3C(game, frame.at(0u), 0x08CAF740u);
    func_08A52660(game, object, frame.at(0u));
    func_08A69D68(game, frame.at(0u));
    put(game, object, 0x08CB7F98u);
    put(game, frame.at(4u), object);
    func_08A52AB0(game, frame.at(8u), frame.at(4u));
    if (out != frame.at(8u)) gt_core_holder_reset(game, out, word(game, frame.at(8u)));
    return gt_core_holder_destroy(game, frame.at(8u));
}

// 0x08A55D40: 0x08A725A0(a0) then the vtable 0x08CD20C0 at +0.
GT_FUNCTION(0x08A55D40u, func_08A55D40, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A725A0(game, self, a1);
    put(game, self, 0x08CD20C0u);
    return 0x08CD20C0u;
}

GT_FUNCTION(0x08A55D70u, func_08A55D70, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08A725A0(game, self, a1);
    put(game, self, 0x08CD20C0u);
}

// func_08A55DA0(this, x, y): func_08A565C0(object, func_08A5D444(this), y) for the object func_08A57854(&t,
// x) gives.
GT_FUNCTION(0x08A55DA0u, func_08A55DA0, Void, (Game &game, u32 self, u32 x, u32 y)) {
    Frame frame(game, 0x20u);
    (void)func_08A57854(game, frame.at(0u), x);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 key = func_08A5D444(game, self);
    (void)func_08A565C0(game, object, key, y);
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A55E14u, func_08A55E14, Void, (Game &game, u32 self, u32 a1)) {
    const u32 x = false ? static_cast<u32>(static_cast<s32>(static_cast<s8>(a1))) : a1;
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 20u, 4u);
    (void)func_08A55D70(game, object, x);
    put(game, frame.at(0u), object);
    func_08A7263C(game, self, frame.at(0u));
}

GT_FUNCTION(0x08A55E74u, func_08A55E74, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7263C(game, a0, a1);
}

GT_FUNCTION(0x08A55E7Cu, func_08A55E7C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7263C(game, a0, a1);
}

GT_FUNCTION(0x08A55E84u, func_08A55E84, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7264C(game, a0, a1);
}

GT_FUNCTION(0x08A55E8Cu, func_08A55E8C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A7264C(game, a0, a1);
}

GT_FUNCTION(0x08A55E94u, func_08A55E94, Word, (Game &game, u32 self, u32 out, u32 key)) {
    // Formats the value for a0 through two temporaries and assigns the string to a1.
    Frame frame(game, 0x30u);
    func_08A57854(game, frame.at(0u), key);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A5D444(game, self);
    func_08A56630(game, frame.at(4u), object, value);
    if (out != frame.at(4u)) gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A55F90u, func_08A55F90, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD20C0u);
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08A55FA0u, func_08A55FA0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD20C0u);
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08A55FB0u, func_08A55FB0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD20C0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08A55FECu, func_08A55FEC, Word, (Game &game)) {
    return word(game, 0x08CF6E24u);
}

GT_FUNCTION(0x08A55FF8u, func_08A55FF8, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A56000u, func_08A56000, Void, (Game &game, u32 a0, u32 a1)) {
    gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x08A56008u, func_08A56008, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08A56010u, func_08A56010, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x08A561A0u, func_08A561A0, Word, (Game &game)) {
    return func_08A55FEC(game);
}

GT_FUNCTION(0x08A561A8u, func_08A561A8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6E24u, answer);
    return result;
}

GT_FUNCTION(0x08A561CCu, func_08A561CC, Word, (Game &game)) {
    put(game, 0x08CF6E24u, 0u);
    return ((0x08CF6E24u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A561D8u, func_08A561D8, Void, (Game &)) {
}

GT_FUNCTION(0x08A561E0u, func_08A561E0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6E10u, 0x08CAF780u, 0x20u, 0x08A561A8u, 0x08A582C4u, 0x08A561CCu);
    }
    return 0xFFFFu;
}

// Complement of the value the virtual at +0x158 writes (asserts the object exists).
GT_FUNCTION(0x08A5629Cu, func_08A5629C, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, frame.at(0u), 0u);
    const u32 object = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 target = word(game, table + 0x158u);
    low_word_before(game, table); call_address(game, target, {object, frame.at(0u)});
    return ~word(game, frame.at(0u));
}

GT_FUNCTION(0x08A562F0u, func_08A562F0, Word, (Game &game, u32 answer, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x128u), {answer, object, holder});
    return answer;
}

// func_08A56358(this) -> 0 when the +0x14 object's virtual +0x160 holds, else whether its +0x164 is false.
GT_FUNCTION(0x08A56358u, func_08A56358, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const auto object_of = [&] {
        const u32 object = word(game, self + 0x14u);
        if (object == 0u) (void)gt_core_null_object_check(game);
        return object;
    };
    u32 object = object_of();
    if (call_pointer(game, word(game, word(game, object) + 0x160u), {object}).v0 != 0u) {
        return 0u;
    }
    object = object_of();
    return call_pointer(game, word(game, word(game, object) + 0x164u), {object}).v0 == 0u ? 1u : 0u;
}

GT_FUNCTION(0x08A563E8u, func_08A563E8, Word, (Game &game, u32 answer, u32 holder)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x14Cu), {answer, object, holder});
    return answer;
}

GT_FUNCTION(0x08A56450u, func_08A56450, Word, (Game &game, u32 self, u32 x)) {
    const u32 object = word(game, x + 20u);
    Frame frame(game, 0x10u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, word(game, word(game, object) + 364u), {object, x}).v0;
    (void)func_08A851CC(game, self, value);
    return self;
}

// func_08A564C0(this): the virtual +0x168 of the object at +0x14 (func_08A5BB7C(message) when null; tail call).
GT_FUNCTION(0x08A564C0u, func_08A564C0, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 20u);
    if (object == 0u) {
        Frame frame(game, 0x10u);
        (void)gt_core_null_object_check(game);
    }
    call_address(game, word(game, word(game, object) + 360u), {object});
}

// func_08A5657C(this): the virtual +0x168 of the object at +0x14 (func_08A5BB7C(message) when null; tail call).
GT_FUNCTION(0x08A5657Cu, func_08A5657C, Void, (Game &game, u32 a0)) {
    const u32 object = word(game, a0 + 20u);
    if (object == 0u) {
        Frame frame(game, 0x10u);
        (void)gt_core_null_object_check(game);
    }
    call_address(game, word(game, word(game, object) + 360u), {object});
}

GT_FUNCTION(0x08A5677Cu, func_08A5677C, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_08A5670C(game, a0, a1, a2);
}

GT_FUNCTION(0x08A567FCu, func_08A567FC, Word, (Game &game, u32 self, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    func_08A56784(game, self, a1, a2);
    return self;
}

// func_08A56884(holder *out, x) -> out: the virtual +0x128(out, x's object +0x14, x).
GT_FUNCTION(0x08A56884u, func_08A56884, Void, (Game &game, u32 out, u32 x)) {
    const u32 object = word(game, x + 20u);
    Frame frame(game, 0x10u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 296u), {out, object, x});
}

// func_08A568EC(this, a, b): func_08A76E3C(this, a, b); while *a is still empty, the virtual +0x10C (a, b)
// of the object at +0x14. When *a is already set the function returns it (the `lw v0, 0(s1)` the test reads: batch 95's real-time
// full gate hit that path once, on the options route, and the original's v0 was *a where this returned the call's result).
GT_FUNCTION(0x08A568ECu, func_08A568EC, Word, (Game &game, u32 self, u32 a, u32 b)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        func_08A76E3C(game, self, a, b);
        answer = word(game, a); result = answer;
        if (answer != 0u) return result;
        if (word(game, self + 0x14u) == 0u) (void)gt_core_null_object_check(game);
    }
    const u32 object = word(game, self + 0x14u);
    low_word_before(game, word(game, object)); answer_2 = word(game, object);
    low_word_before(game, answer_2);
    return call_address(game, word(game, answer_2 + 0x10Cu), {object, a, b}).v0;
}

GT_FUNCTION(0x08A56B28u, func_08A56B28, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_08A561A0(game);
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

// func_08A56E8C(out, a, holder) -> out: func_08A56630(out, a, the key the held object's virtual +0x5C builds).
GT_FUNCTION(0x08A56E8Cu, func_08A56E8C, Word, (Game &game, u32 out, u32 a, u32 a2)) {
    const u32 object = word(game, a2);
    Frame frame(game, 0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    call_pointer(game, word(game, word(game, object) + 0x5Cu), {frame.at(0u), object});
    (void)func_08A56630(game, out, a, frame.at(0u));
    (void)func_08A69D68(game, frame.at(0u));
    return out;
}

// 0x08A57784 (a0 = this, a1, a2, a3): the vtable, the two sub-objects at +0x14 and +0x18, and the word a3 at +0x1C.
GT_FUNCTION(0x08A57784u, func_08A57784, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CB7730u);
    func_08A52A98(game, self + 0x14u, a1);
    result = func_08A56010(game, self + 0x18u, a2);
    put(game, self + 0x1Cu, a3);
    return result;
}

GT_FUNCTION(0x08A577F4u, func_08A577F4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A577FCu, func_08A577FC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A57804u, func_08A57804, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A5780Cu, func_08A5780C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A57814u, func_08A57814, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A56B28(game, out, source);
}

GT_FUNCTION(0x08A57854u, func_08A57854, Void, (Game &game, u32 out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A56B28(game, out, source);
}

GT_FUNCTION(0x08A579E4u, func_08A579E4, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A579F0u, func_08A579F0, Word, (Game &game, u32 a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

// Resets the two strings at +0x14 and +0x18 (loading a default source when none) and refreshes the object.
GT_FUNCTION(0x08A579FCu, func_08A579FC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const u32 first = self + 0x14u;
    const u32 second = self + 0x18u;
    if (word(game, self + 0x1Cu) == 0u) {
        func_08A76AA0(game, frame.at(0x8u));
        func_08A56824(game, self, frame.at(0x8u));
        gt_core_holder_destroy(game, frame.at(0x8u));
    }
    func_08A52AA8(game, frame.at(0x4u), 0x08CF6ED8u);
    if (first != frame.at(0x4u)) gt_core_holder_reset(game, first, word(game, frame.at(0x4u)));
    gt_core_holder_destroy(game, frame.at(0x4u));
    func_08A56000(game, frame.at(0x0u), 0x08CF6ED8u);
    if (second != frame.at(0x0u)) gt_core_holder_reset(game, second, word(game, frame.at(0x0u)));
    gt_core_holder_destroy(game, frame.at(0x0u));
    put(game, self + 0x1Cu, 0u);
    func_08A77FF8(game, self);
}

// 0x08A57AD4 (a0 = self, a1, a2, a3): as 0x08A5DE78, with the incoming a1 passed to the constructor.
GT_FUNCTION(0x08A57AD4u, func_08A57AD4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    const u32 block = func_08A5BC20(game, 0x20u, 4u);
    func_08A57714(game, block, a1, a2, a3);
    put(game, sp, block);
    return func_08A76AB4(game, self, sp);
}

// 0x08A57EE0 (a0 = object): vtable 0x08CD2100; if the hook at +0x14 is set, v0 = the member at +0xC and, when that is
// set, the hook is called with it; then a tail call 0x08A5BB5C with the object.
GT_FUNCTION(0x08A57EE0u, func_08A57EE0, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 hook = word(game, self + 0x14u);
    put(game, self, 0x08CD2100u);
    if (hook != 0u) {
        const u32 member = word(game, self + 0xCu);
        low_word_before(game, member);
        if (member != 0u) call_address(game, hook, {member});
    }
    frame.close();
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x08A57F2Cu, func_08A57F2C, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        {
            const u32 handler = word(game, self + 0x14u);
            put(game, self, 0x08CD2100u);
            if (handler != 0u) {
                const u32 object = word(game, self + 0xCu);
                if (object != 0u) call_pointer(game, handler, {object});
            }
        }
    }
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x08A57FD4u, func_08A57FD4, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CB7730u);
        gt_core_holder_destroy(game, self + 0x18u);
        gt_core_holder_destroy(game, self + 0x14u);
    }
    return func_08A780B0(game, self);
}

} // namespace gt::game
