// shape_batch_20: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_20 {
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

// A float-argument call that returns f0; v0 and v1 are left as the callee did.
float call_float(Runtime &rt, AllegrexContext &ctx, u32 target, std::initializer_list<u32> arguments,
                 std::initializer_list<float> floats) {
    const GuestResult result = call_guest(rt, ctx, target, arguments, floats);
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    return result.f0;
}

// lwl/lwr and swl/swr: a word at any alignment.
u32 load_any(Runtime &rt, u32 address) {
    u32 value = 0;
    for (u32 i = 0; i < 4u; ++i) value |= static_cast<u32>(rt.memory().load8(address + i)) << (8u * i);
    return value;
}
void store_any(Runtime &rt, u32 address, u32 value) {
    for (u32 i = 0; i < 4u; ++i) rt.memory().store8(address + i, static_cast<std::uint8_t>(value >> (8u * i)));
}
} // namespace

// Resets the object's parts, reads a vector from the target (or zeroes it) and resets two arrays of three items.
void func_08921318(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    call_float(rt, ctx, 0x08926440u, {self + 0x10u}, {0.0f, 0.0f});
    call_float(rt, ctx, 0x08926440u, {self + 0x3Cu}, {0.0f, 0.0f});
    call_float(rt, ctx, 0x08926440u, {self + 0xC0u}, {0.0f, 0.0f});
    call_float(rt, ctx, 0x08926440u, {self + 0xECu}, {0.0f, 0.0f});
    call_float(rt, ctx, 0x08926384u, {self + 0x118u}, {0.0f});
    call_float(rt, ctx, 0x08926384u, {self + 0x174u}, {0.0f});
    const u32 target = word(rt, word(rt, self + 0x8u) + 0x244u);
    const u32 out = self + 0x1D0u;
    if (target != 0u) {
        call_indirect(rt, ctx, word(rt, word(rt, target) + 0x24u), {frame.at(0u), target});
        const u32 y = word(rt, frame.at(0x4u));
        const u32 z = word(rt, frame.at(0x8u));
        const u32 w = word(rt, frame.at(0xCu));
        const u32 x = word(rt, frame.at(0x0u));
        put(rt, self + 0x1D0u, x);
        put(rt, out + 0xCu, w);
        put(rt, out + 0x4u, y);
        put(rt, out + 0x8u, z);
    } else {
        put(rt, self + 0x1D0u, 0u);
        put(rt, out + 0xCu, 0u);
        put(rt, out + 0x4u, 0u);
        put(rt, out + 0x8u, 0u);
    }
    u32 item = self;
    u32 first = self + 0x1E0u;
    u32 second = self + 0x264u;
    for (u32 i = 0; i < 3u; ++i) {
        call_indirect(rt, ctx, word(rt, word(rt, item + 0x1E0u) + 0x10u), {first}, {0.0f});
        first += 0x2Cu;
        call_indirect(rt, ctx, word(rt, word(rt, item + 0x264u) + 0x10u), {second}, {0.0f});
        second += 0x2Cu;
        item += 0x2Cu;
    }
}

// Eases f12 with two cubic segments split at f16, blended with the identity by the signed weight f15.
void func_089D76DC(Runtime &, AllegrexContext &ctx) {
    float x = ctx.fpr[12];
    float weight = ctx.fpr[15];
    const float split = ctx.fpr[16];
    if (!(weight == 0.0f && split == 0.0f)) {
        bool blend = false;
        float eased = 0.0f;
        if (weight < 0.0f) {
            weight = -weight;
            blend = true;
            if (x < split) {
                if (0.0f < split) {
                    float t = x / split - 1.0f;
                    const float square = psp_mul(t, t);
                    t = psp_mul(t, square) + 1.0f;
                    eased = psp_mul(split, t);
                }
            } else {
                const float rest = 1.0f - split;
                float t = 0.0f;
                if (t < rest) {
                    t = (x - split) / rest;
                    const float square = psp_mul(t, t);
                    t = psp_mul(t, square);
                    t = psp_mul(rest, t);
                }
                eased = t + split;
            }
        } else if (0.0f < weight) {
            blend = true;
            if (x < split) {
                if (0.0f < split) {
                    float t = x / split;
                    const float square = psp_mul(t, t);
                    t = psp_mul(t, square);
                    eased = psp_mul(split, t);
                }
            } else {
                const float rest = 1.0f - split;
                float t = 0.0f;
                if (t < rest) {
                    t = (x - split) / rest - 1.0f;
                    const float square = psp_mul(t, t);
                    t = psp_mul(t, square) + 1.0f;
                    t = psp_mul(rest, t);
                }
                eased = t + split;
            }
        }
        if (blend) {
            const float keep = 1.0f - weight;
            const float part = psp_mul(eased, weight);
            x = part + psp_mul(x, keep);
        }
    }
    ctx.fpr[0] = x;
}

// Builds a child through the object's virtual factory from a string and installs it with its callbacks.
void func_08A4221C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    const u32 factory = word(rt, word(rt, self) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {frame.at(0x4u), 0x08CADBCCu, frame.at(0x1u)});
    call_indirect(rt, ctx, factory, {self, frame.at(0x4u)});
    const u32 text = word(rt, frame.at(0x4u));
    const u32 rep = text - 0xCu;
    if (rep != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {text - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0x0u)});
    }
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x08A4148Cu});
    const u32 child = call(rt, ctx, 0x08A76A94u);
    if (child != 0u) call(rt, ctx, 0x08A5BA08u, {child});
    const u32 old = word(rt, self + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, self + 0x38u, child);
    call(rt, ctx, 0x08B87108u, {self, 0x08CADCF8u, 0x08A41414u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CADCCCu, 0x08A424A0u});
    call(rt, ctx, 0x08B87108u, {self, 0x08CADCD4u, 0x08A424A0u});
    call(rt, ctx, 0x08B8D51Cu, {self, 0x08CADD00u, 0x08A414CCu, 0u});
}

