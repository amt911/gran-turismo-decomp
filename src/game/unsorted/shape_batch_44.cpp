// shape_batch_44: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_44 {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

// A guest call that leaves v0 (and v1) as the callee did.
[[maybe_unused]] u32 call(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments = {}) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.v0;
}
// A guest call with float arguments ($f12 on): v0, v1 and f0 are left as the callee did.
[[maybe_unused]] GuestResult call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, {}, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result;
}

// Allegrex trunc.w.s: toward zero, NaN or out of range gives 0x7FFFFFFF (INT_MIN below the range).
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

// A guest call with integer arguments whose result is in f0.
[[maybe_unused]] float call_float_return(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, {});
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
    return result.f0;
}
} // namespace

// HSV (hue in degrees, saturation, value) to RGB.
void func_088F7964(Runtime &rt, AllegrexContext &ctx) {
    const u32 rgb = ctx.gpr[4];
    const u32 hsv = ctx.gpr[5];
    const float saturation = float_at(rt, hsv + 4u);
    const float value = float_at(rt, hsv + 8u);
    const float hue = float_at(rt, hsv);
    if (saturation == 0.0f) {
        put_float(rt, rgb, value);
        put_float(rt, rgb + 8u, value);
        put_float(rt, rgb + 4u, value);
        return;
    }
    float sector = 0.0f;
    if (!(360.0f <= hue) && !(hue < 0.0f)) sector = hue / 60.0f;
    const s32 index = trunc_w_s(sector);
    const float low = psp_mul(value, 1.0f - saturation);
    const float fraction = sector - static_cast<float>(index);
    const float falling = psp_mul(value, 1.0f - psp_mul(saturation, fraction));
    const float rising = psp_mul(value, 1.0f - psp_mul(saturation, 1.0f - fraction));
    switch (static_cast<u32>(index)) {
    case 0u:
        put_float(rt, rgb + 8u, low);
        put_float(rt, rgb, value);
        put_float(rt, rgb + 4u, rising);
        break;
    case 1u:
        put_float(rt, rgb + 8u, low);
        put_float(rt, rgb, falling);
        put_float(rt, rgb + 4u, value);
        break;
    case 2u:
        put_float(rt, rgb + 8u, rising);
        put_float(rt, rgb, low);
        put_float(rt, rgb + 4u, value);
        break;
    case 3u:
        put_float(rt, rgb + 8u, value);
        put_float(rt, rgb, low);
        put_float(rt, rgb + 4u, falling);
        break;
    case 4u:
        put_float(rt, rgb + 8u, value);
        put_float(rt, rgb, rising);
        put_float(rt, rgb + 4u, low);
        break;
    default:
        put_float(rt, rgb + 8u, falling);
        put_float(rt, rgb, value);
        put_float(rt, rgb + 4u, low);
        break;
    }
}

// Quaternion (x, y, z, w) to three Euler angles.
void func_08C52548(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    const u32 third = ctx.gpr[7];
    GuestFrame frame(ctx, 0x30u);
    const float w = float_at(rt, quaternion + 0xCu);
    const float y = float_at(rt, quaternion + 4u);
    const float x = float_at(rt, quaternion);
    const float z = float_at(rt, quaternion + 8u);
    const float yw = psp_mul(y, w);
    float sine = psp_mul(x, z) + yw;
    sine = sine + sine;
    const float xx = psp_mul(x, x);
    const float xw = psp_mul(x, w);
    const float xy = psp_mul(x, y);
    const float yz = psp_mul(y, z);
    const float yy = psp_mul(y, y);
    const float zz = psp_mul(z, z);
    const float zw = psp_mul(z, w);
    const float angle = call_float(rt, ctx, 0x08C5250Cu, {sine}).f0;
    put_float(rt, second, angle);
    const float cosine = call_float(rt, ctx, 0x08B499B8u, {angle}).f0;
    const float difference = xy - zw;
    const float from_yy = 0.5f - yy;
    const float from_zz = 0.5f - zz;
    const float numerator = -difference;
    const float denominator = from_yy - zz;
    if (cosine != 0.0f) {
        const float result = call_float(rt, ctx, 0x08B4A430u, {numerator, denominator}).f0;
        const float other = yz - xw;
        const float other_base = 0.5f - xx;
        put_float(rt, third, result);
        const float last = call_float(rt, ctx, 0x08B4A430u, {-other, other_base - yy}).f0;
        put_float(rt, first, last);
    } else {
        const float sum = xw + yz;
        const float base = from_zz - xx;
        put_float(rt, third, 0.0f);
        const float last = call_float(rt, ctx, 0x08B4A430u, {sum, base}).f0;
        put_float(rt, first, last);
    }
}

