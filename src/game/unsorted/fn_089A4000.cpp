// Functions from 089A4000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// func_089A40F4(this): func_089BD330, func_089A4070, then the shared object of func_08A36C3C gets this's
// name +0x12C (func_08A34F44).
GT_FUNCTION(0x089A40F4u, func_089A40F4, Void, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_089BD330(game, self, a1);
    (void)func_089A4070(game, self);
    (void)func_08A36C3C(game, frame.at(0u));
    const Ptr<Object_08A34F44> shared = word(game, frame.at(0u));
    if (shared == 0u) (void)gt_core_null_object_check(game);
    (void)func_08A34F44(game, shared, self->f128.f0[1u]);
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089A415Cu, MRootWindow_buildDefaultList, Word, (Game &game, u32, Ptr<Object_0880B184_2> a1)) {
    Frame frame(game, 0x20u);
    func_089A354C(game, frame.at(0u), a1);
    const Ptr<Object_08968668> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_089A4070(game, object);
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Registers the root window's script handlers and static label entries, returning the last registration call's result.
// Takes the root window object.
GT_FUNCTION(0x089A4648u, func_089A4648, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0xA0u);
    Game &context_game = game;
    SavedAndReloaded saved(context_game.rt, context_game.ctx, frame,
                           {{31, 0x9Cu}, {18, 0x98u}, {16, 0x90u}, {17, 0x94u}});
    const Ptr<Object_0880FA20_table> vtable = object->f0;
    const u32 handler = vtable->f108;
    const u32 slot = frame.at(4u);
    func_08B85EB8(game, slot, 0x08CA4D28u, frame.at(1u));
    (void)call_pointer(game, handler, {object, slot});
    const u32 built = word(game, frame.at(4u));
    const u32 representation = built - 0xCu;
    if (representation != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, built - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_089A24E4(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089A5D40u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x089A361Cu);
    func_08B87108(game, object, 0x08CA4DFCu, 0x089A358Cu);
    func_08B87108(game, object, 0x08CA4E08u, 0x089A3F54u);
    func_08B878E8(game, object, 0x08CA4E1Cu, 0x089A3F54u, 0x089A358Cu);
    {
        const u32 first = word(game, 0x08C8C6A0u);
        const u32 second = word(game, 0x08C8C6A4u);
        const u32 third = word(game, 0x08C8C698u);
        const u32 fourth = word(game, 0x08C8C69Cu);
        put(game, frame.at(0x80u), first);
        put(game, frame.at(0x84u), second);
        put(game, frame.at(0x78u), third);
        put(game, frame.at(0x7Cu), fourth);
        func_08BF5E10(game, object, 0x08CA4CCCu, frame.at(0x80u), frame.at(0x78u));
    }
    {
        const u32 first = word(game, 0x08C8C690u);
        const u32 second = word(game, 0x08C8C694u);
        const u32 third = word(game, 0x08C8C688u);
        const u32 fourth = word(game, 0x08C8C68Cu);
        put(game, frame.at(0x70u), first);
        put(game, frame.at(0x74u), second);
        put(game, frame.at(0x68u), third);
        put(game, frame.at(0x6Cu), fourth);
        func_08BF6108(game, object, 0x08CA4C28u, frame.at(0x70u), frame.at(0x68u));
    }
    {
        const u32 first = word(game, 0x08C8C680u);
        const u32 second = word(game, 0x08C8C684u);
        const u32 third = word(game, 0x08C8C678u);
        const u32 fourth = word(game, 0x08C8C67Cu);
        put(game, frame.at(0x60u), first);
        put(game, frame.at(0x64u), second);
        put(game, frame.at(0x58u), third);
        put(game, frame.at(0x5Cu), fourth);
        func_08BF5E10(game, object, 0x08CA4C74u, frame.at(0x60u), frame.at(0x58u));
    }
    {
        const u32 first = word(game, 0x08C8C670u);
        const u32 second = word(game, 0x08C8C674u);
        const u32 third = word(game, 0x08C8C668u);
        const u32 fourth = word(game, 0x08C8C66Cu);
        put(game, frame.at(0x50u), first);
        put(game, frame.at(0x54u), second);
        put(game, frame.at(0x48u), third);
        put(game, frame.at(0x4Cu), fourth);
        func_08BF5E10(game, object, 0x08CA4C8Cu, frame.at(0x50u), frame.at(0x48u));
    }
    {
        const u32 first = word(game, 0x08C8C660u);
        const u32 second = word(game, 0x08C8C664u);
        const u32 third = word(game, 0x08C8C658u);
        const u32 fourth = word(game, 0x08C8C65Cu);
        put(game, frame.at(0x40u), first);
        put(game, frame.at(0x44u), second);
        put(game, frame.at(0x38u), third);
        put(game, frame.at(0x3Cu), fourth);
        func_08BF5E10(game, object, 0x08CA4CA0u, frame.at(0x40u), frame.at(0x38u));
    }
    {
        const u32 first = word(game, 0x08C8C650u);
        const u32 second = word(game, 0x08C8C654u);
        const u32 third = word(game, 0x08C8C648u);
        const u32 fourth = word(game, 0x08C8C64Cu);
        put(game, frame.at(0x30u), first);
        put(game, frame.at(0x34u), second);
        put(game, frame.at(0x28u), third);
        put(game, frame.at(0x2Cu), fourth);
        func_08BF5E10(game, object, 0x08CA4CB4u, frame.at(0x30u), frame.at(0x28u));
    }
    {
        const u32 first = word(game, 0x08C8C640u);
        const u32 second = word(game, 0x08C8C644u);
        const u32 third = word(game, 0x08C8C638u);
        const u32 fourth = word(game, 0x08C8C63Cu);
        put(game, frame.at(0x20u), first);
        put(game, frame.at(0x24u), second);
        put(game, frame.at(0x18u), third);
        put(game, frame.at(0x1Cu), fourth);
        func_08BF5F8C(game, object, 0x08CA4C38u, frame.at(0x20u), frame.at(0x18u));
    }
    {
        const u32 first = word(game, 0x08C8C630u);
        const u32 second = word(game, 0x08C8C634u);
        const u32 third = word(game, 0x08C8C628u);
        const u32 fourth = word(game, 0x08C8C62Cu);
        put(game, frame.at(0x10u), first);
        put(game, frame.at(0x14u), second);
        put(game, frame.at(0x08u), third);
        put(game, frame.at(0x0Cu), fourth);
        func_08BF5E10(game, object, 0x08CA4CE0u, frame.at(0x10u), frame.at(0x08u));
    }
    func_08B87108(game, object, 0x08CA4E2Cu, 0x089A3F54u);
    func_08B87108(game, object, 0x08CA4E3Cu, 0x089A358Cu);
    func_08B87108(game, object, 0x08CA4E4Cu, 0x089A415Cu);
    func_08B87108(game, object, 0x08CA4E60u, 0x089A2B94u);
    func_08B87108(game, object, 0x08CA4E68u, 0x089A2B9Cu);
    func_08B87108(game, object, 0x08CA4E70u, 0x089A2BA4u);
    func_08B87108(game, object, 0x08CA4E7Cu, 0x089A3FECu);
    func_08B87108(game, object, 0x08CA4E88u, 0x089A4D6Cu);
    func_08BE6154(game, object, 0x08CA4E98u, 0u, 0x089A324Cu);
    func_08B87108(game, object, 0x08CA4EB0u, 0x089A53B0u);
    func_08B87108(game, object, 0x08CA4EC8u, 0x089A43E8u);
    return func_08B87108(game, object, 0x08CA4ED8u, 0x089A44F0u);
}

GT_FUNCTION(0x089A4C08u, func_089A4C08, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76C9Cu + 0x8u);
    func_08BE9B60(game, 0x08D76C9Cu, argument_value);
}

