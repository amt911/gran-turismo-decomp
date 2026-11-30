// New batch (main session 461): functions earlier drafts mismatched in the gate or left untouched, rewritten by hand from
// `tools.disasm`. DRAFT ONLY — nothing here has been through the differential gate yet.
//
//  0x089006DC  constructor: three vtable words, then one member constructor per sub-object, then a tail call. The earlier
//              draft (commit 4428e4c) omitted the func_08BA1BA8(object + 0x10) call, which is the one that sets the
//              function-local static behind 0x08D75498 / 0x08D75C68 — the gate's whole RAM difference.
//  0x08AFFECC  quaternion/matrix update of a node: reads bit 0 of the halfword +0xE2, builds a rotation from the
//              quaternion at +0xB0, multiplies it into the two quaternions the engine hands back, then picks the child
//              0x08B03124 returns with the smallest +4 and composes the result with +0x20.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace new_batch_main_461 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call with a0-a3 (then t0-t3) set like the original's `jal`, and the float arguments in f12 upwards. The
// callee's v0, v1 and f0 are the caller's afterwards, as after the `jal` (the context holds them too).
GuestResult call_result(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {},
                        std::initializer_list<float> float_arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}
u32 call(Runtime &rt, AllegrexContext &ctx, u32 address, std::initializer_list<u32> arguments = {}) {
    return call_result(rt, ctx, address, arguments).v0;
}

s32 signed_min(s32 a, s32 b) { return a < b ? a : b; }
// `sllv` takes the shift amount modulo 32; the host shift must not be undefined behaviour for a table-driven amount.
u32 shift_mask(u32 bits) { return (1u << (bits & 31u)) - 1u; }

