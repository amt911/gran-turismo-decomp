// Functions from 089B4000 on, in address order.
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

// 0x089B4008 (a0 = the object): the vtables 0x08CBB320 at *this and 0x08CBB578 at +0x38, 0x08B48804(this + 0x120),
// 0x08A5B9EC(this + 0x11C), the block at +0x118 released, then 0x08A0298C(this).
GT_FUNCTION(0x089B4008u, func_089B4008, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    put(game, self, 0x08CBB320u);
    put(game, self + 0x38u, 0x08CBB578u);
    func_08B48804(game, self + 0x120u);
    gt_core_holder_destroy(game, self + 0x11Cu);
    {
        const u32 block = word(game, self + 0x118u);
        const u32 inner = block - 0xCu;
        if (inner != 0x08D74FD0u) {
            const u32 reference = func_08B60804(game, block - 4u, 0xFFFFFFFFu);
            if (static_cast<s32>(reference) <= 0) func_08B8542C(game, inner);
        }
    }
    return func_08A0298C(game, self);
}

GT_FUNCTION(0x089B4108u, func_089B4108, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x130u, 0x4u);
    func_089B4098(game, object);
    put(game, frame.at(0u), object);
    func_08A013D0(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B4158u, func_089B4158, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089B4108(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

GT_FUNCTION(0x089B4198u, func_089B4198, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x130u, 4u);
    func_089B4098(game, object);
    put(game, block, object);
    return func_08A013D0(game, out, block);
}

// 0x089B41E8 (a0 = this): 0x08A02B98(this), vtable 0x08CBB320, the second table at +0x38 = 0x08CBB578, +0x118 =
// 0x08D74FDC, the member at +0x11C built by 0x08A03794(self + 0x11C, 0x08CF6ED8), +0x120 by 0x08B487AC, then bit 3 of the
// word at +0x60 is set. v0 = that word.
GT_FUNCTION(0x089B41E8u, func_089B41E8, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A02B98(game, self);
    put(game, self, 0x08CBB320u);
    put(game, self + 0x38u, 0x08CBB578u);
    put(game, self + 0x118u, 0x08D74FD0u + 0xCu);
    func_08A03794(game, self + 0x11Cu, 0x08CF6ED8u);
    func_08B487AC(game, self + 0x120u);
    const u32 flags = word(game, self + 0x60u) | 8u;
    put(game, self + 0x60u, flags);
    return flags;
}

GT_FUNCTION(0x089B437Cu, func_089B437C, Void, (Game &game)) {
    u32 object;
    {
        Frame frame(game, 0x10u);
        object = func_08BFD278(game);
    }
    func_089B4258(game, object);
}

// 0x089B44E4
GT_FUNCTION(0x089B44E4u, func_089B44E4, Void, (Game &game, u32 self)) {
    Frame frame(game, 0xA0u);
    const u32 text = frame.at(0x4u);
    const u32 buffer = frame.at(0x8u);
    func_089B39DC(game, text, self);
    u32 rep = word(game, text);
    if (word(game, rep - 0xCu) != 0u) {
        const u32 slash = func_08BFD224(game, text, 0x2Fu, 0xFFFFFFFFu);
        if (slash != 0xFFFFFFFFu) {
            const u32 length = word(game, word(game, text) - 0xCu);
            if (length < slash) func_08B5AEDC(game, 0x08CA56E8u);
            func_08B8634C(game, text, slash, length - slash, 0u);
        }
        const u32 formatted = func_08B49634(game, word(game, 0x08D69524u));
        gt_libc_snprintf(game, buffer, 0x80u, 0x08CA56FCu, word(game, text), formatted);
        func_08B48A74(game, self + 0x120u, buffer, 0u, 0xFFFFFFFFu);
        rep = word(game, text);
    }
    const u32 header = rep - 0xCu;
    if (header != 0x08D74FD0u && static_cast<s32>(func_08B60804(game, rep - 4u, 0xFFFFFFFFu)) <= 0)
        func_08B8542C(game, header);
}

// 0x088FDD68: f0 = the byte-swapped word at +8 of func_088FD9AC's answer (wsbw).
GT_FUNCTION(0x089B45ECu, func_089B45EC, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_089BA59C(game, self);
    }
    func_089B44E4(game, self);
}

// Forwarders: func_089B47EC(this) -> func_08B855E0(this + 0x118); func_089B45EC(this):
// func_089BA59C(this), then func_089B44E4(this); func_089B39DC(this, x) -> this, after
// func_08B88F44(this, x + 0x118); func_088C4D20(this) -> func_088C4BA4(this, 0).
GT_FUNCTION(0x089B47ECu, func_089B47EC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08B855E0(game, a0 + 0x118u, a1);
}

GT_FUNCTION(0x089B47F4u, func_089B47F4, Word, (Game &game)) {
    return word(game, 0x08CF4BB8u);
}

GT_FUNCTION(0x089B4800u, func_089B4800, Word, (Game &game)) {
    return func_089B47F4(game);
}

GT_FUNCTION(0x089B4808u, func_089B4808, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4BB8u, answer);
    return result;
}