// The four bytes of a packed word, each as a fraction of a constant, into the non-null outputs.
void func_08B52E2C(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = ctx.gpr[4];
    const u32 second = ctx.gpr[5];
    const u32 third = ctx.gpr[6];
    const u32 fourth = ctx.gpr[7];
    if (first != 0u) {
        const u32 byte = word(rt, 0x08CE0DC8u) & 0xFFu;
        put_float(rt, first, static_cast<float>(byte) / float_at(rt, 0x08CB6188u));
    }
    if (second != 0u) {
        const u32 byte = (word(rt, 0x08CE0DC8u) >> 8) & 0xFFu;
        put_float(rt, second, static_cast<float>(byte) / float_at(rt, 0x08CB6188u));
    }
    if (third != 0u) {
        const u32 byte = rt.memory().load16(0x08CE0DCAu) & 0xFFu;
        put_float(rt, third, static_cast<float>(byte) / float_at(rt, 0x08CB6188u));
    }
    if (fourth != 0u) {
        const u32 byte = rt.memory().load8(0x08CE0DCBu) & 0xFFu;
        put_float(rt, fourth, static_cast<float>(byte) / float_at(rt, 0x08CB6188u));
    }
}

// Widens three pairs of bounds with the points that a record's flags select.
void func_08AF5F54(Runtime &rt, AllegrexContext &ctx) {
    u32 bounds = ctx.gpr[4];
    const u32 record = ctx.gpr[5];
    u32 points = record;
    for (u32 i = 0u; i != 3u; ++i) {
        if (((rt.memory().load8(record + 0xDu) >> i) & 1u) != 0u) {
            u32 flags = rt.memory().load8(record + 0xFu);
            if (((flags >> i) & 1u) != 0u) {
                float upper = float_at(rt, points + 0x28u);
                const float current = float_at(rt, bounds + 0xCu);
                if (upper < current) upper = current;
                put_float(rt, bounds + 0xCu, upper);
                flags = rt.memory().load8(record + 0xFu);
            }
            if ((flags & (8u << i)) != 0u) {
                float lower = float_at(rt, points + 0x34u);
                const float current = float_at(rt, bounds + 0xCu);
                if (!(lower < current)) lower = current;
                put_float(rt, bounds + 0xCu, lower);
            }
        } else {
            put_float(rt, bounds + 0xCu, float_at(rt, points + 0x5Cu));
        }
        u32 other = rt.memory().load8(record + 0xEu);
        if ((other & (9u >> i)) != 0u) {
            if (((other >> i) & 1u) != 0u) {
                float upper = float_at(rt, points + 0x10u);
                const float current = float_at(rt, bounds);
                if (upper < current) upper = current;
                put_float(rt, bounds, upper);
                other = rt.memory().load8(record + 0xEu);
            }
            if ((other & (8u << i)) != 0u) {
                float lower = float_at(rt, points + 0x1Cu);
                const float current = float_at(rt, bounds);
                if (!(lower < current)) lower = current;
                put_float(rt, bounds, lower);
            }
        } else {
            put_float(rt, bounds, float_at(rt, points + 0x50u));
        }
        bounds += 4u;
        points += 4u;
    }
}

