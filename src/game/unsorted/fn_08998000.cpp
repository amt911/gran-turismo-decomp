// Functions from 08998000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/0899.hpp"
#include "gt/types/08B5.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x0899865C (a0 = the object): chains to the base at 0x089946BC, installs the vtable 0x08CCBE20 at +0 and 0x08CCC078 at +0x38, sets the flag word
// at +0x12C (low three bits cleared, bits 3-4 = 2), the floats 0.3 and 10.0 at +0x124 and +0x128, clears +0x120 and +0x130..+0x154 and two 12-byte
// records at +0x158, copies the pair at 0x08C8C260 to +0x170 and +0x174, sets 1.0 at +0x178 and zero at +0x17C, calls 0x08A76AA0(+0x180, the
// pair's first word) and 0x089D8A54(+0x184), and clears +0x188.
GT_FUNCTION(0x0899865Cu, func_0899865C, Void, (Game &game, Ptr<Object_089699D8> self)) {
    Frame frame(game, 0x10u);
    {
        func_089946BC(game, pointer_cast<Object_08994660>(self));
    }
    u32 flags = self->f12C & ~7u;
    self->f0 = 0x08CCBE20u;
    flags = (flags & ~0x18u) | ((2u & 3u) << 3);
    self->f38 = 0x08CCC078u;
    self->f124 = std::bit_cast<float>(0x3E99999Au);
    self->f128 = std::bit_cast<float>(0x41200000u);
    self->f12C = flags;
    self->f120 = 0u;
    for (u32 offset = 0x130u; offset <= 0x154u; offset += 4u) put(game, self + offset, 0u);
    for (u32 i = 0; i < 2; ++i) {
        const Ptr<Object_0899796C_record> record = self + 0x158u + 0xCu * i;
        record->f0 = 0u;
        record->f4 = 0u;
        record->f8 = 0u;
    }
    const Ptr<Object_0899865C_pair_value> pair_value = 0x08C8C260u;
    const u32 first = pair_value->f0;
    const u32 second = pair_value->f4;
    self->f174 = second;
    put(game, self + 0x170u, first);
    self->f178 = std::bit_cast<float>(0x3F800000u);
    self->f17C = 0u;
    func_08A76AA0(game, self + 0x180u);
    func_089D8A54(game, self + 0x184u);
    self->f180.f8 = 0u;
}

GT_FUNCTION(0x08998758u, func_08998758, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_089699D8> object = func_08A5BC20(game, 0x190u, 0x4u);
    func_0899865C(game, object);
    put(game, frame.at(0u), object);
    func_089948F4(game, out, frame.at(0u));
}

