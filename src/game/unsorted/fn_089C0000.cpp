// Functions from 089C0000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/089B.hpp"
#include "gt/types/089C.hpp"
#include "gt/types/089D.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x089C0538 (a0 = the output string, a1 = source object, a2 = a count, a3 = pointer to the held object): with a positive
// count the held object's virtual +0x3C is stored as a flag byte at +0x260 of the object 0x089BEE4C looks up (asserted
// non-null); with a count of at most 0 that flag goes the other way round into the output through 0x08A85B1C. v0 = the last
// release.
GT_FUNCTION(0x089C0538u, MMovieFace_appendExt, Word, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_089C0538_3> holder)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) > 0) {
        const Ptr<Object_089C0538_object> object = holder->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 flag = call_pointer(game, object->f0->f3C, {object}).v0 != 0u ? 1u : 0u;
        const u32 local = frame.at(8u);
        func_089BEE4C(game, local, source);
        const Ptr<Object_089C0538_looked_up> looked_up = word(game, local);
        if (looked_up == 0u) gt_core_null_object_check(game);
        looked_up->f260 = flag;
        return gt_core_holder_destroy(game, local);
    }
    func_089BEE4C(game, frame.at(0u), source);
    const Ptr<Object_089C0538_looked_up_v2> looked_up = word(game, frame.at(0u));
    if (looked_up == 0u) gt_core_null_object_check(game);
    const u32 flag = looked_up->f260;
    const u32 text = frame.at(4u);
    adhoc_new_integer_object(game, text, flag != 0u ? 1u : 0u);
    // The asm's `lw $a1, 4($sp)` sits in the delay slot of the `beq`, so a1 holds word(text) on both paths.
    const u32 text_word = word(game, text);
    if (out != text) gt_core_holder_reset(game, out, text_word);
    gt_core_holder_destroy(game, text);
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x089C062Cu, func_089C062C, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76D64u + 0x8u);
    func_08BE9B60(game, 0x08D76D64u, argument_value);
}

