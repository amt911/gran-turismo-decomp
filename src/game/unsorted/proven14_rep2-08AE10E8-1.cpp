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
namespace new_batch_main_3567_p14 {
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

void func_08AE10E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 level = ctx.gpr[5];
    const float amount = ctx.fpr[12];
    GuestFrame frame(ctx, 0x40u);
    // The registers are saved in the frame and reloaded from it: sp moves down below, so these slots are memory the
    // callees see (and could write).
    const u32 base = frame.at(0u);
    put(rt, base + 0x1Cu, ctx.gpr[30]);
    ctx.gpr[30] = base;
    put(rt, base + 0x20u, ctx.gpr[31]);
    put(rt, base + 0x18u, ctx.gpr[18]);
    put(rt, base + 0x14u, ctx.gpr[17]);
    put(rt, base + 0x10u, ctx.gpr[16]);
    put(rt, base + 0x30u, std::bit_cast<u32>(ctx.fpr[20]));
    ctx.gpr[17] = level;
    ctx.gpr[16] = self;
    ctx.fpr[20] = amount;
    call(rt, ctx, 0x08AEB808u, {self});
    ctx.gpr[29] -= block_size(rt);
    const u32 buffer = ctx.gpr[29];
    const u32 first = call(rt, ctx, 0x08ADE328u, {buffer, self, 0u});
    // 08ADE328 advances a0 by 4 per entry it stores (and returns that count), leaves a3 at 0, a1 and a2 as passed.
    ctx.gpr[4] = buffer + 4u * first;
    ctx.gpr[5] = self;
    ctx.gpr[6] = 0u;
    ctx.gpr[7] = 0u;
    ctx.gpr[18] = first;
    call(rt, ctx, 0x08AEB82Cu, {ctx.gpr[4]});
    ctx.gpr[16] = buffer;
    const u32 converted = call(rt, ctx, 0x08ADFC5Cu, {clamp_level(level)});
    call_with_float(rt, ctx, 0x08AE0F64u, {buffer, first, converted}, amount);
    ctx.gpr[31] = word(rt, base + 0x20u);
    ctx.gpr[30] = word(rt, base + 0x1Cu);
    ctx.gpr[18] = word(rt, base + 0x18u);
    ctx.gpr[17] = word(rt, base + 0x14u);
    ctx.gpr[16] = word(rt, base + 0x10u);
    ctx.fpr[20] = std::bit_cast<float>(word(rt, base + 0x30u));
}

} // namespace
} // namespace new_batch_main_3567_p14
} // namespace gt::game

#define NEW3567(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_3567_p14::name, gt::ReturnKind::kind)
NEW3567(0x08AE10E8u, func_08AE10E8, Word);
