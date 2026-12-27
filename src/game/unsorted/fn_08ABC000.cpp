// Functions from 08ABC000 on, in address order.
#include "gt/types/0886.hpp"
#include "gt/types/08A1.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/08AD.hpp"
#include "gt/types/08B1.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08ABC008u, func_08ABC008, Void, (Game &game, Ptr<Object_08ABBFD8> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x54u, {object, holder});
}

GT_FUNCTION(0x08ABC034u, func_08ABC034, Void, (Game &game, Ptr<Object_08ABBEF8> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const Ptr<Object_08ABBEF8_object> object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x58u, {object, holder, a1});
}

GT_FUNCTION(0x08ABC10Cu, func_08ABC10C, Void, (Game &game, Ptr<Object_08ABC10C> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x68u, {object, holder});
}

// func_08ABC138(holder) -> the virtual at +0x6C of *holder (object, holder), 0 when either is null.
GT_FUNCTION(0x08ABC138u, func_08ABC138, Word, (Game &game, Ptr<Object_08ABBEF8> holder)) {
    const Ptr<Object_08ABBEF8_object> object = holder != 0u ? Ptr<Object_08ABBEF8_object>(holder->f0) : nullptr;
    if (object == 0u) return 0u;
    Frame frame(game, 0x10u);
    return call_pointer(game, object->f0->f6C, {object, holder}).v0;
}

GT_FUNCTION(0x08ABC17Cu, func_08ABC17C, Void, (Game &game, Ptr<Object_08ABBFD8> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x70u, {object, holder});
}

GT_FUNCTION(0x08ABC1A8u, func_08ABC1A8, Void, (Game &game, Ptr<Object_08ABBEF8> holder)) {
    if (holder == 0u) return;
    const Ptr<Object_08ABBEF8_object> object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x74u, {object, holder});
}

GT_FUNCTION(0x08ABC1D4u, func_08ABC1D4, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    Ptr<Object_08ABC1D4_node> node = word(game, 0x08D7718Cu);
    while (node != 0u) {
        const Ptr<Object_08ABC1D4_obj> obj = node->f4;
        const Ptr<Object_08ABC1D4_vtable> vtable = obj->f0;
        result = call_pointer(game, vtable->fC, {obj}).v0;
        node = node->f0;
    }
    return result;
}

GT_FUNCTION(0x08ABC220u, func_08ABC220, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    Ptr<Object_08ABC220_node> node = word(game, 0x08D7718Cu);
    while (node != 0u) {
        const Ptr<Object_08ABC220_obj> obj = node->f4;
        const Ptr<Object_08ABC220_vtable> vtable = obj->f0;
        result = call_pointer(game, vtable->f10, {obj}).v0;
        node = node->f0;
    }
    return result;
}

GT_FUNCTION(0x08ABC26Cu, func_08ABC26C, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    Ptr<Object_08ABC26C_node> node = word(game, 0x08D7718Cu);
    while (node != 0u) {
        const Ptr<Object_08ABC26C_obj> obj = node->f4;
        const Ptr<Object_08ABC26C_vtable> vtable = obj->f0;
        result = call_pointer(game, vtable->f14, {obj}).v0;
        node = node->f0;
    }
    return result;
}

// func_08ABC2B8(x) -> the first non-zero answer of the registered handlers (list at 0x08D7718C, object
// +0x4, virtual +0x18(x)), else 0.
GT_FUNCTION(0x08ABC2B8u, func_08ABC2B8, Word, (Game &game, u32 x)) {
    Frame frame(game, 0x10u);
    for (Ptr<Object_08ABC2B8_node> node = word(game, 0x08D7718Cu); node != 0u; node = node->f0) {
        const Ptr<Object_08ABC2B8_handler> handler = node->f4;
        if (const u32 answer = call_pointer(game, handler->f0->f18, {handler, x}).v0; answer != 0u) {
            return answer;
        }
    }
    return 0u;
}

// 0x08ABC388 (a0 = needle, a1 = key): walks the list at 0x08D7718C. Per node: the object's virtual at vtable+8 with
// (object, key) answers; 0x08B35FD8(answer, needle) decides, and when it is zero the object's virtual at vtable+0x28
// runs with (object, key) and a non-zero answer ends the walk. v0 = that answer, else 0.
GT_FUNCTION(0x08ABC388u, func_08ABC388, Word, (Game &game, Ptr<u8> needle, u32 key)) {
    Frame frame(game, 0x20u);
    u32 result = 0u;
    Ptr<Object_08ABC388_node> node = word(game, 0x08D7718Cu);
    while (node != 0u) {
        const Ptr<Object_08ABC388_object> object = node->f4;
        const Ptr<Object_08ABC388_vtable> vtable = object->f0;
        const Ptr<u8> answer = call_pointer(game, vtable->f8, {object, key}).v0;
        if (gt_libc_strcmp(game, answer, needle) == 0u) {
            const u32 found = call_pointer(game, object->f0->f28, {object, key}).v0;
            result = found;
            if (found != 0u) break;
        }
        node = node->f0;
    }
    return result;
}

// func_08ABC430(key, a, b) -> whether a listener (list at 0x08D7718C) answers its virtual +0x34 (key, a,
// b); otherwise a = 0, b = -1.
GT_FUNCTION(0x08ABC430u, func_08ABC430, Word, (Game &game, u32 key, Ptr<u32> a, Ptr<u32> b)) {
    Frame frame(game, 0x20u);
    for (Ptr<Object_08ABC430_node> node = word(game, 0x08D7718Cu); node != 0u; node = node->f0) {
        const Ptr<Object_08ABC430_listener> listener = node->f4;
        if (call_pointer(game, listener->f0->f34, {listener, key, a, b}).v0 != 0u) {
            return 1u;
        }
    }
    *a = 0u;
    *b = 0xFFFFFFFFu;
    return 0u;
}

// func_08ABC4C4(key, x, pan, pitch, volume): plays the sound key names (func_08ABC430 / func_08ABBE00) with pan
// (and 1), pitch, volume and x (func_08ABBF54, func_08ABBF80, func_08ABBFAC, func_08ABBFD8), func_08ABC008 and
// func_08ABC17C.
GT_FUNCTION(0x08ABC4C4u, func_08ABC4C4, Void, (Game &game, u32 key, u32 x, float pan, float pitch, float volume)) {
    u32 answer = 0u;
    Frame frame(game, 0x30u);
    answer = func_08ABC430(game, key, frame.at(0u), frame.at(4u));
    if (answer == 0u) return;
    const Ptr<Object_08ABBFD8> voice = func_08ABBE00(game, word(game, frame.at(0u)), word(game, frame.at(4u)));
    if (voice == 0u) return;
    (void)func_08ABBF54(game, pointer_cast<Object_08ABBF54>(voice), pan, 1.0f);
    (void)func_08ABBF80(game, pointer_cast<Object_08ABBF80>(voice), pitch);
    (void)func_08ABBFAC(game, pointer_cast<Object_08ABBFAC>(voice), volume);
    (void)func_08ABBFD8(game, voice, x);
    (void)func_08ABC008(game, voice);
    func_08ABC17C(game, voice);
}

GT_FUNCTION(0x08ABC584u, func_08ABC584, Void, (Game &game, Ptr<Object_08ABC584> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x2Cu, {object, holder});
}

// func_08ABC608(holder, x) -> the held object's virtual +0x1C(holder, x), 0 without one.
GT_FUNCTION(0x08ABC608u, func_08ABC608, Word, (Game &game, Ptr<Object_08ABC608> holder, u32 a1)) {
    if (holder == 0u) return 0u;
    const Ptr<Object_08ABC608_object> object = holder->f0;
    if (object == 0u) return 0u;
    Frame frame(game, 0x10u);
    return call_pointer(game, object->f0->f1C, {object, holder, a1}).v0;
}

GT_FUNCTION(0x08ABC650u, func_08ABC650, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        for (Ptr<Object_08ABC650_node> node = word(game, 0x08D7718Cu); node != 0u; node = node->f0) {
            const Ptr<Object_08ABC650_object> object = node->f4;
            call_pointer(game, object->f0->fC, {object});
        }
    }
}

GT_FUNCTION(0x08ABC69Cu, func_08ABC69C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        for (Ptr<Object_08ABC69C_node> node = word(game, 0x08D7718Cu); node != 0u; node = node->f0) {
            const Ptr<Object_08ABC69C_object> object = node->f4;
            call_pointer(game, object->f0->f10, {object});
        }
    }
}

GT_FUNCTION(0x08ABC6E8u, func_08ABC6E8, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    low_word_before(game, 0x08D70000u); result = 0x08D70000u;
    Ptr<Object_08ABC6E8_node> node = word(game, 0x08D7718Cu);
    while (node != 0u) {
        const Ptr<Object_08ABC6E8_obj> obj = node->f4;
        const Ptr<Object_08ABC6E8_vtable> vtable = obj->f0;
        result = call_pointer(game, vtable->f14, {obj}).v0;
        node = node->f0;
    }
    return result;
}

GT_FUNCTION(0x08ABC75Cu, func_08ABC75C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD6248u;
    return 0x08CD6248u;
}

