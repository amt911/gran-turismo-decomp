// Main-session batch 3571: functions no game route reaches, structured C from tools.disasm, to be verified by formal proof
// (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "gt/game/hot_v2.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3571_p15 {
namespace {

using namespace gt::game::hot;
using gt::game::hot_v2::decrement_reaches_zero;
using gt::game::hot_v2::release_holder;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}

// s0-s7, fp and f20 as the original saves them: restored when the body ends.
struct Saved {
    AllegrexContext &ctx;
    u32 s[8];
    u32 fp;
    float f20;
    explicit Saved(AllegrexContext &c) : ctx(c), fp(c.gpr[30]), f20(c.fpr[20]) {
        for (unsigned i = 0; i < 8u; ++i) s[i] = c.gpr[16u + i];
    }
    ~Saved() {
        for (unsigned i = 0; i < 8u; ++i) ctx.gpr[16u + i] = s[i];
        ctx.gpr[30] = fp;
        ctx.fpr[20] = f20;
    }
};

// Destructor: releases the objects of the pointer list at +0x24 from the back, then the list and the other members.

// Destructor: drops two reference-counted strings (+0x2C, +0x28) and the vector at +0x1C.

// Reads items from the source in a1 into a temporary string until it answers -1 or 0x7D ('}').

// Destroys the object *a0 points to: releases the holders of its array at +0x830 from the back, then its members.

// Converts the count at +0x14 and the object's virtual +0x4C answer to float, runs 08B67720 on them and stores the result in a1.

// Releases the holders at +0x18 and +0x10; the last virtual of the second one is a tail call.

// Per row: row[i] = 0.25 * (sum of squares of the row's samples) + 0.75 * row[i]; then the peak magnitude of the samples goes
// to t1 and 08B49D7C of the mean of the rows to t2.

// Forwards to 08B01D1C with eight register and four stack arguments; when a3 >= t3 the two ranges are passed swapped, with a
// value built from the fourth stack argument.
void func_08B01F0C(Runtime &rt, AllegrexContext &ctx) {
    const u32 a0 = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 a3 = ctx.gpr[7];
    const u32 t0 = ctx.gpr[8];
    const u32 t1 = ctx.gpr[9];
    const u32 t2 = ctx.gpr[10];
    const u32 t3 = ctx.gpr[11];
    const u32 stack = ctx.gpr[29];
    GuestFrame frame(ctx, 0x50u);
    // s0-s7, fp and ra live in the frame, as in the original: the epilogue reloads them from there. No loops.
    put(rt, frame.at(0x20u), ctx.gpr[16]);
    put(rt, frame.at(0x40u), ctx.gpr[30]);
    put(rt, frame.at(0x3Cu), ctx.gpr[23]);
    put(rt, frame.at(0x38u), ctx.gpr[22]);
    put(rt, frame.at(0x34u), ctx.gpr[21]);
    put(rt, frame.at(0x30u), ctx.gpr[20]);
    put(rt, frame.at(0x2Cu), ctx.gpr[19]);
    put(rt, frame.at(0x28u), ctx.gpr[18]);
    put(rt, frame.at(0x24u), ctx.gpr[17]);
    put(rt, frame.at(0x44u), ctx.gpr[31]);
    const u32 swapped = (a2 ^ 2u) != 0u ? (a2 ^ 1u) : a2;
    ctx.gpr[16] = swapped;
    ctx.gpr[23] = t2;
    ctx.gpr[22] = t1;
    ctx.gpr[21] = t0;
    ctx.gpr[20] = a3;
    ctx.gpr[19] = t3;
    ctx.gpr[18] = a1;
    ctx.gpr[17] = a0;
    const u32 first = word(rt, stack);
    ctx.gpr[30] = first;
    const u32 last = word(rt, stack + 0xCu);
    if (static_cast<s32>(a3) < static_cast<s32>(t3)) {
        const u32 second = word(rt, stack + 4u);
        put(rt, frame.at(0u), first);
        put(rt, frame.at(4u), second);
        const u32 third = word(rt, stack + 8u);
        put(rt, frame.at(0xCu), last);
        put(rt, frame.at(8u), third);
        ctx.gpr[2] = last;
        ctx.gpr[3] = third;
        call(rt, ctx, 0x08B01D1Cu, {a0, a1, a2, a3, t0, t1, t2, t3});
    } else {
        const u32 made = call(rt, ctx, 0x08C46D64u, {last});
        put(rt, frame.at(0x10u), made);
        call(rt, ctx, 0x08BAE364u, {frame.at(0x14u), made});
        const u32 built = frame.at(0x14u);
        const u32 second = word(rt, stack + 4u);
        const u32 third = word(rt, stack + 8u);
        put(rt, frame.at(0u), t0);
        put(rt, frame.at(4u), t1);
        put(rt, frame.at(8u), t2);
        put(rt, frame.at(0xCu), built);
        ctx.gpr[2] = built;
        call(rt, ctx, 0x08B01D1Cu, {a0, a1, swapped, t3, first, second, third, a3});
    }
    ctx.gpr[31] = word(rt, frame.at(0x44u));
    ctx.gpr[30] = word(rt, frame.at(0x40u));
    ctx.gpr[23] = word(rt, frame.at(0x3Cu));
    ctx.gpr[22] = word(rt, frame.at(0x38u));
    ctx.gpr[21] = word(rt, frame.at(0x34u));
    ctx.gpr[20] = word(rt, frame.at(0x30u));
    ctx.gpr[19] = word(rt, frame.at(0x2Cu));
    ctx.gpr[18] = word(rt, frame.at(0x28u));
    ctx.gpr[17] = word(rt, frame.at(0x24u));
    ctx.gpr[16] = word(rt, frame.at(0x20u));
}

// Builds a string from the name 0x08CA6654, passes the argument to the object it names and hands the result to a0 (returned).

// Walks the null-terminated list at a1, building a 0x3C-byte record per entry; answers the flag byte pointer (a2) of the first
// entry whose record starts with 0, else 0.

} // namespace
} // namespace new_batch_main_3571_p15
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3571_p15::name, gt::ReturnKind::Word)
NEWM(0x08B01F0Cu, func_08B01F0C);
