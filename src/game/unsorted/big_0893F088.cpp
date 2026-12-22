// Main-session batch 1078 (draft): func_0893F088, a per-frame float update of a car's steering/ slide state (v0 is not
// part of its contract, the result is the float in $f0 = f26 + f22). Written from tools.disasm block by block; the
// float registers keep their asm names (fNN) because most of them live across the whole body.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace big_0893F088 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;

inline float K(u32 bits) { return std::bit_cast<float>(bits); }
inline float mul(float a, float b) { return psp_mul(a, b); }
inline u32 byte_at(Runtime &rt, u32 a) { return rt.memory().load8(a); }
inline void put_byte(Runtime &rt, u32 a, u32 v) { rt.memory().store8(a, static_cast<std::uint8_t>(v)); }

constexpr float kTick = std::bit_cast<float>(0x38DBC304u);
constexpr float kTwoPi = std::bit_cast<float>(0x40C90FDBu);
constexpr float kSixty = 60.0f;
constexpr u32 kSteerTable = 0x08CDDF9Cu;

float table(Runtime &rt, AllegrexContext &ctx, u32 address, float x) {
    return call_guest(rt, ctx, 0x089468C0u, {address}, {x}).f0;  // 0x089468C0(table, x): the table lookup
}
float curve(Runtime &rt, AllegrexContext &ctx, u32 self, float x) {
    return call_guest(rt, ctx, 0x0893ECC4u, {self}, {x}).f0;
}

