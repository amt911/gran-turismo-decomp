// Functions from 08BFC000 on, in address order.
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BF.hpp"
#include "gt/game/typed.hpp"

#include <bit>

namespace gt::game {

using namespace structured;

GT_FUNCTION(0x08BFCB14u, func_08BFCB14, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCB24u, func_08BFCB24, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFCC68u, func_08BFCC68, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C7E0u + 4u), static_lo = word(game, 0x08C8C7E0u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFCB60(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFCCB0u, func_08BFCCB0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCCC0u, func_08BFCCC0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFCE04u, func_08BFCE04, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C7E8u + 4u), static_lo = word(game, 0x08C8C7E8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFCCFC(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFCE4Cu, func_08BFCE4C, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCE5Cu, func_08BFCE5C, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFCFA0u, func_08BFCFA0, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C7F0u + 4u), static_lo = word(game, 0x08C8C7F0u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFCE98(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFCFE8u, func_08BFCFE8, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFCFF8u, func_08BFCFF8, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFD13Cu, func_08BFD13C, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C7F8u + 4u), static_lo = word(game, 0x08C8C7F8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFD034(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFD184u, func_08BFD184, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFD194u, func_08BFD194, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFD1D0u, func_08BFD1D0, Word, (Game &game, u32 self, u32 a1)) {
    const u32 bit = a1 & 1u;
    const u32 value = (word(game, self + 0x60u) & ~(1u << 4)) | (bit << 4);
    put(game, self + 0x60u, value);
    return value;
}

GT_FUNCTION(0x08BFD1E4u, func_08BFD1E4, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76CC0u));
        put(game, 0x08D76CC0u, node);
    }
    return word(game, 0x08D76CC0u);
}

GT_FUNCTION(0x08BFD200u, func_08BFD200, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B3448(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// func_XXXXXXXX (node initialiser: see node_init_then (the tail target).)
GT_FUNCTION(0x08BFD208u, func_08BFD208, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BFD1E4(game, self);
}

// func_08BFD224(this, character, from): the last position <= from of the byte `character` (compared as a signed byte) in the string this[0] (length at data - 0xC); -1 when there is none or the string is empty.
// v0 = v1 = the position.
// Branches the routes do not take (checked against the asm by hand, reading the branch TARGETS): an empty string (v0 = v1 = -1 at once) and a `from` below length - 1 (the `movn` keeps `from`).
GT_FUNCTION(0x08BFD224u, func_08BFD224, Word, (Game &game, u32 a0, u32 a1, u32 from)) {
    const u32 data = word(game, a0);
    const u32 length = word(game, data - 0xCu);
    const s32 wanted = static_cast<s8>(a1 & 0xFFu);
    u32 found = 0xFFFFFFFFu;
    if (length != 0u) {
        u32 last = length - 1u;
        if (from < last) last = from;
        const u32 count = last + 1u;
        for (u32 taken = 0u; taken != count; ++taken) {
            const u32 position = count - 1u - taken;
            if (static_cast<s8>(u8_at(game, (data + position))) == wanted) {
                found = position;
                break;
            }
        }
    }
    return found;
}

GT_FUNCTION(0x08BFD278u, func_08BFD278, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76CB8u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76CB8u)) != 0u) {
            put(game, 0x08D76CC4u + 16u, 0x08D76CC4u + 4u);
            put(game, 0x08D76CC4u + 20u, 0u);
            put(game, 0x08D76CC4u + 4u, 0u);
            put(game, 0x08D76CC4u + 8u, 0u);
            put(game, 0x08D76CC4u + 12u, 0x08D76CC4u + 4u);
            (void)func_08B64494(game, 0x08D76CB8u);
            (void)func_08B77B1C(game, 0x089B3A08u);
        }
    }
    return 0x08D76CC4u;
}

