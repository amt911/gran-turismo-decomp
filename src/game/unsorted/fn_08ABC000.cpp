// Functions from 08ABC000 on, in address order.
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CB4.hpp"
#include "gt/globals/08CD6.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D07.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D77.hpp"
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
    const u32 object = holder->held_object;
    if (object == 0u) return;
    call_slot(game, object, 0x54u, {object, holder});
}

GT_FUNCTION(0x08ABC034u, func_08ABC034, Void, (Game &game, Ptr<Object_08ABBEF8> holder, u32 a1)) {
    if (holder == 0u) return;  // v0 untouched, as in the original
    const Ptr<Object_08ABBEF8_object> object = holder->held_object;
    if (object == 0u) return;
    call_slot(game, object, 0x58u, {object, holder, a1});
}

GT_FUNCTION(0x08ABC10Cu, func_08ABC10C, Void, (Game &game, Ptr<Object_08ABC10C> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x68u, {object, holder});
}

// query_held_object_2(holder) -> the virtual at +0x6C of *holder (object, holder), 0 when either is null.
GT_FUNCTION(0x08ABC138u, query_held_object_2, Word, (Game &game, Ptr<Object_08ABBEF8> holder)) {
    const Ptr<Object_08ABBEF8_object> object = holder != 0u ? Ptr<Object_08ABBEF8_object>(holder->held_object) : nullptr;
    if (object == 0u) return 0u;
    GT_FRAME(0x10u);
    return call_pointer(game, object->method_table->f6C, {object, holder}).v0;
}

GT_FUNCTION(0x08ABC17Cu, func_08ABC17C, Void, (Game &game, Ptr<Object_08ABBFD8> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->held_object;
    if (object == 0u) return;
    call_slot(game, object, 0x70u, {object, holder});
}

GT_FUNCTION(0x08ABC1A8u, start_voice_playback, Void, (Game &game, Ptr<Object_08ABBEF8> holder)) {
    if (holder == 0u) return;
    const Ptr<Object_08ABBEF8_object> object = holder->held_object;
    if (object == 0u) return;
    call_slot(game, object, 0x74u, {object, holder});
}

GT_FUNCTION(0x08ABC1D4u, func_08ABC1D4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = 0x08D70000u;
    Ptr<Object_08ABC1D4_node> node = g_handlers_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABC1D4_obj> obj = node->f4;
        const Ptr<Object_08ABC1D4_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->fC, {obj}).v0;
        node = node->next;
    }
    return result;
}

GT_FUNCTION(0x08ABC220u, func_08ABC220, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = 0x08D70000u;
    Ptr<Object_08ABC220_node> node = g_handlers_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABC220_obj> obj = node->f4;
        const Ptr<Object_08ABC220_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->f10, {obj}).v0;
        node = node->f0;
    }
    return result;
}

GT_FUNCTION(0x08ABC26Cu, func_08ABC26C, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = 0x08D70000u;
    Ptr<Object_08ABC26C_node> node = g_handlers_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABC26C_obj> obj = node->f4;
        const Ptr<Object_08ABC26C_vtable> vtable = obj->f0;
        result = call_pointer(game, vtable->f14, {obj}).v0;
        node = node->next;
    }
    return result;
}

// find_first_handler_answer(x) -> the first non-zero answer of the registered handlers (list at 0x08D7718C, object
// +0x4, virtual +0x18(x)), else 0.
GT_FUNCTION(0x08ABC2B8u, find_first_handler_answer, Word, (Game &game, u32 x)) {
    GT_FRAME(0x10u);
    for (Ptr<Object_08ABC2B8_node> node = g_handlers_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08ABC2B8_handler> handler = node->handler;
        if (const u32 answer = call_pointer(game, handler->method_table->f18, {handler, x}).v0; answer != 0u) {
            return answer;
        }
    }
    return 0u;
}

// 0x08ABC388 (a0 = needle, a1 = key): walks the list at 0x08D7718C. Per node: the object's virtual at vtable+8 with
// (object, key) answers; 0x08B35FD8(answer, needle) decides, and when it is zero the object's virtual at vtable+0x28
// runs with (object, key) and a non-zero answer ends the walk. v0 = that answer, else 0.
GT_FUNCTION(0x08ABC388u, query_handler_by_name, Word, (Game &game, Ptr<u8> needle, u32 key)) {
    GT_FRAME(0x20u);
    u32 result = 0u;
    Ptr<Object_08ABC388_node> node = g_handlers_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABC388_object> object = node->f4;
        const Ptr<Object_08ABC388_vtable> vtable = object->method_table;
        const Ptr<u8> answer = call_pointer(game, vtable->query_method, {object, key}).v0;
        if (gt_libc_strcmp(game, answer, needle) == 0u) {
            const u32 found = call_pointer(game, object->method_table->f28, {object, key}).v0;
            result = found;
            if (found != 0u) break;
        }
        node = node->next;
    }
    return result;
}

// get_values_for_key(key, a, b) -> whether a listener (list at 0x08D7718C) answers its virtual +0x34 (key, a,
// b); otherwise a = 0, b = -1.
GT_FUNCTION(0x08ABC430u, get_values_for_key, Word, (Game &game, u32 key, Ptr<u32> a, Ptr<u32> b)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08ABC430_node> node = g_handlers_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08ABC430_listener> listener = node->f4;
        if (call_pointer(game, listener->f0->f34, {listener, key, a, b}).v0 != 0u) {
            return 1u;
        }
    }
    *a = 0u;
    *b = 0xFFFFFFFFu;
    return 0u;
}

// play_sound_by_key(key, x, pan, pitch, volume): plays the sound key names (get_values_for_key / get_voice_from_holder) with pan
// (and 1), pitch, volume and x (set_pan, set_pitch, set_volume, func_08ABBFD8), func_08ABC008 and
// func_08ABC17C.
GT_FUNCTION(0x08ABC4C4u, play_sound_by_key, Void, (Game &game, u32 key, u32 x, float pan, float pitch, float volume)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 answer = get_values_for_key(game, key, &local_0, &local_4);
    if (answer == 0u) return;
    const Ptr<Object_08ABBFD8> voice = get_voice_from_holder(game, local_0, local_4);
    if (voice == 0u) return;
    (void)set_pan(game, pointer_cast<Object_08ABBF54>(voice), pan, 1.0f);
    (void)set_pitch(game, pointer_cast<Object_08ABBF80>(voice), pitch);
    (void)set_volume(game, pointer_cast<Object_08ABBFAC>(voice), volume);
    (void)func_08ABBFD8(game, voice, x);
    (void)func_08ABC008(game, voice);
    func_08ABC17C(game, voice);
}

GT_FUNCTION(0x08ABC584u, release_held_sound, Void, (Game &game, Ptr<Object_08ABC584> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->held_sound;
    if (object == 0u) return;
    call_slot(game, object, 0x2Cu, {object, holder});
}

// forward_query_to_object_2(holder, x) -> the held object's virtual +0x1C(holder, x), 0 without one.
GT_FUNCTION(0x08ABC608u, forward_query_to_object_2, Word, (Game &game, Ptr<Object_08ABC608> holder, u32 a1)) {
    if (holder == 0u) return 0u;
    const Ptr<Object_08ABC608_object> object = holder->held_object;
    if (object == 0u) return 0u;
    GT_FRAME(0x10u);
    return call_pointer(game, object->f0->f1C, {object, holder, a1}).v0;
}

GT_FUNCTION(0x08ABC650u, func_08ABC650, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08ABC650_node> node = g_handlers_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08ABC650_object> object = node->f4;
            call_pointer(game, object->method_table->fC, {object});
        }
    }
}

GT_FUNCTION(0x08ABC69Cu, func_08ABC69C, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08ABC69C_node> node = g_handlers_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08ABC69C_object> object = node->f4;
            call_pointer(game, object->method_table->f10, {object});
        }
    }
}

GT_FUNCTION(0x08ABC6E8u, func_08ABC6E8, Word, (Game &game)) {
    GT_FRAME(0x10u);
    low_word_before(game, 0x08D70000u);
    u32 result = 0x08D70000u;
    Ptr<Object_08ABC6E8_node> node = g_handlers_list_head;
    while (node != 0u) {
        const Ptr<Object_08ABC6E8_obj> obj = node->f4;
        const Ptr<Object_08ABC6E8_vtable> vtable = obj->method_table;
        result = call_pointer(game, vtable->f14, {obj}).v0;
        node = node->next;
    }
    return result;
}

