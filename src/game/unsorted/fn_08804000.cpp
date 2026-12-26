// Functions from 08804000 on, in address order.
#include "gt/functions/0880.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AD.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// Runs the callback stored at 08C96BC8, passing it its own address; returns 0.
GT_FUNCTION(0x088044E4u, func_088044E4, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    if (0x08C96BC8u != 0u) {
        const u32 callback = word(game, 0x08C96BC8u);
        call_address(game, callback, {callback});
    }
    return 0u;
}

GT_FUNCTION(0x08804578u, func_08804578, Word, (Game &game, u32 construct, u32 priority)) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    Frame frame(game, 0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B84C34(game, 0x08CE143Cu, 0x08C97718u, 0x08CDC508u);
        frame.close();
        return func_08B84C84(game, 0x08CE1428u, 0x08C9772Cu, 0x80u);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B84D4C(game, 0x08CE1428u);
    frame.close();
    return func_08B84D5C(game, 0x08CE143Cu);
}

GT_FUNCTION(0x08804628u, func_08804628, Word, (Game &game, u32 first, u32 second)) {
    // Runs the exit sequence: final routines, then every registered callback.
    Frame frame(game, 0x30);
    put(game, frame.at(0x10), first);
    func_08B1C8D4(game);
    func_088056F8(game, frame.at(0x10), second);
    func_08805444(game, 0x08C97744u);
    func_088056A4(game);
    func_08B1C8FC(game);
    for (u32 entry = word(game, 0x08D74F40u); entry != 0; entry = word(game, entry)) {
        const u32 handler = word(game, entry + 0x4);
        call_pointer(game, word(game, handler + 0x8), {});
    }
    return 0;
}

// The static constructors (1, 0xFFFF) and destructors (0, 0xFFFF) of six global objects.
GT_FUNCTION(0x08804C0Cu, func_08804C0C, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) {
            return;
        }
        {
            Frame frame(game, 0x30u);
            func_08B1D5B0(game, 0x08CE1878u, 0x08C97964u);
            func_08B1DDEC(game, 0x08CE1860u, 0x08D68A94u, 0x08C97970u, 0x08CE1878u);
            func_08B1D5B0(game, 0x08CE1850u, 0x08C87C88u);
            func_08B1DDEC(game, 0x08CE1838u, 0x08D68A94u, 0x08C97980u, 0x08CE1850u);
            func_08B1D5B0(game, 0x08CE1828u, 0x08C87C88u);
            func_08B1DDEC(game, 0x08CE1810u, 0x08D68A94u, 0x08C97994u, 0x08CE1828u);
            func_08B1D5B0(game, 0x08CE1800u, 0x08C87C88u);
            func_08B1DDEC(game, 0x08CE17E8u, 0x08D68A94u, 0x08C979A8u, 0x08CE1800u);
            func_08B1D5B0(game, 0x08CE17D8u, 0x08C87C88u);
            func_08B1DDEC(game, 0x08CE17C0u, 0x08D68A94u, 0x08C979C4u, 0x08CE17D8u);
            func_08B1D5B0(game, 0x08CE17B0u, 0x08C87C88u);
        }
        func_08B1DDEC(game, 0x08CE1798u, 0x08D68A94u, 0x08C979E0u, 0x08CE17B0u);
        return;
    }
    if (initialize != 0u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    {
        Frame frame(game, 0x30u);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
        func_08B1DE1C(game);
    }
    func_08B1DE1C(game);
}

// Static constructor / destructor of the module's globals (priority 0xFFFF).
GT_FUNCTION(0x08804E4Cu, func_08804E4C, Void, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority != 0xFFFFu) return;
        {
            Frame frame(game, 0x10u);
            func_08B1D5B0(game, 0x08CE1F08u, 0x08C979FCu);
            func_08B1DDEC(game, 0x08CE1EECu, 0x08D68A94u, 0x08C97A08u, 0x08CE1F08u);
            func_08B3356C(game, 0x08CE1EE0u);
            func_08B12180(game, 0x08CE19E8u, 0x08C97A28u, 0x08C97A48u, 0x7FFFFFFFu);
            func_08B14C80(game, 0x08CE1938u, 0x08C97A4Cu, 0x08C97A6Cu, 0u);
        }
        func_08B14FA8(game, 0x08CE1888u, 0x08C97A74u, 0x08C97A7Cu, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority != 0xFFFFu) return;
    {
        Frame frame(game, 0x10u);
        func_08B14D68(game, 0x08CE1888u);
        func_08B14C2C(game, 0x08CE1938u);
        func_08B11D7C(game, 0x08CE19E8u);
        func_08B335AC(game, 0x08CE1EE0u);
    }
    func_08B1DE1C(game);
}