GT_FUNCTION(0x089B482Cu, func_089B482C, Word, (Game &game)) {
    put(game, 0x08CF4BB8u, 0u);
    return ((0x08CF4BB8u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B4838u, func_089B4838, Void, (Game &)) {
}

GT_FUNCTION(0x089B4840u, func_089B4840, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4BA4u, 0x08CA5748u, 0x240u, 0x089B4808u, 0x089B4FB8u, 0x089B482Cu);
    }
    return 0xFFFFu;
}

// Initialises the base, clears +0x234 and passes a {0, 0.5} pair to 0x08968ED8.
GT_FUNCTION(0x089B489Cu, func_089B489C, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    func_089E0288(game, self, a1);
    put(game, self + 0x234u, 0u);
    put_float(game, frame.at(0x4u), 0.5f);
    put(game, frame.at(0x0u), 0u);
    return func_08968ED8(game, self, frame.at(0x0u));
}

GT_FUNCTION(0x089B4A10u, func_089B4A10, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089B4A18u, func_089B4A18, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E118C(game, a0, a1);
}

GT_FUNCTION(0x089B4A20u, func_089B4A20, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

GT_FUNCTION(0x089B4A28u, func_089B4A28, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089E119C(game, a0, a1);
}

// func_089B4A84 with other constants:
GT_FUNCTION(0x089B4A30u, func_089B4A30, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    Frame frame(game, 0x10u);
    func_089E20D0(game, self);
    put(game, self, 0x08CCB198u);
    put(game, self + 0x38u, 0x08CCB3D4u);
    result = func_08A39198(game, self + 0x22Cu, 0x08CF6ED8u);
    put(game, self + 0x234u, 0u);
    put8(game, self + 0x230u, 0u);
    return result;
}

GT_FUNCTION(0x089B4A84u, func_089B4A84, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089E20D0(game, self);
    put(game, self, 0x08CCB198u);
    put(game, self + 0x38u, 0x08CCB3D4u);
    func_08A39198(game, self + 0x22Cu, 0x08CF6ED8u);
    put(game, self + 0x234u, 0u);
    put8(game, self + 0x230u, 0u);
}

GT_FUNCTION(0x089B4B84u, func_089B4B84, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_089E119C(game, self, 0x08CF6ED8u);
    }
    return func_089B4AD8(game, self, name);
}

GT_FUNCTION(0x089B4BC4u, func_089B4BC4, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_089E119C(game, self, 0x08CF6ED8u);
    }
    return func_089B4AD8(game, self, name);
}

GT_FUNCTION(0x089B4C70u, func_089B4C70, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 block = frame.at(0u);
    const u32 object = func_08A5BC20(game, 0x240u, 4u);
    func_089B4A84(game, object);
    put(game, block, object);
    return func_089E119C(game, out, block);
}

GT_FUNCTION(0x089B4CC0u, func_089B4CC0, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x240u, 0x4u);
    func_089B4A84(game, object);
    put(game, frame.at(0u), object);
    func_089E119C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B4D10u, func_089B4D10, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089B4CC0(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// ---- 0x089B4D50 ----
// Two vtable words (0x08CCB198 at +0 and, in the call's delay slot, 0x08CCB3D4 at +0x38); the holder at +0x22C is
// released, then 0x089E2430(this).
GT_FUNCTION(0x089B4D50u, func_089B4D50, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CCB198u);
    put(game, self + 0x38u, 0x08CCB3D4u);
    gt_core_holder_destroy(game, self + 0x22Cu);
    frame.close();
    return func_089E2430(game, self);
}

// ---- 0x089B4D94: vtable 0x08CCB198, +0x38 = 0x08CCB3D4; 0x08A5B9EC(this + 0x22C); tail 0x089E2430(this). ----
GT_FUNCTION(0x089B4D94u, func_089B4D94, Word, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self, 0x08CCB198u);
        put(game, self + 0x38u, 0x08CCB3D4u);
        gt_core_holder_destroy(game, self + 0x22Cu);
    }
    return func_089E2430(game, self);
}

// func_089B4DD8(this): vtables +0x0 = 0x08CCB198, +0x38 = 0x08CCB3D4, the holder +0x22C released (func_08A5B9EC),
// func_089E2430(this), then func_08A5BC54(this, 576, 4) (tail call).
GT_FUNCTION(0x089B4DD8u, func_089B4DD8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCB198u);
    put(game, self + 56u, 0x08CCB3D4u);
    {
        Frame frame(game, 0x10u);
        (void)gt_core_holder_destroy(game, self + 556u);
        (void)func_089E2430(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089B4FC4u, func_089B4FC4, Word, (Game &game)) {
    return word(game, 0x08CF4BD4u);
}

GT_FUNCTION(0x089B4FD0u, func_089B4FD0, Word, (Game &game)) {
    return func_089B4FC4(game);
}

GT_FUNCTION(0x089B4FD8u, func_089B4FD8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4BD4u, answer);
    return result;
}

GT_FUNCTION(0x089B4FFCu, func_089B4FFC, Word, (Game &game)) {
    put(game, 0x08CF4BD4u, 0u);
    return ((0x08CF4BD4u + 0x8000u) & 0xFFFF0000u);
}

