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
namespace new_batch_main_3571_p42 {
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

// Builds a string from the name 0x08CA6654, passes the argument to the object it names and hands the result to a0 (returned).

// Walks the null-terminated list at a1, building a 0x3C-byte record per entry; answers the flag byte pointer (a2) of the first
// entry whose record starts with 0, else 0.
void func_08B0ED20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    u32 entry = ctx.gpr[5];
    const u32 flag = ctx.gpr[6];
    const u32 extra = ctx.gpr[7];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0xB0u);
    ctx.gpr[20] = self;
    ctx.gpr[19] = extra;
    ctx.gpr[17] = flag;
    u32 next = word(rt, entry);
    ctx.gpr[2] = next;
    if (next != 0u) {
        ctx.gpr[16] = entry;
        ctx.gpr[21] = frame.at(0x50u);
        ctx.gpr[22] = frame.at(0x10u);
        ctx.gpr[18] = frame.at(0x80u);
        do {
            rt.memory().store8(flag, 0u);
            const u32 item = word(rt, entry);
            put(rt, frame.at(0u), flag);
            put(rt, frame.at(4u), extra);
            put(rt, frame.at(8u), 0u);
            call(rt, ctx, 0x08B23928u, {frame.at(0u), item});
            call(rt, ctx, 0x08B23A70u, {frame.at(0u), self});
            call(rt, ctx, 0x08B0EC60u, {frame.at(0x50u), word(rt, frame.at(0u))});
            u32 from = frame.at(0x50u);
            u32 to = frame.at(0x10u);
            do {
                const u32 w0 = word(rt, from);
                const u32 w1 = word(rt, from + 4u);
                const u32 w2 = word(rt, from + 8u);
                const u32 w3 = word(rt, from + 0xCu);
                put(rt, to, w0);
                from += 0x10u;
                to += 0x10u;
                put(rt, to - 0xCu, w1);
                put(rt, to - 8u, w2);
                put(rt, to - 4u, w3);
            } while (from != frame.at(0x80u));
            const u32 tail2 = word(rt, from + 8u);
            const u32 tail0 = word(rt, from);
            const u32 tail1 = word(rt, from + 4u);
            put(rt, to + 8u, tail2);
            put(rt, to, tail0);
            put(rt, to + 4u, tail1);
            const u32 head = word(rt, frame.at(0x10u));
            entry += 4u;
            ctx.gpr[16] = entry;
            if (head == 0u) {
                ctx.gpr[2] = flag;
                return;
            }
            next = word(rt, entry);
            ctx.gpr[2] = next;
        } while (next != 0u);
    }
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace new_batch_main_3571_p42
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3571_p42::name, gt::ReturnKind::Word)
NEWM(0x08B0ED20u, func_08B0ED20);