// 0x089006DC (a0 = the object): constructor. The three vtable words go to +0, +4 and +8, then the member constructors run
// one after another on `object + offset` (each field is defaulted right where the asm stores it — a store in a `jal`'s
// delay slot happens before that call), and the body ends in a tail call to 0x089000CC, whose result is v0.
//
// The call order and the argument of every call are the whole contract here: 0x08BA1BA8 — called with the object's +0x10
// (the callee ignores it) between 0x08BA1E24 and 0x08BA1704 — builds the function-local static guarded by 0x08D75498.
void func_089006DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = ctx.gpr[4];
    const float one = 1.0f;
    const float half = 0.5f;
    const float nine_tenths = std::bit_cast<float>(0x3F666666u);   // 0.9
    const float hundred = std::bit_cast<float>(0x42C80000u);       // 100.0
    const float thousand = std::bit_cast<float>(0x447A0000u);      // 1000.0
    const float two_hundred = std::bit_cast<float>(0x43480000u);   // 200.0
    const float tenth = std::bit_cast<float>(0x3DCCCCCDu);         // 0.1
    u32 result;
    {   // The frame goes away before the tail call, like the original's `addiu sp, sp, 0x50` in the `j`'s delay slot.
        GuestFrame frame(ctx, 0x50u);

        put(rt, object, 0x08CC5408u);
        put(rt, object + 4u, 0x08CC5438u);
        put(rt, object + 8u, 0x08CC5454u);

        (void)call(rt, ctx, 0x08BA0210u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA0140u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA1C34u, {object + 0xCu});
        (void)call(rt, ctx, 0x08BA2360u, {object + 0x10u});
        put_float(rt, object + 0x10u, one);
        (void)call(rt, ctx, 0x08BA22D4u, {object + 0x14u});
        put_float(rt, object + 0x14u, nine_tenths);
        (void)call(rt, ctx, 0x08BA21E4u, {object + 0x18u});
        put_float(rt, object + 0x18u, thousand);
        (void)call(rt, ctx, 0x08BA20F4u, {object + 0x1Cu});
        put_float(rt, object + 0x1Cu, one);
        (void)call(rt, ctx, 0x08BA2004u, {object + 0x20u});
        put(rt, object + 0x20u, 0u);
        (void)call(rt, ctx, 0x08BA1F14u, {object + 0x24u});
        put_float(rt, object + 0x24u, two_hundred);
        (void)call(rt, ctx, 0x08BA1E24u, {object + 0x28u});
        put(rt, object + 0x28u, 0u);
        (void)call(rt, ctx, 0x08BA1BA8u, {object + 0x10u});
        (void)call(rt, ctx, 0x08BA1704u, {object + 0x2Cu});
        (void)call(rt, ctx, 0x08BA1678u, {object + 0x3Cu});
        put_float(rt, object + 0x3Cu, hundred);
        (void)call(rt, ctx, 0x08BA1588u, {object + 0x40u});
        put_float(rt, object + 0x40u, thousand);
        (void)call(rt, ctx, 0x08BA1498u, {object + 0x44u});
        put(rt, object + 0x44u, 0u);
        (void)call(rt, ctx, 0x08BA1AB8u, {object + 0x2Cu});
        (void)call(rt, ctx, 0x08BA3718u, {object + 0x48u});
        (void)call(rt, ctx, 0x08B9FE44u, {object + 0x3E8u});
        (void)call(rt, ctx, 0x08BA1964u, {object + 0x3E8u});
        (void)call(rt, ctx, 0x08BC624Cu, {object + 0x3F8u});

        const u32 quaternion = object + 0x3F8u;
        put_float(rt, quaternion, one);
        put_float(rt, quaternion + 4u, one);
        put_float(rt, quaternion + 8u, one);
        put_float(rt, quaternion + 0xCu, half);
        (void)call(rt, ctx, 0x08BCC9C8u, {quaternion});

        (void)call(rt, ctx, 0x08BCBD68u, {object + 0x408u});
        (void)call(rt, ctx, 0x08BCBCDCu, {object + 0x40Cu});
        (void)call(rt, ctx, 0x08BCBBECu, {object + 0x410u});
        (void)call(rt, ctx, 0x08BCBAFCu, {object + 0x414u});
        (void)call(rt, ctx, 0x08BCBA0Cu, {object + 0x418u});
        (void)call(rt, ctx, 0x08BCB91Cu, {object + 0x41Cu});
        (void)call(rt, ctx, 0x08BCB82Cu, {object + 0x420u});
        (void)call(rt, ctx, 0x08BCB73Cu, {object + 0x424u});
        (void)call(rt, ctx, 0x08BCB64Cu, {object + 0x428u});
        (void)call(rt, ctx, 0x08BCB55Cu, {object + 0x42Cu});

        put_float(rt, object + 0x42Cu, tenth);
        put_float(rt, object + 0x414u, tenth);
        put_float(rt, object + 0x41Cu, tenth);
        put_float(rt, object + 0x424u, tenth);
        put_float(rt, object + 0x428u, half);
        put_float(rt, object + 0x408u, one);
        put_float(rt, object + 0x40Cu, half);
        put_float(rt, object + 0x410u, half);
        put_float(rt, object + 0x418u, half);
        put_float(rt, object + 0x420u, half);
        (void)call(rt, ctx, 0x08BCC93Cu, {object + 0x408u});

        (void)call(rt, ctx, 0x08BC5B70u, {object + 0x430u});
        (void)call(rt, ctx, 0x08BC5C54u, {object + 0x440u});
        const u32 vector = object + 0x430u;
        put(rt, vector, 0u);
        put_float(rt, vector + 0xCu, one);
        put(rt, vector + 4u, 0u);
        put(rt, vector + 8u, 0u);
        put_float(rt, object + 0x440u, one);
        (void)call(rt, ctx, 0x08BCC84Cu, {vector});

        (void)call(rt, ctx, 0x08BBA094u, {object + 0x444u});
        (void)call(rt, ctx, 0x08BCC75Cu, {object + 0x444u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x454u});
        (void)call(rt, ctx, 0x08BCC66Cu, {object + 0x454u});
        put(rt, frame.at(0u), object + 0x464u);
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x464u});
        (void)call(rt, ctx, 0x08BCC57Cu, {object + 0x464u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x474u});
        (void)call(rt, ctx, 0x08BCC48Cu, {object + 0x474u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x484u});
        (void)call(rt, ctx, 0x08BCC39Cu, {object + 0x484u});
        (void)call(rt, ctx, 0x08BBA094u, {object + 0x494u});
        (void)call(rt, ctx, 0x08BCC2ACu, {object + 0x494u});
        (void)call(rt, ctx, 0x08BBA1DCu, {object + 0x4A4u});
        (void)call(rt, ctx, 0x08BCC1BCu, {object + 0x4A4u});

        (void)call(rt, ctx, 0x08BC52E0u, {object + 0x4A8u});
        put_float(rt, object + 0x4A8u, hundred);
        (void)call(rt, ctx, 0x08BC53B0u, {object + 0x4ACu});
        put_float(rt, object + 0x4ACu, thousand);
        (void)call(rt, ctx, 0x08BC5480u, {object + 0x4B0u});
        put(rt, object + 0x4B0u, 0u);
        (void)call(rt, ctx, 0x08BC5550u, {object + 0x4B4u});
        rt.memory().store8(object + 0x4B4u, 0u);
        result = call(rt, ctx, 0x08BCC0CCu, {object + 0x4A8u});
    }
    ctx.gpr[2] = result;
    tail_call(ctx, 0x089000CCu, {object});
}

