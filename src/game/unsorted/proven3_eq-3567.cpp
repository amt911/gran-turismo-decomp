// New batch main 3567 (draft, for formal proof): functions no game route reaches, written by hand from `tools.disasm` as
// structured C. 0x08B2E620 is left out (setjmp-like: it stores sp into a record).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_3567_p3 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A direct `jal`: afterwards v0 / v1 / f0 are the callee's.
u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}
u32 call_with_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments, float value) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {value});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.v0;
}

// Allegrex `trunc.w.s`: toward zero; NaN and out of range give 0x7FFFFFFF.
s32 trunc_w_s(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<s32>(value);
}

// The callee-saved registers the original uses, restored on exit.
struct Saved {
    AllegrexContext &ctx;
    u32 s0, s1, s2, fp;
    float f20, f21;
    explicit Saved(AllegrexContext &c)
        : ctx(c), s0(c.gpr[16]), s1(c.gpr[17]), s2(c.gpr[18]), fp(c.gpr[30]), f20(c.fpr[20]), f21(c.fpr[21]) {}
    ~Saved() {
        ctx.gpr[16] = s0;
        ctx.gpr[17] = s1;
        ctx.gpr[18] = s2;
        ctx.gpr[30] = fp;
        ctx.fpr[20] = f20;
        ctx.fpr[21] = f21;
    }
};

// ll / sc add of `delta` to the word at `address`; returns the old value. The sc succeeds.
u32 atomic_add(Runtime &rt, u32 address, u32 delta) {
    const u32 old = word(rt, address);
    put(rt, address, old + delta);
    return old;
}

// A string member at self+4 is built from a local one; the local's representation is released unless it is the empty one.
void func_08AA4330(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 empty_rep = 0x08D74FD0u;
    const u32 member = self + 4u;
    const u32 local = frame.at(4u);
    ctx.gpr[17] = empty_rep;
    ctx.gpr[18] = member;
    ctx.gpr[16] = local;
    put(rt, self + 4u, empty_rep + 0xCu);
    put(rt, self, 0u);
    ctx.gpr[2] = empty_rep + 0xCu;
    ctx.gpr[3] = self;
    call(rt, ctx, 0x08B864ECu, {member, 0x80u});
    call(rt, ctx, 0x08AA45F8u, {local});
    call(rt, ctx, 0x08B855E0u, {member, local});
    const u32 data = word(rt, local);
    ctx.gpr[3] = data;
    const u32 rep = data - 0xCu;
    ctx.gpr[16] = rep;
    if (rep != empty_rep) {
        const u32 old_count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(old_count) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    }
}

// Drops one use of the holder: true when it was the last one (v0 = 1, v1 = the counter's address).
bool drop(Runtime &rt, AllegrexContext &ctx, u32 counter) {
    const u32 old = atomic_add(rt, counter, 0xFFFFFFFFu);
    ctx.gpr[3] = counter;
    ctx.gpr[2] = 1u;
    return old == 1u;
}


// Builds a 0x3C-byte value in a local through `build`, then copies it to the result.
void copy_result(Runtime &rt, AllegrexContext &ctx, u32 source, u32 result) {
    u32 from = source;
    u32 to = result;
    for (u32 block = 0u; block < 3u; ++block) {
        const u32 a = word(rt, from);
        const u32 b = word(rt, from + 4u);
        const u32 c = word(rt, from + 8u);
        const u32 d = word(rt, from + 12u);
        put(rt, to, a);
        put(rt, to + 4u, b);
        put(rt, to + 8u, c);
        put(rt, to + 12u, d);
        from += 16u;
        to += 16u;
    }
    const u32 third = word(rt, from + 8u);
    const u32 first = word(rt, from);
    const u32 second = word(rt, from + 4u);
    put(rt, to + 8u, third);
    put(rt, to, first);
    put(rt, to + 4u, second);
    ctx.gpr[3] = first;
    ctx.gpr[2] = result;
}

void func_08B0FC00(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 pair = ctx.gpr[6];
    const u32 flag = ctx.gpr[7] & 0xFFu;
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[17] = result;
    ctx.gpr[16] = frame.at(0x10u);
    const u32 high = word(rt, pair + 4u);
    const u32 low = word(rt, pair);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    call(rt, ctx, 0x08B0F570u, {frame.at(0x10u), a1, frame.at(0u), flag});
    copy_result(rt, ctx, frame.at(0x10u), result);
}

void func_08B0FCA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const u32 a1 = ctx.gpr[5];
    const u32 a2 = ctx.gpr[6];
    const u32 pair = ctx.gpr[7];
    const u32 flag = ctx.gpr[8] & 0xFFu;
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x60u);
    ctx.gpr[17] = result;
    ctx.gpr[16] = frame.at(0x10u);
    const u32 high = word(rt, pair + 4u);
    const u32 low = word(rt, pair);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
    call(rt, ctx, 0x08B0F4E0u, {frame.at(0x10u), a1, a2, frame.at(0u), flag});
    copy_result(rt, ctx, frame.at(0x10u), result);
}

// The size of the stack block the global count asks for: 4 bytes per word, rounded up to 16.
u32 block_size(Runtime &rt) { return ((word(rt, 0x08D4069Cu) << 2) + 0xFu) & ~0xFu; }
u32 clamp_level(u32 value) {
    const s32 level = static_cast<s32>(value);
    if (level < -0x80) return 0xFFFFFF80u;
    return level < 0x80 ? value : 0x80u;
}



// A variadic printer into a 0x400-byte buffer: formats, then hands the text on with the volume scaled to an integer.

// Runs the step at 0x088DA394 while 0x088DA3EC reports work, waiting 1000 between steps while time is left.

// Passes a counted pointer (a local copy of *a1) to 0x0886BB40, then drops the copy.
void func_0886A3A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    Saved saved(ctx);
    GuestFrame frame(ctx, 0x20u);
    const u32 base = word(rt, self + 4u);
    const u32 control = word(rt, source + 4u);
    const u32 pointer = word(rt, source);
    put(rt, frame.at(4u), control);
    put(rt, frame.at(0u), pointer);
    ctx.gpr[2] = base;
    ctx.gpr[3] = pointer;
    if (control != 0u) {
        atomic_add(rt, control + 4u, 1u);
        ctx.gpr[3] = control + 4u;
        ctx.gpr[2] = 1u;
    }
    call(rt, ctx, 0x0886BB40u, {base + 0x4238u, frame.at(0u), control});
    const u32 holder = word(rt, frame.at(4u));
    ctx.gpr[16] = holder;
    ctx.gpr[3] = holder + 4u;
    if (holder == 0u || !drop(rt, ctx, holder + 4u)) return;
    u32 vtable = word(rt, holder);
    ctx.gpr[3] = vtable;
    call_indirect(rt, ctx, word(rt, vtable + 8u), {holder});
    if (!drop(rt, ctx, holder + 8u)) return;
    vtable = word(rt, holder);
    ctx.gpr[3] = vtable;
    call_indirect(rt, ctx, word(rt, vtable + 0xCu), {holder});
}

} // namespace
} // namespace new_batch_main_3567_p3
} // namespace gt::game

#define NEW3567(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3567_p3::name, gt::ReturnKind::kind)
NEW3567(0x08AA4330u, func_08AA4330, Word);
NEW3567(0x08B0FC00u, func_08B0FC00, Word);
NEW3567(0x08B0FCA4u, func_08B0FCA4, Word);
NEW3567(0x0886A3A4u, func_0886A3A4, Word);
