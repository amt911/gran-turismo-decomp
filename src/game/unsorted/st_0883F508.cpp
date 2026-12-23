// Structured rewrites of functions from 0883F508 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0883F508 {

using namespace gt::game::structured;

// When `count` (a1) > 0: takes the object in *slot (a2), asserts it is not null (0x08C9BD48), asks its virtual +0x40
// (with the object as argument), crc32s that word and builds an integer object into a temporary, which replaces
// `self` (a0) unless `self` is the temporary. v0 is left as it was when count <= 0.
void func_088407D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    const u32 slot = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    if (static_cast<s32>(count) > 0) {
        const u32 object = word(rt, slot);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9BD48u});
        const u32 answer = call_virtual(rt, ctx, object, 0x40u, {object});
        const u32 crc_slot = frame.at(4u);
        put(rt, crc_slot, answer);
        const u32 crc = call(rt, ctx, 0x08B29E88u, {0u, crc_slot, 4u});
        const u32 temporary = frame.at(0u);
        call(rt, ctx, 0x08A85B1Cu, {temporary, crc});
        if (self != temporary) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, temporary)});
        call(rt, ctx, 0x08A5B9ECu, {temporary});
    }
}

// Looks up the entry for `key` (a1) and builds its value (0x0888EB74); with count (a2) > 0 the first holder in *holders (a3)
// supplies the value through virtual +0x3C, with count >= 2 the second holder supplies the third argument.
// 0x0888EBF4(entry, value, third) is then assigned into `self` (a0) when it answers non-null.
void func_088424D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 holders = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 holder = frame.at(4u);
    call(rt, ctx, 0x088418B4u, {holder, key});
    const u32 entry_holder = word(rt, holder);
    if (entry_holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C584u});
    const u32 entry = call(rt, ctx, 0x0884177Cu, {entry_holder});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    u32 value = call(rt, ctx, 0x0888EB74u, {entry});
    if (static_cast<s32>(count) > 0) {
        const u32 item = word(rt, holders);
        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C520u});
        value = call_virtual(rt, ctx, item, 0x3Cu, {item});
    }
    u32 third = 0u;
    if (static_cast<s32>(count) >= 2) {
        const u32 item = word(rt, holders + 4u);
        if (item == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9C520u});
        third = call_virtual(rt, ctx, item, 0x3Cu, {item});
    }
    const u32 result = call(rt, ctx, 0x0888EBF4u, {entry, value, third});
    if (result == 0u) return;
    const u32 temporary = frame.at(0u);
    call(rt, ctx, 0x0884F674u, {temporary, result});
    if (self != temporary) call(rt, ctx, 0x08A5BAD8u, {self, word(rt, temporary)});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
}

// Destructor of the object `self` (a0): sets vtable 0x08CBD898, releases the member pair at +0x14 through its first
// member's vtable entry 0, calls 0x08A780B0(self) and tail-calls 0x08A5BC54(self, 0x1C, 4) to free the object.
void func_08843B60(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CBD898u);
        const u32 member = word(rt, self + 0x18u);
        if (member != 0u) {
            const u32 other = word(rt, self + 0x14u);
            call_virtual(rt, ctx, member, 0u, {member, other});
            put(rt, self + 0x18u, 0u);
            put(rt, self + 0x14u, 0u);
        }
        call(rt, ctx, 0x08A780B0u, {self});
    }
    tail_call(ctx, 0x08A5BC54u, {self, 0x1Cu, 4u});
}

// Registers the object's handlers: formats a text into a temporary (0x08B85EB8(text, 0x08C9CA90, frame+1)), passes it to
// the object's virtual +0x108(object, text), releases the text, replaces the weak reference at +0x38 with a fresh handle
// from 0x08A76A94 and registers the event handlers 0x08B8850C, 0x08B87108 and four 0x08B878E8 bindings.
void func_08845F08(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 text = frame.at(4u);
    const u32 virtual_call = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08C9CA90u, frame.at(1u)});
    call(rt, ctx, virtual_call, {object, text});
    const u32 data = word(rt, text);
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B8850Cu, {object, 0x08CF6F14u, 0x08846234u});
    call(rt, ctx, 0x08B87108u, {object, 0x08C9CACCu, 0x08845910u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08C9CAD8u, 0x08845BA8u, 0x08845BA8u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08C9CAE4u, 0x088467D4u, 0x088467D4u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08C9CAF4u, 0x08845CB0u, 0x08845CB0u});
    call(rt, ctx, 0x08B878E8u, {object, 0x08C9CB08u, 0x088464ECu, 0x088464ECu});
}