GT_FUNCTION(0x08ABC75Cu, func_08ABC75C, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    return methods_08CD6248;
}

GT_FUNCTION(0x08ABC76Cu, Class_08CD6248_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    return methods_08CD6248;
}

GT_FUNCTION(0x08ABC77Cu, Class_08CD6248_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6248;
    operator_delete(game, self);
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

// find_first_object_answer(x, y) -> the first non-zero virtual +0x10 (object, x, y) over the objects (+0x4) of the chain at 0x08D77190, else 0.
GT_FUNCTION(0x08ABC844u, find_first_object_answer, Word, (Game &game, u32 x, u32 y)) {
    GT_FRAME(0x10u);
    u32 returned = 0u;
    for (Ptr<Object_08ABC844_node> node = g_objects_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08ABC844_object> object = node->f4;
        const u32 result = call_pointer(game, object->f0->f10, {object, x, y}).v0; returned = result;
        if (result != 0u) {
            return result;
        }
    }
    return returned;
}

GT_FUNCTION(0x08ABC92Cu, release_music_source, Void, (Game &game, Ptr<Object_08ABC92C> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x14u, {object, holder});
}

GT_FUNCTION(0x08ABCC48u, forward_fade_time, Void, (Game &game, Ptr<Object_08ABCC1C> holder, float f0)) {
    if (holder == 0u) return;
    const Ptr<Object_08ABCC1C_child> object = holder->child;
    if (object == 0u) return;
    call_slot(game, object, 0x38u, {object, holder}, {f0});
}

GT_FUNCTION(0x08ABCC74u, invoke_held_object_virtual, Void, (Game &game, Ptr<Object_08ABCC74> holder)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x2Cu, {object, holder});
}

GT_FUNCTION(0x08ABCCA0u, set_volume_2, Void, (Game &game, Ptr<Object_08ABCCA0> holder, float f0)) {
    if (holder == 0u) return;
    const u32 object = holder->f0;
    if (object == 0u) return;
    call_slot(game, object, 0x3Cu, {object, holder}, {f0});
}

GT_FUNCTION(0x08ABCCCCu, call_all_listed_objects, Word, (Game &game)) {
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    u32 result = kHi0x08D7;
    {
        Ptr<Object_08ABCCCC_head> head = g_objects_list_head;
        for (Ptr<Object_08ABCCCC_head> node = head; node != 0u; node = node->f0) {
            const Ptr<Object_08ABCCCC_object> object = node->f4;
            result = call_pointer(game, object->method_table->f8, {object}).v0;
        }
    }
    return result;
}

GT_FUNCTION(0x08ABCD18u, notify_all_listed_objects, Word, (Game &game)) {
    constexpr u32 kHi0x08D7 = 0x08D70000u;
    GT_FRAME(0x10u);
    u32 result = kHi0x08D7;
    {
        Ptr<Object_08ABCD18_head> head = g_objects_list_head;
        for (Ptr<Object_08ABCD18_head> node = head; node != 0u; node = node->next) {
            const Ptr<Object_08ABCD18_object> object = node->f4;
            result = call_pointer(game, object->method_table->fC, {object}).v0;
        }
    }
    return result;
}

// 0x08ABCD8C: the list head at 0x08D77190; for every node the object at +4 (a0) takes the virtual at +0xC.
GT_FUNCTION(0x08ABCD8Cu, call_hooks_and_node_methods, Void, (Game &game)) {
    GT_FRAME(0x10u);
    call_hooks_on_all_nodes(game);
    for (Ptr<Object_08ABCD8C_node> node = g_objects_list_head; node != 0u; node = node->next) {
        const Ptr<Object_08ABCD8C_object> object = node->f4;
        const Ptr<Object_08ABCD8C_table> table = object->f0;
        const u32 method = table->fC;
        ;  // v1 and v0 as the asm holds them at the `jalr`
        call_pointer(game, method, {object});
    }
}

// 0x08ABCDE0: the same over 0x08D77190 (object at +4, next at +0) with the virtual at +8, then a tail call of 0x08ABB298.
GT_FUNCTION(0x08ABCDE0u, notify_all_registered_objects_2, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
        Ptr<Object_08ABCDE0_node> node = g_objects_list_head;
        while (node != 0u) {
            const Ptr<Object_08ABCDE0_object> object = node->f4;
            call_pointer(game, object->f0->f8, {object});
            node = node->next;
        }
    }
    broadcast_to_all_lists(game);
}

// ---- 0x08ABCE2C ----
// An initializer: 0x08ABC650(), 0x08ABC318(0x08CB438C, 1), its result stored at 0x08CFFAA8 (in the next call's delay
// slot), 0x08ABBC10(), then 0x08ABCDE0() finishes. The two calls that set no a0 run with what the previous callee left
// there, which a decompiled caller cannot see: it passes the a0 it received instead.
GT_FUNCTION(0x08ABCE2Cu, initialize_handlers_and_notify_objects, Void, (Game &game)) {
    GT_FRAME(0x10u);
    func_08ABC650(game);
    const u32 handle = find_first_handler_result(game, text_08CB438C, 1u);
    g_handler_instance = handle;
    func_08ABBC10(game);
    frame.close();
    notify_all_registered_objects_2(game);
}

// 0x0891A660 (a0 = object): slot 0x44 of the vtable (the object's first word, left in v0) is called with the
// object, then the word at +0x1F8 is tail-called in call_method_along_chain; v0 is the virtual call's result.
// 0x08AA643C (a0 = object): read_bytes_from_held_object(a0, &two_bytes, 2) fills a two-byte frame buffer; v0 = the 16-bit value
// read back big-endian.
// 0x08ABCE64: call_hooks_and_node_methods(), func_08ABBBB8(), release_held_sound(singleton 0x08CFFAA8), then func_08ABC69C as a tail
// call with the singleton (the last call's registers are what it gets; a0 is modelled as the value it was called
// with).
GT_FUNCTION(0x08ABCE64u, run_hooks_and_handlers, Void, (Game &game)) {
    u32 instance;
    {
        GT_FRAME(0x10u);
        call_hooks_and_node_methods(game);
        func_08ABBBB8(game);
        instance = g_handler_instance;
        release_held_sound(game, instance);
    }
    func_08ABC69C(game);
}

// Class_08CD62B8_construct(this): Class_08CD6308_construct(this), vtable 0x08CD62B8, byte +0x84 = 0, the global 0x08CFFAAC = this.
GT_FUNCTION(0x08ABCEB4u, Class_08CD62B8_construct, Void, (Game &game, Ptr<Object_08ABCEB4> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD6308_construct(game, pointer_cast<Object_08ABD208>(self));
    }
    self->method_table = methods_08CD62B8;
    self->f84 = 0u;
    g_global_manager = self;
}

// 0x08ABCEF0 (a0 = self): base 0x08ABD2E4, vtable 0x08CD62B8 at +0, a zero byte at +0x84 and the global at 0x08CFFAAC takes
// the object; v0 is the `lui` base of that global store, which is what the register holds at exit.
GT_FUNCTION(0x08ABCEF0u, Class_08CD62B8_construct_2, Word, (Game &game, Ptr<Object_08ABCEB4> self)) {
    GT_FRAME(0x10u);
    Class_08CD6308_construct(game, pointer_cast<Object_08ABD208>(self));
    self->method_table = methods_08CD62B8;
    self->f84 = 0u;
    g_global_manager = self;
    return ((data_08D07AAC) & 0xFFFF0000u);
}

GT_FUNCTION(0x08ABCF2Cu, func_08ABCF2C, Word, (Game &game, Ptr<Object_08ABCEB4> self)) {
    self->method_table = methods_08CD62B8;
    g_global_manager = 0u;
    return func_08ABD254(game, pointer_cast<Object_08ABD208>(self));
}

// func_08ABCF2C with other constants:
GT_FUNCTION(0x08ABCF44u, Class_08CD62B8_destroy, Word, (Game &game, Ptr<Object_08ABCEB4> self)) {
    self->method_table = methods_08CD62B8;
    g_global_manager = 0u;
    return func_08ABD254(game, pointer_cast<Object_08ABD208>(self));
}

