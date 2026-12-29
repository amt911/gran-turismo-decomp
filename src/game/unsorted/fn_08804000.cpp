// Functions from 08804000 on, in address order.
#include "gt/globals/08C87.hpp"
#include "gt/globals/08C96.hpp"
#include "gt/globals/08C97.hpp"
#include "gt/globals/08CB6.hpp"
#include "gt/globals/08CDC.hpp"
#include "gt/globals/08CE1.hpp"
#include "gt/globals/08CE2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D68.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08A6.hpp"
#include "gt/functions/0880.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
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
#include "gt/platform/modules.hpp"
#include "gt/platform/threads.hpp"

namespace gt::game {

using namespace structured;

// The main thread: splits the argument block (`size` bytes of strings at `block`) into argv, sets up the C library's per-thread data
// and the constructors, runs main and exits with its result. Returns 1 only when the per-thread data cannot be registered.
GT_FUNCTION(0x08804220u, func_08804220, Word, (Game &game, u32 size, u32 block)) {
    GT_FRAME(0x3F0u);
    const u32 argv = frame.at(0u);
    const u32 reent = frame.at(0x50u);
    const u32 exit_hook = 0u;  // weak symbol, absent in this file
    if (exit_hook == 0u || word(game, 0u) == 0u) func_08B7771C(game, 0u);

    u32 argc = 0u;
    if (static_cast<s32>(size) > 0) {
        u32 text = block;
        do {
            put(game, argv + argc * 4u, text);
            const u32 length = gt_libc_strlen(game, text);
            ++argc;
            text = text + length + 1u;
        } while (static_cast<s32>(argc) < 20 && static_cast<s32>(text - block) < static_cast<s32>(size));
    }
    put(game, argv + argc * 4u, 0u);

    const u32 init_reent = 0x08B7A13Cu;
    if (init_reent != 0u) {
        func_08B7A13C(game, reent);
        const u32 thread = platform::get_module_id_by_address(game, 0x0880410Cu);
        if (static_cast<s32>(func_08B79F58(game, thread, reent)) < 0) {
            platform::exit_thread(game, 1);
            return 1u;
        }
    } else {
        put(game, reent + 8u, reent + 0x2C4u);
        put(game, reent + 0xCu, reent + 0x320u);
        put(game, reent, 0u);
        put(game, reent + 4u, reent + 0x268u);
        put(game, reent + 0x10u, 0u);
        for (u32 i = 0u; i < 25u; ++i) put8(game, reent + 0x14u + i, 0u);
        put(game, reent + 0x34u, data_08C87C84);
        put(game, reent + 0x30u, 0u);
        for (u32 offset = 0x38u; offset <= 0x5Cu; offset += 4u) put(game, reent + offset, 0u);
        put8(game, reent + 0x60u, 0u);
        for (u32 i = 0u; i < 36u; ++i) put8(game, reent + 0x7Cu + i, 0u);
        put(game, reent + 0xA8u, 1u);
        put(game, reent + 0xACu, 0u);
        put16(game, reent + 0xB0u, 0x330Eu);
        put16(game, reent + 0xB2u, 0xABCDu);
        put16(game, reent + 0xB4u, 0x1234u);
        put16(game, reent + 0xB6u, 0xE66Du);
        put16(game, reent + 0xB8u, 0xDEECu);
        put16(game, reent + 0xBAu, 5u);
        put16(game, reent + 0xBCu, 0xBu);
        put(game, reent + 0xA0u, 0u);
        for (u32 offset = 0xC0u; offset <= 0xD4u; offset += 4u) put(game, reent + offset, 0u);
        for (u32 offset = 0xFCu; offset <= 0x120u; offset += 4u) put(game, reent + offset, 0u);
        put8(game, reent + 0xD8u, 0u);
        put8(game, reent + 0xE0u, 0u);
        put(game, reent + 0xF8u, 0u);
        for (u32 offset = 0x148u; offset <= 0x154u; offset += 4u) put(game, reent + offset, 0u);
        put(game, reent + 0x254u, 0u);
        put(game, reent + 0x1D4u, 0u);
        for (u32 offset = 0x258u; offset <= 0x264u; offset += 4u) put(game, reent + offset, 0u);
        gt_libc_memset(game, reent + 0x268u, 0u, 0x114u);
        put(game, reent + 0x37Cu, 0u);
    }

    put(game, thread_block(game) + 4u, reent);  // the running thread's control block
    func_08B77B1C(game, 0x08C7A7DCu);           // atexit(destructors)
    call_address(game, 0x08804000u, {});

    const u32 init_hook = 0u;  // weak symbols, absent in this file
    const u32 fini_hook = 0u;
    if (init_hook != 0u && fini_hook != 0u) {
        func_08B77B1C(game, fini_hook);
        call_address(game, 0x08804000u, {});
    }
    for (;;) {
        const u32 status = func_08804628(game, argc, argv);
        func_08B77D5C(game, status);  // exit: does not return
        func_08B77B1C(game, later_argument(game, 0u));  // passes on what exit left in the first argument register
        call_address(game, 0x08804000u, {});
    }
}

// Runs the callback stored at 08C96BC8, passing it its own address; returns 0.
GT_FUNCTION(0x088044E4u, func_088044E4, Word, (Game &game)) {
    GT_FRAME(0x10u);
    if (methods_08C96BC8 != 0u) {
        const u32 callback = methods_08C96BC8[0u];
        call_address(game, callback, {callback});
    }
    return 0u;
}

// Nothing at all: whoever calls it gets back what v0 held.
GT_FUNCTION(0x08804514u, func_08804514, Word, (Game &game)) { return low_word_left(game); }

GT_FUNCTION(0x08804578u, func_08804578, Word, (Game &game, u32 construct, u32 priority)) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B84C34(game, &g_08CE143C, text_08C97718, data_08CDC508);
        frame.close();
        return func_08B84C84(game, &g_08CE1428, text_08C9772C, 0x80u);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B84D4C(game, &g_08CE1428);
    frame.close();
    return func_08B84D5C(game, &g_08CE143C);
}