// Handler `target` (a0) for the key `key` (a1), direction `flag` (a2), `value` (a3): with flag == 0 builds the value list
// (two value objects, then one per bit set in the bit set of the key) and assigns it to `target`; otherwise each entry of
// `value`'s list table (+0x14) through virtual +0x3C sets a bit of the key's bit set.
void func_088464EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 flag = argument(ctx, 2);
    const u32 value = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    if (flag == 0u) {
        const u32 holder = frame.at(8u);
        call(rt, ctx, 0x088458D0u, {holder});
        const u32 object = word(rt, holder);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA90u});
        const u32 chosen = call(rt, ctx, 0x08845798u, {object});
        call(rt, ctx, 0x08A5B9ECu, {holder});
        const u32 bits = call(rt, ctx, 0x08894170u, {chosen});
        const u32 first = frame.at(0x10u);
        call(rt, ctx, 0x08A98C1Cu, {first, 2u});
        const u32 packed = word(rt, bits);
        const u32 sum = u8_at(rt, 0x08CBEC60u + (packed >> 24)) + u8_at(rt, 0x08CBEC60u + ((packed >> 16) & 0xFFu)) +
                        u8_at(rt, 0x08CBEC60u + ((packed >> 8) & 0xFFu)) + u8_at(rt, 0x08CBEC60u + (packed & 0xFFu));
        const u32 second = frame.at(0xCu);
        call(rt, ctx, 0x08A98C1Cu, {second, sum & 0xFFu});
        u32 used = 0u;
        for (s32 bit = 0; bit < 15; ++bit) {
            const u32 mask = word(rt, bits + (static_cast<u32>(bit) >> 5) * 4u);
            if (((mask >> (bit & 31)) & 1u) == 0u) continue;
            const u32 temporary = frame.at(4u);
            const u32 slot = word(rt, word(rt, second) + 0x14u) + used * 4u;
            ++used;
            call(rt, ctx, 0x08A85B1Cu, {temporary, static_cast<u32>(bit)});
            if (slot != temporary) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
            call(rt, ctx, 0x08A5B9ECu, {temporary});
        }
        const u32 head = word(rt, word(rt, first) + 0x14u);
        if (head != second) call(rt, ctx, 0x08A5BAD8u, {head, word(rt, second)});
        if (target != first) call(rt, ctx, 0x08A5BAD8u, {target, word(rt, first)});
        call(rt, ctx, 0x08A5B9ECu, {second});
        call(rt, ctx, 0x08A5B9ECu, {first});
        return;
    }
    const u32 list = frame.at(0xCu);
    call(rt, ctx, 0x08A98674u, {list, value});
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x088458D0u, {holder, key});
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA90u});
    const u32 chosen = call(rt, ctx, 0x08845798u, {object});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    const u32 bits = call(rt, ctx, 0x0889417Cu, {chosen});
    const u32 table = word(rt, word(rt, list) + 0x14u);
    if (word(rt, table) != 0u) {
        const u32 second = frame.at(0x10u);
        call(rt, ctx, 0x08A98674u, {second, table});
        s32 index = 0;
        for (;;) {
            const u32 element = word(rt, second);
            if (element == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB60u});
            const s32 count = static_cast<s32>(word(rt, element + 0x18u) - word(rt, element + 0x14u)) >> 2;
            const u32 offset = static_cast<u32>(index) * 4u;
            const s32 current = index++;
            if (!(current < count)) break;
            const u32 entry = word(rt, word(rt, word(rt, second) + 0x14u) + offset);
            if (entry == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CA54u});
            const u32 bit = call_virtual(rt, ctx, entry, 0x3Cu, {entry});
            if (static_cast<s32>(bit) < 0) continue;
            if (!(static_cast<s32>(bit) < 15)) continue;
            const u32 address = bits + (static_cast<u32>(static_cast<s32>(bit) >> 5) * 4u);
            put(rt, address, word(rt, address) | (1u << (bit & 31)));
        }
        call(rt, ctx, 0x08A5B9ECu, {second});
    }
    call(rt, ctx, 0x08A5B9ECu, {list});
}