GT_FUNCTION(0x089987A8u, func_089987A8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08998758(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089987E8u, func_089987E8, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_089699D8> object = func_08A5BC20(game, 0x190u, 4u);
    func_0899865C(game, object);
    put(game, block, object);
    return func_089948F4(game, out, block);
}

// Script-binding setup of the object `self`: names it, stores a retained object at +0x38, then registers its properties
// and methods.
GT_FUNCTION(0x08998CF4u, func_08998CF4, Word, (Game &game, Ptr<Object_08808D54> self)) {
    Frame frame(game, 0xF0u);

    const u32 name = frame.at(4u);
    const Ptr<Object_0880FA20_table> table = self->f0;
    const u32 set_name = table->f108;
    func_08B85EB8(game, name, 0x08CA43BCu, frame.at(1u));
    call_pointer(game, set_name, {self, name});

    // The temporary string is released unless it is the shared empty one.
    const u32 characters = word(game, name);
    const u32 header = characters - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 uses_before = signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
        if (uses_before <= 0) func_08B8542C(game, header);
    }

    const Ptr<Object_08808D54> object = func_08994488(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const Ptr<Object_08808D54> old = word(game, self + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, self + 0x38u, object);

    func_08B8850C(game, self, 0x08CF6F14u, 0x089987A8u);

    {
        const u32 high = word(game, 0x08C8C350u + 4u);
        const u32 low = word(game, 0x08C8C350u);
        put(game, frame.at(0xD8u), low);
        put(game, frame.at(0xD8u) + 4u, high);
        func_08BF3104(game, self, 0x08CA4444u, frame.at(0xD8u));
    }
    {
        const u32 high = word(game, 0x08C8C348u + 4u);
        const u32 low = word(game, 0x08C8C348u);
        put(game, frame.at(0xD0u), low);
        put(game, frame.at(0xD0u) + 4u, high);
        func_08BF2294(game, self, 0x08CA4454u, frame.at(0xD0u));
    }
    {
        const u32 first_high = word(game, 0x08C8C340u + 4u);
        const u32 second_high = word(game, 0x08C8C338u + 4u);
        const u32 first_low = word(game, 0x08C8C340u);
        const u32 second_low = word(game, 0x08C8C338u);
        put(game, frame.at(0xC8u), first_low);
        put(game, frame.at(0xC8u) + 4u, first_high);
        put(game, frame.at(0xC0u), second_low);
        put(game, frame.at(0xC0u) + 4u, second_high);
        func_08BF2130(game, self, 0x08CA4300u, frame.at(0xC8u), frame.at(0xC0u));
    }
    {
        const u32 first_high = word(game, 0x08C8C330u + 4u);
        const u32 second_high = word(game, 0x08C8C328u + 4u);
        const u32 first_low = word(game, 0x08C8C330u);
        const u32 second_low = word(game, 0x08C8C328u);
        put(game, frame.at(0xB8u), first_low);
        put(game, frame.at(0xB8u) + 4u, first_high);
        put(game, frame.at(0xB0u), second_low);
        put(game, frame.at(0xB0u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA4314u, frame.at(0xB8u), frame.at(0xB0u));
    }
    {
        const u32 first_high = word(game, 0x08C8C320u + 4u);
        const u32 second_high = word(game, 0x08C8C318u + 4u);
        const u32 first_low = word(game, 0x08C8C320u);
        const u32 second_low = word(game, 0x08C8C318u);
        put(game, frame.at(0xA8u), first_low);
        put(game, frame.at(0xA8u) + 4u, first_high);
        put(game, frame.at(0xA0u), second_low);
        put(game, frame.at(0xA0u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA4328u, frame.at(0xA8u), frame.at(0xA0u));
    }
    {
        const u32 first_high = word(game, 0x08C8C310u + 4u);
        const u32 second_high = word(game, 0x08C8C308u + 4u);
        const u32 first_low = word(game, 0x08C8C310u);
        const u32 second_low = word(game, 0x08C8C308u);
        put(game, frame.at(0x98u), first_low);
        put(game, frame.at(0x98u) + 4u, first_high);
        put(game, frame.at(0x90u), second_low);
        put(game, frame.at(0x90u) + 4u, second_high);
        func_08BF1FB4(game, self, 0x08CA434Cu, frame.at(0x98u), frame.at(0x90u));
    }
    {
        const u32 first_high = word(game, 0x08C8C300u + 4u);
        const u32 second_high = word(game, 0x08C8C2F8u + 4u);
        const u32 first_low = word(game, 0x08C8C300u);
        const u32 second_low = word(game, 0x08C8C2F8u);
        put(game, frame.at(0x88u), first_low);
        put(game, frame.at(0x88u) + 4u, first_high);
        put(game, frame.at(0x80u), second_low);
        put(game, frame.at(0x80u) + 4u, second_high);
        func_08BF1FB4(game, self, 0x08CA435Cu, frame.at(0x88u), frame.at(0x80u));
    }
    {
        const u32 first_high = word(game, 0x08C8C2F0u + 4u);
        const u32 second_high = word(game, 0x08C8C2E8u + 4u);
        const u32 first_low = word(game, 0x08C8C2F0u);
        const u32 second_low = word(game, 0x08C8C2E8u);
        put(game, frame.at(0x78u), first_low);
        put(game, frame.at(0x78u) + 4u, first_high);
        put(game, frame.at(0x70u), second_low);
        put(game, frame.at(0x70u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA445Cu, frame.at(0x78u), frame.at(0x70u));
    }
    {
        const u32 high = word(game, 0x08C8C2E0u + 4u);
        const u32 low = word(game, 0x08C8C2E0u);
        put(game, frame.at(0x68u), low);
        put(game, frame.at(0x68u) + 4u, high);
        func_08BF32A0(game, self, 0x08CA4474u, frame.at(0x68u));
    }
    {
        const u32 high = word(game, 0x08C8C2D8u + 4u);
        const u32 low = word(game, 0x08C8C2D8u);
        put(game, frame.at(0x60u), low);
        put(game, frame.at(0x60u) + 4u, high);
        func_08BF32A0(game, self, 0x08CA4488u, frame.at(0x60u));
    }
    func_08B87108(game, self, 0x08CA449Cu, 0x08996DF4u);
    func_08B87108(game, self, 0x08CA44B0u, 0x089976ACu);
    {
        const u32 high = word(game, 0x08C8C2D0u + 4u);
        const u32 low = word(game, 0x08C8C2D0u);
        put(game, frame.at(0x58u), low);
        put(game, frame.at(0x58u) + 4u, high);
        func_08BF3104(game, self, 0x08CA44C0u, frame.at(0x58u));
    }
    func_08B878E8(game, self, 0x08CA44D0u, 0x08996F6Cu, 0x08996F6Cu);
    {
        const u32 first_high = word(game, 0x08C8C2C8u + 4u);
        const u32 second_high = word(game, 0x08C8C2C0u + 4u);
        const u32 first_low = word(game, 0x08C8C2C8u);
        const u32 second_low = word(game, 0x08C8C2C0u);
        put(game, frame.at(0x50u), first_low);
        put(game, frame.at(0x50u) + 4u, first_high);
        put(game, frame.at(0x48u), second_low);
        put(game, frame.at(0x48u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA44E4u, frame.at(0x50u), frame.at(0x48u));
    }
    {
        const u32 first_high = word(game, 0x08C8C2B8u + 4u);
        const u32 second_high = word(game, 0x08C8C2B0u + 4u);
        const u32 first_low = word(game, 0x08C8C2B8u);
        const u32 second_low = word(game, 0x08C8C2B0u);
        put(game, frame.at(0x40u), first_low);
        put(game, frame.at(0x40u) + 4u, first_high);
        put(game, frame.at(0x38u), second_low);
        put(game, frame.at(0x38u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA44F4u, frame.at(0x40u), frame.at(0x38u));
    }
    {
        const u32 first_high = word(game, 0x08C8C2A8u + 4u);
        const u32 second_high = word(game, 0x08C8C2A0u + 4u);
        const u32 first_low = word(game, 0x08C8C2A8u);
        const u32 second_low = word(game, 0x08C8C2A0u);
        put(game, frame.at(0x30u), first_low);
        put(game, frame.at(0x30u) + 4u, first_high);
        put(game, frame.at(0x28u), second_low);
        put(game, frame.at(0x28u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA4504u, frame.at(0x30u), frame.at(0x28u));
    }
    {
        const u32 first_high = word(game, 0x08C8C298u + 4u);
        const u32 second_high = word(game, 0x08C8C290u + 4u);
        const u32 first_low = word(game, 0x08C8C298u);
        const u32 second_low = word(game, 0x08C8C290u);
        put(game, frame.at(0x20u), first_low);
        put(game, frame.at(0x20u) + 4u, first_high);
        put(game, frame.at(0x18u), second_low);
        put(game, frame.at(0x18u) + 4u, second_high);
        func_08BF1E38(game, self, 0x08CA4514u, frame.at(0x20u), frame.at(0x18u));
    }
    {
        const u32 first_high = word(game, 0x08C8C288u + 4u);
        const u32 second_high = word(game, 0x08C8C280u + 4u);
        const u32 first_low = word(game, 0x08C8C288u);
        const u32 second_low = word(game, 0x08C8C280u);
        put(game, frame.at(0x10u), first_low);
        put(game, frame.at(0x10u) + 4u, first_high);
        put(game, frame.at(0x08u), second_low);
        put(game, frame.at(0x08u) + 4u, second_high);
        return func_08BF1CBC(game, self, 0x08CA42F4u, frame.at(0x10u), frame.at(0x08u));
    }
}

GT_FUNCTION(0x08999674u, func_08999674, Word, (Game &game)) {
    return word(game, 0x08CF45E4u);
}

GT_FUNCTION(0x08999680u, func_08999680, Word, (Game &game)) {
    return func_08999674(game);
}

GT_FUNCTION(0x08999688u, func_08999688, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF45E4u, answer);
    return result;
}

GT_FUNCTION(0x089996ACu, func_089996AC, Word, (Game &game)) {
    put(game, 0x08CF45E4u, 0u);
    return ((0x08CF45E4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08999708u, func_08999708, Word, (Game &game, Ptr<Object_08999708> self, Ptr<Object_08999708_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_08999708_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_08999708_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy constructor step: the base copy, then the field at +0x120.
GT_FUNCTION(0x08999744u, func_08999744, Void, (Game &game, Ptr<Object_08999708> self, Ptr<Object_0896E9F4_1> source)) {
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    func_08A0D0CC(game, self, source);
    if (source != 0u) {
        answer = source->fF0.f30.f0[0u];
        self->f120 = answer;
    }
}

// Dispatch on a0 and a1 (must be 0xFFFF for anything but v0 = 0xFFFF). a0 other than 0 or 1 returns 1. a0 == 1 with a1 == 0xFFFF
// calls 0x08A92114 (table constants in a0..a3, t0, t1), 0x08B28DCC(0x08CF45FC), 0x0897D534 (constants), stores the words at
// 0x08C8C35C and 0x08C8C360 at sp+0 and sp+4, and returns the v0 of 0x08BF3358(0x08CF45EC, 0x08CA453C, sp, 0x08CF45C0).
// a0 == 0 with a1 == 0xFFFF tail-calls 0x08B28DC4(0x08CF45FC). Every other case returns 0xFFFF.
GT_FUNCTION(0x08999784u, func_08999784, Word, (Game &game, u32 selector, u32 key)) {
    Frame frame(game, 0x20u);

    if (selector != 0u && selector != 1u) return 1u;
    if (key != 0xFFFFu) return 0xFFFFu;
    if (selector == 0u) {
        frame.close();
        return func_08B28DC4(game, 0x08CF45FCu);
    }
    func_08A92114(game, 0x08CF45D0u, 0x08CA4530u, 0x140u, 0x08999688u, 0x0899A654u, 0x089996ACu);
    func_08B28DCC(game, 0x08CF45FCu);
    func_0897D534(game, 0x08CF45C0u, 0x08CA4530u, 0x0899A818u, 0x0899A7D4u);
    put(game, frame.at(0x0u), word(game, 0x08C8C35Cu));
    put(game, frame.at(0x4u), word(game, 0x08C8C360u));
    return func_08BF3358(game, 0x08CF45ECu, 0x08CA453Cu, frame.at(0x0u));
}

// Holder swap under the lock 0x08CF45FC: replace_holder on the object's +0x138 with a1, then tail-call the unlock 0x08B3457C.
GT_FUNCTION(0x08999898u, func_08999898, Void, (Game &game, Ptr<Object_08999708> self, u32 value)) {
    {
        Frame frame(game, 0x10u);
        {
            Ptr<Object_08999898_slot> slot = address_of(self->f138);
            gt_libc_page_heap_heap_lock(game, 0x08CF45FCu);
            if (value != 0u) gt_core_object_retain_weak(game, value);
            const u32 old = slot->f0;
            if (old != 0u) gt_core_object_release_weak(game, old);
            slot->f0 = value;
        }
    }
    gt_libc_page_heap_heap_unlock(game, 0x08CF45FCu);
}

GT_FUNCTION(0x08999A28u, func_08999A28, Word, (Game &game, u32 out, Ptr<Object_08999A28_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_08999680(game);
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

// ---- the `as class` casts ----
// (a0 = the output holder, a1 = the source holder.)
GT_FUNCTION(0x08999AD4u, func_08999AD4, Void, (Game &game, u32 out, u32 source)) {
    constexpr u32 kEmptyHolder = 0x08CF6ED8u;
    Frame frame(game, 0x10u);
    func_089FC5D0(game, out, kEmptyHolder);
    frame.close();
    func_08999A28(game, out, source);
}

// 0x08999B14: its own selection helper and assign tail.
GT_FUNCTION(0x08999B14u, func_08999B14, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_089FC5D0(game, self, 0x08CF6ED8u);
    }
    return func_08999A28(game, self, handle);
}

GT_FUNCTION(0x08999B54u, func_08999B54, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FC5E0(game, a0, a1);
}

GT_FUNCTION(0x08999B5Cu, func_08999B5C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FC5E0(game, a0, a1);
}

GT_FUNCTION(0x08999B64u, func_08999B64, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FC5D0(game, a0, a1);
}

GT_FUNCTION(0x08999B6Cu, func_08999B6C, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FC5D0(game, a0, a1);
}

// func_08999F08(this, x): func_08A00574(this, x), then func_08999CB4(this, the value of x's virtual +0x16C)
// when it gives one.
GT_FUNCTION(0x08999F08u, func_08999F08, Void, (Game &game, Ptr<Object_08999708> self, Ptr<Object_089929EC_1> x)) {
    u32 value;
    {
        Frame frame(game, 0x10u);
        (void)func_08A00574(game, pointer_cast<Object_08A00574>(self), x);
        value = call_pointer(game, x->f0->f16C, {x}).v0;
    }
    if (value != 0u) func_08999CB4(game, self, value);
}

GT_FUNCTION(0x08999F68u, func_08999F68, Void, (Game &game, Ptr<Object_08999708> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A009BC(game, pointer_cast<Object_08A009BC>(self));
    }
    func_08999CB4(game, self, 0u);
}

// func_08999F94(this): func_08A02218(this), then func_08999CB4(this, 0) (tail call).
GT_FUNCTION(0x08999F94u, func_08999F94, Void, (Game &game, Ptr<Object_08999708> self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A02218(game, pointer_cast<Object_08A02110>(self), a1);
    }
    func_08999CB4(game, self, 0u);
}

// func_0899A048(self, arg): when self->+0x124 (a holder) and func_089952D8(holder) (a record r) exist: func_089687D8 on
// self->+0x130 with r->+0x1D and on self->+0x134 with r->+0x1C (when set). With the mode m = holder->+0x120 two floats are
// read through func_0896A35C (into a frame word, from self->+0x128 or else from self->+0x12C and the holder; the exact
// operand slot depends on m == 1), then, when self->+0x12C is set, two values f20 + f1 x r->+0x14 and f1 x r->+0x18 are
// stored through func_0896A9C4 (frame word, operand slots by m). With the second object (self->+0x128 or +0x12C) set, bit 14
// of its word +0xE0 is set from `r->+0x18 < 1.0` when self->+0x120 == 1, else from `self->+0x120 == 0`. Ends with
// func_089FBC08(self, arg).
GT_FUNCTION(0x0899A048u, func_0899A048, Void, (Game &game, Ptr<Object_08999708> self, Ptr<Object_08809BB0_1> arg)) {
    Frame frame(game, 0x40u);
    const u32 slot = frame.at(0u);
    const auto finish = [&]() { func_089FBC08(game, pointer_cast<Object_089FBB78>(self), arg); };
    Ptr<Object_08808D54> holder = self->f124;
    if (holder == 0u) { finish(); return; }
    const Ptr<Object_0899A048_record> record = func_089952D8(game, holder);
    if (record == 0u) { finish(); return; }
    if (self->f130 != 0u) func_089687D8(game, self->f130, record->f1D);
    if (self->f134 != 0u) func_089687D8(game, self->f134, record->f1C);
    holder = self->f124;
    Ptr<Object_08808D54> second = self->f128;
    const float high = record->f18;
    const float low = record->f14;
    const u32 mode = holder->f120;
    float base = 0.0f;
    float scale;
    if (second != 0u) {
        if (mode == 1u) func_0896A35C(game, pointer_cast<Object_08965BE0>(second), 0u, 0u, 0u, slot);
        else func_0896A35C(game, pointer_cast<Object_08965BE0>(second), 0u, 0u, slot, 0u);
        scale = float_at(game, slot);
    } else {
        second = self->f12C;
        if (mode == 1u) {
            func_0896A35C(game, pointer_cast<Object_08965BE0>(holder), 0u, slot, 0u, 0u);
            base = float_at(game, slot);
            func_0896A35C(game, pointer_cast<Object_08965BE0>(self->f124), 0u, 0u, 0u, slot);
        } else {
            func_0896A35C(game, pointer_cast<Object_08965BE0>(holder), slot, 0u, 0u, 0u);
            base = float_at(game, slot);
            func_0896A35C(game, pointer_cast<Object_08965BE0>(self->f124), 0u, 0u, slot, 0u);
        }
        scale = float_at(game, slot);
    }
    const Ptr<Object_08808D54> lever = self->f12C;
    if (lever != 0u) {
        const float first = base + hot::psp_mul(scale, low);
        const float next = hot::psp_mul(scale, high);
        if (mode == 0u) {
            put_float(game, slot, first);
            func_0896A9C4(game, lever, slot, 0u, 0u, 0u);
            put_float(game, slot, next);
            func_0896A9C4(game, self->f12C, 0u, 0u, slot, 0u);
        } else if (mode == 1u) {
            put_float(game, slot, first);
            func_0896A9C4(game, lever, 0u, slot, 0u, 0u);
            put_float(game, slot, next);
            func_0896A9C4(game, self->f12C, 0u, 0u, 0u, slot);
        }
    }
    if (second != 0u) {
        const u32 kind = self->f120;
        const u32 flags = second->fE0;
        const u32 bit = kind == 1u ? (high < 1.0f ? 1u : 0u) : (kind < 1u ? 1u : 0u);
        second->fE0 = (flags & ~(1u << 14)) | (bit << 14);
    }
    finish();
}

// Constructor: the parent takes this/a1/a2/a3, two vtable words go at +0 and +0x38, the run of words +0x120..+0x138 is
// cleared, and the body continues in the object's own init with a1 = 0.
GT_FUNCTION(0x0899A2A0u, func_0899A2A0, Void, (Game &game, Ptr<Object_08999708> self)) {
    Frame frame(game, 0x10u);
    func_089FB918(game, self);
    self->f0 = 0x08CCBBA8u;
    self->f38 = 0x08CCBE00u;
    for (u32 offset = 0x120u; offset <= 0x138u; offset += 4u) put(game, self + offset, 0u);
    frame.close();
    func_089689C8(game, pointer_cast<Object_08808D54>(self), 0u);
}

GT_FUNCTION(0x0899A360u, func_0899A360, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08999708> object = func_08A5BC20(game, 0x140u, 0x4u);
    func_0899A300(game, object);
    put(game, frame.at(0u), object);
    func_089FC5D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x0899A3B0u, func_0899A3B0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0899A360(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x0899A3F0u, func_0899A3F0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_08999708> object = func_08A5BC20(game, 0x140u, 4u);
    func_0899A300(game, object);
    put(game, block, object);
    return func_089FC5D0(game, out, block);
}

// Constructor-shaped: the vtable 0x08CCBBA8 is stored at *this, the child at +0x138 (if any) is released through
// 0x08A5B930, the vtable 0x08CCBE00 goes to +0x38, and the work is tail-called to 0x089FC750 with this.
GT_FUNCTION(0x0899A440u, func_0899A440, Word, (Game &game, Ptr<Object_08999708> self)) {
    const u32 child = self->f138.f0;
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CCBBA8u;
        self->f38 = 0x08CCBE00u;
        if (child != 0u) gt_core_object_release_weak(game, child);
    }
    return func_089FC750(game, pointer_cast<Object_089FBB78>(self));
}

// func_0899A4E0(this): destructor — vtable 0x08CCBBA8, +0x38 = 0x08CCBE00, func_08A5B930(the member +0x138) when
// set, func_089FC750(this), then func_08A5BC54(this, 320, 4) (tail call).
GT_FUNCTION(0x0899A4E0u, func_0899A4E0, Void, (Game &game, Ptr<Object_08999708> self)) {
    self->f0 = 0x08CCBBA8u;
    const u32 member = self->f138.f0;
    self->f38 = 0x08CCBE00u;
    {
        Frame frame(game, 0x10u);
        if (member != 0u) (void)gt_core_object_release_weak(game, member);
        (void)func_089FC750(game, pointer_cast<Object_089FBB78>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x0899A784u, func_0899A784, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76BDCu + 0x8u);
    func_08BE9B60(game, 0x08D76BDCu, argument_value);
}

GT_FUNCTION(0x0899A7D4u, func_0899A7D4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08BF3384(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0899A818u, func_0899A818, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BF3384(game);
    }
    func_0899A660(game, object);
}

GT_FUNCTION(0x0899A8ECu, func_0899A8EC, Word, (Game &game)) {
    return word(game, 0x08CF4648u);
}

GT_FUNCTION(0x0899A8F8u, func_0899A8F8, Word, (Game &game)) {
    return func_0899A8EC(game);
}

GT_FUNCTION(0x0899A900u, func_0899A900, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4648u, answer);
    return result;
}

GT_FUNCTION(0x0899A924u, func_0899A924, Word, (Game &game)) {
    put(game, 0x08CF4648u, 0u);
    return ((0x08CF4648u + 0x8000u) & 0xFFFF0000u);
}

// func_0899A930(this): constructor — base func_089946BC, vtables 0x08CC9138 / 0x08CC9390, six halves
// +0x120..+0x12A cleared.
GT_FUNCTION(0x0899A930u, func_0899A930, Void, (Game &game, Ptr<Object_0899A930> self)) {
    {
        Frame frame(game, 0x10u);
        (void)func_089946BC(game, pointer_cast<Object_08994660>(self));
    }
    self->f0 = 0x08CC9138u;
    self->f38 = 0x08CC9390u;
    for (const u32 at : {298u, 288u, 290u, 292u, 294u, 296u}) put16(game, self + at, 0u);
}

GT_FUNCTION(0x0899A9D8u, func_0899A9D8, Word, (Game &game, u32 a0)) {
    return func_089948F4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x0899AA2Cu, func_0899AA2C, Word, (Game &game, Ptr<Object_0899A930> self, Ptr<Object_0899AA2C_1> pointer, u32 argument_value)) {
    const u32 packed = pointer->f8;
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const Ptr<Object_0899AA2C_object> object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = pointer->f4;
        const Ptr<Object_0899AA2C_slot> slot = object->f0 + offset;
        method = slot->f0;
        low_word_before(game, slot);
    } else {
        method = pointer->f4;
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// func_0899AA68(this, const source *s): func_08A013D8(this, s), then the six halves +0x120..+0x12A copied.
GT_FUNCTION(0x0899AA68u, func_0899AA68, Void, (Game &game, Ptr<Object_0899A930> self, Ptr<Object_0896E9F4_1> source)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A013D8(game, pointer_cast<Object_08A013D8>(self), source);
    }
    if (source == 0u) return;
    for (const u32 at : {298u, 288u, 290u, 292u, 294u, 296u}) put16(game, self + at, u16_at(game, source + at));
}

GT_FUNCTION(0x0899AE08u, func_0899AE08, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089948F4(game, a0, a1);
}

GT_FUNCTION(0x0899AE10u, func_0899AE10, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089948F4(game, a0, a1);
}

GT_FUNCTION(0x0899AE18u, func_0899AE18, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08994904(game, a0, a1);
}

GT_FUNCTION(0x0899AE20u, func_0899AE20, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08994904(game, a0, a1);
}

GT_FUNCTION(0x0899AE28u, func_0899AE28, Word, (Game &game, u32 a0)) {
    return func_089948F4(game, a0, 0x08CF6ED8u);
}

GT_FUNCTION(0x0899AE34u, func_0899AE34, Word, (Game &game, u32 out, Ptr<Object_0899AE34_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_0899A8F8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

// 0x0899AF4C: the shared selection helper, the shared assign tail.
GT_FUNCTION(0x0899AF4Cu, func_0899AF4C, Word, (Game &game, u32 self, u32 handle)) {
    {
        Frame frame(game, 0x10u);
        func_089948F4(game, self, 0x08CF6ED8u);
    }
    return func_0899AEA0(game, self, handle);
}

// 0x0899AF8C: jal 0x089948F4(a0, 0x08CF6ED8); then tail 0x0899AEA0(a0, a1).
GT_FUNCTION(0x0899AF8Cu, func_0899AF8C, Word, (Game &game, u32 a0, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_089948F4(game, a0, 0x08CF6ED8u);
    }
    return func_0899AEA0(game, a0, a1);
}

// func_0899AFCC(this): vtables at +0x38 and +0x0, then func_08994D78(this, the second vtable).
GT_FUNCTION(0x0899AFCCu, func_0899AFCC, Word, (Game &game, Ptr<Object_0899AFCC> a0)) {
    constexpr u32 kVtable9390 = 0x08CC9390u;
    constexpr u32 kVtable9138 = 0x08CC9138u;
    a0->f38 = kVtable9390;
    a0->f0 = kVtable9138;
    return func_08994D78(game, pointer_cast<Object_08994660>(a0));
}

// func_0899AFCC with other constants:
GT_FUNCTION(0x0899AFE8u, func_0899AFE8, Word, (Game &game, Ptr<Object_0899A930> a0)) {
    constexpr u32 kVtable9390 = 0x08CC9390u;
    constexpr u32 kVtable9138 = 0x08CC9138u;
    a0->f38 = kVtable9390;
    a0->f0 = kVtable9138;
    return func_08994D78(game, pointer_cast<Object_08994660>(a0));
}

GT_FUNCTION(0x0899B004u, func_0899B004, Void, (Game &game, Ptr<Object_0899A930> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CC9138u;
        self->f38 = 0x08CC9390u;
        func_08994D78(game, pointer_cast<Object_08994660>(self));
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x0899B170u, func_0899B170, Void, (Game &game)) {
    const Ptr<Object_08B5F174> argument_value = word(game, 0x08D76C04u + 0x8u);
    func_08BE9B60(game, 0x08D76C04u, argument_value);
}

GT_FUNCTION(0x0899B1C0u, func_0899B1C0, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const Ptr<Object_0896BF44> list = func_08BF37C0(game);
    func_08BE9B60(game, list, pointer_cast<Object_08B5F174>(list->f4.f4.f0));
    list->f4.fC.f0 = address_of(list->f4);
    list->f4.f10.f0 = 0u;
    list->f4.f8.f0 = address_of(list->f4);
    list->f4.f4.f0 = 0u;
    return list + 4u;
}

GT_FUNCTION(0x0899B204u, func_0899B204, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BF37C0(game);
    }
    func_0899B04C(game, object);
}

// Passes a member to the visitor through a temporary field descriptor, then releases its name string.
GT_FUNCTION(0x0899B49Cu, func_0899B49C, Void, (Game &game, u32 self, Ptr<Object_0899B49C_1> visitor)) {
    const Frame frame(game, 0x30u);
    const Ptr<Object_0899B49C_table> table = visitor->f0;
    put(game, frame.at(0x8u), 0x08D74FD0u + 0xCu);
    put(game, frame.at(0xCu), 0xFFFFFFFFu);
    put(game, frame.at(0x4u), 0x08CCE498u);
    put(game, frame.at(0x10u), self + 0x12Au);
    call_pointer(game, table->f8, {visitor, frame.at(0x4u), self + 0x12Au, table});
    const u32 text = word(game, frame.at(0x8u));
    const u32 header = text - 0xCu;
    put(game, frame.at(0x4u), 0x08CCD990u);
    if (header == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 0x4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, header);
}

GT_FUNCTION(0x0899B8ACu, func_0899B8AC, Word, (Game &game)) {
    return word(game, 0x08CF46C4u);
}

GT_FUNCTION(0x0899B8B8u, func_0899B8B8, Word, (Game &game)) {
    return func_0899B8AC(game);
}

GT_FUNCTION(0x0899B8C0u, func_0899B8C0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF46C4u, answer);
    return result;
}

GT_FUNCTION(0x0899B8E4u, func_0899B8E4, Word, (Game &game)) {
    put(game, 0x08CF46C4u, 0u);
    return ((0x08CF46C4u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x0899B8F0u, func_0899B8F0, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF46B0u, 0x08CA46D0u, 0x48u, 0x0899B8C0u, 0x0899C204u, 0x0899B8E4u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x0899B94Cu, func_0899B94C, Word, (Game &game, u32 out, Ptr<Object_0899B94C_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_0899B8B8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x0899B9B8u, func_0899B9B8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08973DA8(game, a0, a1);
}

GT_FUNCTION(0x0899B9C0u, func_0899B9C0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08973DA8(game, a0, a1);
}

GT_FUNCTION(0x0899B9C8u, func_0899B9C8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08973D98(game, a0, a1);
}

GT_FUNCTION(0x0899B9D0u, func_0899B9D0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08973D98(game, a0, a1);
}

GT_FUNCTION(0x0899B9D8u, func_0899B9D8, Word, (Game &game, u32 out, Ptr<Object_0899B9D8_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return 1u;
    }
    const u32 type = func_0899B8B8(game);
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

GT_FUNCTION(0x0899BA84u, func_0899BA84, Void, (Game &game, u32 out, u32 source)) {
    func_08973D98(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_0899B9D8(game, out, source);
}

// 0x0899BAC4: call 0x08973D98(a0, 0x08CF6ED8); tail 0x0899B9D8(a0, a1).
GT_FUNCTION(0x0899BAC4u, func_0899BAC4, Word, (Game &game, u32 self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08973D98(game, self, 0x08CF6ED8u);
    }
    return func_0899B9D8(game, self, other);
}

GT_FUNCTION(0x0899BB04u, func_0899BB04, Void, (Game &game, u32 a0, Ptr<Object_0899BB04_1> a1)) {
    const u32 member = a0 + 0x38u;
    if (member == a1) return;
    gt_core_holder_reset(game, member, a1->f0);
}

// func_0899BB20(this): after func_08973CC4, the value +0x3C reset (func_08A61BC0), the text +0x2C emptied
// (func_08B85798) and the holder +0x38 reset (func_08A76AAC), all from kLookupTable.
GT_FUNCTION(0x0899BB20u, func_0899BB20, Void, (Game &game, Ptr<Object_0899BB20> self)) {
    constexpr u32 kLookupTable = 0x08CF6ED8u;
    Frame frame(game, 0x30u);
    (void)func_08973CC4(game, pointer_cast<Object_08973B94>(self));
    (void)func_08A61BC0(game, frame.at(4u), kLookupTable);
    if (self + 60u != frame.at(4u)) (void)gt_core_holder_reset(game, self + 60u, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    (void)func_08B85798(game, address_of(self->f2C), self->f2C.f0[0u], self->f2C.f0[1u]);
    (void)func_08A76AAC(game, frame.at(0u), kLookupTable);
    if (self + 56u != frame.at(0u)) (void)gt_core_holder_reset(game, self + 56u, word(game, frame.at(0u)));
    gt_core_holder_destroy(game, frame.at(0u));
}

// Constructor: the parent takes this/a1/a2/a3, the vtable goes at +0, four words at +0x28..+0x34 are cleared, the two
// member blocks at +0x38 / +0x3C are built, the byte at +0x40 is cleared; v0 is the second build's answer.
GT_FUNCTION(0x0899BBCCu, func_0899BBCC, Word, (Game &game, Ptr<Object_0899BB20> self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_08973B94(game, pointer_cast<Object_08973B94>(self));
    self->f0 = 0x08CCBA90u;
    self->f28 = 0u;
    self->f2C.f0[0u] = 0u;
    self->f2C.f0[1u] = 0u;
    self->f2C.f8[0u] = 0u;
    func_08A76AA0(game, self + 0x38u);
    result = func_08A61BC0(game, self + 0x3Cu, 0x08CF6ED8u);
    self->f38.f8 = 0u;
    return result;
}

GT_FUNCTION(0x0899BC2Cu, func_0899BC2C, Void, (Game &game, Ptr<Object_0899BB20> object)) {
    Frame frame(game, 0x10u);
    func_08973B94(game, pointer_cast<Object_08973B94>(object));
    object->f0 = 0x08CCBA90u;
    object->f28 = 0u;
    object->f2C.f0[0u] = 0u;
    const Ptr<Object_089E8408_current> tail = address_of(object->f2C);
    tail->f8[0u] = 0u;
    tail->f0[1u] = 0u;
    func_08A76AA0(game, object + 0x38u);
    func_08A61BC0(game, object + 0x3Cu, 0x08CF6ED8u);
    object->f38.f8 = 0u;
}

GT_FUNCTION(0x0899BC8Cu, func_0899BC8C, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_0899BB20> object = func_08A5BC20(game, 0x48u, 0x4u);
    func_0899BC2C(game, object);
    put(game, frame.at(0u), object);
    func_08973D98(game, out, frame.at(0u));
}

GT_FUNCTION(0x0899BCDCu, func_0899BCDC, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_0899BC8C(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x0899BD1Cu, func_0899BD1C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const Ptr<Object_0899BB20> object = func_08A5BC20(game, 0x48u, 4u);
    func_0899BC2C(game, object);
    put(game, block, object);
    return func_08973D98(game, out, block);
}

// func_0899BEC0(this): builds an array of this[0x2C] vector's count + 1 words from a holder made by func_08A76ABC(sp + 0x10, this + 0x38) (nothing happens when that holder is empty); the array {sp[0x18] begin, sp[0x1C] end, sp[0x20] capacity} is allocated with func_08A5BC20(bytes, 4), filled by func_08B85AF4(begin, count, sp + 4, sp + 1), its first word
// is set from this[0x28] through the func_089AB244(sp + 0xC, sp + 8) holder and the words 1.. are copied (func_08A5BAD8(dest, *source) when dest != source) from the vector at this + 0x2C ({begin, end}); the holder's object o (sp[0x10]; null: func_08A5BB7C(D_08CA46E0) first) then runs its virtual slot 0xCC with (sp + 0x14, count, array begin), the array is destroyed
// (func_08A5B9EC, func_08B856B0(begin, end, sp), the block freed with func_08A5BC54(begin, bytes, 4)) and the holder at sp + 0x10 is destroyed. v0 = 0.
// The delay slots of the jals run before the call (sp[0x1C] = begin before func_08A76AA0, sp[8] = this[0x28] before func_089AB244).
// Branches the compared cases do not take (from `tools.decomp_gate coverage` of the fast gate, read against the asm by hand, branch targets and delay slots included): `if (word(rt, frame.at(0x10u)) != 0u) {`; `if (begin != frame.at(0xCu)) (void)call_set(rt, ctx, 0x08A5BAD8u, {begin, word(rt, frame.at(0xCu))});`; `if (!(index < total)) break;`; `const u32 to = word(rt, frame.at(0x18u)) + cursor;`; `if (to != from) {`; `if (object == 0u) (void)call_set(rt, ctx, 0x08A5BB7Cu, {0x08CA46E0u});`; `if (free_begin != 0u) (void)call_set(rt, ctx, 0x08A5BC54u, {free_begin, bytes, 4u});`
GT_FUNCTION(0x0899BEC0u, func_0899BEC0, Word, (Game &game, Ptr<Object_0899BB20> self)) {
    Frame frame(game, 0x60u);
    const u32 outer = frame.at(0x10u);
    func_08A76ABC(game, outer, address_of(self->f38));
    if (word(game, frame.at(0x10u)) != 0u) {
        const Ptr<Object_089E8408_current> source = address_of(self->f2C);
        const u32 count = static_cast<u32>(signed_of(source->f0[1u] - self->f2C.f0[0u]) >> 2) + 1u;
        u32 bytes = count << 2;
        put(game, frame.at(0x18u), 0u);
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x20u), 0u);
        const u32 block = func_08A5BC20(game, bytes, 4u);
        put(game, frame.at(0x20u), block + bytes);
        put(game, frame.at(0x18u), block);
        put(game, frame.at(0x1Cu), block);  // the delay slot of the jal
        func_08A76AA0(game, frame.at(4u));
        func_08B85AF4(game, block, count, frame.at(4u));
        gt_core_holder_destroy(game, frame.at(4u));
        const u32 begin = word(game, frame.at(0x18u));
        put(game, frame.at(0x1Cu), bytes + begin);
        put(game, frame.at(8u), self->f28);  // the delay slot of the jal
        func_089AB244(game, frame.at(0xCu), frame.at(8u));
        if (begin != frame.at(0xCu)) (void)gt_core_holder_reset(game, begin, word(game, frame.at(0xCu)));
        gt_core_holder_destroy(game, frame.at(0xCu));
        Ptr<Object_08BF0C9C_1> a1 = self->f2C.f0[0u];
        Ptr<Object_08BF0C9C_1> a2 = source->f0[1u];
        u32 index = 0u;
        u32 cursor = 4u;
        for (;;) {
            const u32 total = static_cast<u32>(signed_of(a2 - a1) >> 2);
            const Ptr<Object_0899BEC0_from> from = cursor - 4u + a1;
            if (!(index < total)) break;
            const u32 to = word(game, frame.at(0x18u)) + cursor;
            ++index;
            cursor += 4u;
            if (to != from) {
                gt_core_holder_reset(game, to, from->f0);
                a2 = source->f0[1u];
                a1 = source->f0[0u];
            }
        }
        const u32 holder = frame.at(0x14u);
        func_08A76AA0(game, holder);
        const u32 object = word(game, frame.at(0x10u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 begin_now = word(game, frame.at(0x18u));
        const u32 end_now = word(game, frame.at(0x1Cu));
        call_slot(game, object, 0xCCu, {object, holder, static_cast<u32>(signed_of(end_now - begin_now) >> 2), begin_now});
        gt_core_holder_destroy(game, holder);
        const u32 array = word(game, frame.at(0x18u));
        func_08B856B0(game, array, word(game, frame.at(0x1Cu)), frame.at(0u));
        const u32 free_begin = word(game, frame.at(0x18u));
        bytes = static_cast<u32>(signed_of(word(game, frame.at(0x20u)) - free_begin) >> 2) << 2;
        if (free_begin != 0u) (void)func_08A5BC54(game, free_begin);
    }
    gt_core_holder_destroy(game, outer);
    return 0u;
}

} // namespace gt::game