// Creates a mutex-guarded thread and starts it; returns 0 on success, else an error code.
void func_08B82568(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0x80440003u;
    if (word(rt, 0x08D72E4Cu) == 1u) {
        const u32 semaphore = call(rt, ctx, 0x08C7AA30u, {0x08C95D18u, 0x200u, 0u, 0u, 1u});
        put(rt, 0x08D740E8u, semaphore);
        if (static_cast<s32>(semaphore) < 0) {
            result = semaphore;
        } else {
            put(rt, 0x08D72E50u, 0u);
            const u32 thread = call(rt, ctx, 0x08C7AA18u, {0x08C95D28u, 0x08B83234u, argument, 0x200u, 0u, 0u});
            u32 error = thread != 0x80020193u ? 0x80440003u : 0x80440012u;
            put(rt, 0x08D740D4u, thread);
            bool started = false;
            if (static_cast<s32>(thread) >= 0) {
                put(rt, 0x08D740DCu, argument);
                started = call(rt, ctx, 0x08C7A9D0u, {thread, 0xCu, 0x08D740D4u}) == 0u;
                error = 0x80440003u;
            }
            if (started) {
                (void)call(rt, ctx, 0x08C7A988u, {0x2710u});
                put(rt, 0x08D72E4Cu, 3u);
                result = 0u;
            } else {
                (void)call(rt, ctx, 0x08C7A9C8u, {word(rt, 0x08D740E8u)});
                put(rt, 0x08D740E8u, 0xFFFFFFFFu);
                result = error;
            }
        }
    }
    ctx.gpr[2] = result;
}

// One-time construction of guarded static objects and their links.
void func_08B8EF38(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (rt.memory().load8(0x08D75158u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75158u}) != 0u) {
        if (rt.memory().load8(0x08D74FF0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FF0u}) != 0u) {
            put(rt, 0x08D75254u, 0x08CBF5C0u);
            put(rt, 0x08D75250u, 0x08D75258u);
            put(rt, 0x08D7524Cu, 0u);
            (void)call(rt, ctx, 0x08B64494u, {0x08D74FF0u});
        }
        put(rt, 0x08D75270u, 0x08D7524Cu);
        if (rt.memory().load8(0x08D75138u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75138u}) != 0u) {
            put(rt, 0x08D75248u, 0x00000000u);
            put(rt, 0x08D75244u, 0x00000000u);
            put(rt, 0x08D75240u, 0u);
            (void)call(rt, ctx, 0x08B64494u, {0x08D75138u});
        }
        put(rt, 0x08D75274u, 0x08D75240u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D75158u});
    }
    if (rt.memory().load8(0x08D75150u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75150u}) != 0u) {
        put(rt, 0x08D7526Cu, 0x08CBF5C0u);
        put(rt, 0x08D75268u, 0x08D75270u);
        put(rt, 0x08D75264u, 0u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D75150u});
    }
    ctx.gpr[2] = 0x08D75264u;
}

// One-time construction of guarded static objects and their links.
void func_08BA5C2C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (rt.memory().load8(0x08D75158u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75158u}) != 0u) {
        if (rt.memory().load8(0x08D74FF0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FF0u}) != 0u) {
            put(rt, 0x08D75254u, 0x08CBF5C0u);
            put(rt, 0x08D75250u, 0x08D75258u);
            put(rt, 0x08D7524Cu, 0u);
            (void)call(rt, ctx, 0x08B64494u, {0x08D74FF0u});
        }
        put(rt, 0x08D75270u, 0x08D7524Cu);
        if (rt.memory().load8(0x08D75138u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75138u}) != 0u) {
            put(rt, 0x08D75248u, 0x00000000u);
            put(rt, 0x08D75244u, 0x00000000u);
            put(rt, 0x08D75240u, 0u);
            (void)call(rt, ctx, 0x08B64494u, {0x08D75138u});
        }
        put(rt, 0x08D75274u, 0x08D75240u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D75158u});
    }
    if (rt.memory().load8(0x08D75150u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75150u}) != 0u) {
        put(rt, 0x08D7526Cu, 0x08CBF5C0u);
        put(rt, 0x08D75268u, 0x08D75270u);
        put(rt, 0x08D75264u, 0u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D75150u});
    }
    ctx.gpr[2] = 0x08D75264u;
}