// Destructor: restores the vtable, clears the singleton and runs the base destructor.
GT_FUNCTION(0x08ABCF5Cu, Class_08CD62B8_destroy_and_free, Void, (Game &game, Ptr<Object_08ABCEB4> self)) {
    {
        GT_FRAME(0x10u);
        self->method_table = methods_08CD62B8;
        g_global_manager = 0u;
        func_08ABD254(game, pointer_cast<Object_08ABD208>(self));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABCF98u, func_08ABCF98, Void, (Game &game, Ptr<Object_08ABCF98> self, u32 value)) {
    self->f84 = value;
}

GT_FUNCTION(0x08ABCFA0u, func_08ABCFA0, Void, (Game &)) {
}

// Creates the object's worker with a callback record and keeps its handle at +4.
GT_FUNCTION(0x08ABCFB8u, create_object_worker_thread, Word, (Game &game, Ptr<Object_08ABCFB8> self)) {
    GT_FRAME(0x20u);
    self->f14 = 1u;
    put(game, frame.at(0x4u), self);
    put(game, frame.at(0x0u), 0x08ABCFA8u);
    const u32 first = get_ranged_priority(game, 5u, 0u);
    const u32 second = func_08B2E134(game, first);
    const u32 handle = create_tagged_thread_record(game, frame.at(0x0u), self + 0x8u, second, 0u);
    self->thread_handle = handle;
    return handle;
}

// Clears the flag byte at +0x14 and continues with the member at +4.
GT_FUNCTION(0x08ABD01Cu, func_08ABD01C, Word, (Game &game, Ptr<Object_08ABD01C> self)) {
    const u32 member = self->f4;
    self->f14 = 0u;
    return destroy_and_delete_global_thread(game, member);
}

GT_FUNCTION(0x08ABD02Cu, func_08ABD02C, Word, (Game &game, Ptr<Object_08ABD02C> self)) {
    return self->f14;
}

// 0x08ABD034 (a0 = an object): the state word at +0x10 takes func_08B2E750(a0)'s answer; the virtual +0x2C runs,
// then — while the virtual +8 answers non-zero — the virtual +0x34, the virtual +0x38, the virtual +8 again and,
// when it is still non-zero, the virtual +0x3C before the loop repeats. The virtual +0x30 ends the function, which
// leaves -1 in the state word and in v0.
GT_FUNCTION(0x08ABD034u, run_object_loop, Word, (Game &game, Ptr<Object_08ABD034> self)) {
    GT_FRAME(0x10u);
    self->f10 = func_08B2E750(game);
    call_pointer(game, self->method_table->f2C, {self});
    if (call_pointer(game, self->method_table->f8, {self}).v0 != 0u) {
        for (;;) {
            call_pointer(game, self->method_table->f34, {self});
            call_pointer(game, self->method_table->f38, {self});
            if (call_pointer(game, self->method_table->f8, {self}).v0 == 0u) break;
            call_pointer(game, self->method_table->f3C, {self});
        }
    }
    call_pointer(game, self->method_table->f30, {self});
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
GT_FUNCTION(0x08ABD12Cu, func_08ABD12C, Word, (Game &game, Ptr<Object_08ABD12C> self, u32 candidate)) {
    const bool larger = static_cast<s32>(self->f1C) < static_cast<s32>(candidate);
    if (larger) self->f1C = candidate;
    return larger ? 1u : 0u;
}

// Links the node at the head of the global list.
GT_FUNCTION(0x08ABD198u, register_callback_2, Word, (Game &game, Ptr<Object_08ABD198> node, u32 value, u32 a2)) {
    node->callback = value;
    node->f4 = a2;
    const u32 head = g_callback_list;
    node->next = head;
    g_callback_list = node;
    return head;
}

// Links the node a0 into the list head at 0x08D025BC (value at +0, a2 at +4, old head at +8).
GT_FUNCTION(0x08ABD1B4u, push_callback_node, Word, (Game &game, Ptr<Object_08ABD1B4> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    const u32 old = g_callback_list;
    self->next = old;
    g_callback_list = self;
    return old;
}

// Links the node a0 into the list head at 0x08D025B8 (value at +0, a2 at +4, old head at +8).
GT_FUNCTION(0x08ABD1D0u, register_second_list_callback, Word, (Game &game, Ptr<Object_08ABD1D0> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    const u32 old = g_second_callback_list;
    self->f8 = old;
    g_second_callback_list = self;
    return old;
}

// Links the node a0 into the list head at 0x08D025B8 (value at +0, a2 at +4, old head at +8).
GT_FUNCTION(0x08ABD1ECu, push_second_list_callback, Word, (Game &game, Ptr<Object_08ABD1EC> self, u32 value, u32 a2)) {
    self->f0 = value;
    self->f4 = a2;
    const u32 old = g_second_callback_list;
    self->next = old;
    g_second_callback_list = self;
    return old;
}

GT_FUNCTION(0x08ABD208u, Class_08CD6308_destroy_and_free, Void, (Game &game, Ptr<Object_08ABD208> self)) {
    self->method_table = methods_08CD6308;
    {
        GT_FRAME(0x10u);
        Class_08CD6360_destroy(game, address_of(self->f20.method_table));
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABD240u, Class_08CD6308_destroy, Word, (Game &game, Ptr<Object_08ABD208> self)) {
    self->method_table = methods_08CD6308;
    return Class_08CD6360_destroy(game, address_of(self->f20.method_table));
}

GT_FUNCTION(0x08ABD254u, func_08ABD254, Word, (Game &game, Ptr<Object_08ABD208> self)) {
    self->method_table = methods_08CD6308;
    const Ptr<Object_08B240C0> member = address_of(self->f20);
    return Class_08CD6360_destroy(game, address_of(member->method_table));
}

GT_FUNCTION(0x08ABD268u, push_item_to_ring, Word, (Game &game, Ptr<Object_08ABD268> self, Ptr<u8> item)) {
    // Under the lock, copies the item into the next slot of the ring and commits it.
    const u32 lock = self + 0x3C;
    const Ptr<Object_08B242AC> ring = address_of(self->ring);
    GT_FRAME(0x10);
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 base = ring->f10;
    const u32 position = ring->write_index;
    const u32 stride = ring->stride;
    gt_libc_memcpy(game, base + position * stride, item, stride);
    advance_write_position(game, ring, 1);
    gt_libc_page_heap_heap_unlock(game, lock);
    return 1;
}

// 0x08ABD398 (a0 = this): constructor. Fields +4..+0x1C, 0x08C3C47C(this + 0x20), eight words at +0x64 zeroed, 0x08B344E0(this + 0x3C),
// 0x08B24D20(this + 0x20, this + 0x64, 8, 4), then a tail call of 0x08B3457C(this + 0x3C). v0 = the 0x08B24D20 result.
GT_FUNCTION(0x08ABD398u, Class_08CD6308_construct_2, Word, (Game &game, Ptr<Object_08ABD208> self)) {
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08B240C0> first = address_of(self->f20);
        const Ptr<Object_08ABD2E4_buffer> table = self + 0x64u;
        self->method_table = methods_08CD6308;
        self->f10 = 0xFFFFFFFFu;
        self->f18 = 1u;
        self->f4 = 0u;
        self->f8 = 0u;
        self->fC = 0u;
        self->f14 = 0u;
        self->f15 = 0u;
        self->f1C = 0u;
        Class_08CD6360_construct(game, address_of(first->method_table));
        Ptr<Object_08ABD2E4_buffer> entry = table;
        for (u32 pair_value = 0; pair_value < 4u; ++pair_value) {
            entry->f0 = 0u;
            entry->f4 = 0u;
            ++entry;
        }
        const Ptr<Object_08ACD7F4_1> member = address_of(first->lock);
        gt_libc_page_heap_heap_lock(game, member);
        set_buffer(game, first, table, 8u, 4u);
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, self + 0x20u + 0x1Cu));
}

GT_FUNCTION(0x08ABD5A8u, func_08ABD5A8, Word, (Game &game)) {
    const u32 answer = g_08CFFAC0;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4394, text_08CB43AC);
    result = answer_2;
    g_08CFFAC0 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABD6BCu, init_or_destroy_cd1d88_static_object, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return Class_08CD1D88_construct(game, &g_language_list_object, text_08CB43BC);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return Class_08CD1D88_destroy(game, &g_language_list_object);
    return 0xFFFFu;
}

GT_FUNCTION(0x08ABD820u, func_08ABD820, Word, (Game &game)) {
    const u32 answer = g_08CFFAE0;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB43F0, data_fallback_text);
    result = answer_2;
    g_08CFFAE0 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABD864u, func_08ABD864, Word, (Game &game)) {
    const u32 answer = g_08CFFAE4;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB43FC, text_08CB4408);
    result = answer_2;
    g_08CFFAE4 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABD8A8u, func_08ABD8A8, Word, (Game &game)) {
    const u32 answer = g_08CFFAE8;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4410, text_08CB4420);
    result = answer_2;
    g_08CFFAE8 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABD8ECu, func_08ABD8EC, Word, (Game &game)) {
    const u32 answer = g_08CFFAEC;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB442C, text_08CB4440);
    result = answer_2;
    g_08CFFAEC = answer_2;
    return result;
}

