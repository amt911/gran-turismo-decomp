// Main-session batch 1569: 30 functions drafted from the asm (tools.disasm), structured C. Draft only, unverified:
// the synthetic gate and sabotage run after this commit. Input shapes: config/synth_shapes.txt-style lines in
// gt-ops/shapes/shapes_main1569.txt. A function that only forwards a0/a1 to a callee has no shape of its own.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1569 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u8 = std::uint8_t;
using u16 = std::uint16_t;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }
s32 signed_half(Runtime &rt, u32 a) { return static_cast<std::int16_t>(rt.memory().load16(a)); }

// wsbw: reverse the four bytes of a word.
u32 bswap32(u32 v) { return (v >> 24) | ((v >> 8) & 0xFF00u) | ((v << 8) & 0xFF0000u) | (v << 24); }

// trunc.w.s: round toward zero, saturating like the FPU (NaN and overflow give the PSP's extremes).
u32 trunc_w_s(float x) {
    if (x != x) return 0x7FFFFFFFu;
    if (x >= 2147483648.0f) return 0x7FFFFFFFu;
    if (x < -2147483648.0f) return 0x80000000u;
    return static_cast<u32>(static_cast<s32>(x));
}

// The vtable slot 0x10 / 0x18 pair: when slot 0x10 answers non-zero that answer is the result; else the object is
// handed on to slot 0x18 (a tail call through the vtable, read after the first call).
void func_08929E4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x10u), {self});
    }
    if (result != 0u) {
        ctx.gpr[2] = result;
        return;
    }
    tail_call(ctx, word(rt, word(rt, self) + 0x18u), {self});
}

// Same as above with slots 0x14 / 0x1C.
void func_08929E9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 result;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call_indirect(rt, ctx, word(rt, word(rt, self) + 0x14u), {self});
    }
    if (result != 0u) {
        ctx.gpr[2] = result;
        return;
    }
    tail_call(ctx, word(rt, word(rt, self) + 0x1Cu), {self});
}

// Two passes over the bytes at +0x168 and +0x169: each is passed to func_0895064C and the answer's low byte stored back.
void func_08950688(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 field = self + i + 0x168u;
        const u32 answer = call(rt, ctx, 0x0895064Cu, {static_cast<u32>(signed_byte(rt, field))});
        rt.memory().store8(field, static_cast<u8>(answer));
    }
}

// Constructor-shaped: the vtable 0x08CCBBA8 is stored at *this, the child at +0x138 (if any) is released through
// 0x08A5B930, the vtable 0x08CCBE00 goes to +0x38, and the work is tail-called to 0x089FC750 with this.
void func_0899A440(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 child = word(rt, self + 0x138u);
    ctx.gpr[2] = child;
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CCBBA8u);
        put(rt, self + 0x38u, 0x08CCBE00u);
        if (child != 0u) call(rt, ctx, 0x08A5B930u, {child});
    }
    tail_call(ctx, 0x089FC750u, {self});
}

// Allocates a 0xC-byte block (func_08A5BC20), stores the flag byte at +8 when the block is non-null, then tail-calls
// func_08B5C078 with (block, this + 0x6C).
void func_08A8C0B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 flag = ctx.gpr[5] & 0xFFu;
    u32 block;
    {
        GuestFrame frame(ctx, 0x10u);
        block = call(rt, ctx, 0x08A5BC20u, {0x0Cu, 4u});
    }
    const u32 at8 = block + 8u;
    ctx.gpr[2] = at8;
    if (at8 != 0u) rt.memory().store8(at8, static_cast<u8>(flag));
    tail_call(ctx, 0x08B5C078u, {block, self + 0x6Cu});
}

// Looks the name up through func_08ADB278; a found object's word at +0x14 plus the argument, unless either is zero.
void func_08ADC17C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x08ADB278u, {self, 0x08C90E98u});
        if (found != 0u) {
            const u32 value = word(rt, found + 0x14u);
            if (value != 0u && arg != 0u) result = value + arg;
        }
    }
    ctx.gpr[3] = result;
    ctx.gpr[2] = result;
}

