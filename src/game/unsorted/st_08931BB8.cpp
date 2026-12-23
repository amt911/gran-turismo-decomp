// Structured rewrites of functions from 08931BB8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08931BB8 {

using namespace gt::game::structured;

// Constructor for the object at `self`: installs the vtable 0x08CC67A8, allocates a 0xA0-byte block kept at self+4,
// runs 0x0893168C(self) and finishes in 0x08931B58(self).
void func_08931BB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC67A8u);
        const u32 block = call(rt, ctx, 0x08937AF4u, {0xA0u});
        put(rt, self + 4u, block);
        call(rt, ctx, 0x0893168Cu, {self});
    }
    tail_call(ctx, 0x08931B58u, {self});
}

// Checks the triple (a1, a2, a3) against the object `self` through 0x089363FC and 0x089368DC; when the check passes
// stores a2 at self+0x10 and a3 at self+0x14 and returns 1, otherwise returns 0.
void func_08931CA0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    const u32 handle = call(rt, ctx, 0x089363FCu, {self});
    const u32 ok = call(rt, ctx, 0x089368DCu, {handle, first, second, third});
    u32 answer = 0u;
    if (ok != 0u) {
        put(rt, self + 0x10u, second);
        answer = 1u;
        put(rt, self + 0x14u, third);
    }
    give(ctx, answer);
}

// Runs 0x08931B20 on the arguments, then looks the triple (a2, a3) up in a stack slot; a non-zero lookup result is
// stored at self+0x18 and the function returns 1, otherwise 0.
void func_08931FF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value2 = argument(ctx, 2);
    const u32 value3 = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08931B20u, {self, argument(ctx, 1), value2, value3});
    const u32 handle = call(rt, ctx, 0x089363FCu, {self});
    const u32 found = call(rt, ctx, 0x08936748u, {handle, argument(ctx, 1), value2, value3, frame.at(0u)});
    u32 answer = 0u;
    if (found != 0u) {
        put(rt, self + 0x18u, found);
        answer = 1u;
    }
    give(ctx, answer);
}

// Looks up entry `index` in the table at self+0x18 (when index < 0x0893205C(self) signed) and returns the pair of
// words at entry+0x10 and entry+0x14, or (-1, -1) when the index is out of range.
void func_089320A4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 count = call(rt, ctx, 0x0893205Cu, {self, index});
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (signed_of(index) < signed_of(count)) {
        const u32 entry = word(rt, self + 0x18u) + index * 16u;
        low = word(rt, entry + 0x10u);
        high = word(rt, entry + 0x14u);
    }
    give_pair(ctx, low, high);
}

// Looks up entry `index` in the table at self+0x18 (when index < 0x0893205C(self) signed) and returns the pair of
// words at entry+0x8 and entry+0xC, or (-1, -1) when the index is out of range.
void func_08932100(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 count = call(rt, ctx, 0x0893205Cu, {self, index});
    u32 low = 0xFFFFFFFFu;
    u32 high = 0xFFFFFFFFu;
    if (signed_of(index) < signed_of(count)) {
        const u32 entry = word(rt, self + 0x18u) + index * 16u;
        low = word(rt, entry + 0x8u);
        high = word(rt, entry + 0xCu);
    }
    give_pair(ctx, low, high);
}

// Interpolates a1..a2 at step t0 of a3 (a3 = count): a1 + (t0 - 1) * (a2 - a1) / (a3 - 1) signed; returns a1 when a3 < 2.
void func_089324F8(Runtime &rt, AllegrexContext &ctx) {
    const s32 first = signed_of(argument(ctx, 1));
    const s32 count = signed_of(argument(ctx, 3));
    if (count < 2) {
        give(ctx, static_cast<u32>(first));
        return;
    }
    const s32 index = signed_of(argument(ctx, 4) - 1u);
    const s32 span = signed_of(argument(ctx, 2)) - first;
    const s32 scaled = static_cast<s32>(static_cast<s64>(index) * span);
    give(ctx, static_cast<u32>(first) + static_cast<u32>(quotient(scaled, count - 1)));
}

// Fills a stack record from the object's +0x40/+0x44 pair through 0x089363FC and 0x08936584 and returns 1 when the
// byte at record+0x23 is 7, else 0.
void func_08932644(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = argument(ctx, 0);
    const u32 manager = call(rt, ctx, 0x089363FCu, {self});
    const u32 second = word(rt, self + 0x40u);
    const u32 third = word(rt, self + 0x44u);
    call(rt, ctx, 0x08936584u, {manager, 0u, second, third, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(0x23u)) == 7u ? 1u : 0u);
}