// Steps a damped value towards the target f12 (step limit, velocity cap and floor) and returns it.
void func_08926610(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 frozen = rt.memory().load8(0x08CF28ACu);
    ctx.gpr[3] = frozen;
    if (frozen != 0u) {
        ctx.fpr[0] = float_at(rt, self + 0x4u);
        return;
    }
    const float previous = float_at(rt, self + 0x8u);
    const float limit = float_at(rt, self + 0x20u);
    float delta = ctx.fpr[12] - previous;
    put_float(rt, self + 0x10u, previous);
    if (0.0f < limit) {
        const float low = -limit;
        if (delta < low) delta = low;
        if (limit < delta) delta = limit;
    }
    const float goal = previous + delta;
    float position = float_at(rt, self + 0x4u);
    float velocity = float_at(rt, self + 0xCu);
    const float stiffness = float_at(rt, self + 0x14u);
    const float error = goal - position;
    const float damping = float_at(rt, self + 0x18u);
    const float mass = float_at(rt, self + 0x1Cu);
    put_float(rt, self + 0x8u, goal);
    const float drag = psp_mul(damping, velocity);
    const float spring = psp_mul(stiffness, error);
    const float step = float_at(rt, 0x08CDDD68u);
    const float cap = float_at(rt, self + 0x24u);
    const float acceleration = psp_mul((spring + drag) / mass, step);
    velocity = velocity + acceleration;
    put_float(rt, self + 0xCu, velocity);
    if (0.0f < cap && cap < velocity) put_float(rt, self + 0xCu, cap);
    const float floor = float_at(rt, self + 0x28u);
    if (0.0f < floor) {
        const float low = -floor;
        if (float_at(rt, self + 0xCu) < low) put_float(rt, self + 0xCu, low);
    }
    const float current = float_at(rt, self + 0x8u);
    if (0.0f < current - position) {
        const float rate = float_at(rt, 0x08CDDD68u);
        position += psp_mul(float_at(rt, self + 0xCu), rate);
        put_float(rt, self + 0x4u, position);
    } else {
        put_float(rt, self + 0xCu, 0.0f);
        position = psp_mul(position, std::bit_cast<float>(0x3F4CCCCDu));
        put_float(rt, self + 0x4u, position);
        if (position < current) put_float(rt, self + 0x4u, current);
    }
    ctx.fpr[0] = float_at(rt, self + 0x4u);
}

// Copies a three-word source into the object, registers its callbacks and builds its item ranges.
void func_088F0868(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x60u);
    const u32 list = self + 0x24u;
    const u32 head = self + 0x4u;
    const u32 part = self + 0xB6u;
    put(rt, self + 0x4u, word(rt, source));
    put(rt, head + 0x4u, word(rt, source + 0x4u));
    const u32 third = word(rt, source + 0x8u);
    put(rt, head + 0xCu, 0u);
    put(rt, head + 0x8u, third);
    put(rt, self + 0x20u, 0u);
    put(rt, self + 0xC4u, 0u);
    call(rt, ctx, 0x088EF828u, {list});
    call(rt, ctx, 0x088EF8B0u, {part});
    rt.memory().store8(self + 0xC9u, rt.memory().load8(self + 0xB7u));
    put(rt, head + 0x10u, list);
    put(rt, head + 0x14u, part);
    put(rt, head + 0x18u, self);
    {
        const u32 table = word(rt, self + 0xCCu);
        const u32 count = word(rt, table + 0x4u);
        const u32 begin = word(rt, table);
        put(rt, frame.at(0x18u), 0x088F1308u);
        put(rt, frame.at(0x1Cu), 0u);
        call(rt, ctx, 0x08BB8784u, {begin, begin + count * 84u, frame.at(0x18u)});
    }
    {
        const u32 first_low = ctx.gpr[2];
        const u32 first_high = ctx.gpr[3];
        const u32 table = word(rt, self + 0xCCu);
        put(rt, frame.at(0x20u), first_low);
        put(rt, frame.at(0x30u), first_low);
        put(rt, frame.at(0x24u), first_high);
        put(rt, frame.at(0x34u), first_high);
        const u32 count = word(rt, table + 0xCu);
        const u32 begin = word(rt, table + 0x8u);
        put(rt, frame.at(0x8u), 0x088F0F1Cu);
        put(rt, frame.at(0xCu), 0u);
        call(rt, ctx, 0x08BB8838u, {begin, begin + count * 8u, frame.at(0x8u), table});
    }
    {
        const u32 second_low = ctx.gpr[2];
        const u32 second_high = ctx.gpr[3];
        const u32 begin = word(rt, self + 0xD4u);
        const u32 count = word(rt, self + 0xD8u);
        put(rt, frame.at(0x10u), second_low);
        put(rt, frame.at(0x14u), second_high);
        put(rt, frame.at(0x30u), second_low);
        put(rt, frame.at(0x34u), second_high);
        put(rt, frame.at(0x4u), 0u);
        call(rt, ctx, 0x08BB88ECu, {begin, begin + count, frame.at(0x4u)});
    }
    const u32 count = word(rt, self + 0xE0u);
    const u32 begin = word(rt, self + 0xDCu);
    put(rt, self + 0xE8u, 0u);
    put(rt, frame.at(0x0u), 0xFFFFFFFFu);
    call(rt, ctx, 0x08BB8760u, {begin, begin + count * 2u, frame.at(0x0u)});
    const u32 cursor = word(rt, self + 0xDCu);
    put(rt, self + 0xE4u, cursor);
    ctx.gpr[2] = cursor;
}