GT_FUNCTION(0x089C067Cu, func_089C067C, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08BFFCE4(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

// Registers the movie-face script handlers on the object and sets its current handle.
// The object is the registration owner; the frame holds the temporary string and slot buffer.
GT_FUNCTION(0x089C09ACu, func_089C09AC, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0880FA20_table> table = object->f0;
    const u32 slot_target = table->f108;
    func_08B85EB8(game, frame.at(4u), 0x08CA5EB4u, frame.at(1u));
    call_pointer(game, slot_target, {object, frame.at(4u)});
    const u32 data = word(game, frame.at(4u));
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, data - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_089DF9E4(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089BFEB0u);
    func_08B86FB0(game, object, 0x08CA5F24u, 0x089BE834u);
    func_08B86FB0(game, object, 0x08CA5F30u, 0x089BE83Cu);
    func_08B86FB0(game, object, 0x08CA5F3Cu, 0x089BE844u);
    func_08B86FB0(game, object, 0x08CA5F44u, 0x089BE84Cu);
    func_08B86FB0(game, object, 0x08CA5F50u, 0x089BE854u);
    func_08B86FB0(game, object, 0x08CA5F5Cu, 0x089BE85Cu);
    func_08B86FB0(game, object, 0x08CA5F68u, 0x089BE864u);
    func_08B878E8(game, object, 0x08CA5F74u, 0x089C0EA8u, 0x089C1368u);
    func_08B87108(game, object, 0x08CA5F80u, 0x089C121Cu);
    func_08B87108(game, object, 0x08CA5F8Cu, 0x089C0DA8u);
    func_08B87108(game, object, 0x08CA5F9Cu, 0x089BEE8Cu);
    func_08B87108(game, object, 0x08CA5FA8u, 0x089BFCA8u);
    func_08B87108(game, object, 0x08CA5FB4u, 0x089C151Cu);
    func_08B87108(game, object, 0x08CA5FBCu, 0x089C11D0u);
    func_08B87108(game, object, 0x08CA5FC4u, 0x089BFEF0u);
    func_08B87108(game, object, 0x08CA5FD0u, 0x089BFF7Cu);
    func_08B87108(game, object, 0x08CA5FDCu, 0x089C0008u);
    func_08B87108(game, object, 0x08CA5FECu, 0x089C0094u);
    func_08B87108(game, object, 0x08CA5FF8u, 0x089BF400u);
    func_08B87108(game, object, 0x08CA6000u, 0x089C0160u);
    func_08B87108(game, object, 0x08CA6008u, 0x089C01E8u);
    func_08B878E8(game, object, 0x08CA6010u, 0x089C0270u, 0x089C0270u);
    func_08B878E8(game, object, 0x08CA6014u, 0x089C0360u, 0x089C0360u);
    func_08B878E8(game, object, 0x08CA6020u, 0x089C0450u, 0x089C0450u);
    func_08B87108(game, object, 0x08CA602Cu, 0x089BF634u);
    func_08B87108(game, object, 0x08CA603Cu, 0x089BF978u);
    func_08B87108(game, object, 0x08CA604Cu, 0x089BF86Cu);
    func_08B87108(game, object, 0x08CA6054u, 0x089BF92Cu);
    func_08B87108(game, object, 0x08CA6060u, 0x089BFA78u);
    func_08B87108(game, object, 0x08CA6070u, 0x089BF78Cu);
    func_08B87108(game, object, 0x08CA6080u, 0x089C0538u);
    return func_08B878E8(game, object, 0x08CA608Cu, 0x08BFFCB0u, 0x08BFFBCCu);
}

// With two or more arguments: reads a name and a value from them and applies it.
GT_FUNCTION(0x089C0DA8u, MMovieFace_setFrameHook, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_089C0DA8_3> values)) {
    if (count < 2) return;
    Frame frame(game, 0x30u);
    func_089BEE4C(game, frame.at(4u), a1);
    const Ptr<Object_089C0DA8_source> source = values->f4;
    if (source == 0u) gt_core_null_object_check(game);
    u32 table = source->f0;
    call_pointer(game, Ptr<Object_089C0DA8_table>(table)->fC, {frame.at(8u), source});
    const Ptr<Object_089BE874> target = word(game, frame.at(4u));
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089C0DA8_number> number = values->f0;
    if (number == 0u) gt_core_null_object_check(game);
    table = number->f0;
    const u32 result = call_pointer(game, Ptr<Object_089C0DA8_table_v2>(table)->f3C, {number}).v0;
    func_089BE874(game, target, result, word(game, frame.at(8u)));
    const u32 text = word(game, frame.at(8u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
    }
    gt_core_holder_destroy(game, frame.at(4u));
}

// 0x089C0EA8 (a0 = output, a1 passed through to the first calls unchanged, a3 unused): a temporary at sp+0xC comes from
// 0x089BEE4C, 0x089BFE58 builds sp+4 from it, 0x08A6D2D4 builds sp+8 from that, which is assigned to a0 when a0 is not
// sp+8; both temporaries are destroyed. a1 at the last release is sp+4 when a0 was sp+8, else the word at sp+8; at the
// final release it is -1 when the head was the constant, else sp. v0, v1 and f0 are the last destroy's.
GT_FUNCTION(0x089C0EA8u, func_089C0EA8, Word, (Game &game, u32 out, u32 incoming_a1)) {
    Frame frame(game, 0x30u);
    func_089BEE4C(game, frame.at(0xCu), incoming_a1);
    const Ptr<Object_089BFE58_1> object = word(game, frame.at(0xCu));
    if (object == 0u) gt_core_null_object_check(game);
    func_089BFE58(game, frame.at(4u), object);
    func_08A6D2D4(game, frame.at(8u), frame.at(4u));
    u32 release_arg = frame.at(4u);
    if (out != frame.at(8u)) {
        release_arg = word(game, frame.at(8u));
        gt_core_holder_reset(game, out, release_arg);
    }
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 temporary = word(game, frame.at(4u));
    const u32 head = temporary - 0xCu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, head);
    }
    return gt_core_holder_destroy(game, frame.at(0xCu));
}

GT_FUNCTION(0x089C10A8u, func_089C10A8, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BFFCE4(game);
    }
    func_089C0F84(game, object);
}

// 0x089C10C8 (a0 = object): under the lock at a0+0x2B0, 0x089C15FC builds sp+8 from the constant 0x08CF6ED8, which is
// assigned to a0+0x264 when different; 0x08B85EB8 / 0x08B855E0 put the value 0x08C8CAE8 into a0+0x230 (the temporary
// at sp+4 drops its count at sp+1) and the lock is released. v0 = the unlock's.
GT_FUNCTION(0x089C10C8u, func_089C10C8, Void, (Game &game, Ptr<Object_089BE884> self)) {
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, self + 0x2B0u);
    func_089C15FC(game, frame.at(8u), 0x08CF6ED8u);
    if (self + 0x264u != frame.at(8u)) gt_core_holder_reset(game, self + 0x264u, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    func_08B85EB8(game, frame.at(4u), 0x08C8CAE8u, frame.at(1u));
    func_08B855E0(game, address_of(self->f22C.f4), frame.at(4u));
    const u32 temporary = word(game, frame.at(4u));
    const u32 head = temporary - 0xCu;
    // asm: addiu $a1,$zero,-1 sits before the beq, so $a1 = -1 on both paths out of it
    if (head != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, temporary - 4u, 0xFFFFFFFFu);
        // asm: addu $a1,$sp,$zero is the delay slot of the bgtz, so it runs on both outcomes
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, head);
    }
    gt_libc_page_heap_heap_unlock(game, self + 0x2B0u);
}