GT_FUNCTION(0x08804628u, func_08804628, Word, (Game &game, u32 first, u32 second)) {
    // Runs the exit sequence: final routines, then every registered callback.
    GT_FRAME(0x30);
    GT_LOCAL(Object_088056F8, local_10, 0x10u);
    local_10.f0 = first;
    func_08B1C8D4(game);
    func_088056F8(game, &local_10, second);
    func_08805444(game, text_08C97744);
    func_088056A4(game);
    func_08B1C8FC(game);
    for (Ptr<Object_08804628_entry> entry = g_08D74F40; entry != 0; entry = entry->f0) {
        const Ptr<Object_08804628_handler> handler = entry->f4;
        call_pointer(game, handler->f8, {});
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
            GT_FRAME(0x30u);
            func_08B1D5B0(game, &g_08CE1878, text_08C97964);
            func_08B1DDEC(game, &g_08CE1860, &g_08D68A94, text_08C97970, &g_08CE1878);
            func_08B1D5B0(game, &g_08CE1850, data_08C87C88);
            func_08B1DDEC(game, &g_08CE1838, &g_08D68A94, text_08C97980, &g_08CE1850);
            func_08B1D5B0(game, &g_08CE1828, data_08C87C88);
            func_08B1DDEC(game, &g_08CE1810, &g_08D68A94, text_08C97994, &g_08CE1828);
            func_08B1D5B0(game, &g_08CE1800, data_08C87C88);
            func_08B1DDEC(game, &g_08CE17E8, &g_08D68A94, text_08C979A8, &g_08CE1800);
            func_08B1D5B0(game, &g_08CE17D8, data_08C87C88);
            func_08B1DDEC(game, &g_08CE17C0, &g_08D68A94, text_08C979C4, &g_08CE17D8);
            func_08B1D5B0(game, &g_08CE17B0, data_08C87C88);
        }
        func_08B1DDEC(game, &g_08CE1798, &g_08D68A94, text_08C979E0, &g_08CE17B0);
        return;
    }
    if (initialize != 0u) {
        return;
    }
    if (priority != 0xFFFFu) {
        return;
    }
    {
        GT_FRAME(0x30u);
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
            GT_FRAME(0x10u);
            func_08B1D5B0(game, &g_08CE1F08, text_08C979FC);
            func_08B1DDEC(game, &g_08CE1EEC, &g_08D68A94, text_08C97A08, &g_08CE1F08);
            func_08B3356C(game, table_08CE1EE0);
            func_08B12180(game, &g_08CE19E8, text_08C97A28, table_08C97A48, 0x7FFFFFFFu);
            func_08B14C80(game, table_08CE1938, text_08C97A4C, text_08C97A6C, 0u);
        }
        func_08B14FA8(game, table_08CE1888, text_08C97A74, text_08C97A7C, 0u);
        return;
    }
    if (initialize != 0u) return;
    if (priority != 0xFFFFu) return;
    {
        GT_FRAME(0x10u);
        func_08B14D68(game, table_08CE1888);
        func_08B14C2C(game, table_08CE1938);
        func_08B11D7C(game, &g_08CE19E8);
        func_08B335AC(game, table_08CE1EE0);
    }
    func_08B1DE1C(game);
}

