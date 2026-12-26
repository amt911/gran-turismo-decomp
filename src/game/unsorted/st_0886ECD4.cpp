// Structured rewrites of functions from 0886ECD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0886.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (self, arg, command): unless 0x0886B1CC accepts self+0x1C, asks 0x0886A9A0 for objects 2 and 5 and dispatches on the command's tag
// (DCOP, DCOT, POSX, POSY, POSZ, CAMS, CMOF, ANIM) to the matching scene setter or handler.
GT_FUNCTION(0x0886ECD4u, func_0886ECD4, Void, (Game &game, u32 self, u32 arg, u32 command)) {
    Frame frame(game, 0xA0u);
    if (func_0886B1CC(game, word(game, self + 0x1Cu), arg, command) != 0u) return;
    const u32 mode2 = func_0886A9A0(game, self, 2u);
    const u32 mode5 = func_0886A9A0(game, self, 5u);
    const u32 tag = func_08AC2690(game, command);
    if (tag == 0x44434F50u) {
        func_08AC2730(game, frame.at(0x10u), command, 0u);
        func_08AC2910(game, frame.at(0x10u), frame.at(0u), 0u);
        func_08AC26DC(game);
        func_08AC2730(game, frame.at(0xCu), command, 1u);
        func_08AC2A8C(game, frame.at(0xCu), frame.at(0x3Cu), 0u);
        func_08AC26DC(game);
        func_088730B0(game, word(game, self + 0x70u), u8_at(game, frame.at(0u)), word(game, frame.at(0x3Cu)));
        return;
    }
    if (tag == 0x44434F54u) {
        func_08AC2730(game, frame.at(8u), command, 0u);
        func_08AC2910(game, frame.at(8u), frame.at(0u), 0u);
        func_08AC26DC(game);
        func_08AC2730(game, frame.at(4u), command, 1u);
        func_08AC2A8C(game, frame.at(4u), frame.at(0x3Cu), 0u);
        func_08AC26DC(game);
        func_08873260(game, word(game, self + 0x70u), u8_at(game, frame.at(0u)), word(game, frame.at(0x3Cu)));
        return;
    }
    if (tag == 0x504F5358u || tag == 0x504F5359u || tag == 0x504F535Au) {
        if (mode2 == 0u) return;
        const u32 first = frame.at(tag == 0x504F5358u ? 0x38u : tag == 0x504F5359u ? 0x30u : 0x28u);
        const u32 second = frame.at(tag == 0x504F5358u ? 0x34u : tag == 0x504F5359u ? 0x2Cu : 0x24u);
        func_08AC2730(game, first, command, 0u);
        func_08AC28E8(game, first);
        func_08AC26DC(game);
        func_08AC2730(game, second, command, 1u);
        const u32 value = func_08AC2900(game, second);
        func_08AC26DC(game);
        func_0886CBE8(game, word(game, self + 0x1Cu), frame.at(0x40u), value);
        return;
    }
    if (tag == 0x43414D53u) {
        const u32 first = frame.at(0x20u);
        const u32 scene = word(game, self + 0x70u);
        func_08AC2730(game, first, command, 0u);
        const u32 flag = func_08AC2894(game, first);
        put8(game, scene + 0x7Cu, flag);
        func_08AC26DC(game);
        const u32 second = frame.at(0x1Cu);
        const u32 target = word(game, self + 0x70u);
        func_08AC2730(game, second, command, 1u);
        const float value = func_08AC28E8(game, second);
        put_float(game, target + 0x80u, value);
        func_08AC26DC(game);
        const u32 current = word(game, self + 0x70u);
        put_float(game, current + 0x84u, 1.0f);
        return;
    }
    if (tag == 0x434D4F46u) {
        func_08AC2730(game, frame.at(0x18u), command, 0u);
        func_08AC2910(game, frame.at(0x18u), frame.at(0u), 0u);
        func_08AC26DC(game);
        func_08AC2730(game, frame.at(0x14u), command, 1u);
        func_08AC2A8C(game, frame.at(0x14u), frame.at(0x3Cu), 0u);
        func_08AC26DC(game);
        func_08873194(game, word(game, self + 0x70u), u8_at(game, frame.at(0u)), word(game, frame.at(0x3Cu)));
        return;
    }
    if (tag != 0x414E494Du) {
        // The last tag the original compared with on the way out.
        if (tag < 0x44434F50u) {
        } else if (tag < 0x504F5358u) {
        }
        return;
    }
    if (mode5 == 0u) return;
    if (mode2 != 0u) {
        const u32 table = word(game, arg);
        const u32 method = word(game, table + 0xCu);
        const u32 source = func_08AC26BC(game, command);
        const float fallback = call_address(game, method, {arg, source}).f0;
        const u32 scene = word(game, self + 0x70u);
        func_088725E4(game, mode2, u8_at(game, scene + 0x7Cu), float_at(game, scene + 0x80u), fallback, float_at(game, scene + 0x84u));
    }
    const u32 scene = word(game, self + 0x70u);
    put8(game, scene + 0x7Cu, 0u);
    const u32 block = frame.at(0x40u);
    const u32 flags = with_bit_field(word(game, block), 2u, 5u, 3u);
    put(game, block, flags);
    func_0886F854(game);
    func_0886F894(game);
}