// Static init: links the static node into the global list for (1, 0xFFFF).
GT_FUNCTION(0x08804FA0u, func_08804FA0, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 head = word(game, 0x08D74F44u);
    put(game, 0x08D74F44u, 0x08CE1F18u);
    put(game, 0x08CE1F18u, head);
    put(game, 0x08CE1F18u + 0x4u, 0x08D6918Cu);
    return 0x08D6918Cu;
}

// Static init: links the static node into the global list for (1, 0xFFFF).
GT_FUNCTION(0x08804FE8u, func_08804FE8, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 head = word(game, 0x08D74F48u);
    put(game, 0x08CE1F20u + 0x8u, 0x08929AD0u);
    put(game, 0x08CE1F20u, head);
    put(game, 0x08D74F48u, 0x08CE1F20u);
    put(game, 0x08CE1F20u + 0x4u, 0x08CE1F20u);
    return 0x08929AD0u;
}

// Static constructor/destructor of six globals.
GT_FUNCTION(0x08805090u, func_08805090, Word, (Game &game, u32 construct, u32 priority)) {
    Frame frame(game, 0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08AC92C4(game, 0x08CE26B0u);
        func_08AC8C0C(game, 0x08CE26A4u);
        func_08ABA484(game, 0x08CE2654u);
        func_08AC6A40(game, 0x08CE2638u);
        func_08AC4510(game, 0x08CE261Cu);
        frame.close();
        return func_08AC858C(game, 0x08CE2600u, 0u);
    }
    if (construct != 0u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08AC85DC(game, 0x08CE2600u);
    func_08AC45B0(game, 0x08CE261Cu);
    func_08AC6AE0(game, 0x08CE2638u);
    func_08ABA504(game, 0x08CE2654u);
    func_08AC8C4C(game, 0x08CE26A4u);
    frame.close();
    return func_08AC9304(game, 0x08CE26B0u);
}

GT_FUNCTION(0x08805184u, func_08805184, Word, (Game &game, u32 construct, u32 priority)) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    Frame frame(game, 0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B84E84(game, 0x08CE26D0u, 0x08C97AA4u, 0x08C97ABCu);
        frame.close();
        return func_08B84ED4(game, 0x08CE26BCu, 0x08C97AC0u, 0x08CDC5A0u);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B84F9C(game, 0x08CE26BCu);
    frame.close();
    return func_08B84FAC(game, 0x08CE26D0u);
}

// Entry that only forwards to the function at 0x08805184 with (0, 0xFFFF).
GT_FUNCTION(0x0880522Cu, func_0880522C, Word, (Game &game)) {
    return func_08805184(game, 0u, 0xFFFFu);
}

// Walks a linked list of entries, copying a 0x40-byte table row into each; when an entry's count
// is >= 0x16 and its bytes 0x13/0x14 match 0x58, refreshes those two bytes from the language string.
GT_FUNCTION(0x08805238u, func_08805238, Void, (Game &game)) {
    const Frame frame(game, 0x20u);
    const u32 code = func_08B49634(game, word(game, 0x08D69524u));
    const u32 length = gt_libc_strlen(game, code);
    if (static_cast<s32>(length) < 2) return;
    u32 source = 0x08CDC5C8u;
    u32 next = 0x08CDC5B8u;
    for (u32 text = word(game, 0x08CDC5B4u); text != 0u; text = word(game, next), next += 4u) {
        func_08B7C830(game, text, word(game, source), 0x40u);
        source += 4u;
        if (static_cast<s32>(gt_libc_strlen(game, text)) < 0x16) continue;
        if (u8_at(game, text + 0x13u) != 0x58u || u8_at(game, text + 0x14u) != 0x58u) continue;
        put8(game, text + 0x13u, u8_at(game, code));
        put8(game, text + 0x14u, u8_at(game, code + 1u));
    }
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
GT_FUNCTION(0x088053D4u, func_088053D4, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) return func_08B84E84(game, 0x08CE2888u, 0x08C97B54u, 0x08C97B68u);
        return 0xFFFFu;
    }
    if (initialize != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08B84FAC(game, 0x08CE2888u);
    return 0xFFFFu;
}

// Unless busy, converts the argument to a string and passes it to the global object.
GT_FUNCTION(0x08805444u, func_08805444, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 busy = func_08B1A844(game);
    if (busy != 0u) return;
    const u32 manager = word(game, 0x08CE28A0u);
    if (manager == 0u) gt_core_null_object_check(game);
    const u32 holder = func_08A9BD30(game, manager);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    func_08B85EB8(game, frame.at(0x4u), self, frame.at(0x1u));
    func_08A7C194(game, object, frame.at(0x4u));
    const u32 text = word(game, frame.at(0x4u));
    const u32 header = text - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 references = func_08B60804(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, header);
    }
}

