// shape_batch_42: one function per code shape that had no decompiled sibling (tools.function_list added them on 2026-12-22). Written from the asm;
// the siblings that differ only in constants are written by tools.family_clone from these bodies.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>
#include <initializer_list>

namespace gt::game {
namespace shape_batch_42 {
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
} // namespace

// Allegrex trunc.w.s: toward zero; NaN and out of range give 0x7FFFFFFF.
[[maybe_unused]] u32 truncate_word(float value) {
    if (value < -2147483648.0f) return static_cast<std::int32_t>(0x80000000u);  // Allegrex saturates both ways
    if (!(value < 2147483648.0f)) return 0x7FFFFFFF;
    return static_cast<u32>(static_cast<s32>(value));
}

// The word at an unaligned address (lwl/lwr, swl/swr).
[[maybe_unused]] u32 load_unaligned(Runtime &rt, u32 address) {
    u32 value = 0;
    for (u32 byte = 0; byte < 4; ++byte) value |= static_cast<u32>(rt.memory().load8(address + byte)) << (byte * 8u);
    return value;
}
[[maybe_unused]] void store_unaligned(Runtime &rt, u32 address, u32 value) {
    for (u32 byte = 0; byte < 4; ++byte) rt.memory().store8(address + byte, static_cast<std::uint8_t>(value >> (byte * 8u)));
}

// Gathers one word from each record of two tables into `out` (which may be null: then only counts).
void func_08AEBA64(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    u32 total = 0;
    if (static_cast<s32>(word(rt, 0x08D41AD0u + 0x8Cu)) > 0) {
        u32 destination = out;
        u32 source = 0x08D41AD0u + 0x48u;
        s32 index = 0;
        do {
            ++index;
            ++total;
            if (out != 0) put(rt, destination, word(rt, source));
            destination += 4u;
            source += 0x28u;
        } while (index < static_cast<s32>(word(rt, 0x08D41AD0u + 0x8Cu)));
    }
    if (static_cast<s32>(word(rt, 0x08D41AD0u + 0x47Cu)) > 0) {
        u32 destination = total * 4u + out;
        u32 offset = 0;
        s32 index = 0;
        do {
            ++index;
            ++total;
            if (out != 0) put(rt, destination, word(rt, offset + word(rt, 0x08D41AD0u + 0x478u) + 0x14u));
            destination += 4u;
            offset += 0x60B0u;
        } while (index < static_cast<s32>(word(rt, 0x08D41AD0u + 0x47Cu)));
    }
    ctx.gpr[2] = total;
}

// Position of a value inside a symmetric range, mapped to 0..1.
void func_08AF0FB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 handle = ctx.gpr[4];
    GuestFrame frame(ctx, 0x30u);
    call(rt, ctx, 0x08B5A558u, {4u, frame.at(0xCu), handle, 0u, 0u});
    const float half_range = float_at(rt, frame.at(0x18u));
    const float position = float_at(rt, frame.at(0x14u));
    float result = 0.0f;
    if (!(position < -half_range)) {
        float ratio = psp_mul(position / half_range, 0.5f) + 0.5f;
        if (!(0.0f < ratio)) ratio = 0.0f;
        result = ratio < 1.0f ? ratio : 1.0f;
    }
    ctx.fpr[0] = result;
}

// Orthographic projection matrix.
void func_08B50710(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float left = ctx.fpr[12], right = ctx.fpr[13], bottom = ctx.fpr[14], top = ctx.fpr[15];
    const float near_plane = ctx.fpr[16], far_plane = ctx.fpr[17];
    const float inverse_depth = 1.0f / (far_plane - near_plane);
    const float inverse_width = 1.0f / (right - left);
    const float inverse_height = 1.0f / (top - bottom);
    const float depth_offset = psp_mul(near_plane, psp_mul(far_plane, -2.0f));
    const float depth_sum = -(near_plane + far_plane);
    const float doubled_near = near_plane + near_plane;
    put_float(rt, out + 0x2Cu, -1.0f);
    for (const u32 offset : {0x3Cu, 0x10u, 0x30u, 0x4u, 0x34u}) put(rt, out + offset, 0u);
    put_float(rt, out + 0x20u, psp_mul(inverse_width, left + right));
    put_float(rt, out + 0x0u, psp_mul(inverse_width, doubled_near));
    put_float(rt, out + 0x14u, psp_mul(inverse_height, doubled_near));
    put_float(rt, out + 0x24u, psp_mul(inverse_height, bottom + top));
    put_float(rt, out + 0x28u, psp_mul(inverse_depth, depth_sum));
    put_float(rt, out + 0x38u, psp_mul(inverse_depth, depth_offset));
    for (const u32 offset : {0x8u, 0x18u, 0xCu, 0x1Cu}) put(rt, out + offset, 0u);
}

// Orthographic-style projection matrix with its own scale for the diagonal.
void func_08B50B50(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const float left = ctx.fpr[12], right = ctx.fpr[13], bottom = ctx.fpr[14], top = ctx.fpr[15];
    const float near_plane = ctx.fpr[16], far_plane = ctx.fpr[17], scale = ctx.fpr[18];
    const float inverse_depth = 1.0f / (far_plane - near_plane);
    const float inverse_width = 1.0f / (right - left);
    const float inverse_height = 1.0f / (top - bottom);
    const float depth_offset = psp_mul(near_plane, psp_mul(far_plane, -2.0f));
    const float depth_sum = -(near_plane + far_plane);
    const float doubled_scale = scale + scale;
    put_float(rt, out + 0x2Cu, -1.0f);
    for (const u32 offset : {0x3Cu, 0x10u, 0x30u, 0x4u, 0x34u}) put(rt, out + offset, 0u);
    put_float(rt, out + 0x20u, psp_mul(inverse_width, left + right));
    put_float(rt, out + 0x0u, psp_mul(inverse_width, doubled_scale));
    put_float(rt, out + 0x14u, psp_mul(inverse_height, doubled_scale));
    put_float(rt, out + 0x24u, psp_mul(inverse_height, bottom + top));
    put_float(rt, out + 0x28u, psp_mul(inverse_depth, depth_sum));
    put_float(rt, out + 0x38u, psp_mul(inverse_depth, depth_offset));
    for (const u32 offset : {0x8u, 0x18u, 0xCu, 0x1Cu}) put(rt, out + offset, 0u);
}

