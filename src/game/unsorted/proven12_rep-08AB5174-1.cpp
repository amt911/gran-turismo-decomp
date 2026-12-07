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
namespace new_batch_main_3571_p12 {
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
void func_08AB5174(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x30u);
    const u32 vector = self + 0x1Cu;
    const u32 empty = 0x08D74FD0u;
    ctx.gpr[19] = vector;
    ctx.gpr[18] = empty;
    ctx.gpr[16] = self;
    const u32 first = word(rt, self + 0x2Cu);
    put(rt, self, 0x08CD5798u);
    u32 string = first - 0xCu;
    ctx.gpr[17] = string;
    ctx.gpr[2] = 0x08CD5798u;
    if (string != empty) {
        const u32 count = call(rt, ctx, 0x08B60804u, {first - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {string, frame.at(2u)});
    }
    const u32 second = word(rt, self + 0x28u);
    string = second - 0xCu;
    ctx.gpr[17] = string;
    ctx.gpr[2] = second;
    if (empty != string) {
        const u32 count = call(rt, ctx, 0x08B60804u, {second - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {string, frame.at(1u)});
    }
    const u32 data = word(rt, self + 0x1Cu);
    call(rt, ctx, 0x08C2BF24u, {data, word(rt, vector + 4u), frame.at(0u)});
    const u32 begin = word(rt, self + 0x1Cu);
    const u32 limit = word(rt, vector + 8u);
    const u32 bytes = static_cast<u32>(static_cast<s32>(limit - begin) >> 2) << 2;
    ctx.gpr[2] = begin;
    // The asm leaves a1 = bytes and a2 = 4 for the last call (the callee reads a1); when 08A5BC54 runs, its
    // return values in a1/a2 are what the guest left, and ctx carries them.
    ctx.gpr[5] = bytes;
    ctx.gpr[6] = 4u;
    if (begin != 0u) call(rt, ctx, 0x08A5BC54u, {begin, bytes, 4u});
    call(rt, ctx, 0x08A5BB5Cu, {self});
}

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
} // namespace new_batch_main_3571_p12
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3571_p12::name, gt::ReturnKind::Word)
NEWM(0x08AB5174u, func_08AB5174);