// One-time construction of a tree of guarded static objects and their links.
void func_08C44E60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (rt.memory().load8(0x08D74F88u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F88u}) != 0u) {
        if (rt.memory().load8(0x08D74F98u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F98u}) != 0u) {
            if (rt.memory().load8(0x08D74FA8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FA8u}) != 0u) {
                if (rt.memory().load8(0x08D74FC8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC8u}) != 0u) {
                    put(rt, 0x08D772A4u, 0x08CD7988u);
                    put(rt, 0x08D772A0u, 0x08D772A8u);
                    put(rt, 0x08D7729Cu, 0u);
                    (void)call(rt, ctx, 0x08B64494u, {0x08D74FC8u});
                }
                put(rt, 0x08D772B8u, 0x08D7729Cu);
                (void)call(rt, ctx, 0x08B64494u, {0x08D74FA8u});
            }
            if (rt.memory().load8(0x08D74FA0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FA0u}) != 0u) {
                put(rt, 0x08D772B4u, 0x08CD7988u);
                put(rt, 0x08D772B0u, 0x08D772B8u);
                put(rt, 0x08D772ACu, 0u);
                (void)call(rt, ctx, 0x08B64494u, {0x08D74FA0u});
            }
            put(rt, 0x08D772E4u, 0x08D772ACu);
            (void)call(rt, ctx, 0x08B64494u, {0x08D74F98u});
        }
        if (rt.memory().load8(0x08D74F90u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F90u}) != 0u) {
            put(rt, 0x08D772E0u, 0x08CD7994u);
            put(rt, 0x08D772DCu, 0x08D772E4u);
            put(rt, 0x08D772D8u, 0u);
            (void)call(rt, ctx, 0x08B64494u, {0x08D74F90u});
        }
        put(rt, 0x08D772F8u, 0x08D772D8u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D74F88u});
    }
    if (rt.memory().load8(0x08D74F80u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F80u}) != 0u) {
        put(rt, 0x08D772F4u, 0x08CD7998u);
        put(rt, 0x08D772F0u, 0x08D772F8u);
        put(rt, 0x08D772ECu, 0u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D74F80u});
    }
    ctx.gpr[2] = 0x08D772ECu;
}

// One-time construction of a tree of guarded static objects and their links.
void func_08C456E0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (rt.memory().load8(0x08D74F88u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F88u}) != 0u) {
        if (rt.memory().load8(0x08D74F98u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F98u}) != 0u) {
            if (rt.memory().load8(0x08D74FA8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FA8u}) != 0u) {
                if (rt.memory().load8(0x08D74FC8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC8u}) != 0u) {
                    put(rt, 0x08D772A4u, 0x08CD7988u);
                    put(rt, 0x08D772A0u, 0x08D772A8u);
                    put(rt, 0x08D7729Cu, 0u);
                    (void)call(rt, ctx, 0x08B64494u, {0x08D74FC8u});
                }
                put(rt, 0x08D772B8u, 0x08D7729Cu);
                (void)call(rt, ctx, 0x08B64494u, {0x08D74FA8u});
            }
            if (rt.memory().load8(0x08D74FA0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FA0u}) != 0u) {
                put(rt, 0x08D772B4u, 0x08CD7988u);
                put(rt, 0x08D772B0u, 0x08D772B8u);
                put(rt, 0x08D772ACu, 0u);
                (void)call(rt, ctx, 0x08B64494u, {0x08D74FA0u});
            }
            put(rt, 0x08D772E4u, 0x08D772ACu);
            (void)call(rt, ctx, 0x08B64494u, {0x08D74F98u});
        }
        if (rt.memory().load8(0x08D74F90u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F90u}) != 0u) {
            put(rt, 0x08D772E0u, 0x08CD7994u);
            put(rt, 0x08D772DCu, 0x08D772E4u);
            put(rt, 0x08D772D8u, 0u);
            (void)call(rt, ctx, 0x08B64494u, {0x08D74F90u});
        }
        put(rt, 0x08D772F8u, 0x08D772D8u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D74F88u});
    }
    if (rt.memory().load8(0x08D74F80u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74F80u}) != 0u) {
        put(rt, 0x08D772F4u, 0x08CD7998u);
        put(rt, 0x08D772F0u, 0x08D772F8u);
        put(rt, 0x08D772ECu, 0u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D74F80u});
    }
    ctx.gpr[2] = 0x08D772ECu;
}