GT_FUNCTION(0x08ABC76Cu, func_08ABC76C, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD6248u;
    return 0x08CD6248u;
}

GT_FUNCTION(0x08ABC77Cu, func_08ABC77C, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6248u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABC78Cu, func_08ABC78C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC794u, func_08ABC794, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC79Cu, func_08ABC79C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC7A4u, func_08ABC7A4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7ACu, func_08ABC7AC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC7B4u, func_08ABC7B4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC7BCu, func_08ABC7BC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7C4u, func_08ABC7C4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7CCu, func_08ABC7CC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7D4u, func_08ABC7D4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC7DCu, func_08ABC7DC, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC7E4u, func_08ABC7E4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7ECu, func_08ABC7EC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7F4u, func_08ABC7F4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC7FCu, func_08ABC7FC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABC804u, func_08ABC804, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC80Cu, func_08ABC80C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC814u, func_08ABC814, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC81Cu, func_08ABC81C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC824u, func_08ABC824, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC82Cu, func_08ABC82C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC834u, func_08ABC834, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABC83Cu, func_08ABC83C, Word, (Game &)) {
    return 0u;
}

// func_08ABC844(x, y) -> the first non-zero virtual +0x10 (object, x, y) over the objects (+0x4) of the chain at 0x08D77190, else 0.
GT_FUNCTION(0x08ABC844u, func_08ABC844, Word, (Game &game, u32 x, u32 y)) {
    u32 returned = 0u;
    Frame frame(game, 0x10u);
    returned = 0u;
    for (Ptr<Object_08ABC844_node> node = word(game, 0x08D77190u); node != 0u; node = node->f0) {
        const Ptr<Object_08ABC844_object> object = node->f4;
        const u32 result = call_pointer(game, object->f0->f10, {object, x, y}).v0; returned = result;
        if (result != 0u) {
            return result;
        }
    }
    return returned;
}

GT_FUNCTION(0x08ABC92Cu, func_08ABC92C, Void, (Game &game, Ptr<Object_08ABC92C> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x14u, {object, holder});
}

GT_FUNCTION(0x08ABCC48u, func_08ABCC48, Void, (Game &game, Ptr<Object_08ABCC1C> holder, float f0)) {
    if (holder == 0u) return;
    const Ptr<Object_08ABCC1C_child> object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x38u, {object, holder}, {f0});
}

GT_FUNCTION(0x08ABCC74u, func_08ABCC74, Void, (Game &game, Ptr<Object_08ABCC74> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x2Cu, {object, holder});
}

GT_FUNCTION(0x08ABCCA0u, func_08ABCCA0, Void, (Game &game, Ptr<Object_08ABCCA0> holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x3Cu, {object, holder}, {f0});
}

GT_FUNCTION(0x08ABCCCCu, func_08ABCCCC, Word, (Game &game)) {
    u32 result = 0u;
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    Frame frame(game, 0x10u);
    result = kHi0x08D7;
    {
        Ptr<Object_08ABCCCC_head> head = word(game, 0x08D77190u);
        for (Ptr<Object_08ABCCCC_head> node = head; node != 0u; node = node->f0) {
            const Ptr<Object_08ABCCCC_object> object = node->f4;
            result = call_pointer(game, object->f0->f8, {object}).v0;
        }
    }
    return result;
}

GT_FUNCTION(0x08ABCD18u, func_08ABCD18, Word, (Game &game)) {
    u32 result = 0u;
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    Frame frame(game, 0x10u);
    result = kHi0x08D7;
    {
        Ptr<Object_08ABCD18_head> head = word(game, 0x08D77190u);
        for (Ptr<Object_08ABCD18_head> node = head; node != 0u; node = node->f0) {
            const Ptr<Object_08ABCD18_object> object = node->f4;
            result = call_pointer(game, object->f0->fC, {object}).v0;
        }
    }
    return result;
}

// 0x08ABCD8C: the list head at 0x08D77190; for every node the object at +4 (a0) takes the virtual at +0xC.
GT_FUNCTION(0x08ABCD8Cu, func_08ABCD8C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08ABB2E4(game);
    for (Ptr<Object_08ABCD8C_node> node = word(game, 0x08D77190u); node != 0u; node = node->f0) {
        const Ptr<Object_08ABCD8C_object> object = node->f4;
        const Ptr<Object_08ABCD8C_table> table = object->f0;
        const u32 method = table->fC;
        ;  // v1 and v0 as the asm holds them at the `jalr`
        call_pointer(game, method, {object});
    }
}

// 0x08ABCDE0: the same over 0x08D77190 (object at +4, next at +0) with the virtual at +8, then a tail call of 0x08ABB298.
GT_FUNCTION(0x08ABCDE0u, func_08ABCDE0, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        Ptr<Object_08ABCDE0_node> node = word(game, 0x08D77190u);
        while (node != 0u) {
            const Ptr<Object_08ABCDE0_object> object = node->f4;
            call_pointer(game, object->f0->f8, {object});
            node = node->f0;
        }
    }
    func_08ABB298(game);
}

// ---- 0x08ABCE2C ----
// An initializer: 0x08ABC650(), 0x08ABC318(0x08CB438C, 1), its result stored at 0x08CFFAA8 (in the next call's delay
// slot), 0x08ABBC10(), then 0x08ABCDE0() finishes. The two calls that set no a0 run with what the previous callee left
// there, which a decompiled caller cannot see: it passes the a0 it received instead.
GT_FUNCTION(0x08ABCE2Cu, func_08ABCE2C, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08ABC650(game);
    const u32 handle = func_08ABC318(game, 0x08CB438Cu, 1u);
    put(game, 0x08CFFAA8u, handle);
    func_08ABBC10(game);
    frame.close();
    func_08ABCDE0(game);
}

// 0x0891A660 (a0 = object): slot 0x44 of the vtable (the object's first word, left in v0) is called with the
// object, then the word at +0x1F8 is tail-called in func_089262EC; v0 is the virtual call's result.
// 0x08AA643C (a0 = object): func_08AA61D8(a0, &two_bytes, 2) fills a two-byte frame buffer; v0 = the 16-bit value
// read back big-endian.
// 0x08ABCE64: func_08ABCD8C(), func_08ABBBB8(), func_08ABC584(singleton 0x08CFFAA8), then func_08ABC69C as a tail
// call with the singleton (the last call's registers are what it gets; a0 is modelled as the value it was called
// with).
GT_FUNCTION(0x08ABCE64u, func_08ABCE64, Void, (Game &game)) {
    u32 instance;
    {
        Frame frame(game, 0x10u);
        func_08ABCD8C(game);
        func_08ABBBB8(game);
        instance = word(game, 0x08CFFAA8u);
        func_08ABC584(game, instance);
    }
    func_08ABC69C(game);
}

// func_08ABCEB4(this): func_08ABD2E4(this), vtable 0x08CD62B8, byte +0x84 = 0, the global 0x08CFFAAC = this.
GT_FUNCTION(0x08ABCEB4u, func_08ABCEB4, Void, (Game &game, Ptr<Object_08ABCEB4> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08ABD2E4(game, pointer_cast<Object_08ABD208>(self));
    }
    self->f0 = 0x08CD62B8u;
    self->f84 = 0u;
    put(game, 0x08CFFAACu, self);
}

