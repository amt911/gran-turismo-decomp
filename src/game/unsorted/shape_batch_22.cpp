// shape_batch_22: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cmath>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_22 {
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

// trunc.w.s as the recompiled code does it.
s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}
} // namespace

// Offsets a value by a sine wave: the phase comes from t, with a rising and a falling half-period; returns the new value.
void func_089D6AE8(Runtime &rt, AllegrexContext &ctx) {
    const float t = ctx.fpr[12];
    float value = ctx.fpr[13];
    const float low = ctx.fpr[14];
    float limit = ctx.fpr[15];
    float ratio = ctx.fpr[16];
    const GuestFrame frame(ctx, 0x30u);
    if (!(t == 0.0f)) {
        float doubled = t + t;
        if (doubled == 2.0f) {
            value = value + low;
        } else {
            if (ratio == 0.0f) ratio = std::bit_cast<float>(0x3EE66667u);
            float ramp;
            if (limit == 0.0f || limit < std::fabs(low)) {
                ramp = psp_mul(ratio, 0.25f);
                limit = low;
            } else {
                const float circle = std::bit_cast<float>(0x40C90FDBu);
                const float scale = ratio / circle;
                const float quotient = low / limit;
                const float angle = call_guest(rt, ctx, 0x08B66E88u, {}, {quotient}).f0;
                ramp = psp_mul(scale, angle);
            }
            const float one = 1.0f;
            const float circle = std::bit_cast<float>(0x40C90FDBu);
            if (doubled < one) {
                const float phase = doubled - one;
                const float power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(phase, 10.0f)}).f0;
                const float shifted = phase - ramp;
                const float scaled = psp_mul(limit, power);
                const float wave = call_guest(rt, ctx, 0x08B66524u, {}, {psp_mul(shifted, circle) / ratio}).f0;
                value = value + psp_mul(psp_mul(scaled, wave), -0.5f);
            } else {
                doubled = doubled - one;
                const float power = call_guest(rt, ctx, 0x08B67720u, {}, {2.0f, psp_mul(doubled, -10.0f)}).f0;
                const float shifted = doubled - ramp;
                const float scaled = psp_mul(limit, power);
                const float wave = call_guest(rt, ctx, 0x08B66524u, {}, {psp_mul(shifted, circle) / ratio}).f0;
                value = value + (psp_mul(psp_mul(scaled, wave), 0.5f) + low);
            }
        }
    }
    ctx.fpr[0] = value;
}

// Copies a shared string (unless it is the destination) and, for kind 1, rebuilds it from the objects' text.
void func_08A6E7B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = ctx.gpr[4];
    u32 source = ctx.gpr[5];
    const u32 kind = ctx.gpr[6];
    const u32 other = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x40u);
    if (destination != source) call(rt, ctx, 0x08A5BAD8u, {destination, word(rt, source)});
    ctx.gpr[2] = 1u;
    if (kind != 1u) return;
    u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    u32 table = word(rt, object);
    const u32 first = frame.at(0xCu);
    call(rt, ctx, word(rt, table + 0xCu), {first, object});
    object = word(rt, other);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB06B8u});
    table = word(rt, object);
    call(rt, ctx, word(rt, table + 0xCu), {frame.at(0x10u), object});
    const u32 needle = word(rt, frame.at(0x10u));
    const u32 position = call(rt, ctx, 0x08C246E4u, {first, needle, 0xFFFFFFFFu, word(rt, needle - 0xCu)});
    if (position != 0xFFFFFFFFu) {
        const u32 cut = frame.at(0x4u);
        const u32 joined = frame.at(0x8u);
        call(rt, ctx, 0x08B8D96Cu, {cut, first, 0u, position + 1u});
        call(rt, ctx, 0x08A6D2D4u, {joined, cut});
        const u32 text = word(rt, frame.at(0x8u));
        if (destination != joined) call(rt, ctx, 0x08A5BAD8u, {destination, text});
        call(rt, ctx, 0x08A5B9ECu, {joined});
        const u32 cut_data = word(rt, frame.at(0x4u));
        const u32 cut_header = cut_data - 0xCu;
        if (cut_header != 0x08D74FD0u) {
            const u32 count = call(rt, ctx, 0x08B60804u, {cut_data - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {cut_header, frame.at(0x2u)});
        }
    }
    const u32 second_data = word(rt, frame.at(0x10u));
    const u32 second_header = second_data - 0xCu;
    if (second_header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {second_data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {second_header, frame.at(0x1u)});
    }
    const u32 first_data = word(rt, frame.at(0xCu));
    const u32 first_header = first_data - 0xCu;
    if (first_header != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {first_data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {first_header, frame.at(0u)});
    }
}

