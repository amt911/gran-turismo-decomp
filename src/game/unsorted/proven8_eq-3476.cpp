// New batch main-3476 (draft, for the formal proof). Structured C from tools.disasm; every path of each asm is kept.
// Skipped: 08A50400 (calls with a0 left by the previous callee), 089795AC (float arguments), 08B75710 (FPU saves and a
// dynamic stack pop), 08B480C0 (jumps into the middle of other functions).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3476_p8 {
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
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 address, u32 value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }

// A constructor-shaped teardown: the vtable word goes to this, two 4-byte records are filled by calls and then torn down, the list
// head at this+0x74 is released unless it is the empty sentinel, and the members are destroyed in order. The last call is the result.
// 08A8EA78 and 08A8EC08 are the same code at two addresses.
void teardown_chain(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 rec_a = frame.at(0x8u);
    const u32 rec_b = frame.at(0x4u);
    const u32 flag = frame.at(0x1u);
    const u32 half = frame.at(0x2u);

    put(rt, self, 0x08CCD480u);
    call(rt, ctx, 0x08AAE204u, {rec_a, 0x08CF6ED8u});
    if (self + 0x20u != rec_a) call(rt, ctx, 0x08A5BAD8u, {self + 0x20u, word(rt, rec_a)});
    call(rt, ctx, 0x08A5B9ECu, {rec_a});

    call(rt, ctx, 0x08AAE204u, {rec_b, 0x08CF6ED8u});
    if (self + 0x24u != rec_b) call(rt, ctx, 0x08A5BAD8u, {self + 0x24u, word(rt, rec_b)});
    call(rt, ctx, 0x08A5B9ECu, {rec_b});

    const u32 list = word(rt, self + 0x74u);
    const u32 node = list - 0xCu;
    if (node != 0x08D74FD0u) {
        const u32 r = call(rt, ctx, 0x08B60804u, {list - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r) <= 0) call(rt, ctx, 0x08B8542Cu, {node, half});
    }

    call(rt, ctx, 0x08C2AB00u, {self + 0x6Cu});
    call(rt, ctx, 0x08C2AB4Cu, {self + 0x64u});
    call(rt, ctx, 0x08C2AB4Cu, {self + 0x5Cu});
    call(rt, ctx, 0x08C2AB98u, {self + 0x54u});

    const u32 first = word(rt, self + 0x44u);
    call(rt, ctx, 0x08C2AA30u, {first, word(rt, self + 0x48u), flag});
    const u32 first_after = word(rt, self + 0x44u);
    const u32 last = word(rt, self + 0x4Cu);
    if (first_after != 0u) {
        const u32 bytes = static_cast<u32>(static_cast<s32>(last - first) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {first_after, bytes, 4u});
    }
    call(rt, ctx, 0x08C2B458u, {self + 0x3Cu});
    call(rt, ctx, 0x08C2B458u, {self + 0x34u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x30u});
    call(rt, ctx, 0x08C2AF5Cu, {self + 0x28u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x24u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x20u});

    const u32 head = word(rt, self + 0x14u);
    const u32 head_end = word(rt, self + 0x18u);
    call(rt, ctx, 0x08C2AD44u, {head, head_end, frame.at(0x0u)});
    const u32 head_first = word(rt, self + 0x14u);
    if (head_first != 0u) {
        const u32 bytes = static_cast<u32>(static_cast<s32>(word(rt, self + 0x1Cu) - head_first) >> 2) << 2;
        call(rt, ctx, 0x08A5BC54u, {head_first, bytes, 4u});
    }
    call(rt, ctx, 0x08A780B0u, {self});
}