// A thunk to 0x08B3E280.
void func_08B3E30C(Runtime &, AllegrexContext &ctx) {
    gt::tail_call(ctx, 0x08B3E280u, {});
}

// The name string of an error or status code.
void func_08A4FDB0(Runtime &, AllegrexContext &ctx) {
    u32 name;
    switch (ctx.gpr[4]) {
    case 0x00000000u: name = 0x08CAF21Cu; break;
    case 0x80460001u: name = 0x08CAF230u; break;
    case 0x80460002u: name = 0x08CAF248u; break;
    case 0x80460003u: name = 0x08CAF25Cu; break;
    case 0x80460004u: name = 0x08CAF270u; break;
    case 0x80460005u: name = 0x08CAF284u; break;
    case 0x80460006u: name = 0x08CAF29Cu; break;
    case 0x80460007u: name = 0x08CAF2B4u; break;
    case 0x80460008u: name = 0x08CAF2CCu; break;
    case 0x80460009u: name = 0x08CAF2E4u; break;
    case 0x8046000Au: name = 0x08CAF300u; break;
    case 0x8046000Bu: name = 0x08CAF31Cu; break;
    case 0x8046000Cu: name = 0x08CAF33Cu; break;
    case 0x8046000Du: name = 0x08CAF354u; break;
    case 0x8046000Eu: name = 0x08CAF36Cu; break;
    case 0x8046FFFFu: name = 0x08CAF1FCu; break;
    default: name = 0x08CAF214u; break;
    }
    ctx.gpr[2] = name;
}

// Returns a block to the free list of a heap, merging it with its neighbours.
void func_08BB3490(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    (void)call(rt, ctx, 0x08BB1B30u, {word(rt, handle), word(rt, handle + 4u), frame.at(0u)});
    u32 block = word(rt, handle);
    if (block == 0u) {
        ctx.gpr[2] = 0x08D80000u;
        return;
    }
    if (rt.memory().load8(0x08D75F50u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D75F50u}) != 0u) {
        put(rt, 0x08D75F74u, 0x1001u);
        put(rt, 0x08D75F68u, 0x08D75F68u);
        put(rt, 0x08D75F6Cu, 0u);
        put(rt, 0x08D75F60u, 0u);
        put(rt, 0x08D75F64u, 0u);
        put(rt, 0x08D75F70u, 0x08D75F68u);
        put(rt, 0x08D75F78u, 0u);
        put(rt, 0x08D75F7Cu, 0u);
        put(rt, 0x08D75F80u, 0u);
        put(rt, 0x08D75F5Cu, 0u);
        (void)call(rt, ctx, 0x08B64494u, {0x08D75F50u});
        (void)call(rt, ctx, 0x08B77B1Cu, {0x088B8234u});
    }
    u32 previous = word(rt, 0x08D75F70u);
    block -= 8u;
    for (;;) {
        const u32 next = word(rt, previous);
        if (previous < block && block < next) break;
        if (previous >= next && (previous < block || block < next)) break;
        previous = next;
    }
    const u32 total = word(rt, 0x08D75F7Cu);
    put(rt, 0x08D75F7Cu, total - word(rt, block + 4u));
    const u32 size = word(rt, block + 4u);
    const u32 next = word(rt, previous);
    if (block + (size << 3) == next) {
        const u32 next_size = word(rt, next + 4u);
        const u32 after = word(rt, next);
        put(rt, block + 4u, size + next_size);
        put(rt, block, after);
    } else {
        put(rt, block, next);
    }
    const u32 previous_size = word(rt, previous + 4u);
    if (block == previous + (previous_size << 3)) {
        const u32 block_size = word(rt, block + 4u);
        const u32 after = word(rt, block);
        put(rt, previous + 4u, previous_size + block_size);
        put(rt, previous, after);
    } else {
        put(rt, previous, block);
    }
    put(rt, 0x08D75F70u, previous);
    ctx.gpr[2] = 0x08D75F5Cu;
}