GT_FUNCTION(0x08ABD930u, func_08ABD930, Word, (Game &game)) {
    const u32 answer = g_08CFFAF0;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4450, text_08CB4460);
    result = answer_2;
    g_08CFFAF0 = answer_2;
    return result;
}

// get_product_version(): the word 0x08CFFAF4 = get_string_or_default(0x08CB446C, 0x08CB447C) the first time.
GT_FUNCTION(0x08ABD974u, get_product_version, Word, (Game &game)) {
    const u32 answer = g_product_version;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB446C, text_08CB447C);
    result = answer_2;
    g_product_version = answer_2;
    return result;
}

// get_version_branch() -> the object cached at 0x08CFFAF8, made on first use by get_string_or_default(0x08CB4488,
// 0x08CB4498).
GT_FUNCTION(0x08ABD9B8u, get_version_branch, Word, (Game &game)) {
    constexpr u32 kCache = &g_version_branch_cache;
    const u32 answer = word(game, kCache);
    u32 result = answer;
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4488, text_08CB4498);
    result = answer_2;
    put(game, kCache, answer_2);
    return result;
}

GT_FUNCTION(0x08ABD9FCu, func_08ABD9FC, Word, (Game &game)) {
    const u32 answer = g_08CFFAFC;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB44A4, text_08CB44B8);
    result = answer_2;
    g_08CFFAFC = answer_2;
    return result;
}

GT_FUNCTION(0x08ABDA40u, func_08ABDA40, Word, (Game &game)) {
    const u32 answer = g_08CFFB00;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB44C8, text_08CB44D8);
    result = answer_2;
    g_08CFFB00 = answer_2;
    return result;
}

// get_parental_level() -> the word 0x08CFFB08, get_integer_or_default(0x08CB44DC, -1) the first time (byte 0x08CFFB04).
GT_FUNCTION(0x08ABDA84u, get_parental_level, Word, (Game &game)) {
    if (g_parental_level_is_ready == 0) {
        g_parental_level_is_ready = 1u;
        GT_FRAME(0x10u);
        g_parental_level_value = get_integer_or_default(game, text_08CB44DC, 0xFFFFFFFFu);
    }
    return g_parental_level_value;
}

GT_FUNCTION(0x08ABDAD4u, func_08ABDAD4, Word, (Game &game)) {
    const u32 answer = g_08CFFB0C;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB44EC, text_08CB44F8);
    result = answer_2;
    g_08CFFB0C = answer_2;
    return result;
}

GT_FUNCTION(0x08ABDB18u, func_08ABDB18, Word, (Game &game)) {
    const u32 answer = g_08CFFB10;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB450C, text_08CB4518);
    result = answer_2;
    g_08CFFB10 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABDB5Cu, func_08ABDB5C, Word, (Game &game)) {
    const u32 answer = g_08CFFB14;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4528, text_08CB453C);
    result = answer_2;
    g_08CFFB14 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABDBA0u, func_08ABDBA0, Word, (Game &game)) {
    const u32 answer = g_08CFFB18;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB454C, text_08CB455C);
    result = answer_2;
    g_08CFFB18 = answer_2;
    return result;
}

GT_FUNCTION(0x08ABDBE4u, func_08ABDBE4, Word, (Game &game)) {
    const u32 answer = g_08CFFB1C;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4560, text_08CB4568);
    result = answer_2;
    g_08CFFB1C = answer_2;
    return result;
}

// get_game_region_code(): the global 0x08CFFB20 = get_string_or_default(0x08CB457C, 0x08CB458C) when it isn't set yet.
GT_FUNCTION(0x08ABDC28u, get_game_region_code, Word, (Game &game)) {
    const u32 answer = g_game_region_code;
    u32 result = answer;
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB457C, text_08CB458C);
    result = answer_2;
    g_game_region_code = answer_2;
    return result;
}

// get_product_number_short(): unless 0x08CFFB24 is set, the string 0x08CFFB28 is looked up once: get_string_or_default with the
// key 0x08CB4590 and the fallback 0x08CB45A8.
GT_FUNCTION(0x08ABDC6Cu, get_product_number_short, Word, (Game &game)) {
    const u32 done = g_product_number_table;
    if (done != 0u) {
        return done;
    }
    const u32 cached = g_product_number_short_cache;
    if (cached != 0u) {
        return cached;
    }
    GT_FRAME(0x10u);
    const u32 found = get_string_or_default(game, text_08CB4590, text_08CB45A8);
    g_product_number_short_cache = found;
    return found;
}

GT_FUNCTION(0x08ABDCF8u, get_overridable_cached_string, Word, (Game &game)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const u32 answer = g_overridable_cached_string;
        result = answer;
        if (answer == 0u) {
            const u32 answer_2 = g_overridable_cached_string_first;
            result = answer_2;
            if (answer_2 == 0u) g_overridable_cached_string_first = (result = get_string_or_default(game, text_08CB45B4, text_08CB45C8));
        }
    }
    return result;
}

GT_FUNCTION(0x08ABDD48u, func_08ABDD48, Void, (Game &game, u32 value)) {
    g_overridable_cached_string = value;
}

GT_FUNCTION(0x08ABDDA4u, func_08ABDDA4, Void, (Game &game, u32 value)) {
    g_once_initialized_value = value;
}

GT_FUNCTION(0x08ABDDB0u, get_overridable_cached_string_2, Word, (Game &game)) {
    u32 result = 0u;
    GT_FRAME(0x10u);
    {
        const u32 answer = g_overridable_cached_string_2;
        result = answer;
        if (answer == 0u) {
            const u32 answer_2 = g_overridable_cached_string_second;
            result = answer_2;
            if (answer_2 == 0u) g_overridable_cached_string_second = (result = get_string_or_default(game, text_08CB45F8, text_08CB460C));
        }
    }
    return result;
}

GT_FUNCTION(0x08ABDE00u, func_08ABDE00, Void, (Game &game, u32 value)) {
    g_overridable_cached_string_2 = value;
}

GT_FUNCTION(0x08ABDE0Cu, get_fallback_pdi_version_string, Word, (Game &game)) {
    const u32 answer = g_fallback_pdi_version_string;
    u32 result = answer;  // v0 ends as the word, or as the lookup's result
    if (answer != 0u) return result;
    GT_FRAME(0x10u);
    const u32 answer_2 = get_string_or_default(game, text_08CB4618, text_08CB4624);
    result = answer_2;
    g_fallback_pdi_version_string = answer_2;
    return result;
}

// Constructor that links the object at the head of a global list and registers it.
GT_FUNCTION(0x08ABDE50u, Class_08CD6370_construct, Word, (Game &game, Ptr<Object_08ABDE50> self, u32 argument_value)) {
    self->method_table = methods_08CD6370;
    const Ptr<Object_08ABDE50_node> node = address_of(self->node);
    const u32 head = g_registered_objects_list_head;
    self->node.head = head;
    node->owner = self;
    g_registered_objects_list_head = node;
    return push_static_node_onto_global_list(game, address_of(self->fC), &g_static_init_list_node, argument_value, self);
}

GT_FUNCTION(0x08ABDE8Cu, func_08ABDE8C, Void, (Game &game, Ptr<Object_08ABDE50> self)) {
    self->method_table = methods_08CD6370;
    func_08B1DE1C(game);
}