// Static constructor/destructor entry of the object at 0x08CE28A0.
GT_FUNCTION(0x08805510u, func_08805510, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08A9BA9C(game, 0x08CE28A0u, 0x08CF6ED8u);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return gt_core_holder_destroy(game, 0x08CE28A0u);
    return 0xFFFFu;
}

// 0x088056A4: eight initialisers in order, then the tail call 0x088057B0. None of them reads the argument registers
// and the original leaves a0 alone between the calls.
GT_FUNCTION(0x088056A4u, func_088056A4, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08AC2C50(game);
    func_08805BC0(game);
    func_088057A0(game);
    func_08ABDF48(game);
    func_08AC3340(game);
    func_08ABCE64(game);
    func_08805B80(game);
    func_08805AF8(game);
    frame.close();
    func_088057B0(game);
}

// 0x08805774: func_08AB7754(a0..a3) runs under a 0x10 frame, then the table word 0x08D6950C and the pointer word 0x08D69524
// go to func_08B49414 as a0 / a1 (tail call).
GT_FUNCTION(0x08805774u, func_08805774, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        func_08AB7754(game);
    }
      // lui v0, 0x9 (the base the two words are loaded from; the tail call answers v0)
    const u32 second = word(game, 0x08D69524u);
    UnitSystem_set_unit_system_by_language(game, 0x08D6950Cu, second);
}

// 0x088057A0: j 0x08A4D37C; nop
GT_FUNCTION(0x088057A0u, func_088057A0, Void, (Game &game)) {
    func_08A4D37C(game);
}

GT_FUNCTION(0x088057A8u, func_088057A8, Void, (Game &game)) {
    func_08A4D508(game);
}

GT_FUNCTION(0x088057B0u, func_088057B0, Void, (Game &game)) {
    {
      Frame frame(game, 0x10u);
      {
          func_08B2B330(game);
      }
  }
    func_08B1E2A8(game);
}

// 0x088057CC: three no-argument calls in order (0x08B1E278, 0x08B1DF7C, 0x08B2E250), then 0x08B2B2E4 as a
// tail call (no arguments). Their results are discarded; v0 is the tail target's.
GT_FUNCTION(0x088057CCu, func_088057CC, Void, (Game &game)) {
    Frame frame(game, 0x10u);
    func_08B1E278(game);
    func_08B1DF7C(game);
    func_08B2E250(game);
    frame.close();
    func_08B2B2E4(game);
}

// 0x08805AF8: v0 = 0x08B19FA4(); then 0x08B19F60(v0); tail call 0x08805C0C.
GT_FUNCTION(0x08805AF8u, func_08805AF8, Void, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        const u32 first = func_08B19FA4(game);
        func_08B19F60(game, first);
    }
    func_08805C0C(game);
}

GT_FUNCTION(0x08805B80u, func_08805B80, Void, (Game &)) {
}

GT_FUNCTION(0x08805B88u, func_08805B88, Void, (Game &)) {
}

GT_FUNCTION(0x08805B90u, func_08805B90, Void, (Game &game)) {
    u32 answer_2 = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    for (;;) { {
                                               const u32 result = func_08B1A844(game);
                                               answer = result;
                                           } if (answer != 0u) return; {
                                                                                                        const u32 result = func_08B1A7A4(game);
                                                                                                        answer_2 = result;
                                                                                                    } if (answer_2 != 0u) return; }
}

GT_FUNCTION(0x08805BC0u, func_08805BC0, Void, (Game &game)) {
    Frame frame(game, 0x20u);
    constexpr u32 kHolder = 0x08CE28A0u;
    const u32 slot = frame.at(0x0u);
    func_08A5BCFC(game);
    func_08A9BA9C(game, slot, 0x08CF6ED8u);
    if (slot != kHolder) gt_core_holder_reset(game, kHolder, word(game, slot));
    gt_core_holder_destroy(game, slot);
}

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.
GT_FUNCTION(0x08805C0Cu, func_08805C0C, Void, (Game &game)) {
    constexpr u32 kSteps[] = {0x08B1F12Cu, 0x08AD0878u, 0x08B0EC2Cu, 0x08AD0830u, 0x08B340D0u,
                              0x08B336F0u, 0x08B2DD88u, 0x08B33294u, 0x08AD0828u, 0x08AD08D0u};
    {
        Frame frame(game, 0x10u);
        for (const u32 step : kSteps) call_address(game, step, {});
    }
    func_08AD096C(game);
}

GT_FUNCTION(0x08805CECu, func_08805CEC, Void, (Game &)) {
}

// func_08805D60(this): func_08AA3040(func_08805CF4(this), this), func_088089D4(this), then func_088072F8(this) (tail call).
GT_FUNCTION(0x08805D60u, func_08805D60, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        const u32 list = func_08805CF4(game);
        (void)func_08AA3040(game, list, self);
        (void)func_088089D4(game, self);
    }
    func_088072F8(game, self);
}