// Reads the index at +0 and the limit at +8 of the state (unless the byte at +0xC is set); when index+1 < limit the
// callee func_08B20824 is asked, and the answer's negation is the result. Either way the byte-sized result is in a2.
void func_08B20878(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    u32 result = 0u;
    if (rt.memory().load8(self + 0xCu) == 0u) {
        const u32 next = word(rt, self) + 1u;
        result = 1u;
        if (static_cast<s32>(next) < static_cast<s32>(word(rt, self + 8u))) {
            const u32 answer = call(rt, ctx, 0x08B20824u, {self, next});
            result = (answer ^ 1u) & 0xFFu;
        }
    }
    ctx.gpr[6] = result;
    ctx.gpr[2] = result;
}

// Calls func_08B3E73C on 32 consecutive 0x18-byte records from this, then tail-calls func_08B3EAE4 with this.
void func_08B3EB30(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        u32 record = base;
        for (u32 i = 0x20u; i != 0u; --i) {
            call(rt, ctx, 0x08B3E73Cu, {record});
            record += 0x18u;
        }
    }
    tail_call(ctx, 0x08B3EAE4u, {base});
}

// Calls func_08B57E40 and stores its answer at the state block (+0x108 and +0x104). When the state's word at +0xF8 or
// +0xFC is 0x30A, the flag word at +0x6C gains bit 0x800; the answer is that flag word, else the +0xFC word.
void func_08B58464(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 answer = call(rt, ctx, 0x08B57E40u, {ctx.gpr[4]});
    put(rt, kGuState + 0x108u, answer);
    put(rt, kGuState + 0x104u, answer);
    const u32 f8 = word(rt, kGuState + 0xF8u);
    const u32 fc = word(rt, kGuState + 0xFCu);
    if (f8 == 0x30Au || fc == 0x30Au) {
        const u32 flags = word(rt, kGuFlags) | 0x800u;
        put(rt, kGuFlags, flags);
        ctx.gpr[2] = flags;
    } else {
        ctx.gpr[2] = fc;
    }
}

// Checks the four-character magic (byte-swapped word 0x4D4E504C) at the pointer from func_08894B68, then the 0x64 at +4.
void func_08895580(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 p = call(rt, ctx, 0x08894B68u, {ctx.gpr[4]});
    u32 result = 0u;
    if (bswap32(word(rt, p)) == 0x4D4E504Cu && bswap32(word(rt, p + 4u)) == 0x64u) result = 1u;
    ctx.gpr[5] = result;
    ctx.gpr[2] = result;
}

// Stores the vtable 0x08CC3348 at *this, then (if +4 is set) the child gets vtable 0x08CC33A8 and func_08B64654 on it;
// finally *this gets the vtable 0x08CC33C0, which is the result.
void func_088C63A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC3348u);
    const u32 child = word(rt, self + 4u);
    if (child != 0u) {
        put(rt, child, 0x08CC33A8u);
        call(rt, ctx, 0x08B64654u, {child});
    }
    put(rt, self, 0x08CC33C0u);
    ctx.gpr[2] = 0x08CC33C0u;
}
// func_088C63A8 with other constants:
void func_088C6354(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    put(rt, self, 0x08CC3348u);
    const u32 child = word(rt, self + 4u);
    if (child != 0u) {
        put(rt, child, 0x08CC33A8u);
        call(rt, ctx, 0x08B64654u, {child});
    }
    put(rt, self, 0x08CC33C0u);
    ctx.gpr[2] = 0x08CC33C0u;
}

// Asks the object at **this through its vtable slot 0x34; when that answers and the object's byte at +0x525 is set, 1.

// func_08B93CD8(this, a1, sp) first. Then +8 is cleared, and +4 gets the word at *this (after func_08BAFF30 refreshes
// it when the word at that object's -4 is non-negative). Finally func_08AB836C(this).
void func_08AB859C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x20u);
    ctx.gpr[6] = ctx.gpr[29];
    call(rt, ctx, 0x08B93CD8u, {self, a1, ctx.gpr[6]});
    put(rt, self + 8u, 0u);
    u32 v1 = word(rt, self);
    const s32 check = static_cast<s32>(word(rt, v1 - 4u));
    if (check >= 0) {
        call(rt, ctx, 0x08BAFF30u, {self});
        v1 = word(rt, self);
    }
    put(rt, self + 4u, v1);
    call(rt, ctx, 0x08AB836Cu, {self});
}