// With three or more script arguments, gathers them from the objects and passes them on to one call.
void func_088554D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 context = ctx.gpr[5];
    const u32 count = ctx.gpr[6];
    const u32 arguments = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x30u);
    if (static_cast<s32>(count) < 3) return;
    u32 object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
    const u32 type = call(rt, ctx, 0x08A6BF34u);
    const u32 is_kind = call(rt, ctx, 0x08A76F20u, {object, type});
    object = word(rt, arguments);
    u32 low;
    u32 high;
    if (is_kind == 0u) {
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
        const u32 table = word(rt, object);
        low = call(rt, ctx, word(rt, table + 0x50u), {object});
        high = ctx.gpr[3];
    } else {
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
        const u32 table = word(rt, object);
        call(rt, ctx, word(rt, table + 0xCu), {frame.at(0x8u), object});
        low = call(rt, ctx, 0x08931014u, {word(rt, frame.at(0x8u))});
        high = ctx.gpr[3];
        const u32 data = word(rt, frame.at(0x8u));
        const u32 header = data - 0xCu;
        if (header != 0x08D74FD0u) {
            const u32 references = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
            if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    const u32 holder = frame.at(0x4u);
    call(rt, ctx, 0x088547C4u, {holder, context});
    u32 found = word(rt, frame.at(0x4u));
    if (found == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E188u});
    const u32 target = call(rt, ctx, 0x08854678u, {found});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    object = word(rt, arguments + 0x4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
    u32 table = word(rt, object);
    const u32 second = call(rt, ctx, word(rt, table + 0x3Cu), {object});
    object = word(rt, arguments + 0x8u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08C9E14Cu});
    table = word(rt, object);
    // a1 of the last call is whatever this method left there.
    const GuestResult third = call_guest(rt, ctx, word(rt, table + 0x3Cu), {object}, {});
    call(rt, ctx, 0x088A66A4u, {target, third.a1, low, high, second, third.v0});
}