// 0x089B5008 (a0 = this, a1 kept for the callee): 0x089FF16C(this, a1); then v0 = the vtable 0x08CCAE88 stored
// at +0, v1 = 0x08CCB068 stored at +0x38, and the word at +0x9C is cleared.
GT_FUNCTION(0x089B5008u, func_089B5008, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_089FF16C(game, self);
    put(game, self, 0x08CCAE88u);
    put(game, self + 0x38u, 0x08CCB068u);
    put(game, self + 0x9Cu, 0u);
    return 0x08CCAE88u;
}

GT_FUNCTION(0x089B5048u, func_089B5048, Void, (Game &game, u32 self)) {
    u32 kept_v1 = 0u;
    Frame frame(game, 0x10u);
    func_089FF16C(game, self);
    kept_v1 = 0x08CCB068u;
    put(game, self, 0x08CCAE88u);
    put(game, self + 0x38u, kept_v1);
    put(game, self + 0x9Cu, 0u);
}

// func_089B518C with other constants:
GT_FUNCTION(0x089B5098u, func_089B5098, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A10C54(game, a0);
    }
    {
        Frame frame(game, 0x10u);
        for (u32 child = word(game, a0 + 0x84u); child != 0u; child = word(game, child + 0x54u))
            call_slot(game, child, 0x1B8u, {child});
    }
}

GT_FUNCTION(0x089B50E4u, func_089B50E4, Word, (Game &game, u32 phase, u32 priority)) {
    static_cast<void>(game.rt);
    if (phase != 1u) {
        return 1u;
    }
    if (priority == 0xFFFFu) {
        return func_08A92114(game, 0x08CF4BC0u, 0x08CA5850u, 0xA0u, 0x089B4FD8u, 0x089B57D8u, 0x089B4FFCu);
    }
    return 0xFFFFu;
}

GT_FUNCTION(0x089B5140u, func_089B5140, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A109EC(game, a0);
    }
    {
        Frame frame(game, 0x10u);
        for (u32 child = word(game, a0 + 0x84u); child != 0u; child = word(game, child + 0x54u))
            call_slot(game, child, 0x1B4u, {child});
    }
}

GT_FUNCTION(0x089B518Cu, func_089B518C, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        (void)func_08A10A3C(game, a0);
    }
    {
        Frame frame(game, 0x10u);
        for (u32 child = word(game, a0 + 0x84u); child != 0u; child = word(game, child + 0x54u))
            call_slot(game, child, 0x1B0u, {child});
    }
}

GT_FUNCTION(0x089B51D8u, func_089B51D8, Word, (Game &game, u32 self)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    for (u32 object = word(game, self + 0x84u); object != 0u; object = word(game, object + 0x54u))
        call_pointer(game, word(game, word(game, object) + 0x1A0u), {object});
    answer = word(game, self + 0x94u); result = answer;
    put(game, self + 0x9Cu, answer);
    return result;
}

GT_FUNCTION(0x089B522Cu, func_089B522C, Void, (Game &game, u32 a0)) {
    {
        Frame frame(game, 0x10u);
        for (u32 child = word(game, a0 + 0x84u); child != 0u; child = word(game, child + 0x54u))
            call_slot(game, child, 0x19Cu, {child});
    }
    put(game, a0 + 0x9Cu, 0u);
}

// func_089B530C(this, x) -> 1 unless this is gated (+0x60 bit 18): then each child (+0x84, next +0x54) is
// asked (virtual +0x1AC(x), virtual +0x1B8 when it agrees); when all agreed and the retry count (+0x9C, of
// +0x94) has room, func_089B527C(this) and 0; 0 when one refused, 1 when out of retries.
GT_FUNCTION(0x089B530Cu, func_089B530C, Word, (Game &game, u32 self, u32 x)) {
    if ((word(game, self + 96u) & 0x40000u) == 0u) {
        return 1u;
    }
    Frame frame(game, 0x20u);
    bool all = true;
    for (u32 child = word(game, self + 132u); child != 0u; child = word(game, child + 84u)) {
        if (call_pointer(game, word(game, word(game, child) + 0x1ACu), {child, x}).v0 == 0u) all = false;
        else (void)call_slot(game, child, 0x1B8u, {child});
    }
    if (!all) {
        return 0u;
    }
    if (const u32 limit = word(game, self + 148u); limit != 0u) {
        const u32 tries = word(game, self + 156u) + 1u;
        put(game, self + 156u, tries);
        if (!(tries < limit)) {
            return 1u;
        }
    }
    (void)func_089B527C(game, self);
    return 0u;
}

GT_FUNCTION(0x089B54F8u, func_089B54F8, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC94(game, a0, a1);
}

GT_FUNCTION(0x089B5500u, func_089B5500, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC94(game, a0, a1);
}

GT_FUNCTION(0x089B5508u, func_089B5508, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC84(game, a0, a1);
}

GT_FUNCTION(0x089B5510u, func_089B5510, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089FFC84(game, a0, a1);
}

GT_FUNCTION(0x089B5518u, func_089B5518, Void, (Game &game, u32 out, u32 source)) {
    func_089FFC94(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089B544C(game, out, source);
}

GT_FUNCTION(0x089B5558u, func_089B5558, Word, (Game &game, u32 self, u32 name)) {
    {
        Frame frame(game, 0x10u);
        func_089FFC94(game, self, 0x08CF6ED8u);
    }
    return func_089B544C(game, self, name);
}

// Allocates 0xA0 bytes (4 aligned), passes the block to the second call and stores the first result at sp+0 for the third.
GT_FUNCTION(0x089B5598u, func_089B5598, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x20u);
    const u32 first = func_08A5BC20(game, 0xA0u, 4u);
    func_089B5048(game, first);
    put(game, frame.at(0u), first);
    return func_089FFC94(game, self, frame.at(0u));
}

