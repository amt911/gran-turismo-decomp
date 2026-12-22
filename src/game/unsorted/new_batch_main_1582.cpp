// New batch main-1582 (main-session drafts, unverified). Structured C from tools.disasm: named locals, G[n] only at the call boundary,
// v0 as the asm on every exit, delay slots applied before the call or branch they sit in.
// Functions skipped as unsure: 08931350, 08AE1418, 08B1B074, 0893215C, 08B2B55C (they rely on caller-saved registers left by a callee).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_1582 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
u32 half_at(Runtime &rt, u32 address) { return rt.memory().load16(address); }
void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

// Object with a vtable: vt = [obj]; the slot is read at vt + offset.

void func_08915C38(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4], a1 = ctx.gpr[5], a2 = ctx.gpr[6], a3 = ctx.gpr[7];
    bool tail = false;
    u32 result = 0;
    {
        GuestFrame frame(ctx, 0x10u);
        result = call(rt, ctx, 0x08955300u, {a0, a1, a2, a3});
        const u32 bit = 1u << (byte_at(rt, result + 0xE9u) & 31u);
        tail = (bit & 0x00200C02u) != 0u;
        if (!tail) {
            put(rt, a2, 0u);
            put(rt, a3, 0x3F800000u);  // 1.0f
            ctx.gpr[2] = 0x00200C02u;
        }
    }
    if (tail) tail_call(ctx, 0x0893BCDCu, {result, a2, a3});
}

void func_08930F10(Runtime &rt, AllegrexContext &ctx) {
    const u32 s1 = ctx.gpr[4];
    const u32 s2 = ctx.gpr[5];
    u32 a0 = 0;
    {
        GuestFrame frame(ctx, 0x10u);
        u32 v0 = call_indirect(rt, ctx, 0x08930170u, {s1, s2, ctx.gpr[6], ctx.gpr[7]});
        u32 v1 = ctx.gpr[3];
        a0 = v0;
        if (v0 == 0xFFFFFFFFu) {
            a0 = s1;
            if (v1 == 0xFFFFFFFFu) {
                v0 = call_indirect(rt, ctx, 0x08930110u, {s1, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
                v1 = ctx.gpr[3];
                a0 = v0;
                if (v0 == 0xFFFFFFFFu) {
                    a0 = 0;
                    if (v1 == 0xFFFFFFFFu) {
                        ctx.gpr[2] = 0u;
                        return;
                    }
                    a0 = v0;
                }
            } else {
                a0 = v0;
            }
        }
        a0 = call_indirect(rt, ctx, 0x08930338u, {a0, v1, s2, ctx.gpr[7]});
    }
    ctx.gpr[2] = a0;
}

// Object with a vtable at the first word: stores its vtable, then a counter-driven walk.

void func_089D9F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    u32 s0 = a2;
    u32 s1 = a1;
    GuestFrame frame(ctx, 0x20u);
    const u32 vt = word(rt, self);
    const u32 flag = byte_at(rt, self + 0x8Cu);
    const u32 s3 = word(rt, vt + 0x1D4u);
    if (flag != 0u) {
        s0 = (a2 < 1u) ? 1u : 0u;
        const u32 n = call_indirect(rt, ctx, word(rt, vt + 0x1C8u), {self, a1, a2, vt});
        s1 = n - a1 - 1u;
    }
    const u32 result = call_indirect(rt, ctx, s3, {self, s1, a2, vt});
    put(rt, result + 8u, s0);
}


void func_08AC27D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 p = ctx.gpr[4];
    const u32 type = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    const u32 obj = word(rt, p);
    const s32 count = static_cast<s32>(call(rt, ctx, 0x08AC26C8u, {p, type, ctx.gpr[6], ctx.gpr[7]}));
    if (count <= 0) {
        ctx.gpr[2] = 0u;
        return;
    }
    if (byte_at(rt, obj + 8u) == type) {
        ctx.gpr[2] = 1u;
        return;
    }
    u32 cursor = obj + 8u;
    s32 n = 0;
    for (;;) {
        const u32 step = byte_at(rt, cursor + 2u);
        ++n;
        cursor += step;
        if (n == count) {
            ctx.gpr[2] = 0u;
            return;
        }
        if (byte_at(rt, cursor) == type) {
            ctx.gpr[2] = 1u;
            return;
        }
    }
}