// 0x08ABCEF0 (a0 = self): base 0x08ABD2E4, vtable 0x08CD62B8 at +0, a zero byte at +0x84 and the global at 0x08CFFAAC takes
// the object; v0 is the `lui` base of that global store, which is what the register holds at exit.
GT_FUNCTION(0x08ABCEF0u, func_08ABCEF0, Word, (Game &game, Ptr<Object_08ABCEB4> self)) {
    Frame frame(game, 0x10u);
    func_08ABD2E4(game, pointer_cast<Object_08ABD208>(self));
    self->f0 = 0x08CD62B8u;
    self->f84 = 0u;
    put(game, 0x08CFFAACu, self);
    return ((0x08CFFAACu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08ABCF2Cu, func_08ABCF2C, Word, (Game &game, Ptr<Object_08ABCEB4> a0)) {
    a0->f0 = 0x08CD62B8u;
    put(game, 0x08CFFAACu, 0u);
    return func_08ABD254(game, pointer_cast<Object_08ABD208>(a0));
}

// func_08ABCF2C with other constants:
GT_FUNCTION(0x08ABCF44u, func_08ABCF44, Word, (Game &game, Ptr<Object_08ABCEB4> a0)) {
    a0->f0 = 0x08CD62B8u;
    put(game, 0x08CFFAACu, 0u);
    return func_08ABD254(game, pointer_cast<Object_08ABD208>(a0));
}

// Destructor: restores the vtable, clears the singleton and runs the base destructor.
GT_FUNCTION(0x08ABCF5Cu, func_08ABCF5C, Void, (Game &game, Ptr<Object_08ABCEB4> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CD62B8u;
        put(game, 0x08CFFAACu, 0u);
        func_08ABD254(game, pointer_cast<Object_08ABD208>(self));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABCF98u, func_08ABCF98, Void, (Game &game, Ptr<Object_08ABCF98> self, u32 value)) {
    self->f84 = value;
}

GT_FUNCTION(0x08ABCFA0u, func_08ABCFA0, Void, (Game &)) {
}

// Creates the object's worker with a callback record and keeps its handle at +4.
GT_FUNCTION(0x08ABCFB8u, func_08ABCFB8, Word, (Game &game, Ptr<Object_08ABCFB8> self)) {
    Frame frame(game, 0x20u);
    self->f14 = 1u;
    put(game, frame.at(0x4u), self);
    put(game, frame.at(0x0u), 0x08ABCFA8u);
    const u32 first = func_08B2E314(game, 5u, 0u);
    const u32 second = func_08B2E134(game, first);
    const u32 handle = func_08B1B92C(game, frame.at(0x0u), self + 0x8u, second, 0u);
    self->f4 = handle;
    return handle;
}

// Clears the flag byte at +0x14 and continues with the member at +4.
GT_FUNCTION(0x08ABD01Cu, func_08ABD01C, Word, (Game &game, Ptr<Object_08ABD01C> self)) {
    const u32 member = self->f4;
    self->f14 = 0u;
    return func_08B1B99C(game, member);
}

GT_FUNCTION(0x08ABD02Cu, func_08ABD02C, Word, (Game &game, Ptr<Object_08ABD02C> self)) {
    return self->f14;
}

// 0x08ABD034 (a0 = an object): the state word at +0x10 takes func_08B2E750(a0)'s answer; the virtual +0x2C runs,
// then — while the virtual +8 answers non-zero — the virtual +0x34, the virtual +0x38, the virtual +8 again and,
// when it is still non-zero, the virtual +0x3C before the loop repeats. The virtual +0x30 ends the function, which
// leaves -1 in the state word and in v0.
GT_FUNCTION(0x08ABD034u, func_08ABD034, Word, (Game &game, Ptr<Object_08ABD034> self)) {
    Frame frame(game, 0x10u);
    self->f10 = func_08B2E750(game);
    call_pointer(game, self->f0->f2C, {self});
    if (call_pointer(game, self->f0->f8, {self}).v0 != 0u) {
        for (;;) {
            call_pointer(game, self->f0->f34, {self});
            call_pointer(game, self->f0->f38, {self});
            if (call_pointer(game, self->f0->f8, {self}).v0 == 0u) break;
            call_pointer(game, self->f0->f3C, {self});
        }
    }
    call_pointer(game, self->f0->f30, {self});
    self->f10 = 0xFFFFFFFFu;
    return 0xFFFFFFFFu;
}

GT_FUNCTION(0x08ABD0ECu, func_08ABD0EC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABD0F4u, func_08ABD0F4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABD0FCu, func_08ABD0FC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABD104u, func_08ABD104, Void, (Game &)) {
}

GT_FUNCTION(0x08ABD10Cu, func_08ABD10C, Void, (Game &)) {
}

GT_FUNCTION(0x08ABD114u, func_08ABD114, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABD11Cu, func_08ABD11C, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08ABD124u, func_08ABD124, Word, (Game &)) {
    return 0u;
}

// Raises the stored maximum.
GT_FUNCTION(0x08ABD12Cu, func_08ABD12C, Word, (Game &game, Ptr<Object_08ABD12C> a0, u32 a1)) {
    const bool larger = static_cast<s32>(a0->f1C) < static_cast<s32>(a1);
    if (larger) a0->f1C = a1;
    return larger ? 1u : 0u;
}

// Links the node at the head of the global list.
GT_FUNCTION(0x08ABD198u, func_08ABD198, Word, (Game &game, Ptr<Object_08ABD198> node, u32 a1, u32 a2)) {
    node->f0 = a1;
    node->f4 = a2;
    const u32 head = word(game, 0x08CFFABCu);
    node->f8 = head;
    put(game, 0x08CFFABCu, node);
    return head;
}

// Links the node a0 into the list head at 0x08D025BC (a1 at +0, a2 at +4, old head at +8).
GT_FUNCTION(0x08ABD1B4u, func_08ABD1B4, Word, (Game &game, Ptr<Object_08ABD1B4> self, u32 a1, u32 a2)) {
    self->f0 = a1;
    self->f4 = a2;
    const u32 old = word(game, 0x08CFFABCu);
    self->f8 = old;
    put(game, 0x08CFFABCu, self);
    return old;
}

// Links the node a0 into the list head at 0x08D025B8 (a1 at +0, a2 at +4, old head at +8).
GT_FUNCTION(0x08ABD1D0u, func_08ABD1D0, Word, (Game &game, Ptr<Object_08ABD1D0> self, u32 a1, u32 a2)) {
    self->f0 = a1;
    self->f4 = a2;
    const u32 old = word(game, 0x08CFFAB8u);
    self->f8 = old;
    put(game, 0x08CFFAB8u, self);
    return old;
}

// Links the node a0 into the list head at 0x08D025B8 (a1 at +0, a2 at +4, old head at +8).
GT_FUNCTION(0x08ABD1ECu, func_08ABD1EC, Word, (Game &game, Ptr<Object_08ABD1EC> self, u32 a1, u32 a2)) {
    self->f0 = a1;
    self->f4 = a2;
    const u32 old = word(game, 0x08CFFAB8u);
    self->f8 = old;
    put(game, 0x08CFFAB8u, self);
    return old;
}

GT_FUNCTION(0x08ABD208u, func_08ABD208, Void, (Game &game, Ptr<Object_08ABD208> self)) {
    self->f0 = 0x08CD6308u;
    {
        Frame frame(game, 0x10u);
        func_08C3C46C(game, address_of(self->f20.f0));
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABD240u, func_08ABD240, Word, (Game &game, Ptr<Object_08ABD208> a0)) {
    a0->f0 = 0x08CD6308u;
    return func_08C3C46C(game, address_of(a0->f20.f0));
}

GT_FUNCTION(0x08ABD254u, func_08ABD254, Word, (Game &game, Ptr<Object_08ABD208> a0)) {
    a0->f0 = 0x08CD6308u;
    const Ptr<Object_08B240C0> next_a0 = address_of(a0->f20);
    return func_08C3C46C(game, address_of(next_a0->f0));
}

GT_FUNCTION(0x08ABD268u, func_08ABD268, Word, (Game &game, Ptr<Object_08ABD268> self, Ptr<u8> item)) {
    // Under the lock, copies the item into the next slot of the ring and commits it.
    const u32 lock = self + 0x3C;
    const Ptr<Object_08B242AC> ring = address_of(self->f20);
    Frame frame(game, 0x10);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 base = ring->f10;
    const u32 position = ring->f4;
    const u32 stride = ring->f14;
    gt_libc_memcpy(game, base + position * stride, item, stride);
    func_08B24A8C(game, ring, 1);
    gt_libc_page_heap_heap_unlock(game, lock);
    return 1;
}

// 0x08ABD398 (a0 = this): constructor. Fields +4..+0x1C, 0x08C3C47C(this + 0x20), eight words at +0x64 zeroed, 0x08B344E0(this + 0x3C),
// 0x08B24D20(this + 0x20, this + 0x64, 8, 4), then a tail call of 0x08B3457C(this + 0x3C). v0 = the 0x08B24D20 result.
GT_FUNCTION(0x08ABD398u, func_08ABD398, Word, (Game &game, Ptr<Object_08ABD208> self)) {
    {
        Frame frame(game, 0x10u);
        const Ptr<Object_08B240C0> first = address_of(self->f20);
        const Ptr<Object_08ABD2E4_buffer> table = self + 0x64u;
        self->f0 = 0x08CD6308u;
        self->f10 = 0xFFFFFFFFu;
        self->f18 = 1u;
        self->f4 = 0u;
        self->f8 = 0u;
        self->fC = 0u;
        self->f14 = 0u;
        self->f15 = 0u;
        self->f1C = 0u;
        func_08C3C47C(game, address_of(first->f0));
        Ptr<Object_08ABD2E4_buffer> entry = table;
        for (u32 pair_value = 0; pair_value < 4u; ++pair_value) {
            entry->f0 = 0u;
            entry->f4 = 0u;
            ++entry;
        }
        const Ptr<Object_08ACD7F4_1> member = address_of(first->f1C);
        gt_libc_page_heap_heap_lock(game, member);
        func_08B24D20(game, first, table, 8u, 4u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x20u + 0x1Cu));
}

GT_FUNCTION(0x08ABD5A8u, func_08ABD5A8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAC0u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4394u, 0x08CB43ACu); result = answer_2;
    put(game, 0x08CFFAC0u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD6BCu, func_08ABD6BC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08C1A21C(game, 0x08CFFAC4u, 0x08CB43BCu);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08C1A2D4(game, 0x08CFFAC4u);
    return 0xFFFFu;
}

GT_FUNCTION(0x08ABD820u, func_08ABD820, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAE0u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB43F0u, 0x08C906B8u); result = answer_2;
    put(game, 0x08CFFAE0u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD864u, func_08ABD864, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAE4u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB43FCu, 0x08CB4408u); result = answer_2;
    put(game, 0x08CFFAE4u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD8A8u, func_08ABD8A8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAE8u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4410u, 0x08CB4420u); result = answer_2;
    put(game, 0x08CFFAE8u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD8ECu, func_08ABD8EC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAECu); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB442Cu, 0x08CB4440u); result = answer_2;
    put(game, 0x08CFFAECu, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD930u, func_08ABD930, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAF0u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4450u, 0x08CB4460u); result = answer_2;
    put(game, 0x08CFFAF0u, answer_2);
    return result;
}

// func_08ABD974(): the word 0x08CFFAF4 = func_08B1D7F0(0x08CB446C, 0x08CB447C) the first time.
GT_FUNCTION(0x08ABD974u, func_08ABD974, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAF4u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB446Cu, 0x08CB447Cu); result = answer_2;
    put(game, 0x08CFFAF4u, answer_2);
    return result;
}

// func_08ABD9B8() -> the object cached at 0x08CFFAF8, made on first use by func_08B1D7F0(0x08CB4488,
// 0x08CB4498).
GT_FUNCTION(0x08ABD9B8u, func_08ABD9B8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    constexpr u32 kCache = 0x08CFFAF8u;
    answer = word(game, kCache); result = answer;
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4488u, 0x08CB4498u); result = answer_2;
    put(game, kCache, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD9FCu, func_08ABD9FC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFAFCu); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB44A4u, 0x08CB44B8u); result = answer_2;
    put(game, 0x08CFFAFCu, answer_2);
    return result;
}