// func_089C11A8(this): func_089675A0(this), then func_089C10C8(this) (tail call).
GT_FUNCTION(0x089C11A8u, func_089C11A8, Void, (Game &game, Ptr<Object_089BE884> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089675A0(game, pointer_cast<Object_089675A0>(self));
    }
    func_089C10C8(game, self);
}

// --- 0x089C11D0: MMovieFace::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C11D0u, MMovieFace_unload, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_089BEE4C(game, holder, a1);
                                    const Ptr<Object_089BE884> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_089C10C8(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// 0x216 (0x089C1368, a3 = pointer to a source): a temporary at sp+8 comes from 0x089BEE4C, the source's virtual +0xC
// fills sp+4 with an object of its own, 0x089C12F4 turns that into the target, the head at sp+4 drops its count and the
// temporary at sp+8 is destroyed. v0 = the last destroy's.
GT_FUNCTION(0x089C1368u, func_089C1368, Word, (Game &game, u32, u32 a1, u32, Ptr<Object_089C1368_3> source)) {
    Frame frame(game, 0x30u);
    func_089BEE4C(game, frame.at(8u), a1);
    const Ptr<Object_089C12F4> first = word(game, frame.at(8u));
    if (first == 0u) gt_core_null_object_check(game);
    const Ptr<Object_089C1368_object> object = source->f0;  // read after the first assert, as the original does
    if (object == 0u) gt_core_null_object_check(game);
    call_pointer(game, object->f0->fC, {frame.at(4u), object});
    func_089C12F4(game, first, frame.at(4u));
    // The release is written out: a1 (-1 set before the branch, sp from the `bgtz` delay slot) is still live at the
    // final destroy on the two paths that skip the free.
    const u32 data = word(game, frame.at(4u));
    const u32 storage = data - 0xCu;
    if (storage == 0x08D74FD0u) {
        return gt_core_holder_destroy(game, frame.at(8u));
    } else if (static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) > 0) {
        return gt_core_holder_destroy(game, frame.at(8u));
    } else {
        func_08B8542C(game, storage);
        return gt_core_holder_destroy(game, frame.at(8u));
    }
}

// 0x089C1440 (a0 = object, a2 = a value): under the lock at a0+0x2B0, 0x08B85EB8 / 0x08B855E0 put the value into
// a0+0x230 (the temporary at sp+8 drops its count at sp+1), 0x089C5680 builds sp+4 from a0+0x22C, which is assigned to
// a0+0x264 when different, and the lock is released. v0 = the unlock's.
GT_FUNCTION(0x089C1440u, func_089C1440, Void, (Game &game, Ptr<Object_089C1440> self, u32, Ptr<u8> value)) {
    Frame frame(game, 0x30u);
    gt_libc_page_heap_heap_lock(game, self + 0x2B0u);
    func_08B85EB8(game, frame.at(8u), value, frame.at(1u));
    func_08B855E0(game, address_of(self->f230), frame.at(8u));
    const u32 temporary = word(game, frame.at(8u));
    const u32 head = temporary - 0xCu;
    if (head != 0x08D74FD0u) {
        const u32 remaining = func_08B60804(game, temporary - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, head);
    }
    func_089C5680(game, frame.at(4u), self + 0x22Cu);
    if (self + 0x264u != frame.at(4u)) gt_core_holder_reset(game, self + 0x264u, word(game, frame.at(4u)));
    gt_core_holder_destroy(game, frame.at(4u));
    gt_libc_page_heap_heap_unlock(game, self + 0x2B0u);
}

GT_FUNCTION(0x089C15F4u, func_089C15F4, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy_2(game, a0, a1);
}

GT_FUNCTION(0x089C15FCu, func_089C15FC, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    gt_core_holder_copy_2(game, pointer_cast<Object_08A5BAB8>(a0), a1);
}

GT_FUNCTION(0x089C1604u, func_089C1604, Word, (Game &game, u32 a0, u32 a1)) {
    return gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x089C160Cu, func_089C160C, Void, (Game &game, u32 a0, u32 a1)) {
    gt_core_holder_copy(game, a0, a1);
}