GT_FUNCTION(0x08ABDEA0u, Class_08CD6370_destroy, Void, (Game &game, Ptr<Object_08ABDE50> self)) {
    self->method_table = methods_08CD6370;
    func_08B1DE1C(game);
}

GT_FUNCTION(0x08ABDEB4u, Class_08CD6370_destroy_and_free, Void, (Game &game, Ptr<Object_08ABDE50> self)) {
    self->method_table = methods_08CD6370;
    {
        GT_FRAME(0x10u);
        func_08B1DE1C(game);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABDF30u, func_08ABDF30, Void, (Game &)) {
}

GT_FUNCTION(0x08ABDF38u, func_08ABDF38, Void, (Game &)) {
}

GT_FUNCTION(0x08ABDF40u, func_08ABDF40, Void, (Game &)) {
}

GT_FUNCTION(0x08ABDF48u, call_all_registered_objects, Void, (Game &game)) {
    GT_FRAME(0x10u);
    {
        for (Ptr<Object_08ABDF48_node> node = g_registered_objects_list_head; node != 0u; node = node->next) {
            const Ptr<Object_08ABDF48_object> object = node->f4;
            call_pointer(game, object->method_table->fC, {object});
        }
    }
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
GT_FUNCTION(0x08ABDF94u, run_static_init_destroy_2, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) push_static_node_onto_global_list(game, &g_static_init_list_node, &g_static_node, text_08CB4630, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority == 0xFFFFu) func_08B1DE1C(game);
}

// Class_08CD6370_construct with other constants:
GT_FUNCTION(0x08ABE008u, Class_08CD6370_construct_2, Word, (Game &game, Ptr<Object_08ABDE50> self, u32 argument_value)) {
    self->method_table = methods_08CD6370;
    const Ptr<Object_08ABDE50_node> node = address_of(self->node);
    const u32 head = g_registered_objects_list_head;
    self->node.head = head;
    node->owner = self;
    g_registered_objects_list_head = node;
    return push_static_node_onto_global_list(game, address_of(self->fC), &g_static_init_list_node, argument_value, self);
}

GT_FUNCTION(0x08ABE044u, func_08ABE044, Word, (Game &game)) {
    GT_FRAME(0x10u);
    u32 result = ((0x08D77194u + 0x8000u) & 0xFFFF0000u);
    for (Ptr<Object_08ABE044_next> node = g_registered_objects_list_head; node != 0u;) {
        const Ptr<Object_08ABE044_object> object = node->f4;
        const Ptr<Object_08ABE044_table> table = object->method_table;
        result = call_pointer(game, table->method, {object}).v0;
        const Ptr<Object_08ABE044_next> next = node->next;
        node = next;
    }
    return result;
}

// format_time(milliseconds, buffer, size): formats a time with the formatter gt_libc_snprintf(buffer, size, pattern, ...):
// "h, m, s, ms" with the pattern 0x08CB4644 when the hours are nonzero, otherwise "m, s, ms" with 0x08CB4658; the value
// 0x481907FF (no time) copies 0x08CB4638 through libc_strncpy instead. The divisions are the compiler's multiply-high
// forms of / 1000 and / 60. A leaf ending in a tail jump.
GT_FUNCTION(0x08ABE090u, format_time, Void, (Game &game, u32 total, Ptr<u8> buffer, u32 size)) {
    if (total == 0x481907FFu) { libc_strncpy(game, buffer, text_08CB4638, size); return; }
    const auto high = [](u32 a, u32 b) { return static_cast<u32>((static_cast<u64>(a) * b) >> 32); };
    const u32 seconds = high(total, 0x10624DD3u) >> 6;
    const u32 minutes = high(seconds, 0x88888889u) >> 5;
    const u32 hours = high(minutes, 0x88888889u) >> 5;
    const u32 millis = total - seconds * 1000u;
    const u32 second = seconds - minutes * 60u;
    const u32 minute = minutes - hours * 60u;
    if (signed_of(hours) > 0) { gt_libc_snprintf(game, buffer, size, text_08CB4644, hours, minute, second, millis); return; }
    gt_libc_snprintf(game, buffer, size, text_08CB4658, minute, second, millis, millis);
}

// format_signed_time(milliseconds, buffer, size): the signed form of format_time: formats through gt_libc_snprintf(buffer, size,
// pattern, ...): "s, ms" with 0x08CB4670 while the minutes are not positive, "m, s, ms" with 0x08CB4658 while the hours
// are not positive, otherwise "h, m, s, ms" with 0x08CB4644; 0x481907FF copies 0x08CB4668 through libc_strncpy. The
// divisions are the compiler's signed multiply-high forms of / 1000 and / 60. A leaf ending in a tail jump.
GT_FUNCTION(0x08ABE178u, format_signed_time, Void, (Game &game, u32 total, Ptr<u8> buffer, u32 size)) {
    if (total == 0x481907FFu) { libc_strncpy(game, buffer, text_08CB4668, size); return; }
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
    if (signed_of(minute) <= 0) { gt_libc_snprintf(game, buffer, size, text_08CB4670, second, millis, seconds, minutes * 60u); return; }
    if (signed_of(hours) <= 0) { gt_libc_snprintf(game, buffer, size, text_08CB4658, minute, second, millis, millis); return; }
    gt_libc_snprintf(game, buffer, size, text_08CB4644, hours, minute, second, millis);
}

// Formats a number into a2, inserts a comma every three characters and copies the result back.
GT_FUNCTION(0x08ABE2ACu, format_number_with_commas, Word, (Game &game, u32 low, u32 high, Ptr<u8> buffer, u32 size, u32, u32, u32, u32)) {
    GT_FRAME(0x90u);
    gt_libc_snprintf(game, buffer, size, text_08CB467C, size, low, high);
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
    return libc_strncpy(game, buffer, frame.at(0u) + start, size);
}

// format_money_string(value (64-bit in a0/a1), text, size): writes value in decimal with thousands separators into text
// (libc_strncpy copies at most size): non-positive values copy the string 0x08CB4684; when get_game_region_code() equals
// 0x08CB4688 the value is scaled by 100 first. Separators by language 0x08D69524: 3 a space, below 3 or from 9 a comma,
// otherwise a dot.
GT_FUNCTION(0x08ABE53Cu, format_money_string, Word, (Game &game, u32 low, u32 high, Ptr<u8> text, u32 size)) {
    GT_FRAME(0xB0u);
    if (signed_of(high) < 0 || (high == 0u && low == 0u)) {
        return libc_strncpy(game, text, text_08CB4684, size);
    }
    const Ptr<u8> unit = get_game_region_code(game);
    const u32 differs = gt_libc_strcmp(game, unit, text_08CB4688);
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
        const u64 both = divide_signed_int64(game, low, high, 10u, 0u);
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
    const s32 language = signed_of(g_language_setting->language_index);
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
    return libc_strncpy(game, text, frame.at(0x40u + start), size);
}

// Formats the unpacked form of a 64-bit value (first, second) into buffer: a signed half and five bytes (looks like a date and time),
// in an order chosen by func_08B49688. A zero value goes to libc_strncpy with the string at 0x08C906BC instead.
GT_FUNCTION(0x08ABE8B8u, format_date_time_2, Void, (Game &game, u32 first, u32 second, Ptr<u8> buffer, u32 size)) {
    GT_SHARED_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_20, 0x20u);
    GT_LOCAL(u32, local_24, 0x24u);
    if ((first | second) == 0u) {
        frame.close();
        libc_strncpy(game, buffer, table_date_time_format, size);
        return;
    }
    const u64 unpacked = convert_seconds_to_date_time(game, first, second);
    const u32 low = static_cast<u32>(unpacked);
    const u32 high = static_cast<u32>(unpacked >> 32);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    local_20 = low;
    local_24 = high;
    const u32 sixth = u8_at(game, frame.at(0x16u));
    const u32 fifth = u8_at(game, frame.at(0x15u));
    const u32 fourth = u8_at(game, frame.at(0x14u));
    const u32 third = u8_at(game, frame.at(0x13u));
    const u32 month = u8_at(game, frame.at(0x12u));
    const u32 year = static_cast<u32>(s16_at(game, frame.at(0x10u)));
    const u32 order = func_08B49688(game, g_language_setting->language_index);
    local_0 = sixth;
    if (order == 0u) {
        gt_libc_snprintf(game, buffer, size, text_08CB46C4, year, month, third, fourth, fifth);
    } else {
        gt_libc_snprintf(game, buffer, size, text_08CB46C4, third, month, year, fourth, fifth);
    }
}