GT_FUNCTION(0x08BFD2F8u, func_08BFD2F8, Word, (Game &game, u32 a0)) {
    return func_089B3A18(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD300u, func_08BFD300, Void, (Game &game, u32 a0)) {
    func_089B3ED8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD308u, func_08BFD308, Word, (Game &game, u32 a0)) {
    return func_089B3F78(game, a0 + 0xFFFFFFC8u);
}

// func_08BE9AFC with other constants:
GT_FUNCTION(0x08BFD310u, func_08BFD310, Void, (Game &game, u32 self)) {
    const u32 text = word(game, self + 4u);
    const u32 rep = text - 0xCu;
    Frame frame(game, 0x20u);
    put(game, self, 0x08CCD990u);
    if (rep == 0x08D74FD0u) return;
    if (static_cast<s32>(func_08B60804(game, text - 4u, 0xFFFFFFFFu)) > 0) return;
    func_08B8542C(game, rep);
}

// 0x08BFD374: stores the vtable 0x08CCD990, releases the shared string at +0x4, then calls 0x08B64654(self).
GT_FUNCTION(0x08BFD374u, func_08BFD374, Void, (Game &game, u32 a0)) {
    Frame frame(game, 0x20u);
    {
        const u32 self = a0;
        const u32 characters = word(game, self + 0x4u);
        const u32 header = characters - 0xCu;
        put(game, self, 0x08CCD990u);
        if (header != 0x08D74FD0u) {
            const s32 remaining = static_cast<s32>(func_08B60804(game, characters - 4u, 0xFFFFFFFFu));
            if (remaining <= 0) func_08B8542C(game, header);
        }
        func_08B64654(game, self);
    }
}

GT_FUNCTION(0x08BFD3E8u, func_08BFD3E8, Word, (Game &)) {
    return 0u;
}

GT_FUNCTION(0x08BFD400u, func_08BFD400, Word, (Game &)) {
    return 0x08C8C924u;
}

GT_FUNCTION(0x08BFD40Cu, func_08BFD40C, Word, (Game &)) {
    return 24u;
}

// Jumps to the handler stored at a0+0x14 with a1 as its argument.
GT_FUNCTION(0x08BFD414u, func_08BFD414, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 handler = word(game, a0 + 0x14u);
    return call_address(game, handler, {a1}).v0;
}

GT_FUNCTION(0x08BFD420u, func_08BFD420, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 560u);
}

GT_FUNCTION(0x08BFD428u, func_08BFD428, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 560u, value);
}

GT_FUNCTION(0x08BFD430u, func_08BFD430, Word, (Game &, u32 self)) {
    return self + 556u;
}

GT_FUNCTION(0x08BFD438u, func_08BFD438, Word, (Game &)) {
    return 0x08C8C924u;
}

GT_FUNCTION(0x08BFD444u, func_08BFD444, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFD44Cu, func_08BFD44C, Word, (Game &)) {
    return 0x08C8C924u;
}

GT_FUNCTION(0x08BFD458u, func_08BFD458, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFD4F8u, func_08BFD4F8, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BFD540u, func_08BFD540, Word, (Game &game, u32 a0)) {
    return func_089B4D94(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD548u, func_08BFD548, Void, (Game &game, u32 a0)) {
    func_089B4DD8(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFD550u, func_08BFD550, Void, (Game &game, u32 target, u32 source, u32 extra)) {
    Frame frame(game, 0x30u);
    const u32 object = func_08A5BC20(game, 24u, 4u);
    (void)func_08A86BDC(game, object, source);
    put(game, object, 0x08CCEDA8u);
    put(game, object + 0x14u, extra);
    put(game, frame.at(0u), object);
    (void)func_08A5D414(game, frame.at(4u), frame.at(0u));
    (void)func_08A7C5C8(game, target, frame.at(4u));
    gt_core_holder_destroy(game, frame.at(4u));
}

GT_FUNCTION(0x08BFD8DCu, func_08BFD8DC, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    return func_08A86D24(game, self);
}

GT_FUNCTION(0x08BFD8ECu, func_08BFD8EC, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4610u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A86D24u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFD928u, func_08BFD928, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFD938u, func_08BFD938, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCE9A0u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFD974u, func_08BFD974, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFD984u, func_08BFD984, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

// func_08BF8490 with other constants:
GT_FUNCTION(0x08BFDC6Cu, func_08BFDC6C, Word, (Game &game, u32 self, u32 out, u32 holder)) {
    Frame frame(game, 0x20u);
    const u32 sp = frame.at(0u);
    const u32 delta = word(game, self + 0x18u);
    const u32 base = word(game, holder);
    const u32 pointer = word(game, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(delta) >> 1);
    u32 method = pointer;
    if ((delta & 1u) != 0u) method = word(game, word(game, object) + pointer);
    const u32 first = call_pointer(game, method, {object, pointer, base, delta}).v0;
    const u32 second_delta = word(game, self + 0x20u);
    const u32 second = first + static_cast<u32>(static_cast<s32>(second_delta) >> 1);
    u32 target;
    if ((second_delta & 1u) != 0u)
        target = word(game, word(game, second) + word(game, self + 0x1Cu));
    else
        target = word(game, self + 0x1Cu);
    const u32 value = call_pointer(game, target, {second, first}).v0;
    func_08A76ABC(game, sp, value);
    func_08BF7C60(game, sp + 4u, sp);
    if (out != sp + 4u) gt_core_holder_reset(game, out, word(game, sp + 4u));
    gt_core_holder_destroy(game, sp + 4u);
    return gt_core_holder_destroy(game, sp);
}

GT_FUNCTION(0x08BFDEC4u, func_08BFDEC4, Word, (Game &game, u32 a0)) {
    return func_089B5694(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFDECCu, func_08BFDECC, Void, (Game &game, u32 a0)) {
    func_089B56B0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFDED4u, func_08BFDED4, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 344u);
}

GT_FUNCTION(0x08BFDEDCu, func_08BFDEDC, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76CE8u));
        put(game, 0x08D76CE8u, node);
    }
    return word(game, 0x08D76CE8u);
}

