// Structured rewrites of functions from 08B0BB3C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0BB3C {

using namespace gt::game::structured;

// (self, passed, object): starts a load into object (0x08B0C9AC with a header when self's byte +8 is set, else 0x08B0C99C),
// checks object's word +4; reads two 16-byte headers (0x08B0C650), the first must be 0x33627067 byte-swapped and the second
// holds the size; allocates the record 0x08B2B4D8(0x10, size), fills it with the eight header words, reads the payload into
// record+0x20 and runs 0x08B0B1F8(record); stores it at self+4 and clears self. 1 on success, 0 when object+4 is set or a
// read fails (after 0x08B0C778(object)).
void func_08B0BB3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 passed = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    GuestFrame frame(ctx, 0x60u);
    if (u8_at(rt, self + 8u) != 0u) {
        const u32 length = word(rt, self + 0x10u);
        const u32 data = word(rt, self + 0xCu);
        put(rt, frame.at(0x18u), 1u);
        put(rt, frame.at(0x1Cu), data);
        put(rt, frame.at(0x20u), length);
        call(rt, ctx, 0x08B0C9ACu, {object, passed, frame.at(0x18u), length});
    } else {
        call(rt, ctx, 0x08B0C99Cu, {object, passed, 0u, 0u});
    }
    if (word(rt, object + 4u) != 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    put(rt, frame.at(0x10u), frame.at(0x24u));
    put(rt, frame.at(0x14u), 0x10u);
    if (signed_of(call(rt, ctx, 0x08B0C650u, {object, frame.at(0x10u)})) < 0x10 ||
        __builtin_bswap32(word(rt, frame.at(0x24u))) != 0x33627067u) {
        call(rt, ctx, 0x08B0C778u, {object});
        give_pair(ctx, 0u, 0u);
        return;
    }
    put(rt, frame.at(8u), frame.at(0x34u));
    put(rt, frame.at(0xCu), 0x10u);
    if (signed_of(call(rt, ctx, 0x08B0C650u, {object, frame.at(8u)})) < 0x10) {
        call(rt, ctx, 0x08B0C778u, {object});
        give_pair(ctx, 0u, 0u);
        return;
    }
    const u32 record = call(rt, ctx, 0x08B2B4D8u, {0x10u, __builtin_bswap32(word(rt, frame.at(0x3Cu)))});
    const u32 word0 = word(rt, frame.at(0x24u));
    const u32 word1 = word(rt, frame.at(0x28u));
    const u32 word2 = word(rt, frame.at(0x2Cu));
    const u32 word3 = word(rt, frame.at(0x30u));
    const u32 word4 = word(rt, frame.at(0x34u));
    const u32 word5 = word(rt, frame.at(0x38u));
    const u32 word6 = word(rt, frame.at(0x3Cu));
    const u32 word7 = word(rt, frame.at(0x40u));
    put(rt, record + 4u, word1);
    put(rt, record + 8u, word2);
    put(rt, record + 0xCu, word3);
    put(rt, record + 0x10u, word4);
    put(rt, record + 0x14u, word5);
    put(rt, record + 0x18u, word6);
    put(rt, record + 0x1Cu, word7);
    put(rt, record, word0);
    const u32 payload = __builtin_bswap32(word(rt, frame.at(0x3Cu))) - 0x20u;
    put(rt, frame.at(0u), record + 0x20u);
    put(rt, frame.at(4u), payload);
    call(rt, ctx, 0x08B0C650u, {object, frame.at(0u)});
    call(rt, ctx, 0x08B0B1F8u, {record, record});
    put(rt, self + 4u, record);
    put(rt, self, 0u);
    give_pair(ctx, 1u, 1u);
}

// (self, target): runs 0x08B0CC04(temp), then 0x08B0BB3C(self, target, temp); if that answers non-zero runs
// 0x08B0C778(temp) and answers 1, else 0. 0x08B0C808(temp) closes temp; returns the 0/1 answer.
void func_08B0C174(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 target = argument(ctx, 1);
    GuestFrame frame(ctx, 0x130u);
    call(rt, ctx, 0x08B0CC04u, {frame.at(0u)});
    const u32 found = call(rt, ctx, 0x08B0BB3Cu, {self, target, frame.at(0u)});
    u32 answer = 0u;
    if (found != 0u) {
        call(rt, ctx, 0x08B0C778u, {frame.at(0u)});
        answer = 1u;
    }
    call(rt, ctx, 0x08B0C808u, {frame.at(0u)});
    give(ctx, answer);
}