// When `count` (a2) > 0: converts the text of a0 and of a3 through 0x08847008/0x08846E50 and hands both results to 0x088D4824.
void func_08847088(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x30u);
    const u32 first = frame.at(4u);
    if (static_cast<s32>(argument(ctx, 2)) > 0) {
        call(rt, ctx, 0x08847008u, {first});
        const u32 first_object = word(rt, first);
        if (first_object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 first_result = call(rt, ctx, 0x08846E50u, {first_object});
        call(rt, ctx, 0x08A5B9ECu, {first});
        const u32 second = frame.at(0u);
        call(rt, ctx, 0x08847008u, {second, argument(ctx, 3)});
        const u32 second_object = word(rt, second);
        if (second_object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
        const u32 second_result = call(rt, ctx, 0x08846E50u, {second_object});
        call(rt, ctx, 0x08A5B9ECu, {second});
        call(rt, ctx, 0x088D4824u, {first_result, second_result});
    }
}

// Converts the text of a1 into a time through 0x08847008/0x08846E50 and 0x088D5D54; with mode (a2) > 0 asks the object in
// *other (a3) for its virtual +0x3C (masked to 16 bits), stores that halfword and sets the time through 0x088D5AC8; otherwise
// builds the value at the halfword of frame+0xA into `output` (a0).
void func_0884AE4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const s32 mode = static_cast<s32>(argument(ctx, 2));
    const u32 other = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 temporary = frame.at(4u);
    call(rt, ctx, 0x08847008u, {temporary, argument(ctx, 1)});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CBBCu});
    const u32 converted = call(rt, ctx, 0x08846E50u, {object});
    call(rt, ctx, 0x08A5B9ECu, {temporary});
    call(rt, ctx, 0x088D5D54u, {converted, frame.at(8u), frame.at(0x0Au), frame.at(0x0Cu)});
    if (mode > 0) {
        const u32 member = word(rt, other);
        if (member == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9CB80u});
        const u32 answer = call_virtual(rt, ctx, member, 0x3Cu, {member}) & 0xFFFFu;
        const u32 first = u16_at(rt, frame.at(8u));
        const u32 third = u16_at(rt, frame.at(0x0Cu));
        give(ctx, answer);
        put16(rt, frame.at(0x0Au), answer);
        call(rt, ctx, 0x088D5AC8u, {converted, first, answer, third});
    } else {
        const u32 temporary_out = frame.at(0u);
        call(rt, ctx, 0x08A85B1Cu, {temporary_out, u16_at(rt, frame.at(0x0Au))});
        if (output != temporary_out) call(rt, ctx, 0x08A5BAD8u, {output, word(rt, temporary_out)});
        call(rt, ctx, 0x08A5B9ECu, {temporary_out});
    }
}

// Initialises the object `self` (a0) after 0x08A76ACC(self): vtable 0x08CBD348, `arg2` (a2) at +0x18, `arg3` (a3) at
// +0x1C, the halfword `arg4` (t0) at +0x20 and a zero halfword at +0x22. v0 is the vtable.
void func_0884C590(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self});
    give(ctx, 0x08CBD348u);
    put(rt, self, 0x08CBD348u);
    put(rt, self + 0x18u, arg2);
    put(rt, self + 0x1Cu, arg3);
    put16(rt, self + 0x20u, arg4);
    put16(rt, self + 0x22u, 0u);
}

// Initialises the object `self` (a0) after 0x08A76ACC(self): vtable 0x08CBD348, the halfword `arg5` (t1) at +0x22, `arg2`
// (a2) at +0x18, `arg3` (a3) at +0x1C and the halfword `arg4` (t0) at +0x20. v0 is the vtable.
void func_0884C664(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    const u32 arg5 = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08A76ACCu, {self});
    give(ctx, 0x08CBD348u);
    put16(rt, self + 0x22u, arg5);
    put(rt, self, 0x08CBD348u);
    put(rt, self + 0x18u, arg2);
    put(rt, self + 0x1Cu, arg3);
    put16(rt, self + 0x20u, arg4);
}

// Builds the element at `out` (a0) from `arg2` (a2), `arg3` (a3) and `arg4` (t0): allocates 0x28 bytes (0x08A5BC20(0x28, 4)),
// constructs it with 0x0884C590(object, 4, arg2, arg3, arg4) and assigns it through 0x08A76AB4(out, &object). v0 is that call's.
void func_0884CC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 arg2 = argument(ctx, 2);
    const u32 arg3 = argument(ctx, 3);
    const u32 arg4 = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08A5BC20u, {0x28u, 4u});
    call(rt, ctx, 0x0884C590u, {object, 4u, arg2, arg3, arg4});
    const u32 temporary = frame.at(0u);
    put(rt, temporary, object);
    call(rt, ctx, 0x08A76AB4u, {out, temporary});
}

} // namespace st_0883F508
} // namespace gt::game

GT_DECOMP(0x088407D0u, gt::game::st_0883F508::func_088407D0, gt::ReturnKind::Word);
GT_DECOMP(0x088424D8u, gt::game::st_0883F508::func_088424D8, gt::ReturnKind::Word);
GT_DECOMP(0x08843B60u, gt::game::st_0883F508::func_08843B60, gt::ReturnKind::Word);
GT_DECOMP(0x08845F08u, gt::game::st_0883F508::func_08845F08, gt::ReturnKind::Word);
GT_DECOMP(0x088464ECu, gt::game::st_0883F508::func_088464EC, gt::ReturnKind::Word);
GT_DECOMP(0x08847088u, gt::game::st_0883F508::func_08847088, gt::ReturnKind::Word);
GT_DECOMP(0x0884AE4Cu, gt::game::st_0883F508::func_0884AE4C, gt::ReturnKind::Word);
GT_DECOMP(0x0884C590u, gt::game::st_0883F508::func_0884C590, gt::ReturnKind::Word);
GT_DECOMP(0x0884C664u, gt::game::st_0883F508::func_0884C664, gt::ReturnKind::Word);
GT_DECOMP(0x0884CC18u, gt::game::st_0883F508::func_0884CC18, gt::ReturnKind::Word);
