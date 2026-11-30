// Main-session batch 294: functions the extra seeds emitted but the gate could not compare with useful inputs (the
// input shapes are as much of the work as the code). Structured C written from tools.disasm only, unverified until the
// synthetic gate runs: the shapes for the pointers each function dereferences are in
// /tmp/claude-1000/shapes_main294.txt (the same lines go into config/synth_shapes.txt).
//
// Written (2 of the 3 candidates): func_089823F8 (the 21-state driver) and func_08B67E04 (the soft-float
// arc-sine-shaped routine; it takes no pointer, so its shape line only says that). Left unwritten:
// 0x08C5C4B4 (495 instructions) — a variadic routine: it spills a3 / t0 / t3 into its frame at fp+0x24 / +0x28 /
// +0x2C and reads them back as arguments (08C5C588 sets bit 2 of the word *t3), builds a variable-size local array
// with `subu sp, sp, align16(4*t1 + 0x1E)` (its base stored at fp+0x30) and drives three iterator objects through
// their vtable slots +0x24 / +0x28 with -1 end sentinels. Reproducing that needs the frame layout and the alloca
// exactly (the spilled words are read as argument storage) and a reading of the iterator protocol that I could not
// make with confidence without a gate to check it — skipping it is cheaper than a draft the gate has to disprove.
//
// Conventions as in the other batch files: the delay slot of a `jal` runs BEFORE the call, the callee-saved registers
// are never written here (the original restores them), `$f20`-`$f23` are locals, and v0 / v1 / f0 are left as the
// original leaves them on every path (call_keep copies a callee's three results into the context, like the jal does).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_294 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// v0 / v1 / f0 of a callee are what the instruction after its jal sees; a callee that sets no v0 hands the previous
// one on, which call_guest reproduces by starting it with the caller's own registers.
inline GuestResult call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                             std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
inline u32 call_keep(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {}).v0;
}
// The same without float arguments, for the callers that read v1 too.
inline GuestResult call_full(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    return call_keep(rt, ctx, target, arguments, {});
}