GT_FUNCTION(0x08ABDA40u, func_08ABDA40, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB00u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB44C8u, 0x08CB44D8u); result = answer_2;
    put(game, 0x08CFFB00u, answer_2);
    return result;
}

// func_08ABDA84() -> the word 0x08CFFB08, func_08B1D860(0x08CB44DC, -1) the first time (byte 0x08CFFB04).
GT_FUNCTION(0x08ABDA84u, func_08ABDA84, Word, (Game &game)) {
    if (s8_at(game, 0x08CFFB04u) == 0) {
        put8(game, 0x08CFFB04u, 1u);
        Frame frame(game, 0x10u);
        put(game, 0x08CFFB08u, func_08B1D860(game, 0x08CB44DCu, 0xFFFFFFFFu));
    }
    return word(game, 0x08CFFB08u);
}

GT_FUNCTION(0x08ABDAD4u, func_08ABDAD4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB0Cu); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB44ECu, 0x08CB44F8u); result = answer_2;
    put(game, 0x08CFFB0Cu, answer_2);
    return result;
}

GT_FUNCTION(0x08ABDB18u, func_08ABDB18, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB10u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB450Cu, 0x08CB4518u); result = answer_2;
    put(game, 0x08CFFB10u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABDB5Cu, func_08ABDB5C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB14u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4528u, 0x08CB453Cu); result = answer_2;
    put(game, 0x08CFFB14u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABDBA0u, func_08ABDBA0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB18u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB454Cu, 0x08CB455Cu); result = answer_2;
    put(game, 0x08CFFB18u, answer_2);
    return result;
}

GT_FUNCTION(0x08ABDBE4u, func_08ABDBE4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB1Cu); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4560u, 0x08CB4568u); result = answer_2;
    put(game, 0x08CFFB1Cu, answer_2);
    return result;
}

// func_08ABDC28(): the global 0x08CFFB20 = func_08B1D7F0(0x08CB457C, 0x08CB458C) when it isn't set yet.
GT_FUNCTION(0x08ABDC28u, func_08ABDC28, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB20u); result = answer;
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB457Cu, 0x08CB458Cu); result = answer_2;
    put(game, 0x08CFFB20u, answer_2);
    return result;
}

// func_08ABDC6C(): unless 0x08CFFB24 is set, the string 0x08CFFB28 is looked up once: func_08B1D7F0 with the
// key 0x08CB4590 and the fallback 0x08CB45A8.
GT_FUNCTION(0x08ABDC6Cu, func_08ABDC6C, Word, (Game &game)) {
    const u32 done = word(game, 0x08CFFB24u);
    if (done != 0u) {
        return done;
    }
    const u32 cached = word(game, 0x08CFFB28u);
    if (cached != 0u) {
        return cached;
    }
    Frame frame(game, 0x10u);
    const u32 found = func_08B1D7F0(game, 0x08CB4590u, 0x08CB45A8u);
    put(game, 0x08CFFB28u, found);
    return found;
}

GT_FUNCTION(0x08ABDCF8u, func_08ABDCF8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        answer = word(game, 0x08CFFB3Cu); result = answer;
        if (answer == 0u) {
            answer_2 = word(game, 0x08CFFB40u); result = answer_2;
            if (answer_2 == 0u) put(game, 0x08CFFB40u, (result = func_08B1D7F0(game, 0x08CB45B4u, 0x08CB45C8u)));
        }
    }
    return result;
}

GT_FUNCTION(0x08ABDD48u, func_08ABDD48, Void, (Game &game, u32 a0)) {
    put(game, 0x08CFFB3Cu, a0);
}

GT_FUNCTION(0x08ABDDA4u, func_08ABDDA4, Void, (Game &game, u32 a0)) {
    put(game, 0x08CFFB44u, a0);
}

GT_FUNCTION(0x08ABDDB0u, func_08ABDDB0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    {
        answer = word(game, 0x08CFFB4Cu); result = answer;
        if (answer == 0u) {
            answer_2 = word(game, 0x08CFFB50u); result = answer_2;
            if (answer_2 == 0u) put(game, 0x08CFFB50u, (result = func_08B1D7F0(game, 0x08CB45F8u, 0x08CB460Cu)));
        }
    }
    return result;
}

GT_FUNCTION(0x08ABDE00u, func_08ABDE00, Void, (Game &game, u32 a0)) {
    put(game, 0x08CFFB4Cu, a0);
}

GT_FUNCTION(0x08ABDE0Cu, func_08ABDE0C, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer_2 = 0u;
    u32 answer = 0u;
    answer = word(game, 0x08CFFB54u); result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    Frame frame(game, 0x10u);
    answer_2 = func_08B1D7F0(game, 0x08CB4618u, 0x08CB4624u); result = answer_2;
    put(game, 0x08CFFB54u, answer_2);
    return result;
}

// Constructor that links the object at the head of a global list and registers it.
GT_FUNCTION(0x08ABDE50u, func_08ABDE50, Word, (Game &game, Ptr<Object_08ABDE50> self, u32 argument_value)) {
    self->f0 = 0x08CD6370u;
    const Ptr<Object_08ABDE50_node> node = address_of(self->f4);
    const u32 head = word(game, 0x08D77194u);
    self->f4.f0 = head;
    node->f4 = self;
    put(game, 0x08D77194u, node);
    return func_08B1DDEC(game, address_of(self->fC), 0x08CFFB58u, argument_value, self);
}

GT_FUNCTION(0x08ABDE8Cu, func_08ABDE8C, Void, (Game &game, Ptr<Object_08ABDE50> a0)) {
    a0->f0 = 0x08CD6370u;
    func_08B1DE1C(game);
}

GT_FUNCTION(0x08ABDEA0u, func_08ABDEA0, Void, (Game &game, Ptr<Object_08ABDE50> a0)) {
    a0->f0 = 0x08CD6370u;
    func_08B1DE1C(game);
}

