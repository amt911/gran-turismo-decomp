// Functions from 08C30000 on, in address order.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

// The same list destruction as 0x08BE9B60, with 0x18-byte nodes, recursing on itself (asm: jal 0x08C301B0).
GT_FUNCTION(0x08C301B0u, func_08C301B0, Void, (Game &game, u32 owner, u32 node)) {
    Frame frame(game, 0x30u);
    if (node != 0u) {
        do {
            func_08C301B0(game, owner, word(game, node + 0xCu));
            const u32 data = word(game, node + 0x10u);
            const u32 next = word(game, node + 8u);
            const u32 representation = data - 0xCu;
            if (representation != 0x08D74FD0u) {
                const s32 remaining = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
                if (remaining <= 0) func_08B8542C(game, representation);
            }
            func_08A5BC54(game, node);
            node = next;
        } while (node != 0u);
    }
}

GT_FUNCTION(0x08C30258u, func_08C30258, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD48E0u);
    return func_08A9E848(game, self);
}

GT_FUNCTION(0x08C30268u, func_08C30268, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD48E0u);
    {
        Frame frame(game, 0x10u);
        func_08A9E848(game, self);
    }
    func_08B64654(game, self);
}

// Divides the signed word at a0 by a1 in steps of 4*a1, 2*a1 and a1 (signed compares, as the asm): the quotient
// (0-11) is returned in v0 and the remainder is stored back at a0.
GT_FUNCTION(0x08C303C4u, func_08C303C4, Word, (Game &game, u32 cell, u32 divisor)) {
    const u32 four = divisor << 2, two = divisor << 1;
    u32 remainder = word(game, cell);
    u32 quotient = 0u;
    if (static_cast<s32>(remainder) >= static_cast<s32>(four)) {
        remainder -= four;
        quotient = 4u;
        if (static_cast<s32>(remainder) >= static_cast<s32>(four)) {
            remainder -= four;
            quotient = 8u;
        }
    }
    if (static_cast<s32>(remainder) >= static_cast<s32>(two)) {
        remainder -= two;
        quotient += 2u;
    }
    if (static_cast<s32>(remainder) >= static_cast<s32>(divisor)) {
        remainder -= divisor;
        quotient += 1u;
    }
    put(game, cell, remainder);
    return quotient;
}

GT_FUNCTION(0x08C30428u, func_08C30428, Word, (Game &)) {
    return 0x08C8FBD8u;
}

GT_FUNCTION(0x08C30434u, func_08C30434, Word, (Game &)) {
    return 20u;
}

GT_FUNCTION(0x08C3043Cu, func_08C3043C, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AB4A44(game);
    return value;
}

GT_FUNCTION(0x08C30458u, func_08C30458, Word, (Game &)) {
    return 0x08C8FBD8u;
}

GT_FUNCTION(0x08C30464u, func_08C30464, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C3046Cu, func_08C3046C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C30474u, func_08C30474, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AB3D48(game);
    return value;
}

GT_FUNCTION(0x08C30490u, func_08C30490, Word, (Game &)) {
    return 0x08C8FBD8u;
}

GT_FUNCTION(0x08C3049Cu, func_08C3049C, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C304A4u, func_08C304A4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C304ACu, func_08C304AC, Word, (Game &game)) {
    return word(game, 0x08CDF800u);
}

GT_FUNCTION(0x08C304B8u, func_08C304B8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AAC464(game);
    return value;
}

GT_FUNCTION(0x08C304D4u, func_08C304D4, Word, (Game &)) {
    return 0x08C8FBD8u;
}

GT_FUNCTION(0x08C304E0u, func_08C304E0, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C304E8u, func_08C304E8, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C304F0u, func_08C304F0, Word, (Game &game)) {
    return word(game, 0x08CDF7ECu);
}

GT_FUNCTION(0x08C304FCu, func_08C304FC, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AABF9C(game);
    return value;
}

GT_FUNCTION(0x08C30518u, func_08C30518, Word, (Game &)) {
    return 0x08C8FBD8u;
}

GT_FUNCTION(0x08C30524u, func_08C30524, Word, (Game &)) {
    return 56u;
}

GT_FUNCTION(0x08C3052Cu, func_08C3052C, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C30534u, func_08C30534, Word, (Game &game)) {
    return word(game, 0x08CDF7E8u);
}