// Sets a track's state depending on whether f15 is below f14: restart from f12 or stop at f13.
void func_088714BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const float start = ctx.fpr[12], value = ctx.fpr[13], end = ctx.fpr[14], limit = ctx.fpr[15];
    const bool running = limit < end;
    const u32 track = word(rt, self + 0xCu) + 4u;
    const u32 flags = word(rt, track + 0x20u);
    put_float(rt, track + 0x8u, running ? start : value);
    put(rt, track + 0xCu, 0u);
    const u32 first = word(rt, track + 0x8u);
    const u32 second = word(rt, track + 0xCu);
    put(rt, track + 0x20u, flags & ~3u);
    put(rt, track + 0x10u, first);
    put(rt, track + 0x14u, second);
    put(rt, track + 0x18u, first);
    put(rt, track + 0x1Cu, second);
    if (running) {
        const u32 again = word(rt, self + 0xCu) + 4u;
        const u32 new_flags = word(rt, again + 0x20u);
        const float current = float_at(rt, again + 0x18u);
        put_float(rt, again + 0x1Cu, limit);
        put(rt, again + 0x20u, new_flags | 3u);
        put_float(rt, again + 0x8u, current);
        put_float(rt, again + 0x10u, value);
        put_float(rt, again + 0x14u, end);
        put(rt, again + 0xCu, 0u);
    }
}

// Five matrix terms from an angle, a scale and a divisor.
void func_08AD79E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    call_guest(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle});
    const float ratio = psp_mul(float_at(rt, frame.at(0u)), 0.5f) / divisor;
    const float doubled = psp_mul(float_at(rt, frame.at(4u)), -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = psp_mul(scale, inverse);
    put_float(rt, out + 0x10u, psp_mul(difference, inverse));
    put_float(rt, out + 0x0u, psp_mul(difference, scale));
    put_float(rt, out + 0x4u, psp_mul(doubled, scale));
    put_float(rt, out + 0x8u, psp_mul(sum, scale));
    put_float(rt, out + 0xCu, psp_mul(doubled, inverse));
}

void func_08AD75A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    call_guest(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle});
    const float half_sine = psp_mul(float_at(rt, frame.at(0u)), 0.5f);
    const float cosine = float_at(rt, frame.at(4u));
    const float complement = 1.0f - cosine;
    const float ratio = half_sine / divisor;
    const float doubled = psp_mul(cosine, -2.0f);
    const float half_complement = psp_mul(complement, 0.5f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = psp_mul(scale, inverse);
    const float edge = psp_mul(half_complement, scale);
    put_float(rt, out + 0x10u, psp_mul(difference, inverse));
    put_float(rt, out + 0x4u, psp_mul(complement, scale));
    put_float(rt, out + 0x8u, edge);
    put_float(rt, out + 0xCu, psp_mul(doubled, inverse));
    put_float(rt, out + 0x0u, edge);
}

void func_08AD7730(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    call_guest(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle});
    const float ratio = psp_mul(float_at(rt, frame.at(0u)), 0.5f) / divisor;
    const float doubled = psp_mul(float_at(rt, frame.at(4u)), -2.0f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float negated = -ratio;
    const float inverse = 1.0f / sum;
    scale = psp_mul(scale, inverse);
    put_float(rt, out + 0x10u, psp_mul(difference, inverse));
    put_float(rt, out + 0x0u, psp_mul(ratio, scale));
    put_float(rt, out + 0x4u, psp_mul(scale, 0.0f));
    put_float(rt, out + 0x8u, psp_mul(negated, scale));
    put_float(rt, out + 0xCu, psp_mul(doubled, inverse));
}

void func_08AD7664(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    float scale = ctx.fpr[12];
    const float angle = ctx.fpr[13];
    const float divisor = ctx.fpr[14];
    GuestFrame frame(ctx, 0x30u);
    call_guest(rt, ctx, 0x08B498ACu, {frame.at(0u), frame.at(4u)}, {angle});
    const float half_sine = psp_mul(float_at(rt, frame.at(0u)), 0.5f);
    const float cosine = float_at(rt, frame.at(4u));
    const float ratio = half_sine / divisor;
    const float negated_sum = -1.0f - cosine;
    const float doubled = psp_mul(cosine, -2.0f);
    const float half_sum = psp_mul(negated_sum, -0.5f);
    const float sum = ratio + 1.0f;
    const float difference = 1.0f - ratio;
    const float inverse = 1.0f / sum;
    scale = psp_mul(scale, inverse);
    const float edge = psp_mul(half_sum, scale);
    put_float(rt, out + 0x10u, psp_mul(difference, inverse));
    put_float(rt, out + 0x4u, psp_mul(negated_sum, scale));
    put_float(rt, out + 0x8u, edge);
    put_float(rt, out + 0xCu, psp_mul(doubled, inverse));
    put_float(rt, out + 0x0u, edge);
}

