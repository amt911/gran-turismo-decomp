// Structured rewrites of functions from 08B3FE64 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B3FE64 {

using namespace gt::game::structured;

// (self, argument): resets `self` with 0x08B3F838, stores `argument` with 0x08B3F7B4, then tail-calls 0x08B3F7A8(self, 2).
void func_08B3FE64(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
        call(rt, ctx, 0x08B3F838u, {self});
        call(rt, ctx, 0x08B3F7B4u, {self, value});
    }
    tail_call(ctx, 0x08B3F7A8u, {self, 2u});
}

// (self): through the object at self + 0xB0, calls its virtual slots +0x74 and +0x78 with the callbacks 0x08B41AD0 and
// 0x08B447B0 (each with self as third argument), then tail-calls slot +0x6C with 0x08B45EB8 and self.
void func_08B40080(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    u32 target;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        const u32 first = word(rt, self + 0xB0u);
        call_virtual(rt, ctx, first, 0x74u, {first, 0x08B41AD0u, self});
        const u32 second = word(rt, self + 0xB0u);
        call_virtual(rt, ctx, second, 0x78u, {second, 0x08B447B0u, self});
        const u32 object = word(rt, self + 0xB0u);
        target = word(rt, word(rt, object) + 0x6Cu);
    }
    tail_call(ctx, target, {word(rt, self + 0xB0u), 0x08B45EB8u, self});
}

// (self): tail-calls the virtual method at slot +0x20 of `self` with self.
void func_08B40148(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    tail_call(ctx, word(rt, word(rt, self) + 0x20u), {self});
}

// (object): calls the object's +0xB0 virtual slot +0x48 with the word at +0xC0; on 1 it calls slot +0x68 with
// (0x4E21, frame block, 0xC, 1, the word at +0xC0) and stores -1 at +0xC0; on a negative answer it stores -1 at +0xC0
// and 1 at +0xB8. v0 is the answer (or -1), v1 is 1 after the 1 path.
void func_08B408B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x10u}, {31u, 0x14u}});
    const u32 answer = call_virtual(rt, ctx, word(rt, object + 0xB0u), 0x48u, {word(rt, object + 0xB0u), word(rt, object + 0xC0u)});
    if (answer == 1u) {
        const u32 scale = u16_at(rt, object + 0x938u);
        const u32 sub = word(rt, object + 0xB0u);
        put(rt, frame.at(8u), 0u);
        put16(rt, frame.at(8u), scale);
        put(rt, frame.at(0u), 0u);
        put(rt, frame.at(4u), 0u);
        call_virtual(rt, ctx, sub, 0x68u, {sub, 0x4E21u, frame.at(0u), 0xCu, word(rt, object + 0xC0u), 1u});
        put(rt, object + 0xC0u, 0xFFFFFFFFu);
        give(ctx, 0xFFFFFFFFu);
    } else if (signed_of(answer) < 0) {
        put(rt, object + 0xC0u, 0xFFFFFFFFu);
        put8(rt, object + 0xB8u, 1u);
        give(ctx, 0xFFFFFFFFu);
    }
}

// (self, probe, value2, value3, value4, byte5): when virtual slot +0xA4(self) is non-zero and the halfword at probe
// equals slot +0x90(self), calls slot +0x98 of self + 0xB0 with (value2, value3, value4) and answers 1; otherwise when
// the word at probe + 8 is non-negative calls slot +0x68 with (value2, value3, value4, that word, byte5) and answers
// whether it was non-zero. v1 holds the same answer.
void func_08B40950(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 probe = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 value3 = argument(ctx, 3);
    const u32 value4 = argument(ctx, 4);
    const u32 byte5 = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {19u, 0xCu}, {20u, 0x10u}, {21u, 0x14u}, {22u, 0x18u}, {31u, 0x1Cu}});
    if (call_virtual(rt, ctx, self, 0xA4u, {self}) == 0u) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    const u32 key = u16_at(rt, probe);
    const u32 probed = call_virtual(rt, ctx, self, 0x90u, {self});
    if (key == probed) {
        call_virtual(rt, ctx, word(rt, self + 0xB0u), 0x98u, {word(rt, self + 0xB0u), value2, value3, value4});
        give_pair(ctx, 1u, 1u);
        return;
    }
    const u32 limit = word(rt, probe + 8u);
    if (signed_of(limit) < 0) {
        give_pair(ctx, 0u, 0u);
        return;
    }
    const u32 answer = call_virtual(rt, ctx, word(rt, self + 0xB0u), 0x68u,
                                    {word(rt, self + 0xB0u), value2, value3, value4, limit, byte5}) != 0u ? 1u : 0u;
    give_pair(ctx, answer, answer);
}