void func_0893F088(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x70u);
    const u32 self = ctx.gpr[4];  // s3
    const u32 obj = word(rt, self + 8u);  // s0
    const u32 owner0 = word(rt, self + 0xCu);
    const u32 cfg = owner0 + 0x270u;  // s1 until the kind test
    const u32 st = obj + 0x778u;  // s2

    // f30: frame time.
    float f30 = call_guest(rt, ctx, 0x0895549Cu, {self}, {}).f0;
    float f1 = float_at(rt, obj + 0x5ECu);
    const u32 unit = rt.memory().load16(word(rt, self + 0xCu) + 0x23Eu);
    const float f25 = mul(static_cast<float>(unit), K(0x3DD67750u));
    u32 vc = (f1 == 0.0f) ? 1u : 0u;  // [sp+0xC]

    const u32 dir = byte_at(rt, obj + 0x5F8u);  // a1 / s4
    float f23 = mul(float_at(rt, obj + 0x5FCu + byte_at(rt, cfg + 2u) * 4u), float_at(rt, cfg + 0x58u + dir * 4u));
    if (dir == 0u) f23 = -f23;

    u32 s6 = 0u;
    if (vc != 0u) {
        if (K(0x3F4CCCCDu) < float_at(rt, obj + 0x538u) && 0.0f < float_at(rt, obj + 0x530u)) s6 = 1u;
    }

    // Gear/mode hysteresis on the byte at st+9 from the value at st+4.
    float x = mul(float_at(rt, st + 4u), 8.0f) + 0.5f;
    u32 mode = byte_at(rt, st + 9u);
    if (mode == 1u) {
        if (K(0x40D9999Au) <= x) { mode = 0u; put_byte(rt, st + 9u, 0u); }
        else if (x < K(0x3FC00000u)) { mode = 2u; put_byte(rt, st + 9u, 2u); }
    } else if (mode == 0u) {
        if (x < K(0x40C66666u)) { mode = 1u; put_byte(rt, st + 9u, 1u); }
    } else if (mode == 2u) {
        if (K(0x40200000u) <= x) { mode = 1u; put_byte(rt, st + 9u, 1u); }
    }
    const u32 s7 = (mode == 2u) ? 1u : 0u;
    const u32 v8 = (mode != 0u) ? 1u : 0u;  // [sp+8]
    const u32 kind = byte_at(rt, cfg + 0x12u);

    float f21 = float_at(rt, obj + 0x6C4u);
    u32 slide = 0u;  // s1
    if (kind == 3u) slide = !(f21 < K(0x3CE38E3Au)) ? 1u : 0u;

    const float f31_zero = 0.0f;
    float f31 = f31_zero;
    float f28 = 0.0f;
    if (dir == 0u) {
        slide = 0u;
    } else if (slide != 0u) {
        const float a = float_at(rt, obj + 0x534u);
        const float f22c = K(0x3DCCCCCDu);
        const float t = (a >= f22c) ? table(rt, ctx, 0x08CDDF9Cu, f21) : table(rt, ctx, 0x08CDDF48u, f21);
        if (a >= f22c) f31 = mul(t, a - f22c) / K(0x3F666666u);
        else f31 = mul(t, a - f22c) / K(0xBDCCCCCDu);
        if (!(f31 <= 0.0f)) {
            float f2 = mul(float_at(rt, obj + 0x57Cu), mul(float_at(rt, obj + 0x590u), kSixty) / kTwoPi);
            f2 = mul(f2, kTick);
            if (f2 < f31) {
                if (f21 < 0.0f) {
                    f28 = f31 - 0.0f;
                } else if (!(f21 < K(0x40B1C71Du))) {
                    f28 = f31 - K(0x41C80000u);
                } else {
                    f28 = f31 - mul(f21, K(0x40900000u));
                }
                if (f28 < 0.0f) f28 = 0.0f;
            } else {
                f28 = f31;
            }
        } else {
            f28 = 0.0f;
        }
    }

    // f27: smoothed lateral factor.
    const float f22in = float_at(rt, obj + 0x534u);
    float f22 = f22in;
    float f27 = f22in;
    {
        const float f0 = (dir != 0u) ? f21 : -f21;
        const float limit = K(0x40855556u);
        if (!(f0 <= limit)) {
            float t = (limit - f0) / limit;
            float k = 0.0f;
            if (!(0.0f < t)) {
                if (t < -1.0f) k = K(0xBF4CCCCDu);
                else k = mul(t, K(0x3F4CCCCDu));
            }
            f27 = k + mul(f22in, 1.0f - k);
        }
    }

    // f20 / f26: steering contribution.
    float f20;
    const float f538 = float_at(rt, obj + 0x538u);
    bool check_curve;  // true when the "0 <= f20" shortcut did not apply
    if (!(f538 <= 0.0f) && vc == 0u) {  // c.le.s + bc1t: a NaN takes this path
        const float f2m = mul(f538, -4.0f);
        const float mag = (f23 < 0.0f) ? -f23 : f23;
        float f0 = mul(mag, K(0x3CC391D1u));
        if (1.0f < f0) f0 = 1.0f;
        f20 = mul(f0, f2m);
        if (f20 < -1.0f) f20 = -1.0f;
        check_curve = !(0.0f <= f20);
    } else {
        f20 = f27;
        if (f23 < 0.0f) {
            float f0 = mul(f23 / K(0x43517084u) + 1.0f, 4.0f);
            if (1.0f < f0) f0 = 1.0f;
            else if (f0 < 0.0f) f0 = 0.0f;
            f20 = mul(f27, f0);
        }
        check_curve = !(0.0f <= f20);
    }
    float f26 = 0.0f;
    if (!check_curve || K(0x3DD67750u) <= f23 || f23 <= K(0xBDD67750u)) {
        f26 = mul(curve(rt, ctx, self, f23), f20);
    }
    if (s6 != 0u) f26 = 0.0f;
    if (byte_at(rt, obj + 0xDu) != 0u) f26 = 0.0f;
    if (slide != 0u) f26 = 0.0f;

    const float f29 = mul(f23, kSixty) / kTwoPi;
    float f24 = mul(mul(f26, f29), kTick);
    if (f23 < 0.0f) f24 = -f24;

    u32 v4 = (s6 == 0u && 0.0f < f26) ? 1u : 0u;  // [sp+4]
    u32 v0s = (f26 < 0.0f && vc == 0u) ? 1u : 0u;  // [sp+0]

    const u32 owner = word(rt, self + 0xCu);
    const u32 cls = byte_at(rt, owner + 0x282u);
    f20 = (cls == 3u) ? K(0x4402E653u) : (cls == 2u) ? K(0x43EB9E95u) : K(0x43D17084u);
    float f2 = (dir == 1u) ? f22in : 0.0f;
    float f5 = f20;
    u32 s5 = 1u;
    if (s6 == 0u) {
        s5 = 0u;
        f5 = 0.0f;
        if (!(f21 < 0.0f)) {
            bool tbl_path = false;
            if (!(f21 >= K(0x419B8E39u))) {
                if (slide != 0u) tbl_path = true;
                else if (K(0x41200000u) <= f24) f5 = mul(f20, f2);
            } else {
                if (slide != 0u) tbl_path = true;
                else f5 = mul(f20, f2);
            }
            if (tbl_path) {
                const float t = table(rt, ctx, 0x08CDDF3Cu, f28);
                f5 = (f20 < t) ? f20 : t;
                f21 = float_at(rt, obj + 0x6C4u);
                s5 = 0u;
            }
        }
    }
    (void)f2;

    f28 = 0.0f;
    const float f104 = K(0x42D17084u);
    if (K(0x419B8E39u) <= f21) {
        if (f5 < f104) {
            if (v8 != 0u) { f28 = f104; f5 = f104; f2 = -f104; s5 = 1u; }
            else { f5 = f104; f2 = K(0x42D388AEu); }
        } else {
            f2 = -f104;
        }
    } else {
        f2 = -f104;
    }
    if (f5 < f25 && s7 == 0u) {
        f5 = 0.0f;
        if (float_at(rt, obj + 0x530u) == 0.0f) f2 = K(0x42D388AEu);
    }
    const float f6 = float_at(rt, obj + 0x590u);
    u32 at_limit = (f6 < f2) ? 1u : 0u;  // fp

    if (v8 != 0u && s6 == 0u) {
        f28 = K(0x43517084u);
        if (s7 == 0u) f28 = f104;
        if (f5 < f25) s5 = 1u;
        const float f0 = f28 + f5;
        at_limit = 0u;
        if (!(f20 < f0)) {
            f5 = f0;
        } else {
            if (s7 == 0u) f28 = f20 - f5;
            f5 = f20;
        }
    }
    f1 = mul(f5 - f23, K(0x40200000u));
    const float f4in = float_at(rt, st);
    float lim_hi = K(0x4482E653u), lim_lo = K(0xC482E653u);
    if (byte_at(rt, owner + 0x282u) != 3u) { lim_lo = K(0xC42A2B6Bu); lim_hi = K(0x442A2B6Bu); }
    float f3 = f5 + f1;
    if (lim_hi < f3 || f3 < lim_lo) {
        f3 = (lim_hi < f3) ? lim_hi : lim_lo;
        f5 = f23 + (f3 - f23) / K(0x40600000u);
        if (f5 < f25) f5 = 0.0f;
    }

    const float big = K(0x45A39FE7u);
    float push;
    if (f25 <= f6) {
        if (f6 <= f25) { push = big; if (!(f5 == 0.0f)) push = 0.0f; }
        else push = 0.0f;
    } else {
        if (f5 < f25) { push = big; if (!(f5 == 0.0f)) push = 0.0f; }
        else push = big;
    }

    float f4 = f4in;
    if (f4in < f3) {
        if (push == 0.0f) push = K(0x4482E653u);
        f4 = f4in + mul(push, f30);
        if (f3 < f4) f4 = f3;
    } else if (f3 < f4in) {
        if (push == 0.0f) push = K(0x4402E653u);
        f4 = f4in - mul(push, f30);
        if (f4 < f3) f4 = f3;
    }
    float f1b = f4 - f23;
    put_float(rt, st, f4);
    u32 s4 = 1u;
    f1b = f1b / K(0x40600000u);
    f4 = f23 + f1b;
    put_float(rt, obj + 0x590u, f4);
    if (!(f25 <= f4)) s4 = 0u;

    f22 = 0.0f;
    if (s4 == 0u || at_limit != 0u) {
        f20 = f22;
        f4 = float_at(rt, obj + 0x590u);
    } else {
        float f12 = 1.0f;
        if (slide == 0u) {
            const float f0 = f5 / K(0x43D17084u);
            f12 = f0 + 0.0f;
            if (1.0f < f12) f12 = 1.0f;
        }
        f22 = call_guest(rt, ctx, 0x089491A0u, {self}, {f12}).f0;
        if (slide == 0u) {
            if (mul(f27, f22) < 0.0f) f22 = 0.0f;
        }
        f4 = float_at(rt, obj + 0x590u);
        f20 = mul(mul(f22, mul(f4, kSixty) / kTwoPi), kTick);
    }
    if (slide != 0u) f24 = f31 - f20;

    {
        const u32 own2 = word(rt, self + 0xCu);
        const float f3b = float_at(rt, word(rt, self + 8u) + 0x590u);
        const float f0 = mul(static_cast<float>(rt.memory().load16(own2 + 0x23Eu)), K(0x3DD67750u));
        f5 = 0.0f;
        if (!(f3b < f0) && !(f20 <= 0.0f)) {
            const float f12 = mul(f4, kSixty) / kTwoPi;
            if (byte_at(rt, own2 + 0x282u) == 1u) f5 = mul(f20, table(rt, ctx, 0x08CDE010u, f12));
            else f5 = mul(f20, table(rt, ctx, 0x08CDDFCCu, f12));
        }
    }
    put_float(rt, obj + 0x5C4u, float_at(rt, obj + 0x5C4u) + mul(f5, f30));
    float f3x = 0.0f;
    f21 = 0.0f;
    if (0.0f < f20) {
        bool tick_f21 = false;
        if (s5 != 0u) {
            f3x = f22;
            f22 = 0.0f;
            if (slide != 0u) {
                f21 = f20;
                f20 = 0.0f;
                f24 = f24 + f21;
                f3x = 0.0f;
            } else {
                tick_f21 = true;
            }
        } else if (slide != 0u) {
            f21 = mul(f28, f20) / float_at(rt, obj + 0x590u);
            if (f20 < f21) f21 = f20;
            else if (f21 < 0.0f) f21 = 0.0f;
            f20 = f20 - f21;
            f24 = f24 + f21;
            f3x = 0.0f;
        } else {
            float t = mul(f28, f22) / float_at(rt, obj + 0x590u);
            if (f22 < t) t = f22;
            else if (t < 0.0f) t = 0.0f;
            f22 = f22 - t;
            f3x = t + f22 / K(0x40600000u);
            tick_f21 = true;
        }
        if (tick_f21) {
            f21 = 0.0f;
            if (0.0f < f3x) f21 = mul(mul(mul(float_at(rt, obj + 0x590u), kSixty) / kTwoPi, f3x), kTick);
        }
    }
    // Second pass over the motion terms (label FD38).
    float f22l = f22;
    if (s4 != 0u && s5 == 0u) {
        if (slide != 0u) {
            f22l = 0.0f;
            if (!(f29 < K(0x42C80000u))) f22l = f20 / mul(f29, kTick);
        } else {
            f22l = mul(f22l, K(0x40200000u)) / K(0x40600000u);
        }
    }
    f22 = f22l;
    u32 moving;
    if (slide != 0u) {
        moving = (0.0f < f21) ? 1u : 0u;
        if (0.0f < f31 && 0.0f < f20) moving = 1u;
    } else {
        moving = (0.0f < f3x) ? 1u : 0u;
    }

    if (s7 != 0u && f21 < f24) {
        float r = f21 / f24;
        if (r < 0.0f) r = -r;
        f26 = mul(f26, r);
        f24 = f21;
    }
    if (slide != 0u) {
        const float f2c = curve(rt, ctx, self, f23);
        const float f1c = mul(f29, kTick);
        float f0 = mul(f2c, f1c);
        if (f0 < 0.0f) f0 = -f0;
        if (f0 < f24) {
            f26 = f2c;
            f24 = f0;
        } else {
            f0 = -f0;
            f26 = -f2c;
            if (f24 < f0) {
                f24 = f0;
            } else if (f29 <= K(0xBDD67750u) || K(0x3DD67750u) <= f29) {
                f26 = f24 / f1c;
            } else {
                f26 = f2c;
                if (!(0.0f <= f24)) f26 = -f2c;
            }
        }
    }

    {
        const u32 own3 = word(rt, self + 0xCu);
        float f0 = mul(f21 - f24, K(0x447A0000u));
        f0 = f0 / ((byte_at(rt, own3 + 0x282u) == 3u) ? K(0x43FA0000u) : K(0x43890000u));
        f0 = mul(f30, f0);
        const float inc = f0 / K(0x46B6D000u);
        const float sum = inc + float_at(rt, st + 4u);
        put_float(rt, st + 4u, sum);
        if (1.0f < sum) put_float(rt, st + 4u, 1.0f);
        else if (sum < 0.0f) put_float(rt, st + 4u, 0.0f);
        f1 = inc;
    }

    if (slide == 0u) {
        if (at_limit != 0u) s4 = 0u;
    } else {
        if (s6 == 0u && 0.0f < f24) v4 = 1u;
        if (f24 < 0.0f && vc == 0u) v0s = 1u;
        if (at_limit != 0u) s4 = 0u;
    }

    put_byte(rt, st + 8u, 0u);
    if (s6 != 0u) {
        put_byte(rt, st + 8u, 5u);
    } else if (s4 != 0u && s5 == 0u && 0.0f < f22 && 0.0f < f31) {
        put_byte(rt, st + 8u, 5u);
    } else if (v4 != 0u) {
        put_byte(rt, st + 8u, byte_at(rt, st + 8u) | 4u);
    } else if (v0s != 0u && f31 < 0.0f) {
        put_byte(rt, st + 8u, 2u);
    }
    if (moving != 0u || byte_at(rt, st + 9u) != 0u) put_byte(rt, st + 8u, byte_at(rt, st + 8u) | 8u);
    if (0.0f < f1) put_byte(rt, st + 8u, byte_at(rt, st + 8u) | 0x10u);
    else if (f1 < 0.0f) put_byte(rt, st + 8u, byte_at(rt, st + 8u) | 0x20u);

    ctx.fpr[0] = f26 + f22;
}
} // namespace
} // namespace big_0893F088
} // namespace gt::game

#define BIGF(address, name, kind) GT_DECOMP(address, gt::game::big_0893F088::name, gt::ReturnKind::kind)
BIGF(0x0893F088u, func_0893F088, Float);