// Quaternion to a 3x3 rotation with the translation in the fourth words.
void func_08B4B348(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float z = float_at(rt, quaternion + 0x8u), y = float_at(rt, quaternion + 0x4u), x = float_at(rt, quaternion + 0x0u);
    const float z2 = z + z, y2 = y + y, x2 = x + x;
    const float w = float_at(rt, quaternion + 0xCu);
    const float zz = psp_mul(z, z2), yy = psp_mul(y, y2), xx = psp_mul(x, x2);
    const float xw = psp_mul(x2, w), zw = psp_mul(w, z2), xy = psp_mul(x2, y);
    const float yw = psp_mul(w, y2), xz = psp_mul(x2, z), yz = psp_mul(z, y2);
    put_float(rt, out + 0x2Cu, ctx.fpr[14]);
    put_float(rt, out + 0x0u, (1.0f - yy) - zz);
    put_float(rt, out + 0xCu, xy - zw);
    put_float(rt, out + 0x18u, xz + yw);
    put_float(rt, out + 0x24u, ctx.fpr[12]);
    put_float(rt, out + 0x4u, xy + zw);
    put_float(rt, out + 0x10u, (1.0f - zz) - xx);
    put_float(rt, out + 0x1Cu, yz - xw);
    put_float(rt, out + 0x28u, ctx.fpr[13]);
    put_float(rt, out + 0x8u, xz - yw);
    put_float(rt, out + 0x14u, xw + yz);
    put_float(rt, out + 0x20u, (1.0f - xx) - yy);
}

// Quaternion to a 4x4 matrix whose fourth row is (0, 0, 0, 1).
void func_08B4B28C(Runtime &rt, AllegrexContext &ctx) {
    const u32 quaternion = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const float z = float_at(rt, quaternion + 0x8u), y = float_at(rt, quaternion + 0x4u), x = float_at(rt, quaternion + 0x0u);
    const float z2 = z + z, y2 = y + y, x2 = x + x;
    const float w = float_at(rt, quaternion + 0xCu);
    const float zz = psp_mul(z, z2), yy = psp_mul(y, y2), xx = psp_mul(x, x2);
    const float xw = psp_mul(x2, w), zw = psp_mul(w, z2), xy = psp_mul(x2, y);
    const float yw = psp_mul(w, y2), xz = psp_mul(x2, z), yz = psp_mul(z, y2);
    put_float(rt, out + 0x3Cu, 1.0f);
    put_float(rt, out + 0x0u, (1.0f - yy) - zz);
    put_float(rt, out + 0x4u, xy - zw);
    put_float(rt, out + 0x8u, xz + yw);
    put_float(rt, out + 0xCu, ctx.fpr[12]);
    put_float(rt, out + 0x10u, xy + zw);
    put_float(rt, out + 0x14u, (1.0f - zz) - xx);
    put_float(rt, out + 0x18u, yz - xw);
    put_float(rt, out + 0x1Cu, ctx.fpr[13]);
    put_float(rt, out + 0x20u, xz - yw);
    put_float(rt, out + 0x24u, xw + yz);
    put_float(rt, out + 0x28u, (1.0f - xx) - yy);
    put_float(rt, out + 0x2Cu, ctx.fpr[14]);
    put(rt, out + 0x30u, 0u);
    put(rt, out + 0x34u, 0u);
    put(rt, out + 0x38u, 0u);
}

// Destructor: drops the shared owner (strong count, then weak count) and runs the base destructor.
void func_08BAD568(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 owner = word(rt, self + 0xCu);
        put(rt, self + 0x0u, 0x08CC2530u);
        if (owner != 0) {
            const u32 uses = word(rt, owner + 0x4u);
            put(rt, owner + 0x4u, uses - 1u);
            if (uses == 1u) {
                call_indirect(rt, ctx, word(rt, word(rt, owner) + 0x8u), {owner});
                const u32 weak = word(rt, owner + 0x8u);
                put(rt, owner + 0x8u, weak - 1u);
                if (weak == 1u) call_indirect(rt, ctx, word(rt, word(rt, owner) + 0xCu), {owner});
            }
        }
        put(rt, self + 0x0u, 0x08CC2548u);
        ctx.gpr[2] = 0x08CC2548u;
    }
    gt::tail_call(ctx, 0x08B64654u, {self});
}

// Constructor: a base, a new member and a pointer to a function-local static.
void func_08858BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self + 0x0u, 0x08CBD128u);
    const u32 member = call(rt, ctx, 0x08B62344u, {0x430u});
    call(rt, ctx, 0x088A4D18u, {member});
    put(rt, self + 0x14u, member);
    if (rt.memory().load8(0x08D751F0u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D751F0u}) != 0) {
        put(rt, 0x08D751F8u, 0x08CBF308u);
        call(rt, ctx, 0x08B64494u, {0x08D751F0u});
    }
    put(rt, self + 0x14u + 0x4u, 0x08D751F8u);
}

void func_08A1BE70(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08A76ACCu, {self});
    put(rt, self + 0x0u, 0x08CD0C48u);
    const u32 member = call(rt, ctx, 0x08B62344u, {0xCu});
    call(rt, ctx, 0x08A1B34Cu, {member});
    put(rt, self + 0x14u, member);
    if (rt.memory().load8(0x08D77108u) == 0 && call(rt, ctx, 0x08B6441Cu, {0x08D77108u}) != 0) {
        put(rt, 0x08D77110u, 0x08CD0D58u);
        call(rt, ctx, 0x08B64494u, {0x08D77108u});
    }
    put(rt, self + 0x14u + 0x4u, 0x08D77110u);
}