// Fills a stack record from the object's +0x40/+0x44 pair through 0x089363FC and 0x08936584 and returns the byte at
// record+0x24.
void func_089326F4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = argument(ctx, 0);
    const GuestResult keyed = call_full(rt, ctx, 0x089363FCu, {self});
    const u32 second = word(rt, self + 0x40u);
    const u32 third = word(rt, self + 0x44u);
    call(rt, ctx, 0x08936584u, {keyed.v0, keyed.a1, second, third, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(0x24u)));
}

// Fills a stack record from the object's +0x30/+0x34 pair through 0x089363FC and 0x08936584, then passes the record's
// word at +8 and the word at +0x1EC of 0x089363FC() to 0x08937D90.
void func_08932B28(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x90u);
    const u32 self = argument(ctx, 0);
    const u32 manager = call(rt, ctx, 0x089363FCu, {self});
    const u32 second = word(rt, self + 0x30u);
    const u32 third = word(rt, self + 0x34u);
    call(rt, ctx, 0x08936584u, {manager, 0u, second, third, frame.at(0u)});
    const u32 again = call(rt, ctx, 0x089363FCu, {});
    call(rt, ctx, 0x08937D90u, {word(rt, again + 0x1ECu), word(rt, frame.at(8u))});
}

// Fills a stack record from self+0 and self+4; zero returns 0. Otherwise the byte at record+0x15 picks: 1 -> 3,
// 2 -> 2, 0 or 3 -> 0x08932BFC(self, 3 or 0) > 0, anything else 0.
void func_08932C5C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x30u);
        const u32 handle = call(rt, ctx, 0x089363FCu, {self});
        const u32 ok = call(rt, ctx, 0x08936584u, {handle, argument(ctx, 1), word(rt, self), word(rt, self + 4u), frame.at(0u)});
        if (ok != 0u) {
            const u32 kind = u8_at(rt, frame.at(0x15u));
            if (kind == 1u) {
                result = 3u;
            } else if (kind == 2u) {
                result = 2u;
            } else if (kind == 0u || kind == 3u) {
                const u32 probe = call(rt, ctx, 0x08932BFCu, {self, kind == 0u ? 3u : 0u});
                result = signed_of(probe) > 0 ? 1u : 0u;
            } else {
                result = 0u;
            }
        }
    }
    give(ctx, result);
}

// When self+0xB0 and self+0xB4 are both -1 returns -1; otherwise fills a stack record from that pair through
// 0x089363FC and 0x08936584 and returns the record's byte at +2.
void func_089333A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 field_b0 = word(rt, self + 0xB0u);
    if (field_b0 == 0xFFFFFFFFu && word(rt, self + 0xB4u) == field_b0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 handle = call(rt, ctx, 0x089363FCu, {0xFFFFFFFFu});
    const u32 field_b4 = word(rt, self + 0xB4u);
    call(rt, ctx, 0x08936584u, {handle, first, field_b0, field_b4, frame.at(0u)});
    give(ctx, u8_at(rt, frame.at(2u)));
}

} // namespace st_08931BB8
} // namespace gt::game

GT_DECOMP(0x08931BB8u, gt::game::st_08931BB8::func_08931BB8, gt::ReturnKind::Word);
GT_DECOMP(0x08931CA0u, gt::game::st_08931BB8::func_08931CA0, gt::ReturnKind::Word);
GT_DECOMP(0x08931FF0u, gt::game::st_08931BB8::func_08931FF0, gt::ReturnKind::Word);
GT_DECOMP(0x089320A4u, gt::game::st_08931BB8::func_089320A4, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08932100u, gt::game::st_08931BB8::func_08932100, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x089324F8u, gt::game::st_08931BB8::func_089324F8, gt::ReturnKind::Word);
GT_DECOMP(0x08932644u, gt::game::st_08931BB8::func_08932644, gt::ReturnKind::Word);
GT_DECOMP(0x089326F4u, gt::game::st_08931BB8::func_089326F4, gt::ReturnKind::Word);
GT_DECOMP(0x08932B28u, gt::game::st_08931BB8::func_08932B28, gt::ReturnKind::Word);
GT_DECOMP(0x08932C5Cu, gt::game::st_08931BB8::func_08932C5C, gt::ReturnKind::Word);
GT_DECOMP(0x089333A0u, gt::game::st_08931BB8::func_089333A0, gt::ReturnKind::Word);
