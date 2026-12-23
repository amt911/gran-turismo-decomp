// Structured rewrites of functions from 0886ECD4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0886ECD4 {

using namespace gt::game::structured;

// (self, arg, command): unless 0x0886B1CC accepts self+0x1C, asks 0x0886A9A0 for objects 2 and 5 and dispatches on the command's tag
// (DCOP, DCOT, POSX, POSY, POSZ, CAMS, CMOF, ANIM) to the matching scene setter or handler.
void func_0886ECD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg = argument(ctx, 1);
    const u32 command = argument(ctx, 2);
    GuestFrame frame(ctx, 0xA0u);
    if (call(rt, ctx, 0x0886B1CCu, {word(rt, self + 0x1Cu)}) != 0u) return;
    const u32 mode2 = call(rt, ctx, 0x0886A9A0u, {self, 2u});
    const u32 mode5 = call(rt, ctx, 0x0886A9A0u, {self, 5u});
    const u32 tag = call(rt, ctx, 0x08AC2690u, {command});
    if (tag == 0x44434F50u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08AC2730u, {frame.at(0x10u), command, 0u});
        call(rt, ctx, 0x08AC2910u, {frame.at(0x10u), frame.at(0u), 0u});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x10u)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0xCu), command, 1u});
        call(rt, ctx, 0x08AC2A8Cu, {frame.at(0xCu), frame.at(0x3Cu), 0u});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0xCu)});
        call(rt, ctx, 0x088730B0u, {word(rt, self + 0x70u), u8_at(rt, frame.at(0u)), word(rt, frame.at(0x3Cu))});
        return;
    }
    if (tag == 0x44434F54u) {
        give(ctx, 0x44434F54u);
        call(rt, ctx, 0x08AC2730u, {frame.at(8u), command, 0u});
        call(rt, ctx, 0x08AC2910u, {frame.at(8u), frame.at(0u), 0u});
        call(rt, ctx, 0x08AC26DCu, {frame.at(8u)});
        call(rt, ctx, 0x08AC2730u, {frame.at(4u), command, 1u});
        call(rt, ctx, 0x08AC2A8Cu, {frame.at(4u), frame.at(0x3Cu), 0u});
        call(rt, ctx, 0x08AC26DCu, {frame.at(4u)});
        call(rt, ctx, 0x08873260u, {word(rt, self + 0x70u), u8_at(rt, frame.at(0u)), word(rt, frame.at(0x3Cu))});
        return;
    }
    if (tag == 0x504F5358u || tag == 0x504F5359u || tag == 0x504F535Au) {
        const u32 compared = tag == 0x504F5358u ? 0u : 0x504F535Au;
        give(ctx, compared);
        if (mode2 == 0u) return;
        const u32 first = frame.at(tag == 0x504F5358u ? 0x38u : tag == 0x504F5359u ? 0x30u : 0x28u);
        const u32 second = frame.at(tag == 0x504F5358u ? 0x34u : tag == 0x504F5359u ? 0x2Cu : 0x24u);
        call(rt, ctx, 0x08AC2730u, {first, command, 0u});
        call(rt, ctx, 0x08AC28E8u, {first});
        call(rt, ctx, 0x08AC26DCu, {first});
        call(rt, ctx, 0x08AC2730u, {second, command, 1u});
        const u32 value = call(rt, ctx, 0x08AC2900u, {second});
        call(rt, ctx, 0x08AC26DCu, {second});
        call(rt, ctx, 0x0886CBE8u, {word(rt, self + 0x1Cu), frame.at(0x40u), value});
        return;
    }
    if (tag == 0x43414D53u) {
        const u32 first = frame.at(0x20u);
        const u32 scene = word(rt, self + 0x70u);
        give(ctx, 0x434D0000u);
        call(rt, ctx, 0x08AC2730u, {first, command, 0u});
        const u32 flag = call(rt, ctx, 0x08AC2894u, {first});
        put8(rt, scene + 0x7Cu, flag);
        call(rt, ctx, 0x08AC26DCu, {first});
        const u32 second = frame.at(0x1Cu);
        const u32 target = word(rt, self + 0x70u);
        call(rt, ctx, 0x08AC2730u, {second, command, 1u});
        const float value = call_float(rt, ctx, 0x08AC28E8u, {second});
        put_float(rt, target + 0x80u, value);
        call(rt, ctx, 0x08AC26DCu, {second});
        const u32 current = word(rt, self + 0x70u);
        put_float(rt, current + 0x84u, 1.0f);
        give(ctx, current);
        return;
    }
    if (tag == 0x434D4F46u) {
        give(ctx, 0x414E0000u);
        call(rt, ctx, 0x08AC2730u, {frame.at(0x18u), command, 0u});
        call(rt, ctx, 0x08AC2910u, {frame.at(0x18u), frame.at(0u), 0u});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x18u)});
        call(rt, ctx, 0x08AC2730u, {frame.at(0x14u), command, 1u});
        call(rt, ctx, 0x08AC2A8Cu, {frame.at(0x14u), frame.at(0x3Cu), 0u});
        call(rt, ctx, 0x08AC26DCu, {frame.at(0x14u)});
        call(rt, ctx, 0x08873194u, {word(rt, self + 0x70u), u8_at(rt, frame.at(0u)), word(rt, frame.at(0x3Cu))});
        return;
    }
    if (tag != 0x414E494Du) {
        // The last tag the original compared with on the way out.
        if (tag < 0x44434F50u) {
            give(ctx, 0x414E494Du);
        } else if (tag < 0x504F5358u) {
            give(ctx, 0x44434F54u);
        } else {
            give(ctx, 0x504F535Au);
        }
        return;
    }
    give(ctx, 0x414E494Du);
    if (mode5 == 0u) return;
    if (mode2 != 0u) {
        const u32 table = word(rt, arg);
        const u32 method = word(rt, table + 0xCu);
        give(ctx, table);
        const u32 source = call(rt, ctx, 0x08AC26BCu, {command});
        const float fallback = call_float(rt, ctx, method, {arg, source});
        const u32 scene = word(rt, self + 0x70u);
        give(ctx, scene);
        call(rt, ctx, 0x088725E4u, {mode2, u8_at(rt, scene + 0x7Cu)},
             {float_at(rt, scene + 0x80u), fallback, float_at(rt, scene + 0x84u)});
    }
    const u32 scene = word(rt, self + 0x70u);
    put8(rt, scene + 0x7Cu, 0u);
    const u32 block = frame.at(0x40u);
    const u32 flags = with_bit_field(word(rt, block), 2u, 5u, 3u);
    put(rt, block, flags);
    give(ctx, flags);
    call(rt, ctx, 0x0886F854u, {block, arg, command});
    call(rt, ctx, 0x0886F894u, {mode5, block});
}

