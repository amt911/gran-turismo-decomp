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
namespace new_batch_main_3571_p41 {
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
void func_08A6397C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 list = self + 0x24u;
    ctx.gpr[18] = self;
    ctx.gpr[17] = list;
    put(rt, self, 0x08CCB980u);
    while ((static_cast<s32>(word(rt, list + 4u) - word(rt, self + 0x24u)) >> 2) != 0) {
        const u32 object = word(rt, word(rt, list + 4u) - 4u);
        ctx.gpr[16] = object;
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {object, self});
        call_indirect(rt, ctx, word(rt, word(rt, object) + 4u), {object});
        const u32 end = word(rt, list + 4u) - 4u;
        ctx.gpr[2] = end;
        put(rt, list + 4u, end);
    }
    call(rt, ctx, 0x08A72B94u, {word(rt, self + 0x3Cu), self});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x54u});
    call(rt, ctx, 0x08A5B9ECu, {self + 0x4Cu});
    const u32 end = word(rt, list + 4u);
    call(rt, ctx, 0x08C1FBC4u, {word(rt, self + 0x24u), end, frame.at(0u)});
    const u32 limit = word(rt, list + 8u);
    const u32 begin = word(rt, self + 0x24u);
    const s32 capacity = static_cast<s32>(limit - begin) >> 2;
    ctx.gpr[2] = static_cast<u32>(capacity);
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, static_cast<u32>(capacity) << 2, 4u});
    const u32 member = word(rt, self + 0x1Cu);
    if (member != 0u) call(rt, ctx, 0x08A5B930u, {member});
    call(rt, ctx, 0x08A780B0u, {self});
}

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

} // namespace
} // namespace new_batch_main_3571_p41
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3571_p41::name, gt::ReturnKind::Word)
NEWM(0x08A6397Cu, func_08A6397C);