GT_FUNCTION(0x08C30540u, func_08C30540, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AABAD4(game);
    return value;
}

GT_FUNCTION(0x08C3055Cu, func_08C3055C, Void, (Game &game, u32 out, u32 x, u32 y)) {
    Frame frame(game, 0x30u);
    (void)func_08A983E8(game, frame.at(0u), y);
    (void)func_08C2C9C0(game, frame.at(4u), frame.at(0u));
    (void)func_08A744F0(game, frame.at(8u), x, frame.at(4u));
    (void)func_08A7C5C8(game, out, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(8u));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C305ECu, func_08C305EC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x20u);
    (void)func_08A6C358(game, frame.at(0u), a1);
    (void)func_08A76ABC(game, self, frame.at(0u));
    gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C3062Cu, func_08C3062C, Void, (Game &game, u32 target, u32 a1, u32 argument)) {
    Frame frame(game, 0x30u);
    (void)func_08A69B3C(game, frame.at(8u), a1);
    (void)func_08A6C358(game, frame.at(0u), argument);
    (void)func_08C305EC(game, frame.at(4u), frame.at(0u));
    (void)func_08A744F0(game, frame.at(0xCu), frame.at(8u), frame.at(4u));
    (void)func_08A7C5C8(game, target, frame.at(0xCu));
    (void)gt_core_holder_destroy(game, frame.at(0xCu));
    (void)gt_core_holder_destroy(game, frame.at(4u));
    (void)gt_core_holder_destroy(game, frame.at(0u));
    func_08A69D68(game, frame.at(8u));
}

GT_FUNCTION(0x08C3070Cu, func_08C3070C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CB7440u);
    return func_08A7D4E4(game, self);
}

GT_FUNCTION(0x08C3071Cu, func_08C3071C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CB7440u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C30758u, func_08C30758, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CB7440u);
    return func_08A7D4E4(game, self);
}

GT_FUNCTION(0x08C30768u, func_08C30768, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CB7440u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A7D4E4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08C307A4u, func_08C307A4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CB7440u);
    return func_08A7D4E4(game, self);
}

GT_FUNCTION(0x08C307B4u, func_08C307B4, Word, (Game &)) {
    return 0x08C8FC1Cu;
}

GT_FUNCTION(0x08C307C0u, func_08C307C0, Word, (Game &)) {
    return 24u;
}

// func_08BE4C90 with other constants:
GT_FUNCTION(0x08C307C8u, func_08C307C8, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 method = word(game, a0 + 0x14u);
    return call_address(game, method, {a1, 0u, 0u}).v0;
}

GT_FUNCTION(0x08C307DCu, func_08C307DC, Void, (Game &game, u32 target, u32 a1, u32 extra)) {
    Frame frame(game, 0x30u);
    func_08A69B3C(game, frame.at(8u), a1);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    func_08A725A0(game, object, frame.at(8u));
    put(game, object, 0x08CD4FD0u);
    put(game, object + 0x14u, extra);
    func_08A69D68(game, frame.at(8u));
    put(game, frame.at(0u), object);
    func_08A5D414(game, frame.at(4u), frame.at(0u));
    func_08A7C5C8(game, target, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08C30888u, func_08C30888, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4FD0u);
    return func_08A72654(game, self);
}