// The value of a tagged number as a double, or the default in (a2, a3).
void func_08B1D5C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 key = ctx.gpr[4];
    u32 low = ctx.gpr[6];
    u32 high = ctx.gpr[7];
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = call(rt, ctx, 0x08B1DEB4u, {0x08D68A94u, key, low, high});
    const u32 node = slot != 0u ? word(rt, slot) : 0u;
    if (node != 0u) {
        switch (word(rt, node)) {
        case 0u:
            low = call(rt, ctx, 0x08B71CE0u, {word(rt, node + 8u)});
            high = ctx.gpr[3];
            break;
        case 1u: {
            const u32 number = word(rt, node + 8u);
            low = call(rt, ctx, 0x08B71CE0u, {number});
            high = ctx.gpr[3];
            if (static_cast<s32>(number) < 0) {
                low = call(rt, ctx, 0x08B71328u, {low, high, 0u, 0x41F00000u});
                high = ctx.gpr[3];
            }
            break;
        }
        case 2u:
            low = call(rt, ctx, 0x08B6EE80u, {word(rt, node + 8u), word(rt, node + 0xCu)});
            high = ctx.gpr[3];
            break;
        case 3u: {
            const u32 value_low = word(rt, node + 8u);
            const u32 value_high = word(rt, node + 0xCu);
            if (static_cast<s32>(call(rt, ctx, 0x08B6EE4Cu, {value_low, value_high, 0u, 0u})) > 0) {
                low = call(rt, ctx, 0x08B6EE80u, {value_low, value_high});
                high = ctx.gpr[3];
            } else {
                // Unsigned: convert half of it (the low bit kept) and add it to itself.
                const u32 carry = value_high << 31;
                const u32 half_low = (value_low & 1u) | carry | (value_low >> 1);
                const u32 half = call(rt, ctx, 0x08B6EE80u, {half_low, value_high >> 1, carry});
                const u32 half_high = ctx.gpr[3];
                low = call(rt, ctx, 0x08B71328u, {half, half_high, half, half_high});
                high = ctx.gpr[3];
            }
            break;
        }
        case 4u:
            low = call_float(rt, ctx, 0x08B70F28u, {float_at(rt, node + 8u)}).v0;
            high = ctx.gpr[3];
            break;
        case 5u:
            low = word(rt, node + 8u);
            high = word(rt, node + 0xCu);
            break;
        default:
            break;
        }
    }
    ctx.gpr[2] = low;
    ctx.gpr[3] = high;
}

// Three coefficients computed in double precision from a ratio of two squares and three scale constants.
void func_088F6878(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float numerator = ctx.fpr[12];
    const float denominator = ctx.fpr[13];
    const float scale = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    float first_constant = std::bit_cast<float>(0x46D8299Au);
    float third_constant = std::bit_cast<float>(0x46B54C33u);
    float second_constant = std::bit_cast<float>(0x46F45B66u);
    if (!(scale < 1.0f)) {
        second_constant = std::bit_cast<float>(0x46F45B66u) / scale;
        third_constant = std::bit_cast<float>(0x46B54C33u) / scale;
        first_constant = std::bit_cast<float>(0x46D8299Au) / scale;
    }
    const float divisor = psp_mul(denominator, denominator);
    const float ratio = psp_mul(psp_mul(numerator, numerator) / divisor, 500.0f);

    float value = call_float(rt, ctx, 0x08B67100u, {first_constant}).f0;
    u32 low = call_float(rt, ctx, 0x08B70F28u, {value - 1.0f}).v0;
    u32 high = ctx.gpr[3];
    low = call(rt, ctx, 0x08B71720u, {0x0FBB6800u, 0x43417B63u, low, high});
    high = ctx.gpr[3];
    const float first = call_float_return(rt, ctx, 0x08B71EC8u, {low, high});

    value = call_float(rt, ctx, 0x08B67100u, {second_constant}).f0;
    low = call_float(rt, ctx, 0x08B70F28u, {value - 1.0f}).v0;
    high = ctx.gpr[3];
    low = call(rt, ctx, 0x08B71720u, {0x37A41000u, 0x435022BEu, low, high});
    high = ctx.gpr[3];
    const float second = call_float_return(rt, ctx, 0x08B71EC8u, {low, high});

    value = call_float(rt, ctx, 0x08B67100u, {third_constant}).f0;
    const float scaled_second = psp_mul(ratio, second);
    low = call_float(rt, ctx, 0x08B70F28u, {value - 1.0f}).v0;
    high = ctx.gpr[3];
    low = call(rt, ctx, 0x08B71720u, {0x0D67B800u, 0x432D0551u, low, high});
    high = ctx.gpr[3];
    const float third = call_float_return(rt, ctx, 0x08B71EC8u, {low, high});

    const float scaled_third = psp_mul(ratio, third);
    const float scaled_first = psp_mul(ratio, first);
    put_float(rt, out + 8u, scaled_second);
    put_float(rt, out, scaled_third);
    put_float(rt, out + 4u, scaled_first);
}

