// Functions from 08A40000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/08A4.hpp"
#include "gt/types/08B8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A40024u, func_08A40024, Word, (Game &game, Ptr<Object_08A3EB50> self)) {
    self->f0 = 0x08CD1190u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A40034u, func_08A40034, Word, (Game &game, Ptr<Object_08A3EB50> self)) {
    self->f0 = 0x08CD1190u;
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A40044u, func_08A40044, Void, (Game &game, Ptr<Object_08A3EB50> self)) {
    self->f0 = 0x08CD1190u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A780B0u, {self});
    }
    func_08A5BC54(game, self);
}

// 0x08A40104: stores the vtable 0x08CD12A0, releases the shared string at +0x108, then calls 0x08A780B0(self).
GT_FUNCTION(0x08A40104u, func_08A40104, Word, (Game &game, Ptr<Object_08A40080> a0)) {
    Frame frame(game, 0x20u);
    {
        const Ptr<Object_08A40080> self = a0;
        const u32 characters = self->f108;
        const u32 header = characters - 0xCu;
        self->f0 = 0x08CD12A0u;
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    }
}

// 0x08A40178: the release_inner_block shape with link 0x108, vtable 0x08CD12A0, finish 0x08A780B0.
GT_FUNCTION(0x08A40178u, func_08A40178, Word, (Game &game, Ptr<Object_08A40080> self)) {
    Frame frame(game, 0x20u);
    const u32 inner = self->f108;
    const u32 block = inner - 0xCu;
    self->f0 = 0x08CD12A0u;
    if (block != 0x08D74FD0u) {
        const s32 status = static_cast<s32>(func_08B60804(game, inner - 4u, 0xFFFFFFFFu));
        if (status <= 0) func_08B8542C(game, block);
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A401ECu, func_08A401EC, Void, (Game &game, Ptr<Object_08A40080> self)) {
    {
        Frame frame(game, 0x10u);
        func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
        self->f0 = 0x08CD12A0u;
        self->f14 = 0u;
        func_08B88F44(game, self + 0x108u, 0x08CF6848u);
    }
    func_08B215B8(game, self + 0x18u, 0u, 0u, 0u, 0u);
}

GT_FUNCTION(0x08A40244u, func_08A40244, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A40080> object = func_08A5BC20(game, 0x10Cu, 0x4u);
    func_08A401EC(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A40294u, func_08A40294, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A40244(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// 0x08A402D4 (size 0x10C): func_08A401EC, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A402D4u, func_08A402D4, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A40080> object = func_08A5BC20(game, 0x10Cu, 4u);
    func_08A401EC(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

// 0x08A40324 (a0 = self): 0x08A76ACC(self); vtable 0x08CD12A0; self+0x14 = 0; 0x08B88F44(self+0x108, 0x08CF6848);
// tail call 0x08B215B8(self+0x18, 0, 0, 0, 0): a0-a3 and t0 carry the arguments.
GT_FUNCTION(0x08A40324u, func_08A40324, Word, (Game &game, Ptr<Object_08A40080> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD12A0u;
    self->f14 = 0u;
    func_08B88F44(game, self + 0x108u, 0x08CF6848u);
    frame.close();
    return func_08B215B8(game, self + 0x18u, 0u, 0u, 0u, 0u);
}

// Opens a widget: runs its virtual hook with a name, swaps its resource and registers three handlers.
GT_FUNCTION(0x08A40524u, func_08A40524, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0880FA20_table> table = self->f0;
    const u32 hook = table->f108;
    func_08B85EB8(game, frame.at(4u), 0x08CADA84u, frame.at(1u));
    call_address(game, hook, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
    }
    const Ptr<Object_08808D54> resource = func_08A76A94(game);
    if (resource != 0u) gt_core_object_retain_weak(game, resource);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, resource);
    func_08B8D51C(game, self, 0x08CADAA8u, 0x08A3FAD8u, 0u);
    func_08B8D51C(game, self, 0x08CADAB0u, 0x08A3FB80u, 0u);
    return func_08B8D51C(game, self, 0x08CADAF0u, 0x08A406E4u, 0u);
}

GT_FUNCTION(0x08A40AD0u, func_08A40AD0, Word, (Game &game)) {
    return word(game, 0x08CF6878u);
}

GT_FUNCTION(0x08A40ADCu, func_08A40ADC, Word, (Game &game)) {
    return word(game, 0x08CF6860u);
}

GT_FUNCTION(0x08A40AE8u, func_08A40AE8, Word, (Game &game)) {
    return func_08A40AD0(game);
}

GT_FUNCTION(0x08A40AF0u, func_08A40AF0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6878u, answer);
    return result;
}

GT_FUNCTION(0x08A40B14u, func_08A40B14, Word, (Game &game)) {
    put(game, 0x08CF6878u, 0u);
    return ((0x08CF6878u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A40B20u, func_08A40B20, Word, (Game &game)) {
    return func_08A40ADC(game);
}

GT_FUNCTION(0x08A40B28u, func_08A40B28, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6860u, answer);
    return result;
}

GT_FUNCTION(0x08A40B4Cu, func_08A40B4C, Word, (Game &game)) {
    put(game, 0x08CF6860u, 0u);
    return ((0x08CF6860u + 0x8000u) & 0xFFFF0000u);
}

// func_08A40BF8(this) -> the number of words between +0x14 and +0x18 (a vector's size).
GT_FUNCTION(0x08A40BF8u, func_08A40BF8, Word, (Game &game, Ptr<Object_08A40BF8> a0)) {
    Ptr<Object_08808608> kept_v1 = 0u;
    kept_v1 = a0->f14;
    return static_cast<u32>(static_cast<s32>(a0->f18 - kept_v1) >> 2);
}

GT_FUNCTION(0x08A40C0Cu, func_08A40C0C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A40C14u, func_08A40C14, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A40C1Cu, func_08A40C1C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A40C24u, func_08A40C24, Void, (Game &game, u32 a0, Ptr<Object_08808608> a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A40C2Cu, func_08A40C2C, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A40C34u, func_08A40C34, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A40C3Cu, func_08A40C3C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A40C44u, func_08A40C44, Void, (Game &game, Ptr<Object_08808608> a0, Ptr<Object_08808608> a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A40C4Cu, func_08A40C4C, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A40C4C_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A40B20(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A40CF8u, func_08A40CF8, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A40C4C(game, out, source);
}

GT_FUNCTION(0x08A40D38u, func_08A40D38, Word, (Game &game, Ptr<Object_08808608> slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, slot, 0x08CF6ED8u);
    }
    return func_08A40C4C(game, slot, object);
}

GT_FUNCTION(0x08A40D78u, func_08A40D78, Word, (Game &game, u32 self, Ptr<Object_08A40D78_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A40B20(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A40DE4u, func_08A40DE4, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A40DE4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A40AE8(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return 1u;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    u32 holds = 0u;
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
        holds = 1u;
    }
    gt_core_holder_destroy(game, made);
    return holds;
}

GT_FUNCTION(0x08A40E90u, func_08A40E90, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A40DE4(game, out, source);
}

GT_FUNCTION(0x08A40ED0u, func_08A40ED0, Word, (Game &game, Ptr<Object_08808608> object, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, object, 0x08CF6ED8u);
    }
    return func_08A40DE4(game, object, argument_value);
}

GT_FUNCTION(0x08A40F10u, func_08A40F10, Word, (Game &game, u32 self, Ptr<Object_08A40F10_1> arg)) {
    Frame frame(game, 0x10u);
    const u32 record = arg->f0;
    u32 result = 0u;
    if (record != 0u) {
        const u32 found = func_08A40AE8(game);
        if (gt_game_isInstanceOf(game, record, found) != 0u) {
            gt_core_holder_reset(game, self, arg->f0);
            result = 1u;
        }
    }
    return result;
}

GT_FUNCTION(0x08A41088u, func_08A41088, Void, (Game &game, Ptr<Object_08A41088> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    const Ptr<Object_08A41088_tail> tail = address_of(self->f14);
    self->f0 = 0x08CB89B8u;
    self->f14.f0 = 0u;
    tail->f8 = 0u;
    tail->f4 = 0u;
}

GT_FUNCTION(0x08A410C8u, func_08A410C8, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A41088> object = func_08A5BC20(game, 0x20u, 0x4u);
    func_08A41088(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// 0x08A41118 (size 0x20): func_08A41088, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A41118u, func_08A41118, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A41088> object = func_08A5BC20(game, 0x20u, 4u);
    func_08A41088(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

// 0x08A41168 (a0 = this): base constructor 0x08A76ACC, then its own vtable at +0 and +0x14 / +0x18 / +0x1C cleared;
// v0 is left holding the vtable.
GT_FUNCTION(0x08A41168u, func_08A41168, Word, (Game &game, Ptr<Object_08A41088> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CB89B8u;
    const Ptr<Object_08A41088_tail> link = address_of(self->f14); // v1 = s0 + 0x14, the base of the three cleared words
    self->f14.f0 = 0u;
    link->f8 = 0u;
    link->f4 = 0u;
    return 0x08CB89B8u;
}

// 0x08A411A8 (a0 = object with a word vector at +0x14/+0x18, a1 = holder pointer, a2 = a value): the holder's
// index (virtual +0x3C) picks an element of the vector (each 4 bytes); a negative index leaves v0 = the index
// and an index past the end leaves v0 = the vector's begin (the asm's v0 at that point); otherwise
// func_08A40E90(sp, a2) fills a value object that func_08A5BAD8 assigns to the element unless it is the frame
// address, and func_08A5B9EC releases it.
GT_FUNCTION(0x08A411A8u, func_08A411A8, Word, (Game &game, Ptr<Object_08A41088> self, Ptr<Object_08A411A8_1> holder_ref, u32 argument_value)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    const Ptr<Object_08A411A8_holder> holder = holder_ref->f0;
    if (holder == 0u) gt_core_null_object_check(game);
    const s32 index = static_cast<s32>((result = call_pointer(game, holder->f0->f3C, {holder}).v0));
    if (index < 0) return result;
    const u32 begin = self->f14.f0;
    const u32 end = self->f14.f4;
    const u32 element = begin + (static_cast<u32>(index) << 2);
    const s32 count = static_cast<s32>(end - begin) >> 2;
    if (!(index < count)) {
        return begin;
    }
    func_08A40E90(game, frame.at(0u), argument_value);
    if (element != frame.at(0u)) gt_core_holder_reset(game, element, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// func_08A41258(out, source, i) -> out: func_08A40C24(out, &element i of source's vector at +0x14) for a
// valid i, else func_08A40C14(out, kLookupTable).
GT_FUNCTION(0x08A41258u, func_08A41258, Void, (Game &game, u32 out, Ptr<Object_08A40BF8> source, u32 a2)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    const auto i = static_cast<s32>(a2);
    const Ptr<Object_08808608> begin = source->f14;
    Frame frame(game, 0x10u);
    if (i >= 0 && i < (static_cast<s32>(source->f18 - begin) >> 2))
        (void)func_08A40C24(game, out, begin + (a2 << 2));
    else
        (void)func_08A40C14(game, out, kLookupTable);
}

// func_08A412C4(value *out, a, holder) -> out: out = func_08A41258(a, the held object's virtual +0x3C).
GT_FUNCTION(0x08A412C4u, func_08A412C4, Word, (Game &game, Ptr<Object_08A41088> out, Ptr<Object_08A40BF8> a, Ptr<Object_08A412C4_2> a2)) {
    const Ptr<Object_08A412C4_object> object = a2->f0;
    Frame frame(game, 0x20u);
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 other = call_pointer(game, object->f0->f3C, {object}).v0;
    (void)func_08A41258(game, frame.at(0u), a, other);
    (void)func_08A76ABC(game, out, frame.at(0u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    return out;
}

GT_FUNCTION(0x08A4148Cu, func_08A4148C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A410C8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// func_08A414CC(holder *out): out = an int value (func_08A85B1C) of func_08A40BF8 of the object
// func_08A40CF8 gives.
GT_FUNCTION(0x08A414CCu, func_08A414CC, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A40CF8(game, frame.at(0u), a1);
    const Ptr<Object_08A40BF8> object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_integer_object(game, frame.at(4u), func_08A40BF8(game, object));
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08A41554 (a0 = object returned and read at +0, a1 = list): walks the list from *(a1+0x38) to the sentinel
// a1+0x30; for each node builds a temporary from its +0x10 and pushes it into the vector at (*(a0))+0x14.
GT_FUNCTION(0x08A41554u, func_08A41554, Void, (Game &game, Ptr<Object_08808608> self, Ptr<Object_08A40FB0_1> container)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    func_08A98A70(game, self);
    Ptr<Object_08A41554_node> node = word(game, container + 0x38u);
    const u32 sentinel = container + 0x30u;
    while (node != sentinel) {
        const Ptr<Object_08A8220C> object = self->f0[0u];
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08B8A03C> member = address_of(object->f14);
        func_08A6D2D4(game, sp, address_of(node->f10));
        bool empty_slot = false;  // begin == 0: a1 / a2 = sp stay set from the branch delay slots until 0x08A5B9EC
        const Ptr<Object_08B859C4_1> begin = member->f4;
        const u32 end = member->f8;
        if (begin != end) {
            if (begin != 0u) {
                func_08A76ABC(game, begin, sp);  // a2 = sp is set in the beq's delay slot
                member->f4 = member->f4 + 4u;
            } else {
                member->f4 = 4u;
                empty_slot = true;
            }
        } else {
            func_08B8A03C(game, member, begin, sp);  // a1 = the vector begin, a2 = sp (delay slot)
        }
        if (empty_slot) gt_core_holder_destroy(game, sp);
        else gt_core_holder_destroy(game, sp);
        node = func_08B5F16C(game, node);
    }
}

GT_FUNCTION(0x08A416BCu, func_08A416BC, Void, (Game &game, Ptr<Object_08808608> self, Ptr<Object_08A40FB0_1> source)) {
    Frame frame(game, 0x30u);
    const u32 temporary = frame.at(0u);
    const u32 sentinel = source + 0x18u;
    (void)func_08A98A70(game, self);
    Ptr<Object_08A416BC_node> node = pointer_cast<Object_08A416BC_node>(source->f14.f4.f8.f0);
    if (node != sentinel) {
        do {
            const Ptr<Object_08A8220C> holder = self->f0[0u];
            if (holder == 0u) (void)gt_core_null_object_check(game);
            const Ptr<Object_08B8A03C> vector = address_of(holder->f14);
            (void)func_08A6D2D4(game, temporary, address_of(node->f10));
            const Ptr<Object_08B859C4_1> end = vector->f4;
            const u32 limit = vector->f8;
            if (end == limit) {
                (void)func_08B8A03C(game, vector, end, temporary);
            } else {
                if (end != 0u) (void)func_08A76ABC(game, end, temporary);
                vector->f4 = vector->f4 + 4u;
            }
            (void)gt_core_holder_destroy(game, temporary);
            node = func_08B5F16C(game, node);
        } while (node != sentinel);
    }
}

// func_08A41B28(holder *out): out = func_08A419E0 of the map func_08A40E90 gives (asserting 0x08CADBFC).
GT_FUNCTION(0x08A41B28u, MDomNode_getAttributeMap, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A40E90(game, frame.at(0u), a1);
    const Ptr<Object_08A418CC> map = word(game, frame.at(0u));
    if (map == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A419E0(game, frame.at(4u), map);
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Builds a child through the object's virtual factory from a string and installs it with its callbacks.
GT_FUNCTION(0x08A4221Cu, func_08A4221C, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x30u);
    const u32 factory = self->f0->f108;
    func_08B85EB8(game, frame.at(0x4u), 0x08CADBCCu, frame.at(0x1u));
    call_pointer(game, factory, {self, frame.at(0x4u)});
    const u32 text = word(game, frame.at(0x4u));
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const u32 count = func_08B60804(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(count) <= 0) func_08B8542C(game, rep);
    }
    func_08B8850C(game, self, 0x08CF6F14u, 0x08A4148Cu);
    const Ptr<Object_08808D54> child = func_08A76A94(game);
    if (child != 0u) gt_core_object_retain_weak(game, child);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, child);
    func_08B87108(game, self, 0x08CADCF8u, 0x08A41414u);
    func_08B87108(game, self, 0x08CADCCCu, 0x08A424A0u);
    func_08B87108(game, self, 0x08CADCD4u, 0x08A424A0u);
    return func_08B8D51C(game, self, 0x08CADD00u, 0x08A414CCu, 0u);
}

// 0x08A42370 (a0 = the object, a1 = a source, a2 / a3 = two values passed on; returns a0): the object's first word is set to the link
// 0x08D74FDC (the sentinel 0x08D74FD0 + 0xC). Then, for each index below the count 0x08A40BF8(source) returns: 0x08A41258 fills a pointer
// (frame+4), a null pointer is reported through 0x08A5BB7C, 0x08A425E4 works on that pointer with a2 / a3, and 0x08B89054 on the object and
// frame+8. A node in frame+8 that is not the sentinel goes through 0x08B60804 and, when that returns 0 or less, 0x08B8542C. 0x08A5B9EC
// closes each index.
GT_FUNCTION(0x08A42370u, func_08A42370, Void, (Game &game, Ptr<Object_08A42370> self, Ptr<Object_08A40BF8> source, Ptr<u32> arg2, u32 arg3)) {
    const u32 sentinel = 0x08D74FD0u;
    Frame frame(game, 0x40u);
    self->f0 = sentinel + 0xCu;
    u32 index = 0u;
    for (;;) {
        const u32 count = func_08A40BF8(game, source);
        const u32 current = index;
        index += 1u;
        if (static_cast<s32>(current) >= static_cast<s32>(count)) break;
        func_08A41258(game, frame.at(4u), source, current);
        const Ptr<Object_08A40FB0_1> pointer = word(game, frame.at(4u));
        if (pointer == 0u) gt_core_null_object_check(game);
        func_08A425E4(game, frame.at(8u), pointer, arg2, arg3);
        func_08B89054(game, pointer_cast<Object_08B89054>(self), frame.at(8u));
        const u32 node = word(game, frame.at(8u));
        const u32 cell = node - 0xCu;
        if (cell != sentinel) {
            const u32 released = func_08B60804(game, node - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(released) <= 0) func_08B8542C(game, cell);
        }
        gt_core_holder_destroy(game, frame.at(4u));
    }
}

GT_FUNCTION(0x08A431F8u, func_08A431F8, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A418CC> object = func_08A5BC20(game, 0x48u, 0x4u);
    func_08A43180(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A43248u, func_08A43248, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A431F8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// 0x089A4070: a list head at +0x13C (self-linked), a frame record {vtable 0x08CCE7C0, this} handed to the virtual at slot 0x134,
// then func_089A3868(this, 1, 0.0, 0.0) unless func_089A3130(this) answers non-zero.
// 0x089FD8B0: vtable at +0, then for each node of the list at this + 4 (head at +8): the payload at node+0x14 gets its virtual
// (slot 4); the node is stepped by func_08B5F100. Tail call func_08BF913C(this + 4, this + 0xC's last word).
// 0x08A436A0: scope: func_08A431F8 fills the frame slot, null-checked; func_08B855E0(object + 0x44, a2); func_08A42F54(a0, a1, slot); slot destroyed.
GT_FUNCTION(0x08A436A0u, func_08A436A0, Void, (Game &game, Ptr<Object_08A418CC> self, Ptr<Object_08808608> second, Ptr<Object_08808608> third)) {
    Frame frame(game, 0x30u);
    func_08A431F8(game, frame.at(0));
    const Ptr<Object_08A436A0_object> object = word(game, frame.at(0));
    if (object == 0u) gt_core_null_object_check(game);
    func_08B855E0(game, address_of(object->f44), third);
    func_08A42F54(game, self, second, frame.at(0));
    gt_core_holder_destroy(game, frame.at(0));
}

// 0x08A43BC8 (size 0x48): func_08A43180, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A43BC8u, func_08A43BC8, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A418CC> object = func_08A5BC20(game, 0x48u, 4u);
    func_08A43180(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

// 0x08A43C18 (a0 = this): the vtable, the two list headers at +0x14 and +0x2C pointing at their own fields, +0x44 = 0x08D74FDC.
GT_FUNCTION(0x08A43C18u, func_08A43C18, Word, (Game &game, Ptr<Object_08A418CC> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CB88A8u;
    const Ptr<Object_0896BF44> head1 = address_of(self->f14);
    const Ptr<Object_08B87B60> head2 = self + 0x2Cu;
    const Ptr<Object_08B5F174> node1 = address_of(self->f14.f4);
    const u32 node2 = self + 0x30u;
    head1->f4.f10.f0 = 0u;
    head1->f4.fC.f0 = node1;
    head1->f4.f0 = 0u;
    head1->f4.f4.f0 = 0u;
    head1->f4.f8.f0 = node1;
    head2->f10 = node2;
    head2->f4 = 0u;
    head2->f14 = 0u;
    head2->f8 = 0u;
    head2->fC = node2;
    put(game, self + 0x44u, 0x08D74FDCu);
    return 0x08D74FDCu;
}

GT_FUNCTION(0x08A43C90u, func_08A43C90, Word, (Game &game)) {
    return word(game, 0x08CF6894u);
}

GT_FUNCTION(0x08A43C9Cu, func_08A43C9C, Word, (Game &game)) {
    return func_08A43C90(game);
}

GT_FUNCTION(0x08A43CA4u, func_08A43CA4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6894u, answer);
    return result;
}

GT_FUNCTION(0x08A43CC8u, func_08A43CC8, Word, (Game &game)) {
    put(game, 0x08CF6894u, 0u);
    return ((0x08CF6894u + 0x8000u) & 0xFFFF0000u);
}

// 0x08A43CD4: 0x08A76ACC(a0) then the vtable 0x08CD0E60 at +0.
GT_FUNCTION(0x08A43CD4u, func_08A43CD4, Word, (Game &game, Ptr<Object_08A43CD4> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD0E60u;
    return 0x08CD0E60u;
}

// 0x08A43D04: the same body as 0x08A43CD4 (a second constructor of the same class).
GT_FUNCTION(0x08A43D04u, func_08A43D04, Word, (Game &game, Ptr<Object_08A43CD4> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CD0E60u;
    return 0x08CD0E60u;
}

GT_FUNCTION(0x08A43D34u, func_08A43D34, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6880u, 0x08CADD30u, 0x14u, 0x08A43CA4u, 0x08A443D4u, 0x08A43CC8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A43D90u, func_08A43D90, Word, (Game &game, u32 out, Ptr<Object_08A43D90_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A43C9C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A43EA8u, func_08A43EA8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A43EB0u, func_08A43EB0, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A43EB8u, func_08A43EB8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A43EC0u, func_08A43EC0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A43EC8u, func_08A43EC8, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A43DFC(game, out, source);
}

GT_FUNCTION(0x08A43F08u, func_08A43F08, Word, (Game &game, Ptr<Object_08808608> slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, slot, 0x08CF6ED8u);
    }
    return func_08A43DFC(game, slot, object);
}

GT_FUNCTION(0x08A43F48u, func_08A43F48, Word, (Game &game, Ptr<Object_08808608> a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x08A43F54u, func_08A43F54, Word, (Game &game, Ptr<Object_08808608> a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

} // namespace gt::game