// Fills the output matrix from a source (copy through its virtual, or scale a measured one) and returns it.
void func_08AF3E48(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x90u);
    u32 object = word(rt, source + 0x4u);
    if (object == 0u && word(rt, source + 0x8u) == 0u) {
        call(rt, ctx, 0x08AF4294u, {out, source});
        ctx.gpr[2] = out;
        return;
    }
    if (float_at(rt, source + 0xCu) == 0.0f && float_at(rt, source + 0x10u) == 1.0f) {
        if (object == 0u) object = word(rt, source + 0x8u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0x8u), {out, object, object});
        ctx.gpr[2] = out;
        return;
    }
    if (object == 0u) object = word(rt, source + 0x8u);
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0x8u), {frame.at(0x0u), object, object});
    const float wanted = float_at(rt, source + 0xCu);
    const float height = float_at(rt, frame.at(0x14u));
    const float width = float_at(rt, frame.at(0x0u));
    const float aspect = height / width;
    const float scale_y = float_at(rt, source + 0x10u);
    float scale_x = 1.0f;
    if (!(wanted == 0.0f)) scale_x = aspect / wanted;
    scale_x = psp_mul(scale_x, scale_y);
    put_float(rt, frame.at(0x40u), scale_x);
    put_float(rt, frame.at(0x54u), scale_y);
    put_float(rt, frame.at(0x7Cu), 1.0f);
    put(rt, frame.at(0x50u), 0u);
    put(rt, frame.at(0x60u), 0u);
    put(rt, frame.at(0x70u), 0u);
    put(rt, frame.at(0x44u), 0u);
    put(rt, frame.at(0x64u), 0u);
    put(rt, frame.at(0x74u), 0u);
    put(rt, frame.at(0x48u), 0u);
    put(rt, frame.at(0x58u), 0u);
    put_float(rt, frame.at(0x68u), 1.0f);
    put(rt, frame.at(0x78u), 0u);
    put(rt, frame.at(0x4Cu), 0u);
    put(rt, frame.at(0x5Cu), 0u);
    put(rt, frame.at(0x6Cu), 0u);
    call(rt, ctx, 0x08B4E9D4u, {frame.at(0x0u), frame.at(0x40u)});
    call(rt, ctx, 0x08B4E734u, {out, frame.at(0x0u)});
    ctx.gpr[2] = out;
}

// One-time initialisation of the guarded static objects.
void func_08C45B60(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (rt.memory().load8(0x08D74FB8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FB8u}) != 0u) {
        if (rt.memory().load8(0x08D74FC8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC8u}) != 0u) {
            put(rt, 0x08D7729Cu + 0x8u, 0x08CD7988u);
            put(rt, 0x08D7729Cu + 0x4u, 0x08D772A8u);
            put(rt, 0x08D7729Cu, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D74FC8u, 0x08D772A8u});
        }
        const u32 second = rt.memory().load8(0x08D74FC0u);
        put(rt, 0x08D772CCu, 0x08D7729Cu);
        if (second == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC0u}) != 0u) {
            put(rt, 0x08D7728Cu + 0x8u, 0x08CD7988u);
            put(rt, 0x08D7728Cu + 0x4u, 0x08D77298u);
            put(rt, 0x08D7728Cu, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D74FC0u, 0x08D77298u});
        }
        put(rt, 0x08D772CCu + 0x4u, 0x08D7728Cu);
        call(rt, ctx, 0x08B64494u, {0x08D74FB8u});
    }
    if (rt.memory().load8(0x08D74FB0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FB0u}) != 0u) {
        put(rt, 0x08D772C0u + 0x8u, 0x08CD798Cu);
        put(rt, 0x08D772C0u + 0x4u, 0x08D772CCu);
        put(rt, 0x08D772C0u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D74FB0u, 0x08D772CCu});
    }
    ctx.gpr[2] = 0x08D772C0u;
}
// func_08C45B60 with other constants:
void func_08C44900(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (rt.memory().load8(0x08D74FB8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FB8u}) != 0u) {
        if (rt.memory().load8(0x08D74FC8u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC8u}) != 0u) {
            put(rt, 0x08D7729Cu + 0x8u, 0x08CD7988u);
            put(rt, 0x08D7729Cu + 0x4u, 0x08D772A8u);
            put(rt, 0x08D7729Cu, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D74FC8u, 0x08D772A8u});
        }
        const u32 second = rt.memory().load8(0x08D74FC0u);
        put(rt, 0x08D772CCu, 0x08D7729Cu);
        if (second == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FC0u}) != 0u) {
            put(rt, 0x08D7728Cu + 0x8u, 0x08CD7988u);
            put(rt, 0x08D7728Cu + 0x4u, 0x08D77298u);
            put(rt, 0x08D7728Cu, 0u);
            call(rt, ctx, 0x08B64494u, {0x08D74FC0u, 0x08D77298u});
        }
        put(rt, 0x08D772CCu + 0x4u, 0x08D7728Cu);
        call(rt, ctx, 0x08B64494u, {0x08D74FB8u});
    }
    if (rt.memory().load8(0x08D74FB0u) == 0u && call(rt, ctx, 0x08B6441Cu, {0x08D74FB0u}) != 0u) {
        put(rt, 0x08D772C0u + 0x8u, 0x08CD798Cu);
        put(rt, 0x08D772C0u + 0x4u, 0x08D772CCu);
        put(rt, 0x08D772C0u, 0u);
        call(rt, ctx, 0x08B64494u, {0x08D74FB0u, 0x08D772CCu});
    }
    ctx.gpr[2] = 0x08D772C0u;
}