// call_second_virtual_if_present with other constants:
GT_FUNCTION(0x08ABEA10u, Class_08CD6390_call_virtual_if_present, Void, (Game &game, Ptr<Object_08869CCC_1> object)) {
    if (object == 0u) return;
    {
        const Ptr<Object_08869254_table> table = object->method_table;
        const u32 method = table->method;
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
GT_FUNCTION(0x08ABEAECu, Class_08CD6390_take_free_pool_object, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->pools.tail);
    gt_libc_page_heap_heap_lock(game, lock);
    const Ptr<Object_08ABEAEC_slot_base> slot_base = address_of(self->pools);
    Ptr<Object_08ABEAEC_slot> slot = 0u;
    u32 index = 0u;
    Ptr<Object_08AD401C> taken = 0u;
    u32 seat_count = 0u;
    bool found = false;
    for (;;) {
        slot = address_of(slot_base->slots[index]);
        seat_count = slot->used_count;
        const u32 capacity = slot->capacity;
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
        if (slot->stack == 0u) {
            const u32 capacity = slot->capacity;
            const Ptr<Object_08ABEAEC_storage> storage = static_cast<u32>(operator_new_array(game, (capacity << 5) + 4u));
            storage->capacity = capacity;
            const Ptr<Object_08ABEAEC_buffer> items = address_of(storage->items);
            Ptr<Object_08ABEAEC_buffer> item = items;
            for (u32 built = 0u; built != capacity; ++built) {
                func_08AD408C(game, address_of(item->f0));
                ++item;
            }
            const u32 capacity_again = slot->capacity;
            slot->buffer = items;
            const Ptr<u32> array = static_cast<u32>(operator_new_array(game, capacity_again << 2));
            slot->stack = array;
            slot->used_count = 0u;
            if (array != 0u) {
                const Ptr<Object_08ABEAEC_buffer> buffer = slot->buffer;
                if (buffer != 0u) {
                    const u32 count = slot->capacity;
                    for (u32 at = 0u; at != count; ++at) array[at] = buffer + at * 0x20u;
                }
            }
        }
        taken = slot->stack[seat_count];
        slot->used_count = seat_count + 1u;
    }
    gt_libc_page_heap_heap_unlock(game, lock);
    if (taken != 0u) initialize_taken_pool_object(game, taken, self, slot_index & 0xFFu);
    return taken;
}

// 0x08ABECA0 (a0 = an object): under the lock 0x08B344E0(object + 0x11C), each of the 16 records of 0x10 bytes at +0x1C has its word +4
// cleared and, when its table (+0xC) and its block (+8) are set and its count (+0) is non-zero, the table's entries i get the address
// block + 32 * i; 0x08B3457C(the lock), 0x08ABF6E0(object + 0x144, 0) and four zero words at +0xC..+0x18 follow; v0 = 4.
GT_FUNCTION(0x08ABECA0u, Class_08CD6390_reset_pools, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08ACD7F4_1> lock = address_of(self->pools.tail);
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
    for (u32 index = 0u; index < 4u; ++index) self->slots[index] = 0u;
    return 4u;
}

// Class_08CD6390_run_callbacks_and_release_flagged(this): invoke_callback_with_argument on every entry of the set at +0x144 (func_08ABF868 first,
// func_08ABF6F0 next) without bit 15 of its +0x4, then release_flagged_nodes(this).
GT_FUNCTION(0x08ABEEE0u, Class_08CD6390_run_callbacks_and_release_flagged, Word, (Game &game, Ptr<Object_08869CCC_1> self)) {
    {
        GT_FRAME(0x10u);
        for (Ptr<Object_08AD4050> entry = func_08ABF868(game, self + 0x144u); entry != 0u;
             entry = func_08ABF6F0(game, self + 0x144u, entry))
            if (((entry->flags >> 15) & 1u) == 0u) (void)invoke_callback_with_argument(game, entry);
    }
    return release_flagged_nodes(game, self);
}

GT_FUNCTION(0x08ABF0D0u, destroy_sixteen_arrays_and_mutex, Word, (Game &game, Ptr<Object_08ABF0D0> self)) {
    constexpr u32 kVtableDestroying = methods_08CD6390;
    constexpr u32 kVtableBase = methods_08CD63D8;
    GT_FRAME(0x40u);
    self->vtable = kVtableDestroying;
    Class_08CD6420_destroy(game, address_of(self->mutex));
    LightMutex_delete_mutex(game, self + 0x11Cu);
    for (u32 index = 0u; index != 16u; ++index) {
        const Ptr<u32> word_slot = self + 0x110u - index * 0x10u;
        const Ptr<Object_08ABF0D0_array_slot> array_slot = self + 0x114u - index * 0x10u;
        const Ptr<Object_08ABF0D0_block_slot> block_slot = self + 0x118u - index * 0x10u;
        *word_slot = 0u;
        if (block_slot->f0 == 0u) continue;
        const Ptr<Object_08ABF0D0_element> elements = array_slot->elements;
        if (elements == 0u) continue;
        const Ptr<Object_08ABF0D0_element> end = elements + (word(game, elements - 4u) << 5);
        Ptr<Object_08ABF0D0_element> last = end;
        if (elements != end) {
            u32 element = end - 0x20u;
            do {
                last = element;
                const Ptr<Object_08ABF0D0_table> table = Ptr<Object_08ABF0D0_element>(element)->f0;
                const u32 target = table->target;
                call_pointer(game, target, {element});
                element -= 0x20u;
            } while (array_slot->elements != last);
        }
        operator_delete_array(game, last - 4u);
        const u32 block = block_slot->f0;
        if (block != 0u) operator_delete_array(game, block);
        array_slot->elements = 0u;
        block_slot->f0 = 0u;
    }
    self->vtable = kVtableBase;
    return kVtableBase;
}

// 0x08ABF24C (a0 = self, a1 = value): the object's vtable and a 1.0 at +8, 16 zeroed 16-byte rows from +0x1C, the two
// members 0x08B28DCC(self + 0x11C) and 0x08ABF694(self + 0x144), the word at +0x154 cleared, 0x08B344E0(self + 0x11C), then
// 16 rows get `value` in their first word, and 0x08B3457C(self + 0x11C) is the tail call.
GT_FUNCTION(0x08ABF24Cu, Class_08CD6390_construct, Word, (Game &game, Ptr<Object_08869CCC_1> self, u32 value)) {
    const Ptr<Object_08ABEAEC_slot_base> rows = address_of(self->pools);
    const Ptr<Object_08ACD7F4_1> pair_value = address_of(self->pools.tail);
    {
        GT_FRAME(0x20u);
        self->method_table = pointer_cast<Object_08869254_table>(methods_08CD6390);
        self->f8 = float_of(0x3F800000u);  // 1.0f
        self->f4 = 0u;
        for (u32 row = 0u; row < 16u; ++row) {
            for (u32 word_index = 0u; word_index < 4u; ++word_index) put(game, rows + row * 0x10u + word_index * 4u, 0u);
        }
        LightMutex_create(game, pair_value);
        construct_empty(game, self + 0x144u);
        self->pools.tail.channel.first_node = 0u;
        gt_libc_page_heap_heap_lock(game, pair_value);
        for (u32 row = 0u; row < 16u; ++row) rows->slots[row].capacity = value;
    }
    return static_cast<u32>(gt_libc_page_heap_heap_unlock(game, pair_value));
}

// create_instance(_, x) -> a new 344-byte object (operator_new) constructed by Class_08CD6390_construct_2(object, x).
GT_FUNCTION(0x08ABF3CCu, create_instance, Word, (Game &game, u32, u32 x)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08869CCC_1> object = static_cast<u32>(operator_new(game, 344u));
    (void)Class_08CD6390_construct_2(game, object, x);
    return object;
}

// 0x08ABF410 (a0 = this): the destructor 0x08ABEF54 also runs (vtable word 0x08CD6390 stored, 0x08ABF6C0(this + 0x144) and
// 0x08B28DC4(this + 0x11C), then the 16 slots this + 0x110 / +0x114 / +0x118, 0x10 bytes apart downwards: the +0x110 word is
// cleared for every slot, and the slots whose +0x118 word is set have their 0x20-byte elements at +0x114 (count in its word
// -4) released through their first virtual from the last down, the array block and the +0x118 block freed (0x08B61FC0) and
// both words cleared; the vtable word 0x08CD63D8 is stored last and stays in v0), then 0x08B64654(this) frees the object
// itself (a tail call).
GT_FUNCTION(0x08ABF410u, Class_08CD6390_destroy_and_free, Void, (Game &game, Ptr<Object_08869CCC_1> self)) {
    GT_FRAME(0x40u);
    self->method_table = pointer_cast<Object_08869254_table>(methods_08CD6390);
    Class_08CD6420_destroy(game, self + 0x144u);
    LightMutex_delete_mutex(game, self + 0x11Cu);
    if (self + 0x1Cu != 0u && self + 0x1Cu != self + 0x11Cu) {
        for (u32 index = 0u; index != 16u; ++index) {
            const Ptr<u32> third = self + 0x110u - index * 0x10u;
            const Ptr<Object_08ABF410_second> second = self + 0x114u - index * 0x10u;
            const Ptr<Object_08ABF410_first> first = self + 0x118u - index * 0x10u;
            *third = 0u;  // the branch's delay slot: cleared whether the slot is used or not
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
                operator_delete_array(game, elements - 4u);
                // With no element array the slot's other block stays (the asm branches past both).
                if (first->f0 != 0u) operator_delete_array(game, first->f0);
                second->f0 = 0u;
                first->f0 = 0u;
            }
        }
    }
    self->method_table = pointer_cast<Object_08869254_table>(methods_08CD63D8);
    frame.close();
    operator_delete(game, self);
}