// 0x08AFFECC (a0 = the node): when bit 0 of the halfword at +0xE2 is clear, nothing happens and v0 is that zero bit.
// Otherwise:
//  - the quaternion at +0xB0 gives w = *(node + 0xB4). With w >= 1.0 the rotation vector is the identity (0, 0, 0, 1);
//    below 1.0 it is cos/sin of the half angle (sqrt of the (1±w)/2 halves) fed through 0x08BDCC84/0x08BDCC98/0x08BDCCA0:
//    the axis (0, 1, 0) rotated, passed through 0x08BAE2B0 (dest = frame + 0x74, source = *(*(*(result))) shuffled into
//    frame + 0x68, and *(*(result)) as the third argument), then 0x08BBBEF8 / 0x08BBBECC combine it with frame + 0x34 into
//    frame + 0x50; frame + 0x80 gets those three floats and the half-angle cosine at +0x8C.
//  - 0x08BAC248(frame + 0x80, node) hands back two quaternions; their Hamilton product (w last: +0xC) is stored at node
//    +0, +4, +8, +0xC. Each product component follows the asm's own mul/sub/add order — the sums are not reassociated.
//  - then every child of the object at *(node + 0xD8) (its halfword +0x7E of them, 0x200 apart from +0x80) goes through
//    0x08B03124, and the child with the smallest float at +4 is kept (v1 is the previous pick; the `bc1fl` keeps it when
//    the new +4 is not smaller).
//  - 0x08C45D7C(&pick) → 0x08BAE278(node, ·) → 0x08BAC284(frame + 0x44, ·) → 0x08BDCCB8(node + 0x20, frame + 0x44) →
//    0x08BAE2FC(frame + 0x68, ·, ·, ·, node + 0xB0 on the stack) → 0x08BBBEC4(frame + 0x68, frame + 0x74), and the
//    scalar ((dot + *(node + 0xBC)) / *(node + 0xB4)) is subtracted from +0x24 before 0x08AFFCF4(node), whose v0 is
//    returned.
void func_08AFFECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0xD0u);
    const u32 flag = rt.memory().load16(self + 0xE2u) & 1u;
    if (flag == 0u) {
        ctx.gpr[2] = flag;
        return;
    }

    const u32 node = self + 0xB0u;
    const u32 s5 = frame.at(0x74u);
    const u32 s4 = frame.at(0x68u);
    const float one = 1.0f;
    const float half = 0.5f;
    float sin_half = 0.0f;
    float cos_half = float_at(rt, node + 4u);
    if (one <= cos_half) {
        put_float(rt, frame.at(0x8Cu), one);
        put(rt, frame.at(0x88u), 0u);
        put(rt, frame.at(0x84u), 0u);
        put(rt, frame.at(0x80u), 0u);
    } else {
        sin_half = psp_mul(one - cos_half, half);
        cos_half = psp_mul(cos_half + one, half);
        put_float(rt, frame.at(0x3Cu), one);
        put(rt, frame.at(0x38u), 0u);
        put(rt, frame.at(0x40u), 0u);
        sin_half = std::sqrt(sin_half);
        cos_half = std::sqrt(cos_half);

        put(rt, frame.at(0x04u), node);
        const GuestResult axis = call_result(rt, ctx, 0x08BDCC84u, {frame.at(0x38u), frame.at(0x04u)});
        put(rt, frame.at(0x2Cu), axis.v1);
        put(rt, frame.at(0x94u), axis.v1);
        put(rt, frame.at(0x28u), axis.v0);
        put(rt, frame.at(0x90u), axis.v0);
        const GuestResult turned = call_result(rt, ctx, 0x08BDCC98u, {frame.at(0x28u)});
        put(rt, frame.at(0x08u), turned.v0);
        const GuestResult scaled = call_result(rt, ctx, 0x08BDCCA0u, {frame.at(0x08u)}, {sin_half});

        const u32 holder = word(rt, scaled.v0);
        const u32 vector = word(rt, holder + 4u);
        const u32 source = word(rt, vector);
        put(rt, frame.at(0x34u), scaled.v1);
        put_float(rt, frame.at(0x68u), float_at(rt, source));
        put_float(rt, frame.at(0x6Cu), float_at(rt, source + 4u));
        put_float(rt, frame.at(0x70u), float_at(rt, source + 8u));
        (void)call(rt, ctx, 0x08BAE2B0u, {s5, word(rt, holder), s4});
        (void)call(rt, ctx, 0x08BBBEF8u, {frame.at(0x5Cu), s5});
        (void)call(rt, ctx, 0x08BBBECCu, {frame.at(0x50u), frame.at(0x5Cu), frame.at(0x34u)});
        put_float(rt, frame.at(0x8Cu), cos_half);
        put_float(rt, frame.at(0x80u), float_at(rt, frame.at(0x50u)));
        put_float(rt, frame.at(0x84u), float_at(rt, frame.at(0x54u)));
        put_float(rt, frame.at(0x88u), float_at(rt, frame.at(0x58u)));
    }

    const GuestResult combined = call_result(rt, ctx, 0x08BAC248u, {frame.at(0x80u), self});
    put(rt, frame.at(0x90u), combined.v0);
    put(rt, frame.at(0x94u), combined.v1);
    put(rt, frame.at(0x20u), combined.v0);
    put(rt, frame.at(0x24u), combined.v1);

    // The Hamilton product of the two quaternions the engine returned, one temporary per `mul.s` / `add.s` / `sub.s`
    // of the asm and in its order: qx = +0, qy = +4, qz = +8, qw = +0xC.
    const u32 first = combined.v0;
    const u32 second = combined.v1;
    const float ax = float_at(rt, first);
    const float ay = float_at(rt, first + 4u);
    const float az = float_at(rt, first + 8u);
    const float aw = float_at(rt, first + 0xCu);
    const float bx = float_at(rt, second);
    const float by = float_at(rt, second + 4u);
    const float bz = float_at(rt, second + 8u);
    const float bw = float_at(rt, second + 0xCu);

    float qw = psp_mul(aw, bw);        // f3
    float t15 = psp_mul(ax, bx);
    float t14 = psp_mul(az, by);
    float qy = psp_mul(az, bx);        // f1
    float t10 = psp_mul(ax, bz);
    float qz = psp_mul(ax, by);        // f0
    float t11 = psp_mul(ay, bx);
    float qx = psp_mul(ay, bz);        // f2
    qy = qy - t10;
    float t4 = psp_mul(ax, bw);
    t10 = psp_mul(ay, by);
    qx = qx - t14;
    const float t5 = psp_mul(ay, bw);
    qw = qw - t15;
    const float t6 = psp_mul(az, bw);
    qz = qz - t11;
    const float t8 = psp_mul(aw, bx);
    const float t9 = psp_mul(aw, by);
    qw = qw - t10;
    qx = qx + t4;
    qy = qy + t5;
    qz = qz + t6;
    const float t7 = psp_mul(az, bz);
    const float t13 = psp_mul(aw, bz);
    qx = qx + t8;
    qy = qy + t9;
    qw = qw - t7;
    qz = qz + t13;

    put_float(rt, self, qx);
    put_float(rt, self + 4u, qy);
    put_float(rt, self + 8u, qz);
    put_float(rt, self + 0xCu, qw);

    // The children: 0x08B03124 returns one per 0x200 stride from *(self + 0xD8) + 0x80; the smallest float at +4 wins
    // (a `bc1fl`, so the previous pick survives exactly when the new one's +4 is not smaller). The pick is kept in the
    // frame's +0xC word because 0x08C45D7C is handed its address.
    put(rt, frame.at(0x0Cu), 0u);
    u32 index = 0u;
    while (index < rt.memory().load16(word(rt, self + 0xD8u) + 0x7Eu)) {
        const u32 entry = call(rt, ctx, 0x08B03124u, {word(rt, self + 0xD8u) + 0x80u + 0x200u * index});
        const u32 previous = word(rt, frame.at(0x0Cu));
        if (previous == 0u || float_at(rt, entry + 4u) < float_at(rt, previous + 4u)) {
            put(rt, frame.at(0x0Cu), entry);
        }
        ++index;
    }

    const GuestResult ranked = call_result(rt, ctx, 0x08C45D7Cu, {frame.at(0x0Cu)});
    const GuestResult engine = call_result(rt, ctx, 0x08BAE278u, {self, ranked.v0});
    put(rt, frame.at(0x90u), engine.v0);
    put(rt, frame.at(0x94u), engine.v1);
    put(rt, frame.at(0x18u), engine.v0);
    put(rt, frame.at(0x1Cu), engine.v1);
    (void)call(rt, ctx, 0x08BAC284u, {frame.at(0x44u), engine.v0, engine.v1});
    const GuestResult placed = call_result(rt, ctx, 0x08BDCCB8u, {self + 0x20u, frame.at(0x44u)});
    put(rt, frame.at(0x90u), placed.v0);
    put(rt, frame.at(0x94u), placed.v1);
    put(rt, frame.at(0x10u), placed.v0);
    put(rt, frame.at(0x14u), placed.v1);
    put(rt, frame.at(0u), node);
    (void)call(rt, ctx, 0x08BAE2FCu, {s4, placed.v0, placed.v1});

    const u32 target = word(rt, frame.at(0u));
    put_float(rt, frame.at(0x78u), float_at(rt, target + 4u));
    put_float(rt, frame.at(0x7Cu), float_at(rt, target + 8u));
    put_float(rt, frame.at(0x74u), float_at(rt, target));
    const float dot = call_result(rt, ctx, 0x08BBBEC4u, {s4, s5}).f0;
    const float scale = dot + float_at(rt, node + 0xCu);
    const float amount = scale / float_at(rt, node + 4u);
    put_float(rt, self + 0x24u, float_at(rt, self + 0x24u) - amount);
    ctx.gpr[2] = call(rt, ctx, 0x08AFFCF4u, {self});
}

