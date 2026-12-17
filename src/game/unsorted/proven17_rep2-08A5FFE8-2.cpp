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
namespace new_batch_main_3571_p17 {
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
void func_08A5FFE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    // The original's spills, written before the first reads (a1/a3 may point into the frame) and reloaded at the end.
    put(rt, frame.at(0x14u), ctx.gpr[17]);
    ctx.gpr[17] = out;
    put(rt, frame.at(0x20u), std::bit_cast<u32>(ctx.fpr[20]));
    put(rt, frame.at(0x18u), ctx.gpr[31]);
    put(rt, frame.at(0x10u), ctx.gpr[16]);
    const auto to_float = [](u32 value) {
        if (static_cast<s32>(value) >= 0) return static_cast<float>(static_cast<s32>(value));
        const float half = static_cast<float>(static_cast<s32>((value & 1u) | (value >> 1)));
        return half + half;
    };
    const u32 total = word(rt, self + 0x14u);
    const float total_float = to_float(total);
    ctx.fpr[20] = total_float;
    ctx.gpr[2] = total;
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    // $a1 is never reloaded between the first calls: each one gets it as the previous callee left it.
    if (object == 0u) {
        const GuestResult reported = call_guest(rt, ctx, 0x08A5BB7Cu, {0x08CB00F8u}, {});
        ctx.gpr[2] = reported.v0;
        ctx.gpr[3] = reported.v1;
        ctx.fpr[0] = reported.f0;
        ctx.gpr[5] = reported.a1;
    }
    const u32 method = word(rt, word(rt, object) + 0x4Cu);
    const GuestResult answer = call_indirect(rt, ctx, method, {object}, {});
    ctx.gpr[5] = answer.a1;
    const u32 part = answer.v0;
    const float part_float = to_float(part);
    const GuestResult ratio = call_guest(rt, ctx, 0x08B67720u, {}, {total_float, part_float});
    ctx.gpr[2] = ratio.v0;
    ctx.gpr[3] = ratio.v1;
    ctx.fpr[0] = ratio.f0;
    ctx.gpr[5] = ratio.a1;
    const float value = ratio.f0;
    const float limit = std::bit_cast<float>(0x4F000000u);
    u32 number = ctx.fpu_float_to_word_ct<1u>(value);
    if (limit <= value) number = static_cast<u32>(ctx.fpu_float_to_word_ct<1u>(value - limit)) | 0x80000000u;
    call(rt, ctx, 0x08A5FA8Cu, {frame.at(0u), number});
    const u32 made = word(rt, frame.at(0u));
    ctx.gpr[5] = made;  // delay slot of the branch: set on both paths
    if (out != frame.at(0u)) {
        const GuestResult stored = call_guest(rt, ctx, 0x08A5BAD8u, {out, made}, {});
        ctx.gpr[2] = stored.v0;
        ctx.gpr[3] = stored.v1;
        ctx.fpr[0] = stored.f0;
        ctx.gpr[5] = stored.a1;
    }
    const GuestResult released = call_guest(rt, ctx, 0x08A5B9ECu, {frame.at(0u)}, {});
    ctx.gpr[2] = released.v0;
    ctx.gpr[3] = released.v1;
    ctx.fpr[0] = released.f0;
    ctx.gpr[5] = released.a1;
    ctx.gpr[31] = word(rt, frame.at(0x18u));
    ctx.gpr[17] = word(rt, frame.at(0x14u));
    ctx.gpr[16] = word(rt, frame.at(0x10u));
    ctx.fpr[20] = std::bit_cast<float>(word(rt, frame.at(0x20u)));
}

// Releases the holders at +0x18 and +0x10; the last virtual of the second one is a tail call.

// Per row: row[i] = 0.25 * (sum of squares of the row's samples) + 0.75 * row[i]; then the peak magnitude of the samples goes
// to t1 and 08B49D7C of the mean of the rows to t2.

// Forwards to 08B01D1C with eight register and four stack arguments; when a3 >= t3 the two ranges are passed swapped, with a
// value built from the fourth stack argument.

// Builds a string from the name 0x08CA6654, passes the argument to the object it names and hands the result to a0 (returned).

// Walks the null-terminated list at a1, building a 0x3C-byte record per entry; answers the flag byte pointer (a2) of the first
// entry whose record starts with 0, else 0.

} // namespace
} // namespace new_batch_main_3571_p17
} // namespace gt::game

#define NEWM(address, name) GT_DECOMP(address, gt::game::new_batch_main_3571_p17::name, gt::ReturnKind::Word)
NEWM(0x08A5FFE8u, func_08A5FFE8);