// Formats a name from two objects' strings and a measured value into the output string (only when the count is 2 or more).
void func_0883712C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 pair = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    if (count < 2) return;
    u32 object = word(rt, pair);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B798u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0x8u), object});
    const u32 key = call(rt, ctx, 0x08B20A54u, {0x08CE2BDCu, word(rt, frame.at(0x8u)), 0xFFFFFFFFu});
    object = word(rt, pair + 0x4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9B798u});
    const u32 label = frame.at(0x4u);
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(0xCu), object});
    const u32 name = call(rt, ctx, 0x08B20A54u, {0x08CE2BD4u, word(rt, frame.at(0xCu)), 0xFFFFFFFFu});
    const float value = call_float(rt, ctx, 0x08910838u, {key, name}, {});
    call_float(rt, ctx, 0x08A87EECu, {label}, {value});
    const u32 text = word(rt, frame.at(0x4u));
    if (out != label) call(rt, ctx, 0x08A5BAD8u, {out, text});
    call(rt, ctx, 0x08A5B9ECu, {label});
    const u32 second = word(rt, frame.at(0xCu));
    if (second - 0xCu != 0x08D74FD0u) {
        const u32 refs = call(rt, ctx, 0x08B60804u, {second - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(refs) <= 0) call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0x1u)});
    }
    const u32 first = word(rt, frame.at(0x8u));
    if (first - 0xCu != 0x08D74FD0u) {
        const u32 refs = call(rt, ctx, 0x08B60804u, {first - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(refs) <= 0) call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(0x0u)});
    }
}

// Releases slot `index`: if its bit is set, tears the 1 KiB block down, links it into the free list and clears the bit.
void func_088B2C48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const s32 index = static_cast<s32>(ctx.gpr[5]);
    GuestFrame frame(ctx, 0x30u);
    if (index < 0) return;
    const u32 pool = self + 0x2DCu;
    if (!(index < static_cast<s32>(word(rt, pool + 0x4u)))) {
        ctx.gpr[2] = 0u;
        return;
    }
    const u32 used = self + 0x2F0u;
    // the index is not negative here, so the original's negative-index bit address is never taken
    const u32 slot = static_cast<u32>(index);
    const u32 bits = word(rt, self + 0x2F0u) + ((slot >> 5u) << 2u);
    const u32 mask = 1u << (slot & 0x1Fu);
    if ((word(rt, bits) & mask) == 0u) {
        ctx.gpr[2] = mask;
        return;
    }
    call(rt, ctx, 0x088B4080u, {self + 0x310u, 0u});
    const u32 offset = slot << 10u;
    const u32 list = self + 0x2E4u;
    call(rt, ctx, 0x088B4638u, {word(rt, pool) + offset});
    const u32 block = offset + word(rt, pool);
    const u32 tail = word(rt, self + 0x2ECu);
    const u32 head = word(rt, self + 0x2E4u);
    put(rt, frame.at(0x0u), block);
    const u32 end = call(rt, ctx, 0x08BB12ACu, {head, tail, frame.at(0x0u)});
    put(rt, self + 0x2ECu, end);
    const u32 size = word(rt, list + 0x4u);
    if (end != word(rt, self + 0x2E4u) + (size << 2u)) put(rt, end, 0u);
    const u32 target = word(rt, used) + ((slot >> 5u) << 2u);
    const u32 keep = ~(1u << (slot & 0x1Fu));
    put(rt, target, word(rt, target) & keep);
    ctx.gpr[2] = keep;
}