void func_08ADB988(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 rec = call(rt, ctx, 0x08ADB278u, {a0, 0x08C90DDCu, a2, ctx.gpr[7]});
    if (rec == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 s2 = rec + 0x98u;
    put(rt, rec + 0x8Cu, 2u);
    put(rt, rec + 0x90u, a2);
    call(rt, ctx, 0x08AD89ECu, {s2, a1, 0x100u, ctx.gpr[7]});
    put(rt, rec + 0x94u, s2);
    ctx.gpr[2] = 1u;
}

// The call of the lookup object: the byte flags decide s0.


void func_08A895CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A719F0u, {self, arg, ctx.gpr[6], ctx.gpr[7]});
    put(rt, self, 0x08CCF110u);
    put(rt, self + 0x1Cu, 0x08D74FDCu);
    call(rt, ctx, 0x08B0CC04u, {self + 0x20u});
    put(rt, self + 0x138u, arg);
    put(rt, self + 0x13Cu, 0u);
    put(rt, self + 0x140u, 0u);
    put8(rt, self + 0x144u, 0u);
    if (arg == 0u) {
        call(rt, ctx, 0x08B6461Cu, {0x1000u});
        put8(rt, self + 0x144u, 1u);
        put(rt, self + 0x138u, ctx.gpr[2]);
    }
}

void func_08AFCFEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 first = word(rt, self);
    if (first == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 a3 = word(rt, self + 4u);
        const u32 v1 = word(rt, self + 8u);
        const u32 vt = word(rt, first);
        put(rt, first + 4u, a3);
        put(rt, first + 8u, v1);
        const u32 fn = word(rt, vt + 0x34u);
        call_indirect(rt, ctx, fn, {first, 0u, 0u, a3});
    }
    const u32 obj = word(rt, self);
    const u32 t0 = word(rt, self + 0x18u);
    ctx.gpr[8] = t0;
    const u32 vt2 = word(rt, obj);
    const u32 fn2 = word(rt, vt2 + 0x34u);
    tail_call(ctx, fn2, {obj, word(rt, self + 0xCu), word(rt, self + 0x10u), word(rt, self + 0x14u)});
}



// Walks sixteen bucket heads; each node is (next at +0xC, end at +4): total of (end - node) less 0x10 per node.

void func_088DB348(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 idx = static_cast<s32>(ctx.gpr[5]);
    const u32 flag = ctx.gpr[6] & 0xFFu;
    if (idx < 0) return;
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    s32 limit = 0;
    {
        GuestFrame frame(ctx, 0x10u);
        limit = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self, static_cast<u32>(idx), a2, a3}));
    }
    if (idx >= limit) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 scaled = (static_cast<u32>(idx) * 95u) << 3;
    tail_call(ctx, 0x088E7F48u, {word(rt, self + 0xC0u) + scaled, flag, a2, a3});
}

void func_0891A2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, self, 0x08CC5AE8u);
        const u32 child = word(rt, self + 0x204u);
        if (child != 0u) {
            const u32 vt = word(rt, child);
            call_indirect(rt, ctx, word(rt, vt + 4u), {child});
            put(rt, self + 0x204u, 0u);
        }
        const u32 table = 0x08CC6130u;
        put(rt, self + 0x20Cu, table);
        put(rt, self + 0x3CCu, table);
        put(rt, self + 0x3A0u, table);
        put(rt, self + 0x374u, table);
        put(rt, self + 0x348u, table);
        put(rt, self + 0x31Cu, table);
        put(rt, self + 0x2F0u, table);
        put(rt, self + 0x2C4u, table);
        put(rt, self + 0x294u, table);
        put(rt, self + 0x268u, table);
        put(rt, self + 0x238u, table);
    }
    tail_call(ctx, 0x08925FF8u, {self});
}



void func_08B09E70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 arg = ctx.gpr[5];
    const u32 lock = 0x08D473C0u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B344E0u, {lock});
    const u32 obj = word(rt, self) + 0xD4u;
    if (byte_at(rt, obj + 0x29u) != 0u) {
        const u32 r = call(rt, ctx, 0x08B096DCu, {obj, arg, ctx.gpr[6], ctx.gpr[7]});
        if (r != 0u) {
            put8(rt, obj + 0x28u, 0u);
            call(rt, ctx, 0x08B3457Cu, {lock});
            ctx.gpr[2] = 1u;
            return;
        }
    }
    call(rt, ctx, 0x08B3457Cu, {lock});
    ctx.gpr[2] = 0u;
}