// Soft knee over several channels: divides each sample by 1 + a gain that grows above the threshold.
void func_08AB8D4C(Runtime &rt, AllegrexContext &ctx) {
    u32 sources = ctx.gpr[4];
    u32 destinations = ctx.gpr[5];
    const s32 channels = static_cast<s32>(ctx.gpr[6]);
    const s32 count = static_cast<s32>(ctx.gpr[7]);
    const u32 source_step = ctx.gpr[8] << 2;
    const u32 destination_step = ctx.gpr[9] << 2;
    const float knee = ctx.fpr[13], curve = ctx.fpr[14];
    const float inverse_threshold = 1.0f / ctx.fpr[12];
    if (channels <= 0) return;
    for (s32 channel = 0; channel != channels; ++channel, sources += 4u, destinations += 4u) {
        u32 source = word(rt, sources);
        u32 destination = word(rt, destinations);
        if (count <= 0) continue;
        for (s32 index = 0; index != count; ++index) {
            const float sample = float_at(rt, source);
            float over = psp_mul(inverse_threshold, std::fabs(sample)) - 1.0f;
            float square = 0.0f;
            if (over < 0.0f) over = 0.0f;
            else square = psp_mul(over, over);
            const float shaped = psp_mul(curve, square);
            float gain = psp_mul(over, knee) + shaped;
            if (!(gain < over)) gain = over;
            source += source_step;
            put_float(rt, destination, sample / (gain + 1.0f));
            destination += destination_step;
        }
    }
}

// Copies a 0x1484-byte record from a1 to a0.
void func_08AB7CD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 to = ctx.gpr[4];
    const u32 from = ctx.gpr[5];
    const bool unaligned = ((from | to) & 3u) != 0;
    u32 source = from;
    u32 destination = to;
    do {
        u32 block[4];
        for (u32 i = 0; i < 4; ++i)
            block[i] = unaligned ? load_unaligned(rt, source + i * 4u) : word(rt, source + i * 4u);
        for (u32 i = 0; i < 4; ++i) {
            if (unaligned) store_unaligned(rt, destination + i * 4u, block[i]);
            else put(rt, destination + i * 4u, block[i]);
        }
        source += 0x10u;
        destination += 0x10u;
    } while (source != from + 0x1480u);
    const u32 last = load_unaligned(rt, from + 0x1480u);
    ctx.gpr[2] = from + 0x1484u;
    put(rt, to + 0x1480u, last);
}

// Copies a 0x1484-byte record from a0 to a1.
void func_08AB7C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 from = ctx.gpr[4];
    const u32 to = ctx.gpr[5];
    const bool unaligned = ((from | to) & 3u) != 0;
    u32 source = from;
    u32 destination = to;
    do {
        u32 block[4];
        for (u32 i = 0; i < 4; ++i)
            block[i] = unaligned ? load_unaligned(rt, source + i * 4u) : word(rt, source + i * 4u);
        for (u32 i = 0; i < 4; ++i) {
            if (unaligned) store_unaligned(rt, destination + i * 4u, block[i]);
            else put(rt, destination + i * 4u, block[i]);
        }
        source += 0x10u;
        destination += 0x10u;
    } while (source != from + 0x1480u);
    const u32 last = word(rt, from + 0x1480u);
    ctx.gpr[2] = to + 0x1484u;
    store_unaligned(rt, to + 0x1480u, last);
}

// Creates (a0 == 0) or destroys (a0 != 0) a global singleton and returns it.
void func_08C1A988(Runtime &rt, AllegrexContext &ctx) {
    const u32 destroy = ctx.gpr[4] & 0xFFu;
    GuestFrame frame(ctx, 0x20u);
    if (destroy != 0) {
        const u32 current = word(rt, 0x08D77154u);
        if (current != 0) call(rt, ctx, 0x08A5B970u, {current});
        put(rt, 0x08D77154u, 0u);
    } else {
        const u32 current = word(rt, 0x08D77154u);
        if (current != 0) {
            ctx.gpr[2] = current;
            return;
        }
        const u32 created = call(rt, ctx, 0x08A5BC20u, {0x14u, 4u});
        call(rt, ctx, 0x08A2DED0u, {created});
        put(rt, 0x08D77154u, created);
        call(rt, ctx, 0x08A5BA28u, {created});
        call(rt, ctx, 0x08A9DD14u, {frame.at(0u)});
        const u32 thread = word(rt, frame.at(0u));
        if (thread == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CAC388u});
        call(rt, ctx, 0x08A9BACCu, {thread, 0x08C1A988u});
        call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
    }
    ctx.gpr[2] = word(rt, 0x08D77154u);
}

// Passes a0 to every record of two tables.
void func_08AEB9A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 argument = ctx.gpr[4];
    GuestFrame frame(ctx, 0x20u);
    s32 index = 0;
    if (static_cast<s32>(word(rt, 0x08D41AD0u + 0x8Cu)) > 0) {
        u32 record = 0x08D41AD0u + 0x48u;
        do {
            call(rt, ctx, 0x08AEB970u, {word(rt, record), argument});
            ++index;
            record += 0x28u;
        } while (index < static_cast<s32>(word(rt, 0x08D41AD0u + 0x8Cu)));
    }
    index = 0;
    if (static_cast<s32>(word(rt, 0x08D41AD0u + 0x47Cu)) > 0) {
        u32 offset = 0;
        do {
            const u32 entry = word(rt, offset + word(rt, 0x08D41AD0u + 0x478u) + 0x14u);
            ++index;
            call(rt, ctx, 0x08AEB970u, {entry, argument});
            offset += 0x60B0u;
        } while (index < static_cast<s32>(word(rt, 0x08D41AD0u + 0x47Cu)));
    }
}