// Releases the two owned objects at self+4 and self+8 (virtual 0x2C, field cleared), runs 0x08880874(self), releases the shared block at self+0x34,
// stores the vtable 0x08CBF368 at self+0x20, releases the block at self+0x18 and then the one at self+0x10 (its destroy is a tail call).
GT_FUNCTION(0x08880BACu, func_08880BAC, Void, (Game &game, u32 self)) {
    u32 last;
    u32 table;
    {
        Frame frame(game, 0x10u);
        const u32 first = word(game, self + 4u);
        if (first != 0u) {
            call_virtual(game, first, 0x2Cu, {first});
            put(game, self + 4u, 0u);
        }
        const u32 second = word(game, self + 8u);
        if (second != 0u) {
            call_virtual(game, second, 0x2Cu, {second});
            put(game, self + 8u, 0u);
        }
        func_08880874(game, self);
        release_block(game, word(game, self + 0x34u));
        const u32 block = word(game, self + 0x18u);
        put(game, self + 0x20u, 0x08CBF368u);
        release_block(game, block);
        last = word(game, self + 0x10u);
        if (last == 0u) return;
        if (!count_down(game, last + 4u)) return;
        call_virtual(game, last, 8u, {last});
        if (!count_down(game, last + 8u)) return;
        table = word(game, last);
    }
    call_address(game, word(game, table + 0xCu), {last});
}

// (dest, src): copies the four floats at src+0x10..+0x1C to dest+0..+0xC, calls 0x08B4A7EC(dest, a stack block holding the floats at
// src+0x30..+0x38 and a zero word) and stores the negated result at dest+0xC.
GT_FUNCTION(0x088822CCu, func_088822CC, Void, (Game &game, u32 dest, u32 src)) {
    Frame frame(game, 0x20u);
    put_float(game, dest, float_at(game, src + 0x10u));
    put_float(game, dest + 4u, float_at(game, src + 0x14u));
    put(game, frame.at(0xCu), 0u);
    put_float(game, dest + 8u, float_at(game, src + 0x18u));
    put_float(game, dest + 0xCu, float_at(game, src + 0x1Cu));
    const float z = float_at(game, src + 0x38u);
    const float x = float_at(game, src + 0x30u);
    const float y = float_at(game, src + 0x34u);
    put_float(game, frame.at(8u), z);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(4u), y);
    const float result = -func_08B4A7EC(game, dest, frame.at(0u));
    put_float(game, dest + 0xCu, result);
}

// Detaches the object (a0): when its flag at +0x40 is set, closes and clears its handle at +0x44, clears the entry at
// table + (byte +0x25) * 8 + 0x10 and releases the reference-counted child at its +8, then clears +0x40. +0x18C is always cleared.
GT_FUNCTION(0x088858B0u, func_088858B0, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    if (word(game, self + 0x40u) != 0u) {
        const u32 handle = word(game, self + 0x44u);
        if (handle != 0u) {
            func_08BA5FA0(game, word(game, self + 0x40u), handle, 0x08884EF0u);
            put(game, self + 0x44u, 0u);
        }
        const u32 table = word(game, self + 0x68u);
        const u32 offset = u8_at(game, table + 0x25u) * 8u + 0x10u;
        const u32 slot = table + offset;
        const u32 child = word(game, slot + 8u);
        put(game, slot + 4u, 0u);
        put(game, slot + 8u, 0u);
        release_block(game, child);
        put(game, self + 0x40u, 0u);
    }
    put(game, self + 0x18Cu, 0u);
}

} // namespace gt::game