GT_FUNCTION(0x089B55E8u, func_089B55E8, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0xA0u, 0x4u);
    func_089B5048(game, object);
    put(game, frame.at(0u), object);
    func_089FFC94(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B5638u, func_089B5638, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089B55E8(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Constructor step: installs both vtables, then jumps to the base step.
GT_FUNCTION(0x089B5678u, func_089B5678, Word, (Game &game, u32 self)) {
    put(game, self + 0x38u, 0x08CCB068u);
    put(game, self, 0x08CCAE88u);
    return func_089FFD5C(game, self);
}

GT_FUNCTION(0x089B5694u, func_089B5694, Word, (Game &game, u32 self)) {
    put(game, self + 56u, 0x08CCB068u);
    put(game, self, 0x08CCAE88u);
    return func_089FFD5C(game, self);
}

GT_FUNCTION(0x089B56B0u, func_089B56B0, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        put(game, self + 0x0u, 0x08CCAE88u);
        put(game, self + 0x38u, 0x08CCB068u);
        func_089FFD5C(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089B57E4u, func_089B57E4, Word, (Game &game)) {
    return word(game, 0x08CF4C00u);
}

GT_FUNCTION(0x089B57F0u, func_089B57F0, Word, (Game &game)) {
    return func_089B57E4(game);
}

GT_FUNCTION(0x089B57F8u, func_089B57F8, Word, (Game &game)) {
    u32 result = 0u;
    u32 answer = 0u;
    Frame frame(game, 0x10u);
    answer = func_08A9212C(game); result = answer;
    put(game, 0x08CF4C00u, answer);
    return result;
}

GT_FUNCTION(0x089B581Cu, func_089B581C, Word, (Game &game)) {
    put(game, 0x08CF4C00u, 0u);
    return ((0x08CF4C00u + 0x8000u) & 0xFFFF0000u);
}

GT_FUNCTION(0x089B5828u, func_089B5828, Word, (Game &game, u32 a0)) {
    return func_08B2080C(game, a0 + 312u);
}

// Per-frame update: advances the fade value, then animates and draws the marker rectangle.
GT_FUNCTION(0x089B5830u, func_089B5830, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x30u);
    func_08A00FA4(game, self, a1);
    if (u8_at(game, self + 0x158u) != 0u) {
        const u32 fader = word(game, self + 0x120u);
        if (fader != 0u) {
            float value = func_08967530(game, fader);
            if (value < 1.0f) {
                value = value + std::bit_cast<float>(0x3DCCCCCDu);
                if (1.0f <= value) value = 1.0f;
                func_08967538(game, word(game, self + 0x120u), value);
            }
        }
    }
    if (word(game, self + 0x124u) == 0u || u8_at(game, self + 0x158u) == 0u || u8_at(game, self + 0x159u) == 0u) {
        return;
    }
    const float target = float_at(game, self + 0x174u);
    const u32 motion = self + 0x168u;
    func_08B29034(game, motion, target, std::bit_cast<float>(0x3ECCCCCDu));
    const u32 fader = word(game, self + 0x120u);
    put_float(game, frame.at(0x0u), float_at(game, motion + 0x8u));
    func_08969D2C(game, fader, 0u, frame.at(0x0u), 0u, 0u);
    if (word(game, self + 0x128u) == 0u) {
        return;
    }
    func_0896A35C(game, word(game, self + 0x124u), frame.at(0x0u), frame.at(0x4u), frame.at(0x8u), frame.at(0xCu));
    const float bottom = float_at(game, frame.at(0xCu)) + 8.0f;
    const float left = float_at(game, frame.at(0x0u)) - 4.0f;
    const float top = float_at(game, frame.at(0x4u)) - 4.0f;
    const float right = float_at(game, frame.at(0x8u)) + 8.0f;
    const u32 marker = word(game, self + 0x128u);
    put_float(game, frame.at(0x1Cu), left);
    put_float(game, frame.at(0x18u), top);
    put_float(game, frame.at(0x14u), right);
    put_float(game, frame.at(0x10u), bottom);
    func_0896A9C4(game, marker, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u));
}

GT_FUNCTION(0x089B5994u, func_089B5994, Word, (Game &game, u32 self, u32 pointer, u32 argument_value)) {
    const u32 packed = word(game, pointer + 0x8u);
    const u32 adjustment = static_cast<u32>(static_cast<s32>(packed) >> 1);
    const u32 object = self + adjustment;
    u32 method = 0u;
    if ((packed & 1u) != 0u) {
        const u32 offset = word(game, pointer + 0x4u);
        const u32 slot = word(game, object) + offset;
        method = word(game, slot);
        low_word_before(game, slot);
    } else {
        method = word(game, pointer + 0x4u);
        low_word_before(game, adjustment);
    }
    return call_address(game, method, {object, argument_value, argument_value, self}).v0;
}

// Copy step: base part, then the block at +0x138 and the byte at +0x15A.
GT_FUNCTION(0x089B59D0u, func_089B59D0, Void, (Game &game, u32 self, u32 source)) {
    Frame frame(game, 0x10u);
    func_08A0D0CC(game, self, source);
    if (source == 0u) return;
    const u32 from = source + 0x138u;
    const u32 to = self + 0x138u;
    const u32 second = word(game, from + 0x4u);
    const u32 flag_b = u8_at(game, from + 0xDu);
    const u32 third = word(game, from + 0x8u);
    const u32 first = word(game, source + 0x138u);
    const u32 flag_a = u8_at(game, from + 0xCu);
    put8(game, to + 0xDu, static_cast<u8>(flag_b));
    put(game, to + 0x4u, second);
    put(game, to + 0x8u, third);
    put8(game, to + 0xCu, static_cast<u8>(flag_a));
    put(game, self + 0x138u, first);
    const u32 last = u8_at(game, source + 0x15Au);
    put8(game, self + 0x15Au, static_cast<u8>(last));
}

// 0x089B5B3C (a0 = an owner, a1 = a limit): counts down from (0x08A008BC of the list at +0x124) - 1 over the owner's chain
// (first node at +0xF8, next by 0x08965BCC), skipping nodes whose +0xE0 flags hold 0x1000, and answers the position of the
// first remaining node at a position <= a1 for which 0x089660E8 answers 0; -1 when none or when there is no owner.
GT_FUNCTION(0x089B5B3Cu, func_089B5B3C, Word, (Game &game, u32 self, s32 limit)) {
    Frame frame(game, 0x10u);
    s32 position = -1;
    if (word(game, self + 0x124u) != 0u) {
        position = static_cast<s32>(func_08A008BC(game, word(game, self + 0x124u))) - 1;
        u32 node = word(game, word(game, self + 0x124u) + 0xF8u);
        bool found = false;
        while (node != 0u) {
            if ((word(game, node + 0xE0u) & 0x1000u) == 0u) {
                if (!(limit < position) && func_089660E8(game, node) == 0u) {
                    found = true;
                    break;
                }
                --position;
            }
            node = func_08965BCC(game, node);
        }
        if (!found) position = -1;
    }
    return static_cast<u32>(position);
}

// 0x089B5D48 (a0 = the object, a1 = a limit): follows the object's chain from the word at +0x124 then +0xF4. For each object whose word
// +0xE0 lacks bit 0x1000 the count (from 0) is checked against the limit: at the limit it stops, otherwise it counts and calls
// 0x08968A38(object), whose non-zero result is the next object. Returns the last object (0 when the chain is empty).
GT_FUNCTION(0x089B5D48u, func_089B5D48, Word, (Game &game, u32 self, u32 limit)) {
    Frame frame(game, 0x10u);
    u32 object = 0u;
    const u32 head = word(game, self + 0x124u);
    if (head != 0u) object = word(game, head + 0xF4u);
    u32 count = 0u;
    while (object != 0u) {
        if ((word(game, object + 0xE0u) & 0x1000u) == 0u) {
            const bool at_limit = count == limit;
            ++count;
            if (at_limit) break;
        }
        object = func_08968A38(game, object);
    }
    return object;
}

GT_FUNCTION(0x089B5E10u, func_089B5E10, Word, (Game &game, u32 a0)) {
    return func_089B5D48(game, a0, word(game, a0 + 0x138u));
}

GT_FUNCTION(0x089B5E18u, func_089B5E18, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 slot = frame.at(0x0u);
    const u32 found = func_089B5E10(game, a1);
    u32 argument_value = 0x08CF6ED8u;
    if (found != 0u) {
        put(game, slot, found);
        argument_value = slot;
    }
    func_08969188(game, out, argument_value);
}

GT_FUNCTION(0x089B60F8u, func_089B60F8, Void, (Game &game, u32 out, u32 source)) {
    const u32 object = word(game, source);
    if (object == 0u) {
        gt_core_holder_reset(game, out, 0u);
        return;
    }
    const u32 type = func_089B57F0(game);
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

GT_FUNCTION(0x089B61A4u, func_089B61A4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A274C(game, a0, a1);
}

GT_FUNCTION(0x089B61ACu, func_089B61AC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A274C(game, a0, a1);
}

GT_FUNCTION(0x089B61B4u, func_089B61B4, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A275C(game, a0, a1);
}

GT_FUNCTION(0x089B61BCu, func_089B61BC, Word, (Game &game, u32 a0, u32 a1)) {
    return func_089A275C(game, a0, a1);
}

GT_FUNCTION(0x089B61C4u, func_089B61C4, Void, (Game &game, u32 out, u32 source)) {
    func_089A274C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089B60F8(game, out, source);
}

GT_FUNCTION(0x089B6204u, func_089B6204, Void, (Game &game, u32 out, u32 source)) {
    func_089A274C(game, out, 0x08CF6ED8u);  // a holder that holds nothing
    func_089B60F8(game, out, source);
}

// 0x089B67AC (size 0x180): func_089B6698, then func_089A274C(this, &block).
GT_FUNCTION(0x089B67ACu, func_089B67AC, Word, (Game &game, u32 container)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x180u, 4u);
    func_089B6698(game, object);
    put(game, frame.at(0u), object);
    return func_089A274C(game, container, frame.at(0u));
}

GT_FUNCTION(0x089B67FCu, func_089B67FC, Void, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 object = func_08A5BC20(game, 0x180u, 0x4u);
    func_089B6698(game, object);
    put(game, frame.at(0u), object);
    func_089A274C(game, out, frame.at(0u));
}

GT_FUNCTION(0x089B6B2Cu, func_089B6B2C, Word, (Game &game, u32 out)) {
    Frame frame(game, 0x20u);
    const u32 made = frame.at(0u);
    func_089B67FC(game, made);
    if (out != made) gt_core_holder_reset(game, out, word(game, made));
    return gt_core_holder_destroy(game, made);
}

// Int values (int_value_from): func_089B6B6C (+0x138 of func_089B6204's object).
GT_FUNCTION(0x089B6B6Cu, func_089B6B6C, Void, (Game &game, u32 out, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_089B6204(game, frame.at(0u), a1);
    const u32 object = word(game, frame.at(0u));
    if (object == 0u) (void)gt_core_null_object_check(game);
    (void)adhoc_new_integer_object(game, frame.at(4u), word(game, object + 312u));
    if (out != frame.at(4u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(4u)));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

// func_089B6BEC(out, _, mode, holder): the flag byte +0x15A of the object func_089B6204 gives — read as an
// int value (mode 0) or set from the held object's virtual +0x3C (mode 1).
GT_FUNCTION(0x089B6BECu, func_089B6BEC, Void, (Game &game, u32 out, u32 a1, u32 mode, u32 holder)) {
    Frame frame(game, 0x20u);
    if (mode == 0u) {
        (void)func_089B6204(game, frame.at(4u), a1);
        const u32 object = word(game, frame.at(4u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        (void)adhoc_new_integer_object(game, frame.at(8u), u8_at(game, object + 346u) != 0u ? 1u : 0u);
        if (out != frame.at(8u)) (void)gt_core_holder_reset(game, out, word(game, frame.at(8u)));
        (void)gt_core_holder_destroy(game, frame.at(8u));
        gt_core_holder_destroy(game, frame.at(4u));
    } else if (mode == 1u) {
        (void)func_089B6204(game, frame.at(0u), a1);
        const u32 object = word(game, frame.at(0u));
        if (object == 0u) (void)gt_core_null_object_check(game);
        const u32 source = word(game, holder);
        if (source == 0u) (void)gt_core_null_object_check(game);
        const u32 value = call_pointer(game, word(game, word(game, source) + 0x3Cu), {source}).v0;
        put8(game, object + 346u, value != 0u ? 1u : 0u);
        gt_core_holder_destroy(game, frame.at(0u));
    }
}

// func_089B6FB0(this, x): resets the selection values +0x12C..+0x134 to null, func_089AB114(x, 0), clears
// +0x158 / +0x159 and +0x120..+0x128, then the focus style 0x08CA59BC (func_08A69B3C / func_08A7BFD0 into a
// local) goes to the virtual +0x234 when set, and func_08A02244(this, x).
GT_FUNCTION(0x089B6FB0u, func_089B6FB0, Void, (Game &game, u32 self, u32 x)) {
    constexpr u32 kNullValue = 0x08CF6ED8u;
    Frame frame(game, 0x50u);
    for (const auto [member, slot] : {std::pair{300u, 12u}, std::pair{304u, 8u}, std::pair{308u, 4u}}) {
        (void)func_08A76AAC(game, frame.at(slot), kNullValue);
        if (self + member != frame.at(slot)) (void)gt_core_holder_reset(game, self + member, word(game, frame.at(slot)));
        (void)gt_core_holder_destroy(game, frame.at(slot));
    }
    (void)func_089AB114(game, x, 0u);
    put8(game, self + 345u, 0u);
    put8(game, self + 344u, 0u);
    for (const u32 at : {288u, 292u, 296u}) put(game, self + at, 0u);
    (void)func_08969160(game, frame.at(16u));
    (void)func_08A69B3C(game, frame.at(0u), 0x08CA59BCu);
    (void)func_08A7BFD0(game, self, frame.at(16u), frame.at(0u));
    (void)func_08A69D68(game, frame.at(0u));
    if (const u32 style = word(game, frame.at(16u)); style != 0u)
        (void)call_slot(game, self, 564u, {self, x, style});
    (void)func_08A02244(game, self, x);
    gt_core_holder_destroy(game, frame.at(16u));
}

// 0x089B7178 (a0 = this): the vtable word at +0, its second vtable word at +0x38, the three members +0x134, +0x130
// and +0x12C destroyed, then the base destructor in a tail call.
GT_FUNCTION(0x089B7178u, func_089B7178, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    put(game, self, 0x08CCAC10u);
    put(game, self + 0x38u, 0x08CCAE6Cu);
    gt_core_holder_destroy(game, self + 0x134u);
    gt_core_holder_destroy(game, self + 0x130u);
    gt_core_holder_destroy(game, self + 0x12Cu);
    frame.close();
    return func_089A29E4(game, self);
}

GT_FUNCTION(0x089B71CCu, func_089B71CC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCAC10u);
    put(game, self + 0x38u, 0x08CCAE6Cu);
    {
        Frame frame(game, 0x10u);
        for (const u32 member : {0x134u, 0x130u, 0x12Cu}) (void)gt_core_holder_destroy(game, self + member);
        func_089A29E4(game, self);
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x089B72E4u, func_089B72E4, Void, (Game &game)) {
    const u32 argument_value = word(game, 0x08D76CECu + 0x8u);
    func_08BE9B60(game, 0x08D76CECu, argument_value);
}

GT_FUNCTION(0x089B7334u, func_089B7334, Word, (Game &game)) {
    Frame frame(game, 0x10u);
    const u32 list = func_08BFE51C(game);
    func_08BE9B60(game, list, word(game, list + 8u));
    put(game, list + 0x10u, list + 4u);
    put(game, list + 0x14u, 0u);
    put(game, list + 0xCu, list + 4u);
    put(game, list + 8u, 0u);
    return list + 4u;
}

// Places an object (a0) and its followers from the track position, clamping the height between two limits.
GT_FUNCTION(0x089B7574u, func_089B7574, Void, (Game &game, u32 self, u32 view)) {
    Frame frame(game, 0x80u);
    func_08A36C3C(game, frame.at(8u));
    const u32 name = word(game, frame.at(8u));
    if (name == 0u) gt_core_null_object_check(game);
    func_08A34DA8(game, name, 0x08CA5918u);
    gt_core_holder_destroy(game, frame.at(8u));

    if ((word(game, self + 0x60u) & 4u) != 0u && word(game, self + 0x12Cu) != 0u) {
        func_08A76AA0(game, frame.at(0xCu));
        func_08A76AA0(game, frame.at(0x10u));
        put(game, frame.at(0u), view);
        func_08A76AAC(game, frame.at(4u), frame.at(0u));
        gt_core_holder_reset(game, frame.at(0x10u), word(game, frame.at(4u)));
        gt_core_holder_destroy(game, frame.at(4u));
        const u32 listener = word(game, self + 0x12Cu);
        if (listener == 0u) gt_core_null_object_check(game);
        const u32 methods = word(game, listener);
        call_pointer(game, word(game, methods + 0xCCu), {listener, frame.at(0xCu), 1u, frame.at(0x10u)});
        gt_core_holder_destroy(game, frame.at(0x10u));
        gt_core_holder_destroy(game, frame.at(0xCu));
    }

    func_0896A35C(game, self, 0u, 0u, frame.at(0x18u), 0u);
    const float old_height = float_at(game, frame.at(0x18u));
    const float height = func_089B7378(game, self);
    const u32 first_follower = word(game, self + 0x124u);
    put_float(game, self + 0x154u, height);
    put_float(game, frame.at(0x18u), height);
    put_float(game, frame.at(0x14u), old_height);
    func_0896A9C4(game, first_follower, 0u, 0u, frame.at(0x14u), frame.at(0x18u));
    func_0896A4E0(game, word(game, self + 0x124u));
    put_float(game, frame.at(0x14u), old_height);
    func_0896A9C4(game, word(game, self + 0x120u), 0u, 0u, frame.at(0x14u), 0u);

    const u32 target = func_089B5E10(game, self);
    if (target != 0u) {
        const u32 course = func_089BD4DC(game, self);
        func_08969B98(game, course, frame.at(0x24u), frame.at(0x28u), frame.at(0x2Cu), frame.at(0x30u));
        const float range = float_at(game, frame.at(0x30u));
        const float base = float_at(game, frame.at(0x28u));
        const float upper = (base + range) + range / -20.0f;
        const float lower = range / 20.0f + base;
        put_float(game, self + 0x164u, upper);
        put_float(game, self + 0x160u, lower);
        func_0896A35C(game, target, 0u, frame.at(0x38u), 0u, 0u);
        const float negated = -float_at(game, frame.at(0x38u));
        const u32 follower = word(game, self + 0x120u);
        put_float(game, frame.at(0x38u), negated);
        func_0896A9C4(game, follower, 0u, frame.at(0x38u), 0u, 0u);
        func_08969B98(game, word(game, self + 0x120u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u));

        float span = float_at(game, frame.at(0x30u));
        const float current = float_at(game, self + 0x154u);
        span = span + hot::psp_mul(span / 20.0f, -2.0f);
        if (span < current) {
            const float level = float_at(game, frame.at(0x18u));
            put(game, self + 0x16Cu, 0u);
            put_float(game, self + 0x170u, level);
            put_float(game, self + 0x174u, level);
            put8(game, self + 0x159u, 1u);
            put(game, self + 0x168u, 0u);
        } else {
            const float minimum = float_at(game, self + 0x160u);
            float level = float_at(game, frame.at(0x18u));
            const float top = current + level;
            if (level < minimum) {
                level = minimum;
                put_float(game, frame.at(0x18u), minimum);
            } else {
                const float maximum = float_at(game, self + 0x164u);
                if (maximum < top) {
                    level = level - (top - maximum);
                    put_float(game, frame.at(0x18u), level);
                }
            }
            const u32 camera = word(game, self + 0x120u);
            put_float(game, frame.at(0x34u), float_at(game, frame.at(0x14u)));
            put_float(game, frame.at(0x38u), level);
            func_08969D2C(game, camera, frame.at(0x34u), frame.at(0x38u), 0u, 0u);
        }

        if (word(game, self + 0x128u) != 0u) {
            func_0896A35C(game, word(game, self + 0x124u), frame.at(0x14u), frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u));
            const float angle = float_at(game, frame.at(0x1Cu));
            const u32 marker = word(game, self + 0x128u);
            GuestResult value = call_address(game, 0x08B70F28u, {}, {angle});
            value = call_address(game, 0x08B71328u, {value.v0, value.v1, 0u, 0x40200000u});
            value = call_address(game, 0x08B712B0u, {value.v0, value.v1, 0u, 0x403C0000u});
            const float converted = func_08B71EC8(game, value.v0, value.v1);
            const float shifted = float_at(game, frame.at(0x20u)) + 8.0f;
            put_float(game, frame.at(0x38u), converted);
            put_float(game, frame.at(0x34u), shifted);
            put(game, frame.at(0x40u), 0u);
            put(game, frame.at(0x3Cu), 0u);
            func_0896A9C4(game, marker, frame.at(0x40u), frame.at(0x3Cu), frame.at(0x38u), frame.at(0x34u));
        }
    }

    const u32 stamp = word(game, self + 0x138u);
    const u32 camera = word(game, self + 0x120u);
    put8(game, self + 0x158u, 1u);
    put(game, self + 0x15Cu, stamp);
    func_08967538(game, camera, 0.0f);
    func_089AB114(game, view, word(game, self + 0x120u));
    func_089C4558(game, 1u);
    func_089B601C(game, self, view);
}

GT_FUNCTION(0x089B796Cu, func_089B796C, Void, (Game &game, u32 a0, u32 a1)) {
    u32 answer = 0u;
    answer = u8_at(game, a0 + 0x158u);
    if (answer != 0u) return;
    func_089B7574(game, a0, a1);
}

// Takes a handle for (object, value) from 0x089B5E10 (zero ends it). With byte +0x15A of the object set,
// builds and configures a child item, hands it to the object's virtuals +0x234/+0x230, releases temporaries
// and ends with 0x089B5C4C(object, handle).
GT_FUNCTION(0x089B7A08u, func_089B7A08, Void, (Game &game, u32 object, u32 value)) {
    VisibleRegisters visible(game);
    Frame frame(game, 0x50u);
    const Saved saved(game, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u},
                                    {21u, 0x34u}, {22u, 0x38u}, {23u, 0x3Cu}, {30u, 0x40u}, {31u, 0x44u}});
    visible.set(3u, object);
    visible.set(6u, value);
    const u32 handle = func_089B5E10(game, object);
    visible.set(4u, handle);
    if (handle == 0u) return;

    if (u8_at(game, object + 0x15Au) != 0u) {
        const u32 text = frame.at(4u), item = frame.at(8u), name = frame.at(0xCu);
        const u32 holder = frame.at(0x10u), child_slot = frame.at(0x14u);
        visible.set(7u, holder);
        visible.set(1u, name);
        visible.set(5u, 0x08CA0000u);
        func_08969160(game, holder);
        func_08A69B3C(game, name, 0x08CA59BCu);
        func_08A7BFD0(game, object, holder, name);
        visible.set(0u, item);
        func_08A69D68(game, name);
        visible.set(8u, child_slot);
        func_08A77444(game, item, handle);
        func_08969244(game, child_slot, item);
        gt_core_holder_destroy(game, item);

        const u32 labelled = word(game, child_slot);
        visible.set(2u, labelled);
        if (labelled == 0u) gt_core_null_object_check(game);
        const u32 label_table = word(game, labelled);
        const u32 set_text = word(game, label_table + 0x108u);
        visible.set(0u, text);
        visible.set(1u, set_text);
        low_word_before(game, label_table);
        func_08B85EB8(game, text, 0x08CA59BCu, frame.at(1u));
        call_address(game, set_text, {labelled, text});

        const u32 characters = word(game, text);
        const u32 block = characters - 0xCu;
        visible.set(0u, block);
        low_word_before(game, 0x08D74FD0u);
        if (block != 0x08D74FD0u) {
            if (signed_of(func_08B60804(game, characters - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, block);
        }

        auto child_of_slot = [&]() -> u32 {
            const u32 child = word(game, child_slot);
            visible.set(0u, child);
            if (child == 0u) gt_core_null_object_check(game);
            return child;
        };

        u32 child = child_of_slot();
        put(game, frame.at(0x1Cu), 0u);
        put(game, frame.at(0x18u), 0u);
        func_0896A9C4(game, child, frame.at(0x1Cu), frame.at(0x18u), 0u, 0u);
        child = child_of_slot();
        func_089687D8(game, child, 0u);
        child = child_of_slot();
        const u32 flags = with_bit_field(word(game, child + 0xE0u), 0u, 17u, 1u);
        put(game, child + 0xE0u, flags);
        low_word_before(game, flags);
        child = child_of_slot();
        func_0896A824(game, child, 1u);
        child = child_of_slot();
        func_089663BC(game, child, 1u);

        const u32 pending = word(game, holder);
        if (pending != 0u) call_virtual(game, object, 0x234u, {object, value, pending});
        call_slot(game, object, 0x230u, {object, value, word(game, child_slot), word(game, object + 0x120u)});
        func_089B6344(game, word(game, child_slot));
        gt_core_holder_destroy(game, child_slot);
        gt_core_holder_destroy(game, holder);
    }
    func_089B5C4C(game, object, handle);
}

} // namespace gt::game