GT_FUNCTION(0x08805EF4u, func_08805EF4, Void, (Game &game, u32 a0)) {
    func_08B64654(game, a0);
}

// Fills a temporary 66 KiB block and turns it into a string assigned to the destination.
GT_FUNCTION(0x08805EFCu, adhoc_init_0032F8_CreateGameRecordObject, Void, (Game &game, u32 destination)) {
    Frame frame(game, 0x30u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x10488u));
    gt_libc_memset(game, block, 0u, 0x10488u);
    func_08805D9C(game, block);
    put(game, frame.at(0x4u), word(game, 0x08CE28E4u));
    func_08A53224(game, frame.at(0x8u), frame.at(0x4u));
    const u32 object = word(game, frame.at(0x8u));
    if (object == 0u) gt_core_null_object_check(game);
    func_08A52AB8(game, frame.at(0x0u), object, block, 0xFFFFFFFFu, 0x08805EF4u, 0u);
    if (destination != frame.at(0x0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0x0u)));
    gt_core_holder_destroy(game, frame.at(0x0u));
    gt_core_holder_destroy(game, frame.at(0x8u));
}

// --- 180-byte group ---------------------------------------------------------------------------------------
// 0x088062D0 (a0 = a pointer to the object pointer): three method registrations func_08B87108(holder, name,
// handler) with the holder re-read (and reported through func_08A5BB7C(0x08C97DCC) when null) before each; the
// third is a tail call.
GT_FUNCTION(0x088062D0u, func_088062D0, Void, (Game &game, u32 self)) {
    u32 object = 0u;
    {
        Frame frame(game, 0x10u);
        object = word(game, self);
        if (object == 0u) gt_core_null_object_check(game);
        func_08B87108(game, object, 0x08C97E24u, 0x08806FA0u);
        object = word(game, self);
        if (object == 0u) gt_core_null_object_check(game);
        func_08B87108(game, object, 0x08C97E30u, 0x0880714Cu);
        object = word(game, self);
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08B87108(game, object, 0x08C97E3Cu, 0x0880602Cu);
}

// 0x08806FA0 (a0 = destination string, a1 = key, a2 = count, a3 = pointer to a holder; v0 = 0 for an index of 90 or more, the negative index, or the last release's v0):
// with a positive count the holder's object (null is reported through 0x08A5BB7C and then used anyway) answers virtual +0x50; 0x08930204(that, the answer's v1) gives an
// index (negative: nothing, 90 or more: v0 = 0). Otherwise the key is wrapped by 0x08A57854, the wrapped object's virtual +0x9C is called with a new 0x18-byte object
// (vtable 0x08CB6B88, a string at +0x14 from 0x08A6972C) and the object's virtual +0x84 turns the result and the index into a string that replaces the destination
// (0x08A5BAD8 unless it already is the destination); the four temporaries are released with 0x08A5B9EC.
GT_FUNCTION(0x08806FA0u, adhoc_init_0022D0_getBoardTA, Void, (Game &game, u32 destination, u32 key, u32 a2, u32 a3)) {
    Frame frame(game, 0x50u);
    if (static_cast<s32>(a2) <= 0) return;
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    const u32 holder = word(game, a3);
    checked(holder, 0x08C97DA8u);
    const GuestResult both = call_pointer(game, word(game, word(game, holder) + 0x50u), {holder});
    const u32 index = func_08930204(game, both.v0, both.v1);
    if (static_cast<s32>(index) < 0) return;
    const bool in_range = static_cast<s32>(index) < 90;
    if (!in_range) return;
    const u32 wrapped = frame.at(0xCu);
    func_08A57854(game, wrapped, key);
    const u32 target = word(game, wrapped);
    checked(target, 0x08C97DD8u);
    const u32 method = word(game, word(game, target) + 0x9Cu);
    func_08A69B3C(game, frame.at(0u), 0x08C97E48u);
    const u32 object = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, object);
    put(game, object, 0x08CB6B88u);
    const u32 pair_value = frame.at(0x8u);
    func_08A6972C(game, object + 0x14u, frame.at(0u));
    put(game, frame.at(0x4u), object);
    func_08A76AB4(game, pair_value, frame.at(0x4u));
    const u32 result = frame.at(0x10u);
    func_08A69D68(game, frame.at(0u));
    call_pointer(game, method, {result, target, pair_value});
    const u32 produced = word(game, result);
    checked(produced, 0x08C97DA8u);
    const u32 text = frame.at(0x14u);
    call_pointer(game, word(game, word(game, produced) + 0x84u), {text, produced, index});
    if (destination != text) gt_core_holder_reset(game, destination, word(game, text));
    gt_core_holder_destroy(game, text);
    gt_core_holder_destroy(game, result);
    gt_core_holder_destroy(game, pair_value);
    gt_core_holder_destroy(game, wrapped);
}

} // namespace gt::game