// construct_empty with other constants:
GT_FUNCTION(0x08ABF678u, Class_08CD6420_construct, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6420;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
    return methods_08CD6420;
}

GT_FUNCTION(0x08ABF694u, construct_empty, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6420;
    for (const u32 offset : {0xCu, 4u, 8u}) put(game, self + offset, 0u);
}

GT_FUNCTION(0x08ABF6B0u, func_08ABF6B0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6420;
    return methods_08CD6420;
}

GT_FUNCTION(0x08ABF6C0u, Class_08CD6420_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6420;
    return methods_08CD6420;
}

GT_FUNCTION(0x08ABF6D0u, Class_08CD6420_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6420;
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABF6E0u, func_08ABF6E0, Void, (Game &game, Ptr<Object_08ABF6E0> self, u32 value)) {
    self->index = value;
    self->f4 = 0u;
    self->f8 = 0u;
}

GT_FUNCTION(0x08ABF6F0u, func_08ABF6F0, Word, (Game &game, Ptr<Object_08ABF6E0> self, u32 node)) {
    const u32 value = (self->index << 3) + node;
    return word(game, value + 0x1Cu);
}

// 0x08ABF704: walks the list from *(a0+4) through 0x08ABF6F0(a0, node) (the next node in v0); each node's
// words +0x18 and +0x1C (at node + 8 * word(a0+0xC)) are cleared. Ends with a0+4 and a0+8 cleared.
GT_FUNCTION(0x08ABF704u, clear_list, Void, (Game &game, Ptr<Object_08ABF704> self)) {
    GT_FRAME(0x10u);
    Ptr<Object_08ABF704_next> node = self->node;
    if (node != 0u) {
        u32 next;
        do {
            next = func_08ABF6F0(game, pointer_cast<Object_08ABF6E0>(self), node);
            const u32 base = (self->capacity << 3) + node;
            put(game, base + 0x1Cu, 0u);
            put(game, base + 0x18u, 0u);
            node = next;
        } while (node != 0u);
    }
    self->f8 = 0u;
    self->node = 0u;
}

// 0x08ABF770: a leaf that links the node a2 into the list of the object at a0. a1 is the node before it (zero: the list
// head at +4); the successor's link goes to +0x1C of the node at a1 or to +8 (the tail). Node records are 8 bytes each,
// indexed by the word at +0xC. Leaves v0 = the address of a2's record and v1 = the old successor.
GT_FUNCTION(0x08ABF770u, insert_node_after, Word, (Game &game, Ptr<Object_08ABF770> list, Ptr<Object_08ABEA40_1> before, Ptr<Object_08ABEA40_1> node)) {
    u32 successor;
    if (before == 0u) {
        successor = list->successor;
        list->successor = node;
    } else {
        const u32 record = (list->record_base << 3) + before;
        successor = word(game, record + 0x1Cu);
        put(game, record + 0x1Cu, node);
    }
    node->links[list->record_base].f0 = before;
    if (successor == 0u) {
        list->tail = node;
    } else {
        Ptr<Object_08ABEA40_1>(successor)->links[list->record_base].f0 = node;
    }
    const u32 result = (list->record_base << 3) + node;
    put(game, result + 0x1Cu, successor);
    return result;
}

GT_FUNCTION(0x08ABF7D4u, func_08ABF7D4, Word, (Game &game, Ptr<Object_08ABF770> first, Ptr<Object_08ABEA40_1> second)) {
    (void)first;
    (void)second;
    return insert_node_after(game, first, 0u, second);
}

// func_08A1B3B8 with other constants:
GT_FUNCTION(0x08ABF7E0u, func_08ABF7E0, Word, (Game &game, Ptr<Object_08ABF770> first, Ptr<Object_08ABEA40_1> second)) {
    (void)first;
    (void)second;
    return insert_node_after(game, first, first->tail, second);
}

GT_FUNCTION(0x08ABF868u, func_08ABF868, Word, (Game &game, Ptr<Object_08ABF6E0> self)) {
    return self->f4;
}

GT_FUNCTION(0x08ABF870u, Class_08CD6430_construct, Void, (Game &game, Ptr<u32> self)) {
    {
        GT_FRAME(0x10u);
        (void)Class_08CD6440_construct(game, self);
    }
    *self = methods_08CD6430;
}

// 0x08ABF8A0: base 0x08AC01C8, vtable 0x08CD6430.
GT_FUNCTION(0x08ABF8A0u, Class_08CD6430_construct_2, Word, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x10u);
    Class_08CD6440_construct(game, self);
    *self = methods_08CD6430;
    return methods_08CD6430;
}

GT_FUNCTION(0x08ABF8D0u, func_08ABF8D0, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6430;
    return func_08AC0228(game, self);
}

GT_FUNCTION(0x08ABF8E0u, Class_08CD6430_destroy, Word, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6430;
    return func_08AC0228(game, self);
}

GT_FUNCTION(0x08ABF8F0u, Class_08CD6430_destroy_and_free, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD6430;
    {
        GT_FRAME(0x10u);
        func_08AC0228(game, self);
    }
    operator_delete(game, self);
}

GT_FUNCTION(0x08ABF924u, run_first_timed_entry_callback, Void, (Game &game, u32 self, float seconds)) {
    constexpr u32 kNotifyDisabled = &g_notify_disabled;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    for_each_entry_with_float(game, self, 0x08ABFBD8u, seconds);
}

GT_FUNCTION(0x08ABF948u, run_second_timed_entry_callback, Void, (Game &game, u32 self, float seconds)) {
    constexpr u32 kNotifyDisabled = &g_notify_disabled;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    for_each_entry_with_float(game, self, 0x08ABFBE8u, seconds);
}

GT_FUNCTION(0x08ABF96Cu, run_third_timed_entry_callback, Void, (Game &game, u32 self, float seconds)) {
    constexpr u32 kNotifyDisabled = &g_notify_disabled;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    for_each_entry_with_float(game, self, 0x08ABFBF8u, seconds);
}

GT_FUNCTION(0x08ABF990u, run_first_entry_callback, Void, (Game &game, u32 self)) {
    constexpr u32 kNotifyDisabled = &g_notify_disabled;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    for_each_entry(game, self, 0x08ABFC08u);
}

GT_FUNCTION(0x08ABF9B4u, run_second_entry_callback, Void, (Game &game, u32 self)) {
    constexpr u32 kNotifyDisabled = &g_notify_disabled;
    if (u8_at(game, kNotifyDisabled) != 0u) return;
    for_each_entry(game, self, 0x08ABFC18u);
}