// Calls func_08ABA314, then walks the global list head 0x08CFFA18 (node +0 = object, +4 = next), calling each object's
// vtable slot 0x14.

// Walks the global list head 0x08D7717C (node +4 = object, +0 = next), calling each object's vtable slot 0x3C with
// (object, low byte of this).
void func_08AB9A08(Runtime &rt, AllegrexContext &ctx) {
    const u32 flag = ctx.gpr[4] & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    ctx.gpr[2] = 0x08D70000u;  // v0 left by the lui of the global's address when the list is empty
    u32 node = word(rt, 0x08D7717Cu);
    while (node != 0u) {
        const u32 obj = word(rt, node + 4u);
        const u32 fn = word(rt, word(rt, obj) + 0x3Cu);
        call_indirect(rt, ctx, fn, {obj, flag});
        node = word(rt, node);
    }
}

// Looks the name up through func_08ADB278; the answer's word at +0x94 is the result. When the out pointer is set, it
// gets 1 if the object's word at +0x8C is 2, else 0.
void func_08ADBB4C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADB278u, {self, 0x08C90E00u});
    u32 result = 0u;
    if (found != 0u) {
        if (out != 0u) put(rt, out, word(rt, found + 0x8Cu) == 2u ? 1u : 0u);
        result = word(rt, found + 0x94u);
    }
    ctx.gpr[2] = result;
}

// func_08B7C830 gets (word +0, a1, word +4) first. Then a byte at buffer(+0) + index is cleared when index < length
// (+4, unsigned), and the tail call goes to func_08B1CB80 with this.
void func_08B1CC6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 index = ctx.gpr[6];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B7C830u, {word(rt, self), ctx.gpr[5], word(rt, self + 4u)});
        const u32 length = word(rt, self + 4u);
        if (index < length) {
            const u32 at = word(rt, self) + index;
            rt.memory().store8(at, 0u);
            ctx.gpr[2] = at;
        }
    }
    tail_call(ctx, 0x08B1CB80u, {self});
}

// Tail-calls func_08B2CE7C with (word +0x5C, word +0x58) when +0x58 is set (called first), then with (+0x5C, +4).
// Without +4, the result is 0.
void func_08B3E5A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 p58 = word(rt, self + 0x58u);
        if (p58 != 0u) call(rt, ctx, 0x08B2CE7Cu, {word(rt, self + 0x5Cu), p58});
    }
    const u32 p4 = word(rt, self + 4u);
    if (p4 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    tail_call(ctx, 0x08B2CE7Cu, {word(rt, self + 0x5Cu), p4});
}

// Clears the state word at 0x08D6CE00-based global (0x0900 bank: -0x3000 / -0x3004 slots) and releases each non-null
// object through func_08B1B99C and func_08B35254.
void func_08B401DC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 first = word(rt, 0x08D69500u);
    put(rt, 0x08D69500u, 0u);
    if (first != 0u) call(rt, ctx, 0x08B1B99Cu, {first});
    const u32 second = word(rt, 0x08D694FCu);
    ctx.gpr[2] = second;
    if (second != 0u) {
        call(rt, ctx, 0x08B35254u, {second});
        put(rt, 0x08D694FCu, 0u);
    }
}

// When the byte at +0x4CC of the object is set, it is cleared and func_088A5A0C runs on this. Then the child at +4 (if
// any) is released through its vtable slot 0 with the word at +0 as argument, and both words are cleared.
void func_088A75A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 obj = word(rt, self);
    const u32 flag = rt.memory().load8(obj + 0x4CCu);
    ctx.gpr[2] = flag;
    if (flag != 0u) {
        rt.memory().store8(obj + 0x4CCu, 0u);
        call(rt, ctx, 0x088A5A0Cu, {self});
    }
    const u32 child = word(rt, self + 4u);
    if (child != 0u) {
        const u32 arg = word(rt, self);
        const u32 fn = word(rt, word(rt, child));
        call_indirect(rt, ctx, fn, {child, arg});
        put(rt, self, 0u);
        put(rt, self + 4u, 0u);
    }
}