// (phase, priority): answers 0xFFFF; for phase 1 (or 0) with priority 0xFFFF tail-calls 0x08B34DA8 (or 0x08B34DA0)
// with 0x08D47454.
void func_08B0C380(Runtime &rt, AllegrexContext &ctx) {
    const u32 phase = argument(ctx, 0);
    const u32 priority = argument(ctx, 1);
    give(ctx, 0xFFFFu);
    if (phase == 1u) {
        if (priority == 0xFFFFu) tail_call(ctx, 0x08B34DA8u, {0x08D47454u});
        return;
    }
    if (phase == 0u && priority == 0xFFFFu) tail_call(ctx, 0x08B34DA0u, {0x08D47454u});
}

// (self, source): copies the three words of source (when non-null) to self+0x80..0x88 and points self+0x8C at them, else
// clears self+0x8C.
void func_08B0DE84(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 pointer = 0u;
    if (source != 0u) {
        const u32 third = word(rt, source + 8u);
        const u32 first = word(rt, source);
        const u32 second = word(rt, source + 4u);
        put(rt, self + 0x88u, third);
        put(rt, self + 0x80u, first);
        put(rt, self + 0x84u, second);
        pointer = self + 0x80u;
    }
    put(rt, self + 0x8Cu, pointer);
}

// (self): when the delegate at self+0x74 (function at +0x74, object at +0x78) is set, tail-calls it with the object and
// self as a1.
void func_08B0DF18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 callback = word(rt, self + 0x74u);
    if (callback != 0u) tail_call(ctx, callback, {word(rt, self + 0x78u), self});
}

// (self): constructor of the 0xF4-byte object: vtable 0x08CD7C38 at +0, base initialiser 0x08B28D34 on +4, two
// 0x08C4C7E0 sub-objects at +0x3C and +0x5C (each given self as a1), the field defaults, 0x08B0CE58 on +0xA8, more
// defaults up to +0xF4.
void func_08B0E0CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CD7C38u);
    call(rt, ctx, 0x08B28D34u, {self + 4u});
    put(rt, self + 0x30u, 0u);
    put(rt, self + 0x34u, 0u);
    put(rt, self + 0x38u, 0u);
    call(rt, ctx, 0x08C4C7E0u, {self + 0x3Cu, self});
    put(rt, self + 0x48u, 0u);
    put(rt, self + 0x4Cu, 0u);
    put(rt, self + 0x50u, 0u);
    put(rt, self + 0x54u, 0u);
    put(rt, self + 0x58u, 0u);
    call(rt, ctx, 0x08C4C7E0u, {self + 0x5Cu, self});
    put(rt, self + 0x7Cu, 4u);
    put(rt, self + 0x94u, 5u);
    put8(rt, self + 0x68u, 0u);
    put(rt, self + 0x6Cu, 0u);
    put(rt, self + 0x70u, 0u);
    put(rt, self + 0x74u, 0u);
    put(rt, self + 0x78u, 0u);
    put(rt, self + 0x8Cu, 0u);
    put(rt, self + 0x90u, 0u);
    put(rt, self + 0x98u, 0u);
    put(rt, self + 0x9Cu, 0u);
    put(rt, self + 0xA0u, 0u);
    put(rt, self + 0xA4u, 0u);
    call(rt, ctx, 0x08B0CE58u, {self + 0xA8u});
    put(rt, self + 0xF4u, 0u);
    put8(rt, self + 0xE8u, 0u);
    put8(rt, self + 0xE9u, 0u);
    put(rt, self + 0xECu, 0u);
    put(rt, self + 0xF0u, 0u);
}

// (self): like 08B0DF18 for the delegate at self+0x6C (function at +0x6C, object at +0x70).
void func_08B0E498(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 callback = word(rt, self + 0x6Cu);
    if (callback != 0u) tail_call(ctx, callback, {word(rt, self + 0x70u), self});
}

// (self, other): 0x08B34888(self+4); when other's +0x58 is self, bumps self+0x108, runs 0x08B1FBAC on the list at
// self+0xF8 with other+0x5C, copies other's +0xEC into self when non-zero, runs 0x08B1FC48, and if the list is empty
// calls self's virtual +0x24 with the byte at +0x68 (cleared first, kept in a register). Then 0x08B34B24(self+4); when
// the byte was set tail-calls 0x08B0DEB0(self).
void func_08B0E5B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 sub = self + 4u;
    const u32 list = self + 0xF8u;
    const u32 flag_address = other + 0x5Cu;
    call(rt, ctx, 0x08B34888u, {sub});
    u32 value = 0u;
    if (self == word(rt, other + 0x58u)) {
        put(rt, self + 0x108u, word(rt, self + 0x108u) + 1u);
        if (call(rt, ctx, 0x08B1FBACu, {list, flag_address}) != 0u) {
            const u32 extra = word(rt, other + 0xECu);
            if (extra != 0u) put(rt, self + 0xECu, extra);
            call(rt, ctx, 0x08B1FC48u, {list, flag_address});
            if (word(rt, list + 4u) == 0u) {
                value = u8_at(rt, self + 0x68u);
                put8(rt, self + 0x68u, 0u);
                call_virtual(rt, ctx, self, 0x24u, {self});
            }
        }
    }
    call(rt, ctx, 0x08B34B24u, {sub});
    if (value != 0u) tail_call(ctx, 0x08B0DEB0u, {self});
}

