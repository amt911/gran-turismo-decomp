// New batch main 365: func_089426C4 (6716 bytes, 1679 instructions), written by hand from
// `tools/disasm` as structured C. Verified by synthetic cases (config/synth_shapes.txt shape for a1): see the commit message.
//
// func_089426C4(state = a0, record = a1, a2, a3, t0, speeds = t1, mode = t2): copies one car's
// parameter record into its state object and derives what the simulation reads from it. a2 and t0
// are never read (dead parameters: its two callers pass 0/0x7F and a byte/0x7F); t1 is a table the
// speed loop reads (float at +0x29C, and float at +0x14C of the copy at +4) and t2 goes on to
// func_0894CA04 (a2) and func_0894BF60 (a1). The state fields the original reads before writing them
// (+0x3A0/+0x3A4, +0x414/+0x418, +0x318..+0x328, +0x2F0.., +0x23C, +0x270..) belong to the object's
// earlier update; the frame words at +0x50 and +0x54 are the original's own scratch. v0 = 0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_089426C4 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// The game-mode block whose bytes pick several of the record's interpretations (0x08CDE508).
constexpr u32 kMode = 0x08CDE508u;
// The two-entry tables read by the speed loop.
constexpr u32 kSpeedA = 0x08CDE050u;
constexpr u32 kSpeedB = 0x08CDE04Cu;

u32 byte(Runtime &rt, u32 at) { return rt.memory().load8(at); }
s32 sbyte(Runtime &rt, u32 at) { return static_cast<std::int8_t>(rt.memory().load8(at)); }
u32 half(Runtime &rt, u32 at) { return rt.memory().load16(at); }
s32 shalf(Runtime &rt, u32 at) { return static_cast<std::int16_t>(rt.memory().load16(at)); }
void put_byte(Runtime &rt, u32 at, u32 value) { rt.memory().store8(at, static_cast<std::uint8_t>(value)); }
void put_half(Runtime &rt, u32 at, u32 value) { rt.memory().store16(at, static_cast<std::uint16_t>(value)); }
// A float constant by the bits the original's `lui`/`ori` pair loads, so the value is the asm's.
constexpr float f32(u32 bits) { return std::bit_cast<float>(bits); }

// FPU values with the asm's operand order (fs first): a NaN operand comes back quieted, fs's first, as the host's
// addss/subss/mulss/divss do in the recompiled original; a plain `a + b` may be compiled with the operands swapped.
// Written in C so the file builds on every target.
struct Fp {
    float v;
    Fp() = default;
    constexpr Fp(float x) : v(x) {}
    explicit operator float() const { return v; }
};
inline bool nan_operand(Fp a, Fp b, float &out) {
    if (std::isnan(a.v)) { out = std::bit_cast<float>(std::bit_cast<u32>(a.v) | 0x00400000u); return true; }
    if (std::isnan(b.v)) { out = std::bit_cast<float>(std::bit_cast<u32>(b.v) | 0x00400000u); return true; }
    return false;
}
inline Fp operator+(Fp a, Fp b) { float r; return nan_operand(a, b, r) ? Fp(r) : Fp(a.v + b.v); }
inline Fp operator-(Fp a, Fp b) { float r; return nan_operand(a, b, r) ? Fp(r) : Fp(a.v - b.v); }
inline Fp operator/(Fp a, Fp b) { float r; return nan_operand(a, b, r) ? Fp(r) : Fp(a.v / b.v); }
inline Fp operator-(Fp a) { return Fp(std::bit_cast<float>(std::bit_cast<u32>(a.v) ^ 0x80000000u)); }  // neg.s
inline Fp pm(Fp a, Fp b) {
    if ((std::isinf(a.v) && b.v == 0.0f) || (std::isinf(b.v) && a.v == 0.0f)) return Fp(std::bit_cast<float>(0x7FC00000u));
    float r;
    return nan_operand(a, b, r) ? Fp(r) : Fp(a.v * b.v);
}
inline bool operator<(Fp a, Fp b) { return a.v < b.v; }
inline bool operator>(Fp a, Fp b) { return a.v > b.v; }
inline bool operator<=(Fp a, Fp b) { return a.v <= b.v; }
inline bool operator>=(Fp a, Fp b) { return a.v >= b.v; }
inline Fp fl(Runtime &rt, u32 at) { return Fp(float_at(rt, at)); }
inline void pf(Runtime &rt, u32 at, Fp value) { put_float(rt, at, value.v); }