// Releases the two owned objects at self+4 and self+8 (virtual 0x2C, field cleared), runs 0x08880874(self), releases the shared block at self+0x34,
// stores the vtable 0x08CBF368 at self+0x20, releases the block at self+0x18 and then the one at self+0x10 (its destroy is a tail call).
void func_08880BAC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 last;
    u32 table;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 first = word(rt, self + 4u);
        if (first != 0u) {
            call_virtual(rt, ctx, first, 0x2Cu, {first});
            put(rt, self + 4u, 0u);
        }
        const u32 second = word(rt, self + 8u);
        if (second != 0u) {
            call_virtual(rt, ctx, second, 0x2Cu, {second});
            put(rt, self + 8u, 0u);
        }
        call(rt, ctx, 0x08880874u, {self});
        release_block(rt, ctx, word(rt, self + 0x34u));
        const u32 block = word(rt, self + 0x18u);
        put(rt, self + 0x20u, 0x08CBF368u);
        give(ctx, 0x08CBF368u);
        release_block(rt, ctx, block);
        last = word(rt, self + 0x10u);
        if (last == 0u) return;
        if (!count_down(rt, ctx, last + 4u)) return;
        call_virtual(rt, ctx, last, 8u, {last});
        if (!count_down(rt, ctx, last + 8u)) return;
        table = word(rt, last);
        give(ctx, table);
    }
    tail_call(ctx, word(rt, table + 0xCu), {last});
}

// (dest, src): copies the four floats at src+0x10..+0x1C to dest+0..+0xC, calls 0x08B4A7EC(dest, a stack block holding the floats at
// src+0x30..+0x38 and a zero word) and stores the negated result at dest+0xC.
void func_088822CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    const u32 dest = argument(ctx, 0);
    const u32 src = argument(ctx, 1);
    give(ctx, src);
    put_float(rt, dest, float_at(rt, src + 0x10u));
    put_float(rt, dest + 4u, float_at(rt, src + 0x14u));
    put(rt, frame.at(0xCu), 0u);
    put_float(rt, dest + 8u, float_at(rt, src + 0x18u));
    put_float(rt, dest + 0xCu, float_at(rt, src + 0x1Cu));
    const float z = float_at(rt, src + 0x38u);
    const float x = float_at(rt, src + 0x30u);
    const float y = float_at(rt, src + 0x34u);
    put_float(rt, frame.at(8u), z);
    put_float(rt, frame.at(0u), x);
    put_float(rt, frame.at(4u), y);
    const float result = -call_float(rt, ctx, 0x08B4A7ECu, {dest, frame.at(0u)});
    put_float(rt, dest + 0xCu, result);
    give_float(ctx, result);
}

// Detaches the object (a0): when its flag at +0x40 is set, closes and clears its handle at +0x44, clears the entry at
// table + (byte +0x25) * 8 + 0x10 and releases the reference-counted child at its +8, then clears +0x40. +0x18C is always cleared.
void func_088858B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (word(rt, self + 0x40u) != 0u) {
        const u32 handle = word(rt, self + 0x44u);
        if (handle != 0u) {
            call(rt, ctx, 0x08BA5FA0u, {word(rt, self + 0x40u), handle, 0x08884EF0u});
            put(rt, self + 0x44u, 0u);
        }
        const u32 table = word(rt, self + 0x68u);
        const u32 offset = u8_at(rt, table + 0x25u) * 8u + 0x10u;
        const u32 slot = table + offset;
        const u32 child = word(rt, slot + 8u);
        put(rt, slot + 4u, 0u);
        put(rt, slot + 8u, 0u);
        give(ctx, offset);
        release_block(rt, ctx, child);
        put(rt, self + 0x40u, 0u);
    }
    put(rt, self + 0x18Cu, 0u);
}

} // namespace st_0886ECD4
} // namespace gt::game

GT_DECOMP(0x0886ECD4u, gt::game::st_0886ECD4::func_0886ECD4, gt::ReturnKind::Word);
GT_DECOMP(0x08880BACu, gt::game::st_0886ECD4::func_08880BAC, gt::ReturnKind::Word);
GT_DECOMP(0x088822CCu, gt::game::st_0886ECD4::func_088822CC, gt::ReturnKind::Word);
GT_DECOMP(0x088858B0u, gt::game::st_0886ECD4::func_088858B0, gt::ReturnKind::Word);
