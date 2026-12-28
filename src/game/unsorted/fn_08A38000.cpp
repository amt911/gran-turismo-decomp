// Functions from 08A38000 on, in address order.
#include "gt/types/0880.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C1.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08A38038u, func_08A38038, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A37F8C(game, out, source);
}

GT_FUNCTION(0x08A38078u, func_08A38078, Word, (Game &game, Ptr<Object_08808608> slot, u32 object)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, slot, 0x08CF6ED8u);
    }
    return func_08A37F8C(game, slot, object);
}

// 0x08A38418 (a0 = this, a1 = a holder, a2 = a count, a3 = an object): with a positive count 0x08A85940(&entry, a3) takes
// an entry, its +0x3C virtual is asked, 0x08A38038(&element, holder) takes an element and 0x08B1ED7C(element + 0x14, answer)
// receives it; both temporaries are released. Without a count the element's word +0x9D8 is copied into a stack holder
// (0x08A85B1C) that this receives (0x08A5BAD8) and releases.
GT_FUNCTION(0x08A38418u, func_08A38418, Word, (Game &game, u32 self, u32 holder, u32 count, u32 object)) {
    Frame frame(game, 0x40u);
    if ((static_cast<s32>(0u) < static_cast<s32>(count))) {
        func_08A85940(game, frame.at(0xCu), object);
        const u32 entry = word(game, frame.at(0xCu));
        if (entry == 0u) gt_core_null_object_check(game);
        const u32 answer = call_virtual(game, entry, 0x3Cu, {entry}).v0;
        gt_core_holder_destroy(game, frame.at(0xCu));
        func_08A38038(game, frame.at(0x8u), holder);
        const Ptr<Object_08A38418_element> element = word(game, frame.at(0x8u));
        if (element == 0u) gt_core_null_object_check(game);
        func_08B1ED7C(game, address_of(element->f14), answer);
        return gt_core_holder_destroy(game, frame.at(0x8u));
    }
    func_08A38038(game, frame.at(0x4u), holder);
    const Ptr<Object_08A38418_element_v2> element = word(game, frame.at(0x4u));
    if (element == 0u) gt_core_null_object_check(game);
    const u32 value = element->f9D8;
    put(game, frame.at(0x10u), value);
    gt_core_holder_destroy(game, frame.at(0x4u));
    // The original reloads the spilled word from the frame after the release (`lw $a1, 0x10($sp)` in the jal's delay
    // slot), so what it passes is the frame's content at that point, not the value it stored before the call.
    adhoc_new_integer_object(game, frame.at(0u), word(game, frame.at(0x10u)));
    if (self != frame.at(0u)) gt_core_holder_reset(game, self, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Registers the script methods of an MRandom object: names it, keeps a weak reference to the handle of func_08A76A94 at
// +0x38, then binds each method name to its native function. `object` is the script object being set up.
GT_FUNCTION(0x08A388ACu, func_08A388AC, Word, (Game &game, Ptr<Object_08808D54> object)) {
    Frame frame(game, 0x20u);
    const u32 name = frame.at(4u);
    const u32 set_name = object->f0->f108;
    func_08B85EB8(game, name, 0x08CAD29Cu, frame.at(1u));
    call_pointer(game, set_name, {object, name});

    const u32 text = word(game, name);
    const u32 representation = text - 0xCu;
    if (representation != 0x08D74FD0u) {  // the shared empty string is not counted
        const u32 remaining = func_08B60804(game, text - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(remaining) <= 0) func_08B8542C(game, representation);
    }

    const Ptr<Object_08808D54> handle = func_08A76A94(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> previous = word(game, object + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, object + 0x38u, handle);

    func_08B8850C(game, object, 0x08CF6F14u, 0x08C1B434u);
    func_08B8A004(game, object, 0x08CF6F24u, 0x08A37D50u);
    func_08B86FB0(game, object, 0x08CAD2C4u, 0x08A38170u);
    func_08B87108(game, object, 0x08CAD2D0u, 0x08A38304u);
    func_08B878E8(game, object, 0x08CAD2DCu, 0x08A38418u, 0x08A38418u);
    func_08B87108(game, object, 0x08CAD2E4u, 0x08A38540u);
    return func_08B87108(game, object, 0x08CAD2F0u, 0x08A386E8u);
}

GT_FUNCTION(0x08A38A2Cu, func_08A38A2C, Word, (Game &game)) {
    return word(game, 0x08CF6768u);
}

GT_FUNCTION(0x08A38A38u, func_08A38A38, Word, (Game &game)) {
    return func_08A38A2C(game);
}

GT_FUNCTION(0x08A38A40u, func_08A38A40, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6768u, answer);
    return result;
}

GT_FUNCTION(0x08A38A64u, func_08A38A64, Word, (Game &game)) {
    put(game, 0x08CF6768u, 0u);
    return ((0x08CF6768u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A38B14u, func_08A38B14, Void, (Game &game, Ptr<Object_08A38B14> a0)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    kept_f0 = a0->f18;
    kept_f1 = a0->f1C;
    a0->f40 = 0u;
    kept_f0 = kept_f0 - kept_f1;
    a0->f20 = bits_of(kept_f0);
}

GT_FUNCTION(0x08A38BD4u, func_08A38BD4, Void, (Game &game, Ptr<Object_08A38BD4> a0)) {
    float kept_f0 = 0.0f;
    kept_f0 = a0->f20;
    a0->f2C = bits_of(kept_f0);
}

GT_FUNCTION(0x08A38CCCu, func_08A38CCC, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6754u, 0x08CAD340u, 0xD8u, 0x08A38A40u, 0x08A398A4u, 0x08A38A64u);
    }
    return 0xFFFFu;
}

// 0x08A38D28 (a0 = object, f12 = the limit): a rate tracker. The upper bound at +0x14 and the limit give the larger value, the
// floor at +0x18 the smaller of it and that (stored at +0x20, and at +0x2C when that is higher). When it equals the bound or the
// float at +0x30 is zero the clock words (0x08B2E05C: +0x38 / +0x3C and +0x48 / +0x4C) are restarted, +0x40 = -1 and the 32
// samples at +0x50 and the index at +0xD0 are cleared (v0 = object + 0x80). Otherwise 0x08B6F518 gives the elapsed milliseconds: at
// 251 and more a sample ((value - float +0x30) * 1000 / elapsed) goes at +0x50 + 4 * index (the index wraps at 32) and the clock
// restarts; when over 900000 ticks passed since +0x48 the positive samples are averaged and, with 5 or more of them,
// (floor - value at +0x20) / average goes to +0x40 when that is within it.
GT_FUNCTION(0x08A38D28u, func_08A38D28, Void, (Game &game, Ptr<Object_08A38BE0> a0, float limit)) {
    const Ptr<Object_08A38BE0> self = a0;  // s0
    Frame frame(game, 0x20u);
    const float bound = self->f14;  // f1
    const float larger = (limit < bound) ? bound : limit;
    float value = self->f18;  // f20
    if (!(value <= larger)) value = larger;
    self->f20 = value;
    if (value < self->f24.f8) self->f24.f8 = value;
    if (value == self->f14 || self->f30 == 0.0f) {
        self->f30 = value;
        GuestResult first = call_address(game, 0x08B2E05Cu, {});
        self->f38 = first.v0;
        self->f3C = first.v1;
        GuestResult second = call_address(game, 0x08B2E05Cu, {});
        self->f48 = second.v0;
        self->f40 = -1.0f;
        self->f4C = second.v1;
        for (u32 i = 0u; i < 32u; ++i) self->f50[i] = 0.0f;
        self->fD0 = 0u;
        high_word_before(game, 0x20u);
        return;
    }
    const u64 now = func_08B2E05C(game);
    const u32 now_low = static_cast<u32>(now);   // s2
    const u32 now_high = static_cast<u32>(now >> 32);  // s3
    u32 base_low = self->f38;
    u32 base_high = self->f3C;
    u32 delta_low = now_low - base_low;                       // a0
    const u32 borrow = (now_low < delta_low) ? 1u : 0u;      // t0
    u32 delta_high = now_high - base_high;                    // a1
    delta_high -= borrow;
    const u32 elapsed = static_cast<u32>(func_08B6F518(game, delta_low, delta_high, 1000u, 0u));
    base_low = 0u;
    if (!(static_cast<s32>(elapsed) < 0xFB)) {
        const float sampled = value - self->f30;
        const u32 slot = self->fD0;
        const u32 next = slot + 1u;
        const float rate = hot::psp_mul(sampled, 1000.0f) / static_cast<float>(static_cast<s32>(elapsed));
        self->fD0 = next;
        self->f50[slot] = rate;
        if (!(static_cast<s32>(next) < 0x20)) self->fD0 = 0u;
        self->f30 = value;
        const u64 restarted = func_08B2E05C(game);
        self->f38 = static_cast<u32>(restarted);
        self->f3C = static_cast<u32>(restarted >> 32);
    }
    base_low = self->f48;   // v0
    base_high = self->f4C;  // v1
    const u32 since_low = now_low - base_low;                    // a2
    const u32 since_borrow = (now_low < since_low) ? 1u : 0u;    // a0
    u32 since_high = now_high - base_high;                       // a3
    since_high -= since_borrow;
    if (!(static_cast<s32>(since_high) > 0)) {
        if (since_high != 0u) return;
        if (!(900000u < since_low)) return;
    }
    self->f48 = now_low;
    self->f4C = now_high;
    float sum = 0.0f;  // f1
    u32 positives = 0u;  // v0
    for (u32 i = 0u; i < 32u; ++i) {
        const float sample = self->f50[i];
        if (0.0f < sample) {
            sum = sum + sample;
            ++positives;
        }
    }
    const float average = sum / static_cast<float>(static_cast<s32>(positives));  // f3
    if (!(0.0f < average)) return;
    if (static_cast<s32>(positives) < 5) return;
    const float span = self->f18 - self->f20;
    const float current = self->f40;  // f4
    const float adjusted = span / average;             // f0
    if (current <= 0.0f || adjusted < current) self->f40 = adjusted;
}

// 0x08A38FD4 (a0 = self): the vtable 0x08CCB088 and the defaults of a 0x80-byte object: +0x18 = 1.0f, +0x40 = -1.0f,
// the words of +0x50..+0xCC cleared. v0 = self + 0x80 (the loop's last pointer); f0 = -1.0f.
GT_FUNCTION(0x08A38FD4u, func_08A38FD4, Word, (Game &game, Ptr<Object_08A38A70> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f18 = 1.0f;
    self->f0 = 0x08CCB088u;
    self->f14 = 0u;
    self->f1C = 0u;
    self->f20 = 0u;
    self->f24 = 0u;
    self->f28 = 0u;
    self->f2C = 0u;
    self->f38 = 0u;
    self->f3C = 0u;
    self->f48 = 0u;
    self->f4C = 0u;
    self->f40 = -1.0f;
    self->f30 = 0u;
    self->fD0 = 0u;
    self->fD4 = 0u;
    for (u32 i = 0; i < 0x20u; ++i) self->f50[i] = 0u;
    return self + 0x80u;
}

GT_FUNCTION(0x08A390E4u, func_08A390E4, Void, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A390E4_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return;
    }
    const u32 type = func_08A38A38(game);
    if (gt_game_isInstanceOf(game, object, type) != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), source->f0);
        return;
    }
    Frame frame(game, 0x30u);
    const u32 made = frame.at(0u);
    func_08A76AA0(game, made);
    const u32 value = word(game, made);
    if (value != 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), value);
    }
    gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A39190u, func_08A39190, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A39198u, func_08A39198, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A391A0u, func_08A391A0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A391A8u, func_08A391A8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A391B0u, func_08A391B0, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A390E4(game, out, source);
}

