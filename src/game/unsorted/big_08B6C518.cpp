// New batch (main session 324): functions the synthetic gate could not run with useful inputs until the shapes in
// config/synth_shapes.txt described their arguments. Structured C written from tools.disasm; the shape lines are the
// spec for the generator's cases (one line per function, see the comment by the registration).
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cstdint>

namespace gt::game {
namespace big_08B6C518 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// 0x08B6C518 (a0 = x, a1 = y, a2 = e0, a3 = nx, t0 = prec, t1 = ipio2), 859 instructions.
// The double argument-reduction kernel of the libm (fdlibm's __kernel_rem_pio2, the code behind the double sin, cos and
// tan): x holds the nx 24-bit chunks of the input's mantissa as doubles, e0 is its binary exponent, prec (0..3) how many
// reduced words to answer and ipio2 the bits of 2/pi. v0 = n & 7; y receives two doubles of the reduced argument, three
// for prec 3, and nothing for a prec outside 0..3.
// Evidence for the identity: the 8-double PIo2 table at 0x08C965D0 (read in the fq loop) holds 1.570796251296997,
// 7.549789415861596e-08, 5.390302529957765e-15, ... exactly fdlibm's PIo2, and init_jk at 0x08C96610 is {2, 3, 4, 6}.
// The original has no FPU code: every double operation is a call into the soft-float library (0x08B71328 add,
// 0x08B712B0 sub, 0x08B71394 mul, 0x08B71CE0 int to double, 0x08B71DC8 double to int, 0x08B71B30 ordered compare,
// 0x08B71980 not-equal test, 0x08B6E290 floor, 0x08B6E74C scalbn), and the harness compares those calls, their
// arguments and the frame the callees can see. So each operation here is that call, in the asm's order, and the
// frame slots the asm spills (sp+0x230..0x274: q0, the scale exponent, jv, jx, jz, the pointers, n, ih and the
// loop counters) are written when and with what the asm writes them. The doubles are {low, high} word pairs.
struct D {
    u32 lo;
    u32 hi;
};
D load(Runtime &rt, u32 address) { return {word(rt, address), word(rt, address + 4u)}; }
void store(Runtime &rt, u32 address, D value) {
    put(rt, address, value.lo);
    put(rt, address + 4u, value.hi);
}

struct Soft {
    Runtime &rt;
    AllegrexContext &ctx;
    // Only the registers the callee reads are passed (and so counted as set by the harness), as in the asm.
    GuestResult call(u32 target, std::initializer_list<u32> args) {
        u32 index = 4;
        for (const u32 value : args) ctx.gpr[index++] = value;
        const GuestResult result = call_guest(rt, ctx, target, args, {});
        ctx.gpr[2] = result.v0;
        ctx.gpr[3] = result.v1;
        ctx.gpr[5] = result.a1;
        return result;
    }
    D pair(u32 target, D a, D b) {
        const GuestResult r = call(target, {a.lo, a.hi, b.lo, b.hi});
        return {r.v0, r.v1};
    }
    D add(D a, D b) { return pair(0x08B71328u, a, b); }
    D sub(D a, D b) { return pair(0x08B712B0u, a, b); }
    D mul(D a, D b) { return pair(0x08B71394u, a, b); }
    D i2d(u32 value) {
        const GuestResult r = call(0x08B71CE0u, {value});
        return {r.v0, r.v1};
    }
    s32 d2i(D a) { return static_cast<s32>(call(0x08B71DC8u, {a.lo, a.hi}).v0); }
    s32 compare(D a, D b) { return static_cast<s32>(call(0x08B71B30u, {a.lo, a.hi, b.lo, b.hi}).v0); }
    u32 not_equal(D a, D b) { return call(0x08B71980u, {a.lo, a.hi, b.lo, b.hi}).v0; }
    D floor_(D a) {
        const GuestResult r = call(0x08B6E290u, {a.lo, a.hi});
        return {r.v0, r.v1};
    }
    D scalbn(D a, s32 exponent) {
        const GuestResult r = call(0x08B6E74Cu, {a.lo, a.hi, static_cast<u32>(exponent)});
        return {r.v0, r.v1};
    }
};

} // namespace
} // namespace big_08B6C518
} // namespace gt::game

// The synthetic inputs: config/synth_shapes.txt shapes a0 (x) over a 256-byte slot, and config/synth_corpus/08B6C518.txt
// holds 20 hand-built cases (e0 = 10, 24, 30, 57, 100 x prec 0..3, x as three 24-bit chunks, fdlibm's 2/pi table at t1),
// because a2 / a3 / t0 are plain ints the shape language cannot bound. The default synthetic run compares them all.
// Every double operation is a guest call into the soft-float library and every frame slot the asm reads after a call is
// read at the same point here (the equivalence oracle gives such a read a fresh value after each call), which is why
// the code reads slots (0x24C jk, 0x254 jx, 0x258 jz, 0x230 q0, ...) where a value could have been kept in a local.
#define BIG_08B6C518(address, name, kind) GT_DECOMP(address, gt::game::big_08B6C518::name, gt::ReturnKind::kind)