// (self, probe, value2): calls 0x08B40950 with a three-word zero frame block as the out-record and the constants 4, 0xC, 1.
void func_08B40A40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 probe = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    put(rt, frame.at(8u), value2);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B40950u, {self, probe, 4u, frame.at(0u), 0xCu, 1u});
}

// (self, a1, a2, record, kind): when kind is 0x10, reads the word at record + 8 and stores it at self + 0x944 when it is 0
// or 1 (nothing for other values); v0 is 1.
void func_08B40C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    give(ctx, 0x10u);
    if (argument(ctx, 4) != 0x10u) return;
    const u32 value = word(rt, argument(ctx, 3) + 8u);
    give(ctx, 1u);
    if (value == 0u) {
        put(rt, self + 0x944u, 0u);
        return;
    }
    if (value == 1u) put(rt, self + 0x944u, value);
}

// (self, kind): when kind is 0xC, tail-calls the virtual method at slot +0x40 of self; otherwise returns 0xC.
void func_08B40D30(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0xCu);
    if (argument(ctx, 4) != 0xCu) return;
    const u32 self = argument(ctx, 0);
    tail_call(ctx, word(rt, word(rt, self) + 0x40u), {self});
}

// (self, a1, a2, source, kind): when kind is 0x18, calls 0x08B3F098 on self + 0x8DC with a1 and the words at source + 8 and
// + 0xC; a non-null result gets byte + 5 set to 1 and answers 1. Otherwise answers 0x18.
void func_08B41320(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0) + 0x8DCu;
    const u32 second = argument(ctx, 1);
    const u32 source = argument(ctx, 3);
    const u32 kind = argument(ctx, 4);
    GuestFrame frame(ctx, 0x10u);
    give(ctx, 0x18u);
    if (kind != 0x18u) return;
    const u32 third = word(rt, source + 8u);
    const u32 fourth = word(rt, source + 0xCu);
    const u32 found = call(rt, ctx, 0x08B3F098u, {owner, second, third, fourth});
    if (found == 0u) return;
    give(ctx, 1u);
    put8(rt, found + 5u, 1u);
}

} // namespace st_08B3FE64
} // namespace gt::game

GT_DECOMP(0x08B3FE64u, gt::game::st_08B3FE64::func_08B3FE64, gt::ReturnKind::Word);
GT_DECOMP(0x08B40080u, gt::game::st_08B3FE64::func_08B40080, gt::ReturnKind::Word);
GT_DECOMP(0x08B40148u, gt::game::st_08B3FE64::func_08B40148, gt::ReturnKind::Word);
GT_DECOMP(0x08B408B0u, gt::game::st_08B3FE64::func_08B408B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B40950u, gt::game::st_08B3FE64::func_08B40950, gt::ReturnKind::Word);
GT_DECOMP(0x08B40A40u, gt::game::st_08B3FE64::func_08B40A40, gt::ReturnKind::Word);
GT_DECOMP(0x08B40C18u, gt::game::st_08B3FE64::func_08B40C18, gt::ReturnKind::Word);
GT_DECOMP(0x08B40D30u, gt::game::st_08B3FE64::func_08B40D30, gt::ReturnKind::Word);
GT_DECOMP(0x08B41320u, gt::game::st_08B3FE64::func_08B41320, gt::ReturnKind::Word);