// The lookup-and-store shape of 08988264 (halfword result) and 08987F4C (byte result). Both compare two sorted ranges through
// 08B36170, look up the entries with 08987A74 (0x101 means found), call 08985D80 / 08985D38 for the value and store it at *(this+0xC).
void lookup_store(Runtime &rt, AllegrexContext &ctx, bool halfword) {
    const u32 self = ctx.gpr[4];
    const u32 arg2 = ctx.gpr[5];
    GuestFrame frame(ctx, 0x40u);

    call(rt, ctx, 0x08B88F44u, {frame.at(0x8u), self + 4u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), 0x08CA3960u, frame.at(0x3u)});

    u32 s1 = word(rt, frame.at(0x8u));
    u32 s0 = word(rt, frame.at(0x4u));
    const u32 a3 = word(rt, s1 - 0xCu);
    put(rt, frame.at(0xCu), a3);
    const u32 s3 = s0 - 0xCu;
    const u32 v1 = word(rt, s0 - 0xCu);
    const u32 a2 = v1 < a3 ? 1u : 0u;
    put(rt, frame.at(0x10u), v1);
    const u32 t0 = a2 != 0u ? frame.at(0x10u) : frame.at(0xCu);
    const u32 s2_diff = a3 - v1;
    const u32 r1 = call(rt, ctx, 0x08B36170u, {s1, s0, word(rt, t0), a3});
    const u32 s4 = 0x08D74FD0u;
    const u32 s2 = r1 != 0u ? r1 : s2_diff;
    if (s3 != s4) {
        const u32 r2 = call(rt, ctx, 0x08B60804u, {s0 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r2) <= 0) call(rt, ctx, 0x08B8542Cu, {s3, frame.at(0x2u)});
    }
    s1 = word(rt, frame.at(0x8u));
    s0 = s1 - 0xCu;
    if (s4 != s0) {
        const u32 r3 = call(rt, ctx, 0x08B60804u, {s1 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r3) <= 0) call(rt, ctx, 0x08B8542Cu, {s0, frame.at(0x1u)});
    }
    if (s2 != 0u) return;

    put(rt, frame.at(0x14u), s4 + 0xCu);
    call(rt, ctx, 0x08987A74u, {arg2, frame.at(0x14u)});
    const u32 found = call(rt, ctx, 0x08987A74u, {arg2, frame.at(0x14u)});
    if (found == 0x101u) {
        const u32 entry = word(rt, frame.at(0x14u));
        const u32 dst = word(rt, self + 0xCu);
        if (halfword) {
            const u32 value = call(rt, ctx, 0x08985D80u, {entry});
            put_half(rt, dst, value);
        } else {
            const u32 value = call(rt, ctx, 0x08985D38u, {entry});
            put_byte(rt, dst, value);
        }
    }
    call(rt, ctx, 0x0898682Cu, {arg2, 1u});

    const u32 a14 = word(rt, frame.at(0x14u));
    const u32 s0_end = a14 - 0xCu;
    if (s4 != s0_end) {
        const u32 r5 = call(rt, ctx, 0x08B60804u, {a14 - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(r5) <= 0) call(rt, ctx, 0x08B8542Cu, {s0_end, frame.at(0x0u)});
    }
}


// Copies a record of pointers into another with its base-class offsets (the vtable word at each -0xC), then calls the three
// member functions in the asm order; the last call's result is returned.
void func_08C7A274(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 x = ctx.gpr[5];
    const u32 s7 = ctx.gpr[6];
    const u32 fp = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);

    const u32 p8 = word(rt, x + 0x8u);
    const u32 p4 = word(rt, x + 0x4u);
    const u32 p10 = word(rt, x + 0x10u);
    const u32 off_a = word(rt, p8 - 0xCu);
    put(rt, self + 0x4u, 0u);
    const u32 dst_a = self + off_a;
    const u32 off_b = word(rt, p10 - 0xCu);
    const u32 dst_b = (self + 0x8u) + off_b;
    const u32 off_c = word(rt, p4 - 0xCu);
    const u32 dst_c = self + off_c;
    const u32 a1_value = word(rt, x + 0xCu);
    const u32 t0_value = word(rt, x + 0x14u);
    const u32 t1_value = word(rt, x + 0x18u);
    put(rt, dst_a, a1_value);
    put(rt, dst_b, t0_value);
    put(rt, self, p4);
    put(rt, dst_c, t1_value);
    put(rt, frame.at(0x0u), x + 0x4u);

    const u32 v0 = word(rt, self);
    const u32 v1_value = word(rt, x + 0x1Cu);
    const u32 a0_value = word(rt, v0 - 0xCu);
    put(rt, self + 0x8u, v1_value);
    call(rt, ctx, 0x08C54A7Cu, {self + a0_value, 0u});

    const u32 xv = word(rt, x);
    const u32 a0_x20 = word(rt, x + 0x20u);
    const u32 a1_x24 = word(rt, x + 0x24u);
    const u32 vb = word(rt, xv - 0xCu);
    put(rt, self, xv);
    const u32 dst_e = self + vb;
    put(rt, dst_e, a0_x20);
    put(rt, self + 0x8u, a1_x24);
    call(rt, ctx, 0x08C771D4u, {self + 0xCu, a1_x24});

    const u32 v0_again = word(rt, self);
    const u32 a0_again = word(rt, v0_again - 0xCu);
    call(rt, ctx, 0x08C54A7Cu, {self + a0_again, self + 0xCu});

    const u32 r = call(rt, ctx, 0x08C7835Cu, {self + 0xCu, s7, fp});
    const u32 v0_base = word(rt, self);
    const u32 base = self + word(rt, v0_base - 0xCu);
    if (r == 0u) {
        const u32 flags = word(rt, base + 0x14u) | 4u;
        call(rt, ctx, 0x08C54CFCu, {base, flags});
    } else {
        call(rt, ctx, 0x08C54CFCu, {base, 0u});
    }
}

} // namespace
} // namespace new_batch_main_3476_p8
} // namespace gt::game

#define NEWM(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3476_p8::name, gt::ReturnKind::kind)
NEWM(0x08C7A274u, func_08C7A274, Word);