// Module start (1, 0xFFFF): registers the class and its methods by name.
void func_08974388(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF3FA4u, 0x08CA2CACu, 0xB8u, 0x089742B8u, 0x0897596Cu, 0x089742DCu});
    call(rt, ctx, 0x0897D534u, {0x08CF3F94u, 0x08CA2CACu, 0x089752F4u, 0x089752B0u});
    u32 first = word(rt, 0x08C8BD44u);
    u32 second = word(rt, 0x08C8BD44u + 0x4u);
    put(rt, frame.at(0x20u), first);
    put(rt, frame.at(0x24u), second);
    call(rt, ctx, 0x08BEC8CCu, {0x08CF4000u, 0x08CA2CC0u, frame.at(0x20u), 0x08CF3F94u, first, second});
    first = word(rt, 0x08C8BD3Cu);
    second = word(rt, 0x08C8BD3Cu + 0x4u);
    put(rt, frame.at(0x18u), first);
    put(rt, frame.at(0x1Cu), second);
    call(rt, ctx, 0x08BEC8CCu, {0x08CF3FF0u, 0x08CA2CCCu, frame.at(0x18u), 0x08CF3F94u, first, second});
    first = word(rt, 0x08C8BD34u);
    second = word(rt, 0x08C8BD34u + 0x4u);
    put(rt, frame.at(0x10u), first);
    put(rt, frame.at(0x14u), second);
    call(rt, ctx, 0x08BEC8CCu, {0x08CF3FE0u, 0x08CA2CD8u, frame.at(0x10u), 0x08CF3F94u, first, second});
    call(rt, ctx, 0x0897D534u, {0x08CF3F84u, 0x08CA2CE0u, 0x08975250u, 0x0897520Cu});
    first = word(rt, 0x08C8BD2Cu);
    second = word(rt, 0x08C8BD2Cu + 0x4u);
    put(rt, frame.at(0x8u), first);
    put(rt, frame.at(0xCu), second);
    call(rt, ctx, 0x08BEC904u, {0x08CF3FD0u, 0x08CA2CC0u, frame.at(0x8u), 0x08CF3F84u, first, second});
    first = word(rt, 0x08C8BD24u);
    second = word(rt, 0x08C8BD24u + 0x4u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(0x4u), second);
    call(rt, ctx, 0x08BEC904u, {0x08CF3FC0u, 0x08CA2CCCu, frame.at(0u), 0x08CF3F84u, first, second});
}
// func_08974388 with other constants:
void func_089A07B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF47B4u, 0x08CA4A48u, 0xB8u, 0x089A06E0u, 0x089A1CC4u, 0x089A0704u});
    call(rt, ctx, 0x0897D534u, {0x08CF47A4u, 0x08CA4A48u, 0x089A16ACu, 0x089A1668u});
    u32 first = word(rt, 0x08C8C510u);
    u32 second = word(rt, 0x08C8C510u + 0x4u);
    put(rt, frame.at(0x20u), first);
    put(rt, frame.at(0x24u), second);
    call(rt, ctx, 0x08BF46ACu, {0x08CF4810u, 0x08CA4A5Cu, frame.at(0x20u), 0x08CF47A4u, first, second});
    first = word(rt, 0x08C8C508u);
    second = word(rt, 0x08C8C508u + 0x4u);
    put(rt, frame.at(0x18u), first);
    put(rt, frame.at(0x1Cu), second);
    call(rt, ctx, 0x08BF46ACu, {0x08CF4800u, 0x08CA4A68u, frame.at(0x18u), 0x08CF47A4u, first, second});
    first = word(rt, 0x08C8C500u);
    second = word(rt, 0x08C8C500u + 0x4u);
    put(rt, frame.at(0x10u), first);
    put(rt, frame.at(0x14u), second);
    call(rt, ctx, 0x08BF46ACu, {0x08CF47F0u, 0x08CA4A74u, frame.at(0x10u), 0x08CF47A4u, first, second});
    call(rt, ctx, 0x0897D534u, {0x08CF4794u, 0x08CA4A7Cu, 0x089A1608u, 0x089A15C4u});
    first = word(rt, 0x08C8C4F8u);
    second = word(rt, 0x08C8C4F8u + 0x4u);
    put(rt, frame.at(0x8u), first);
    put(rt, frame.at(0xCu), second);
    call(rt, ctx, 0x08BF46E4u, {0x08CF47E0u, 0x08CA4A5Cu, frame.at(0x8u), 0x08CF4794u, first, second});
    first = word(rt, 0x08C8C4F0u);
    second = word(rt, 0x08C8C4F0u + 0x4u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(0x4u), second);
    call(rt, ctx, 0x08BF46E4u, {0x08CF47D0u, 0x08CA4A68u, frame.at(0u), 0x08CF4794u, first, second});
}
void func_089F7944(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF5A9Cu, 0x08CA84B4u, 0xB8u, 0x089F786Cu, 0x089F9164u, 0x089F7890u});
    call(rt, ctx, 0x0897D534u, {0x08CF5A8Cu, 0x08CA84B4u, 0x089F8B0Cu, 0x089F8AC8u});
    u32 first = word(rt, 0x08C8DA88u);
    u32 second = word(rt, 0x08C8DA88u + 0x4u);
    put(rt, frame.at(0x20u), first);
    put(rt, frame.at(0x24u), second);
    call(rt, ctx, 0x08C0C330u, {0x08CF5AF8u, 0x08CA84CCu, frame.at(0x20u), 0x08CF5A8Cu, first, second});
    first = word(rt, 0x08C8DA80u);
    second = word(rt, 0x08C8DA80u + 0x4u);
    put(rt, frame.at(0x18u), first);
    put(rt, frame.at(0x1Cu), second);
    call(rt, ctx, 0x08C0C330u, {0x08CF5AE8u, 0x08CA84D8u, frame.at(0x18u), 0x08CF5A8Cu, first, second});
    first = word(rt, 0x08C8DA78u);
    second = word(rt, 0x08C8DA78u + 0x4u);
    put(rt, frame.at(0x10u), first);
    put(rt, frame.at(0x14u), second);
    call(rt, ctx, 0x08C0C330u, {0x08CF5AD8u, 0x08CA84E4u, frame.at(0x10u), 0x08CF5A8Cu, first, second});
    call(rt, ctx, 0x0897D534u, {0x08CF5A7Cu, 0x08CA84ECu, 0x089F8A68u, 0x089F8A24u});
    first = word(rt, 0x08C8DA70u);
    second = word(rt, 0x08C8DA70u + 0x4u);
    put(rt, frame.at(0x8u), first);
    put(rt, frame.at(0xCu), second);
    call(rt, ctx, 0x08C0C368u, {0x08CF5AC8u, 0x08CA84CCu, frame.at(0x8u), 0x08CF5A7Cu, first, second});
    first = word(rt, 0x08C8DA68u);
    second = word(rt, 0x08C8DA68u + 0x4u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(0x4u), second);
    call(rt, ctx, 0x08C0C368u, {0x08CF5AB8u, 0x08CA84D8u, frame.at(0u), 0x08CF5A7Cu, first, second});
}
void func_08A04CB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = 1u;
    if (initialise != 1u) return;
    ctx.gpr[2] = 0xFFFFu;
    if (priority != 0xFFFFu) return;
    call(rt, ctx, 0x08A92114u, {0x08CF5DB4u, 0x08CA8E18u, 0xB8u, 0x08A04BE4u, 0x08A0640Cu, 0x08A04C08u});
    call(rt, ctx, 0x0897D534u, {0x08CF5DA4u, 0x08CA8E18u, 0x08A05D1Cu, 0x08A05CD8u});
    u32 first = word(rt, 0x08C8DD44u);
    u32 second = word(rt, 0x08C8DD44u + 0x4u);
    put(rt, frame.at(0x20u), first);
    put(rt, frame.at(0x24u), second);
    call(rt, ctx, 0x08C10998u, {0x08CF5E10u, 0x08CA8E2Cu, frame.at(0x20u), 0x08CF5DA4u, first, second});
    first = word(rt, 0x08C8DD3Cu);
    second = word(rt, 0x08C8DD3Cu + 0x4u);
    put(rt, frame.at(0x18u), first);
    put(rt, frame.at(0x1Cu), second);
    call(rt, ctx, 0x08C10998u, {0x08CF5E00u, 0x08CA8E38u, frame.at(0x18u), 0x08CF5DA4u, first, second});
    first = word(rt, 0x08C8DD34u);
    second = word(rt, 0x08C8DD34u + 0x4u);
    put(rt, frame.at(0x10u), first);
    put(rt, frame.at(0x14u), second);
    call(rt, ctx, 0x08C10998u, {0x08CF5DF0u, 0x08CA8E44u, frame.at(0x10u), 0x08CF5DA4u, first, second});
    call(rt, ctx, 0x0897D534u, {0x08CF5D94u, 0x08CA8E4Cu, 0x08A05C78u, 0x08A05C34u});
    first = word(rt, 0x08C8DD2Cu);
    second = word(rt, 0x08C8DD2Cu + 0x4u);
    put(rt, frame.at(0x8u), first);
    put(rt, frame.at(0xCu), second);
    call(rt, ctx, 0x08C109D0u, {0x08CF5DE0u, 0x08CA8E2Cu, frame.at(0x8u), 0x08CF5D94u, first, second});
    first = word(rt, 0x08C8DD24u);
    second = word(rt, 0x08C8DD24u + 0x4u);
    put(rt, frame.at(0u), first);
    put(rt, frame.at(0x4u), second);
    call(rt, ctx, 0x08C109D0u, {0x08CF5DD0u, 0x08CA8E38u, frame.at(0u), 0x08CF5D94u, first, second});
}