GT_FUNCTION(0x08C30898u, func_08C30898, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4FD0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A72654u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08C30980(first, last, from*, to*): every byte of [first, last) equal to the signed byte *from becomes *to; v0 = the last byte read for the
// comparison (*from) or, after a replacement, *to (unchanged for an empty range).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a byte equal to *from (the replacement).
GT_FUNCTION(0x08C30980u, func_08C30980, Void, (Game &game, u32 a0, u32 last, u32 from, u32 to)) {
    u32 answer = 0u;
    for (u32 p = a0; p != last; ++p) {
        const auto current = s8_at(game, p);
        const auto wanted = s8_at(game, from);
        if (current == wanted) {
            answer = u8_at(game, to);
            put8(game, p, static_cast<u8>(answer));
        }
    }
}

// func_08C309B4(this, a, b, c) (13 instructions): *this = func_08C308D4(a, b, c); v0 = the result.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): none (straight line).
GT_FUNCTION(0x08C309B4u, func_08C309B4, Void, (Game &game, u32 self, u32 a1, u32 a2, u32)) {
    Frame frame(game, 0x10u);
    const u32 result = func_08C308D4(game, a1, a2);
    put(game, self, result);
}

GT_FUNCTION(0x08C30CB4u, func_08C30CB4, Word, (Game &)) {
    return 0x08C8FC28u;
}

GT_FUNCTION(0x08C30CC0u, func_08C30CC0, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C30CC8u, func_08C30CC8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AB2AA4(game);
    return value;
}

GT_FUNCTION(0x08C30CE4u, func_08C30CE4, Word, (Game &)) {
    return 0x08C8FC28u;
}

GT_FUNCTION(0x08C30CF0u, func_08C30CF0, Word, (Game &)) {
    return 40u;
}

GT_FUNCTION(0x08C30CF8u, func_08C30CF8, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AB5E50(game);
    return value;
}

GT_FUNCTION(0x08C30D14u, func_08C30D14, Word, (Game &)) {
    return 0x08C8FC28u;
}

GT_FUNCTION(0x08C30D20u, func_08C30D20, Word, (Game &)) {
    return 32u;
}

GT_FUNCTION(0x08C30D28u, func_08C30D28, Word, (Game &game, u32 a0)) {
    const u32 value = word(game, a0 + 0xCu);
    if (value == 0u) return func_08AB5454(game);
    return value;
}

GT_FUNCTION(0x08C30E74u, func_08C30E74, Void, (Game &game, u32 a0, u32 a1, u32 a2)) {
    Frame frame(game, 0x10u);
    {
        u32 source = a0;
        const u32 last = a1;
        u32 dest = a2;
        if (source != last) {
            do {
                const u32 element = source;
                source += 4u;
                if (dest != 0u) func_08B88F44(game, dest, element);
                dest += 4u;
            } while (source != last);
        }
    }
}

GT_FUNCTION(0x08C312A4u, func_08C312A4, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5388u);
    return 0x08CD5388u;
}

GT_FUNCTION(0x08C312B4u, func_08C312B4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5388u);
    func_08B64654(game, self);
}

GT_FUNCTION(0x08C312C4u, func_08C312C4, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08C312CCu, func_08C312CC, Void, (Game &)) {
}

GT_FUNCTION(0x08C312D4u, func_08C312D4, Void, (Game &)) {
}

GT_FUNCTION(0x08C312DCu, func_08C312DC, Void, (Game &)) {
}

GT_FUNCTION(0x08C312E4u, func_08C312E4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1BE4(game, a0, a1);
}

GT_FUNCTION(0x08C312ECu, func_08C312EC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1EE4(game, a0, a1);
}

GT_FUNCTION(0x08C312F4u, func_08C312F4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA18F0(game, a0, a1 & 0xFFu);
}

GT_FUNCTION(0x08C312FCu, func_08C312FC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA191C(game, a0, a1);
}

GT_FUNCTION(0x08C3130Cu, func_08C3130C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1988(game, a0, a1);
}

GT_FUNCTION(0x08C31314u, func_08C31314, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA199C(game, a0, a1 & 0xFFu);
}

GT_FUNCTION(0x08C31324u, func_08C31324, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1A28(game, a0, a1);
}

GT_FUNCTION(0x08C3132Cu, func_08C3132C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1A8C(game, a0, a1 & 0xFFFFu);
}

GT_FUNCTION(0x08C31334u, func_08C31334, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1AD8(game, a0, a1);
}

GT_FUNCTION(0x08C3133Cu, func_08C3133C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1B3C(game, a0, a1);
}

GT_FUNCTION(0x08C31344u, func_08C31344, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1B84(game, a0, a1);
}

GT_FUNCTION(0x08C3134Cu, func_08C3134C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1C2C(game, a0, a1);
}

// func_08C3134C(a0, &local) and the local's word.
GT_FUNCTION(0x08C31354u, func_08C31354, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    func_08C3134C(game, a0, frame.at(0u));
    return word(game, frame.at(0u));
}