void func_0888843C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0888832Cu, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        const u32 s1 = self + 0x28u;
        put(rt, self, 0x08CC1918u);
        for (u32 block = 0; block < 3u; ++block) {
            const u32 base = s1 + 0xCu * block;
            put(rt, base, 0u);
            put(rt, base + 4u, 0u);
            put(rt, base + 8u, 0u);
        }
        call(rt, ctx, 0x08B1C2BCu, {self + 0x4Cu});
        call(rt, ctx, 0x08BA8600u, {s1, 0x10u});
        call(rt, ctx, 0x08BA8600u, {self + 0x34u, 0x10u});
    }
    tail_call(ctx, 0x08BA8600u, {self + 0x40u, 0x10u});
}
// func_0888843C with other constants:
void func_088883B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x0888832Cu, {self, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        const u32 s1 = self + 0x28u;
        put(rt, self, 0x08CC1918u);
        for (u32 block = 0; block < 3u; ++block) {
            const u32 base = s1 + 0xCu * block;
            put(rt, base, 0u);
            put(rt, base + 4u, 0u);
            put(rt, base + 8u, 0u);
        }
        call(rt, ctx, 0x08B1C2BCu, {self + 0x4Cu});
        call(rt, ctx, 0x08BA8600u, {s1, 0x10u});
        call(rt, ctx, 0x08BA8600u, {self + 0x34u, 0x10u});
    }
    tail_call(ctx, 0x08BA8600u, {self + 0x40u, 0x10u});
}


void func_08AAD678(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x20u);
        for (u32 i = 0; i < 26u; ++i) {
            call(rt, ctx, 0x08A696E4u, {self + 4u * i, ctx.gpr[5], ctx.gpr[6], ctx.gpr[7]});
        }
        put(rt, self + 0x78u, self + 0x6Cu);
        put(rt, self + 0x7Cu, 0u);
        put(rt, self + 0x6Cu, 0u);
        put(rt, self + 0x70u, 0u);
        put(rt, self + 0x74u, self + 0x6Cu);
        put(rt, self + 0x80u, 0u);
        call(rt, ctx, 0x08B28DCCu, {self + 0x84u});
    }
    tail_call(ctx, 0x08AACE40u, {self, 1u});
}


// Reference-count release: decrements the count at +4 and, at one, calls the object's slot 8; then the count at +8 and a tail call to slot 0xC.
void func_0889B624(Runtime &rt, AllegrexContext &ctx) {
    const gt::GuestFrame original_frame(ctx, 0x10u);
    const u32 self = ctx.gpr[4];
    const u32 s0 = word(rt, self + 4u);
    if (s0 == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 old = word(rt, s0 + 4u);
    put(rt, s0 + 4u, old - 1u);
    if (old != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 vt = word(rt, s0);
    call_indirect(rt, ctx, word(rt, vt + 8u), {s0});
    const u32 old2 = word(rt, s0 + 8u);
    put(rt, s0 + 8u, old2 - 1u);
    if (old2 != 1u) {
        ctx.gpr[2] = 1u;
        return;
    }
    const u32 vt2 = word(rt, s0);
    tail_call(ctx, word(rt, vt2 + 0xCu), {s0});
}

}  // namespace
}  // namespace new_batch_main_1582
}  // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_1582::name, gt::ReturnKind::kind)
NEWM(0x08915C38u, func_08915C38, Word);
NEWM(0x08930F10u, func_08930F10, Word);
NEWM(0x089D9F7Cu, func_089D9F7C, Word);
NEWM(0x08AC27D8u, func_08AC27D8, Word);
NEWM(0x08ADB988u, func_08ADB988, Word);
NEWM(0x08A895CCu, func_08A895CC, Word);
NEWM(0x08AFCFECu, func_08AFCFEC, Word);
NEWM(0x088DB348u, func_088DB348, Word);
NEWM(0x0891A2C0u, func_0891A2C0, Word);
NEWM(0x08B09E70u, func_08B09E70, Word);
NEWM(0x0888843Cu, func_0888843C, Word);
NEWM(0x088883B4u, func_088883B4, Word);
NEWM(0x08AAD678u, func_08AAD678, Word);
NEWM(0x0889B624u, func_0889B624, Word);