// With a positive argument count, builds a widget, reads up to two numbers and applies them to it.
void func_089F6C34(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 arguments = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089F6B94u, {holder});
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08969244u, {text, arguments});
    float first = 1.0f;
    if (count >= 2) {
        const u32 object = word(rt, arguments + 0x4u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83C0u});
        const u32 table = word(rt, object);
        call_indirect(rt, ctx, word(rt, table + 0x54u), {object});
        first = ctx.fpr[0];
    }
    float second = 0.0f;
    if (count >= 3) {
        const u32 object = word(rt, arguments + 0x8u);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83C0u});
        const u32 table = word(rt, object);
        call_indirect(rt, ctx, word(rt, table + 0x54u), {object});
        second = ctx.fpr[0];
    }
    u32 widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83ECu});
    call(rt, ctx, 0x089F6218u, {widget, word(rt, frame.at(0x4u))});
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83ECu});
    put_float(rt, widget + 0x80u, first);
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83ECu});
    put_float(rt, widget + 0x84u, second);
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83ECu});
    u32 table = word(rt, widget);
    call(rt, ctx, word(rt, table + 0x1A8u), {widget, 0u});
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83ECu});
    table = word(rt, widget);
    call(rt, ctx, word(rt, table + 0x1A0u), {widget});
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA83ECu});
    table = word(rt, widget);
    call(rt, ctx, word(rt, table + 0x1A8u), {widget, 1u});
    call(rt, ctx, 0x08A5B9ECu, {text});
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

// With a positive argument count, asks a factory object for a name and, if it builds one, assigns it to the result.
void func_08A43F60(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = ctx.gpr[4];
    const s32 count = static_cast<s32>(ctx.gpr[5]);
    const u32 arguments = ctx.gpr[6];
    const GuestFrame frame(ctx, 0x40u);
    if (count <= 0) return;
    const u32 holder = frame.at(0x4u);
    call(rt, ctx, 0x08A44CCCu, {holder});
    const u32 factory = word(rt, frame.at(0x4u));
    if (factory == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADD64u});
    const u32 factory_table = word(rt, factory);
    u32 object = word(rt, arguments);
    const u32 create = word(rt, factory_table + 0xE0u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADD5Cu});
    u32 table = word(rt, object);
    const u32 name = call(rt, ctx, word(rt, table + 0xDCu), {object, 0u});
    object = word(rt, arguments);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADD5Cu});
    table = word(rt, object);
    const u32 length = call(rt, ctx, word(rt, table + 0xD8u), {object});
    call(rt, ctx, create, {factory, 0u, name, length});
    u32 current = word(rt, frame.at(0x4u));
    const u32 previous = current;
    if (current == 0u) {
        call(rt, ctx, 0x08A5BB7Cu, {0x08CADD64u});
        current = word(rt, frame.at(0x4u));
    }
    const u32 data = word(rt, previous + 0x14u);
    if (current == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADD64u});
    const u32 size = word(rt, current + 0x18u);
    const u32 bound = call(rt, ctx, 0x08B2A3B0u, {size});
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {bound});
    u32 level = 0x3039u;
    if (count >= 2) {
        const u32 second = word(rt, arguments + 0x4u);
        if (second == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CADD5Cu});
        const u32 second_table = word(rt, second);
        level = call(rt, ctx, word(rt, second_table + 0x3Cu), {second});
    }
    ctx.gpr[8] = level;
    const u32 done = call(rt, ctx, 0x08B2A7ECu, {buffer, bound, data, size, level});
    if (done != 0u) {
        const u32 text = frame.at(0u);
        call(rt, ctx, 0x08A44D9Cu, {text, buffer, bound, 1u});
        const u32 built = word(rt, frame.at(0u));
        if (result != text) call(rt, ctx, 0x08A5BAD8u, {result, built});
        call(rt, ctx, 0x08A5B9ECu, {text});
    }
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