// Static init: links the static node into the global list for (1, 0xFFFF).
GT_FUNCTION(0x08804FA0u, func_08804FA0, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 head = g_08D74F44;
    g_08D74F44 = &g_08CE1F18;
    g_08CE1F18 = head;
    g_08CE1F1C = &g_08D6918C;
    return &g_08D6918C;
}

// Static init: links the static node into the global list for (1, 0xFFFF).
GT_FUNCTION(0x08804FE8u, func_08804FE8, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize != 1u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    const u32 head = g_08D74F48;
    g_08CE1F28 = 0x08929AD0u;
    g_08CE1F20 = head;
    g_08D74F48 = &g_08CE1F20;
    g_08CE1F24 = &g_08CE1F20;
    return 0x08929AD0u;
}

// Static constructor/destructor of six globals.
GT_FUNCTION(0x08805090u, func_08805090, Word, (Game &game, u32 construct, u32 priority)) {
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08AC92C4(game, &g_08CE26B0);
        func_08AC8C0C(game, &g_08CE26A4);
        func_08ABA484(game, &g_08CE2654);
        func_08AC6A40(game, &g_08CE2638);
        func_08AC4510(game, table_08CE261C);
        frame.close();
        return func_08AC858C(game, &g_08CE2600, 0u);
    }
    if (construct != 0u) {
        return 1u;
    }
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08AC85DC(game, &g_08CE2600);
    func_08AC45B0(game, table_08CE261C);
    func_08AC6AE0(game, &g_08CE2638);
    func_08ABA504(game, &g_08CE2654);
    func_08AC8C4C(game, &g_08CE26A4);
    frame.close();
    return func_08AC9304(game, &g_08CE26B0);
}

GT_FUNCTION(0x08805184u, func_08805184, Word, (Game &game, u32 construct, u32 priority)) {
    // Static constructor/destructor pair for two globals (a0: 1 construct, 0 destroy; a1: 0xFFFF priority).
    GT_FRAME(0x10u);
    if (construct == 1u) {
        if (priority != 0xFFFFu) return 0xFFFFu;
        func_08B84E84(game, &g_08CE26D0, text_08C97AA4, text_08C97ABC);
        frame.close();
        return func_08B84ED4(game, &g_08CE26BC, text_08C97AC0, data_08CDC5A0);
    }
    if (construct != 0u) return 1u;
    if (priority != 0xFFFFu) return 0xFFFFu;
    func_08B84F9C(game, &g_08CE26BC);
    frame.close();
    return func_08B84FAC(game, &g_08CE26D0);
}

// Entry that only forwards to the function at 0x08805184 with (0, 0xFFFF).
GT_FUNCTION(0x0880522Cu, func_0880522C, Word, (Game &game)) {
    return func_08805184(game, 0u, 0xFFFFu);
}