GT_FUNCTION(0x08BFDEF8u, func_08BFDEF8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B5994(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BFDF00u, func_08BFDF00, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BFDEDC(game, self);
}

GT_FUNCTION(0x08BFDF1Cu, func_08BFDF1C, Word, (Game &)) {
    return 0x08C8C974u;
}

GT_FUNCTION(0x08BFDF28u, func_08BFDF28, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BFDF30u, func_08BFDF30, Word, (Game &)) {
    return 0x08C8C974u;
}

GT_FUNCTION(0x08BFDF3Cu, func_08BFDF3C, Word, (Game &)) {
    return 36u;
}

GT_FUNCTION(0x08BFDFD0u, func_08BFDFD0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BFE1D0u, func_08BFE1D0, Word, (Game &game, u32 a0)) {
    return func_089B7178(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE1D8u, func_08BFE1D8, Void, (Game &game, u32 a0)) {
    func_089B71CC(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE2E8u, func_08BFE2E8, Void, (Game &game, u32 a0, u32 a1, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 arg_hi = word(game, source + 4u), arg_lo = word(game, source);
    const u32 static_hi = word(game, 0x08C8C9A8u + 4u), static_lo = word(game, 0x08C8C9A8u);
    put(game, frame.at(12u), arg_hi);
    put(game, frame.at(8u), arg_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFE1E0(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFE438u, func_08BFE438, Void, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8C9B0u + 4u);
    const u32 static_lo = word(game, 0x08C8C9B0u);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    func_08BFE330(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFE484u, func_08BFE484, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFE494u, func_08BFE494, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFE4D0u, func_08BFE4D0, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    return func_08A8036C(game, self);
}

GT_FUNCTION(0x08BFE4E0u, func_08BFE4E0, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CD4580u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A8036Cu, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFE51Cu, func_08BFE51C, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76CE0u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76CE0u)) != 0u) {
            put(game, 0x08D76CECu + 16u, 0x08D76CECu + 4u);
            put(game, 0x08D76CECu + 20u, 0u);
            put(game, 0x08D76CECu + 4u, 0u);
            put(game, 0x08D76CECu + 8u, 0u);
            put(game, 0x08D76CECu + 12u, 0x08D76CECu + 4u);
            (void)func_08B64494(game, 0x08D76CE0u);
            (void)func_08B77B1C(game, 0x089B72E4u);
        }
    }
    return 0x08D76CECu;
}

GT_FUNCTION(0x08BFE59Cu, func_08BFE59C, Word, (Game &game, u32 a0)) {
    return func_089B72F4(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE5A4u, func_08BFE5A4, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76D10u));
        put(game, 0x08D76D10u, node);
    }
    return word(game, 0x08D76D10u);
}