u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    ctx.gpr[2] = call_guest(rt, ctx, target, arguments);
    return ctx.gpr[2];
}
GuestResult callf(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                  std::initializer_list<Fp> floats = {}) {
    const Fp *f = floats.begin();
    GuestResult result{};
    switch (floats.size()) {
    case 0: result = call_guest(rt, ctx, target, arguments, {}); break;
    case 1: result = call_guest(rt, ctx, target, arguments, {f[0].v}); break;
    case 2: result = call_guest(rt, ctx, target, arguments, {f[0].v, f[1].v}); break;
    default: result = call_guest(rt, ctx, target, arguments, {f[0].v, f[1].v, f[2].v}); break;
    }
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

void func_089426C4(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x1C0u);
    const u32 self = ctx.gpr[4];
    const u32 rec = ctx.gpr[5];
    const u32 arg3 = ctx.gpr[7];
    const u32 speeds = ctx.gpr[9];  // t1
    const u32 mode = ctx.gpr[10];   // t2, handed on to func_0894CA04 / func_0894BF60
    put(rt, frame.at(0x160u), speeds);  // the original spills t1 / t2 into its frame (a callee sees them)
    put(rt, frame.at(0x164u), mode);

    // 0x08942718: the record's mode bytes and kind.
    put_byte(rt, self + 0x53u, byte(rt, rec + 0x23u));
    put_byte(rt, self + 0x149Du, 4u);
    put_byte(rt, self + 0x52u, byte(rt, rec + 0x1u));
    put_byte(rt, self + 0x50u, 0u);
    u32 kind;
    if (byte(rt, rec + 0x3u) != 0u) {
        kind = byte(rt, rec + 0x3u);
    } else {
        const u32 value = byte(rt, rec + 0x128u);
        kind = value == 3u ? 2u : (value == 4u ? 3u : 1u);
    }
    put_byte(rt, self + 0x146Eu, kind);
    put_byte(rt, self + 0x140Eu, byte(rt, rec + 0xA8u));
    if (byte(rt, rec + 0x128u) >= 5u) put_byte(rt, rec + 0x128u, 0u);

    // 0x0894277C: wheel radius and its sustained-power scale.
    put_half(rt, self + 0x13E0u, half(rt, rec + 0x20u));
    const s32 radius = shalf(rt, rec + 0x20u);
    Fp f7 = radius != 0 ? static_cast<float>(radius) : f32(0x44960000u);  // 1200.0f
    pf(rt, self + 0x68u, f7);
    const u32 range = byte(rt, kMode + 0x19Au);
    Fp f24 = 1.0f;
    u32 powered = 0u;
    put(rt, frame.at(0x150u), range);
    put(rt, frame.at(0x154u), 0u);
    const u32 sustain = byte(rt, rec + 0x8u);
    if (sustain != 0u && sustain != 100u) {
        powered = 1u;
        put(rt, frame.at(0x154u), 1u);
        f24 = static_cast<float>(sustain) / 100.0f;
        const s32 scaled = static_cast<s32>(shalf(rt, self + 0x13E0u)) * static_cast<s32>(sustain);
        put_half(rt, self + 0x13E0u, static_cast<u32>(scaled / 100));
        f7 = pm(f24, f7);
        pf(rt, self + 0x68u, f7);
    }

    // 0x08942830: the geometry scale factors (millimetres and hundredths to metres).
    const Fp milli = f32(0x3A83126Fu);  // 0.001f
    const Fp centi = f32(0x3C23D70Au);  // 0.01f
    const Fp x_scaled = pm(static_cast<float>(shalf(rt, rec + 0x12u)), milli);
    Fp f6 = pm(static_cast<float>(byte(rt, rec + 0x22u)), centi);  // read before the store: rec and state may overlap
    pf(rt, self + 0x0u, x_scaled);
    pf(rt, self + 0x4u, pm(static_cast<float>(shalf(rt, rec + 0x14u)), milli));
    const Fp f5 = pm(static_cast<float>(shalf(rt, rec + 0x1Au)), milli);
    pf(rt, self + 0x18u, f5);

    // 0x08942894: an engine-braking term when the record's byte +5 is set.
    Fp f25 = 0.0f;
    if (byte(rt, rec + 0x5u) != 0u) {
        const Fp from_byte = static_cast<float>(byte(rt, rec + 0x5u));
        const Fp down = pm(static_cast<float>(50 - sbyte(rt, rec + 0x6u)), centi);
        Fp f4 = from_byte + f7;
        pf(rt, self + 0x68u, f4);
        put_half(rt, self + 0x13E0u, half(rt, self + 0x13E0u) + byte(rt, rec + 0x5u));
        Fp f0 = (pm(f6, f7) + pm(from_byte, down)) / f4;
        const Fp f1 = f6 - f0;
        const Fp f2 = f0 - down;
        f6 = f0;
        const Fp g1 = pm(f5, f1);
        const Fp g2 = pm(f5, f2);
        const Fp h1 = pm(f7, g1);
        const Fp h2 = pm(from_byte, g2);
        f7 = f4;
        f25 = pm(g1, h1) + pm(g2, h2);
    }

    // 0x08942914: the weight transfer between the two axles.
    {
        const Fp track = fl(rt, self + 0x18u);
        const Fp f8 = 1.0f - f6;
        const Fp half_track = pm(f6, track);
        const Fp f3 = fl(rt, self + 0x0u);
        const Fp f4 = fl(rt, self + 0x4u);
        const Fp front = track - half_track;
        pf(rt, self + 0x14u, half_track);
        const Fp f9 = f6;
        const Fp milli2 = f32(0x3A83126Fu);
        const Fp shift = pm(front - half_track, f32(0xBF000000u));  // -0.5f
        pf(rt, self + 0x10u, front);
        pf(rt, self + 0x20u, f8);
        pf(rt, self + 0x70u, shift);
        pf(rt, self + 0x24u, f9);
        pf(rt, self + 0x0u, f3 - shift);
        pf(rt, self + 0x4u, f4 + shift);

        // 0x08942980: the four suspension arms.
        pf(rt, self + 0x8u, pm(static_cast<float>(shalf(rt, rec + 0x16u)), milli2));
        const s32 arm0 = shalf(rt, rec + 0x1Cu) - 2 * sbyte(rt, rec + 0x96u);
        pf(rt, self + 0x28u, pm(pm(static_cast<float>(arm0), milli2), 0.5f));
        const s32 arm1 = shalf(rt, rec + 0x1Eu) - 2 * sbyte(rt, rec + 0x97u);
        pf(rt, self + 0x2Cu, pm(pm(static_cast<float>(arm1), milli2), 0.5f));
        const Fp height = pm(static_cast<float>(shalf(rt, rec + 0x18u)), milli2);
        pf(rt, self + 0xCu, height);
    }

    // 0x089429FC: the ride height gains.
    if (byte(rt, self + 0x270u) == 7u) {
        f7 = f7 + static_cast<float>(byte(rt, kMode + 0x3u));
        pf(rt, self + 0x68u, f7);
    } else {
        const u32 sum = byte(rt, kMode + 0x3u) + byte(rt, kMode + 0x4u);
        pf(rt, self + 0x68u, f7 + static_cast<float>(sum));
    }

    // 0x08942A40: the two geometry helpers take the state block at +0x170 / +0x270.
    const u32 geometry = self + 0x170u;
    const u32 geometry2 = self + 0x270u;
    put(rt, frame.at(0x15Cu), geometry);  // 0x08942A58 / 0x08942A60: the two block pointers, spilled
    put(rt, frame.at(0x158u), geometry2);
    call(rt, ctx, 0x0894C460u, {geometry, rec, 0u, arg3});
    call(rt, ctx, 0x0895077Cu, {rec, word(rt, frame.at(0x158u)), word(rt, frame.at(0x15Cu)), arg3});  // reloaded from the frame
    pf(rt, self + 0x13E4u, static_cast<float>(byte(rt, rec + 0x112u)));
    put_byte(rt, self + 0x13E3u, byte(rt, rec + 0x11Cu));
    put_byte(rt, self + 0x146Du, byte(rt, rec + 0x15Au));

    // 0x08942AC4: the two axle loads trimmed by the record's 0x1E4 mode bytes.
    for (u32 i = 0; i < 2u; ++i) {
        const u32 entry_mode = byte(rt, rec + 0x1E4u + i);
        const s32 value = shalf(rt, rec + 0x30u + 2u * i);
        if (entry_mode == 0u || entry_mode == 100u || value == 0) continue;
        const u32 at = self + 4u * i;
        const Fp extra = pm(fl(rt, at + 0x328u), 0.5f);
        const Fp current = fl(rt, at + 0x28u);
        const Fp delta = pm(pm(static_cast<float>(value), milli), 0.5f);
        const Fp target = current + extra;
        const Fp sub = target - delta;
        if (delta < target) pf(rt, at + 0x28u, current - sub);
    }

    // 0x08942B24: the roll term.
    {
        const Fp roll = fl(rt, self + 0x24u);
        const Fp one_minus = 1.0f - roll;
        const Fp arm = fl(rt, self + 0x28u);
        const Fp arm2 = fl(rt, self + 0x2Cu);
        const Fp sum = pm(arm2, one_minus) + pm(roll, arm);  // the original's addss takes f2's NaN first
        pf(rt, self + 0x1Cu, sum + sum);
    }
    pf(rt, self + 0x1470u, pm(static_cast<float>(byte(rt, rec + 0x11Du)), centi));
    pf(rt, self + 0x1474u, static_cast<float>(100 * shalf(rt, rec + 0x11Eu)));
    // a2 = 16 * the halfword at +0x11E (left by the 100x computation), a3 = 2 (the loop counter above).
    call(rt, ctx, 0x0893C2C0u, {rec, self, static_cast<u32>(shalf(rt, rec + 0x11Eu)) << 4, 2u});

    // 0x08942BA0: the wheel-speed scales (the record's km/h, 50 when zero).
    {
        const u32 a = byte(rt, kMode + 0x164u);
        const Fp kmh = a != 0u ? static_cast<float>(a) : f32(0x42480000u);  // 50.0f
        pf(rt, self + 0x134Cu, f32(0x3FC90FDBu) / pm(kmh, f32(0x3E8E38E4u)));
        const u32 b = byte(rt, kMode + 0x165u);
        const Fp kmh2 = b != 0u ? static_cast<float>(b) : f32(0x42480000u);
        pf(rt, self + 0x1348u, 1.0f / pm(kmh2, f32(0x3E8E38E4u)));
    }

    // 0x08942C34: the twenty-four-entry gear table: 3 and above becomes 0, the states are the value and +3.
    for (u32 i = 0; i < 24u; ++i) {
        u32 value = byte(rt, rec + 0x1F0u + i);
        if (value >= 3u) value = 0u;  // sltiu + movz: the byte stays only when it is below 3
        put_byte(rt, self + 0x1330u + i, value + 3u);
        put_byte(rt, self + 0x1318u + i, value);
    }

    // 0x08942C60: the two wheel blocks (the record's +0x1E0 picks the second source).
    if (byte(rt, rec + 0x1E0u) != 0u) {
        call(rt, ctx, 0x08941D74u, {self, rec + 0x210u, 0u, arg3});
        call(rt, ctx, 0x08941D74u, {self, rec + 0x450u, 1u, arg3});
    } else {
        call(rt, ctx, 0x08941D74u, {self, rec + 0x210u, 0u, arg3});
        call(rt, ctx, 0x08941D74u, {self, rec + 0x210u, 1u, arg3});
    }

    // 0x08942CDC: per axle, the wheel curves (the record's +0x1CE counts at 0x1D0) and their tables.
    for (u32 i = 0; i < 2u; ++i) {
        const u32 count = byte(rt, rec + i + 0x1CEu);
        const u32 source = rec + 0x1D0u + 4u * i;
        const u32 destination = self + 0x45Cu + 4u * (count + 4u * i);
        if (static_cast<s32>(count) > 0) {
            for (u32 j = 0; j < count; ++j) {
                const Fp ratio = static_cast<float>(byte(rt, source + j + 8u)) / f32(0x43480000u);  // 200.0f
                const Fp angle = pm(pm(static_cast<float>(static_cast<s32>(0x80u - byte(rt, source + j))),
                                                    f32(0x3D8EFA35u)), f32(0x3D000000u));
                pf(rt, destination - 4u * j, angle);
                pf(rt, destination - 4u * j + 0x20u, ratio);
            }
        }
        call(rt, ctx, 0x08946734u, {self + 0x448u + 12u * i, count, self + 0x460u + 16u * i,
                                    self + 0x480u + 16u * i, 0u, 0u});
    }

    // 0x08942D98: two constant wheel radii.
    for (u32 i = 0; i < 2u; ++i) pf(rt, self + 0x4A0u + 4u * i, f32(0x4198C9EBu));
    // 0x08942DC0: the two speed-to-force scales.
    for (u32 i = 0; i < 2u; ++i) {
        const Fp a = pm(static_cast<float>(byte(rt, kMode + 0x108u)), f32(0x42C40000u));  // 98.0f; both iterations read the same two bytes
        const Fp b = pm(static_cast<float>(byte(rt, kMode + 0x109u) ), f32(0x42C40000u));
        const Fp difference = b - a;
        pf(rt, self + 0x1420u + 4u * i, a - difference);
        pf(rt, self + 0x1428u + 4u * i,
                  difference / pm(fl(rt, self + 0x328u + 4u * i), f32(0x46192000u)));  // 9800.0f
    }

    // 0x08942E30: the two speed thresholds (words: the record's bytes 0x2A and 0x2B).
    put(rt, frame.at(0x50u), byte(rt, rec + 0x2Au));
    put(rt, frame.at(0x54u), byte(rt, rec + 0x2Bu));
    for (u32 i = 0; i < 2u; ++i) {
        const s32 value = static_cast<s32>(word(rt, frame.at(0x50u + 4u * i))) + 0x384;
        pf(rt, self + 0x1350u + 4u * i, pm(static_cast<float>(value), milli));
    }
    // 0x08942E7C: the record's percentage scales both thresholds.
    if (byte(rt, rec + 0xAu) != 0u && byte(rt, rec + 0xAu) != 100u) {
        const Fp scale = pm(static_cast<float>(byte(rt, rec + 0xAu)), centi);
        for (u32 i = 0; i < 2u; ++i)
            pf(rt, self + 0x1350u + 4u * i, pm(scale, fl(rt, self + 0x1350u + 4u * i)));
    }

    // 0x08942ECC: the aerodynamic / engine base term.
    Fp base;
    if (shalf(rt, rec + 0x40u) != 0) {
        base = pm(static_cast<float>(shalf(rt, rec + 0x40u)) / f32(0x461C4000u),  // 10000.0f
                       pm(fl(rt, word(rt, frame.at(0x160u)) + 0x29Cu), 0.5f));
    } else {
        base = pm(pm(pm(fl(rt, self + 0x8u), fl(rt, self + 0xCu)),
                               fl(rt, word(rt, frame.at(0x160u)) + 0x29Cu)), 0.5f);
    }
    pf(rt, self + 0x13FCu, pm(static_cast<float>(byte(rt, rec + 0x42u)), centi));
    pf(rt, self + 0x1400u, pm(base, pm(static_cast<float>(byte(rt, rec + 0x42u)), centi)));
    pf(rt, self + 0x1404u, pm(base, pm(static_cast<float>(byte(rt, rec + 0x43u)), centi)));
    pf(rt, self + 0x1408u, pm(base, pm(static_cast<float>(byte(rt, rec + 0x44u)), centi)));

    // 0x08942F84: the grip block (the record's +0x4C enables it).
    put_byte(rt, self + 0x140Fu, byte(rt, rec + 0x4Cu));  // the branch's delay slot: stored either way
    if (byte(rt, rec + 0x4Cu) != 0u) {
        pf(rt, self + 0x1410u, pm(static_cast<float>(byte(rt, rec + 0x4Du)), f32(0x3E8E38E4u)));
        pf(rt, self + 0x1414u, pm(static_cast<float>(byte(rt, rec + 0x4Eu)), f32(0x3E8E38E4u)));
        const u32 gain = byte(rt, rec + 0x4Fu);
        pf(rt, self + 0x1418u, gain != 0u ? 10.0f / static_cast<float>(gain) : f32(0x43960000u));  // 300.0f
        const Fp grip = pm(base, pm(static_cast<float>(byte(rt, rec + 0x50u)), centi));
        if (byte(rt, self + 0x140Fu) == 7u) {
            pf(rt, self + 0x141Cu, pm(static_cast<float>(byte(rt, rec + 0x50u)), f32(0x42C40000u)));  // 98.0f
        } else {
            pf(rt, self + 0x141Cu, grip);
        }
    } else {
        put(rt, self + 0x1410u, 0u);
        put(rt, self + 0x1414u, 0u);
        put(rt, self + 0x1418u, 0u);
        put(rt, self + 0x141Cu, 0u);
    }

    // 0x08943054: the top speed and the throttle gain.
    {
        const Fp sum = fl(rt, self + 0x1404u) + fl(rt, self + 0x1408u);
        const Fp add = pm(pm(static_cast<float>(byte(rt, kMode + 0xAu)), milli), sum);
        pf(rt, self + 0x1400u, fl(rt, self + 0x1400u) + add);
        put_byte(rt, self + 0x146Cu, byte(rt, rec + 0x2Cu));
        pf(rt, self + 0x1468u, pm(static_cast<float>(sbyte(rt, rec + 0x2Du)), centi));
        if (byte(rt, self + 0x52u) == 6u) put_byte(rt, self + 0x146Cu, 5u);
    }

    // 0x089430D0: eleven of the record's bytes go to the frame block for the lookup helper; the
    // other five keep what the frame holds (a word store at +0x54 / +0x50 above).
    put_byte(rt, frame.at(0x50u), byte(rt, rec + 0x1C0u));
    put_byte(rt, frame.at(0x51u), byte(rt, rec + 0x1C1u));
    put_byte(rt, frame.at(0x52u), byte(rt, rec + 0x1C2u));
    put_byte(rt, frame.at(0x53u), byte(rt, rec + 0x1C3u));
    put_byte(rt, frame.at(0x55u), byte(rt, rec + 0x1B8u));
    put_byte(rt, frame.at(0x58u), byte(rt, rec + 0x1BAu));
    put_byte(rt, frame.at(0x59u), byte(rt, rec + 0x1BBu));
    put_byte(rt, frame.at(0x5Au), byte(rt, rec + 0x1BCu));
    put_byte(rt, frame.at(0x5Cu), byte(rt, rec + 0x1BDu));
    put_byte(rt, frame.at(0x5Du), byte(rt, rec + 0x1BEu));
    put_byte(rt, frame.at(0x5Eu), byte(rt, rec + 0x1BFu));
    call(rt, ctx, 0x0894F1C8u, {self + 0x1430u, frame.at(0x50u), 0u, byte(rt, rec + 0x1C2u), byte(rt, rec + 0x1C3u),
         byte(rt, rec + 0x1B8u), byte(rt, rec + 0x1BAu), byte(rt, rec + 0x1BBu), byte(rt, rec + 0x1BCu),
         byte(rt, rec + 0x1BDu), byte(rt, rec + 0x1BEu), byte(rt, rec + 0x1BFu)});  // a3, t0..t7: the loaded bytes

    // 0x08943138: the steering angle and its limit.
    {
        const Fp degree = f32(0x3C8EFA35u);  // 0.017453292f
        put(rt, self + 0x1464u, 0u);
        pf(rt, self + 0x78u, pm(static_cast<float>(byte(rt, rec + 0x28u)), degree));
        const u32 limit = byte(rt, rec + 0x3Cu);
        Fp angle = fl(rt, self + 0x78u);
        if (limit != 0u && byte(rt, rec + 0x28u) < limit) {
            put_byte(rt, self + 0x149Eu, 1u);
            angle = pm(static_cast<float>(limit), degree);
        } else {
            put_byte(rt, self + 0x149Eu, 0u);
        }
        pf(rt, self + 0x7Cu, angle);
        pf(rt, self + 0x80u, f32(0x40FB53D1u) / angle);  // 2.5 * pi / angle
    }
    // 0x089431D0: the three wheel geometry blocks (a3 is the record's count byte, t0/t1 its tables).
    call(rt, ctx, 0x0894161Cu,
         {self + 0x84u, self + 0x90u, self + 0xA8u, byte(rt, rec + 0x180u), rec + 0x184u, rec + 0x18Au});
    call(rt, ctx, 0x0894161Cu,
         {self + 0xC0u, self + 0xCCu, self + 0xE4u, byte(rt, rec + 0x182u), rec + 0x19Cu, rec + 0x1A2u});
    call(rt, ctx, 0x0894161Cu,
         {self + 0xFCu, self + 0x108u, self + 0x120u, byte(rt, rec + 0x181u), rec + 0x190u, rec + 0x196u});

    // 0x08943210: the two travel angles (the helper is the engine's angle routine).
    {
        const Fp arm = fl(rt, self + 0x18u);
        const Fp travel = fl(rt, self + 0x28u);
        const Fp first = callf(rt, ctx, 0x08B4A430u, {}, {arm, arm - travel}).f0;
        pf(rt, self + 0x138u, first / f32(0x3F490FDBu));  // pi / 4
        const Fp second = callf(rt, ctx, 0x08B4A430u, {}, {arm, arm + travel}).f0;
        pf(rt, self + 0x13Cu, second / f32(0x3F490FDBu));
    }
    // 0x08943240: the two camber terms (a byte angle, or 1 / 0 phase).
    if (byte(rt, rec + 0x29u) != 0u) {
        const Fp angle = pm(static_cast<float>(byte(rt, rec + 0x29u)), f32(0x3AE4C388u));
        callf(rt, ctx, 0x08B498ACu, {frame.at(0x4u), frame.at(0x0u)}, {angle});
        pf(rt, self + 0x138Cu, angle);
        pf(rt, self + 0x1394u, fl(rt, frame.at(0x4u)));
        pf(rt, self + 0x1390u, fl(rt, frame.at(0x0u)));
    } else {
        pf(rt, self + 0x1390u, 1.0f);
        put(rt, self + 0x138Cu, 0u);
        put(rt, self + 0x1394u, 0u);
    }

    // 0x0894329C: the per-axle wheel blocks (angle, steering and radius fields).
    for (u32 i = 0; i < 2u; ++i) {
        const u32 source = rec + i;
        const u32 state = self + 4u * i;
        pf(rt, state + 0x1398u, pm(pm(static_cast<float>(sbyte(rt, source + 0x8Eu)), centi),
                                               f32(0x3C8EFA35u)));
        const Fp steer = pm(pm(static_cast<float>(byte(rt, source + 0x88u)), f32(0x3DCCCCCDu)),
                                    f32(0xBC8EFA35u));
        pf(rt, state + 0x136Cu, steer);
        const Fp tilt = pm(static_cast<float>(sbyte(rt, source + 0x90u)), f32(0x3C8EFA35u));
        pf(rt, state + 0x1374u, tilt);
        const GuestResult radius = callf(rt, ctx, 0x089468C0u, {self + 0x448u + 12u * i}, {steer});
        pf(rt, state + 0x137Cu, radius.f0);
        pf(rt, state + 0x1384u, pm(static_cast<float>(byte(rt, source + 0x98u)), centi));
    }

    // 0x08943358: whether the two wheel blocks are at their limit.
    u32 at_limit = 0u;
    if (word(rt, frame.at(0x154u)) != 0u) {
        const u32 limit_mode = byte(rt, kMode + 0x19Du);
        if (limit_mode == 1u) at_limit = 1u;
        else if (limit_mode == 2u) at_limit = f24 < 1.0f ? 1u : 0u;
    }
    callf(rt, ctx, 0x08941978u, {self + 0x360u, rec + 0x58u, at_limit}, {f24});
    callf(rt, ctx, 0x08941978u, {self + 0x3D4u, rec + 0x70u, at_limit}, {f24});

    // 0x089433E0: four per-axle vectors (two axles, two sides) into the frame.
    const u32 count = byte(rt, self + 0x149Du) & 0xFFu;
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0; i < count; ++i) {
            const u32 pair = i >> 1;
            const Fp along = fl(rt, self + 4u * pair + 0x28u);
            pf(rt, frame.at(0x10u + 4u * i), (i & 1u) != 0u ? along : -along);
            const Fp across = fl(rt, self + 4u * pair + 0x10u);
            pf(rt, frame.at(0x20u + 4u * i), i < 2u ? across : -across);
            put(rt, frame.at(0x30u + 4u * i), 0u);
            pf(rt, frame.at(0x40u + 4u * i), fl(rt, self + 116u * pair + 0x3A0u));
        }
    }

    // 0x08943488: the engine-power ratio, from the four vectors' last component.
    Fp ratio = 1.0f;
    if (word(rt, frame.at(0x154u)) != 0u && static_cast<s32>(word(rt, frame.at(0x150u))) > 0) {
        Fp numerator = pm(f24, fl(rt, self + 0x68u));
        Fp denominator = fl(rt, self + 0x68u);
        for (u32 i = 0; i < count; ++i) {
            const Fp value = fl(rt, frame.at(0x40u + 4u * i));
            numerator = numerator - value;
            denominator = denominator - value;
        }
        ratio = numerator / denominator;
        const u32 scale = f24 >= 1.0f ? byte(rt, kMode + 0x19Bu) : byte(rt, kMode + 0x19Cu);
        if (scale != 0u && scale != 100u) {
            ratio = pm(static_cast<float>(scale) / 100.0f, ratio - 1.0f) + 1.0f;
        } else if (scale == 0u) {
            ratio = 1.0f;
        }
    }
    // 0x08943538: the two steering vectors into the state.
    if (static_cast<s32>(count) > 0) {
        for (u32 i = 0; i < count; ++i) {
            pf(rt, self + 0x30u + 4u * i, fl(rt, frame.at(0x10u + 4u * i)));
            pf(rt, self + 0x40u + 4u * i, fl(rt, frame.at(0x20u + 4u * i)));
        }
    }

    // 0x08943584: the load scale, the per-gear scales and the three travel limits.
    const u32 load = byte(rt, rec + 0x24u);
    const u32 s2byte = byte(rt, kMode + 0x1A0u);
    const u32 abyte = byte(rt, kMode + 0x19Eu);
    const u32 s0byte = byte(rt, kMode + 0x19Fu);
    Fp f20 = f32(0x45BB8000u);  // 6000.0f
    if (load != 0u) f20 = pm(static_cast<float>(load), 100.0f);
    Fp f13 = f20;
    if (abyte != 0u) f13 = pm(f20, static_cast<float>(abyte) / 100.0f);
    if (word(rt, frame.at(0x154u)) != 0u && static_cast<s32>(word(rt, frame.at(0x150u))) > 0)
        f13 = callf(rt, ctx, 0x089424ECu, {self, frame.at(0x10u), frame.at(0x20u), frame.at(0x40u)}, {ratio, f13}).f0;  // the callee reads $f13 (0x08943608: $f13 = the unscaled value)
    if (byte(rt, rec + 0x5u) != 0u) f13 = f13 + f25;
    pf(rt, self + 0x140u, f13);
    pf(rt, self + 0x14Cu, 1.0f / f13);
    Fp f21 = f20;
    if (s0byte != 0u) f21 = pm(f20, static_cast<float>(s0byte) / 100.0f);
    if (word(rt, frame.at(0x154u)) != 0u && static_cast<s32>(word(rt, frame.at(0x150u))) >= 2)
        f21 = callf(rt, ctx, 0x089424ECu, {self, frame.at(0x20u), frame.at(0x30u), frame.at(0x40u)}, {ratio, f21}).f0;  // 0x08943664: mov.s $f13, $f21
    {
        const Fp x = fl(rt, self + 0x10u);
        const Fp y = fl(rt, self + 0x14u);
        pf(rt, self + 0x144u, f21);
        pf(rt, self + 0x150u, x / f21);
        pf(rt, self + 0x154u, y / f21);
    }
    Fp f13b = f20;
    if (s2byte != 0u) f13b = pm(f20, static_cast<float>(s2byte) / 100.0f);
    if (word(rt, frame.at(0x154u)) != 0u && static_cast<s32>(word(rt, frame.at(0x150u))) >= 3)
        f13b = callf(rt, ctx, 0x089424ECu, {self, frame.at(0x10u), frame.at(0x30u), frame.at(0x40u)}, {ratio, f13b}).f0;  // $f13 holds the scaled value
    {
        const Fp x = fl(rt, self + 0x28u);
        const Fp y = fl(rt, self + 0x2Cu);
        pf(rt, self + 0x148u, f13b);
        pf(rt, self + 0x158u, x / f13b);
        pf(rt, self + 0x15Cu, y / f13b);
    }

    // 0x089436FC: the two suspension heights and the weight transfer under acceleration.
    const Fp f10 = f32(0x411CCCCDu);  // 9.8f
    const u32 height_mode = byte(rt, self + 0x140Fu);
    const s32 stale_a0 = shalf(rt, rec + 0x9Au);  // asm a0 / a2 at 0x08943728 / 0x0894373C, still live at the call
    const Fp front_height = pm(static_cast<float>(stale_a0), milli);
    pf(rt, self + 0x60u, front_height);
    const s32 stale_a2 = shalf(rt, rec + 0x9Cu);
    const Fp rear_height = pm(static_cast<float>(stale_a2), milli);
    pf(rt, self + 0x64u, rear_height);
    if (height_mode == 7u) {
        const Fp difference = front_height >= rear_height ? front_height - rear_height : rear_height - front_height;
        if (f32(0x3CF5C28Fu) < difference) {  // 0.03f
            pf(rt, self + 0x141Cu, 0.0f);
            put_byte(rt, self + 0x140Fu, 0u);
        }
    }
    const Fp ride = pm(fl(rt, self + 0x60u), fl(rt, self + 0x24u))
                       + pm(fl(rt, self + 0x64u), fl(rt, self + 0x20u));
    put(rt, self + 0x74u, 0u);
    pf(rt, self + 0x5Cu, ride);
    Fp f3_half_total;  // asm f3 at 0x08943808 / 0x08943820: carried into the next block
    {
        u32 scale = byte(rt, rec + 0x27u);
        if (byte(rt, kMode + 0x15Fu) != 0u) scale = 5u * scale;
        const Fp extra = pm(static_cast<float>(scale), milli);
        const Fp total = extra + ride;
        pf(rt, self + 0x13F8u, extra);
        const Fp half_total = pm(total, 0.5f);
        f3_half_total = half_total;
        const Fp height = fl(rt, self + 0x1Cu);
        if (height > 0.0f) pf(rt, self + 0x54u, half_total / height);
        else pf(rt, self + 0x54u, 0.0f);
    }
    {
        const Fp travel = fl(rt, self + 0x18u);
        const Fp f7b = f3_half_total / travel;
        const Fp f5b = fl(rt, self + 0x68u);
        const Fp f8b = fl(rt, self + 0x20u);
        const Fp f9b = fl(rt, self + 0x24u);
        const Fp f6b = f5b + pm(fl(rt, self + 0x3A0u) + fl(rt, self + 0x414u), -2.0f);
        pf(rt, self + 0x13CCu, pm(f5b, f10));
        pf(rt, self + 0x58u, f7b);
        if (f6b > 0.0f) {
            const Fp share = f6b / f5b;
            const Fp force = pm(f6b, f10);
            const Fp lateral = pm(force, f8b);
            const Fp lateral2 = pm(force, f9b);
            const Fp base0 = fl(rt, self + 0x3A4u);
            const Fp base1 = fl(rt, self + 0x418u);
            const Fp roll = pm(fl(rt, self + 0x54u), f6b);
            pf(rt, self + 0x6Cu, f6b);
            const Fp d8 = lateral2 + (base0 + base0);
            const Fp dc = lateral + (base1 + base1);
            pf(rt, self + 0x54u, roll);
            pf(rt, self + 0x13D8u, d8);
            pf(rt, self + 0x13DCu, dc);
            pf(rt, self + 0x13D0u, lateral2);
            pf(rt, self + 0x13D4u, lateral);
            pf(rt, self + 0x58u, pm(share, f7b));
            // 0x089438D0: the record's aerodynamic bytes and the two travel limits.
            pf(rt, self + 0x13E8u, static_cast<float>(byte(rt, rec + 0x38u)));
            pf(rt, self + 0x13ECu, static_cast<float>(byte(rt, rec + 0x39u)));
            const s32 aero = shalf(rt, rec + 0x3Au);
            Fp travel1 = dc;  // asm f6 (the 0x13F4 divisor)
            Fp travel2 = d8;  // asm f2 (the 0x13F0 divisor)
            if (aero != 0) {
                const Fp scaled = pm(static_cast<float>(aero), f10);
                travel1 = pm(scaled, f8b);
                travel2 = pm(scaled, f9b);
            }
            pf(rt, self + 0x13F4u, 2.0f / travel1);
            pf(rt, self + 0x13F0u, 2.0f / travel2);
        }
    }

    // 0x0894393C: the wheel-angle helper and the two per-axle limit calls.
    call(rt, ctx, 0x089418ACu, {static_cast<u32>(stale_a0), self, static_cast<u32>(stale_a2)});
    // a0 / a2 are the stale lh results of 0x08943728 / 0x0894373C
    call(rt, ctx, 0x0895EDA0u, {self, frame.at(0x8u)});
    callf(rt, ctx, 0x089419D8u, {self + 0x360u, rec + 0x58u, byte(rt, rec + 0x8Cu), byte(rt, rec + 0x9Eu), arg3},
          {fl(rt, frame.at(0x8u))});
    callf(rt, ctx, 0x089419D8u, {self + 0x3D4u, rec + 0x70u, byte(rt, rec + 0x8Du), byte(rt, rec + 0x9Eu), arg3},
          {fl(rt, frame.at(0xCu))});

    // 0x08943988: the four per-axle wheel scales, then func_08942548 settles the gear.
    {
        const Fp a = fl(rt, self + 0x10u);
        const Fp b = fl(rt, self + 0x14u);
        const Fp c = fl(rt, self + 0x68u);
        const Fp step = pm(static_cast<float>(byte(rt, kMode + 0x7u)), centi);
        const Fp along = f21 + pm(b, pm(c, b));
        const Fp across = f21 + pm(a, pm(c, a));
        pf(rt, self + 0x16Cu, step / b);
        pf(rt, self + 0x160u, step / across);
        pf(rt, self + 0x164u, step / along);
        pf(rt, self + 0x168u, step / a);
    }
    callf(rt, ctx, 0x08942548u, {self, 0xFFFFFFFFu, arg3}, {});  // a2 = fp (the caller's a3), 0x089439AC

    // 0x08943A20: the two-axle wheel block, gearing and slip terms.
    for (u32 i = 0; i < 2u; ++i) {
        const u32 state = self + 4u * i;
        const u32 entry = call(rt, ctx, 0x0894268Cu, {self, 2u * i, 0u});
        u32 override_entry = byte(rt, rec + 0x178u + i);
        const Fp axle_scale = fl(rt, entry + 0x8u);
        const Fp axle_gain = fl(rt, entry + 0x16Cu);
        const Fp wheel_radius = fl(rt, state + 0x137Cu);
        const Fp threshold = fl(rt, state + 0x1350u);
        Fp drive;
        Fp term;
        if (i == 0u) {
            drive = pm(fl(rt, self + 0x13CCu), 0.5f);
            const Fp speed = drive / fl(rt, state + 0x328u);
            const Fp curve = callf(rt, ctx, 0x089467ACu, {entry + 0x224u}, {speed}).f0;
            Fp f1 = pm(drive, axle_scale);
            f1 = pm(axle_gain, f1);
            f1 = pm(wheel_radius, f1);
            f1 = pm(threshold, f1);
            term = pm(curve, f1);
        } else if (byte(rt, kSpeedA + 2u) != 1u) {
            const u32 ten = 10u * word(rt, frame.at(0x50u));
            const Fp f1 = static_cast<float>(static_cast<s32>(ten));
            const Fp f2 = fl(rt, self + 0x418u) + fl(rt, self + 0x418u);
            const Fp f3 = pm(fl(rt, self + 0x13D4u) + f2, 0.5f);
            Fp f0 = pm(f1, f10);
            f0 = pm(f0, fl(rt, self + 0x320u));
            f0 = pm(f0, f3);
            term = f0 / pm(fl(rt, self + 0x13CCu), 0.5f);
        } else {
            drive = pm(fl(rt, state + 0x13D0u), 0.5f) + fl(rt, self + 0x74u * i + 0x3A4u);
            const Fp speed = drive / fl(rt, state + 0x328u);
            const Fp curve = callf(rt, ctx, 0x089467ACu, {entry + 0x224u}, {speed}).f0;
            Fp f1 = pm(drive, axle_scale);
            f1 = pm(axle_gain, f1);
            f1 = pm(wheel_radius, f1);
            f1 = pm(threshold, f1);
            term = pm(curve, f1);
        }
        // 0x08943AF8: the per-axle slip factor and the entry it selects.
        const Fp axle_field = fl(rt, state + 0x318u);
        const Fp scaled = pm(term, axle_field);
        const Fp share = static_cast<float>(byte(rt, kSpeedA + i)) / 100.0f;
        const Fp slip = pm(scaled, share);
        const Fp ratio_slip = slip / f32(0x42C40000u);  // 98.0f; both iterations read the same two bytes
        pf(rt, state + 0x13A0u, slip);
        pf(rt, state + 0x13B4u, pm(static_cast<float>(byte(rt, rec + 0x1A8u + i)), f32(0x3DCCCCCDu)));
        pf(rt, state + 0x13BCu, pm(static_cast<float>(byte(rt, rec + 0x1AAu + i)), centi));
        const s32 truncated = static_cast<s32>(ctx.fpu_float_to_word(ratio_slip.v, 1u));
        if (byte(rt, kSpeedB) != 0u) override_entry = static_cast<u32>(truncated);
        if (override_entry == 0u) put(rt, state + 0x13C4u, 0u);
        else pf(rt, state + 0x13C4u, axle_field / slip);
        put(rt, frame.at(0x50u + 4u * i), static_cast<u32>(truncated));
    }

    // 0x08943BB8: the aero base for the speed table (the record's byte +0x17A in tenths).
    pf(rt, self + 0x13A8u, pm(static_cast<float>(10u * byte(rt, rec + 0x17Au)), f10));

    // 0x08943C00: the two axles' suspension readings.
    for (u32 i = 0; i < 2u; ++i) {
        const u32 state = self + 4u * i;
        const u32 link = self + 0x360u + 0x74u * i;
        const u32 source = rec + i;
        const Fp at60 = fl(rt, state + 0x60u);
        const Fp travel = fl(rt, link + 0x14u);
        if (travel.v != 0.0f)
            pf(rt, link + 0x10u, pm(-fl(rt, state + 0x13D0u), 0.5f) / travel);
        const Fp compression = fl(rt, link + 0x10u);
        pf(rt, link + 0xCu, fl(rt, state + 0x318u) - at60 + compression);
        Fp limit = at60;
        const Fp bound = pm(static_cast<float>(byte(rt, source + 0x92u)), milli);
        const Fp change = compression - at60;
        if (!(limit < bound)) limit = bound;
        const Fp reached = limit + change;
        pf(rt, link + 0x4u, reached);
        const s32 cap = shalf(rt, rec + 0x66u + 0x18u * i);
        const Fp cap_scaled = pm(static_cast<float>(cap), milli);
        const Fp smaller = at60 < cap_scaled ? at60 : cap_scaled;
        if (cap == 0 || smaller <= limit) pf(rt, link, reached);
        else pf(rt, link, smaller + change);
        const Fp maximum = fl(rt, link + 0x44u) / travel;
        const Fp bound2 = compression + pm(static_cast<float>(byte(rt, source + 0x94u)), milli);
        pf(rt, link + 0x8u, bound2);
        if (maximum < bound2) pf(rt, link + 0x8u, maximum);
    }

    // 0x08943D20: the two axle positions and the height difference between them.
    {
        const Fp front = fl(rt, self + 0x368u);
        const Fp rear = fl(rt, self + 0x3DCu);
        const Fp front2 = fl(rt, self + 0x36Cu);
        const Fp rear2 = fl(rt, self + 0x3E0u);
        pf(rt, self + 0x3ACu, front);
        const Fp a = front2 - front;
        const Fp b = rear2 - rear;
        pf(rt, self + 0x420u, rear);
        if (b < a) pf(rt, self + 0x420u, rear - (a - b));
        else if (a < b) pf(rt, self + 0x3ACu, front - (b - a));
    }
    // 0x08943D7C: the rotation limit for the speed table.
    {
        const u32 raw = half(rt, self + 0x23Cu);
        const Fp limit = pm(static_cast<float>(raw), f32(0x3DD67750u))
                            / fl(rt, self + 0x2F0u + 4u * byte(rt, self + 0x280u));
        pf(rt, self + 0x1360u, limit);
        if (f32(0x43A6AAABu) < limit) pf(rt, self + 0x1360u, f32(0x43A6AAABu));
    }
    // 0x08943DC8: the two remaining scales.
    {
        const Fp scaled = pm(fl(rt, self + 0x13A0u), fl(rt, self + 0x320u));
        const Fp doubled = scaled + scaled;
        const Fp quarter = doubled + doubled;
        pf(rt, self + 0x13B0u, doubled);
        pf(rt, self + 0x13ACu, fl(rt, self + 0x68u) / quarter);
    }
    // The original reloads these four from its frame words (0x15C, 0x158, 0x164, 0x160) at each use.
    const auto geo1 = [&] { return word(rt, frame.at(0x15Cu)); };
    const auto geo2 = [&] { return word(rt, frame.at(0x158u)); };
    const auto mode_r = [&] { return word(rt, frame.at(0x164u)); };
    const auto speeds_r = [&] { return word(rt, frame.at(0x160u)); };
    call(rt, ctx, 0x0894CA04u, {geo1(), frame.at(0x50u), mode_r()});
    pf(rt, self + 0x1358u, fl(rt, frame.at(0x50u)));
    pf(rt, self + 0x135Cu, pm(fl(rt, frame.at(0x54u)), f10));
    if (call(rt, ctx, 0x0895BBA4u, {geo2()}) != 0u) {
        const u32 limit = half(rt, frame.at(0x58u));
        const u32 cap = half(rt, geo2() + 0x36u) - 0x1F4u;
        const s32 smaller = static_cast<s32>(limit) < static_cast<s32>(cap) ? static_cast<s32>(limit)
                                                                             : static_cast<s32>(cap);
        put_half(rt, geo2() + 0x48u, static_cast<u32>(smaller));
    }

    // 0x08943E48: a helper's veto short-circuits the speed table with 50.000004f.
    if (call(rt, ctx, 0x0893EB40u, {geo2()}) == 0u) {
        const s32 raw = static_cast<s32>(ctx.fpu_float_to_word(pm(fl(rt, self + 0x1360u),
                                                                       f32(0x40666666u)).v, 1u));  // 3.6f
        const u32 step = static_cast<u32>(raw / 500 + 1);  // 0x08943E74: mulhi by 0x10624DD3 then sra 5 (not 6) = raw / 500, truncating toward zero
        Fp f25b;
        const u32 selector = byte(rt, self + 0x270u);
        if (selector == 0u) {
            f25b = pm(callf(rt, ctx, 0x08B499B8u, {}, {fl(rt, self + 0x139Cu)}).f0,
                           fl(rt, self + 0x1380u));
        } else if (selector == 1u) {
            f25b = pm(callf(rt, ctx, 0x08B499B8u, {}, {fl(rt, self + 0x1398u)}).f0,
                           fl(rt, self + 0x137Cu));
        } else {
            const Fp first = pm(callf(rt, ctx, 0x08B499B8u, {}, {fl(rt, self + 0x1398u)}).f0,
                                        fl(rt, self + 0x137Cu));
            const Fp second = pm(callf(rt, ctx, 0x08B499B8u, {}, {fl(rt, self + 0x139Cu)}).f0,
                                         fl(rt, self + 0x1380u));
            f25b = pm(first + second, 0.5f);
        }
        // 0x08943F18: the speed table itself.
        if (raw > 0) {
            u32 gear = 1u;
            u32 speed = 0u;
            u32 teeth = geo2() + 0x38u;
            u32 radius_index = geo2() + 0x4u;
            for (;;) {
                const Fp step_speed = pm(static_cast<float>(static_cast<s32>(speed)), f32(0x3E8E38E4u));
                pf(rt, frame.at(0x4u), 1.0f);
                pf(rt, frame.at(0x0u), pm(step_speed, fl(rt, radius_index + 0x80u)));
                call(rt, ctx, 0x0895BBD8u, {geo2(), frame.at(0x0u), frame.at(0x4u)});
                const s32 angle = static_cast<s32>(
                    ctx.fpu_float_to_word((pm(fl(rt, frame.at(0x0u)), 60.0f) / f32(0x40C90FDBu)).v, 1u));
                const Fp first = callf(rt, ctx, 0x0894BF60u, {geo1(), mode_r()}, {fl(rt, frame.at(0x0u))}).f0;
                const Fp second = callf(rt, ctx, 0x0894BFF4u, {geo1()}, {first, fl(rt, frame.at(0x0u))}).f0;
                Fp reach = pm(f25b, pm(second, fl(rt, radius_index + 0x80u)));
                const Fp squared = pm(step_speed, step_speed);
                if (call(rt, ctx, 0x0895BBA4u, {geo2()}) != 0u)
                    reach = pm(reach, fl(rt, frame.at(0x4u)));
                const Fp base_term = pm(squared, fl(rt, self + 0x1404u)) + fl(rt, self + 0x13CCu);
                const Fp total_base = pm(squared, fl(rt, self + 0x1408u)) + base_term;
                const u32 curve_entry = speeds_r() + 0x4u;
                const Fp curve = callf(rt, ctx, 0x089467ACu, {curve_entry}, {step_speed}).f0;
                const Fp scaled = pm(pm(curve, fl(rt, curve_entry + 0x148u)), total_base);
                Fp total;
                if (byte(rt, self + 0x52u) == 8u) {
                    const Fp extra = callf(rt, ctx, 0x08954AE0u, {}, {}).f0;
                    total = scaled + pm(pm(squared, fl(rt, self + 0x1400u)), extra);
                } else {
                    total = scaled + pm(squared, fl(rt, self + 0x1400u));
                }
                if (total < reach) pf(rt, self + 0x1360u, step_speed);
                if (call(rt, ctx, 0x0895BBA4u, {geo2()}) == 0u) {
                    if (gear < byte(rt, geo2() + 0x10u) && static_cast<s32>(half(rt, teeth)) < angle) {
                        gear += 1u;
                        radius_index += 4u;
                        teeth += 2u;
                    }
                }
                speed += step;
                if (static_cast<s32>(speed) >= raw) break;
            }
        }
    } else {
        pf(rt, self + 0x1360u, f32(0x42480001u));  // 50.000004f
    }
    // 0x08944090: the last two calls and v0 = 0.
    const u32 last = byte(rt, rec + 0x122u);
    callf(rt, ctx, 0x08957044u, {self, last}, {fl(rt, frame.at(0x50u))});
    pf(rt, self + 0x1368u, callf(rt, ctx, 0x08948D04u, {self, frame.at(0x50u)}).f0);
    ctx.gpr[2] = 0u;
}

} // namespace
} // namespace big_089426C4
} // namespace gt::game
GT_DECOMP(0x089426C4u, gt::game::big_089426C4::func_089426C4, gt::ReturnKind::Word);