GT_FUNCTION(0x08ABDEB4u, func_08ABDEB4, Void, (Game &game, Ptr<Object_08ABDE50> self)) {
    self->f0 = 0x08CD6370u;
    {
        Frame frame(game, 0x10u);
        func_08B1DE1C(game);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABDF30u, func_08ABDF30, Void, (Game &)) {
}

GT_FUNCTION(0x08ABDF38u, func_08ABDF38, Void, (Game &)) {
}

GT_FUNCTION(0x08ABDF40u, func_08ABDF40, Void, (Game &)) {
}

GT_FUNCTION(0x08ABDF48u, func_08ABDF48, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    {
        for (Ptr<Object_08ABDF48_node> node = word(game, 0x08D77194u); node != 0u; node = node->f0) {
            const Ptr<Object_08ABDF48_object> object = node->f4;
            call_pointer(game, object->f0->fC, {object});
        }
    }
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
GT_FUNCTION(0x08ABDF94u, func_08ABDF94, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) func_08B1DDEC(game, 0x08CFFB58u, 0x08D68AACu, 0x08CB4630u, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority == 0xFFFFu) func_08B1DE1C(game);
}

// func_08ABDE50 with other constants:
GT_FUNCTION(0x08ABE008u, func_08ABE008, Word, (Game &game, Ptr<Object_08ABDE50> self, u32 argument_value)) {
    self->f0 = 0x08CD6370u;
    const Ptr<Object_08ABDE50_node> node = address_of(self->f4);
    const u32 head = word(game, 0x08D77194u);
    self->f4.f0 = head;
    node->f4 = self;
    put(game, 0x08D77194u, node);
    return func_08B1DDEC(game, address_of(self->fC), 0x08CFFB58u, argument_value, self);
}

GT_FUNCTION(0x08ABE044u, func_08ABE044, Word, (Game &game)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    result = ((0x08D77194u + 0x8000u) & 0xFFFF0000u);
    for (Ptr<Object_08ABE044_next> node = word(game, 0x08D77194u); node != 0u;) {
        const Ptr<Object_08ABE044_object> object = node->f4;
        const Ptr<Object_08ABE044_table> table = object->f0;
        result = call_pointer(game, table->f8, {object}).v0;
        const Ptr<Object_08ABE044_next> next = node->f0;
        node = next;
    }
    return result;
}

// func_08ABE090(milliseconds, buffer, size): formats a time with the formatter func_08B3767C(buffer, size, pattern, ...):
// "h, m, s, ms" with the pattern 0x08CB4644 when the hours are nonzero, otherwise "m, s, ms" with 0x08CB4658; the value
// 0x481907FF (no time) copies 0x08CB4638 through func_08B7C830 instead. The divisions are the compiler's multiply-high
// forms of / 1000 and / 60. A leaf ending in a tail jump.
GT_FUNCTION(0x08ABE090u, func_08ABE090, Void, (Game &game, u32 total, Ptr<u8> buffer, u32 size)) {
    if (total == 0x481907FFu) { func_08B7C830(game, buffer, 0x08CB4638u, size); return; }
    const auto high = [](u32 a, u32 b) { return static_cast<u32>((static_cast<u64>(a) * b) >> 32); };
    const u32 seconds = high(total, 0x10624DD3u) >> 6;
    const u32 minutes = high(seconds, 0x88888889u) >> 5;
    const u32 hours = high(minutes, 0x88888889u) >> 5;
    const u32 millis = total - seconds * 1000u;
    const u32 second = seconds - minutes * 60u;
    const u32 minute = minutes - hours * 60u;
    if (signed_of(hours) > 0) { gt_libc_snprintf(game, buffer, size, 0x08CB4644u, hours, minute, second, millis); return; }
    gt_libc_snprintf(game, buffer, size, 0x08CB4658u, minute, second, millis, millis);
}

// func_08ABE178(milliseconds, buffer, size): the signed form of func_08ABE090: formats through func_08B3767C(buffer, size,
// pattern, ...): "s, ms" with 0x08CB4670 while the minutes are not positive, "m, s, ms" with 0x08CB4658 while the hours
// are not positive, otherwise "h, m, s, ms" with 0x08CB4644; 0x481907FF copies 0x08CB4668 through func_08B7C830. The
// divisions are the compiler's signed multiply-high forms of / 1000 and / 60. A leaf ending in a tail jump.
GT_FUNCTION(0x08ABE178u, func_08ABE178, Void, (Game &game, u32 total, Ptr<u8> buffer, u32 size)) {
    if (total == 0x481907FFu) { func_08B7C830(game, buffer, 0x08CB4668u, size); return; }
    const auto high = [](u32 a, u32 b) {
        return static_cast<u32>((static_cast<s64>(signed_of(a)) * signed_of(b)) >> 32);
    };
    const auto sign = [](u32 value) { return static_cast<u32>(signed_of(value) >> 31); };
    const u32 seconds = static_cast<u32>(signed_of(high(total, 0x10624DD3u)) >> 6) - sign(total);
    const u32 minutes = static_cast<u32>(signed_of(high(seconds, 0x88888889u) + seconds) >> 5) - sign(seconds);
    const u32 hours = static_cast<u32>(signed_of(high(minutes, 0x88888889u) + minutes) >> 5) - sign(minutes);
    const u32 millis = total - seconds * 1000u;
    const u32 second = seconds - minutes * 60u;
    const u32 minute = minutes - hours * 60u;
    if (signed_of(minute) <= 0) { gt_libc_snprintf(game, buffer, size, 0x08CB4670u, second, millis, seconds, minutes * 60u); return; }
    if (signed_of(hours) <= 0) { gt_libc_snprintf(game, buffer, size, 0x08CB4658u, minute, second, millis, millis); return; }
    gt_libc_snprintf(game, buffer, size, 0x08CB4644u, hours, minute, second, millis);
}

// Formats a number into a2, inserts a comma every three characters and copies the result back.
GT_FUNCTION(0x08ABE2ACu, func_08ABE2AC, Word, (Game &game, u32 low, u32 high, Ptr<u8> buffer, u32 size, u32, u32, u32, u32)) {
    Frame frame(game, 0x90u);
    gt_libc_snprintf(game, buffer, size, 0x08CB467Cu, size, low, high);
    const s32 length = static_cast<s32>(gt_libc_strlen(game, buffer));
    put8(game, frame.at(0x3Fu), 0u);
    u32 start = 0x3Fu;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length - 1);
        u32 position = 0x3Eu;
        u32 next = position;
        s32 copied = 0;
        bool more = false;
        do {
            ++copied;
            const u8 character = *Ptr<u8>{source};
            --source;
            put8(game, frame.at(0u) + position, character);
            next = position - 1u;
            more = copied < length;
            if (copied % 3 == 0 && more) {
                put8(game, frame.at(0u) + next, 0x2Cu);
                next = position - 2u;
            }
            position = next;
        } while (more);
        start = next + 1u;
    }
    return static_cast<u32>(func_08B7C830(game, buffer, frame.at(0u) + start, size));
}

// func_08ABE53C(value (64-bit in a0/a1), text, size): writes value in decimal with thousands separators into text
// (func_08B7C830 copies at most size): non-positive values copy the string 0x08CB4684; when func_08ABDC28() equals
// 0x08CB4688 the value is scaled by 100 first. Separators by language 0x08D69524: 3 a space, below 3 or from 9 a comma,
// otherwise a dot.
GT_FUNCTION(0x08ABE53Cu, func_08ABE53C, Word, (Game &game, u32 low, u32 high, Ptr<u8> text, u32 size)) {
    Frame frame(game, 0xB0u);
    if (signed_of(high) < 0 || (high == 0u && low == 0u)) {
        return static_cast<u32>(func_08B7C830(game, text, 0x08CB4684u, size));
    }
    const Ptr<u8> unit = func_08ABDC28(game);
    const u32 differs = gt_libc_strcmp(game, unit, 0x08CB4688u);
    put8(game, frame.at(0x3Fu), 0u);
    if (differs == 0u) {
        const u64 scaled = ((static_cast<u64>(high) << 32) | low) * 100u;
        low = static_cast<u32>(scaled);
        high = static_cast<u32>(scaled >> 32);
    }
    u32 digits = frame.at(0x3Eu);
    u32 left = 0x3Fu;
    for (;;) {
        --left;
        if (left == 0xFFFFFFFFu) {
            put8(game, frame.at(0u), 0x3Fu);
            digits = frame.at(0u);
            break;
        }
        const Ptr<u8> at = digits;
        const u64 both = func_08B6F518(game, low, high, 10u, 0u);
        const u32 quotient_low = static_cast<u32>(both);
        const u32 quotient_high = static_cast<u32>(both >> 32);
        *at = quotient_low * 0xFFFFFFF6u + low + 0x30u;
        low = quotient_low;
        high = quotient_high;
        digits = at;
        if ((quotient_low | quotient_high) == 0u) break;
        digits = at - 1u;
    }
    const u32 length = gt_libc_strlen(game, digits);
    put8(game, frame.at(0x7Fu), 0u);
    const s32 language = signed_of(word(game, 0x08D69524u));
    u32 start = 0x3Fu;
    if (signed_of(length) > 0) {
        u32 source = digits + length - 1u;
        u32 out = 0x3Eu;
        s32 written = 0;
        bool more = true;
        while (more) {
            ++written;
            put8(game, frame.at(0x40u + out), *Ptr<u8>{source});
            more = written < signed_of(length);
            if (written % 3 != 0 || !more) {
                out -= 1u;
            } else {
                const u32 mark = language == 3 ? 0x20u : (language < 3 || !(language < 9)) ? 0x2Cu : 0x2Eu;
                put8(game, frame.at(0x40u + out - 1u), mark);
                out -= 2u;
            }
            --source;
        }
        start = out + 1u;
    }
    return static_cast<u32>(func_08B7C830(game, text, frame.at(0x40u + start), size));
}

// Formats the unpacked form of a 64-bit value (first, second) into buffer: a signed half and five bytes (looks like a date and time),
// in an order chosen by func_08B49688. A zero value goes to func_08B7C830 with the string at 0x08C906BC instead.
GT_FUNCTION(0x08ABE8B8u, func_08ABE8B8, Void, (Game &game, u32 first, u32 second, Ptr<u8> buffer, u32 size)) {
    Frame frame(game, 0x60u);
    if ((first | second) == 0u) {
        frame.close();
        func_08B7C830(game, buffer, 0x08C906BCu, size);
        return;
    }
    const u64 unpacked = func_08B1B740(game, first, second);
    const u32 low = static_cast<u32>(unpacked);
    const u32 high = static_cast<u32>(unpacked >> 32);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    put(game, frame.at(0x20u), low);
    put(game, frame.at(0x24u), high);
    const u32 sixth = u8_at(game, frame.at(0x16u));
    const u32 fifth = u8_at(game, frame.at(0x15u));
    const u32 fourth = u8_at(game, frame.at(0x14u));
    const u32 third = u8_at(game, frame.at(0x13u));
    const u32 month = u8_at(game, frame.at(0x12u));
    const u32 year = static_cast<u32>(s16_at(game, frame.at(0x10u)));
    const u32 order = func_08B49688(game, word(game, 0x08D69524u));
    put(game, frame.at(0u), sixth);
    if (order == 0u) {
        gt_libc_snprintf(game, buffer, size, 0x08CB46C4u, year, month, third, fourth, fifth);
    } else {
        gt_libc_snprintf(game, buffer, size, 0x08CB46C4u, third, month, year, fourth, fifth);
    }
}

