// New batch main 2417 (draft, unverified). Functions decompiled from tools.disasm, structured C.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_2417 {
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
s32 signed_byte(Runtime &rt, u32 a) { return static_cast<std::int8_t>(rt.memory().load8(a)); }

// 0x088E06E8(self): gated on func_088DAA84(self); the slot walk over self+0xC0 (stride 0x2F8),
// each slot with a flag at +4 and a per-slot callback. v0 on each exit as the asm:
// 0 (gate closed or loop done), the object self+0x130 (its +0x40/+0x44 nonzero), or the count
// from func_088DAA8C when self+0x660 slot span is below it.
void func_088E06E8(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x40u);
    const u32 self = ctx.gpr[4];

    if (call(rt, ctx, 0x088DAA84u, {self}) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 obj = word(rt, self + 0x130u);
    if ((word(rt, obj + 0x40u) | word(rt, obj + 0x44u)) != 0u) {
        ctx.gpr[2] = obj;
        return;
    }
    const s32 span = (static_cast<s32>(word(rt, self + 0x660u)) - static_cast<s32>(word(rt, self + 0x65Cu))) >> 4;
    const s32 count = static_cast<s32>(call(rt, ctx, 0x088DAA8Cu, {self}));
    if (span < count) {
        ctx.gpr[2] = static_cast<u32>(count);
        return;
    }

    // Pass 1: while index < func_088D9F80(self), call func_088E86D0 on each slot (out words at sp+0, sp+4).
    const u32 table640 = word(rt, self + 0x640u);
    bool run_first = true;
    if (table640 != 0u) {
        run_first = call(rt, ctx, 0x088E5218u, {table640}) != 0u;
    }
    u32 cursor = 0u;
    s32 index = 0;
    if (run_first) {
        for (;;) {
            const s32 n = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
            if (!(index < n)) {
                break;
            }
            const u32 base = word(rt, self + 0xC0u);
            const u32 flag = call(rt, ctx, 0x088E86D0u, {base + cursor, frame.at(0u), frame.at(4u)});
            cursor += 0x2F8u;
            const s32 slot = index;
            index += 1;
            if (flag != 0u) {
                call(rt, ctx, 0x088DC180u,
                     {word(rt, self + 0x130u), static_cast<u32>(slot), word(rt, frame.at(0u)), word(rt, frame.at(4u))});
            }
        }
    }

    // Pass 2: per slot (cursor = slot index, entry = byte offset of the slot), while cursor < func_088D9F80(self).
    cursor = 0u;
    u32 entry = 0u;
    for (;; cursor += 1u, entry += 0x2F8u) {
        const s32 n = static_cast<s32>(call(rt, ctx, 0x088D9F80u, {self}));
        if (!(static_cast<s32>(cursor) < n)) {
            ctx.gpr[2] = 0u;
            return;
        }
        const u32 e = word(rt, self + 0xC0u) + entry;
        if (word(rt, e + 4u) != 1u) {
            continue;
        }
        const u32 obj2 = word(rt, self + 0x130u);
        const u32 s5 = static_cast<u32>(signed_byte(rt, obj2 + cursor + 0x58u));
        const u32 s4 = static_cast<u32>(signed_byte(rt, obj2 + cursor + 0x54u));
        if (call(rt, ctx, 0x088E85E8u, {e}) == 0u) {
            continue;
        }
        if (call(rt, ctx, 0x088E8778u, {e, s5, s4}) == 0u) {
            continue;
        }
        const u32 fp = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), cursor});
        call(rt, ctx, 0x088F8A84u, {word(rt, self + 0x14Cu), cursor, s5});
        const u32 s7 = call(rt, ctx, 0x088F8D58u, {word(rt, self + 0x14Cu), cursor});

        // Virtual call on the object at self+0x148, with the entry picked by s4 (stride 0x2F8).
        const u32 e2 = word(rt, self + 0xC0u) + s4 * 0x2F8u;
        const u32 target = word(rt, self + 0x148u);
        const u32 vt = word(rt, target);
        const u32 method = word(rt, vt + 0x60u);
        const u32 e2_flag = (word(rt, e2 + 0x1Cu) == 1u) ? 1u : 0u;
        const u32 e2_t1 = word(rt, e2 + 0x2Cu);
        call(rt, ctx, method, {target, cursor, e2_flag, s7, s4, e2_t1});

        if (s7 != 0u) {
            const u32 r = call(rt, ctx, 0x088E85C4u, {e});
            const u32 vt7 = word(rt, s7);
            if (r - 4u < 2u) {
                call(rt, ctx, word(rt, vt7 + 0x10u), {s7, 1u});
                call(rt, ctx, word(rt, word(rt, s7) + 0x1Cu), {s7, 1u});
            } else {
                const u32 flag_b = static_cast<u32>(rt.memory().load8(fp + 9u));
                call(rt, ctx, word(rt, vt7 + 0x10u), {s7, flag_b});
                call(rt, ctx, word(rt, word(rt, s7) + 0x1Cu), {s7, 0u});
            }
            rt.memory().store8(s7 + 0xCu, static_cast<std::uint8_t>(1u));
            rt.memory().store8(s7 + 0xBu, static_cast<std::uint8_t>(0u));
        }

        const u32 p = word(rt, self + 0x134u);
        if (p != 0u) {
            const u32 vt3 = word(rt, p);
            call(rt, ctx, word(rt, vt3 + 0x18u), {p, cursor, s5, s4});
        }
    }
}

} // namespace
} // namespace new_batch_main_2417
} // namespace gt::game

#define NEW_MAIN2417(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_2417::name, gt::ReturnKind::kind)
NEW_MAIN2417(0x088E06E8u, func_088E06E8, Word);