// 0x08B2811C (a0 = the compressor object, a1 = the input bytes, a2 = the bytes available): one LZ77 step. Returns the
// length of the symbol it emitted, or -1 when the output ring refused a push.
//
// The object: +0x10 is the byte ring (0x8000 long), +0x1C the current ring position, +0x14 the hash chain heads (an s16
// per input byte, the last ring position where that byte was written — which is why the first byte always matches),
// +0x18 the chain of the same heads (four bytes per node), +0x30 the search budget. A candidate at ring position `node`
// is compared with the input for at most (pos - node) + 1 bytes; when the whole candidate matches and the input repeats
// its own first byte, the comparison may run on across the repetition. The longest match wins, but only for lengths 3..:
// below 3 the function emits the first byte as a literal.
//
// The pushes go through 0x08B273A0(obj, value) (returns 0 when the ring is full), with 0x08B2740C/0x08B27428 counting
// the length/distance symbol (they read a1 as the symbol index) and 0x08B272D4(obj, byte) copying a matched byte.
void func_08B2811C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];       // s1
    const u32 input = ctx.gpr[5];      // s3, t7 = input + 1
    GuestFrame frame(ctx, 0x20u);

    const s32 limit_in = static_cast<s32>(ctx.gpr[6]);
    const u32 first = rt.memory().load8(input);   // s4

    // The tail both paths share: push the `count` input bytes that were matched and answer `count`.
    const auto copy_matched = [&](s32 count) -> s32 {
        u32 index = 0u;
        do {
            const u32 value = rt.memory().load8(input + index);
            index += 1u;
            (void)call(rt, ctx, 0x08B272D4u, {self, value});
        } while (count != static_cast<s32>(index));
        return count;
    };
    // L83D0: the first byte goes out as itself, one counter bump, then it is copied; v0 = 1.
    const auto emit_literal = [&]() -> s32 {
        if (call(rt, ctx, 0x08B273A0u, {self, first}) == 0u) return -1;
        (void)call(rt, ctx, 0x08B2740Cu, {self, first});
        return copy_matched(1);
    };

    if (limit_in < 3) {
        ctx.gpr[2] = static_cast<u32>(emit_literal());
        return;
    }

    const u32 chain_heads = word(rt, self + 0x14u);
    s32 node = static_cast<std::int16_t>(rt.memory().load16(chain_heads + 2u * first));   // t2
    if (node < 0) {
        ctx.gpr[2] = static_cast<u32>(emit_literal());
        return;
    }

    const u32 limit = static_cast<u32>(signed_min(limit_in, 0x102));
    const u32 ring = word(rt, self + 0x10u);   // t3
    const u32 pos = rt.memory().load16(self + 0x1Cu);   // s0
    u32 budget = word(rt, self + 0x30u);       // t5
    s32 best = 0;                              // s2
    u32 best_node = 0u;                        // s5 (the asm starts it at -1, only read once set)
    bool emit_token = false;

    for (;;) {
        // One candidate: compare from ring position `node` + 1 (the byte at `node` is the same first byte).
        u32 distance = pos - static_cast<u32>(node);
        if (static_cast<s32>(distance) < 0) distance += 0x8000u;
        const s32 length = signed_min(static_cast<s32>(distance + 1u), static_cast<s32>(limit));   // t1
        s32 remaining = length - 1;            // a3
        u32 index = (static_cast<u32>(node) + 1u) & 0x7FFFu;   // t0
        s32 matched;
        if (remaining == 0) {
            matched = length;
        } else if (rt.memory().load8(input + 1u) != rt.memory().load8(ring + index)) {
            matched = length - remaining;      // the first byte is the match
        } else {
            u32 walk = input + 1u;             // a0
            const u32 end = walk + static_cast<u32>(remaining);   // t4 = a3 + t7
            for (;;) {
                index = (index + 1u) & 0x7FFFu;
                walk += 1u;
                remaining -= 1;
                if (end == walk) { matched = length - remaining; break; }
                if (rt.memory().load8(ring + index) != rt.memory().load8(walk)) {
                    matched = length - remaining;
                    break;
                }
            }
        }
        if (remaining == 0) {
            // The whole candidate matched; the input may repeat its first byte and continue the run (L8438/L8208).
            const u32 rest = limit - static_cast<u32>(length);   // t4 = a2 - t1
            if (rest != 0u && rt.memory().load8(input + static_cast<u32>(length)) == first) {
                u32 scan = input + static_cast<u32>(length);   // a0
                u32 pattern = input;                          // a3 = s3
                u32 left = rest;                              // t1
                u32 count = 0u;                               // t3
                const u32 stop = rest - 1u;                   // t6
                for (;;) {
                    scan += 1u;
                    pattern += 1u;
                    left -= 1u;
                    if (stop == count) break;
                    if (rt.memory().load8(scan) != rt.memory().load8(pattern)) break;
                    count += 1u;
                }
                matched += static_cast<s32>(rest - left);
            }
        }

        budget -= static_cast<u32>(matched);
        if (matched > best) {
            best = matched;
            best_node = static_cast<u32>(node);
            if (matched >= 0x102) { emit_token = true; break; }
        }
        if (static_cast<s32>(budget) < 0) break;
        node = static_cast<std::int16_t>(rt.memory().load16(word(rt, self + 0x18u) + 4u * static_cast<u32>(node)));
        if (node < 0) break;
    }

    if (!emit_token && best < 3) {
        ctx.gpr[2] = static_cast<u32>(emit_literal());
        return;
    }

    // L8288: the length symbol 0x101 + table[length - 3], its extra bits, then the distance symbol from the binary search
    // over the 0x1E two-halfword ranges at 0x08C93900 and its extra bits; the matched bytes follow.
    const u32 length_class = rt.memory().load8(0x08C93800u + static_cast<u32>(best) - 3u);
    const u32 symbol = length_class + 0x101u;
    const u32 length_bits = rt.memory().load8(0x08C937C0u + length_class);
    if (call(rt, ctx, 0x08B273A0u, {self, symbol}) == 0u) {
        ctx.gpr[2] = static_cast<u32>(-1);
        return;
    }
    (void)call(rt, ctx, 0x08B2740Cu, {self, symbol});
    if (length_bits != 0u) {
        const u32 extra = shift_mask(length_bits) & (static_cast<u32>(best) - 3u);
        if (call(rt, ctx, 0x08B273A0u, {self, extra}) == 0u) {
            ctx.gpr[2] = static_cast<u32>(-1);
            return;
        }
    }

    const u32 distance = ((rt.memory().load16(self + 0x1Cu) - best_node) & 0x7FFFu) + 1u;
    s32 low = 0;
    s32 high = 0x1E;
    u32 distance_class = 0u;
    for (;;) {
        const s32 middle = static_cast<std::int8_t>((low + high) >> 1);
        if (distance < rt.memory().load16(0x08C93900u + 2u * static_cast<u32>(middle))) {
            high = middle;
            continue;
        }
        if (distance < rt.memory().load16(0x08C93900u + 2u * static_cast<u32>(middle) + 2u)) {
            distance_class = static_cast<u32>(middle) & 0xFFu;
            break;
        }
        low = middle + 1;
    }
    if (call(rt, ctx, 0x08B273A0u, {self, distance_class}) == 0u) {
        ctx.gpr[2] = static_cast<u32>(-1);
        return;
    }
    const u32 distance_bits = rt.memory().load8(0x08C937E0u + distance_class);
    (void)call(rt, ctx, 0x08B27428u, {self, distance_class});
    if (distance_bits != 0u) {
        const u32 extra = shift_mask(distance_bits) & (distance - 1u);
        if (call(rt, ctx, 0x08B273A0u, {self, extra}) == 0u) {
            ctx.gpr[2] = static_cast<u32>(-1);
            return;
        }
    }
    ctx.gpr[2] = static_cast<u32>(copy_matched(best));
}

} // namespace
} // namespace new_batch_main_461
} // namespace gt::game

#define NEW461(address, name, kind) GT_DECOMP(address, gt::game::new_batch_main_461::name, gt::ReturnKind::kind)
NEW461(0x089006DCu, func_089006DC, Word);
NEW461(0x08AFFECCu, func_08AFFECC, Word);
NEW461(0x08B2811Cu, func_08B2811C, Word);