// Reads a serialised object (two blocks and an 8-byte tail) and returns the source advanced past it.
void func_088A6C80(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    u32 to = out + 0x4u;
    u32 from = source;
    const u32 middle = source + 0x30u;
    do {
        const u32 a = load_any(rt, from);
        const u32 b = load_any(rt, from + 0x4u);
        const u32 c = load_any(rt, from + 0x8u);
        const u32 d = load_any(rt, from + 0xCu);
        put(rt, to, a);
        put(rt, to + 0x4u, b);
        put(rt, to + 0x8u, c);
        put(rt, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != middle);
    to = out + 0x38u;
    from = middle;
    const u32 end = source + 0x4B0u;
    do {
        const u32 a = load_any(rt, from);
        const u32 b = load_any(rt, from + 0x4u);
        const u32 c = load_any(rt, from + 0x8u);
        const u32 d = load_any(rt, from + 0xCu);
        put(rt, to, a);
        put(rt, to + 0x4u, b);
        put(rt, to + 0x8u, c);
        put(rt, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != end);
    const u32 tail = middle + 0x480u;
    const u32 low = load_any(rt, tail);
    const u32 high = load_any(rt, tail + 0x4u);
    store_any(rt, out + 0x4B8u, low);
    store_any(rt, out + 0x4B8u + 0x4u, high);
    const u32 size = call(rt, ctx, 0x088A6C70u, {low, high});
    ctx.gpr[2] = source + size;
}

// Reads a serialised object whose 0x180-byte block is stored three times, and returns the source advanced past it.
void func_088A71A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 source = ctx.gpr[5];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x088A70CCu, {self, source});
    u32 to = self + 0x4u;
    u32 from = source;
    const u32 block = source + 0x30u;
    do {
        const u32 a = load_any(rt, from);
        const u32 b = load_any(rt, from + 0x4u);
        const u32 c = load_any(rt, from + 0x8u);
        const u32 d = load_any(rt, from + 0xCu);
        put(rt, to, a);
        put(rt, to + 0x4u, b);
        put(rt, to + 0x8u, c);
        put(rt, to + 0xCu, d);
        from += 0x10u;
        to += 0x10u;
    } while (from != block);
    u32 copy = self + 0x38u;
    const u32 end = block + 0x180u;
    u32 low = 0u;
    u32 high = 0u;
    for (u32 i = 0; i != 3u; ++i) {
        from = block;
        to = copy;
        do {
            const u32 a = load_any(rt, from);
            const u32 b = load_any(rt, from + 0x4u);
            const u32 c = load_any(rt, from + 0x8u);
            const u32 d = load_any(rt, from + 0xCu);
            put(rt, to, a);
            put(rt, to + 0x4u, b);
            put(rt, to + 0x8u, c);
            put(rt, to + 0xCu, d);
            low = c;
            high = d;
            from += 0x10u;
            to += 0x10u;
        } while (from != end);
        copy += 0x180u;
    }
    const u32 size = call(rt, ctx, 0x088A5740u, {low, high});
    ctx.gpr[2] = source + size;
}

// Sets up the screen: resets its four slots, registers the handlers and the widget callbacks; 0 if the widget is not ready.
void func_088EB964(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    const u32 widget = word(rt, self + 0x538u);
    if (call_indirect(rt, ctx, word(rt, word(rt, widget) + 0x9Cu), {widget}) == 0u) {
        call(rt, ctx, 0x08B0A998u, {0x25u});
        ctx.gpr[2] = 0u;
        return;
    }
    rt.memory().store8(self + 0x588u, 0u);
    u32 slot = self;
    for (u32 i = 0; i != 4u; ++i) {
        put(rt, slot + 0x598u, 0xFFFFFFFFu);
        put(rt, slot + 0x5A8u, 0u);
        slot += 0x4u;
    }
    put(rt, 0x08CDD564u + 0x1Cu, 0x088EC61Cu);
    put(rt, 0x08CDD400u, 0x088EBCBCu);
    put(rt, 0x08CDD3B0u + 0x18u, 0x088EC3C4u);
    put(rt, 0x08CDD3E0u, 0x088EBCFCu);
    put(rt, 0x08CDD564u + 0x18u, 0x088EC56Cu);
    put(rt, 0x08CDD3B0u + 0x14u, 0x088EC328u);
    call(rt, ctx, 0x08B08544u, {word(rt, self + 0x538u), 0x088EB1F8u, self});
    call(rt, ctx, 0x08B0859Cu, {word(rt, self + 0x538u), 0x088EB208u, self});
    const u32 third = word(rt, self + 0x538u);
    put(rt, self + 0x570u, 0u);
    put(rt, self + 0x574u, 0u);
    call(rt, ctx, 0x08B085F4u, {third, 0x088EB954u, self});
    const u32 fourth = word(rt, self + 0x538u);
    call_indirect(rt, ctx, word(rt, word(rt, fourth) + 0xF8u), {fourth, 0x088EC28Cu, self});
    const u32 fifth = word(rt, self + 0x538u);
    rt.memory().store8(self + 0x5B8u, 0u);
    rt.memory().store8(self + 0x5B9u, 0u);
    call(rt, ctx, 0x08B087C0u, {fifth, 0x088EE14Cu, self});
    call(rt, ctx, 0x08B086A4u, {word(rt, self + 0x538u), 0x088ED758u, self});
    ctx.gpr[2] = 1u;
}

// Per-frame update: advances the fade value, then animates and draws the marker rectangle.
void func_089B5830(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08A00FA4u, {self});
    if (rt.memory().load8(self + 0x158u) != 0u) {
        const u32 fader = word(rt, self + 0x120u);
        if (fader != 0u) {
            float value = call_float(rt, ctx, 0x08967530u, {fader}, {});
            if (value < 1.0f) {
                value = value + std::bit_cast<float>(0x3DCCCCCDu);
                if (1.0f <= value) value = 1.0f;
                call_float(rt, ctx, 0x08967538u, {word(rt, self + 0x120u)}, {value});
            }
        }
    }
    if (word(rt, self + 0x124u) == 0u || rt.memory().load8(self + 0x158u) == 0u || rt.memory().load8(self + 0x159u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    const float target = float_at(rt, self + 0x174u);
    const u32 motion = self + 0x168u;
    call_float(rt, ctx, 0x08B29034u, {motion}, {target, std::bit_cast<float>(0x3ECCCCCDu)});
    const u32 fader = word(rt, self + 0x120u);
    put_float(rt, frame.at(0x0u), float_at(rt, motion + 0x8u));
    call(rt, ctx, 0x08969D2Cu, {fader, 0u, frame.at(0x0u), 0u, 0u});
    if (word(rt, self + 0x128u) == 0u) {
        ctx.gpr[2] = 0u;
        return;
    }
    call(rt, ctx, 0x0896A35Cu,
         {word(rt, self + 0x124u), frame.at(0x0u), frame.at(0x4u), frame.at(0x8u), frame.at(0xCu)});
    const float bottom = float_at(rt, frame.at(0xCu)) + 8.0f;
    const float left = float_at(rt, frame.at(0x0u)) - 4.0f;
    const float top = float_at(rt, frame.at(0x4u)) - 4.0f;
    const float right = float_at(rt, frame.at(0x8u)) + 8.0f;
    const u32 marker = word(rt, self + 0x128u);
    put_float(rt, frame.at(0x1Cu), left);
    put_float(rt, frame.at(0x18u), top);
    put_float(rt, frame.at(0x14u), right);
    put_float(rt, frame.at(0x10u), bottom);
    call(rt, ctx, 0x0896A9C4u, {marker, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u)});
}