GT_FUNCTION(0x08C31374u, func_08C31374, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08AA1C8C(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08C3137Cu, func_08C3137C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1CF8(game, a0, a1);
}

GT_FUNCTION(0x08C31384u, func_08C31384, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08AA1D7C(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08C3138Cu, func_08C3138C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1DE8(game, a0, a1);
}

GT_FUNCTION(0x08C31394u, func_08C31394, Void, (Game &game, u32 a0, float f0)) {
    func_08AA1E6C(game, a0, f0);
}

GT_FUNCTION(0x08C3139Cu, func_08C3139C, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1E74(game, a0, a1);
}

GT_FUNCTION(0x08C313A4u, func_08C313A4, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    func_08AA1EA4(game, a0, a1, a2, a3);
}

GT_FUNCTION(0x08C313ACu, func_08C313AC, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1EAC(game, a0, a1);
}

GT_FUNCTION(0x08C313B4u, func_08C313B4, Void, (Game &game, u32 a0, u32 a1)) {
    func_08AA1F40(game, a0, a1);
}

GT_FUNCTION(0x08C313BCu, func_08C313BC, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C313C4u, func_08C313C4, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C313CCu, func_08C313CC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08C313D4u, func_08C313D4, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C313DCu, func_08C313DC, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C313E4u, func_08C313E4, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C313ECu, func_08C313EC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08C313F4u, func_08C313F4, Word, (Game &)) {
    return 8u;
}

GT_FUNCTION(0x08C313FCu, func_08C313FC, Word, (Game &)) {
    return 4u;
}

GT_FUNCTION(0x08C31404u, func_08C31404, Word, (Game &)) {
    return 2u;
}

GT_FUNCTION(0x08C3140Cu, func_08C3140C, Word, (Game &)) {
    return 1u;
}

GT_FUNCTION(0x08C31414u, func_08C31414, DoubleWord, (Game &game, u32 a0)) {
    return func_08AA2854(game, a0);
}

GT_FUNCTION(0x08C3141Cu, func_08C3141C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AA2CD0(game, self, a1, a2, a3);
}

GT_FUNCTION(0x08C31444u, func_08C31444, DoubleWord, (Game &game, u32 a0)) {
    return func_08AA28DC(game, a0);
}

GT_FUNCTION(0x08C3144Cu, func_08C3144C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AA2C50(game, self, a1, a2, a3);
}

GT_FUNCTION(0x08C31474u, func_08C31474, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08AA2964(game, a0);
}

GT_FUNCTION(0x08C31490u, func_08C31490, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = a1 & 0xFFFFu;
        const u32 self = a0;
        func_08AA2BCC(game, self, value);
    }
}

// 0x08B1A06C: 0x08B1A02C(word(a0)).
// 0x08B779F0: 0x08C7A838(a0).
// 0x08B77AAC: 0x08C7AB10(a0).
// 0x08B77AC8: 0x08C7AB00(a0).
// 0x08C314BC: 0x08AA29A8(a0).
GT_FUNCTION(0x08C314BCu, func_08C314BC, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    return func_08AA29A8(game, self);
}

GT_FUNCTION(0x08C314D8u, func_08C314D8, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = a1 & 0xFFu;
        const u32 self = a0;
        func_08AA2B88(game, self, value);
    }
}

GT_FUNCTION(0x08C31504u, func_08C31504, DoubleWord, (Game &game, u32 a0)) {
    return func_08AA29EC(game, a0);
}

GT_FUNCTION(0x08C3150Cu, func_08C3150C, Void, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AA1FE8(game, self, a1, a2, a3);
}

GT_FUNCTION(0x08C31534u, func_08C31534, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08AA2A74(game, a0);
}

GT_FUNCTION(0x08C31550u, func_08C31550, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
        const u32 self = a0;
        func_08AA2028(game, self, value);
    }
}

GT_FUNCTION(0x08C3157Cu, func_08C3157C, Word, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    return func_08AA2AB8(game, a0);
}

GT_FUNCTION(0x08C31598u, func_08C31598, Void, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
        const u32 self = a0;
        func_08AA206C(game, self, value);
    }
}

// 0x08B114A4: the first call takes a0, the tail call a1.
// 0x08B120E0: call on this, tail call on this + 0x4D8.
// 0x08AC2F90: when a0 + 4 holds an object, jump to its virtual (slot 0x34) with (a0 + 0, that object); v0 = 0 when it is null.
// 0x08ACCD34: stores a2 at 0x08D00408, then a tail call with (a1->+0xB4, a1->+0xBC, a1->+0xD0, 0x08D00408, the old a3).
// 0x08AD08D8: two calls, v0 = 0.
GT_FUNCTION(0x08C317CCu, func_08C317CC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA8F88(game, self, a1);
}