// Walks a linked list of entries, copying a 0x40-byte table row into each; when an entry's count
// is >= 0x16 and its bytes 0x13/0x14 match 0x58, refreshes those two bytes from the language string.
GT_FUNCTION(0x08805238u, func_08805238, Void, (Game &game)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08805238_code> code = func_08B49634(game, g_08D69524->f0);
    const u32 length = gt_libc_strlen(game, code);
    if (static_cast<s32>(length) < 2) return;
    Ptr<u32> source = table_08CDC5C8;
    Ptr<u32> next = pointer_cast<u32>(text_08CDC5B8);
    for (Ptr<Object_08805238_text> text = g_08CDC5B4; text != 0u; text = *next, ++next) {
        func_08B7C830(game, address_of(text->f0), *source, 0x40u);
        ++source;
        if (static_cast<s32>(gt_libc_strlen(game, text)) < 0x16) continue;
        if (text->f13 != 0x58u || text->f14 != 0x58u) continue;
        text->f13 = code->f0;
        text->f14 = code->f1;
    }
}

// Static constructor / destructor entry (a0 = 1 builds, 0 destroys) for priority 0xFFFF.
GT_FUNCTION(0x088053D4u, func_088053D4, Word, (Game &game, u32 initialize, u32 priority)) {
    if (initialize == 1u) {
        if (priority == 0xFFFFu) return func_08B84E84(game, &g_08CE2888, text_08C97B54, text_08C97B68);
        return 0xFFFFu;
    }
    if (initialize != 0u) return 1u;
    if (priority == 0xFFFFu) return func_08B84FAC(game, &g_08CE2888);
    return 0xFFFFu;
}

// Unless busy, converts the argument to a string and passes it to the global object.
GT_FUNCTION(0x08805444u, func_08805444, Void, (Game &game, u32 self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_4, 4u);
    const u32 busy = func_08B1A844(game);
    if (busy != 0u) return;
    const u32 manager = g_08CE28A0->f0;
    if (manager == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08805444_holder> holder = func_08A9BD30(game, manager);
    const u32 object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    func_08B85EB8(game, pointer_cast<Object_08B85EB8>(&local_4), self, frame.at(0x1u));
    func_08A7C194(game, object, address_of(local_4));
    const u32 text = local_4;
    const u32 header = text - 0xCu;
    if (header != &g_08D74FD0) {
        const u32 references = func_08B60804(game, text - 0x4u, 0xFFFFFFFFu);
        if (static_cast<s32>(references) <= 0) func_08B8542C(game, header);
    }
}

// Static constructor/destructor entry of the object at 0x08CE28A0.
GT_FUNCTION(0x08805510u, func_08805510, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase == 1u) {
        if (priority == 0xFFFFu) return func_08A9BA9C(game, &g_08CE28A0, &g_08CF6ED8);
        return 0xFFFFu;
    }
    if (phase != 0u) return 1u;
    if (priority == 0xFFFFu) return gt_core_holder_destroy(game, pointer_cast<u32>(&g_08CE28A0));
    return 0xFFFFu;
}

// 0x088056A4: eight initialisers in order, then the tail call 0x088057B0. None of them reads the argument registers
// and the original leaves a0 alone between the calls.
GT_FUNCTION(0x088056A4u, func_088056A4, Void, (Game &game)) {
    GT_FRAME(0x10u);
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
        GT_FRAME(0x10u);
        func_08AB7754(game);
    }
      // lui v0, 0x9 (the base the two words are loaded from; the tail call answers v0)
    const u32 second = g_08D69524->f0;
    UnitSystem_set_unit_system_by_language(game, &g_08D6950C, second);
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
      GT_FRAME(0x10u);
      {
          func_08B2B330(game);
      }
  }
    func_08B1E2A8(game);
}

// 0x088057CC: three no-argument calls in order (0x08B1E278, 0x08B1DF7C, 0x08B2E250), then 0x08B2B2E4 as a
// tail call (no arguments). Their results are discarded; v0 is the tail target's.
GT_FUNCTION(0x088057CCu, func_088057CC, Void, (Game &game)) {
    GT_FRAME(0x10u);
    func_08B1E278(game);
    func_08B1DF7C(game);
    func_08B2E250(game);
    frame.close();
    func_08B2B2E4(game);
}

