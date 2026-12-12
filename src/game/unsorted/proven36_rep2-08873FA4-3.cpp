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
namespace new_batch_main_3571_p36 {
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

// ll / sc decrement of the word at `address` (nothing else runs between, so the store succeeds): v1 = the address and
// v0 = 1 afterwards, as the original's `addiu v1, s0, N` and `addiu v0, zero, 1` leave them. True when the count was 1.
u32 drop_count(Runtime &rt, AllegrexContext &ctx, u32 address) {
    const u32 old = word(rt, address);
    put(rt, address, old - 1u);
    ctx.gpr[4] = old;
    ctx.gpr[3] = address;
    ctx.gpr[2] = 1u;
    return old;
}

// jalr to the virtual slot at `offset` of the object, which is the only argument (a0). v0 = its result.
u32 call_virtual(Runtime &rt, AllegrexContext &ctx, u32 object, u32 offset) {
    ctx.gpr[2] = call_indirect(rt, ctx, word(rt, word(rt, object) + offset), {object});
    return ctx.gpr[2];
}

// Releases the holder at +0x18 and then the one at +0x10 of a0. For each: the use count (word +4) that drops from 1 calls
// the object's virtual +8; then the weak count (word +8) that drops from 1 calls its virtual +0xC. For the second holder the
// last virtual is a tail jump (table +0xC, a0 = holder). Every exit restores $ra to the caller's value, as the asm's
// epilogue does, and the v0/v1 values are those the last ll/sc (or the entry) left.
void func_08873FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 ra = ctx.gpr[31];
    const u32 self = ctx.gpr[4];
    u32 holder = 0u;
    u32 target = 0u;
    bool tail = false;
    {
        Saved saved(ctx);
        GuestFrame frame(ctx, 0x10u);
        ctx.gpr[17] = self;
        const u32 first = word(rt, self + 0x18u);
        ctx.gpr[16] = first;
        if (first != 0u && drop_count(rt, ctx, first + 4u) == 1u) {
            call_virtual(rt, ctx, first, 8u);
            if (drop_count(rt, ctx, first + 8u) == 1u) call_virtual(rt, ctx, first, 0xCu);
        }
        holder = word(rt, self + 0x10u);
        ctx.gpr[16] = holder;
        if (holder != 0u && drop_count(rt, ctx, holder + 4u) == 1u) {
            call_virtual(rt, ctx, holder, 8u);
            if (drop_count(rt, ctx, holder + 8u) == 1u) {
                const u32 table = word(rt, holder);
                ctx.gpr[2] = table;
                target = word(rt, table + 0xCu);
                ctx.gpr[25] = target;
                tail = true;
            }
        }
    }
    ctx.gpr[31] = ra;
    if (tail) tail_call(ctx, target, {holder});
}

// Per row: row[i] = 0.25 * (sum of squares of the row's samples) + 0.75 * row[i]; then the peak magnitude of the samples goes
// to t1 and 08B49D7C of the mean of the rows to t2.

// Forwards to 08B01D1C with eight register and four stack arguments; when a3 >= t3 the two ranges are passed swapped, with a
// value built from the fourth stack argument.

// Builds a string from the name 0x08CA6654, passes the argument to the object it names and hands the result to a0 (returned).

// Walks the null-terminated list at a1, building a 0x3C-byte record per entry; answers the flag byte pointer (a2) of the first
// entry whose record starts with 0, else 0.

} // namespace
} // namespace new_batch_main_3571_p36
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3571_p36::name, gt::ReturnKind::Word)
NEWM(0x08873FA4u, func_08873FA4);