// (self): sets self's vtable to 0x08CD7C68 and self+0xF8's to 0x08CD7C98, runs 0x08B1FD74(self+0xF8) and
// 0x08B0DDDC(self), then tail-calls 0x08B64654(self).
void func_08B0E964(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CD7C68u);
        put(rt, self + 0xF8u, 0x08CD7C98u);
        call(rt, ctx, 0x08B1FD74u, {self + 0xF8u});
        call(rt, ctx, 0x08B0DDDCu, {self});
    }
    tail_call(ctx, 0x08B64654u, {self});
}

// (x, y, z): builds a 0x100-byte scratch object at the frame with 0x08B0E0CC, resolves an object with 0x08B0EA48(scratch, x);
// when non-null, 0x08B0DD50(object, y, z) gives the result, then its virtual +0xC(object, 1), virtual +0x10(object) and
// 0x08B0EA58(object) run. 0x08B0DDF0(scratch) closes the scratch; returns the result (0 when object is null).
void func_08B0EB48(Runtime &rt, AllegrexContext &ctx) {
    const u32 x = argument(ctx, 0);
    const u32 y = argument(ctx, 1);
    const u32 z = argument(ctx, 2);
    GuestFrame frame(ctx, 0x110u);
    call(rt, ctx, 0x08B0E0CCu, {frame.at(0u)});
    const u32 object = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), x});
    u32 result = 0u;
    if (object != 0u) {
        result = call(rt, ctx, 0x08B0DD50u, {object, y, z});
        call_virtual(rt, ctx, object, 0xCu, {object, 1u});
        call_virtual(rt, ctx, object, 0x10u, {object});
        call(rt, ctx, 0x08B0EA58u, {object});
    }
    call(rt, ctx, 0x08B0DDF0u, {frame.at(0u)});
    give(ctx, result);
}

// (x, flag): builds a 0x100-byte scratch object at the frame with 0x08B0E0CC, resolves an object with 0x08B0EA48(scratch, x);
// when non-null, stores 8 (flag low byte 0) or 9 at object+0x7C, runs 0x08B0DE3C(object), then reads object+0xA8 as the
// result around 0x08B0EA58(object). 0x08B0DDF0(scratch) closes the scratch; returns the result (0x15 when no object).
void func_08B0F06C(Runtime &rt, AllegrexContext &ctx) {
    const u32 x = argument(ctx, 0);
    const u32 flag = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x110u);
    call(rt, ctx, 0x08B0E0CCu, {frame.at(0u)});
    const u32 object = call(rt, ctx, 0x08B0EA48u, {frame.at(0u), x});
    const u32 kind = flag == 0u ? 8u : 9u;
    u32 result = 0x15u;
    if (object != 0u) {
        put(rt, object + 0x7Cu, kind);
        call(rt, ctx, 0x08B0DE3Cu, {object});
        result = word(rt, object + 0xA8u);
        call(rt, ctx, 0x08B0EA58u, {object});
    }
    call(rt, ctx, 0x08B0DDF0u, {frame.at(0u)});
    give(ctx, result);
}

} // namespace st_08B0BB3C
} // namespace gt::game

GT_DECOMP(0x08B0BB3Cu, gt::game::st_08B0BB3C::func_08B0BB3C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C174u, gt::game::st_08B0BB3C::func_08B0C174, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C380u, gt::game::st_08B0BB3C::func_08B0C380, gt::ReturnKind::Word);
GT_DECOMP(0x08B0DE84u, gt::game::st_08B0BB3C::func_08B0DE84, gt::ReturnKind::Void);
GT_DECOMP(0x08B0DF18u, gt::game::st_08B0BB3C::func_08B0DF18, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E0CCu, gt::game::st_08B0BB3C::func_08B0E0CC, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E498u, gt::game::st_08B0BB3C::func_08B0E498, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E5B8u, gt::game::st_08B0BB3C::func_08B0E5B8, gt::ReturnKind::Word);
GT_DECOMP(0x08B0E964u, gt::game::st_08B0BB3C::func_08B0E964, gt::ReturnKind::Word);
GT_DECOMP(0x08B0EB48u, gt::game::st_08B0BB3C::func_08B0EB48, gt::ReturnKind::Word);
GT_DECOMP(0x08B0F06Cu, gt::game::st_08B0BB3C::func_08B0F06C, gt::ReturnKind::Word);