// Packs a direction into three signed bytes, the largest component scaled to 127.
void func_08AD12B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 vector = ctx.gpr[5];
    const float x = float_at(rt, vector + 0x0u), y = float_at(rt, vector + 0x4u);
    const float ax = std::fabs(x), ay = std::fabs(y);
    GuestFrame frame(ctx, 0x30u);
    const float z = float_at(rt, vector + 0x8u);
    const float az = std::fabs(z);
    put_float(rt, frame.at(0xCu), ax);
    put_float(rt, frame.at(0x10u), ay);
    put_float(rt, frame.at(0x14u), az);
    float largest = ax < ay ? ay : ax;
    largest = largest < az ? az : largest;
    const float scale = psp_mul(1.0f / largest, 127.0f);
    put_float(rt, frame.at(0x0u), x);
    put_float(rt, frame.at(0x4u), y);
    put_float(rt, frame.at(0x8u), z);
    call_guest(rt, ctx, 0x08B4A5E8u, {frame.at(0u), vector}, {scale});
    const u32 first = truncate_word(float_at(rt, frame.at(0x0u)));
    const u32 second = truncate_word(float_at(rt, frame.at(0x4u)));
    rt.memory().store8(out + 0x0u, static_cast<std::uint8_t>(first));
    const u32 third = truncate_word(float_at(rt, frame.at(0x8u)));
    rt.memory().store8(out + 0x1u, static_cast<std::uint8_t>(second));
    rt.memory().store8(out + 0x2u, static_cast<std::uint8_t>(third));
}

// Translates the matrix at a0 by the translation row of the matrix at a1, in matrix space.
void func_08B4DDD4(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 other = ctx.gpr[5];
    const float x = float_at(rt, other + 0x30u), y = float_at(rt, other + 0x34u), z = float_at(rt, other + 0x38u);
    float row[4];
    for (u32 column = 0; column < 4; ++column) {
        const u32 offset = column * 4u;
        const float along_x = psp_mul(float_at(rt, matrix + offset), x);
        const float along_y = psp_mul(float_at(rt, matrix + 0x10u + offset), y);
        const float along_z = psp_mul(float_at(rt, matrix + 0x20u + offset), z);
        row[column] = ((along_x + along_y) + along_z) + float_at(rt, matrix + 0x30u + offset);
    }
    put_float(rt, matrix + 0x30u, row[0]);
    put_float(rt, matrix + 0x3Cu, row[3]);
    put_float(rt, matrix + 0x34u, row[1]);
    put_float(rt, matrix + 0x38u, row[2]);
}

// Sum of the squares of a 4x4 matrix, column by column.
void func_08B4DF34(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const float first = float_at(rt, matrix + 0x0u);
    float sum = psp_mul(first, first);
    for (const u32 offset : {0x10u, 0x20u, 0x30u, 0x4u, 0x14u, 0x24u, 0x34u, 0x8u, 0x18u, 0x28u, 0x38u, 0xCu, 0x1Cu, 0x2Cu, 0x3Cu}) {
        const float value = float_at(rt, matrix + offset);
        sum += psp_mul(value, value);
    }
    ctx.fpr[0] = sum;
}

// Clamps two floats to a range, scales them to integers and passes them on.
void func_08AE0180(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12], y = ctx.fpr[13];
    GuestFrame frame(ctx, 0x10u);
    float clamped_x = float_at(rt, 0x08CB6078u);
    if (x < clamped_x) {
        const float low = float_at(rt, 0x08CB607Cu);
        if (x < low) clamped_x = low;
        else clamped_x = x;
    }
    float clamped_y = float_at(rt, 0x08CB6078u);
    if (y < clamped_y) {
        const float low = float_at(rt, 0x08CB607Cu);
        if (y < low) clamped_y = low;
        else clamped_y = y;
    }
    const float scale = float_at(rt, 0x08CB6080u);
    const u32 second = truncate_word(psp_mul(clamped_y, scale));
    const u32 first = truncate_word(psp_mul(clamped_x, scale));
    ctx.gpr[2] = 0x08CB0000u;
    call(rt, ctx, 0x08AE006Cu, {ctx.gpr[4], first, second});
}

void func_08AE1FC4(Runtime &rt, AllegrexContext &ctx) {
    const float x = ctx.fpr[12], y = ctx.fpr[13];
    GuestFrame frame(ctx, 0x10u);
    float clamped_x = float_at(rt, 0x08CB6108u);
    if (x < clamped_x) {
        const float low = float_at(rt, 0x08CB610Cu);
        if (x < low) clamped_x = low;
        else clamped_x = x;
    }
    float clamped_y = float_at(rt, 0x08CB6108u);
    if (y < clamped_y) {
        const float low = float_at(rt, 0x08CB610Cu);
        if (y < low) clamped_y = low;
        else clamped_y = y;
    }
    const float scale = float_at(rt, 0x08CB6110u);
    const u32 second = truncate_word(psp_mul(clamped_y, scale));
    const u32 first = truncate_word(psp_mul(clamped_x, scale));
    ctx.gpr[2] = 0x08CB0000u;
    call(rt, ctx, 0x08AE1EE4u, {first, second});
}