// func_08B8E360 with other constants:
GT_FUNCTION(0x08ABEA10u, func_08ABEA10, Void, (Game &game, Ptr<Object_08869CCC_1> object)) {
    if (object == 0u) return;
    {
        const Ptr<Object_08869254_table> table = word(game, object);
        const u32 method = table->f8;
        call_address(game, method, {object});
    }
}

GT_FUNCTION(0x08ABEA30u, func_08ABEA30, Void, (Game &)) {
}

GT_FUNCTION(0x08ABEA38u, func_08ABEA38, Void, (Game &)) {
}

// --- 0x08ABEAEC: take a free object of a growing slot pool (a0 this) ---------------------------------------------------
// The 16 slots of 16 bytes at this+0x1C (index 0..15) are scanned for one whose word +4 is below its word +0; none leaves
// the answer 0. The first found builds, once (its +0xC word), word(+0)*0x20 bytes of items (0x08AD408C each) at +8 and a
// word(+0)-word pointer array at +0xC pointing at them. word(+4) is the next seat of that array: the object there is
// returned (and the seat is advanced), and with the seat pointer non-null it is initialized by 0x08AD401C(object, this,
// slot & 0xFF). The lock at +0x11C (0x08B344E0/0x08B3457C) brackets it all.
GT_FUNCTION(0x08ABEAECu, func_08ABEAEC, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    Frame frame(game, 0x30u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->f1C.f100);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08ABEAEC_slot_base> slot_base = address_of(self->f1C);
    Ptr<Object_08ABEAEC_slot> slot = 0u;
    u32 index = 0u;
    Ptr<Object_08AD401C> taken = 0u;
    u32 seat_count = 0u;
    bool found = false;
    for (;;) {
        slot = address_of(slot_base->f0[index]);
        seat_count = slot->f4;
        const u32 capacity = slot->f0;
        const u32 marker = (index + 1u) & 0xFFu;
        if (seat_count < capacity) {
            found = true;
        } else {
            ++index;
            if (marker != 0x10u) continue;
            index = 0x10u;
        }
        break;
    }
    const u32 slot_index = index;
    if (found) {
        if (slot->fC == 0u) {
            const u32 capacity = slot->f0;
            const Ptr<Object_08ABEAEC_storage> storage = static_cast<u32>(func_08B6461C(game, (capacity << 5) + 4u));
            storage->f0 = capacity;
            const Ptr<Object_08ABEAEC_buffer> items = address_of(storage->f4);
            Ptr<Object_08ABEAEC_buffer> item = items;
            for (u32 built = 0u; built != capacity; ++built) {
                func_08AD408C(game, address_of(item->f0));
                ++item;
            }
            const u32 capacity_again = slot->f0;
            slot->f8 = items;
            const Ptr<u32> array = static_cast<u32>(func_08B6461C(game, capacity_again << 2));
            slot->fC = array;
            slot->f4 = 0u;
            if (array != 0u) {
                const Ptr<Object_08ABEAEC_buffer> buffer = slot->f8;
                if (buffer != 0u) {
                    const u32 count = slot->f0;
                    for (u32 at = 0u; at != count; ++at) array[at] = buffer + at * 0x20u;
                }
            }
        }
        taken = slot->fC[seat_count];
        slot->f4 = seat_count + 1u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    if (taken != 0u) func_08AD401C(game, taken, self, slot_index & 0xFFu);
    return taken;
}

// 0x08ABECA0 (a0 = an object): under the lock 0x08B344E0(object + 0x11C), each of the 16 records of 0x10 bytes at +0x1C has its word +4
// cleared and, when its table (+0xC) and its block (+8) are set and its count (+0) is non-zero, the table's entries i get the address
// block + 32 * i; 0x08B3457C(the lock), 0x08ABF6E0(object + 0x144, 0) and four zero words at +0xC..+0x18 follow; v0 = 4.
GT_FUNCTION(0x08ABECA0u, func_08ABECA0, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->f1C.f100);
    gt_libc_page_heap_heap_lock(game, lock);
    u32 record = self + 0x1Cu;
    for (u32 index = 0u; index < 0x10u; ++index, record += 0x10u) {
        put(game, record + 4u, 0u);
        if (word(game, record + 0xCu) == 0u || word(game, record + 8u) == 0u || word(game, record) == 0u) continue;
        for (u32 entry = 0u; entry < word(game, record); ++entry) {
            put(game, word(game, record + 0xCu) + 4u * entry, word(game, record + 8u) + (entry << 5));
        }
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    func_08ABF6E0(game, self + 0x144u, 0u);
    for (u32 index = 0u; index < 4u; ++index) put(game, self + 0xCu + 4u * index, 0u);
    return 4u;
}

// func_08ABEEE0(this): func_08AD4050 on every entry of the set at +0x144 (func_08ABF868 first,
// func_08ABF6F0 next) without bit 15 of its +0x4, then func_08ABED84(this).
GT_FUNCTION(0x08ABEEE0u, func_08ABEEE0, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    {
        Frame frame(game, 0x10u);
        for (Ptr<Object_08AD4050> entry = func_08ABF868(game, self + 0x144u); entry != 0u;
             entry = func_08ABF6F0(game, self + 0x144u, entry))
            if (((entry->f4 >> 15) & 1u) == 0u) (void)func_08AD4050(game, entry);
    }
    return func_08ABED84(game, self);
}

GT_FUNCTION(0x08ABF0D0u, func_08ABF0D0, Word, (Game &game, Ptr<Object_08ABF0D0> self)) {
    constexpr u32 kVtableDestroying = 0x08CD6390u;
    constexpr u32 kVtableBase = 0x08CD63D8u;
    Frame frame(game, 0x40u);
    self->f0[0u].f0 = kVtableDestroying;
    func_08ABF6C0(game, address_of(self->f144));
    func_08B28DC4(game, self + 0x11Cu);
    for (u32 index = 0u; index != 16u; ++index) {
        const Ptr<Object_08ABF0D0_array_slot> word_slot = address_of(self->f0[0x110u - index]);
        const Ptr<Object_08ABF0D0_array_slot> array_slot = address_of(self->f0[0x114u - index]);
        const Ptr<Object_08ABF0D0_array_slot> block_slot = address_of(self->f0[0x118u - index]);
        word_slot->f0 = 0u;
        if (block_slot->f0 == 0u) continue;
        const Ptr<Object_08ABF0D0_block> elements = array_slot->f0;
        if (elements == 0u) continue;
        const Ptr<Object_08ABF0D0_block> end = elements + (word(game, elements - 4u) << 5);
        Ptr<Object_08ABF0D0_block> last = end;
        if (elements != end) {
            u32 element = end - 0x20u;
            do {
                last = element;
                const Ptr<Object_08ABF0D0_table> table = Ptr<Object_08ABF0D0_block>(element)->f0;
                const u32 target = table->f0;
                call_pointer(game, target, {element});
                element -= 0x20u;
            } while (array_slot->f0 != last);
        }
        func_08B61FC0(game, last - 4u);
        const Ptr<Object_08ABF0D0_block> block = block_slot->f0;
        if (block != 0u) func_08B61FC0(game, block);
        array_slot->f0 = 0u;
        block_slot->f0 = 0u;
    }
    self->f0[0u].f0 = kVtableBase;
    return kVtableBase;
}

// 0x08ABF24C (a0 = self, a1 = value): the object's vtable and a 1.0 at +8, 16 zeroed 16-byte rows from +0x1C, the two
// members 0x08B28DCC(self + 0x11C) and 0x08ABF694(self + 0x144), the word at +0x154 cleared, 0x08B344E0(self + 0x11C), then
// 16 rows get `value` in their first word, and 0x08B3457C(self + 0x11C) is the tail call.
GT_FUNCTION(0x08ABF24Cu, func_08ABF24C, Word, (Game &game, Ptr<Object_08869CCC_1> self, u32 value)) {
    const Ptr<Object_08ABEAEC_slot_base> rows = address_of(self->f1C);
    const Ptr<Object_08ACD7F4_1> pair_value = address_of(self->f1C.f100);
    {
        Frame frame(game, 0x20u);
        put(game, self, 0x08CD6390u);
        put(game, self + 8u, 0x3F800000u);  // 1.0f
        put(game, self + 4u, 0u);
        for (u32 row = 0u; row < 16u; ++row) {
            for (u32 word_index = 0u; word_index < 4u; ++word_index) put(game, rows + row * 0x10u + word_index * 4u, 0u);
        }
        func_08B28DCC(game, pair_value);
        func_08ABF694(game, self + 0x144u);
        self->f1C.f100.f28.f10 = 0u;
        gt_libc_page_heap_heap_lock(game, pair_value);
        for (u32 row = 0u; row < 16u; ++row) rows->f0[row].f0 = value;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, pair_value));
}