inline s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
inline void put8(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline u32 add_state(Runtime &rt, u32 self) {
    return static_cast<u32>(signed_byte(rt, self + 0x206u) + 1);
}

// 0x08CF68E8 holds the frame clock object; its +0x20 is the frame length the states 0 and 20 scale by 96.
constexpr u32 kFrameClock = 0x08CF68E8u;
// The empty smart-pointer singleton the release path compares the handle's object against.
constexpr u32 kEmptyHandle = 0x08D74FD0u;

// The handle func_0897F134 writes into the frame slot: the reference is dropped with 08B60804(handle - 4, -1) and,
// when that answers "last reference" (<= 0), 08B8542C(handle - 0xC, scratch) destroys it; the empty handle is never
// released. The scratch word is the frame byte 1 in state 0 and the frame word 0 in state 20, exactly as the asm.
void release_handle(Runtime &rt, AllegrexContext &ctx, u32 handle, u32 scratch) {
    const u32 object = handle - 0xCu;
    if (object == kEmptyHandle) return;
    if (static_cast<s32>(call_keep(rt, ctx, 0x08B60804u, {handle - 4u, 0xFFFFFFFFu})) > 0) return;
    call_keep(rt, ctx, 0x08B8542Cu, {object, scratch});
}

// 0x08982B44 (the tail every state reaches): the sub-timers at +0x21C / +0x228 take 0.1 / 0.3 of the way to the
// values the state stored at +0x214 / +0x218; v0 is the second call's answer (08B29034 answers its `this`).
void step_sub_timers(Runtime &rt, AllegrexContext &ctx, u32 self) {
    call_keep(rt, ctx, 0x08B29034u, {self + 0x21Cu}, {float_at(rt, self + 0x214u), 0.1f});
    call_keep(rt, ctx, 0x08B29034u, {self + 0x228u}, {float_at(rt, self + 0x218u), 0.3f});
}

// 0x089825EC (also 0x089826A8, 0x08982790, 0x08982928 and, after its release, state 0): the timer at +0x23C less
// func_089A8E8C(context), stored back; true when it has gone below zero. func_089A8E8C reads a0 and answers in f0.
bool count_timer(Runtime &rt, AllegrexContext &ctx, u32 self, u32 context) {
    float timer = float_at(rt, self + 0x23Cu);
    timer -= call_keep(rt, ctx, 0x089A8E8Cu, {context}, {}).f0;
    const bool finished = timer < 0.0f;
    put_float(rt, self + 0x23Cu, timer);
    return finished;
}

// States 4, 10 and 11 (0x08982718, 0x08982854, 0x089828C8): the leg value at +0x214 falls by 0x234 * 0x238 * delta
// each frame and is stored back; the answer is whether it has passed -(0x208 [- 0x20C] + addend).
bool leg_passed(Runtime &rt, AllegrexContext &ctx, u32 self, u32 context, bool subtract_width, float addend) {
    const float before = float_at(rt, self + 0x214u);
    float speed = float_at(rt, self + 0x234u) * float_at(rt, self + 0x238u);
    speed *= call_keep(rt, ctx, 0x089A8E8Cu, {context}, {}).f0;
    float limit = float_at(rt, self + 0x208u);
    if (subtract_width) limit -= float_at(rt, self + 0x20Cu);
    limit = -(limit + addend);
    const float moved = before - speed;
    put_float(rt, self + 0x214u, moved);
    return moved < limit;
}

// Shape: reg:a0=struct:576 (the object runs to +0x23C; 0x1EC is the mode word the states compare with 2, 3, 4, 5).
//
// 0x089823F8 (a0 = self, a1 = context, f12 / f13 / f14 = floats): one frame of a 21-state driver over the sub-timers
// at +0x21C / +0x228 (word +0, float +4, float +8 each) and the timers at +0x214 / +0x218 / +0x23C. The state byte
// +0x206 indexes the jump table at 0x08C8BF38 (read from the ELF): 0 -> 0x08982468, 1 -> 0x089825E0,
// 2 -> 0x08982624, 3 -> 0x089826A8, 4 -> 0x08982718, 5 -> 0x08982790, 6 -> 0x089827CC, 7-9 -> 0x08982B3C,
// 10 -> 0x08982854, 11 -> 0x089828C8, 12 -> 0x08982928, 13-19 -> 0x08982B3C, 20 -> 0x08982A38; a state above 0x14
// (signed byte, compared unsigned) goes straight to the tail. f20 is the saved f14 (states 2 and 6), f21 the saved f12
// (state 0's timer) and f23 the saved f13 (the timer states 6 and 11 store).

// --- the soft-float double routines of 0x08B6xxxx-0x08B72xxx (evidence: hot_batch_112 and hot_batch_117 read the same
// four entry points as multiply / add / subtract / divide over (a0, a1) and (a2, a3), the answer in (v0, v1)) ---------

// A double as those helpers take it: the low word in a0 (v0 out), the high word in a1 (v1 out). Every constant is read
// from the ELF's table, as the original's `lui`/`lw` pairs do.
struct Double {
    u32 low;
    u32 high;
};

inline Double double_at(Runtime &rt, u32 address) { return {word(rt, address), word(rt, address + 4u)}; }
inline void give(AllegrexContext &ctx, Double value) {
    ctx.gpr[2] = value.low;
    ctx.gpr[3] = value.high;
}

// 0x08B71328 add
inline Double double_add(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B71328u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B712B0 subtract
inline Double double_sub(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B712B0u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B71394 multiply
inline Double double_mul(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B71394u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B71720 divide
inline Double double_div(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    const GuestResult result = call_full(rt, ctx, 0x08B71720u, {a.low, a.high, b.low, b.high});
    return {result.v0, result.v1};
}
// 0x08B71A90 compare: a negative, zero or positive v0 as in the asm's `bgtz` / `slt` on its answer.
inline s32 double_compare(Runtime &rt, AllegrexContext &ctx, Double a, Double b) {
    return static_cast<s32>(call_keep(rt, ctx, 0x08B71A90u, {a.low, a.high, b.low, b.high}));
}
// 0x08B6E268: the pair (a0, a1 with bit 31 cleared) — the absolute value (hot_batch_101).
inline Double double_abs(Runtime &rt, AllegrexContext &ctx, Double a) {
    const GuestResult result = call_full(rt, ctx, 0x08B6E268u, {a.low, a.high});
    return {result.v0, result.v1};
}
// 0x08B69EBC (188 instructions, masks the exponent with 0x7FF0): the |x| >= 0.5 branch uses it where asin takes the
// square root of its argument. The role is not proven, so it keeps its address.
inline Double helper_08B69EBC(Runtime &rt, AllegrexContext &ctx, Double a) {
    const GuestResult result = call_full(rt, ctx, 0x08B69EBCu, {a.low, a.high});
    return {result.v0, result.v1};
}

// The ten coefficients both polynomials use (0x08CB6660 pS5, +8 pS4, +0x10 pS3, +0x18 pS2, +0x20 pS1, +0x28 pS0,
// +0x30 qS4, +0x38 qS3, +0x40 qS2, +0x48 qS1; 0x08CB6658 the 1.0, 0x08CB66B0 the 0.5): the instructions after each
// call are read below, including the `sub` for the coefficients whose table entry is positive and whose asin term is
// negative. p and q are then p/q's numerator and denominator in the |x| < 0.5 and 0.5 <= |x| < 1 branches.
struct Quotient {
    Double p;
    Double q;
};
Quotient polynomial(Runtime &rt, AllegrexContext &ctx, Double t) {
    Double step = double_mul(rt, ctx, t, double_at(rt, 0x08CB6660u));
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB6668u));
    step = double_mul(rt, ctx, t, step);
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB6670u));
    step = double_mul(rt, ctx, t, step);
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB6678u));
    step = double_mul(rt, ctx, t, step);
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB6680u));
    step = double_mul(rt, ctx, t, step);
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB6688u));
    const Double p = double_mul(rt, ctx, t, step);
    step = double_mul(rt, ctx, t, double_at(rt, 0x08CB6690u));
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB6698u));
    step = double_mul(rt, ctx, t, step);
    step = double_add(rt, ctx, step, double_at(rt, 0x08CB66A0u));
    step = double_mul(rt, ctx, t, step);
    step = double_sub(rt, ctx, step, double_at(rt, 0x08CB66A8u));
    step = double_mul(rt, ctx, t, step);
    const Double q = double_add(rt, ctx, step, double_at(rt, 0x08CB6658u));
    return {p, q};
}

// 0x08B67E04 (a0:a1 = a double, a1 its high word): double -> double, a soft-float routine shaped like the arc sine of
// the C library: |x| == 1 answers x*pio2_hi + x*pio2_lo (0x08CB6640 / 0x08CB6648), |x| > 1 answers (x*x)/(x*x), the
// tiny |x| < 2^-27 answers x itself when huge + x (huge = 1e300 at 0x08CB6650) is above 1.0, |x| < 0.5 and
// 0.5 <= |x| < 1 evaluate the same rational polynomial of t (t = x*x / t = (1 - |x|)*0.5) and differ in what follows:
// x + x*(p/q), or the two branches at 0x08B68160 (|x| > 0.975: pio2_hi - (2*(s + s*(p/q)) - pio2_lo)) and 0x08B68454
// (as written there); both end in 0x08B681D4, which subtracts the result from 0x08CB6640 / 0x08CB66C0 and negates it
// when the argument's sign bit was set (`bgtz $fp`, $fp = the entry a1). The constants live in .rodata and are read
// through word() like the original's loads. No argument is dereferenced: no synthetic shape is needed.

} // namespace
} // namespace new_batch_main_294
} // namespace gt::game

#define MAIN294(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_294::name, gt::ReturnKind::kind)