GT_FUNCTION(0x08BFE5C0u, func_08BFE5C0, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089B9370(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BFE5C8u, func_08BFE5C8, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BFE5A4(game, self);
}

GT_FUNCTION(0x08BFE5E4u, func_08BFE5E4, Word, (Game &game, u32 a0)) {
    return func_089B994C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE5ECu, func_08BFE5EC, Void, (Game &game, u32 a0)) {
    func_089B9990(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFE5F4u, func_08BFE5F4, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76D08u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76D08u)) != 0u) {
            put(game, 0x08D76D14u + 16u, 0x08D76D14u + 4u);
            put(game, 0x08D76D14u + 20u, 0u);
            put(game, 0x08D76D14u + 4u, 0u);
            put(game, 0x08D76D14u + 8u, 0u);
            put(game, 0x08D76D14u + 12u, 0x08D76D14u + 4u);
            (void)func_08B64494(game, 0x08D76D08u);
            (void)func_08B77B1C(game, 0x089B9C6Cu);
        }
    }
    return 0x08D76D14u;
}

GT_FUNCTION(0x08BFE674u, func_08BFE674, Word, (Game &game, u32 a0)) {
    return func_089B9C7C(game, a0 + 0xFFFFFFC8u);
}

// Bit field of the word at a0+0x60.
GT_FUNCTION(0x08BFE67Cu, func_08BFE67C, Word, (Game &game, u32 a0)) {
    const u32 flags = word(game, a0 + 0x60u);
    return (flags >> 2u) & 0x1u;
}

// Sets flag bit 2 of the word at +0x60 from a1.
GT_FUNCTION(0x08BFE688u, func_08BFE688, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x60u) & ~(1u << 2u)) | ((a1 & 1u) << 2u);
    put(game, self + 0x60u, flags);
    return flags;
}

GT_FUNCTION(0x08BFE69Cu, func_08BFE69C, Word, (Game &game, u32 a0)) {
    return (word(game, a0 + 0x60u) >> 3) & 1u;
}

// func_08BF59D0 with other constants:
GT_FUNCTION(0x08BFE6A8u, func_08BFE6A8, Word, (Game &game, u32 self, u32 a1)) {
    const u32 flags = (word(game, self + 0x60u) & ~(1u << 3u)) | ((a1 & 1u) << 3u);
    put(game, self + 0x60u, flags);
    return flags;
}

GT_FUNCTION(0x08BFE6BCu, func_08BFE6BC, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76D38u));
        put(game, 0x08D76D38u, node);
    }
    return word(game, 0x08D76D38u);
}

GT_FUNCTION(0x08BFE6D8u, func_08BFE6D8, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089BA54C(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BFE6E0u, func_08BFE6E0, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BFE6BC(game, self);
}

GT_FUNCTION(0x08BFE6FCu, func_08BFE6FC, Word, (Game &)) {
    return 0x08C8C9FCu;
}

GT_FUNCTION(0x08BFE708u, func_08BFE708, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFE710u, func_08BFE710, Word, (Game &)) {
    return 0x08C8C9FCu;
}

GT_FUNCTION(0x08BFE71Cu, func_08BFE71C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFE7BCu, func_08BFE7BC, Word, (Game &)) {
    return 0x08C8C9FCu;
}

GT_FUNCTION(0x08BFE7C8u, func_08BFE7C8, Word, (Game &)) {
    return 36u;
}

// Looks up the key at *a1 in the tree at a0+8 (nodes: left +8, right +0xC, key +0x10): the lower-bound node when its key equals it,
// else the header a0+4 (the end).
GT_FUNCTION(0x08BFE8D8u, func_08BFE8D8, Word, (Game &game, u32 header, u32 a1)) {
    const u32 end = header + 4u;
    u32 best = end;
    u32 node = word(game, header + 8u);
    u32 key = 0u;
    if (node != 0u) {
        key = word(game, a1);
        while (node != 0u) {
            if (word(game, node + 0x10u) < key) {
                node = word(game, node + 0xCu);
            } else {
                best = node;
                node = word(game, node + 8u);
            }
        }
    }
    const bool found = best != end && !(key < word(game, best + 0x10u));
    return found ? best : end;
}

GT_FUNCTION(0x08BFED5Cu, func_08BFED5C, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

GT_FUNCTION(0x08BFEE20u, func_08BFEE20, Word, (Game &game, u32 a0)) {
    return func_089BBB3C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFEE28u, func_08BFEE28, Void, (Game &game, u32 a0)) {
    func_089BBBB0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFF128u, func_08BFF128, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFF138u, func_08BFF138, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CCDBB8u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFF624u, func_08BFF624, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76D30u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76D30u)) != 0u) {
            put(game, 0x08D76D3Cu + 16u, 0x08D76D3Cu + 4u);
            put(game, 0x08D76D3Cu + 20u, 0u);
            put(game, 0x08D76D3Cu + 4u, 0u);
            put(game, 0x08D76D3Cu + 8u, 0u);
            put(game, 0x08D76D3Cu + 12u, 0x08D76D3Cu + 4u);
            (void)func_08B64494(game, 0x08D76D30u);
            (void)func_08B77B1C(game, 0x089BCC48u);
        }
    }
    return 0x08D76D3Cu;
}