GT_FUNCTION(0x089A4C58u, func_089A4C58, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08BF6DC0(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

GT_FUNCTION(0x089A4C9Cu, func_089A4C9C, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BF6DC0(game);
    }
    func_089A4AE4(game, object);
}

GT_FUNCTION(0x089A4D6Cu, MRootWindow_resetToolTip, Word, (Game &game, u32, Ptr<Object_0880B184_2> a1)) {
    Frame frame(game, 0x20u);
    func_089A354C(game, frame.at(0u), a1);
    const Ptr<Object_08968668> object = word(game, frame.at(0u));
    if (object == 0u) gt_core_null_object_check(game);
    func_089A4CBC(game, object);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089A5360u, func_089A5360, Void, (Game &game, Ptr<Object_08968668> self)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = word(game, self + 0x138u) & 1u;
    if (answer == 0u) {
        func_089A5314(game, self);
        func_089A30D4(game, self);
        func_089A4DB8(game, self);
        answer_2 = word(game, self + 0x138u) | 1u;
        put(game, self + 0x138u, answer_2);
    }
}

// --- 0x089A53B0: MRootWindow::setPreloadAfterRealized (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089A53B0u, MRootWindow_setPreloadAfterRealized, Word, (Game &game, u32, Ptr<Object_0880B184_2> a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_089A354C(game, holder, a1);
                                    const Ptr<Object_08968668> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_089A5360(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// func_089A53FC(this): func_08A02244, func_089A30D4 unless bits 0/2 of +0x138, func_089A5314,
// func_089A301C(this, 0), then clears +0x14C.
GT_FUNCTION(0x089A53FCu, func_089A53FC, Void, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A02244(game, pointer_cast<Object_08A02244>(self), a1);
        if ((word(game, self + 0x138u) & 5u) == 0u) (void)func_089A30D4(game, self);
        (void)func_089A5314(game, self);
        func_089A301C(game, self, 0u);
    }
    self->f14C = 0u;
}

// func_089A5450(this): func_08A02218, func_089A5314, func_089A4DB8 unless bits 0/2 of +0x138, then
// clears bit 9 there.
GT_FUNCTION(0x089A5450u, func_089A5450, Void, (Game &game, Ptr<Object_08968668> self, u32 a1)) {
    u32 kept_v1 = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_08A02218(game, pointer_cast<Object_08A02110>(self), a1);
        (void)func_089A5314(game, self);
        if ((word(game, self + 0x138u) & 5u) == 0u) (void)func_089A4DB8(game, self);
    }
    kept_v1 = word(game, self + 0x138u) & ~0x200u;
    put(game, self + 0x138u, kept_v1);
}