// With a non-null object in a1, its vtable slot 0x24 answers a pointer; that pointer's word +0x20 is the tail call's
// argument, with (this + 4, 0x4000) and the target func_08AF1DE0. A null answer returns 0.
void func_088B18D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 obj = ctx.gpr[5];
    if (obj == 0u) return;  // the asm returns with the entry v0
    u32 answer;
    {
        GuestFrame frame(ctx, 0x10u);
        answer = call_indirect(rt, ctx, word(rt, word(rt, obj) + 0x24u), {obj});
        ctx.gpr[5] = self + 4u;
    }
    ctx.gpr[2] = answer;
    if (answer == 0u) return;
    tail_call(ctx, 0x08AF1DE0u, {word(rt, answer + 0x20u), self + 4u, 0x4000u});
}

// The halfword at (this->+0x140 + 2 * index) when index < func_088D9F80(this) (signed), else -1; index < 0 gives -1.
void func_088DB1B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    if (index < 0) {
        ctx.gpr[2] = 0xFFFFFFFFu;
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
    u32 result = 0xFFFFFFFFu;
    if (index < count) {
        const u32 at = word(rt, self + 0x140u) + static_cast<u32>(index) * 2u;
        result = static_cast<u32>(signed_half(rt, at));
    }
    ctx.gpr[2] = result;
}

// The list head at +0x2C: when its first entry exists, the entry's sub-object at +4 has zero at +0x2C and func_08906398
// accepts the entry's +0x34 address, the result is head + 0x6C; else 0.
void func_088FBC40(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = word(rt, self + 0x2Cu);
    u32 result = 0u;
    const u32 first = word(rt, holder);
    if (first != 0u) {
        const u32 p = first + 0x34u;
        if (word(rt, word(rt, first + 4u) + 0x2Cu) == 0u) {
            const u32 accepted = call(rt, ctx, 0x08906398u, {p});
            if (accepted != 0u) result = word(rt, holder) + 0x6Cu;
        }
    }
    ctx.gpr[2] = result;
}

// func_089363FC(this) gives a pointer; func_08936584 is then run on its parts (a0 = that pointer, a1 leftover, a2/a3 =
// the words at +0x40 / +0x44, t0 = the frame). The byte left on the frame at +0x23: 0 or 2 gives 1, else 0.
void func_08934480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 ptr = call(rt, ctx, 0x089363FCu, {self});
    ctx.gpr[8] = ctx.gpr[29];
    call(rt, ctx, 0x08936584u, {ptr, ctx.gpr[5], word(rt, self + 0x40u), word(rt, self + 0x44u)});
    const u32 flag = rt.memory().load8(ctx.gpr[29] + 0x23u);
    const u32 result = (flag == 0u || flag == 2u) ? 1u : 0u;
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}

// func_0893ECA4(this) must answer non-zero; then the float at (word +8)->+0x77C times 8 plus 0.5, truncated toward zero.
void func_08940154(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 ok = call(rt, ctx, 0x0893ECA4u, {self});
    u32 result = 0u;
    if (ok != 0u) {
        const float scale = std::bit_cast<float>(0x41000000u);  // 8.0f
        const float bias = std::bit_cast<float>(0x3F000000u);   // 0.5f
        const float value = float_at(rt, word(rt, self + 8u) + 0x77Cu);
        result = trunc_w_s(psp_mul(value, scale) + bias);
    }
    ctx.gpr[4] = result;
    ctx.gpr[2] = result;
}

// Two-word range at this: func_08C24F04(first, second, sp); then the byte count (end - begin, rounded down to words)
// goes to func_08A5BC54 with a 4-byte alignment when begin is non-null.