// Sets a slot's volume-like byte (0..0x80) and updates it; asserts on a slot number of 16 or more.
void func_08AE1A50(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = ctx.gpr[4];
    const u32 slot = ctx.gpr[5];
    const s32 level = static_cast<s32>(ctx.gpr[6]);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x08ADDCD4u, {owner, 0x08C91328u, static_cast<u32>(level)});
    if (found == 0) return;
    if (slot >= 0x10u) {
        if ((word(rt, 0x08CDFB3Cu) & 1u) == 0) {
            ctx.gpr[2] = 0x08CE0000u;
            return;
        }
        call(rt, ctx, 0x08AD83B8u, {word(rt, 0x08CDFB40u), 0x08C90FE4u, 0xA4Bu, 0x08C9133Cu, slot});
        return;
    }
    u32 value = 0;
    if (level >= 0) value = level < 0x80 ? static_cast<u32>(level) : 0x80u;
    ctx.gpr[2] = value;
    rt.memory().store8(slot + found + 0xD4u, static_cast<std::uint8_t>(value));
    call(rt, ctx, 0x08AD8D54u, {found + 0x3Cu, 4u, slot + found});
}

// In state 3: resets eight entries, frees the handle and moves to state 1.
void func_08B826A0(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    if (word(rt, 0x08D72E4Cu) != 3u) {
        ctx.gpr[2] = 0x80440004u;
        return;
    }
    ctx.gpr[5] = 3u;
    for (s32 index = 0; index < 8; ++index) call(rt, ctx, 0x08B82DD4u, {static_cast<u32>(index)});
    const u32 handle = word(rt, 0x08D740E8u);
    put(rt, 0x08D72E50u, 1u);
    call(rt, ctx, 0x08C7A9A0u, {handle, 1u});
    call(rt, ctx, 0x08C7A9D8u, {word(rt, 0x08D740D4u), 0u});
    call(rt, ctx, 0x08C7AAA0u, {word(rt, 0x08D740D4u)});
    const u32 last = word(rt, 0x08D740E8u);
    put(rt, 0x08D72E50u, 0u);
    put(rt, 0x08D72E4Cu, 1u);
    call(rt, ctx, 0x08C7A9C8u, {last});
    put(rt, 0x08D740E8u, 0xFFFFFFFFu);
    ctx.gpr[2] = 0u;
}

// Fills a nine-byte preset for mode 1 or 2, clears it otherwise; true when the mode is not 0.
void func_0895EA94(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 mode = ctx.gpr[5];
    const auto set = [&](u32 offset, u32 value) { rt.memory().store8(out + offset, static_cast<std::uint8_t>(value)); };
    u32 result = 1u;
    if (mode == 1u) {
        set(2u, 12u);
        set(5u, 4u);
        set(3u, mode);
        set(8u, 5u);
        set(0u, 8u);
        set(1u, 40u);
        set(4u, 5u);
        set(6u, 0u);
        set(7u, 5u);
    } else if (mode == 2u) {
        set(2u, 12u);
        set(3u, 1u);
        set(5u, 3u);
        set(7u, 4u);
        set(8u, 5u);
        set(0u, 6u);
        set(1u, 40u);
        set(4u, 5u);
        set(6u, 0u);
    } else {
        set(2u, 0u);
        result = mode != 0 ? 1u : 0u;
        set(3u, 0u);
        set(4u, 0u);
        set(5u, 0u);
        set(7u, 0u);
        set(8u, 0u);
        set(0u, 0u);
        set(1u, 0u);
    }
    ctx.gpr[2] = result;
}

// Assigns to a0 a string built from what the object in *a1 returns (virtual slot 0xC).
void func_08A89C9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, holder);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CB1AD4u});
    call_indirect(rt, ctx, word(rt, word(rt, object) + 0xCu), {frame.at(4u), object});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    if (out != frame.at(8u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(8u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 representation = text - 0xCu;
    if (representation != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
}

// Calls 08A8207C with the object in *a1 and a temporary string made from a2; returns a0.
void func_08A6BA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 holder = ctx.gpr[5];
    const u32 source = ctx.gpr[6];
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, holder);
    if (object == 0) call(rt, ctx, 0x08A5BB7Cu, {0x08CB05D8u});
    call(rt, ctx, 0x08B85EB8u, {frame.at(4u), source, frame.at(1u)});
    call(rt, ctx, 0x08A6D2D4u, {frame.at(8u), frame.at(4u)});
    call(rt, ctx, 0x08A8207Cu, {self, object, frame.at(8u)});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(8u)});
    const u32 text = word(rt, frame.at(4u));
    const u32 representation = text - 0xCu;
    if (representation != 0x08D74FD0u) {
        const u32 references = call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(references) <= 0) call(rt, ctx, 0x08B8542Cu, {representation, frame.at(0u)});
    }
    ctx.gpr[2] = self;
}

// Constructor: vtable, one flag and everything else zero.
void func_08C5DEB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4u, ctx.gpr[5] != 0 ? 1u : 0u);
    put(rt, self + 0x0u, 0x08CDB7E0u);
    for (u32 offset = 0x8u; offset <= 0x84u; offset += 4u) put(rt, self + offset, 0u);
    rt.memory().store8(self + 0xC4u, 0u);
    for (u32 offset = 0x88u; offset <= 0xC0u; offset += 4u) put(rt, self + offset, 0u);
}
// func_08C5DEB8 with other constants:
void func_08C5DF90(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    put(rt, self + 0x4u, ctx.gpr[5] != 0 ? 1u : 0u);
    put(rt, self + 0x0u, 0x08CDB7E0u);
    for (u32 offset = 0x8u; offset <= 0x84u; offset += 4u) put(rt, self + offset, 0u);
    rt.memory().store8(self + 0xC4u, 0u);
    for (u32 offset = 0x88u; offset <= 0xC0u; offset += 4u) put(rt, self + offset, 0u);
}