// Runs a track's events until its time runs out: reads each delta, dispatches the event and advances the clock.
void func_08AE5FF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 player = ctx.gpr[4];
    const u32 track = ctx.gpr[5];
    const s32 step = static_cast<s32>(ctx.gpr[6]);
    const GuestFrame frame(ctx, 0x20u);
    const auto read_delta = [&]() {
        u32 total = 0u;
        u32 byte;
        do {
            byte = call(rt, ctx, word(rt, track + 0x34u), {track});
            total = (total << 7u) | (byte & 0x7Fu);
        } while ((byte & 0x80u) != 0u);
        return static_cast<s32>(total);
    };
    const auto add_delta = [&](s32 delta) {
        const float scaled = psp_mul(static_cast<float>(delta), float_at(rt, track + 0x50u));
        const u32 clock = word(rt, track + 0x4Cu);
        put(rt, track + 0x4Cu, clock + static_cast<u32>(trunc_w_s(scaled)));
    };
    if (word(rt, track + 0x40u) == word(rt, track + 0x48u)) {
        const s32 delta = read_delta();
        if (delta > 0) add_delta(delta);
    }
    s32 events = 0;
    for (;;) {
        const u32 state = rt.memory().load8(track + 0x55u);
        if (static_cast<std::int8_t>(state) != 0) break;
        if (static_cast<s32>(word(rt, track + 0x4Cu)) > 0) break;
        if (static_cast<s32>(call(rt, ctx, word(rt, track + 0x38u), {track})) <= 0) break;
        if (events >= 0x4000) break;
        if (call(rt, ctx, 0x08AE5D60u, {player, track, 1u}) == 0u) return;
        if (rt.memory().load8(track + 0x55u) == 0u) {
            const s32 delta = read_delta();
            if (delta > 0) add_delta(delta);
        }
        ++events;
    }
    if (events >= 0x4000) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) == 0u) {
            rt.memory().store8(track + 0x55u, 1u);
            ctx.gpr[2] = 1u;
            return;
        }
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C9145Cu, 0x9D4u, 0x08C916D8u});
        ctx.gpr[2] = 1u;
        rt.memory().store8(track + 0x55u, 1u);
        return;
    }
    if (static_cast<s32>(call(rt, ctx, word(rt, track + 0x38u), {track})) <= 0) {
        ctx.gpr[2] = 1u;
        rt.memory().store8(track + 0x55u, 1u);
        return;
    }
    const u32 clock = word(rt, track + 0x4Cu) - static_cast<u32>(step);
    ctx.gpr[2] = clock;
    put(rt, track + 0x4Cu, clock);
}

// Sets up a screen: asks for its name, releases the old child, takes the new one and registers its script methods.
void func_0880FA20(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self);
    const u32 name = frame.at(0x4u);
    const u32 name_method = word(rt, table + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08C986F4u, frame.at(0x1u)});
    call(rt, ctx, name_method, {self, name});
    const u32 data = word(rt, frame.at(0x4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {data - 0x4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
    }
    const u32 child = call(rt, ctx, 0x08965B18u);
    if (child != 0u) call(rt, ctx, 0x08A5BA08u, {child});
    const u32 old_child = word(rt, self + 0x38u);
    ctx.gpr[2] = old_child;
    if (old_child != 0u) call(rt, ctx, 0x08A5B930u, {old_child});
    put(rt, self + 0x38u, child);
    call(rt, ctx, 0x08B8850Cu, {self, 0x08CF6F14u, 0x0880FE54u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987BCu, 0x0880F100u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987C4u, 0x088152F8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987CCu, 0x0880F1A8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987D0u, 0x0880FC00u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987DCu, 0x08811D30u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987E8u, 0x0880F1F4u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C987FCu, 0x0880F27Cu});
    call(rt, ctx, 0x08B87108u, {self, 0x08C98804u, 0x0880F2C8u});
    call(rt, ctx, 0x08B87108u, {self, 0x08C98818u, 0x0880F364u});
    call(rt, ctx, 0x08B878E8u, {self, 0x08C98828u, 0x0880F470u, 0x0880F470u});
}

// Starts or continues a transfer request on a stream; returns the transferred amount or -1 with the error in request+4.
void func_08B0C9B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 request = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x40u);
    const u32 stream = word(rt, request + 0x8u);
    const u32 offset_high = word(rt, request + 0x24u);
    const u32 offset_low = word(rt, request + 0x20u);
    u32 length = word(rt, request + 0x2Cu);
    const u32 size_low = word(rt, stream + 0xB8u);
    const u32 size_high = word(rt, stream + 0xBCu);
    const u32 buffer = word(rt, request + 0x28u);
    u32 result = 0u;
    bool in_range = static_cast<s32>(offset_high) >= 0;
    if (in_range && !(offset_high < size_high)) in_range = offset_high == size_high && offset_low < size_low;
    if (!in_range) {
        put(rt, request + 0x4u, 0xFu);
        result = 0xFFFFFFFFu;
    } else {
        const u32 left_low = size_low - offset_low;
        const u32 borrow = size_low < left_low ? 1u : 0u;
        const u32 left_high = size_high - offset_high;
        if (left_high - borrow == 0u && left_low < length) length = left_low;
        result = call(rt, ctx, 0x08B0C880u, {request});
        if (static_cast<s32>(result) >= 0) {
            bool ready = true;
            if ((offset_low | offset_high) != 0u) {
                result = call(rt, ctx, 0x08B0C5C0u, {request, 0u, offset_low, offset_high});
                if (static_cast<s32>(result) < 0) {
                    ready = false;
                } else {
                    const u32 position = call(rt, ctx, 0x08B0C56Cu, {request});
                    if (position != offset_low || ctx.gpr[3] != offset_high) {
                        call(rt, ctx, 0x08B0C71Cu, {request});
                        call(rt, ctx, 0x08B0C71Cu, {request});
                        put(rt, request + 0x4u, 0xFu);
                        result = 0xFFFFFFFFu;
                        ready = false;
                    }
                }
            }
            if (ready) {
                const u32 mode = word(rt, stream + 0x7Cu);
                put(rt, stream + 0xC8u, buffer);
                if (mode == 0u) {
                    put(rt, frame.at(0x8u), buffer);
                    put(rt, frame.at(0xCu), length);
                    result = call(rt, ctx, 0x08B0C650u, {request, frame.at(0x8u)});
                } else if (mode == 1u) {
                    put(rt, frame.at(0x4u), length);
                    put(rt, frame.at(0u), buffer);
                    result = call(rt, ctx, 0x08B0C508u, {request, frame.at(0u)});
                    const u32 saved_error = word(rt, request + 0x4u);
                    const u32 status = call(rt, ctx, 0x08B0C4B8u, {request});
                    const u32 error = word(rt, request + 0x4u);
                    put(rt, request + 0x4u, saved_error);
                    if (static_cast<s32>(result) >= 0 && static_cast<s32>(status) < 0 && error != 2u) {
                        result = status;
                        put(rt, request + 0x4u, error);
                    }
                } else {
                    put(rt, request + 0x4u, 2u);
                    result = 0xFFFFFFFFu;
                }
                const u32 closed = call(rt, ctx, 0x08B0C71Cu, {request});
                if (static_cast<s32>(closed) < 0 && static_cast<s32>(result) >= 0) result = closed;
            }
        }
    }
    ctx.gpr[2] = result;
}