GT_FUNCTION(0x089C1614u, func_089C1614, Void, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x10u);
    func_08A5B828(game, pointer_cast<Object_08A5B828>(self));
    *self = 0x08CCEFF8u;
}

// 0x089C1644: 0x08A5B828(a0) then the vtable 0x08CCEFF8 at +0.
GT_FUNCTION(0x089C1644u, func_089C1644, Word, (Game &game, Ptr<u32> self)) {
    Frame frame(game, 0x10u);
    func_08A5B828(game, pointer_cast<Object_08A5B828>(self));
    *self = 0x08CCEFF8u;
    return 0x08CCEFF8u;
}

GT_FUNCTION(0x089C1674u, func_089C1674, Void, (Game &game, Ptr<u32> self)) {
    {
        Frame frame(game, 0x10u);
        {
            *self = 0x08CCEFF8u;
            func_08A5BB5C(game, self);
        }
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089C16B0u, func_089C16B0, Word, (Game &game, u32 a0)) {
    return gt_core_holder_copy_2(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x089C16BCu, func_089C16BC, Word, (Game &game, u32 a0)) {
    return gt_core_holder_copy_2(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x089C16C8u, func_089C16C8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCEFF8u;
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x089C16D8u, func_089C16D8, Word, (Game &game, Ptr<u32> self)) {
    *self = 0x08CCEFF8u;
    return func_08A5BB5C(game, self);
}

GT_FUNCTION(0x089C16E8u, func_089C16E8, Word, (Game &game)) {
    return word(game, 0x08CF4DA4u);
}

GT_FUNCTION(0x089C16F4u, func_089C16F4, Word, (Game &game)) {
    return func_089C16E8(game);
}

GT_FUNCTION(0x089C16FCu, func_089C16FC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4DA4u, answer);
    return result;
}

GT_FUNCTION(0x089C1720u, func_089C1720, Word, (Game &game)) {
    put(game, 0x08CF4DA4u, 0u);
    return ((0x08CF4DA4u + 0x8000u) & 0xFFFF0000u);
}

// func_0883515C with other constants:
GT_FUNCTION(0x089C174Cu, func_089C174C, Void, (Game &game, Ptr<Object_089C172C> a0, u32 a1)) {
    a0->fC8 = static_cast<u8>(a1 ^ 0x1u);
}

GT_FUNCTION(0x089C1758u, func_089C1758, Word, (Game &game, Ptr<Object_089C172C> a0, u32 a1)) {
    return func_08A0FEC8(game, pointer_cast<Object_08A0FEC8>(a0), a1);
}

// Clears +0x78 when flag 0x200 is set, then continues in the shared routine.
GT_FUNCTION(0x089C1760u, func_089C1760, Word, (Game &game, Ptr<Object_089C172C> self)) {
    const u32 flag = self->f60 & 0x200u;
    if (flag != 0u) self->f78 = 0u;
    return func_08A105B8(game, pointer_cast<Object_08A105B8>(self));
}

GT_FUNCTION(0x089C1778u, func_089C1778, Word, (Game &game, Ptr<Object_089C172C> self, Ptr<Object_089C1778_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_089C1778_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_089C1778_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Static initialiser of one translation unit: a table, a root object and eight named entries under it.
// Does nothing unless `initialise` is 1 and `priority` is 0xFFFF.
GT_FUNCTION(0x089C17B4u, func_089C17B4, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    Frame frame(game, 0x50u);
    func_08A92114(game, 0x08CF4D90u, 0x08CA60E4u, 0xE0u, 0x089C16FCu, 0x089C2FA0u, 0x089C1720u);
    func_0897D534(game, 0x08CF4D80u, 0x08CA60E4u, 0x089C30D0u, 0x089C2CE8u);
    const auto entry = [&](Ptr<Object_08BFFDC0> object, u32 name, Ptr<Object_089C17B4_source_entry> source, u32 slot) {
        const u32 second = source->f4;
        const u32 first = source->f0;
        put(game, frame.at(slot), first);
        put(game, frame.at(slot + 4u), second);
        return func_08BFFDE4(game, object, name, frame.at(slot));
    };
    entry(0x08CF4E1Cu, 0x08CA60F0u, 0x08C8CB54u, 0x38u);
    entry(0x08CF4E0Cu, 0x08CA60F8u, 0x08C8CB4Cu, 0x30u);
    entry(0x08CF4DFCu, 0x08CA6104u, 0x08C8CB44u, 0x28u);
    entry(0x08CF4DECu, 0x08CA6114u, 0x08C8CB3Cu, 0x20u);
    entry(0x08CF4DDCu, 0x08CA611Cu, 0x08C8CB34u, 0x18u);
    entry(0x08CF4DCCu, 0x08CA6120u, 0x08C8CB2Cu, 0x10u);
    entry(0x08CF4DBCu, 0x08CA6128u, 0x08C8CB24u, 0x8u);
    return entry(0x08CF4DACu, 0x08CA6130u, 0x08C8CB1Cu, 0x0u);
}

// Copies the 4-float vector at a1 into a0+0x90 unless a1 already points there, then stores f12 at
// a0+0xA0; v0 = a0+0x90.
GT_FUNCTION(0x089C19E8u, func_089C19E8, Void, (Game &game, Ptr<Object_089C172C> a0, Ptr<Vector4> a1, float f0)) {
    const Ptr<Object_089C1A1C_1> dest = address_of(a0->f90);
    if (dest != a1) {
        const Ptr<Vector4> source = a1;
        const float x = source->x;
        const float w = source->w;
        const float y = source->y;
        const float z = source->z;
        bits(a0->f90.f0) = bits_of(x);
        bits(dest->fC) = bits_of(w);
        bits(dest->f4) = bits_of(y);
        bits(dest->f8) = bits_of(z);
    }
    bits(a0->fA0) = bits_of(f0);
}

// 0x089C1A1C (a0 = the object, a1 = a source box, f12 = a value): the object's word +0xCC is cleared; unless a1 is the object's box at +0xB0
// its four floats (0, 4, 8, 0xC) are copied there (the 0xC one first, the 0 one last). f12 goes to +0xC0, a four-word box at sp takes (0, 0, -1,
// -1) — the float with bits 0xBF800000 — and unless the object's box at +0xD0 is that sp box, the box gets -1 at +0xC, +0xD0 is cleared and
// +4 and +8 get 0 and -1.
GT_FUNCTION(0x089C1A1Cu, func_089C1A1C, Word, (Game &game, Ptr<Object_089C172C> object, Ptr<Object_089C1A1C_1> source, float amount)) {
    Frame frame(game, 0x10u);
    const Ptr<Vector4> rectangle = address_of(object->fB0);
    const float empty = std::bit_cast<float>(0xBF800000u);
    object->fCC = 0.0f;
    if (rectangle != source) {
        const float w = source->fC;
        const float x = source->f0;
        const float y = source->f4;
        const float z = source->f8;
        rectangle->w = w;
        rectangle->y = y;
        rectangle->z = z;
        rectangle->x = x;
    }
    object->fC0 = amount;
    const u32 scratch = frame.at(0u);
    put(game, scratch, 0u);
    put(game, scratch + 0x4u, 0u);
    put_float(game, scratch + 0x8u, empty);
    put_float(game, scratch + 0xCu, empty);
    const Ptr<Vector4> default_box = address_of(object->fD0);
    if (default_box != scratch) {
        default_box->w = empty;
        object->fD0.x = 0.0f;
        default_box->y = 0.0f;
        default_box->z = empty;
    }
    // the asm's v0 still holds object + 0xB0
    return rectangle;
}

// 0x089C1C94: constructor 0x08A0FDD8, the 0x08CCA380 vtable, the 0x08CCA54C member at +0x38, four zeroed 0x10-byte
// blocks at +0x80/+0x90/+0xB0/+0xD0, the 1.0f / 0.3f / -1.0f fields and the byte at +0xCB; v0 = 1.
GT_FUNCTION(0x089C1C94u, func_089C1C94, Word, (Game &game, Ptr<Object_089C172C> self)) {
    Frame frame(game, 0x10u);
    func_08A0FDD8(game, pointer_cast<Object_089FF574>(self));
    self->f0 = 0x08CCA380u;
    self->f38 = 0x08CCA54Cu;
    self->f78 = 0u;
    self->fD0.x = 0.0f;
    self->f80.f0 = 0.0f;
    self->f80.f4 = 0.0f;
    self->f80.f8 = 0.0f;
    self->f80.fC = 0.0f;
    self->f90.f0 = 0.0f;
    self->f90.f4 = 0.0f;
    self->f90.f8 = 0.0f;
    self->f90.fC = 0.0f;
    self->fA0 = 1.0f;
    self->fB0.x = 0.0f;
    self->fB0.y = 0.0f;
    self->fB0.z = 0.0f;
    self->fB0.w = 0.0f;
    self->fC0 = 1.0f;
    self->fC4 = std::bit_cast<float>(0x3E99999Au);
    self->fCB = 1u;
    self->fC8 = 0u;
    self->fC9 = 0u;
    self->fCA = 0u;
    self->fCC = 0.0f;
    self->fD0.w = -1.0f;
    self->fD0.y = 0.0f;
    self->fD0.z = -1.0f;
    return 1u;
}

GT_FUNCTION(0x089C1D64u, func_089C1D64, Void, (Game &game, Ptr<Object_089C172C> self)) {
    Frame frame(game, 0x10u);
    func_08A0FDD8(game, pointer_cast<Object_089FF574>(self));
    self->f0 = 0x08CCA380u;
    self->f38 = 0x08CCA54Cu;
    self->f78 = 0u;
    const Ptr<Object_089C1A1C_1> block0 = address_of(self->f80);
    const Ptr<Object_089C1A1C_1> block1 = address_of(self->f90);
    const Ptr<Vector4> block2 = address_of(self->fB0);
    const Ptr<Vector4> block3 = address_of(self->fD0);
    block0->f0 = 0.0f;
    block0->fC = 0.0f;
    block0->f4 = 0.0f;
    block0->f8 = 0.0f;
    block1->f0 = 0.0f;
    block1->fC = 0.0f;
    block1->f4 = 0.0f;
    block1->f8 = 0.0f;
    block2->x = 0.0f;
    block2->w = 0.0f;
    block2->y = 0.0f;
    block2->z = 0.0f;
    block3->x = 0.0f;
    self->fCC = 0.0f;
    block3->y = 0.0f;
    self->fA0 = 1.0f;
    self->fC0 = 1.0f;
    self->fC4 = std::bit_cast<float>(0x3E99999Au);
    self->fC8 = 0u;
    self->fC9 = 0u;
    self->fCA = 0u;
    self->fCB = 1u;
    block3->w = -1.0f;
    block3->z = -1.0f;
}

GT_FUNCTION(0x089C1FDCu, func_089C1FDC, Void, (Game &game, Ptr<float> a0, Ptr<float> a1, float f0, float f1)) {
    float kept_f0 = 0.0f;
    float kept_f2 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f1 = *a0;
    kept_f0 = *a1;
    const bool same = kept_f1 == kept_f0;
    const float next_f0 = hot::psp_mul(f0, f1);
    if (same) return;
    kept_f0 = kept_f1 + next_f0;
    kept_f1 = std::bit_cast<float>(bits_of(next_f0) & 0x7FFFFFFFu);
    bits(*a0) = bits_of(kept_f0);
    kept_f2 = *a1;
    kept_f0 = kept_f2 - kept_f0;
    kept_f0 = std::bit_cast<float>(bits_of(kept_f0) & 0x7FFFFFFFu);
    if (kept_f0 <= kept_f1) bits(*a0) = bits_of(kept_f2);
}

// --- 0x089C2278: MMoveActor::resetGeometry (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C2278u, MMoveActor_resetGeometry, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_089C2238(game, holder, a1);
                                    const Ptr<Object_089C172C> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_089C1AE0(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// --- 0x089C22C4: MMoveActor::doFlip (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x089C22C4u, MMoveActor_doFlip, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_089C2238(game, holder, a1);
                                    const Ptr<Object_089D83F4> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A0F16C(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

GT_FUNCTION(0x089C2310u, func_089C2310, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_08A0FD20(game, self, 0x08CF6ED8u);
    }
    return func_089C218C(game, self, name);
}

GT_FUNCTION(0x089C2350u, func_089C2350, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x089C2358u, func_089C2358, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD30(game, a0, a1);
}

GT_FUNCTION(0x089C2360u, func_089C2360, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

GT_FUNCTION(0x089C2368u, func_089C2368, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A0FD20(game, a0, a1);
}

// With three or more arguments, builds a widget, reads its position and scale and shows it.
GT_FUNCTION(0x089C2370u, func_089C2370, Void, (Game &game, u32, u32 a1, s32 count, Ptr<Object_089C2370_3> arguments)) {
    const Frame frame(game, 0x50u);
    if (count < 3) return;
    const u32 holder = frame.at(0u);
    func_089C2238(game, holder, a1);
    const u32 text = frame.at(0x4u);
    func_08969244(game, text, address_of(arguments->f0));
    u32 name = word(game, frame.at(0x4u));
    if (name == 0u) gt_core_null_object_check(game);
    func_0896A35C(game, name, 0u, 0u, frame.at(0x8u), frame.at(0xCu));
    float scale = 1.0f;
    u32 widget = word(game, frame.at(0u));
    if (count >= 4) {
        const Ptr<Object_089C2370_object> object = arguments->fC;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_089C2370_table> table = object->f0;
        const float answer = call_pointer(game, table->f54, {object}).f0;
        scale = answer;
        widget = word(game, frame.at(0u));
    }
    if (widget == 0u) gt_core_null_object_check(game);
    func_089C172C(game, widget, word(game, frame.at(0x4u)));
    u32 object = arguments->f4;
    if (object == 0u) gt_core_null_object_check(game);
    u32 table = Ptr<Object_089C2370_object_v2>(object)->f0;
    const float answer_2 = call_pointer(game, Ptr<Object_089C2370_table_v2>(table)->f54, {object}).f0;
    object = arguments->f8;
    const float x = answer_2;
    if (object == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089C2370_object_v3>(object)->f0;
    const float answer_3 = call_pointer(game, Ptr<Object_089C2370_table_v3>(table)->f54, {object}).f0;
    put_float(game, frame.at(0x14u), answer_3);
    const float height = float_at(game, frame.at(0xCu));
    const float width = float_at(game, frame.at(0x8u));
    widget = word(game, frame.at(0u));
    put_float(game, frame.at(0x10u), x);
    put_float(game, frame.at(0x18u), width);
    put_float(game, frame.at(0x1Cu), height);
    if (widget == 0u) gt_core_null_object_check(game);
    func_089C19E8(game, widget, frame.at(0x10u), scale);
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    func_089C1AD4(game, widget);
    widget = word(game, frame.at(0u));
    if (widget == 0u) gt_core_null_object_check(game);
    table = Ptr<Object_089C2370_widget>(widget)->f0;
    call_pointer(game, Ptr<Object_089C2370_table_v4>(table)->f1A8, {widget, 1u});
    gt_core_holder_destroy(game, text);
    gt_core_holder_destroy(game, holder);
}

GT_FUNCTION(0x089C29E8u, func_089C29E8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_089C172C> object = func_08A5BC20(game, 0xE0u, 4u);
    func_089C1D64(game, object);
    put(game, block, object);
    return func_08A0FD20(game, out, block);
}

GT_FUNCTION(0x089C2A38u, func_089C2A38, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089C172C> object = func_08A5BC20(game, 0xE0u, 0x4u);
    func_089C1D64(game, object);
    put(game, frame.at(0u), object);
    func_08A0FD20(game, out, frame.at(0u));
}

GT_FUNCTION(0x089C2A88u, func_089C2A88, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089C2A38(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089C2C98u, func_089C2C98, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76D8Cu + 0x8u);
    func_08BE9B60(game, 0x08D76D8Cu, argument_value);
}

GT_FUNCTION(0x089C2CE8u, func_089C2CE8, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08C00754(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

// Script registration of `object`: calls its virtual method at +0x108 with a temporary name string, stores a weak reference to
// the handle from func_08A0F03C at +0x38, then registers the members, methods and tables of the class.
GT_FUNCTION(0x089C2D2Cu, func_089C2D2C, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x60u);
    const u32 name = frame.at(4u);
    const u32 method = object->f0->f108;
    func_08B85EB8(game, name, 0x08CA6164u, frame.at(1u));
    call_address(game, method, {object, name});
    const u32 data = word(game, name);
    const u32 representation = data - 0xCu;
    if (representation != 0x08D74FD0u) {
        const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (remaining <= 0) func_08B8542C(game, representation);
    }
    const Ptr<Object_08808D54> handle = func_08A0F03C(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);
    func_08B8850C(game, object, 0x08CF6F14u, 0x089C2A88u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x089C2370u);
    func_08B87108(game, object, 0x08CA61BCu, 0x089C22C4u);
    func_08B87108(game, object, 0x08CA61C4u, 0x089C2278u);
    func_08B878E8(game, object, 0x08CA61D4u, 0x089C2AC8u, 0x089C2AC8u);
    func_08B878E8(game, object, 0x08CA61E4u, 0x089C2BB0u, 0x089C2BB0u);
    put(game, frame.at(0x40u), word(game, 0x08C8CBC4u));
    put(game, frame.at(0x44u), word(game, 0x08C8CBC8u));
    put(game, frame.at(0x38u), word(game, 0x08C8CBBCu));
    put(game, frame.at(0x3Cu), word(game, 0x08C8CBC0u));
    func_08C001A4(game, object, 0x08CA6114u, frame.at(0x40u), frame.at(0x38u));
    put(game, frame.at(0x30u), word(game, 0x08C8CBB4u));
    put(game, frame.at(0x34u), word(game, 0x08C8CBB8u));
    put(game, frame.at(0x28u), word(game, 0x08C8CBACu));
    put(game, frame.at(0x2Cu), word(game, 0x08C8CBB0u));
    func_08C00028(game, object, 0x08CA6120u, frame.at(0x30u), frame.at(0x28u));
    put(game, frame.at(0x20u), word(game, 0x08C8CBA4u));
    put(game, frame.at(0x24u), word(game, 0x08C8CBA8u));
    put(game, frame.at(0x18u), word(game, 0x08C8CB9Cu));
    put(game, frame.at(0x1Cu), word(game, 0x08C8CBA0u));
    func_08C00028(game, object, 0x08CA6128u, frame.at(0x20u), frame.at(0x18u));
    put(game, frame.at(0x10u), word(game, 0x08C8CB94u));
    put(game, frame.at(0x14u), word(game, 0x08C8CB98u));
    put(game, frame.at(0x8u), word(game, 0x08C8CB8Cu));
    put(game, frame.at(0xCu), word(game, 0x08C8CB90u));
    return func_08C00028(game, object, 0x08CA6130u, frame.at(0x10u), frame.at(0x8u));
}

GT_FUNCTION(0x089C30D0u, func_089C30D0, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08C00754(game);
    }
    func_089C2FAC(game, object);
}

GT_FUNCTION(0x089C35F0u, func_089C35F0, Word, (Game &game)) {
    return word(game, 0x08CF4E40u);
}

GT_FUNCTION(0x089C35FCu, func_089C35FC, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4E40u, answer);
    return result;
}

GT_FUNCTION(0x089C3620u, func_089C3620, Word, (Game &game)) {
    put(game, 0x08CF4E40u, 0u);
    return ((0x08CF4E40u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089C362Cu, func_089C362C, Word, (Game &game)) {
    return func_089C35F0(game);
}

GT_FUNCTION(0x089C3754u, func_089C3754, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4E2Cu, 0x08CA6240u, 0x2Cu, 0x089C35FCu, 0x089C38B0u, 0x089C3620u);
    }
    return 0xFFFFu;
}

// Opens a widget: runs its virtual hook with a name, swaps its resource and registers two handlers.
GT_FUNCTION(0x089C37B0u, func_089C37B0, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0880FA20_table> table = self->f0;
    const u32 hook = table->f108;
    func_08B85EB8(game, frame.at(4u), 0x08CA62A0u, frame.at(1u));
    call_address(game, hook, {self, frame.at(4u)});
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
    }
    const Ptr<Object_08808D54> resource = func_08965418(game);
    if (resource != 0u) gt_core_object_retain_weak(game, resource);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, resource);
    func_08B8D51C(game, self, 0x08CA62B0u, 0x089C3AF4u, 0u);
    return func_08B8D51C(game, self, 0x08CA62B4u, 0x089C3A14u, 0u);
}

GT_FUNCTION(0x089C38BCu, func_089C38BC, Word, (Game &game, u32 out, Ptr<Object_089C38BC_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_089C362C(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x089C3928u, func_089C3928, Word, (Game &game, u32 out, Ptr<Object_089C3928_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_089C362C(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, out, source->f0);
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

GT_FUNCTION(0x089C39D4u, func_089C39D4, Void, (Game &game, u32 out, u32 source)) {
    func_08965854(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089C3928(game, out, source);
}

// 0x089C3A94: call 0x08965854(a0, 0x08CF6ED8); tail 0x089C3928(a0, a1).
GT_FUNCTION(0x089C3A94u, func_089C3A94, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08965854(game, self, 0x08CF6ED8u);
    }
    return func_089C3928(game, self, other);
}

GT_FUNCTION(0x089C3AD4u, func_089C3AD4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965844(game, a0, a1);
}

GT_FUNCTION(0x089C3ADCu, func_089C3ADC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965844(game, a0, a1);
}

GT_FUNCTION(0x089C3AE4u, func_089C3AE4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965854(game, a0, a1);
}

GT_FUNCTION(0x089C3AECu, func_089C3AEC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08965854(game, a0, a1);
}

GT_FUNCTION(0x089C3C94u, func_089C3C94, Word, (Game &game, Ptr<Object_089C36D4> self)) {
    self->f0 = 0x08CCA250u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089C3CA4u, func_089C3CA4, Word, (Game &game, Ptr<Object_089C36D4> self)) {
    self->f0 = 0x08CCA250u;
    return func_08965A3C(game, pointer_cast<Object_08965984>(self));
}

GT_FUNCTION(0x089C3CB4u, func_089C3CB4, Void, (Game &game, Ptr<Object_089C36D4> self)) {
    self->f0 = 0x08CCA250u;
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08965A3Cu, {self});
    }
    func_08A5BC54(game, self);
}

} // namespace gt::game
