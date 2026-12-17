// Main-session batch 3576: functions no route reaches, drafted from tools.disasm for formal proof (tools.equiv).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3576_p42 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0, v1 and f0 in the context as the callee returned them.
GuestResult run(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {},
                std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// The callee-saved registers these functions use: s0-s5 and f20-f22.
struct Saved {
    AllegrexContext &ctx;
    u32 s[6];
    float f[3];
    explicit Saved(AllegrexContext &c)
        : ctx(c), s{c.gpr[16], c.gpr[17], c.gpr[18], c.gpr[19], c.gpr[20], c.gpr[21]},
          f{c.fpr[20], c.fpr[21], c.fpr[22]} {}
    ~Saved() {
        for (int i = 0; i < 6; ++i) ctx.gpr[16 + i] = s[i];
        for (int i = 0; i < 3; ++i) ctx.fpr[20 + i] = f[i];
    }
};


// The null check the smart-pointer dereferences share: the assert is called and the read goes on.
u32 checked(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 message) {
    const u32 object = word(rt, holder);
    ctx.gpr[16] = object;
    if (object == 0u) run(rt, ctx, 0x08A5BB7Cu, {message});
    return object;
}


// The pair (low, high) turned into a double: converted directly when the compare says it is positive, else halved
// (keeping the low bit), converted and added to itself.
GuestResult to_double(Runtime &rt, AllegrexContext &ctx, u32 low, u32 high, u32 zero_low, u32 zero_high) {
    const u32 order = run(rt, ctx, 0x08B6EE4Cu, {low, high, zero_low, zero_high}).v0;
    if (static_cast<s32>(order) > 0) return run(rt, ctx, 0x08B6EE80u, {low, high});
    const u32 carry = high << 31;
    ctx.gpr[6] = carry;
    const u32 half_low = (low & 1u) | (carry | (low >> 1));
    const u32 half_high = high >> 1;
    const GuestResult half = run(rt, ctx, 0x08B6EE80u, {half_low, half_high});
    return run(rt, ctx, 0x08B71328u, {half.v0, half.v1, half.v0, half.v1});
}


void func_08A8DCB8(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kNullSource = 0x08CB1C98u;
    constexpr u32 kEmptyRep = 0x08D74FD0u;
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x40u);
    ctx.gpr[20] = self;
    const u32 present = word(rt, source);
    ctx.gpr[2] = present;
    ctx.gpr[19] = source;
    if (present == 0u) return;
    const u32 member = self + 0x74u;
    ctx.gpr[18] = member;
    run(rt, ctx, 0x08B88F44u, {frame.at(0xCu), member});
    u32 object = word(rt, source);
    ctx.gpr[16] = object;
    // The branch delay slot leaves a1 = object + 0x10 at the assert too.
    if (object == 0u) run(rt, ctx, 0x08A5BB7Cu, {kNullSource, 0x10u});
    run(rt, ctx, 0x08B855E0u, {member, object + 0x10u});
    const u32 current = word(rt, self + 0x74u);
    const u32 other = word(rt, frame.at(0xCu));
    const u32 current_length = word(rt, current - 0xCu);
    ctx.gpr[17] = current_length;
    put(rt, frame.at(0x10u), current_length);
    const u32 other_length = word(rt, other - 0xCu);
    ctx.gpr[16] = other_length;
    const u32 smaller = other_length < current_length ? frame.at(0x14u) : frame.at(0x10u);
    put(rt, frame.at(0x14u), other_length);
    const u32 order = run(rt, ctx, 0x08B36170u, {current, other, word(rt, smaller), smaller}).v0;
    ctx.gpr[21] = frame.at(4u);
    if (order == 0u && current_length == other_length) {
        ctx.gpr[17] = kEmptyRep;
    } else {
        run(rt, ctx, 0x08A9DD14u, {frame.at(4u)});
        const u32 made = word(rt, frame.at(4u));
        ctx.gpr[17] = made;
        ctx.gpr[16] = frame.at(8u);
        if (made == 0u) run(rt, ctx, 0x08A5BB7Cu, {0x08CB1D6Cu});
        run(rt, ctx, 0x08A9CD70u, {frame.at(8u), made, member});
        const u32 text = run(rt, ctx, 0x08A67270u, {frame.at(8u)}).v0;
        run(rt, ctx, 0x08A8C628u, {self, text});
        const u32 chars = word(rt, frame.at(8u));
        ctx.gpr[17] = kEmptyRep;
        const u32 rep = chars - 0xCu;
        ctx.gpr[16] = rep;
        if (rep != kEmptyRep) {
            const u32 count = run(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu}).v0;
            if (static_cast<s32>(count) <= 0) run(rt, ctx, 0x08B8542Cu, {rep, frame.at(1u)});
        }
        run(rt, ctx, 0x08A5B9ECu, {frame.at(4u)});
    }
    object = checked(rt, ctx, source, kNullSource);
    const u32 chars = word(rt, frame.at(0xCu));
    const u32 value = word(rt, object + 0x14u);
    const u32 rep = chars - 0xCu;
    ctx.gpr[16] = rep;
    ctx.gpr[2] = value;
    put(rt, self + 0x78u, value);
    if (rep == kEmptyRep) return;
    const u32 count = run(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu}).v0;
    if (static_cast<s32>(count) <= 0) run(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
}

void copy_pair(Runtime &rt, u32 to, u32 from) {
    rt.memory().store8(to, rt.memory().load8(from));
    rt.memory().store8(to + 1u, rt.memory().load8(from + 1u));
}

// Insert of one two-byte element into a vector {begin, end, capacity end}.


}  // namespace
}  // namespace new_batch_main_3576_p42
}  // namespace gt::game

#define NEW3576(address, name) GT_DECOMP(address, gt::game::new_batch_main_3576_p42::name, gt::ReturnKind::Word)
NEW3576(0x08A8DCB8u, func_08A8DCB8);