GT_FUNCTION(0x08C317F4u, func_08C317F4, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AA8FD0(game, self, a1, a2, a3);
    return self;
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C31850u, func_08C31850, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08AA9028(game, self, a1);
    }
}

GT_FUNCTION(0x08C31878u, func_08C31878, Word, (Game &game, u32 self, float f0)) {
    Frame frame(game, 0x10u);
    func_08AA9070(game, self, f0);
    return self;
}

GT_FUNCTION(0x08C318D0u, func_08C318D0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA90B8(game, self, a1);
}

GT_FUNCTION(0x08C318F8u, func_08C318F8, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AA9100(game, self, a1, a2, a3);
    return self;
}

GT_FUNCTION(0x08C31954u, func_08C31954, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA9158(game, self, a1);
}

GT_FUNCTION(0x08C3197Cu, func_08C3197C, Word, (Game &game, u32 self, u32 a1, u32 a2, u32 a3)) {
    Frame frame(game, 0x10u);
    func_08AA91A0(game, self, a1, a2, a3);
    return self;
}

// 0x08C0C3C4 / 0x08C31850 / 0x08C319D8 / 0x08C32AD4 / 0x08C33F1C: one call on this, v0 = this.
GT_FUNCTION(0x08C319D8u, func_08C319D8, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08AA91F8(game, self, a1);
    }
}

// func_08C31A00(o) -> o: func_08AA9240(o).
GT_FUNCTION(0x08C31A00u, func_08C31A00, Word, (Game &game, u32 o, u32 a1)) {
    Frame frame(game, 0x10u);
    (void)func_08AA9240(game, o, a1);
    return o;
}

// func_XXXXXXXX (convert, then tail): see convert_tail.
GT_FUNCTION(0x08C31A28u, func_08C31A28, Word, (Game &game, u32, u32 a, u32 a2)) {
    u32 converted;
    {
        Frame frame(game, 0x10u);
        converted = func_08BF3BF8(game, a2);
    }
    return func_08C31A00(game, a, converted);
}

GT_FUNCTION(0x08C31A58u, func_08C31A58, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA9288(game, self, a1);
}

GT_FUNCTION(0x08C31A80u, func_08C31A80, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA92D0(game, self, a1);
    return self;
}

// func_08C31AA8(_, a, c): func_08C31A80(a, func_08BE9068(c)) (tail call).
GT_FUNCTION(0x08C31AA8u, func_08C31AA8, Word, (Game &game, u32, u32 a, u32 a2)) {
    u32 converted;
    { Frame frame(game, 0x10u); converted = func_08BE9068(game, a2); }
    return func_08C31A80(game, a, converted);
}

GT_FUNCTION(0x08C31AD8u, func_08C31AD8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA9318(game, self, a1);
}

GT_FUNCTION(0x08C31B00u, func_08C31B00, Word, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA9360(game, self, a1 & 0xFFFFu);
    return self;
}

GT_FUNCTION(0x08C31B5Cu, func_08C31B5C, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA93A8(game, self, a1);
}

GT_FUNCTION(0x08C31B84u, func_08C31B84, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s16>(a1)));
        const u32 self = a0;
        func_08AA93F0(game, self, value);
        return self;
    }
}

GT_FUNCTION(0x08C31BB0u, func_08C31BB0, Word, (Game &game, u32, u32 a, u32 a2)) {
    u32 converted;
    {
        Frame frame(game, 0x10u);
        converted = func_08C31534(game, a2);
    }
    return func_08C31B84(game, a, converted);
}

GT_FUNCTION(0x08C31BE0u, func_08C31BE0, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA9438(game, self, a1);
}

// 0x08AA5FA8 (a0 = object, a1 = value): a1 & 0xFF goes to func_08AA5D90. 0x08AA602C: a1 & 0xFFFF goes to func_08AA5DB4.
// 0x08C31B00: func_08AA9360(a0, a1 & 0xFFFF) runs, then v0 = a0. 0x08C31C08: func_08AA9480 with a1 & 0xFF.
GT_FUNCTION(0x08C31C08u, func_08C31C08, Word, (Game &game, u32 self, u32 a1)) {
    u32 second = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    func_08AA9480(game, self, second);
    return self;
}

GT_FUNCTION(0x08C31C64u, func_08C31C64, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA94C8(game, self, a1);
}