// out = the 3x3 matrix of products of two vectors' components, stored by columns.
void func_08B4E468(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 a = ctx.gpr[5];
    const u32 b = ctx.gpr[6];
    const auto product = [&](u32 to, u32 from_a, u32 from_b) {
        put_float(rt, out + to, psp_mul(float_at(rt, a + from_a), float_at(rt, b + from_b)));
    };
    product(0x0u, 0x0u, 0x0u);
    product(0xCu, 0x0u, 0x4u);
    product(0x18u, 0x0u, 0x8u);
    product(0x4u, 0x4u, 0x0u);
    product(0x10u, 0x4u, 0x4u);
    product(0x1Cu, 0x4u, 0x8u);
    product(0x8u, 0x8u, 0x0u);
    product(0x14u, 0x8u, 0x4u);
    product(0x20u, 0x8u, 0x8u);
}

// Turns a key bitmap into the lists of keys pressed and released since the last one, with key repeat.
void func_08B20480(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 keys = ctx.gpr[5];
    const u32 now = ctx.gpr[6];
    const u32 delta = ctx.gpr[7];
    const u32 previous = self + 0x214u;
    u32 repeat_key = word(rt, self + 0x23Cu);
    put(rt, self + 0xCu, 0u);
    u32 candidate = repeat_key;
    bool released = false;
    put(rt, self + 0x110u, 0u);
    for (u32 key = 1u; key != 0x100u; ++key) {
        const u32 before = previous + (key >> 3);
        const u32 after = keys + (key >> 3);
        const u32 bit = key & 7u;
        if (((rt.memory().load8(before) >> bit) & 1u) == 0u && ((rt.memory().load8(after) >> bit) & 1u) != 0u) {
            const u32 count = word(rt, self + 0xCu);
            if (key - 0xE0u >= 8u) candidate = key;
            rt.memory().store8(count + self + 0x10u, static_cast<std::uint8_t>(key));
            put(rt, self + 0xCu, count + 1u);
        }
        if (((rt.memory().load8(before) >> bit) & 1u) != 0u && ((rt.memory().load8(after) >> bit) & 1u) == 0u) {
            const u32 count = word(rt, self + 0x110u);
            released = true;
            rt.memory().store8(count + self + 0x114u, static_cast<std::uint8_t>(key));
            put(rt, self + 0x110u, count + 1u);
        }
    }
    if (released) candidate = 0u;
    if (candidate != repeat_key) {
        repeat_key = candidate;
        put(rt, self + 0x23Cu, candidate);
        put(rt, self + 0x240u, now);
        put(rt, self + 0x244u, delta);
        put(rt, self + 0x248u, 0u);
    }
    put(rt, self + 4u, now);
    put(rt, self + 8u, delta);
    if (repeat_key != 0u) {
        const s32 delay = static_cast<s32>(word(rt, self + 0x234u));
        if (delay > 0) {
            const s32 ticks = static_cast<s32>(word(rt, self + 0x248u) + 1u);
            put(rt, self + 0x248u, static_cast<u32>(ticks));
            if (delay < ticks) {
                const s32 period = static_cast<s32>(word(rt, self + 0x238u));
                // Division by zero leaves the dividend in HI; a dividend of the minimum never gets here.
                const s32 remainder = period == 0 ? ticks : period == -1 ? 0 : ticks % period;
                if (remainder == 0) {
                    const u32 count = word(rt, self + 0xCu);
                    const u32 last_now = word(rt, self + 0x240u);
                    const u32 last_delta = word(rt, self + 0x244u);
                    rt.memory().store8(count + self + 0x10u, static_cast<std::uint8_t>(repeat_key));
                    put(rt, self + 8u, last_delta);
                    put(rt, self + 0xCu, count + 1u);
                    put(rt, self + 4u, last_now);
                }
            }
        }
    }
    if (previous != keys) {
        std::uint8_t copy[32];
        for (u32 i = 0u; i < 32u; ++i) copy[i] = static_cast<std::uint8_t>(rt.memory().load8(keys + i));
        for (u32 i = 0u; i < 32u; ++i) rt.memory().store8(previous + i, copy[i]);
    }
}