GT_FUNCTION(0x08ABF9D8u, Class_08CD6440_destroy, Void, (Game &game, Ptr<u32> self)) {
    *self = methods_08CD64A8;
    {
        GT_FRAME(0x10u);
        destroy_class_base_with_light_mutex(game, pointer_cast<Object_08B1F844>(self));
    }
    operator_delete(game, self);
}

// 0x08ABFA0C: a1 = a0, a0 = *(a0 + 0xC); j 0x08B1FA64 (a1 is the original object, a0 the member at +0xC).
GT_FUNCTION(0x08ABFA0Cu, func_08ABFA0C, Void, (Game &game, Ptr<Object_08ABFA0C> self)) {
    remove_node_locked(game, self->list, pointer_cast<Object_0886B5A4>(self));
}

// dispatch_virtual_by_flag(this): the virtual +0x0 when the byte at +0x5D is set, the virtual +0x34 otherwise.
GT_FUNCTION(0x08ABFAB8u, dispatch_virtual_by_flag, Word, (Game &game, Ptr<Object_08ABFAB8> self)) {
    const Ptr<Object_08ABFAB8_vtable> vtable = self->vtable;
    const u32 slot = u8_at(game, self + 0x5Du) != 0u ? 0x0u : 0x34u;
    low_word_before(game, vtable);
    return call_address(game, word(game, vtable + slot), {self}).v0;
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

// dispatch_late_request_under_lock(this): RecursiveLock_acquire(this + 4); when the byte +0x5C is set, it is cleared, the virtual +0x8(this) runs
// and pulse_first_waiter(this + 4); then RecursiveLock_release(this + 4) (tail call).
GT_FUNCTION(0x08ABFB14u, dispatch_late_request_under_lock, Void, (Game &game, Ptr<Object_08ABFAB8> self)) {
    {
        GT_FRAME(0x10u);
        (void)RecursiveLock_acquire(game, address_of(self->lock));
        if (u8_at(game, self + 92u) != 0u) {
            const u32 target = self->vtable->f8;
            put8(game, self + 92u, 0u);
            (void)call_pointer(game, target, {self});
            (void)pulse_first_waiter(game, address_of(self->lock));
        }
    }
    RecursiveLock_release(game, address_of(self->lock));
}

// call_on_both_members(this): func_08ABFA0C on the halves +0x44 then +0x30.
GT_FUNCTION(0x08ABFB74u, call_on_both_members, Void, (Game &game, Ptr<Object_08ABFB74> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08ABFA0C(game, address_of(self->f44));
    }
    func_08ABFA0C(game, address_of(self->first_member));
}

// Runs 0x08C3C654(self), then stores a3 at +0x10 and a2 at +0xC.
GT_FUNCTION(0x08ABFC48u, initialize_two_value_member, Void, (Game &game, Ptr<Object_08ABFC48> self, Ptr<Object_08A1AA24> value, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    func_08C3C654(game, pointer_cast<Object_0886B5A4>(self), value);
    self->f10 = second;
    self->fC = first;
}

// 0x08ABFC8C (a0 = self, a1 / a2 passed on): vtable 0x08CD6450, +4 initialized, two 0x14-byte members built at +0x30
// (with a1) and +0x44 (with a2) by 0x08ABFC48(that, self, argument, 0); +0x5C / +0x5D and +0x58 cleared. v0 = the
// second construction's result.
GT_FUNCTION(0x08ABFC8Cu, Class_08CD6450_construct, Void, (Game &game, Ptr<Object_08A1AA24> self, u32 first, u32 second)) {
    GT_FRAME(0x10u);
    self->method_table = methods_08CD6450;
    RecursiveLock_reset(game, address_of(self->lock));
    initialize_two_value_member(game, self + 0x30u, self, first, 0u);
    initialize_two_value_member(game, self + 0x44u, self, second, 0u);
    put8(game, self + 0x5Du, 0u);
    put(game, self + 0x58u, 0u);
    put8(game, self + 0x5Cu, 0u);
}

// Class_08CD6450_construct_2(this, a, b): constructor — vtable 0x08CD6450, the lock +0x4 (RecursiveLock_reset), the two
// halves +0x30 / +0x44 (initialize_two_value_member with a and b), the flags and +0x58 cleared.
GT_FUNCTION(0x08ABFD0Cu, Class_08CD6450_construct_2, Void, (Game &game, Ptr<Object_08A1AA24> self, u32 a, u32 b)) {
    self->method_table = methods_08CD6450;
    GT_FRAME(0x10u);
    (void)RecursiveLock_reset(game, address_of(self->lock));
    (void)initialize_two_value_member(game, self + 48u, self, a, 0u);
    (void)initialize_two_value_member(game, self + 68u, self, b, 0u);
    put8(game, self + 93u, 0u);
    put(game, self + 88u, 0u);
    put8(game, self + 92u, 0u);
}

// 0x08ABFDD0(self, key): takes the lock at self + 0xC, walks the binary tree at self + 4 down its +0x10 keys (signed)
// looking for the first node whose key is not below key->+0x10, then insert_node_before_locked(self, node, key) and a tail call of
// the unlock gt_libc_page_heap_heap_unlock(self + 0xC). A missing tree calls with a null node.
GT_FUNCTION(0x08ABFDD0u, insert_sorted_by_key, Void, (Game &game, Ptr<Object_08ABFDD0> self, Ptr<Object_0886B5A4> key)) {
    {
        GT_FRAME(0x10u);
        gt_libc_page_heap_heap_lock(game, self + 0xCu);
        Ptr<Object_08B1FA04_1> node = self->head;
        if (node != 0u) {
            const s32 wanted = signed_of(key->key[1u]);
            for (;;) {
                if (wanted < signed_of(node->f10)) break;
                node = node->next;
                if (node == 0u) break;
            }
        }
        insert_node_before_locked(game, self, node, key);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0xCu);
}

// 0x08ABFE64: a1 = a0, a0 = *(a0 + 0xC); j 0x08ABFDD0.
GT_FUNCTION(0x08ABFE64u, func_08ABFE64, Void, (Game &game, Ptr<Object_08ABFE64> self)) {
    insert_sorted_by_key(game, self->list, pointer_cast<Object_0886B5A4>(self));
}

// prepare_held_objects with other constants:
GT_FUNCTION(0x08ABFE70u, apply_to_both_members, Void, (Game &game, Ptr<Object_08ABFE70> self)) {
    {
        GT_FRAME(0x10u);
        (void)func_08ABFE64(game, address_of(self->f30));
    }
    func_08ABFE64(game, address_of(self->f44));
}

// func_08ABFF0C(this, v): +0x10 = v, then reposition_node_if_listed(the member +0xC, this) (tail call).
GT_FUNCTION(0x08ABFF0Cu, func_08ABFF0C, Word, (Game &game, Ptr<Object_08ABFF0C> self, u32 value)) {
    const u32 member = self->fC;
    self->f10 = value;
    return reposition_node_if_listed(game, member, pointer_cast<Object_0886B5A4>(self));
}

// for_each_entry(this, fn): fn(entry's +0x0) for each node of the list at +0x4 (next +0x8), with the mutex
// at +0xC released around each call.
GT_FUNCTION(0x08ABFF20u, for_each_entry, Void, (Game &game, Ptr<Object_08ABFF20> self, u32 fn)) {
    {
        GT_FRAME(0x20u);
        (void)gt_libc_page_heap_heap_lock(game, self + 0xCu);
        for (Ptr<Object_08ABFF20_next> node = self->head; node != 0u;) {
            const u32 value = node->f0;
            const Ptr<Object_08ABFF20_next> next = node->next;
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
GT_FUNCTION(0x08ABFFA0u, for_each_entry_with_float, Void, (Game &game, Ptr<Object_08ABFFA0> self, u32 callback, float argument_value)) {
    GT_FRAME(0x30u);
    const u32 lock = self + 0xCu;
    gt_libc_page_heap_heap_lock(game, lock);
    Ptr<Object_08ABFFA0_entry> entry = self->f4;
    if (entry != 0u) {
        for (;;) {
            const u32 node = entry->f0;
            const Ptr<Object_08ABFFA0_entry> next = entry->next;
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