// 0x08805AF8: v0 = 0x08B19FA4(); then 0x08B19F60(v0); tail call 0x08805C0C.
GT_FUNCTION(0x08805AF8u, func_08805AF8, Void, (Game &game)) {
    {
        GT_FRAME(0x10u);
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
    GT_FRAME(0x10u);
    for (;;) { {
                                               const u32 result = func_08B1A844(game);
                                               answer = result;
                                           } if (answer != 0u) return; {
                                                                                                        const u32 result = func_08B1A7A4(game);
                                                                                                        answer_2 = result;
                                                                                                    } if (answer_2 != 0u) return; }
}

GT_FUNCTION(0x08805BC0u, func_08805BC0, Void, (Game &game)) {
    GT_FRAME(0x20u);
    constexpr u32 kHolder = &g_08CE28A0;
    GT_LOCAL(u32, slot, 0u);
    func_08A5BCFC(game);
    func_08A9BA9C(game, address_of(slot), &g_08CF6ED8);
    if (address_of(slot) != kHolder) gt_core_holder_reset(game, kHolder, slot);
    gt_core_holder_destroy(game, &slot);
}

// 0x08805C0C: the teardown sequence 0x08B1F12C, 0x08AD0878, 0x08B0EC2C, 0x08AD0830, 0x08B340D0, 0x08B336F0, 0x08B2DD88,
// 0x08B33294, 0x08AD0828, 0x08AD08D0, then 0x08AD096C as a tail call - all of them without arguments.
GT_FUNCTION(0x08805C0Cu, func_08805C0C, Void, (Game &game)) {
    constexpr u32 kSteps[] = {0x08B1F12Cu, 0x08AD0878u, 0x08B0EC2Cu, 0x08AD0830u, 0x08B340D0u,
                              0x08B336F0u, 0x08B2DD88u, 0x08B33294u, 0x08AD0828u, 0x08AD08D0u};
    {
        GT_FRAME(0x10u);
        for (const u32 step : kSteps) call_address(game, step, {});
    }
    func_08AD096C(game);
}

GT_FUNCTION(0x08805CECu, func_08805CEC, Void, (Game &)) {
}

// func_08805D60(this): func_08AA3040(func_08805CF4(this), this), func_088089D4(this), then func_088072F8(this) (tail call).
GT_FUNCTION(0x08805D60u, func_08805D60, Void, (Game &game, Ptr<Object_08805D60> self)) {
    {
        GT_FRAME(0x10u);
        const u32 list = func_08805CF4(game);
        (void)func_08AA3040(game, list, self);
        (void)func_088089D4(game, self);
    }
    func_088072F8(game, self);
}

GT_FUNCTION(0x08805EF4u, func_08805EF4, Void, (Game &game, u32 ptr)) {
    func_08B64654(game, ptr);
}

// Fills a temporary 66 KiB block and turns it into a string assigned to the destination.
GT_FUNCTION(0x08805EFCu, adhoc_init_0032F8_CreateGameRecordObject, Void, (Game &game, u32 destination)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    GT_LOCAL(u32, local_8, 8u);
    const Ptr<Object_08805D9C> block = static_cast<u32>(func_08B62344(game, 0x10488u));
    gt_libc_memset(game, address_of(block->f0), 0u, 0x10488u);
    func_08805D9C(game, block);
    local_4 = g_08CE28E4;
    func_08A53224(game, address_of(local_8), address_of(local_4));
    const u32 object = local_8;
    if (object == 0u) gt_core_null_object_check(game);
    func_08A52AB8(game, &local_0, object, address_of(block->f0), 0xFFFFFFFFu, 0x08805EF4u, 0u);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &local_8);
}