GT_FUNCTION(0x08C31C8Cu, func_08C31C8C, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = static_cast<u32>(static_cast<s32>(static_cast<s8>(a1)));
        const u32 self = a0;
        func_08AA9510(game, self, value);
        return self;
    }
}

GT_FUNCTION(0x08C31CB8u, func_08C31CB8, Word, (Game &game, u32, u32 a, u32 a2)) {
    u32 converted;
    {
        Frame frame(game, 0x10u);
        converted = func_08C3157C(game, a2);
    }
    return func_08C31C8C(game, a, converted);
}

GT_FUNCTION(0x08C31CE8u, func_08C31CE8, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA9558(game, self, a1);
}

GT_FUNCTION(0x08C31D10u, func_08C31D10, Word, (Game &game, u32 a0, u32 a1)) {
    Frame frame(game, 0x10u);
    {
        u32 value = a1 & 0xFFu;
        const u32 self = a0;
        func_08AA95A0(game, self, value);
        return self;
    }
}

// Builds a request from a1, lets the owner's sink fill it and stores the answer in a2.
GT_FUNCTION(0x08C32088u, func_08C32088, Word, (Game &game, u32, u32 request, u32 out)) {
    Frame frame(game, 0x30u);
    const u32 sp = frame.at(0u);
    func_08C319D8(game, request, sp);
    func_08A950D0(game, sp + 4u, 0u, word(game, sp), 0x10u);
    const u32 buffer = word(game, sp + 4u);
    const u32 sink = word(game, request + 4u);
    const u32 data = word(game, buffer + 0x14u);
    const u32 length = word(game, sp);
    if (sink == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, sink);
    call_pointer(game, word(game, table + 0x110u), {sink, data, length});
    const u32 current = word(game, out);
    if (current != 0u) {
        const u32 vtable = word(game, current);
        call_pointer(game, word(game, vtable + 0xF4u), {current, sp + 4u});
    } else {
        if (out != sp + 4u) gt_core_holder_reset(game, out, word(game, sp + 4u));
    }
    return gt_core_holder_destroy(game, sp + 4u);
}