GT_FUNCTION(0x08A391F0u, func_08A391F0, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A390E4(game, out, source);
}

// --- 0x08A39230: MProgress::warp (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A39230u, MProgress_warp, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A391F0(game, holder, a1);
                                    const Ptr<Object_08A38BD4> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A38BD4(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// --- 0x08A3927C: MProgress::complete (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3927Cu, MProgress_complete, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A391F0(game, holder, a1);
                                    const Ptr<Object_08A38B14> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A38B14(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// 0x08A393EC (size 0xD8): func_08A38A70, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A393ECu, func_08A393EC, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A38A70> object = func_08A5BC20(game, 0xD8u, 4u);
    func_08A38A70(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A3943Cu, func_08A3943C, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A38A70> object = func_08A5BC20(game, 0xD8u, 0x4u);
    func_08A38A70(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A3948Cu, func_08A3948C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A3943C(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A398B0u, func_08A398B0, Word, (Game &game)) {
    return word(game, 0x08CF6784u);
}

GT_FUNCTION(0x08A398BCu, func_08A398BC, Word, (Game &game)) {
    return func_08A398B0(game);
}

GT_FUNCTION(0x08A398C4u, func_08A398C4, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF6784u, answer);
    return result;
}

GT_FUNCTION(0x08A398E8u, func_08A398E8, Word, (Game &game)) {
    put(game, 0x08CF6784u, 0u);
    return ((0x08CF6784u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A398F4u, func_08A398F4, Void, (Game &game, Ptr<Object_08A398F4> self)) {
    {
        Frame frame(game, 0x10u);
        {
            func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
            self->f0 = 0x08CCC730u;
        }
    }
    func_08C1B4D8(game, address_of(self->f14));
}

// 0x08A39928: 0x08A76ACC(a0), the vtable 0x08CCC730 at +0, then a tail call of 0x08C1B4D8(a0 + 0x14).
GT_FUNCTION(0x08A39928u, func_08A39928, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CCC730u;
    frame.close();
    return func_08C1B4D8(game, address_of(self->f14));
}

GT_FUNCTION(0x08A3995Cu, func_08A3995C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF6770u, 0x08CAD44Cu, 0x14Cu, 0x08A398C4u, 0x08A3A0E4u, 0x08A398E8u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A399B8u, func_08A399B8, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A399C0u, func_08A399C0, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A399C8u, func_08A399C8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A399D0u, func_08A399D0, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A399D8u, func_08A399D8, Word, (Game &game, u32 out, Ptr<Object_08A399D8_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A398BC(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A39A44u, func_08A39A44, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A39A44_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A398BC(game);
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

GT_FUNCTION(0x08A39AF0u, func_08A39AF0, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A39A44(game, out, source);
}

// 0x08A39B30: call 0x08A76AB4(a0, 0x08CF6ED8); tail 0x08A39A44(a0, a1).
GT_FUNCTION(0x08A39B30u, func_08A39B30, Word, (Game &game, Ptr<Object_08808608> self, u32 other)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A39A44(game, self, other);
}

// 0x08A39BE0 (a0 = the object, a1 and a2 = the call's arguments): the object's lock at +0x124 is taken, 0x08C1B56C runs on its
// +0x14 with (a1, a2), the lock is released and v0 is 0x08C1B56C's answer.
GT_FUNCTION(0x08A39BE0u, func_08A39BE0, Word, (Game &game, Ptr<Object_08A39BE0> self, u32 argument1, u32 argument2)) {
    Frame frame(game, 0x20u);
    const u32 lock = self + 0x124u;
    gt_libc_page_heap_heap_lock(game, lock);
    const u32 result = func_08C1B56C(game, address_of(self->f14), argument1, argument2);
    gt_libc_page_heap_heap_unlock(game, lock);
    return result;
}

// 0x08A39CCC (size 0x14C): func_08A398F4, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A39CCCu, func_08A39CCC, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A398F4> object = func_08A5BC20(game, 0x14Cu, 4u);
    func_08A398F4(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

GT_FUNCTION(0x08A39D1Cu, func_08A39D1C, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A398F4> object = func_08A5BC20(game, 0x14Cu, 0x4u);
    func_08A398F4(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

GT_FUNCTION(0x08A39D6Cu, func_08A39D6C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A39D1C(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x08A39DACu, func_08A39DAC, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    {
        Frame frame(game, 0x10u);
        self->f0 = 0x08CCC730u;
        func_08C1B4A0(game, address_of(self->f14));
    }
    return func_08A780B0(game, self + 0x0u);
}

GT_FUNCTION(0x08A39DE4u, func_08A39DE4, Word, (Game &game, Ptr<Object_08A398F4> self)) {
    self->f0 = 0x08CCC730u;
    {
        Frame frame(game, 0x10u);
        func_08C1B4A0(game, address_of(self->f14));
    }
    return func_08A780B0(game, pointer_cast<Object_0881C378>(self));
}

GT_FUNCTION(0x08A39E1Cu, func_08A39E1C, Void, (Game &game, Ptr<Object_08A398F4> self)) {
    {
        Frame frame(game, 0x10u);
        {
            self->f0 = 0x08CCC730u;
            func_08C1B4A0(game, address_of(self->f14));
            func_08A780B0(game, pointer_cast<Object_0881C378>(self));
        }
    }
    func_08A5BC54(game, self);
}

// Formats into a 0x100-byte buffer and assigns the converted string to the output.
GT_FUNCTION(0x08A3A0F0u, MPipe_get, Void, (Game &game, u32 output, u32 a1)) {
    Frame frame(game, 0x140u);
    func_08A39AF0(game, frame.at(0xCu), a1);
    const Ptr<Object_08A39BE0> source = word(game, frame.at(0xCu));
    if (source == 0u) gt_core_null_object_check(game);
    const u32 length = func_08A39BE0(game, source, frame.at(0x10u), 0x100u);
    gt_core_holder_destroy(game, frame.at(0xCu));
    put8(game, frame.at(0u) + length + 0x10u, 0u);
    func_08B85EB8(game, frame.at(4u), frame.at(0x10u), frame.at(1u));
    func_08A6D2D4(game, frame.at(8u), frame.at(4u));
    if (output != frame.at(8u)) gt_core_holder_reset(game, output, word(game, frame.at(8u)));
    gt_core_holder_destroy(game, frame.at(8u));
    const u32 text = word(game, frame.at(4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0)
            func_08B8542C(game, header);
    }
}

GT_FUNCTION(0x08A3A2CCu, func_08A3A2CC, Word, (Game &game)) {
    return word(game, 0x08CF67A0u);
}

GT_FUNCTION(0x08A3A2D8u, func_08A3A2D8, Word, (Game &game)) {
    return func_08A3A2CC(game);
}

GT_FUNCTION(0x08A3A2E0u, func_08A3A2E0, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF67A0u, answer);
    return result;
}

GT_FUNCTION(0x08A3A304u, func_08A3A304, Word, (Game &game)) {
    put(game, 0x08CF67A0u, 0u);
    return ((0x08CF67A0u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x08A3A310u, func_08A3A310, Word, (Game &game, Ptr<Object_08A3A310> self)) {
    return self->f1C;
}

GT_FUNCTION(0x08A3A318u, func_08A3A318, Word, (Game &game, Ptr<Object_08A3A310> self)) {
    return self->f24;
}

GT_FUNCTION(0x08A3A320u, func_08A3A320, Float, (Game &game, Ptr<Object_08A3A310> self)) {
    return self->f20;
}

GT_FUNCTION(0x08A3A328u, func_08A3A328, Word, (Game &game, Ptr<Object_08A3A328> self)) {
    return self->f2C;
}

GT_FUNCTION(0x08A3A330u, func_08A3A330, Void, (Game &game, Ptr<Object_08A3A330> a0, float f0)) {
    a0->f20 = std::bit_cast<u32>(f0);
}

GT_FUNCTION(0x08A3A338u, func_08A3A338, Void, (Game &game, Ptr<Object_08A3A338> self, u32 value)) {
    self->f24 = value;
}

GT_FUNCTION(0x08A3A340u, func_08A3A340, Void, (Game &game, Ptr<Object_08A3A340> self, u32 value)) {
    self->f1C = value;
}

GT_FUNCTION(0x08A3A7E4u, func_08A3A7E4, Void, (Game &game, u32 self, Ptr<Object_08A3A7E4_1> a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, address_of(a1->f30));
}

GT_FUNCTION(0x08A3A810u, func_08A3A810, Void, (Game &game, u32 self, Ptr<Object_08A3A810_1> a1)) {
    Frame frame(game, 0x10u);
    func_08A76ABC(game, self, address_of(a1->f34));
}

GT_FUNCTION(0x08A3A83Cu, func_08A3A83C, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF678Cu, 0x08CAD510u, 0x38u, 0x08A3A2E0u, 0x08A3B8B8u, 0x08A3A304u);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x08A3A898u, func_08A3A898, Word, (Game &game, u32 out, Ptr<Object_08A3A898_1> source)) {
    Frame frame(game, 0x10u);
    const u32 object = source->f0;
    if (object == 0u) return 0u;
    const u32 type = func_08A3A2D8(game);
    if (gt_game_isInstanceOf(game, object, type) == 0u) {
        return 0u;
    }
    gt_core_holder_reset(game, out, source->f0);
    return 1u;
}

GT_FUNCTION(0x08A3A904u, func_08A3A904, Word, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    return func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A3A90Cu, func_08A3A90C, Void, (Game &game, Ptr<Object_08808608> a0, u32 a1)) {
    func_08A76AB4(game, a0, a1);
}

GT_FUNCTION(0x08A3A914u, func_08A3A914, Word, (Game &game, u32 a0, u32 a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A3A91Cu, func_08A3A91C, Word, (Game &game, Ptr<Object_08808608> a0, Ptr<Object_08808608> a1)) {
    return func_08A76AC4(game, a0, a1);
}

GT_FUNCTION(0x08A3A924u, func_08A3A924, Word, (Game &game, Ptr<Object_08808608> out, Ptr<Object_08A3A924_1> source)) {
    const u32 object = source->f0;
    if (object == 0u) {
        gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(out), 0u);
        return 1u;
    }
    const u32 type = func_08A3A2D8(game);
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

GT_FUNCTION(0x08A3A9D0u, func_08A3A9D0, Void, (Game &game, Ptr<Object_08808608> out, u32 source)) {
    func_08A76AB4(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_08A3A924(game, out, source);
}

GT_FUNCTION(0x08A3AA10u, func_08A3AA10, Word, (Game &game, Ptr<Object_08808608> self, u32 argument_value)) {
    {
        Frame frame(game, 0x10u);
        func_08A76AB4(game, self, 0x08CF6ED8u);
    }
    return func_08A3A924(game, self, argument_value);
}

// 0x08A3AA50 (a0 = this): 0x08A76ACC(this), vtable 0x08CBB9A0, word +0x1C = -1, float +0x20 = 1, byte +0x24 = 1, words +0x14
// / +0x18 / +0x28 = 0, byte +0x2C = 0; the members at +0x30 and +0x34 are built by 0x08A76AA0 (the second in a tail call).
GT_FUNCTION(0x08A3AA50u, func_08A3AA50, Word, (Game &game, Ptr<Object_08A3A480> self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(self));
    self->f0 = 0x08CBB9A0u;
    self->f1C = 0xFFFFFFFFu;
    self->f20 = 1.0f;
    self->f24 = 1u;
    self->f14 = 0u;
    self->f18 = 0u;
    self->f28 = 0.0f;
    self->f2C = 0u;
    func_08A76AA0(game, self + 0x30u);
    frame.close();
    return func_08A76AA0(game, self + 0x34u);
}

GT_FUNCTION(0x08A3AB20u, func_08A3AB20, Void, (Game &game, Ptr<Object_08808608> out)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A3A480> object = func_08A5BC20(game, 0x38u, 0x4u);
    func_08A3AAB8(game, object);
    put(game, frame.at(0u), object);
    func_08A76AB4(game, out, frame.at(0u));
}

// --- 0x08A3ABF4: MMusic::unload (adhoc native, registrar 0x383108) ---
GT_FUNCTION(0x08A3ABF4u, MMusic_unload, Word, (Game &game, u32, u32 a1)) {
    Frame frame(game, 0x20u);
    {
                                    const u32 holder = frame.at(0u);
                                    func_08A3A9D0(game, holder, a1);
                                    const Ptr<Object_08A3A480> object = word(game, holder);
                                    if (object == 0u) gt_core_null_object_check(game);
                                    func_08A3A6FC(game, object + 0u);
                                    return gt_core_holder_destroy(game, holder);
                                }
}

// 0x08A3AE10 (size 0x38): func_08A3AAB8, then func_08A76AB4(this, &block).
GT_FUNCTION(0x08A3AE10u, func_08A3AE10, Word, (Game &game, Ptr<Object_08808608> container)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A3A480> object = func_08A5BC20(game, 0x38u, 4u);
    func_08A3AAB8(game, object);
    put(game, frame.at(0u), object);
    return func_08A76AB4(game, container, frame.at(0u));
}

// 0x08A3AEE8 (a0 = this): the vtable word at +0, 0x08A3A6FC(this), the two members +0x34 and +0x30 destroyed, the
// base destructor at +0, then the release of the whole object in a tail call.
GT_FUNCTION(0x08A3AEE8u, func_08A3AEE8, Void, (Game &game, Ptr<Object_08A3A480> self)) {
    Frame frame(game, 0x10u);
    self->f0 = 0x08CBB9A0u;
    func_08A3A6FC(game, self);
    gt_core_holder_destroy(game, self + 0x34u);
    gt_core_holder_destroy(game, address_of(self->f30));
    func_08A780B0(game, pointer_cast<Object_0881C378>(self));
    frame.close();
    func_08A5BC54(game, self);
}

// func_08A3AF3C(this, a, n, holder): for n > 0, func_08A3A340(the object func_08A3A9D0 gives, the value of
// holder's object's virtual +0x3C).
GT_FUNCTION(0x08A3AF3Cu, func_08A3AF3C, Void, (Game &game, u32, u32 a1, u32 a2, Ptr<Object_08A3AF3C_3> holder)) {
    if (static_cast<s32>(a2) <= 0) return;
    Frame frame(game, 0x20u);
    (void)func_08A3A9D0(game, frame.at(0u), a1);
    const Ptr<Object_08A3A340> target = word(game, frame.at(0u));
    if (target == 0u) (void)gt_core_null_object_check(game);
    const Ptr<Object_08A3AF3C_object> object = holder->f0;
    if (object == 0u) (void)gt_core_null_object_check(game);
    const u32 value = call_pointer(game, object->f0->f3C, {object}).v0;
    (void)func_08A3A340(game, target, value);
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08A3B1E0u, func_08A3B1E0, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_08A3AB20(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// 0x08A3B5CC (a0 = object): a registration function. Asks the object's virtual +0x108 for a string through a stack slot (0x08B85EB8 builds
// the name 0x08CAD544), drops the string, swaps the counted object at +0x38 for the one 0x08A76A94 answers (0x08A5BA08 counts a use of the
// new one, 0x08A5B930 drops the old), then registers handlers on the object: one 0x08B8850C call, 18 name/handler pairs through 0x08B87108
// and four name/handler/handler triples through 0x08B878E8. v0 = the last call's result.
GT_FUNCTION(0x08A3B5CCu, func_08A3B5CC, Word, (Game &game, Ptr<Object_08808D54> self)) {
    u32 result = 0u;
    static const u32 pairs[][2] = {
        {0x08CAD590u, 0x08A3BD88u},
        {0x08CAD598u, 0x08A3ABF4u},
        {0x08CAD5A0u, 0x08A3BCB4u},
        {0x08CAD5A8u, 0x08A3C6B8u},
        {0x08CAD5B0u, 0x08A3C930u},
        {0x08CAD5BCu, 0x08A3BBE0u},
        {0x08CAD5C4u, 0x08A3BB0Cu},
        {0x08CAD5D0u, 0x08A3AC40u},
        {0x08CAD5D8u, 0x08A3ACDCu},
        {0x08CAD5E0u, 0x08A3B9E8u},
        {0x08CAD5E8u, 0x08A3B8C4u},
        {0x08CAD5F8u, 0x08A3AD70u},
        {0x08CAD600u, 0x08A3B220u},
        {0x08CAD60Cu, 0x08A3B2A8u},
        {0x08CAD618u, 0x08A3C544u},
        {0x08CAD624u, 0x08A3BE8Cu},
        {0x08CAD630u, 0x08A3B4B4u},
    };
    static const u32 triples[][3] = {
        {0x08CAD644u, 0x08A3B0D8u, 0x08A3AF3Cu},
        {0x08CAD64Cu, 0x08A3B050u, 0x08A3B540u},
        {0x08CAD654u, 0x08A3AFC8u, 0x08A3B428u},
        {0x08CAD65Cu, 0x08A3B160u, 0x08A3AB70u},
    };
    Frame frame(game, 0x20u);
    const u32 handler = self->f0->f108;
    func_08B85EB8(game, frame.at(4), 0x08CAD544u, frame.at(1));
    call_pointer(game, handler, {self, frame.at(4)});
    const u32 text = word(game, frame.at(4));
    if (text - 0xCu != 0x08D74FD0u) {
        if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, text - 0xCu);
    }
    const Ptr<Object_08808D54> replacement = func_08A76A94(game);
    if (replacement != 0u) gt_core_object_retain_weak(game, replacement);
    const Ptr<Object_08808D54> previous = word(game, self + 0x38u);
    if (previous != 0u) gt_core_object_release_weak(game, previous);
    put(game, self + 0x38u, replacement);
    result = func_08B8850C(game, self, 0x08CF6F14u, 0x08A3B1E0u);
    for (const auto &entry : pairs) result = func_08B87108(game, self, entry[0], entry[1]);
    for (const auto &entry : triples) result = func_08B878E8(game, self, entry[0], entry[1], entry[2]);
    return result;
}

} // namespace gt::game