// Frees the sound handles of this node (all but the kept one when not forced) and of its matching siblings and children.
void func_08AE6F58(Runtime &rt, AllegrexContext &ctx) {
    const u32 kept = ctx.gpr[4];
    const u32 node = ctx.gpr[5];
    const u32 force = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    u32 size = rt.memory().load8(node + 0x36u);
    if (static_cast<std::int8_t>(size) > 0) {
        u32 slot = node + 0x30u;
        s32 i = 0;
        do {
            const s32 handle = static_cast<std::int16_t>(rt.memory().load16(slot + 0x8u));
            ++i;
            if (handle >= 0) {
                const u32 id = static_cast<u32>(handle);
                if (force != 0u || id != kept) call(rt, ctx, 0x08AEF874u, {id, 3u, 0u, 0u});
                call(rt, ctx, 0x08AEF1A8u,
                     {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(slot + 0x8u)))});
                rt.memory().store16(slot + 0x8u, 0xFFFFu);
                size = rt.memory().load8(node + 0x36u);
            }
            slot += 0x2u;
        } while (i < static_cast<std::int8_t>(size));
    }
    const u32 table = word(rt, node + 0x10u);
    const u32 root = word(rt, table + 0x1Cu);
    u32 other = static_cast<s32>(word(rt, root + 0x8u)) < 0 ? 0u : root;
    ctx.gpr[2] = table;
    if (other == 0u) return;
    do {
        if (other != node && word(rt, other + 0x8u) == word(rt, node + 0x8u)) {
            u32 other_size = rt.memory().load8(other + 0x36u);
            if (static_cast<std::int8_t>(other_size) > 0) {
                u32 slot = other + 0x30u;
                s32 i = 0;
                do {
                    const s32 handle = static_cast<std::int16_t>(rt.memory().load16(slot + 0x8u));
                    ++i;
                    if (handle >= 0) {
                        call(rt, ctx, 0x08AEF874u, {static_cast<u32>(handle), 3u, 0u, 0u});
                        call(rt, ctx, 0x08AEF1A8u,
                             {static_cast<u32>(static_cast<std::int16_t>(rt.memory().load16(slot + 0x8u)))});
                        rt.memory().store16(slot + 0x8u, 0xFFFFu);
                        other_size = rt.memory().load8(other + 0x36u);
                    }
                    slot += 0x2u;
                } while (i < static_cast<std::int8_t>(other_size));
            }
        }
        u32 next = word(rt, other + 0x4u);
        const bool negative = static_cast<s32>(word(rt, next + 0x8u)) < 0;
        ctx.gpr[2] = negative ? 1u : 0u;
        if (negative) next = 0u;
        other = next;
    } while (other != 0u);
}

// Builds a composed string from two parts of the source and assigns it to the output (when the count is 2 or more).
void func_08A373A4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 subject = ctx.gpr[5];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 parts = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    if (count < 2) return;
    const u32 first_ref = frame.at(0x10u);
    call(rt, ctx, 0x08A6C410u, {first_ref, parts});
    const u32 second_ref = frame.at(0x14u);
    const u32 name_ref = frame.at(0x4u);
    call(rt, ctx, 0x08A6C410u, {second_ref, parts + 0x4u});
    call(rt, ctx, 0x08A36FD0u, {name_ref, subject});
    const u32 name = word(rt, frame.at(0x4u));
    u32 first = word(rt, frame.at(0x10u));
    if (name == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CAD0CCu});
        first = word(rt, frame.at(0x10u));
    }
    if (first == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD114u});
    const u32 first_value = call(rt, ctx, 0x08A6BF80u, {first});
    const u32 second = word(rt, frame.at(0x14u));
    if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CAD114u});
    const u32 second_value = call(rt, ctx, 0x08A6BF80u, {second});
    const u32 built = frame.at(0x8u);
    const u32 result = frame.at(0xCu);
    call(rt, ctx, 0x08A3713Cu, {built, name, first_value, second_value});
    call(rt, ctx, 0x08A6D2D4u, {result, built});
    const u32 text = word(rt, frame.at(0xCu));
    if (out != result) call(rt, ctx, 0x08A5BAD8u, {out, text});
    call(rt, ctx, 0x08A5B9ECu, {result});
    const u32 data = word(rt, frame.at(0x8u));
    if (data - 0xCu != 0x08D74FD0u) {
        const u32 refs = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(refs) <= 0) call(rt, ctx, 0x08B8542Cu, {data - 0xCu, frame.at(0x0u)});
    }
    call(rt, ctx, 0x08A5B9ECu, {name_ref});
    call(rt, ctx, 0x08A5B9ECu, {second_ref});
    call(rt, ctx, 0x08A5B9ECu, {first_ref});
}