// Draws the highlight of the entry selected by the object's index: a tinted quad over its picture.
void func_08AD0A30(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const GuestFrame frame(ctx, 0x10u);
    call_guest(rt, ctx, 0x08B581F4u, {self}, {0.0f, 0.0f, 0.0f, 1.0f});
    call(rt, ctx, 0x08B58218u, {2u});
    const u32 index = word(rt, self + 0x68u);
    ctx.gpr[3] = index << 2u;
    ctx.gpr[2] = index < 8u ? 1u : 0u;
    if (index >= 8u) return;
    ctx.gpr[3] = (index << 2u) + self;
    const u32 entry = word(rt, (index << 2u) + self + 0x74u);
    if (entry == 0u) return;
    if (call(rt, ctx, 0x08AF6CE8u, {entry}) == 0u) return;
    call(rt, ctx, 0x08AF6CE0u, {word(rt, entry + 0x18u), 0u});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B56510u);
    call_guest(rt, ctx, 0x08B55EF4u, {}, {-240.0f, 240.0f, -136.0f, 136.0f, -1.0f, 1.0f});
    call(rt, ctx, 0x08B56A00u, {0u});
    call(rt, ctx, 0x08B569A0u);
    call(rt, ctx, 0x08B56510u);
    call(rt, ctx, 0x08B54FB8u, {0x6Au});
    call(rt, ctx, 0x08B54FB8u, {0x70u});
    call(rt, ctx, 0x08B54FB8u, {0x6Fu});
    call(rt, ctx, 0x08B54FB8u, {0x6Cu});
    call(rt, ctx, 0x08B58874u, {0x8002u});
    call(rt, ctx, 0x08B58874u, {2u});
    call(rt, ctx, 0x08B58444u, {0x302u, 0x303u});
    if (static_cast<std::int8_t>(rt.memory().load8(0x08D404A0u)) == 0) {
        if (call(rt, ctx, 0x08B6441Cu, {0x08D404A0u}) != 0u) {
            put_float(rt, 0x08CDFB10u + 0x1Cu, -136.0f);
            put_float(rt, 0x08CDFB10u + 0x8u, -240.0f);
            put_float(rt, 0x08CDFB10u + 0xCu, -136.0f);
            put_float(rt, 0x08CDFB10u, -240.0f);
            call(rt, ctx, 0x08B64494u, {0x08D404A0u});
        }
    }
    call(rt, ctx, 0x08B59838u);
    call_guest(rt, ctx, 0x08B53978u, {4u, 0x08C907B0u, 4u, 0x08CDFB10u, 0x08C90790u, 0x08C90750u}, {float_at(rt, self + 0x6Cu)});
    call(rt, ctx, 0x08B56A00u, {1u});
    call(rt, ctx, 0x08B56940u);
    call(rt, ctx, 0x08B56A00u, {0u});
    tail_call(ctx, 0x08B56940u, {});
}