// Clears 64 records of six entries, two groups of pairs and one last record.
void func_08AFCC7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const auto clear_entries = [&](u32 first) {
        for (u32 i = 0; i < 6u; ++i) rt.memory().store8(first + i * 0x28u, 0u);
    };
    u32 record = self;
    for (u32 i = 0; i < 64u; ++i, record += 0x1C8u) {
        put(rt, record + 0x0u, 0u);
        clear_entries(record + 0x8u);
        put(rt, record + 0xF8u, 0u);
    }
    rt.memory().store8(self + 0x7330u, 0u);
    u32 group = self + 0x7338u;
    for (u32 i = 0; i < 2u; ++i, group += 0x4C8u) {
        put(rt, group + 0x30u, 0u);
        clear_entries(group + 0x38u);
        put(rt, group + 0x30u + 0xF8u, 0u);
        put(rt, group + 0x1F8u, 0u);
        clear_entries(group + 0x200u);
        put(rt, group + 0x1F8u + 0xF8u, 0u);
    }
    put(rt, self + 0x7CC8u + 0x8u, 0u);
    put(rt, self + 0x7CC8u + 0x4u, 0u);
    put(rt, self + 0x7CC8u, 0u);
    put(rt, self + 0x7CD8u, 0u);
    clear_entries(self + 0x7CE0u);
    put(rt, self + 0x7CD8u + 0xF8u, 0u);
}
// func_08AFCC7C with other constants:
void func_08AFCD58(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const auto clear_entries = [&](u32 first) {
        for (u32 i = 0; i < 6u; ++i) rt.memory().store8(first + i * 0x28u, 0u);
    };
    u32 record = self;
    for (u32 i = 0; i < 64u; ++i, record += 0x1C8u) {
        put(rt, record + 0x0u, 0u);
        clear_entries(record + 0x8u);
        put(rt, record + 0xF8u, 0u);
    }
    rt.memory().store8(self + 0x7330u, 0u);
    u32 group = self + 0x7338u;
    for (u32 i = 0; i < 2u; ++i, group += 0x4C8u) {
        put(rt, group + 0x30u, 0u);
        clear_entries(group + 0x38u);
        put(rt, group + 0x30u + 0xF8u, 0u);
        put(rt, group + 0x1F8u, 0u);
        clear_entries(group + 0x200u);
        put(rt, group + 0x1F8u + 0xF8u, 0u);
    }
    put(rt, self + 0x7CC8u + 0x8u, 0u);
    put(rt, self + 0x7CC8u + 0x4u, 0u);
    put(rt, self + 0x7CC8u, 0u);
    put(rt, self + 0x7CD8u, 0u);
    clear_entries(self + 0x7CE0u);
    put(rt, self + 0x7CD8u + 0xF8u, 0u);
}

// Writes the two sizes of entry a0 in 32-unit blocks to *a1 and *a2; returns 0 or an error code.
void func_08B82940(Runtime &rt, AllegrexContext &ctx) {
    const u32 index = ctx.gpr[4];
    const u32 first = ctx.gpr[5];
    const u32 second = ctx.gpr[6];
    if (index >= 8u) {
        ctx.gpr[2] = 0x80440005u;
        return;
    }
    if (first == 0 || second == 0) {
        ctx.gpr[2] = 0x8044000Au;
        return;
    }
    const u32 entry = 0x08D73CD4u + (index << 6);
    const s32 head = static_cast<s32>(word(rt, entry + 0x8u));
    s32 head_blocks = 0;
    if (head > 0) head_blocks = head < 0x80 ? head / 32 : (head - 1) / 32;
    put(rt, first, static_cast<u32>(head_blocks));
    const s32 tail = static_cast<s32>(word(rt, entry + 0xCu));
    s32 tail_blocks = 0;
    if (tail > 0) tail_blocks = tail < 0x80 ? tail / 32 : (tail - 1) / 32;
    put(rt, second, static_cast<u32>(tail_blocks));
    ctx.gpr[2] = 0u;
}

// Formats a number into a2, inserts a comma every three characters and copies the result back.
void func_08ABE2AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 low = ctx.gpr[4];
    const u32 high = ctx.gpr[5];
    const u32 buffer = ctx.gpr[6];
    const u32 size = ctx.gpr[7];
    GuestFrame frame(ctx, 0x90u);
    call(rt, ctx, 0x08B3767Cu, {buffer, size, 0x08CB467Cu, size, low, high});
    const s32 length = static_cast<s32>(call(rt, ctx, 0x08B35F60u, {buffer}));
    rt.memory().store8(frame.at(0x3Fu), 0u);
    u32 start = 0x3Fu;
    if (length > 0) {
        u32 source = buffer + static_cast<u32>(length - 1);
        u32 position = 0x3Eu;
        u32 next = position;
        s32 copied = 0;
        bool more = false;
        do {
            ++copied;
            const std::uint8_t character = rt.memory().load8(source);
            --source;
            rt.memory().store8(frame.at(0u) + position, character);
            next = position - 1u;
            more = copied < length;
            if (copied % 3 == 0 && more) {
                rt.memory().store8(frame.at(0u) + next, 0x2Cu);
                next = position - 2u;
            }
            position = next;
        } while (more);
        start = next + 1u;
    }
    call(rt, ctx, 0x08B7C830u, {buffer, frame.at(0u) + start, size});
}

// Reads the 3x3 block of a 4x4 matrix that starts at column a2 % 4, row a3 / 4.
void func_08B4EC64(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = ctx.gpr[4];
    const u32 matrix = ctx.gpr[5];
    const s32 column = static_cast<s32>(ctx.gpr[6]) % 4;
    const s32 row = static_cast<s32>(ctx.gpr[7]) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const u32 cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            put(rt, out + y * 0xCu + x * 4u, word(rt, cell));
        }
    }
}