// The slot at a1 holds an object (func_08A5BB7C asserts when it is empty); the object's vtable slot 0x5C is called with
// (this, object). The result is this.
void func_08AA274C(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 obj = word(rt, slot);
        if (obj == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
        const u32 fn = word(rt, word(rt, obj) + 0x5Cu);
        call_indirect(rt, ctx, fn, {value, obj});
    }
    ctx.gpr[2] = value;
}

// Same as func_08AA274C with vtable slot 0x0C.
void func_08AA27FC(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 obj = word(rt, slot);
        if (obj == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
        const u32 fn = word(rt, word(rt, obj) + 0x0Cu);
        call_indirect(rt, ctx, fn, {value, obj});
    }
    ctx.gpr[2] = value;
}

// Stores the halfword a2 at the out pointer a1 first; func_08AC287C answers 1 => func_08AC28B8's halfword replaces it.
// Result: 1 when the second call ran, else 0.
void func_08AC29DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x10u);
    rt.memory().store16(out, static_cast<u16>(value));
    const u32 answer = call(rt, ctx, 0x08AC287Cu, {self, out});
    u32 flag = 0u;
    if (answer == 1u) {
        const u32 stored = call(rt, ctx, 0x08AC28B8u, {self, 0u});
        rt.memory().store16(out, static_cast<u16>(stored));
        flag = 1u;
    }
    ctx.gpr[5] = flag;
    ctx.gpr[2] = flag;
}

// Float variant: f12 goes to the out pointer a1 first; func_08AC287C answers 3 => func_08AC28E8's float replaces it.
void func_08AC2A34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    put_float(rt, out, ctx.fpr[12]);
    const u32 answer = call(rt, ctx, 0x08AC287Cu, {self, out});
    u32 flag = 0u;
    if (answer == 3u) {
        call(rt, ctx, 0x08AC28E8u, {self, 0u});
        put_float(rt, out, ctx.fpr[0]);
        flag = 1u;
    }
    ctx.gpr[5] = flag;
    ctx.gpr[2] = flag;
}

}  // namespace
}  // namespace new_batch_main_1569
}  // namespace gt::game

#define NEW1569(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1569::name, gt::ReturnKind::kind)
NEW1569(0x08929E4Cu, func_08929E4C, Word);
NEW1569(0x08929E9Cu, func_08929E9C, Word);
NEW1569(0x08950688u, func_08950688, Word);
NEW1569(0x0899A440u, func_0899A440, Word);
NEW1569(0x08A8C0B4u, func_08A8C0B4, Word);
NEW1569(0x08ADC17Cu, func_08ADC17C, Word);
NEW1569(0x08B20878u, func_08B20878, Word);
NEW1569(0x08B3EB30u, func_08B3EB30, Word);
NEW1569(0x08B58464u, func_08B58464, Word);
NEW1569(0x08895580u, func_08895580, Word);
NEW1569(0x088C63A8u, func_088C63A8, Word);
NEW1569(0x088C6354u, func_088C6354, Word);
NEW1569(0x08AB859Cu, func_08AB859C, Word);
NEW1569(0x08AB9A08u, func_08AB9A08, Word);
NEW1569(0x08ADBB4Cu, func_08ADBB4C, Word);
NEW1569(0x08B1CC6Cu, func_08B1CC6C, Word);
NEW1569(0x08B3E5A4u, func_08B3E5A4, Word);
NEW1569(0x08B401DCu, func_08B401DC, Word);
NEW1569(0x088A75A0u, func_088A75A0, Word);
NEW1569(0x088B18D8u, func_088B18D8, Word);
NEW1569(0x088DB1B0u, func_088DB1B0, Word);
NEW1569(0x088FBC40u, func_088FBC40, Word);
NEW1569(0x08934480u, func_08934480, Word);
NEW1569(0x08940154u, func_08940154, Word);
NEW1569(0x08AA274Cu, func_08AA274C, Word);
NEW1569(0x08AA27FCu, func_08AA27FC, Word);
NEW1569(0x08AC29DCu, func_08AC29DC, Word);
NEW1569(0x08AC2A34u, func_08AC2A34, Word);