// 0x08C32210(hole, input, holder): func_08C31850 builds at frame +8 (a0 = the incoming a1, a1 = that address); the
// float there then either wraps the temporary at frame +4 (holder's word 0, assigned to the holder) or is taken by
// func_08B8C5AC and the holder's object's +0xF4 virtual runs with the frame; the frame object is destroyed.
GT_FUNCTION(0x08C32210u, func_08C32210, Word, (Game &game, u32, u32 input, u32 holder)) {
    u32 answer = 0u;
    Frame frame(game, 0x20u);
    func_08C31850(game, input, frame.at(8u));
    const u32 object = word(game, holder);
    if (object == 0u) {
        func_08B8C5AC(game, frame.at(4u), float_at(game, frame.at(8u)));
        if (holder != frame.at(4u)) gt_core_holder_reset(game, holder, word(game, frame.at(4u)));
        return gt_core_holder_destroy(game, frame.at(4u));
    }
    answer = word(game, object);
    const u32 slot = word(game, answer + 0xF4u);  // the delay slot of the call below
    // a0 is frame +0 here too: the `addu $a0, $sp` in the bnez delay slot runs on both paths.
    func_08B8C5AC(game, frame.at(0u), float_at(game, frame.at(8u)));
    call_address(game, slot, {object, frame.at(0u)});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// A string built by func_08A76AA0 into a local; assigned to *a2 (kAssign) unless a2 is that local, then destroyed.
GT_FUNCTION(0x08C32874u, func_08C32874, Void, (Game &game, u32, u32, u32 out)) {
    Frame frame(game, 0x20u);
    func_08A76AA0(game, frame.at(0u));
    {
        u32 local = frame.at(0u);
        if (out != local) gt_core_holder_reset(game, out, word(game, local));
        gt_core_holder_destroy(game, local);
    }
}

// 0x08C328B4 (a0 = holder, a1 = object, a2 = the output holder): func_08A950D0 builds a 0x10-byte record at sp
// from the holder's word at +8; the object at a1 + 4 (reported through func_08A5BB7C against 0x08CB30B0 when null)
// takes its virtual at vtable +0x110 with a0 = the object, a1 = the record's word at +0x14 and a2 = the holder's
// word at +8. The output is released when it is not sp, then the record: v0 = that destruction's answer.
GT_FUNCTION(0x08C328B4u, func_08C328B4, Word, (Game &game, u32 holder, u32 owner, u32 out)) {
    Frame frame(game, 0x30u);
    func_08A950D0(game, frame.at(0u), 0u, word(game, holder + 8u), 0x10u);
    const u32 record = word(game, frame.at(0u));
    const u32 object = word(game, owner + 4u);
    const u32 argument_value = word(game, holder + 8u);
    const u32 passed = word(game, record + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 target = word(game, word(game, object) + 0x110u);
    call_pointer(game, target, {object, passed, argument_value});  // v0 = the target before the jalr
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

GT_FUNCTION(0x08C32AACu, func_08C32AAC, Void, (Game &game, u32 self, u32 a1)) {
    Frame frame(game, 0x10u);
    func_08AA99DC(game, self, a1);
}

GT_FUNCTION(0x08C32AD4u, func_08C32AD4, Word, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08AA9B68(game, self, a1);
    }
    return self;
}

// Reads an element count from `source`, then reads that many elements. They go into the array held by `array_ref` (created here
// if there is none). An array that is not writable only has the elements consumed. The first argument is not used. Returns 0.
GT_FUNCTION(0x08C32AFCu, func_08C32AFC, Word, (Game &game, u32, u32 source, u32 array_ref)) {
    Frame frame(game, 0x30u);
    const u32 local_ref = frame.at(0x0u);
    const u32 count_slot = frame.at(0x4u);
    const u32 value_ref = frame.at(0x8u);

    func_08C319D8(game, source, count_slot);
    const u32 holder = word(game, array_ref);
    if (holder == 0u) {
        func_08A98C1C(game, local_ref, word(game, count_slot));
        if (array_ref != local_ref) gt_core_holder_reset(game, array_ref, word(game, local_ref));
        gt_core_holder_destroy(game, local_ref);
        if (word(game, count_slot) != 0u) {
            u32 index = 0u;
            do {
                func_08A76AA0(game, value_ref);
                func_08C32AD4(game, source, value_ref);
                const u32 array = word(game, array_ref);
                if (array == 0u) gt_core_null_object_check(game);
                call_virtual(game, array, 0x88u, {array, index, value_ref});
                ++index;
                gt_core_holder_destroy(game, value_ref);
            } while (index < word(game, count_slot));
        }
        return 0u;
    }
    const u32 writable = call_virtual(game, holder, 0x78u, {holder}).v0;
    if (word(game, count_slot) == 0u) return 0u;
    u32 index = 0u;
    if (writable != 0u) {
        do {
            u32 array = word(game, array_ref);
            if (array == 0u) gt_core_null_object_check(game);
            call_virtual(game, array, 0x8Cu, {value_ref, array, index});
            if (word(game, value_ref) != 0u) {
                func_08C32AD4(game, source, value_ref);
            } else {
                func_08C32AD4(game, source, value_ref);
                array = word(game, array_ref);
                if (array == 0u) gt_core_null_object_check(game);
                call_virtual(game, array, 0x88u, {array, index, value_ref});
            }
            gt_core_holder_destroy(game, value_ref);
            ++index;
        } while (index < word(game, count_slot));
    } else {
        do {
            func_08A76AA0(game, value_ref);
            func_08C32AD4(game, source, value_ref);
            gt_core_holder_destroy(game, value_ref);
            ++index;
        } while (index < word(game, count_slot));
    }
    return 0u;
}

// Constructor: vtable 0x08D74FDC, then func_08C313B4(a1, self); returns self.
GT_FUNCTION(0x08C33360u, func_08C33360, Void, (Game &game, u32 self, u32 a1)) {
    put(game, self, 0x08D74FDCu);
    func_08C313B4(game, a1, self);
}

GT_FUNCTION(0x08C33F1Cu, func_08C33F1C, Void, (Game &game, u32 self, u32 a1)) {
    {
        Frame frame(game, 0x10u);
        func_08AA9D34(game, self, a1);
    }
}

GT_FUNCTION(0x08C33FE8u, func_08C33FE8, Word, (Game &game, u32 a0)) {
    put(game, a0, 0x08CD5388u);
    return 0x08CD5388u;
}

GT_FUNCTION(0x08C33FF8u, func_08C33FF8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD5388u);
    func_08B64654(game, self);
}

} // namespace gt::game