GT_FUNCTION(0x08BFF6A4u, func_08BFF6A4, Word, (Game &game, u32 a0)) {
    return func_089BCC58(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFF8D4u, func_08BFF8D4, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFF8E4u, func_08BFF8E4, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFFA28u, func_08BFFA28, Word, (Game &game, u32 a0, u32 a1, u32 second, u32)) {
    Frame frame(game, 0x20u);
    const u32 second_hi = word(game, second + 4u);
    const u32 second_lo = word(game, second);
    const u32 static_hi = word(game, 0x08C8CAA0u + 4u);
    const u32 static_lo = word(game, 0x08C8CAA0u);
    put(game, frame.at(0xCu), second_hi);
    put(game, frame.at(8u), second_lo);
    put(game, frame.at(0u), static_lo);
    put(game, frame.at(4u), static_hi);
    return func_08BFF920(game, a0, a1, frame.at(0u), frame.at(8u));
}

GT_FUNCTION(0x08BFFA74u, func_08BFFA74, Word, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    return func_08A982D4(game, self);
}

GT_FUNCTION(0x08BFFA84u, func_08BFFA84, Void, (Game &game, u32 self)) {
    put(game, self, 0x08CBEA10u);
    GuestResult result;
    {
        Frame frame(game, 0x10u);
        result = call_address(game, 0x08A982D4u, {self});
    }
    func_08A5BC54(game, self);
}

GT_FUNCTION(0x08BFFAC0u, func_08BFFAC0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 576u);
}

GT_FUNCTION(0x08BFFAC8u, func_08BFFAC8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 576u, value);
}

GT_FUNCTION(0x08BFFAD0u, func_08BFFAD0, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76D60u));
        put(game, 0x08D76D60u, node);
    }
    return word(game, 0x08D76D60u);
}