// Writes a 3x3 block into a 4x4 matrix, starting at column a2 % 4, row a3 / 4.
void func_08B4EE3C(Runtime &rt, AllegrexContext &ctx) {
    const u32 matrix = ctx.gpr[4];
    const u32 in = ctx.gpr[5];
    const s32 column = static_cast<s32>(ctx.gpr[6]) % 4;
    const s32 row = static_cast<s32>(ctx.gpr[7]) / 4;
    for (u32 x = 0; x < 3u; ++x) {
        for (u32 y = 0; y < 3u; ++y) {
            const u32 cell = matrix + static_cast<u32>(column) * 4u + x * 4u + ((static_cast<u32>(row) + y) << 4);
            put(rt, cell, word(rt, in + y * 0xCu + x * 4u));
        }
    }
}

// Gets an object through one member-function pointer, asks it for a string through another and assigns it to a1.
void func_08BEBB28(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = ctx.gpr[4];
    const u32 out = ctx.gpr[5];
    const u32 holder = ctx.gpr[6];
    GuestFrame frame(ctx, 0x20u);
    const u32 adjustment = word(rt, self + 0x18u);
    const u32 base = word(rt, holder);
    const u32 pointer = word(rt, self + 0x14u);
    const u32 object = base + static_cast<u32>(static_cast<s32>(adjustment) >> 1);
    u32 method = pointer;
    if ((adjustment & 1u) != 0) method = word(rt, word(rt, object) + pointer);
    const u32 target = call_indirect(rt, ctx, method, {object, pointer, base, adjustment});
    const u32 second_adjustment = word(rt, self + 0x20u);
    const u32 receiver = target + static_cast<u32>(static_cast<s32>(second_adjustment) >> 1);
    u32 getter = 0;
    if ((second_adjustment & 1u) != 0) {
        const u32 slot = word(rt, self + 0x1Cu);
        getter = word(rt, word(rt, receiver) + slot);
    } else {
        getter = word(rt, self + 0x1Cu);
    }
    call_indirect(rt, ctx, getter, {frame.at(4u), receiver});
    call(rt, ctx, 0x08BE90D8u, {frame.at(0u), frame.at(4u)});
    if (out != frame.at(0u)) call(rt, ctx, 0x08A5BAD8u, {out, word(rt, frame.at(0u))});
    call(rt, ctx, 0x08A5B9ECu, {frame.at(0u)});
}

} // namespace shape_batch_42
} // namespace gt::game

#define SHAPE42(address, name, kind) GT_DECOMP(address, gt::game::shape_batch_42::name, gt::ReturnKind::kind)
SHAPE42(0x08AEBA64u, func_08AEBA64, Word);
SHAPE42(0x08AF0FB8u, func_08AF0FB8, Float);
SHAPE42(0x08B50710u, func_08B50710, Void);
SHAPE42(0x08B50B50u, func_08B50B50, Void);
SHAPE42(0x088714BCu, func_088714BC, Void);
SHAPE42(0x08AD79E8u, func_08AD79E8, Void);
SHAPE42(0x08B4B348u, func_08B4B348, Void);
SHAPE42(0x08BAD568u, func_08BAD568, Word);
SHAPE42(0x08858BE0u, func_08858BE0, Void);
SHAPE42(0x08A1BE70u, func_08A1BE70, Void);
SHAPE42(0x08AB8D4Cu, func_08AB8D4C, Void);
SHAPE42(0x08AD75A8u, func_08AD75A8, Void);
SHAPE42(0x08AE1A50u, func_08AE1A50, Word);
SHAPE42(0x08AB7CD4u, func_08AB7CD4, Word);
SHAPE42(0x08AD7730u, func_08AD7730, Void);
SHAPE42(0x08AB7C1Cu, func_08AB7C1C, Word);
SHAPE42(0x08C1A988u, func_08C1A988, Word);
SHAPE42(0x08AEB9A8u, func_08AEB9A8, Void);
SHAPE42(0x08B4B28Cu, func_08B4B28C, Void);
SHAPE42(0x08AD12B4u, func_08AD12B4, Void);
SHAPE42(0x08AD7664u, func_08AD7664, Void);
SHAPE42(0x08B4DDD4u, func_08B4DDD4, Void);
SHAPE42(0x08B4DF34u, func_08B4DF34, Float);
SHAPE42(0x08AE0180u, func_08AE0180, Word);
SHAPE42(0x08AE1FC4u, func_08AE1FC4, Word);
SHAPE42(0x08B826A0u, func_08B826A0, Word);
SHAPE42(0x0895EA94u, func_0895EA94, Word);
SHAPE42(0x08A89C9Cu, func_08A89C9C, Void);
SHAPE42(0x08A6BA54u, func_08A6BA54, Word);
SHAPE42(0x08C5DEB8u, func_08C5DEB8, Void);
SHAPE42(0x08C5DF90u, func_08C5DF90, Void);
SHAPE42(0x08AFCC7Cu, func_08AFCC7C, Void);
SHAPE42(0x08AFCD58u, func_08AFCD58, Void);
SHAPE42(0x08B82940u, func_08B82940, Word);
SHAPE42(0x08ABE2ACu, func_08ABE2AC, Word);
SHAPE42(0x08B4EC64u, func_08B4EC64, Void);
SHAPE42(0x08B4EE3Cu, func_08B4EE3C, Void);
SHAPE42(0x08BEBB28u, func_08BEBB28, Void);