// Controller polling loop: reads the pad, tracks the headphone-like bit and the analog stick until the stop flag is set.
void func_08B333C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 stopped = rt.memory().load8(self + 0xCu);
    if (stopped != 0u) {
        ctx.gpr[2] = stopped;
        return;
    }
    const u32 globals = 0x08D691F0u;
    u32 last_bit = 1u;
    const u32 pad = frame.at(0x4u);
    u32 stop = 0u;
    do {
        const u32 read = call(rt, ctx, 0x08C7ABF0u, {pad, 1u});
        if (static_cast<s32>(read) >= 0) {
            const u32 bit = rt.memory().load16(frame.at(0xAu)) & 1u;
            if (bit != last_bit) {
                last_bit = bit;
                if (bit == 0u) {
                    put(rt, frame.at(0x0u), 1u);
                    if (call(rt, ctx, 0x08C7B1D0u, {9u, frame.at(0x0u)}) == 0u)
                        rt.memory().store8(globals + 0x10u, word(rt, frame.at(0x0u)) < 1u ? 1u : 0u);
                }
            }
            call(rt, ctx, 0x08B34D40u, {self});
            const u32 buttons = word(rt, frame.at(0x8u));
            bool deflected = false;
            if ((buttons & 0x20000u) != 0u) {
                put(rt, self + 0x10u, buttons & 0x30000u);
                rt.memory().store8(self + 0x14u, 0x80u);
                rt.memory().store8(self + 0x15u, 0x80u);
            } else {
                const u32 x = rt.memory().load8(frame.at(0xCu));
                const u32 y = rt.memory().load8(frame.at(0xDu));
                put(rt, self + 0x10u, buttons);
                rt.memory().store8(self + 0x14u, static_cast<std::uint8_t>(x));
                rt.memory().store8(self + 0x15u, static_cast<std::uint8_t>(y));
                deflected = x < 0x40u || x >= 0xC0u || y < 0x40u || y >= 0xC0u;
            }
            call(rt, ctx, 0x08B34D80u, {self});
            if (deflected) call(rt, ctx, 0x08B2DBE8u);
        }
        call(rt, ctx, 0x08B330D4u);
        stop = rt.memory().load8(self + 0xCu);
    } while (stop == 0u);
    ctx.gpr[2] = stop;
}

// Gathers the wrapped 3x3 neighbourhood of a 4x4 float matrix (row i, column j) and returns the callee's measure of it.
void func_08B504F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 row = ctx.gpr[5];
    const u32 column = ctx.gpr[6];
    GuestFrame frame(ctx, 0x40u);
    const u32 r1 = static_cast<u32>(static_cast<s32>(row + 1u) % 4);
    const u32 r2 = static_cast<u32>(static_cast<s32>(row + 2u) % 4);
    const u32 r3 = static_cast<u32>(static_cast<s32>(row + 3u) % 4);
    const u32 c1 = static_cast<u32>(static_cast<s32>(column + 1u) % 4) * 4u;
    const u32 c2 = static_cast<u32>(static_cast<s32>(column + 2u) % 4) * 4u;
    const u32 c3 = static_cast<u32>(static_cast<s32>(column + 3u) % 4) * 4u;
    const u32 m10 = word(rt, matrix + (r1 + c2) * 4u);
    const u32 m20 = word(rt, matrix + (r1 + c3) * 4u);
    const u32 m01 = word(rt, matrix + (c1 + r2) * 4u);
    const u32 m11 = word(rt, matrix + (c2 + r2) * 4u);
    const u32 m21 = word(rt, matrix + (c3 + r2) * 4u);
    const u32 m02 = word(rt, matrix + (c1 + r3) * 4u);
    const u32 m12 = word(rt, matrix + (c2 + r3) * 4u);
    const u32 m22 = word(rt, matrix + (c3 + r3) * 4u);
    const u32 m00 = word(rt, matrix + (r1 + c1) * 4u);
    put(rt, frame.at(0xCu), m10);
    put(rt, frame.at(0x0u), m00);
    put(rt, frame.at(0x18u), m20);
    put(rt, frame.at(0x4u), m01);
    put(rt, frame.at(0x10u), m11);
    put(rt, frame.at(0x1Cu), m21);
    put(rt, frame.at(0x8u), m02);
    put(rt, frame.at(0x14u), m12);
    put(rt, frame.at(0x20u), m22);
    ctx.fpr[0] = call_float(rt, ctx, 0x08B504B4u, {frame.at(0x0u)}, {});
}