// func_08ABF3CC(_, x) -> a new 344-byte object (func_08B62344) constructed by func_08ABF30C(object, x).
GT_FUNCTION(0x08ABF3CCu, func_08ABF3CC, Word, (Game &game, u32, u32 x)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_08869CCC_1> object = static_cast<u32>(func_08B62344(game, 344u));
    (void)func_08ABF30C(game, object, x);
    return object;
}

// 0x08ABF410 (a0 = this): the destructor 0x08ABEF54 also runs (vtable word 0x08CD6390 stored, 0x08ABF6C0(this + 0x144) and
// 0x08B28DC4(this + 0x11C), then the 16 slots this + 0x110 / +0x114 / +0x118, 0x10 bytes apart downwards: the +0x110 word is
// cleared for every slot, and the slots whose +0x118 word is set have their 0x20-byte elements at +0x114 (count in its word
// -4) released through their first virtual from the last down, the array block and the +0x118 block freed (0x08B61FC0) and
// both words cleared; the vtable word 0x08CD63D8 is stored last and stays in v0), then 0x08B64654(this) frees the object
// itself (a tail call).
GT_FUNCTION(0x08ABF410u, func_08ABF410, Void, (Game &game, Ptr<Object_08869CCC_1> self)) {
    Frame frame(game, 0x40u);
    put(game, self, 0x08CD6390u);
    func_08ABF6C0(game, self + 0x144u);
    func_08B28DC4(game, self + 0x11Cu);
    if (self + 0x1Cu != 0u && self + 0x1Cu != self + 0x11Cu) {
        for (u32 index = 0u; index != 16u; ++index) {
            const Ptr<Object_08ABF410_first> third = self + 0x110u - index * 0x10u;
            const Ptr<Object_08ABF410_first> second = self + 0x114u - index * 0x10u;
            const Ptr<Object_08ABF410_first> first = self + 0x118u - index * 0x10u;
            third->f0 = 0u;  // the branch's delay slot: cleared whether the slot is used or not
            if (first->f0 == 0u) continue;
            const u32 elements = second->f0;
            if (elements != 0u) {
                const u32 end = elements + (word(game, elements - 4u) << 5);
                if (elements != end) {
                    u32 element = end - 0x20u;
                    do {
                        call_pointer(game, word(game, Ptr<Object_08ABF410_element>(element)->f0), {element});
                        element -= 0x20u;
                    } while (second->f0 != element + 0x20u);
                }
                func_08B61FC0(game, elements - 4u);
                // With no element array the slot's other block stays (the asm branches past both).
                if (first->f0 != 0u) func_08B61FC0(game, first->f0);
                second->f0 = 0u;
                first->f0 = 0u;
            }
        }
    }
    put(game, self, 0x08CD63D8u);
    frame.close();
    func_08B64654(game, self);
}

// func_08ABF694 with other constants:
GT_FUNCTION(0x08ABF678u, func_08ABF678, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6420u;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
    return 0x08CD6420u;
}

GT_FUNCTION(0x08ABF694u, func_08ABF694, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6420u;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08ABF6B0u, func_08ABF6B0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD6420u;
    return 0x08CD6420u;
}

GT_FUNCTION(0x08ABF6C0u, func_08ABF6C0, Word, (Game &game, Ptr<u32> a0)) {
    *a0 = 0x08CD6420u;
    return 0x08CD6420u;
}

GT_FUNCTION(0x08ABF6D0u, func_08ABF6D0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6420u;
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABF6E0u, func_08ABF6E0, Void, (Game &game, Ptr<Object_08ABF6E0> self, u32 a1)) {
    self->fC = a1;
    self->f4 = 0u;
    self->f8 = 0u;
}

GT_FUNCTION(0x08ABF6F0u, func_08ABF6F0, Word, (Game &game, Ptr<Object_08ABF6E0> a0, u32 a1)) {
    u32 kept_v1 = 0u;
    kept_v1 = (a0->fC << 3) + a1;
    return word(game, kept_v1 + 0x1Cu);
}

// 0x08ABF704: walks the list from *(a0+4) through 0x08ABF6F0(a0, node) (the next node in v0); each node's
// words +0x18 and +0x1C (at node + 8 * word(a0+0xC)) are cleared. Ends with a0+4 and a0+8 cleared.
GT_FUNCTION(0x08ABF704u, func_08ABF704, Void, (Game &game, Ptr<Object_08ABF704> self)) {
    Frame frame(game, 0x10u);
    Ptr<Object_08ABF704_next> node = self->f4;
    if (node != 0u) {
        u32 next;
        do {
            next = func_08ABF6F0(game, pointer_cast<Object_08ABF6E0>(self), node);
            const u32 base = (self->fC << 3) + node;
            put(game, base + 0x1Cu, 0u);
            put(game, base + 0x18u, 0u);
            node = next;
        } while (node != 0u);
    }
    self->f8 = 0u;
    self->f4 = 0u;
}

// 0x08ABF770: a leaf that links the node a2 into the list of the object at a0. a1 is the node before it (zero: the list
// head at +4); the successor's link goes to +0x1C of the node at a1 or to +8 (the tail). Node records are 8 bytes each,
// indexed by the word at +0xC. Leaves v0 = the address of a2's record and v1 = the old successor.
GT_FUNCTION(0x08ABF770u, func_08ABF770, Word, (Game &game, Ptr<Object_08ABF770> list, Ptr<Object_08ABEA40_1> before, Ptr<Object_08ABEA40_1> node)) {
    u32 result = 0u;
    u32 answer = 0u;
    u32 successor;
    if (before == 0u) {
        successor = list->f4;
        list->f4 = node;
    } else {
        const u32 record = (list->fC << 3) + before;
        successor = word(game, record + 0x1Cu);
        put(game, record + 0x1Cu, node);
    }
    node->f18[list->fC].f0 = before;
    if (successor == 0u) {
        list->f8 = node;
    } else {
        Ptr<Object_08ABEA40_1>(successor)->f18[list->fC].f0 = node;
    }
    answer = (list->fC << 3) + node; result = answer;
    put(game, answer + 0x1Cu, successor);
    return result;
}

GT_FUNCTION(0x08ABF7D4u, func_08ABF7D4, Word, (Game &game, Ptr<Object_08ABF770> first, Ptr<Object_08ABEA40_1> second)) {
    (void)first;
    (void)second;
    return func_08ABF770(game, first, 0u, second);
}

// func_08A1B3B8 with other constants:
GT_FUNCTION(0x08ABF7E0u, func_08ABF7E0, Word, (Game &game, Ptr<Object_08ABF770> first, Ptr<Object_08ABEA40_1> second)) {
    (void)first;
    (void)second;
    return func_08ABF770(game, first, first->f8, second);
}

GT_FUNCTION(0x08ABF868u, func_08ABF868, Word, (Game &game, Ptr<Object_08ABF6E0> self)) {
    return self->f4;
}

GT_FUNCTION(0x08ABF870u, func_08ABF870, Void, (Game &game, Ptr<u32> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08AC01C8(game, self);
    }
    *self = 0x08CD6430u;
}

// 0x08ABF8A0: base 0x08AC01C8, vtable 0x08CD6430.
GT_FUNCTION(0x08ABF8A0u, func_08ABF8A0, Word, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x10u);
    func_08AC01C8(game, self);
    *self = 0x08CD6430u;
    return 0x08CD6430u;
}

GT_FUNCTION(0x08ABF8D0u, func_08ABF8D0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6430u;
    return func_08AC0228(game, self);
}

GT_FUNCTION(0x08ABF8E0u, func_08ABF8E0, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6430u;
    return func_08AC0228(game, self);
}

GT_FUNCTION(0x08ABF8F0u, func_08ABF8F0, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD6430u;
    {
        Frame frame(game, 0x10u);
        func_08AC0228(game, self);
    }
    func_08B64654(game, self);
}

GT_FUNCTION(0x08ABF924u, func_08ABF924, Void, (Game &game, u32 a0, float f0)) {
    constexpr u32 kNotifyDisabled = 0x08CFFB70u;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    func_08ABFFA0(game, a0, 0x08ABFBD8u, f0);
}

GT_FUNCTION(0x08ABF948u, func_08ABF948, Void, (Game &game, u32 a0, float f0)) {
    constexpr u32 kNotifyDisabled = 0x08CFFB70u;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    func_08ABFFA0(game, a0, 0x08ABFBE8u, f0);
}

GT_FUNCTION(0x08ABF96Cu, func_08ABF96C, Void, (Game &game, u32 a0, float f0)) {
    constexpr u32 kNotifyDisabled = 0x08CFFB70u;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    func_08ABFFA0(game, a0, 0x08ABFBF8u, f0);
}

GT_FUNCTION(0x08ABF990u, func_08ABF990, Void, (Game &game, u32 a0)) {
    constexpr u32 kNotifyDisabled = 0x08CFFB70u;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    func_08ABFF20(game, a0, 0x08ABFC08u);
}

GT_FUNCTION(0x08ABF9B4u, func_08ABF9B4, Void, (Game &game, u32 a0)) {
    constexpr u32 kNotifyDisabled = 0x08CFFB70u;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    func_08ABFF20(game, a0, 0x08ABFC18u);
}