// (out, source, count, args): asks args[0] (virtual +0x50) for a kind below 0x5A, builds an object for it through the
// virtual +0x9C / +0x84 methods and stores it in the holder `out`. Nothing happens when count <= 0.
GT_FUNCTION(0x0880602Cu, adhoc_init_0022D0_getBoardSR, Void, (Game &game, u32 out, u32 source, u32 count, Ptr<Object_0880602C_3> args)) {
    GT_FRAME(0x50u);
    if (signed_of(count) <= 0) return;
    const u32 provider = args->f0;
    if (provider == 0u) gt_core_null_object_check(game);
    const GuestResult key = call_virtual(game, provider, 0x50u, {provider});
    const s32 kind = signed_of(func_08930204(game, key.v0, key.v1));
    if (kind < 0 || kind >= 0x5A) return;
    GT_LOCAL(Object_08A69B3C, name, 0u);
    GT_LOCAL(u32, pointer, 4u);
    GT_LOCAL(u32, wrapper, 8u);
    GT_LOCAL(u32, unit_holder, 0xCu);
    GT_LOCAL(u32, made_holder, 0x10u);
    GT_LOCAL(u32, result_holder, 0x14u);
    low_word_before(game, 1u);
    func_08A57854(game, &unit_holder, source);
    const Ptr<Object_0880602C_unit> unit = unit_holder;
    if (unit == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880602C_unit_table> unit_table = unit->f0;
    const u32 make = unit_table->f9C;
    low_word_before(game, unit_table);
    func_08A69B3C(game, &name, text_08C97DE4);
    const Ptr<Object_08A695FC> block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(block));
    block->f0 = pointer_cast<u8>(methods_08CB6B88);
    low_word_before(game, methods_08CB6B88);
    func_08A6972C(game, address_of(block->f14), &name.f0);
    pointer = block;
    func_08A76AB4(game, &wrapper, address_of(pointer));
    func_08A69D68(game, &name.f0);
    call_address(game, make, {address_of(made_holder), unit, address_of(wrapper)});
    const Ptr<Object_0880602C_made> made = made_holder;
    if (made == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880602C_made_table> made_table = made->f0;
    const u32 build = made_table->f84;
    low_word_before(game, made_table);
    high_word_before(game, build);
    call_address(game, build, {address_of(result_holder), made, static_cast<u32>(kind)});
    if (out != address_of(result_holder)) gt_core_holder_reset(game, out, result_holder);
    gt_core_holder_destroy(game, &result_holder);
    gt_core_holder_destroy(game, &made_holder);
    gt_core_holder_destroy(game, &wrapper);
    gt_core_holder_destroy(game, &unit_holder);
}

// --- 180-byte group ---------------------------------------------------------------------------------------
// 0x088062D0 (a0 = a pointer to the object pointer): three method registrations func_08B87108(holder, name,
// handler) with the holder re-read (and reported through func_08A5BB7C(0x08C97DCC) when null) before each; the
// third is a tail call.
GT_FUNCTION(0x088062D0u, func_088062D0, Void, (Game &game, Ptr<Object_088062D0> self)) {
    Ptr<Object_08808D54> object = 0u;
    {
        GT_FRAME(0x10u);
        object = self->f0;
        if (object == 0u) gt_core_null_object_check(game);
        func_08B87108(game, object, text_08C97E24, 0x08806FA0u);
        object = self->f0;
        if (object == 0u) gt_core_null_object_check(game);
        func_08B87108(game, object, text_08C97E30, 0x0880714Cu);
        object = self->f0;
        if (object == 0u) gt_core_null_object_check(game);
    }
    func_08B87108(game, object, text_08C97E3C, 0x0880602Cu);
}

// Rebuilds the ten-entry 0x18-byte table from a holder's seven members and inserts the record (id pair, score, flags, two
// words) into the copy of the key's table, then replaces the string in *output with the index of the inserted entry.
// Does nothing when kind is below 7.
GT_FUNCTION(0x08806C44u, adhoc_init_0032F8_insert_08806C44, Void, (Game &game, u32 output, u32 key, u32 kind, u32 holder)) {
    GT_FRAME(0x60u);
    GT_LOCAL(u32, local_0, 0u);
    put(game, frame.at(0x20u), output);
    if (static_cast<s32>(kind) < 7) return;

    // A member of the holder: a null one is reported, then used anyway, as the original does.
    auto member = [&](u32 offset) {
        const u32 object = word(game, holder + offset);
        if (object == 0u) gt_core_null_object_check(game);
        return object;
    };
    auto ask = [&](u32 object, u32 slot) { return call_virtual(game, object, slot, {object}); };
    const u32 score = ask(member(0u), 0x3Cu).v0;
    const auto id = ask(member(4u), 0x50u);
    const u32 id_low = id.v0;
    const u32 id_high = id.v1;
    put(game, frame.at(0x1Cu), ask(member(8u), 0x3Cu).v0);
    put(game, frame.at(0x18u), ask(member(0xCu), 0x3Cu).v0);
    put(game, frame.at(0x14u), ask(member(0x10u), 0x3Cu).v0);
    put(game, frame.at(0x10u), ask(member(0x14u), 0x3Cu).v0);
    const auto extra = ask(member(0x18u), 0x40u);
    const u32 extra_low = extra.v0;
    const u32 extra_high = extra.v1;
    func_08A57854(game, frame.at(4u), key);

    Ptr<Object_08806C44_object> object = word(game, frame.at(4u));
    if (object == 0u) gt_core_null_object_check(game);
    Ptr<Object_08806C44_entry> table = object->f1C;
    if (table == 0u) {
        object = object->f18;
        if (object == 0u) gt_core_null_object_check(game);
        table = object->fC;
    }
    gt_core_holder_destroy(game, frame.at(4u));

    // The last entry equal to (id_low, id_high) and the first one whose word +8 is above score.
    s32 match = 9;
    s32 position = 10;
    for (s32 i = 0; i != 10; ++i) {
        const Ptr<Object_08806C44_entry> entry = table + 0x18u * static_cast<u32>(i);
        const bool earlier = i < position;
        if (entry->f0 == id_low && entry->f4 == id_high) match = i;
        if (earlier && static_cast<s32>(score) < static_cast<s32>(entry->f8)) position = i;
    }
    // Nothing is inserted when the last equal entry is ahead of the place for the new one.
    s32 shown = -1;
    if (match >= position) {
        for (s32 at = match; position < at; --at) {
            const Ptr<Object_08806C44_entry> from = table + 0x18u * static_cast<u32>(at - 1);
            const Ptr<Object_08806C44_entry> to = table + 0x18u * static_cast<u32>(at);
            const u32 first_id = from->f0;
            const u32 second_id = from->f4;
            const u32 points = from->f8;
            const u32 flag_c = from->fC;
            const u32 flag_d = from->fD;
            const u32 flag_e = from->fE;
            const u32 flag_f = from->fF;
            const u32 first_extra = from->f10;
            const u32 second_extra = from->f14;
            to->f8 = points;
            to->f0 = first_id;
            to->f4 = second_id;
            to->fC = flag_c;
            to->fD = flag_d;
            to->fE = flag_e;
            to->fF = flag_f;
            to->f10 = first_extra;
            to->f14 = second_extra;
        }
        const Ptr<Object_08806C44_entry> entry = table + 0x18u * static_cast<u32>(position);
        entry->f10 = extra_low;
        entry->f14 = extra_high;
        entry->f8 = score;
        entry->f0 = id_low;
        entry->f4 = id_high;
        entry->fC = word(game, frame.at(0x1Cu));
        entry->fD = word(game, frame.at(0x18u));
        entry->fE = word(game, frame.at(0x14u));
        entry->fF = word(game, frame.at(0x10u));
        shown = position;
    }
    adhoc_new_integer_object(game, address_of(local_0), static_cast<u32>(shown));
    const u32 target = word(game, frame.at(0x20u));
    const u32 text = local_0;
    if (target != address_of(local_0)) gt_core_holder_reset(game, target, text);
    gt_core_holder_destroy(game, &local_0);
}

// 0x08806FA0 (a0 = destination string, a1 = key, count = count, a3 = pointer to a holder;
// v0 = 0 for an index of 90 or more, the negative index, or the last release's v0):
// with a positive count the holder's object (null is reported through 0x08A5BB7C and then used anyway) answers virtual +0x50;
// 0x08930204(that, the answer's v1) gives an index (negative: nothing, 90 or more: v0 = 0). Otherwise the key is wrapped by
// 0x08A57854, the wrapped object's virtual +0x9C is called with a new 0x18-byte object (vtable 0x08CB6B88, a string at
// +0x14 from 0x08A6972C) and the object's virtual +0x84 turns the result and the index into a string that replaces the
// destination (0x08A5BAD8 unless it already is the destination); the four temporaries are released with 0x08A5B9EC.
GT_FUNCTION(0x08806FA0u, adhoc_init_0022D0_getBoardTA, Void, (Game &game, u32 destination, u32 key, u32 count, Ptr<Object_08806FA0_3> a3)) {
    GT_FRAME(0x50u);
    GT_LOCAL(Object_08A69B3C, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    if (static_cast<s32>(count) <= 0) return;
    const auto checked = [&](u32 object, u32 message) {
        if (object == 0u) gt_core_null_object_check(game);
    };
    const u32 holder = a3->f0;
    checked(holder, text_08C97DA8);
    const GuestResult both = call_virtual(game, holder, 0x50u, {holder});
    const u32 index = func_08930204(game, both.v0, both.v1);
    if (static_cast<s32>(index) < 0) return;
    const bool in_range = static_cast<s32>(index) < 90;
    if (!in_range) return;
    GT_LOCAL(u32, wrapped, 0xCu);
    func_08A57854(game, &wrapped, key);
    const Ptr<Object_08806FA0_target> target = wrapped;
    checked(target, text_08C97DD8);
    const u32 method = target->f0->f9C;
    func_08A69B3C(game, &local_0, text_08C97E48);
    const Ptr<Object_08A695FC> object = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(object));
    object->f0 = pointer_cast<u8>(methods_08CB6B88);
    GT_LOCAL(u32, pair_value, 8u);
    func_08A6972C(game, address_of(object->f14), &local_0.f0);
    local_4 = object;
    func_08A76AB4(game, &pair_value, address_of(local_4));
    GT_LOCAL(u32, result, 0x10u);
    func_08A69D68(game, &local_0.f0);
    call_pointer(game, method, {address_of(result), target, address_of(pair_value)});
    const Ptr<Object_08806FA0_produced> produced = result;
    checked(produced, text_08C97DA8);
    GT_LOCAL(u32, text, 0x14u);
    call_pointer(game, produced->f0->f84, {address_of(text), produced, index});
    if (destination != address_of(text)) gt_core_holder_reset(game, destination, text);
    gt_core_holder_destroy(game, &text);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &pair_value);
    gt_core_holder_destroy(game, &wrapped);
}