// Creates the panel's widgets by name (frame, up to three optional parts) and refreshes its layout.
void func_0899DA34(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x40u);
    const u32 owner = frame.at(0x10u);
    const u32 main_name = frame.at(0x8u);
    const u32 root_name = frame.at(0xCu);
    call(rt, ctx, 0x08A02218u, {self});
    put(rt, self + 0x158u, self);
    call(rt, ctx, 0x08969160u, {owner});
    call(rt, ctx, 0x08A69B3Cu, {root_name, 0x08CA4950u});
    call(rt, ctx, 0x08A7BFD0u, {self, owner, root_name});
    call(rt, ctx, 0x08A69D68u, {root_name});
    const u32 main = word(rt, frame.at(0x10u));
    if (main != 0u) {
        put(rt, self + 0x154u, main);
        const u32 extra_name = frame.at(0x4u);
        put(rt, main + 0xE0u, word(rt, main + 0xE0u) & ~0x4000u);
        const u32 parent = word(rt, self + 0x154u);
        put(rt, self + 0x158u, parent);
        call(rt, ctx, 0x08A69B3Cu, {main_name, 0x08CA4958u});
        call(rt, ctx, 0x08A7BFD0u, {parent, owner, main_name});
        call(rt, ctx, 0x08A69D68u, {main_name});
        const u32 inner = word(rt, frame.at(0x10u));
        if (inner != 0u) {
            put(rt, self + 0x158u, inner);
            call(rt, ctx, 0x08A69B3Cu, {extra_name, 0x08CA4960u});
            call(rt, ctx, 0x08A7BFD0u, {inner, owner, extra_name});
            call(rt, ctx, 0x08A69D68u, {extra_name});
            const u32 leaf = word(rt, frame.at(0x10u));
            if (leaf != 0u) put(rt, self + 0x158u, leaf);
        }
    }
    const u32 holder = word(rt, self + 0x158u);
    call(rt, ctx, 0x08A69B3Cu, {frame.at(0x0u), 0x08CA4964u});
    call(rt, ctx, 0x08A7BFD0u, {holder, owner, frame.at(0x0u)});
    call(rt, ctx, 0x08A69D68u, {frame.at(0x0u)});
    const u32 last = word(rt, frame.at(0x10u));
    if (last != 0u) put(rt, self + 0x15Cu, last);
    const u32 flags = word(rt, self + 0x13Cu);
    const float position = float_at(rt, self + 0x120u);
    put(rt, self + 0x13Cu, flags & ~0x8u);
    call_float(rt, ctx, 0x0899D0D0u, {self}, {position});
    call_float(rt, ctx, 0x0899D108u, {self}, {float_at(rt, self + 0x120u)});
    call(rt, ctx, 0x08A5B9ECu, {owner});
}

// Formats a value built from two objects' fields into the output string (0 when the count is not positive).
void func_0880C840(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 pair = ctx.gpr[7];
    GuestFrame frame(ctx, 0x40u);
    u32 value = 0u;
    if (count > 0) {
        const u32 owner_ref = frame.at(0x8u);
        call(rt, ctx, 0x0880B8F8u, {owner_ref});
        u32 object = word(rt, pair);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98418u});
        const u32 first_ref = frame.at(0xCu);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {first_ref, object});
        object = word(rt, pair + 0x4u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C98418u});
        const u32 second_ref = frame.at(0x10u);
        call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {second_ref, object});
        const u32 owner = word(rt, frame.at(0x8u));
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9848Cu});
        const u32 found = call(rt, ctx, 0x0880BB38u, {word(rt, owner + 0xE8u), first_ref, second_ref});
        const u32 second = word(rt, frame.at(0x10u));
        if (second - 0xCu != 0x08D74FD0u) {
            const u32 refs = call(rt, ctx, 0x08B60804u, {second - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(refs) <= 0) call(rt, ctx, 0x08B8542Cu, {second - 0xCu, frame.at(0x1u)});
        }
        const u32 first = word(rt, frame.at(0xCu));
        if (first - 0xCu != 0x08D74FD0u) {
            const u32 refs = call(rt, ctx, 0x08B60804u, {first - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(refs) <= 0) call(rt, ctx, 0x08B8542Cu, {first - 0xCu, frame.at(0x0u)});
        }
        call(rt, ctx, 0x08A5B9ECu, {owner_ref});
        value = found;
    }
    const u32 text_ref = frame.at(0x4u);
    call(rt, ctx, 0x08A97A6Cu, {text_ref, value});
    const u32 text = word(rt, frame.at(0x4u));
    if (out != text_ref) call(rt, ctx, 0x08A5BAD8u, {out, text});
    call(rt, ctx, 0x08A5B9ECu, {text_ref});
}

} // namespace shape_batch_20
} // namespace gt::game

#define SHAPE20(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_20::name, gt::ReturnKind::kind)

SHAPE20(0x08921318u, func_08921318, Void);
SHAPE20(0x089D76DCu, func_089D76DC, Float);
SHAPE20(0x08A4221Cu, func_08A4221C, Word);
SHAPE20(0x08926610u, func_08926610, Float);
SHAPE20(0x088F0868u, func_088F0868, Word);
SHAPE20(0x08AF3E48u, func_08AF3E48, Word);
SHAPE20(0x08C45B60u, func_08C45B60, Word);
SHAPE20(0x08C44900u, func_08C44900, Word);
SHAPE20(0x0883712Cu, func_0883712C, Void);
SHAPE20(0x088B2C48u, func_088B2C48, Word);
SHAPE20(0x088A6C80u, func_088A6C80, Word);
SHAPE20(0x088A71A4u, func_088A71A4, Word);
SHAPE20(0x088EB964u, func_088EB964, Word);
SHAPE20(0x089B5830u, func_089B5830, Word);
SHAPE20(0x08AE6F58u, func_08AE6F58, Word);
SHAPE20(0x08A373A4u, func_08A373A4, Void);
SHAPE20(0x08B333C8u, func_08B333C8, Word);
SHAPE20(0x08B504F4u, func_08B504F4, Float);
SHAPE20(0x0899DA34u, func_0899DA34, Void);
SHAPE20(0x0880C840u, func_0880C840, Void);