GT_FUNCTION(0x08ABF9D8u, func_08ABF9D8, Void, (Game &game, Ptr<u32> self)) {
    *self = 0x08CD64A8u;
    {
        Frame frame(game, 0x10u);
        func_08B1F878(game, pointer_cast<Object_08B1F844>(self));
    }
    func_08B64654(game, self);
}

// 0x08ABFA0C: a1 = a0, a0 = *(a0 + 0xC); j 0x08B1FA64 (a1 is the original object, a0 the member at +0xC).
GT_FUNCTION(0x08ABFA0Cu, func_08ABFA0C, Void, (Game &game, Ptr<Object_08ABFA0C> self)) {
    func_08B1FA64(game, self->fC, pointer_cast<Object_0886B5A4>(self));
}

// func_08ABFAB8(this): the virtual +0x0 when the byte at +0x5D is set, the virtual +0x34 otherwise.
GT_FUNCTION(0x08ABFAB8u, func_08ABFAB8, Word, (Game &game, Ptr<Object_08ABFAB8> a0)) {
    const Ptr<Object_08ABFAB8_vtable> vtable = a0->f0;
    const u32 slot = u8_at(game, a0 + 0x5Du) != 0u ? 0x0u : 0x34u;
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + slot), {a0}).v0;
}

GT_FUNCTION(0x08ABFADCu, func_08ABFADC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABFAE4u, func_08ABFAE4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABFAECu, func_08ABFAEC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABFAF4u, func_08ABFAF4, Void, (Game &)) {
}

GT_FUNCTION(0x08ABFAFCu, func_08ABFAFC, Void, (Game &)) {
}

GT_FUNCTION(0x08ABFB04u, func_08ABFB04, Void, (Game &)) {
}

GT_FUNCTION(0x08ABFB0Cu, func_08ABFB0C, Void, (Game &)) {
}

// func_08ABFB14(this): func_08B34888(this + 4); when the byte +0x5C is set, it is cleared, the virtual +0x8(this) runs
// and func_08B34C1C(this + 4); then func_08B34B24(this + 4) (tail call).
GT_FUNCTION(0x08ABFB14u, func_08ABFB14, Void, (Game &game, Ptr<Object_08ABFAB8> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08B34888(game, address_of(self->f4));
        if (u8_at(game, self + 92u) != 0u) {
            const u32 target = self->f0->f8;
            put8(game, self + 92u, 0u);
            (void)call_pointer(game, target, {self});
            (void)func_08B34C1C(game, address_of(self->f4));
        }
    }
    func_08B34B24(game, address_of(self->f4));
}

// func_08ABFB74(this): func_08ABFA0C on the halves +0x44 then +0x30.
GT_FUNCTION(0x08ABFB74u, func_08ABFB74, Void, (Game &game, Ptr<Object_08ABFB74> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08ABFA0C(game, address_of(self->f44));
    }
    func_08ABFA0C(game, address_of(self->f30));
}

// Runs 0x08C3C654(self), then stores a3 at +0x10 and a2 at +0xC.
GT_FUNCTION(0x08ABFC48u, func_08ABFC48, Void, (Game &game, Ptr<Object_08ABFC48> self, Ptr<Object_08A1AA24> a1, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    func_08C3C654(game, pointer_cast<Object_0886B5A4>(self), a1);
    self->f10 = second;
    self->fC = first;
}

// 0x08ABFC8C (a0 = self, a1 / a2 passed on): vtable 0x08CD6450, +4 initialized, two 0x14-byte members built at +0x30
// (with a1) and +0x44 (with a2) by 0x08ABFC48(that, self, argument, 0); +0x5C / +0x5D and +0x58 cleared. v0 = the
// second construction's result.
GT_FUNCTION(0x08ABFC8Cu, func_08ABFC8C, Void, (Game &game, Ptr<Object_08A1AA24> self, u32 first, u32 second)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CD6450u;
    func_08B28D34(game, address_of(self->f4));
    func_08ABFC48(game, self + 0x30u, self, first, 0u);
    func_08ABFC48(game, self + 0x44u, self, second, 0u);
    put8(game, self + 0x5Du, 0u);
    put(game, self + 0x58u, 0u);
    put8(game, self + 0x5Cu, 0u);
}

// func_08ABFD0C(this, a, b): constructor — vtable 0x08CD6450, the lock +0x4 (func_08B28D34), the two
// halves +0x30 / +0x44 (func_08ABFC48 with a and b), the flags and +0x58 cleared.
GT_FUNCTION(0x08ABFD0Cu, func_08ABFD0C, Void, (Game &game, Ptr<Object_08A1AA24> self, u32 a, u32 b)) {
    self->f0 = 0x08CD6450u;
    Frame frame(game, 0x10u);
    (void)func_08B28D34(game, address_of(self->f4));
    (void)func_08ABFC48(game, self + 48u, self, a, 0u);
    (void)func_08ABFC48(game, self + 68u, self, b, 0u);
    put8(game, self + 93u, 0u);
    put(game, self + 88u, 0u);
    put8(game, self + 92u, 0u);
}

// 0x08ABFDD0(self, key): takes the lock at self + 0xC, walks the binary tree at self + 4 down its +0x10 keys (signed)
// looking for the first node whose key is not below key->+0x10, then func_08B1FA04(self, node, key) and a tail call of
// the unlock func_08B3457C(self + 0xC). A missing tree calls with a null node.
GT_FUNCTION(0x08ABFDD0u, func_08ABFDD0, Void, (Game &game, Ptr<Object_08ABFDD0> self, Ptr<Object_0886B5A4> key)) {
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, self + 0xCu);
        Ptr<Object_08B1FA04_1> node = self->f4;
        if (node != 0u) {
            const s32 wanted = signed_of(key->fC[1u]);
            for (;;) {
                if (wanted < signed_of(node->f10)) break;
                node = node->f8;
                if (node == 0u) break;
            }
        }
        func_08B1FA04(game, self, node, key);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0xCu);
}

// 0x08ABFE64: a1 = a0, a0 = *(a0 + 0xC); j 0x08ABFDD0.
GT_FUNCTION(0x08ABFE64u, func_08ABFE64, Void, (Game &game, Ptr<Object_08ABFE64> self)) {
    func_08ABFDD0(game, self->fC, pointer_cast<Object_0886B5A4>(self));
}

// func_0889DE18 with other constants:
GT_FUNCTION(0x08ABFE70u, func_08ABFE70, Void, (Game &game, Ptr<Object_08ABFE70> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08ABFE64(game, address_of(self->f30));
    }
    func_08ABFE64(game, address_of(self->f44));
}

// func_08ABFF0C(this, v): +0x10 = v, then func_08ABFE9C(the member +0xC, this) (tail call).
GT_FUNCTION(0x08ABFF0Cu, func_08ABFF0C, Word, (Game &game, Ptr<Object_08ABFF0C> self, u32 a1)) {
    const u32 member = self->fC;
    self->f10 = a1;
    return func_08ABFE9C(game, member, pointer_cast<Object_0886B5A4>(self));
}

// func_08ABFF20(this, fn): fn(entry's +0x0) for each node of the list at +0x4 (next +0x8), with the mutex
// at +0xC released around each call.
GT_FUNCTION(0x08ABFF20u, func_08ABFF20, Void, (Game &game, Ptr<Object_08ABFF20> self, u32 fn)) {
    {
        Frame frame(game, 0x20u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0xCu);
        for (Ptr<Object_08ABFF20_next> node = self->f4; node != 0u;) {
            const u32 value = node->f0;
            const Ptr<Object_08ABFF20_next> next = node->f8;
            (void)gt_libc_page_heap_heap_unlock(game, self + 0xCu);
            (void)call_address(game, fn, {value});
            (void)gt_libc_page_heap_heap_lock(game, self + 0xCu);
            node = next;
        }
    }
    gt_libc_page_heap_heap_unlock(game, self + 0xCu);
}

// 0x08ABFFA0 (a0 = the object, a1 = the callback, f12 = the argument): under the object's +0xC lock walks the nodes
// from +4 (the node at the entry, the next at entry + 8), releases the lock around each callback(node, f12) and takes
// it again; the tail call releases it.
GT_FUNCTION(0x08ABFFA0u, func_08ABFFA0, Void, (Game &game, Ptr<Object_08ABFFA0> self, u32 callback, float argument_value)) {
    Frame frame(game, 0x30u);
    const u32 lock = self + 0xCu;
    gt_libc_page_heap_heap_lock(game, lock);
    Ptr<Object_08ABFFA0_entry> entry = self->f4;
    if (entry != 0u) {
        for (;;) {
            const u32 node = entry->f0;
            const Ptr<Object_08ABFFA0_entry> next = entry->f8;
            gt_libc_page_heap_heap_unlock(game, lock);
            call_address(game, callback, {node}, {argument_value}).f0;
            gt_libc_page_heap_heap_lock(game, lock);
            entry = next;
            if (entry == 0u) break;
        }
    }
    frame.close();
    gt_libc_page_heap_heap_unlock(game, lock);
}

} // namespace gt::game