// Does nothing when count <= 0 or the board index read from the object at args[0] is outside 0..89. Otherwise looks up `key`,
// calls its virtual 0x9C with a new wrapped block, then virtual 0x84 of that result with the index; the value goes to `target`.
GT_FUNCTION(0x0880714Cu, adhoc_init_0022D0_getBoardDA, Void, (Game &game, u32 target, u32 key, u32 count, Ptr<Object_0880714C_3> args)) {
    if (static_cast<s32>(count) <= 0) return;
    GT_FRAME(0x50u);
    u32 object = args->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult id = call_virtual(game, object, 0x50u, {object});
    const u32 index = func_08930204(game, id.v0, id.v1);
    if (static_cast<s32>(index) < 0 || static_cast<s32>(index) >= 0x5A) return;
    GT_LOCAL(Object_08A69B3C, value, 0u);
    GT_LOCAL(u32, holder, 4u);
    GT_LOCAL(u32, wrapper, 8u);
    GT_LOCAL(u32, source, 0xCu);
    GT_LOCAL(u32, result, 0x10u);
    GT_LOCAL(u32, temporary, 0x14u);
    func_08A57854(game, &source, key);
    const Ptr<Object_0880714C_owner> owner = source;
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 method = owner->f0->f9C;
    func_08A69B3C(game, &value, text_08C97E54);
    const Ptr<Object_08A695FC> block = func_08A5BC20(game, 0x18u, 4u);
    func_08A76ACC(game, pointer_cast<Object_08A76ACC>(block));
    block->f0 = pointer_cast<u8>(methods_08CB6B88);
    func_08A6972C(game, address_of(block->f14), &value.f0);
    holder = block;
    func_08A76AB4(game, &wrapper, address_of(holder));
    func_08A69D68(game, &value.f0);
    call_pointer(game, method, {address_of(result), owner, address_of(wrapper)});
    object = result;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0880714C_table> table = Ptr<Object_0880714C_object_v2>(object)->f0;
    const u32 getter = table->f84;
    low_word_before(game, table);
    high_word_before(game, getter);
    call_address(game, getter, {address_of(temporary), object, index});
    if (target != address_of(temporary)) gt_core_holder_reset(game, target, temporary);
    gt_core_holder_destroy(game, &temporary);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &wrapper);
    gt_core_holder_destroy(game, &source);
}

} // namespace gt::game