// With three or more arguments, builds a widget, reads its position and scale and shows it.
void func_089C2370(Runtime &rt, AllegrexContext &ctx) {
    const s32 count = static_cast<s32>(ctx.gpr[6]);
    const u32 arguments = ctx.gpr[7];
    const GuestFrame frame(ctx, 0x50u);
    ctx.gpr[2] = count < 3 ? 1u : 0u;
    if (count < 3) return;
    const u32 holder = frame.at(0u);
    call(rt, ctx, 0x089C2238u, {holder});
    const u32 text = frame.at(0x4u);
    call(rt, ctx, 0x08969244u, {text, arguments});
    u32 name = word(rt, frame.at(0x4u));
    if (name == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6170u});
    call(rt, ctx, 0x0896A35Cu, {name, 0u, 0u, frame.at(0x8u), frame.at(0xCu)});
    float scale = 1.0f;
    u32 widget = word(rt, frame.at(0u));
    if (count >= 4) {
        const u32 object = word(rt, arguments + 0xCu);
        if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6138u});
        const u32 table = word(rt, object);
        call_indirect(rt, ctx, word(rt, table + 0x54u), {object});
        scale = ctx.fpr[0];
        widget = word(rt, frame.at(0u));
    }
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6164u});
    call(rt, ctx, 0x089C172Cu, {widget, word(rt, frame.at(0x4u))});
    u32 object = word(rt, arguments + 0x4u);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6138u});
    u32 table = word(rt, object);
    call_indirect(rt, ctx, word(rt, table + 0x54u), {object});
    object = word(rt, arguments + 0x8u);
    const float x = ctx.fpr[0];
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6138u});
    table = word(rt, object);
    call_indirect(rt, ctx, word(rt, table + 0x54u), {object});
    put_float(rt, frame.at(0x14u), ctx.fpr[0]);
    const float height = float_at(rt, frame.at(0xCu));
    const float width = float_at(rt, frame.at(0x8u));
    widget = word(rt, frame.at(0u));
    put_float(rt, frame.at(0x10u), x);
    put_float(rt, frame.at(0x18u), width);
    put_float(rt, frame.at(0x1Cu), height);
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6164u});
    call_guest(rt, ctx, 0x089C19E8u, {widget, frame.at(0x10u)}, {scale});
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6164u});
    call(rt, ctx, 0x089C1AD4u, {widget});
    widget = word(rt, frame.at(0u));
    if (widget == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6164u});
    table = word(rt, widget);
    call(rt, ctx, word(rt, table + 0x1A8u), {widget, 1u});
    call(rt, ctx, 0x08A5B9ECu, {text});
    call(rt, ctx, 0x08A5B9ECu, {holder});
}

// Per-frame update of a controller: counts down a delay, accumulates time, eases a value and updates the children.
void func_0886BD50(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 clock = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x20u);
    u32 state = word(rt, self + 0x4u);
    const s32 delay = static_cast<s32>(word(rt, state + 0x158u));
    if (delay > 0) {
        put(rt, state + 0x158u, static_cast<u32>(delay - 1));
        state = word(rt, self + 0x4u);
        if (word(rt, state + 0x158u) == 0u) {
            call(rt, ctx, 0x0886BAF8u, {self, clock});
            state = word(rt, self + 0x4u);
        }
    }
    rt.memory().store8(state + 0x68u, 0u);
    u32 table = word(rt, clock);
    call_indirect(rt, ctx, word(rt, table + 0x1Cu), {clock});
    const float elapsed = ctx.fpr[0];
    const float factor = call_guest(rt, ctx, 0x0886B0F8u, {self}, {}).f0;
    state = word(rt, self + 0x4u);
    const float speed = psp_mul(elapsed, factor);
    if (rt.memory().load8(state + 0x14Cu) == 0u) {
        table = word(rt, clock);
        float total = float_at(rt, state + 0x144u);
        call_indirect(rt, ctx, word(rt, table + 0x1Cu), {clock});
        total = total + ctx.fpr[0];
        put_float(rt, state + 0x144u, total);
        state = word(rt, self + 0x4u);
    }
    call_guest(rt, ctx, 0x0887D990u, {state + 0x88u}, {speed});
    const u32 ease = word(rt, self + 0x4u) + 0x15Cu;
    const float step = psp_mul(speed, 60.0f);
    const float time = float_at(rt, ease + 0x1Cu);
    const float duration = float_at(rt, ease + 0x14u);
    if (duration <= time) {
        const u32 flags = word(rt, ease + 0x20u);
        const float target = float_at(rt, ease + 0x10u);
        const u32 updated = ((flags & ~2u) | ((flags & 1u) << 1u)) & ~1u;
        put_float(rt, ease + 0x18u, target);
        put(rt, ease + 0x20u, updated);
    } else {
        const u32 flags = word(rt, ease + 0x20u);
        float progress = time / duration;
        if (((flags >> 2u) & 1u) != 0u) {
            const float shifted = progress - 0.5f;
            const float angle = psp_mul(shifted, std::bit_cast<float>(0x40490FDBu));
            const float wave = call_guest(rt, ctx, 0x08B66524u, {}, {angle}).f0;
            progress = psp_mul(wave + 1.0f, 0.5f);
        }
        const float exponent = float_at(rt, ease + 0x4u);
        const float from = float_at(rt, ease + 0x8u);
        const float power = call_guest(rt, ctx, 0x08B67720u, {}, {progress, exponent}).f0;
        const float target = float_at(rt, ease + 0x10u);
        const u32 running = flags | 2u;
        const float range = target - from;
        put(rt, ease + 0x20u, running);
        put_float(rt, ease + 0x18u, from + psp_mul(power, range));
        if ((running & 1u) != 0u) {
            put(rt, ease + 0x20u, running & ~1u);
        } else {
            put_float(rt, ease + 0x1Cu, step + time);
        }
    }
    state = word(rt, self + 0x4u);
    const u32 emitter = word(rt, state + 0x44u);
    if (emitter != 0u) {
        call(rt, ctx, 0x08AF2654u, {emitter, state + 0x38u});
        state = word(rt, self + 0x4u);
        state = word(rt, state + 0x4u);
    } else {
        state = word(rt, state + 0x4u);
    }
    while (state != 0u) {
        const u32 child = word(rt, state);
        const u32 child_table = word(rt, child);
        call_guest(rt, ctx, word(rt, child_table + 0x14u), {child}, {speed});
        state = word(rt, state + 0x8u);
    }
}