// func_089A57D0(this): refresh — func_089BA59C, the name +0x130 = func_08A7BDB0's text (func_08B8A4C0),
// func_089A56E0 and func_089A5314; then func_089A4DB8 when +0x138 & 5 is 1.
GT_FUNCTION(0x089A57D0u, func_089A57D0, Void, (Game &game, Ptr<Object_08968668> self)) {
    u32 answer = 0u;
    {
        Frame frame(game, 0x10u);
        (void)func_089BA59C(game, pointer_cast<Object_089BA59C>(self));
        const Ptr<u8> text = func_08A7BDB0(game, pointer_cast<Object_08A7BDB0>(self));
        const u32 length = gt_libc_strlen(game, text);
        (void)func_08B8A4C0(game, self + 304u, text, length);
        (void)func_089A56E0(game, self);
        (void)func_089A5314(game, self);
    }
    answer = word(game, self + 312u) & 5u;
    if (answer == 1u) func_089A4DB8(game, self);
}

GT_FUNCTION(0x089A5CF0u, func_089A5CF0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08968668> object = func_08A5BC20(game, 0x190u, 0x4u);
    func_089A5BCC(game, object);
    put(game, frame.at(0u), object);
    func_089A274C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089A5D40u, func_089A5D40, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089A5CF0(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089A5D80u, func_089A5D80, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_08968668> object = func_08A5BC20(game, 0x190u, 4u);
    func_089A5BCC(game, object);
    put(game, block, object);
    return func_089A274C(game, out, block);
}

GT_FUNCTION(0x089A6920u, func_089A6920, Word, (Game &game)) {
    return word(game, 0x08CF498Cu);
}

GT_FUNCTION(0x089A692Cu, func_089A692C, Word, (Game &game)) {
    return func_089A6920(game);
}

GT_FUNCTION(0x089A6934u, func_089A6934, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF498Cu, answer);
    return result;
}