// Static initialiser of one translation unit: a table, a root object and eight named entries under it.
void func_089C17B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    (void)call(rt, ctx, 0x08A92114u, {0x08CF4D90u, 0x08CA60E4u, 0xE0u, 0x089C16FCu, 0x089C2FA0u, 0x089C1720u});
    (void)call(rt, ctx, 0x0897D534u, {0x08CF4D80u, 0x08CA60E4u, 0x089C30D0u, 0x089C2CE8u});
    const auto entry = [&](u32 object, u32 name, u32 source, u32 slot) {
        const u32 second = word(rt, source + 4u);
        const u32 first = word(rt, source);
        put(rt, frame.at(slot), first);
        put(rt, frame.at(slot + 4u), second);
        (void)call(rt, ctx, 0x08BFFDE4u, {object, name, frame.at(slot), 0x08CF4D80u, first, second});
    };
    entry(0x08CF4E1Cu, 0x08CA60F0u, 0x08C8CB54u, 0x38u);
    entry(0x08CF4E0Cu, 0x08CA60F8u, 0x08C8CB4Cu, 0x30u);
    entry(0x08CF4DFCu, 0x08CA6104u, 0x08C8CB44u, 0x28u);
    entry(0x08CF4DECu, 0x08CA6114u, 0x08C8CB3Cu, 0x20u);
    entry(0x08CF4DDCu, 0x08CA611Cu, 0x08C8CB34u, 0x18u);
    entry(0x08CF4DCCu, 0x08CA6120u, 0x08C8CB2Cu, 0x10u);
    entry(0x08CF4DBCu, 0x08CA6128u, 0x08C8CB24u, 0x8u);
    entry(0x08CF4DACu, 0x08CA6130u, 0x08C8CB1Cu, 0x0u);
}

} // namespace shape_batch_44
} // namespace gt::game

#define SHAPE44(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_44::name, gt::ReturnKind::kind)

SHAPE44(0x088F7964u, func_088F7964, Void);
SHAPE44(0x08C52548u, func_08C52548, Void);
SHAPE44(0x08B52E2Cu, func_08B52E2C, Void);
SHAPE44(0x08AF5F54u, func_08AF5F54, Void);
SHAPE44(0x08B82568u, func_08B82568, Word);
SHAPE44(0x08B8EF38u, func_08B8EF38, Word);
SHAPE44(0x08BA5C2Cu, func_08BA5C2C, Word);
SHAPE44(0x08B3E30Cu, func_08B3E30C, Void);
SHAPE44(0x08A4FDB0u, func_08A4FDB0, Word);
SHAPE44(0x08BB3490u, func_08BB3490, Void);
SHAPE44(0x08B1D5C0u, func_08B1D5C0, DoubleWord);
SHAPE44(0x088F6878u, func_088F6878, Void);
SHAPE44(0x08B4E468u, func_08B4E468, Void);
SHAPE44(0x08B20480u, func_08B20480, Void);
SHAPE44(0x08C44E60u, func_08C44E60, Word);
SHAPE44(0x08C456E0u, func_08C456E0, Word);
SHAPE44(0x089C17B4u, func_089C17B4, Void);