GT_FUNCTION(0x08BFFAECu, func_08BFFAEC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089BE884(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BFFAF4u, func_08BFFAF4, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089BE8C0(game, a0 + 0xFFFFFFC8u, a1, a2);
}

// Passes two words, copied to the stack, to the worker.
GT_FUNCTION(0x08BFFBCCu, func_08BFFBCC, Void, (Game &game, u32 a0, u32 a1, u32 a2, u32 a3)) {
    const u32 second = word(game, 0x08C8CAECu + 0x4u);
    const u32 first = word(game, 0x08C8CAECu);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    func_08BFFAFC(game, a0, a1, a2, a3, frame.at(0x0u));
}

GT_FUNCTION(0x08BFFC00u, func_08BFFC00, Word, (Game &game, u32 a0)) {
    return func_089BFDA0(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFFC08u, func_08BFFC08, Void, (Game &game, u32 a0)) {
    func_089BFDF4(game, a0 + 0xFFFFFFC8u);
}

// func_08BFFBCC with other constants:
GT_FUNCTION(0x08BFFCB0u, func_08BFFCB0, Word, (Game &game, u32 a0, u32 a1)) {
    const u32 second = word(game, 0x08C8CB04u + 0x4u);
    const u32 first = word(game, 0x08C8CB04u);
    Frame frame(game, 0x20u);
    put(game, frame.at(0x4u), second);
    put(game, frame.at(0x0u), first);
    return func_08BFFC10(game, a0, a1, 0u, 0u, frame.at(0x0u));
}

GT_FUNCTION(0x08BFFCE4u, func_08BFFCE4, Word, (Game &game)) {
    {
        Frame frame(game, 0x10u);
        if (s8_at(game, 0x08D76D58u) == 0 && static_cast<u32>(func_08B6441C(game, 0x08D76D58u)) != 0u) {
            put(game, 0x08D76D64u + 16u, 0x08D76D64u + 4u);
            put(game, 0x08D76D64u + 20u, 0u);
            put(game, 0x08D76D64u + 4u, 0u);
            put(game, 0x08D76D64u + 8u, 0u);
            put(game, 0x08D76D64u + 12u, 0x08D76D64u + 4u);
            (void)func_08B64494(game, 0x08D76D58u);
            (void)func_08B77B1C(game, 0x089C062Cu);
        }
    }
    return 0x08D76D64u;
}

GT_FUNCTION(0x08BFFD64u, func_08BFFD64, Word, (Game &game, u32 a0)) {
    return func_089C063C(game, a0 + 0xFFFFFFC8u);
}

GT_FUNCTION(0x08BFFD6Cu, func_08BFFD6C, Word, (Game &)) {
    return 0x08C8CB0Cu;
}

GT_FUNCTION(0x08BFFD78u, func_08BFFD78, Word, (Game &)) {
    return 12u;
}

GT_FUNCTION(0x08BFFD80u, func_08BFFD80, Float, (Game &game, u32 self)) {
    return float_at(game, self + 196u);
}

GT_FUNCTION(0x08BFFD88u, func_08BFFD88, Void, (Game &game, u32 a0, float f0)) {
    put(game, a0 + 0x000000C4u, std::bit_cast<u32>(f0));
}

GT_FUNCTION(0x08BFFD90u, func_08BFFD90, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 201u);
}

GT_FUNCTION(0x08BFFD98u, func_08BFFD98, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 201u, value);
}

GT_FUNCTION(0x08BFFDA0u, func_08BFFDA0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 202u);
}

GT_FUNCTION(0x08BFFDA8u, func_08BFFDA8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 202u, value);
}

GT_FUNCTION(0x08BFFDB0u, func_08BFFDB0, Word, (Game &game, u32 self)) {
    return u8_at(game, self + 203u);
}

GT_FUNCTION(0x08BFFDB8u, func_08BFFDB8, Void, (Game &game, u32 self, u32 value)) {
    put8(game, self + 203u, value);
}

GT_FUNCTION(0x08BFFDC0u, func_08BFFDC0, Word, (Game &game, u32 node)) {
    if (node != 0u) {
        put(game, node + 0xCu, word(game, 0x08D76D88u));
        put(game, 0x08D76D88u, node);
    }
    return word(game, 0x08D76D88u);
}

GT_FUNCTION(0x08BFFDDCu, func_08BFFDDC, Word, (Game &game, u32 a0, u32 a1, u32 a2)) {
    return func_089C1778(game, a0 + 0xFFFFFFC8u, a1, a2);
}

GT_FUNCTION(0x08BFFDE4u, func_08BFFDE4, Word, (Game &game, u32 self, u32 a1, u32 pair)) {
    const u32 first = word(game, pair), second = word(game, pair + 4u);
    put(game, self, a1);
    put(game, self + 8u, second);
    put(game, self + 4u, first);
    put(game, self + 12u, 0u);
    return func_08BFFDC0(game, self);
}

GT_FUNCTION(0x08BFFE00u, func_08BFFE00, Word, (Game &)) {
    return 0x08C8CB10u;
}

GT_FUNCTION(0x08BFFE0Cu, func_08BFFE0C, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFFE14u, func_08BFFE14, Word, (Game &)) {
    return 0x08C8CB10u;
}

GT_FUNCTION(0x08BFFE20u, func_08BFFE20, Word, (Game &)) {
    return 44u;
}

GT_FUNCTION(0x08BFFEC0u, func_08BFFEC0, DoubleWord, (Game &game, u32 a0)) {
    Frame frame(game, 0x10u);
    u32 first = word(game, a0);
    u32 second = word(game, a0 + 4u);
    if (first == 0x08B867ACu && second == 0u) {
        first = 0x08B867ACu;
        second = 0u;
    }
    return pair(first, second);
}

} // namespace gt::game