GT_FUNCTION(0x089A6958u, func_089A6958, Word, (Game &game)) {
    put(game, 0x08CF498Cu, 0u);
    return ((0x08CF498Cu + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089A6964u, MRootTransition_start, Void, (Game &)) {
}

GT_FUNCTION(0x089A696Cu, func_089A696C, Word, (Game &, u32 self)) {
    return self + 40u;
}

GT_FUNCTION(0x089A6974u, func_089A6974, Word, (Game &, u32 self)) {
    return self + 44u;
}

GT_FUNCTION(0x089A697Cu, func_089A697C, Word, (Game &, u32 self)) {
    return self + 48u;
}

GT_FUNCTION(0x089A6984u, func_089A6984, Word, (Game &, u32 self)) {
    return self + 52u;
}

// func_0899BB04 with other constants:
GT_FUNCTION(0x089A6A34u, func_089A6A34, Word, (Game &game, u32 a0, Ptr<Object_089A6A34_1> a1)) {
    const u32 member = a0 + 0x34u;
    if (member == a1) return member;
    return gt_core_holder_reset(game, member, a1->f0);
}

GT_FUNCTION(0x089A6A50u, func_089A6A50, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x089A6A58u, func_089A6A58, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x089A6A60u, func_089A6A60, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x089A6A68u, func_089A6A68, Void, (Game &game, u32 a0, u32 a1)) {
    func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x089A6A70u, func_089A6A70, Word, (Game &game, Ptr<Object_08808608> a0)) {
    return func_08A76AB4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x089A6A7Cu, func_089A6A7C, Void, (Game &game, Ptr<Object_08808608> first)) {
    (void)first;
    func_08A76AB4(game, first, 0x08CF6ED8u);
}

GT_FUNCTION(0x089A6A88u, func_089A6A88, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_089A6A88_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_089A692C(game);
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

GT_FUNCTION(0x089A6B34u, func_089A6B34, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089A6A88(game, out, source);
}

GT_FUNCTION(0x089A6B74u, func_089A6B74, Word, (Game &game, Ptr<Object_08808608> self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_089A6A88(game, self, name);
}

// 0x089A6C20 (a0 = an object, a1 = a new value): under the lock 0x08CF4994, hands the value to the holder at a0 + 0x14
// (0x089A32B4 with the value staged on the frame), releases the replaced holder and the staged temporary, sets 0x64 at the
// new holder's +0x134 and unlocks (0x08B3457C).
GT_FUNCTION(0x089A6C20u, func_089A6C20, Void, (Game &game, Ptr<Object_089A6C20> self, u32 value)) {
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
    put(game, frame.at(0u), value);
    const u32 staged = frame.at(4u);
    func_089A32B4(game, staged, frame.at(0u));
    if (self + 0x14u != staged) gt_core_holder_reset(game, self + 0x14u, word(game, staged));
    gt_core_holder_destroy(game, staged);
    const Ptr<Object_089A717C_result> holder = self->f14;
    if (holder != 0u) holder->f134 = 0x64u;
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
}

// 0x089A6CBC (a0 = object, a1 = pointer stored on the frame): 0x08A76ACC constructor, the 0x08CBAF98 vtable, the
// 0x089A32B4 block at +0x14 that reads the frame slot, then 0x08A0FD28 twice and 0x08A76AAC four times with the
// 0x08CF6ED8 table; +0x18 and +0x38 are 3, +0x1C is 2.
GT_FUNCTION(0x089A6CBCu, func_089A6CBC, Word, (Game &game, Ptr<Object_089A6C20> self, u32 a1)) {
    u32 result = 0u;
    Frame frame(game, 0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBAF98u;
    put(game, frame.at(0u), a1);
    func_089A32B4(game, self + 0x14u, frame.at(0u));
    self->f1C = 2u;
    self->f18 = 3u;
    func_08A0FD28(game, self + 0x20u, 0x08CF6ED8u);
    func_08A0FD28(game, self + 0x24u, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x28u, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x2Cu, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x30u, 0x08CF6ED8u);
    result = func_08A76AAC(game, self + 0x34u, 0x08CF6ED8u);
    self->f38 = 3u;
    return result;
}

// 0x089A6D70 (a0 = an object, a1 = an argument; nothing): the constructor: 0x08A76ACC on the object, vtable
// 0x08CBAF98 at +0, 0x089A32B4(+0x14, &a1), 3 at +0x18 and 2 at +0x1C, 0x08A0FD28 at +0x20 and +0x24, 0x08A76AAC at
// +0x28, +0x2C, +0x30 and +0x34 (all with the tag 0x08CF6ED8) and 3 at +0x38.
GT_FUNCTION(0x089A6D70u, func_089A6D70, Void, (Game &game, Ptr<Object_089A6C20> self, u32 argument1)) {
    Frame frame(game, 0x20u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBAF98u;
    put(game, frame.at(0u), argument1);
    func_089A32B4(game, self + 0x14u, frame.at(0u));
    self->f18 = 3u;
    self->f1C = 2u;
    func_08A0FD28(game, self + 0x20u, 0x08CF6ED8u);
    func_08A0FD28(game, self + 0x24u, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x28u, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x2Cu, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x30u, 0x08CF6ED8u);
    func_08A76AAC(game, self + 0x34u, 0x08CF6ED8u);
    self->f38 = 3u;
}

// func_089A6E24(_, holder, n, x): for n > 0, the held object (func_089A6B34) takes func_089A354C(x)
// (func_089A6C20).
GT_FUNCTION(0x089A6E24u, func_089A6E24, Void, (Game &game, u32, u32 holder, u32 n, Ptr<Object_0880B184_2> x)) {
    if (static_cast<s32>(n) <= 0) return;
    Frame frame(game, 0x20u);
    (void)func_089A354C(game, frame.at(4u), x);
    (void)func_089A6B34(game, frame.at(0u), holder);
    const Ptr<Object_089A6C20> object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)func_089A6C20(game, object, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x089A6FCCu, func_089A6FCC, Word, (Game &game, u32 self, Ptr<Object_089A6C20> a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
    func_08A0FD38(game, self, a1 + 0x20u);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
    return self;
}

GT_FUNCTION(0x089A7024u, func_089A7024, Word, (Game &game, u32 self, Ptr<Object_089A6C20> a1)) {
    Frame frame(game, 0x10u);
    gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
    func_08A0FD38(game, self, a1 + 0x24u);
    gt_libc_page_heap_heap_unlock(game, 0x08CF4994u);
    return self;
}

GT_FUNCTION(0x089A707Cu, func_089A707C, Word, (Game &game, u32 a0, Ptr<Object_089A707C_1> source)) {
    u32 target = a0 + 0x24u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
        if (target != source) gt_core_holder_reset(game, target, source->f0);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CF4994u));
}

// func_089A717C(this) -> the word at +0x14, read under the lock at 0x08CF4994.
GT_FUNCTION(0x089A717Cu, func_089A717C, Word, (Game &game, Ptr<Object_089A6C20> self)) {
    constexpr u32 kOwnerLock = 0x08CF4994u;
    Frame frame(game, 0x10u);
    (void)gt_libc_page_heap_heap_lock(game, kOwnerLock);
    const Ptr<Object_089A717C_result> value = self->f14;
    (void)gt_libc_page_heap_heap_unlock(game, kOwnerLock);
    return value;
}

// func_089A73B8(this, b): func_089A89A0(b, func_089A717C(this)) when there is an owner and this's
// state (+0x38) isn't 3.
GT_FUNCTION(0x089A73B8u, func_089A73B8, Void, (Game &game, Ptr<Object_089A6C20> self, Ptr<Object_08809BB0_1> b)) {
    u32 owner;
    {
        Frame frame(game, 0x10u);
        owner = func_089A717C(game, self);
    }
    if (owner != 0u && self->f38 != 3u) func_089A89A0(game, b, owner);
}

GT_FUNCTION(0x089A758Cu, func_089A758C, Word, (Game &game, u32 a0, Ptr<Object_089A758C_1> source)) {
    u32 target = a0 + 0x20u;
    {
        Frame frame(game, 0x10u);
        gt_libc_page_heap_heap_lock(game, 0x08CF4994u);
        if (target != source) gt_core_holder_reset(game, target, source->f0);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, 0x08CF4994u));
}

// func_089A7644(this, x): a new 60-byte object (func_08A5BC20(60, 4)) constructed by func_089A6D70(object, x), handed in
// a local holder to func_08A76AB4(this, &holder).
GT_FUNCTION(0x089A7644u, func_089A7644, Void, (Game &game, Ptr<Object_08808608> self, u32 x)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089A6C20> object = func_08A5BC20(game, 60u, 4u);
    (void)func_089A6D70(game, object, x);
    put(game, frame.at(0u), object);
    (void)func_08A76AB4(game, self, frame.at(0u));
}

// func_0881A6C4 with other constants:
GT_FUNCTION(0x089A79F4u, func_089A79F4, Void, (Game &game, u32 self)) {
    std::initializer_list<u32> arguments = {0u};
    Frame frame(game, 0x20u);
    u32 list[8] = {frame.at(0u)};
    unsigned count = 1;
    for (const u32 argument : arguments) list[count++] = argument;
    switch (count) {
    case 2: (void)func_089A7644(game, list[0], list[1]); break;
    case 3: (void)func_089A7644(game, list[0], list[1]); break;
    case 4: (void)func_089A7644(game, list[0], list[1]); break;
    default: (void)func_089A7644(game, list[0], list[1]); break;
    }
    if (self != frame.at(0u)) (void)gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    (void)gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace gt::game