// Module start/stop: registers the class and its methods by name, or unregisters it.
void func_08A00648(Runtime &rt, AllegrexContext &ctx) {
    const u32 initialise = ctx.gpr[4];
    const u32 priority = ctx.gpr[5];
    const GuestFrame frame(ctx, 0x40u);
    if (initialise == 1u) {
        ctx.gpr[2] = 0xFFFFu;
        if (priority != 0xFFFFu) return;
        call(rt, ctx, 0x08B28DCCu, {0x08CF5D34u});
        call(rt, ctx, 0x08A92114u, {0x08CF5CB8u, 0x08CA8A8Cu, 0x120u, 0x08A003C8u, 0x08A03070u, 0x08A003ECu});
        call(rt, ctx, 0x0897D534u, {0x08CF5CA8u, 0x08CA8A8Cu, 0x08A02D50u, 0x08A02808u});
        u32 first = word(rt, 0x08C8DBD8u);
        u32 second = word(rt, 0x08C8DBD8u + 0x4u);
        put(rt, frame.at(0x28u), first);
        put(rt, frame.at(0x2Cu), second);
        call(rt, ctx, 0x08C0F5E0u, {0x08CF5D24u, 0x08CA8A98u, frame.at(0x28u), 0x08CF5CA8u, first, second});
        first = word(rt, 0x08C8DBD0u);
        second = word(rt, 0x08C8DBD0u + 0x4u);
        put(rt, frame.at(0x20u), first);
        put(rt, frame.at(0x24u), second);
        call(rt, ctx, 0x08C0F5E0u, {0x08CF5D14u, 0x08CA8AA0u, frame.at(0x20u), 0x08CF5CA8u, first, second});
        first = word(rt, 0x08C8DBC8u);
        second = word(rt, 0x08C8DBC8u + 0x4u);
        put(rt, frame.at(0x18u), first);
        put(rt, frame.at(0x1Cu), second);
        call(rt, ctx, 0x08C0F5E0u, {0x08CF5D04u, 0x08CA8AACu, frame.at(0x18u), 0x08CF5CA8u, first, second});
        first = word(rt, 0x08C8DBC0u);
        second = word(rt, 0x08C8DBC0u + 0x4u);
        put(rt, frame.at(0x10u), first);
        put(rt, frame.at(0x14u), second);
        call(rt, ctx, 0x08C0F5E0u, {0x08CF5CF4u, 0x08CA8AB8u, frame.at(0x10u), 0x08CF5CA8u, first, second});
        first = word(rt, 0x08C8DBB8u);
        second = word(rt, 0x08C8DBB8u + 0x4u);
        put(rt, frame.at(0x8u), first);
        put(rt, frame.at(0xCu), second);
        call(rt, ctx, 0x08C0F5E0u, {0x08CF5CE4u, 0x08CA8AC4u, frame.at(0x8u), 0x08CF5CA8u, first, second});
        first = word(rt, 0x08C8DBB0u);
        second = word(rt, 0x08C8DBB0u + 0x4u);
        put(rt, frame.at(0u), first);
        put(rt, frame.at(0x4u), second);
        call(rt, ctx, 0x08C0F5E0u, {0x08CF5CD4u, 0x08CA8AD4u, frame.at(0u), 0x08CF5CA8u, first, second});
        return;
    }
    ctx.gpr[2] = 0xFFFFu;
    if (initialise != 0u) return;
    if (priority != 0xFFFFu) return;
    tail_call(ctx, 0x08B28DC4u, {0x08CF5D34u});
}

} // namespace shape_batch_22
} // namespace gt::game

#define SHAPE22(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_22::name, gt::ReturnKind::kind)
SHAPE22(0x089D6AE8u, func_089D6AE8, Float);
SHAPE22(0x08A6E7B8u, func_08A6E7B8, Void);
SHAPE22(0x088554D8u, func_088554D8, Void);
SHAPE22(0x08974388u, func_08974388, Void);
SHAPE22(0x089A07B0u, func_089A07B0, Void);
SHAPE22(0x089F7944u, func_089F7944, Void);
SHAPE22(0x08A04CB4u, func_08A04CB4, Void);
SHAPE22(0x089F6C34u, func_089F6C34, Void);
SHAPE22(0x08A43F60u, func_08A43F60, Void);
SHAPE22(0x08AE5FF8u, func_08AE5FF8, Word);
SHAPE22(0x0880FA20u, func_0880FA20, Void);
SHAPE22(0x08B0C9B8u, func_08B0C9B8, Word);
SHAPE22(0x08AD0A30u, func_08AD0A30, Void);
SHAPE22(0x089C2370u, func_089C2370, Void);
SHAPE22(0x0886BD50u, func_0886BD50, Void);
SHAPE22(0x08A00648u, func_08A00648, Void);
