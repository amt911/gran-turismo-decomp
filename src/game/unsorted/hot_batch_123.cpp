// Hot batch 123: functions of 400-700 instructions the 11-route gate reaches, written by hand from `tools.disasm`;
// role words describe access shapes, none is a game name.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstdint>
#include <optional>

namespace gt::game {
namespace hot_batch_123 {
namespace {

using namespace gt::game::hot;

inline void take(psprecomp::AllegrexContext &ctx, const GuestResult &result) {
    ctx.gpr[2] = result.v0;
    ctx.gpr[3] = result.v1;
    ctx.fpr[0] = result.f0;
}
// A guest call whose results stay in the registers like the original's: v0 / v1 / f0 of the callee are what the next instruction sees.
inline GuestResult call_keep(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    const GuestResult result = call_guest(rt, ctx, address, arguments, float_arguments);
    take(ctx, result);
    return result;
}
// A guest call with the argument registers set like the original sets them before the jal (a0-a3, t0-t3 in order): what the callee does not take stays as the caller had it.
inline std::uint32_t call_set(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, {}).v0;
}
// The same with float arguments in f12-f15 as well.
inline GuestResult call_setf(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t address, std::initializer_list<std::uint32_t> arguments,
                             std::initializer_list<float> float_arguments) {
    unsigned reg = 4u;
    for (const std::uint32_t argument : arguments) {
        if (reg <= 11u) ctx.gpr[reg++] = argument;
    }
    unsigned freg = 12u;
    for (const float argument : float_arguments) {
        if (freg <= 15u) ctx.fpr[freg++] = argument;
    }
    return call_keep(rt, ctx, address, arguments, float_arguments);
}
// A virtual call `object->slot(...)`: `lw v1, 0(object); lw v0, slot(v1); jalr v0`, both registers set like the original sets them.
inline std::uint32_t call_virtual_at(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t object, std::uint32_t slot,
                                     std::initializer_list<std::uint32_t> arguments) {
    ctx.gpr[3] = word(rt, object);
    ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
    return call_set(rt, ctx, ctx.gpr[2], arguments);
}
inline std::uint32_t byte_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load8(address); }
inline std::uint32_t half_u(psprecomp::Runtime &rt, std::uint32_t address) { return rt.memory().load16(address); }
inline void put8(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }
inline void put16(psprecomp::Runtime &rt, std::uint32_t address, std::uint32_t value) { rt.memory().store16(address, static_cast<std::uint16_t>(value)); }
inline std::uint32_t sext8(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int8_t>(value))); }
inline std::uint32_t sext16(std::uint32_t value) { return static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(value))); }
inline std::int32_t signed_of(std::uint32_t value) { return static_cast<std::int32_t>(value); }
// The Allegrex div's quotient: -1 (numerator >= 0) or 1 when dividing by zero, 0x80000000 for 0x80000000 / -1.
inline std::int32_t allegrex_div(std::int32_t numerator, std::int32_t denominator) {
    if (denominator == 0) return numerator >= 0 ? -1 : 1;
    if (numerator == INT32_MIN && denominator == -1) return INT32_MIN;
    return numerator / denominator;
}

// The lock pair several of these wrap their body in: func_08B344E0(lock) before, a tail jump to func_08B3457C(lock) after.
constexpr std::uint32_t kLock = 0x08B344E0u;
constexpr std::uint32_t kUnlock = 0x08B3457Cu;
// The value-object pair of the 0x08A5xxxx library: func_08A5BAD8(dst, src->+0) assigns, func_08A5B9EC(object) destroys.
constexpr std::uint32_t kAssign = 0x08A5BAD8u;
constexpr std::uint32_t kDestroy = 0x08A5B9ECu;

// The end of a function that built a value object in its frame at `temporary`: assigned to `target` (skipped when the
// target is that temporary itself), then the temporary is destroyed.
inline void keep_temporary(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t target, std::uint32_t temporary) {
    if (target != temporary) call_set(rt, ctx, kAssign, {target, word(rt, temporary)});
    call_set(rt, ctx, kDestroy, {temporary});
}

// Releases the shared string whose data pointer sits at `slot` (the libstdc++ copy-on-write layout: the rep 0xC bytes
// before the data, its count at -4): unless it is the empty rep `empty`, func_08B60804(&count, -1) steps the count and
// `release`(rep, frame) frees it when the old count was not positive.
inline void release_string(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx, std::uint32_t slot, std::uint32_t empty,
                           std::uint32_t release, std::uint32_t frame_base) {
    const std::uint32_t text = word(rt, slot);
    const std::uint32_t rep = text - 0xCu;
    ctx.gpr[4] = text - 4u;
    ctx.gpr[5] = 0xFFFFFFFFu;
    if (rep == empty) return;
    if (signed_of(call_set(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) return;
    call_set(rt, ctx, release, {rep, frame_base});
}
} // namespace


// func_089223B8(self, target): one step of the camera shake applied to `target` (func_08B4F3B0 pitch,
// func_08B4F2E4 yaw, both in degrees). The car object (self+8)->0x244 is asked through its virtual slots: for each of
// its count (+0x8C) wheels that touch (+0x9C), the slope (+0xA4, folded around pi/2) and bump (+0xA8, weight 0.7 in mode
// 1, else 0.3) make a roughness sum; with a random draw below 0.5 (the generator func_08B1ED60(0x08CF28A8) /
// func_08B1EFF8) it feeds two random kicks filtered by func_08926A14 at self+0x10 / +0x3C, scaled by the speed (+0x14,
// /120 between 10 and 120). Mode 1 (self+0xC) adds the slip kicks (+0xAC / +0xB0 / +0xB4, filters +0xC0 / +0xEC),
// modes 1 and 2 the engine shake (+0xB8, filters func_08926EA0 at +0x118 / +0x174, weights 0.9 or 0.1), and mode 2
// the body sway: the orientation (+0x24) relative to self+0x1D0, slerped by the step at 0x08CDDD68, drives three pairs
// of filters (self+0x1E0 / +0x264, 0x2C apart, through func_08B67418 of the scaled g-forces) and is stored back.
void func_089223B8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t target = ctx.gpr[5];
    GuestFrame frame(ctx, 0x110u);
    const auto f = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto car = [&] { return word(rt, word(rt, self + 8u) + 0x244u); };
    // `object->slot(...)`: lw v1, 0(object); lw v0, slot(v1); jalr v0
    const auto vcall = [&](std::uint32_t object, std::uint32_t slot, std::initializer_list<std::uint32_t> arguments,
                           std::initializer_list<float> float_arguments) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
        return call_setf(rt, ctx, ctx.gpr[2], arguments, float_arguments);
    };
    // the same with the table in v0 and the function in v1
    const auto vcall2 = [&](std::uint32_t object, std::uint32_t slot, std::initializer_list<std::uint32_t> arguments,
                            std::initializer_list<float> float_arguments) {
        ctx.gpr[2] = word(rt, object);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + slot);
        return call_setf(rt, ctx, ctx.gpr[3], arguments, float_arguments);
    };
    const auto random = [&] {
        const std::uint32_t generator = call_set(rt, ctx, 0x08B1ED60u, {0x08CF28A8u});
        return call_setf(rt, ctx, 0x08B1EFF8u, {generator}, {}).f0;
    };
    const auto copy4 = [&](std::uint32_t to, std::uint32_t from) {
        for (std::uint32_t k = 0u; k < 16u; k += 4u) put(rt, to + k, word(rt, from + k));
    };
    const float weight = word(rt, self + 0xCu) == 1u ? std::bit_cast<float>(0x3F333333u) : std::bit_cast<float>(0x3E99999Au);
    const float quarter_turn = std::bit_cast<float>(0x3FC90FDBu);
    float roughness = 0.0f;
    for (std::uint32_t index = 0u;; ++index) {
        const std::uint32_t count = vcall(car(), 0x8Cu, {car()}, {}).v0;
        ctx.gpr[5] = index;
        if (!(signed_of(index) < signed_of(count))) break;
        if (vcall(car(), 0x9Cu, {car(), index}, {}).v0 == 0u) continue;
        float slope = std::fabs(vcall(car(), 0xA4u, {car(), index}, {}).f0 / quarter_turn);
        if (1.0f < slope) slope = 2.0f - slope;
        slope = slope + roughness;
        const float bump = vcall(car(), 0xA8u, {car(), index}, {}).f0;
        roughness = slope + std::fabs(psp_mul(weight, bump));
    }
    float kick_x = 0.0f;
    float kick_y = 0.0f;
    if (random() < 0.5f) {
        kick_x = psp_mul(psp_mul(roughness, random() - 0.5f), 250.0f);
        kick_y = psp_mul(psp_mul(roughness, random() - 0.5f), 250.0f);
    }
    const float ground_x = call_setf(rt, ctx, 0x08926A14u, {self + 0x10u}, {kick_x}).f0;
    const float ground_y = call_setf(rt, ctx, 0x08926A14u, {self + 0x3Cu}, {kick_y}).f0;
    const float speed = vcall(car(), 0x14u, {car()}, {}).f0;
    float scale = std::bit_cast<float>(0x3DAAAAABu);
    if (!(speed < 10.0f)) scale = 120.0f < speed ? 1.0f : speed / 120.0f;
    const float yaw_ground = psp_mul(psp_mul(ground_y, 8.0f), scale);
    const float pitch_ground = psp_mul(ground_x + ground_x, scale);
    float pitch_slip = 0.0f;
    float yaw_slip = 0.0f;
    if (word(rt, self + 0xCu) == 1u) {
        vcall(car(), 0xACu, {car(), frame.at(0u), frame.at(4u)}, {});
        float ratio = 0.0f;
        if (!(f(frame.at(4u)) == 0.0f)) ratio = f(frame.at(0u)) / f(frame.at(4u));
        vcall(car(), 0xB0u, {car(), frame.at(8u), frame.at(0xCu), frame.at(0x10u), frame.at(0x14u), frame.at(0x18u)}, {});
        const float product = psp_mul(f(frame.at(0xCu)), f(frame.at(0x18u)));
        float slip = 0.0f;
        if (1.0f < vcall(car(), 0xB4u, {car()}, {}).f0) {
            slip = psp_mul(ratio, std::fabs(product / vcall(car(), 0xB4u, {car()}, {}).f0));
        }
        const float first = random();
        const float second = random();
        const float slip_x = psp_mul(slip, first - 0.5f);
        const float slip_y = psp_mul(slip, second - 0.5f);
        pitch_slip = psp_mul(call_setf(rt, ctx, 0x08926A14u, {self + 0xC0u}, {psp_mul(slip_x, 250.0f)}).f0,
                             std::bit_cast<float>(0x3CF5C28Fu));
        yaw_slip = psp_mul(call_setf(rt, ctx, 0x08926A14u, {self + 0xECu}, {psp_mul(slip_y, 250.0f)}).f0,
                           std::bit_cast<float>(0x3DCCCCCDu));
    }
    float pitch_engine = 0.0f;
    float yaw_engine = 0.0f;
    if (word(rt, self + 0xCu) != 0u) {
        float pitch_weight = std::bit_cast<float>(0x3F666666u);
        float yaw_weight = pitch_weight;
        const float engine = vcall(car(), 0xB8u, {car()}, {}).f0;
        if (word(rt, self + 0xCu) != 2u) {
            pitch_weight = 0.1f;
            yaw_weight = 0.1f;
        }
        const float first = random();
        const float second = random();
        const float shake_x = psp_mul(engine, first - 0.5f);
        const float shake_y = psp_mul(engine, second - 0.5f);
        pitch_engine = call_setf(rt, ctx, 0x08926EA0u, {self + 0x118u}, {psp_mul(pitch_weight, shake_x), 1.0f}).f0;
        yaw_engine = call_setf(rt, ctx, 0x08926EA0u, {self + 0x174u}, {psp_mul(yaw_weight, shake_y), 1.0f}).f0;
    }
    float pitch_sway = 0.0f;
    float yaw_sway = 0.0f;
    if (word(rt, self + 0xCu) == 2u) {
        const std::uint32_t object = car();
        const std::uint32_t rest = self + 0x1D0u;
        const std::uint32_t forces = frame.at(0x58u);
        vcall2(object, 0x24u, {forces, object}, {});
        copy4(frame.at(0x38u), forces);
        call_set(rt, ctx, 0x08B4A8D4u, {frame.at(0x38u), frame.at(0x38u), rest});
        copy4(frame.at(0x48u), frame.at(0x38u));
        call_setf(rt, ctx, 0x08B4A6D4u, {frame.at(0x48u)}, {f(0x08CDDD68u)});
        copy4(frame.at(0x78u), frame.at(0x48u));
        for (std::uint32_t axis = 0u; axis < 3u; ++axis) {
            const std::uint32_t force = forces + axis * 4u;
            const std::uint32_t turn = frame.at(0x78u) + axis * 4u;
            const std::uint32_t lean = frame.at(0x68u) + axis * 4u;
            const std::uint32_t twist = frame.at(0x88u) + axis * 4u;
            const float g = f(force) / std::bit_cast<float>(0x411CF5C3u);
            put_float(rt, lean, g);
            const float lean_value = call_setf(rt, ctx, 0x08B67418u, {}, {std::fabs(g) + 1.0f}).f0;
            put_float(rt, lean, lean_value);
            if (f(force) < 0.0f) put_float(rt, lean, -lean_value);
            const float twist_value = call_setf(rt, ctx, 0x08B67418u, {}, {psp_mul(std::fabs(f(turn)), 0.5f) + 1.0f}).f0;
            put_float(rt, twist, twist_value);
            if (f(turn) < 0.0f) put_float(rt, twist, -twist_value);
            const std::uint32_t first_filter = self + 0x1E0u + axis * 0x2Cu;
            const float sway = vcall(first_filter, 0x14u, {first_filter},
                                     {psp_mul(f(lean), std::bit_cast<float>(0x3E32B8C2u))}).f0;
            const std::uint32_t second_filter = self + 0x264u + axis * 0x2Cu;
            const float roll = vcall2(second_filter, 0x14u, {second_filter},
                                      {psp_mul(f(twist), std::bit_cast<float>(0x3CD67750u))}).f0;
            put_float(rt, frame.at(0x1Cu) + axis * 4u, sway + roll);
        }
        pitch_sway = f(frame.at(0x1Cu));
        yaw_sway = f(frame.at(0x20u));
        vcall2(object, 0x24u, {frame.at(0x28u), object}, {});
        put_float(rt, rest, f(frame.at(0x28u)));
        put_float(rt, rest + 0xCu, f(frame.at(0x34u)));
        put_float(rt, rest + 4u, f(frame.at(0x2Cu)));
        put_float(rt, rest + 8u, f(frame.at(0x30u)));
    }
    const float degree = std::bit_cast<float>(0x3C8EFA35u);
    call_setf(rt, ctx, 0x08B4F3B0u, {target}, {psp_mul(pitch_sway + (pitch_engine + (pitch_slip + pitch_ground)), degree)});
    call_setf(rt, ctx, 0x08B4F2E4u, {target}, {psp_mul(yaw_sway + (yaw_engine + (yaw_slip + yaw_ground)), degree)});
}


// func_08C28D70(tree, hint, value) -> iterator: libstdc++'s insert_unique with a position hint for a red-black tree
// (header at tree+4: leftmost +0xC, rightmost +0x10, count +0x14; node key at +0x10) whose keys are script values.
// `less(a, b)` asks the comparator object (tree->0)->0x2C: both values are copied into a two-value argument array
// (func_08A76AA0 / kAssign on the stack), its slot 0xCC called with (result, 2, arguments) and the result's slot 0x30
// read as the answer; the temporaries are destroyed in reverse (kDestroy), and a missing object reports
// func_08A5BB7C(0x08CB15A0). The cases are libstdc++'s: append after the rightmost, insert before the hint or after it
// (func_08B5F174 / func_08B5F100 step the iterator), keep the hint for an equal key, else the plain insert_unique
// func_08C28AC0; nodes are linked by func_08C28918(tree, at, parent, value).
void func_08C28D70(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t tree = ctx.gpr[4];
    const std::uint32_t hint = ctx.gpr[5];
    const std::uint32_t value = ctx.gpr[6];
    GuestFrame frame(ctx, 0x70u);
    const std::uint32_t result = frame.at(0u);
    const std::uint32_t arguments = frame.at(0x1Cu);
    const auto checked = [&](std::uint32_t object) {
        if (object == 0u) call_set(rt, ctx, 0x08A5BB7Cu, {0x08CB15A0u});
    };
    const auto less = [&](std::uint32_t left, std::uint32_t right) {
        const std::uint32_t comparator_owner = word(rt, tree);
        call_set(rt, ctx, 0x08A76AA0u, {result});
        call_set(rt, ctx, 0x08A76AA0u, {arguments});
        call_set(rt, ctx, 0x08A76AA0u, {arguments + 4u});
        if (arguments != left) call_set(rt, ctx, kAssign, {arguments, word(rt, left)});
        if (arguments + 4u != right) call_set(rt, ctx, kAssign, {arguments + 4u, word(rt, right)});
        const std::uint32_t comparator = word(rt, comparator_owner + 0x2Cu);
        checked(comparator);
        ctx.gpr[2] = word(rt, comparator);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 0xCCu);
        call_set(rt, ctx, ctx.gpr[3], {comparator, result, 2u, arguments});
        const std::uint32_t answer_object = word(rt, result);
        checked(answer_object);
        ctx.gpr[3] = word(rt, answer_object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + 0x30u);
        const std::uint32_t answer = call_set(rt, ctx, ctx.gpr[2], {answer_object});
        call_set(rt, ctx, kDestroy, {arguments + 4u});
        call_set(rt, ctx, kDestroy, {arguments});
        call_set(rt, ctx, kDestroy, {result});
        return answer != 0u;
    };
    const auto link = [&](std::uint32_t at, std::uint32_t parent) {
        ctx.gpr[2] = call_set(rt, ctx, 0x08C28918u, {tree, at, parent, value});
    };
    const auto insert_plain = [&] { ctx.gpr[2] = call_set(rt, ctx, 0x08C28AC0u, {tree, value}); };
    if (hint == tree + 4u) {
        if (word(rt, tree + 0x14u) != 0u && less(word(rt, tree + 0x10u) + 0x10u, value)) return link(0u, word(rt, tree + 0x10u));
        return insert_plain();
    }
    if (less(value, hint + 0x10u)) {
        if (word(rt, tree + 0xCu) == hint) return link(hint, hint);
        const std::uint32_t before = call_set(rt, ctx, 0x08B5F174u, {hint, hint});
        if (!less(before + 0x10u, value)) return insert_plain();
        if (word(rt, before + 0xCu) != 0u) return link(hint, hint);
        return link(0u, before);
    }
    if (!less(hint + 0x10u, value)) {
        ctx.gpr[2] = hint;
        return;
    }
    if (word(rt, tree + 0x10u) == hint) return link(0u, hint);
    const std::uint32_t after = call_set(rt, ctx, 0x08B5F100u, {hint});
    if (!less(value, after + 0x10u)) return insert_plain();
    if (word(rt, hint + 0xCu) != 0u) return link(after, after);
    link(0u, hint);
}


// func_0889F3A8(self, source, extended): fills self from the getters of `source` (virtual slots) after
// func_088CDC48: an id pair (+0x54 -> +0x50/+0x54), thirteen floats (+0x58..), two halves (+0xAB4/+0xAB6) and the packed
// flag words +0xAB8 / +0xABC (one getter per bit field), a vector pair (+0x2C into the stack, stored with x negated at
// +0x90..), then up to 4 / 4 / 4 / 4 / 32 / 8 entries whose counts are packed into +0xABC: floats +0xB8 (+0x74) and +0xC8
// (+0x9C), records +0x138 (+0xA8), parts +0x178 / +0x458 copied by func_088A84B0 / func_088CDD7C (+0x40 / +0x44) with
// floats +0x4E8 (+0xA4), 32-byte entries +0x4F0 (+0xF8) and 48-byte blocks +0x8F8 from the sub-object at source+4; a
// byte +0xAC0 (+0x100), +0x8C into +0xA0, +0x110 into +0xA78, and with `extended` the 24-bit +0xAC0 field (+0x108), byte
// +0xAC4 (+0x10C) and the 16-character name +0xAC5 (+0x104 through func_08B7C830).
void func_0889F3A8(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t source = ctx.gpr[5];
    const std::uint32_t extended = ctx.gpr[6] & 0xFFu;
    GuestFrame frame(ctx, 0x70u);
    call_set(rt, ctx, 0x088CDC48u, {});
    // object->slot(arguments), the table left in register `table_register` as the original loads it
    const auto method = [&](std::uint32_t object, std::uint32_t slot, std::initializer_list<std::uint32_t> arguments,
                            unsigned table_register) {
        const std::uint32_t table = word(rt, object);
        ctx.gpr[table_register] = table;
        return call_setf(rt, ctx, word(rt, table + slot), arguments, {});
    };
    const auto get = [&](std::uint32_t slot, unsigned table_register = 3u) { return method(source, slot, {source}, table_register); };
    const auto insert = [&](std::uint32_t address, std::uint32_t value, unsigned position, unsigned size) {
        const std::uint32_t mask = (size == 32u ? 0xFFFFFFFFu : ((1u << size) - 1u)) << position;
        put(rt, address, (word(rt, address) & ~mask) | ((value << position) & mask));
    };
    const auto field = [&](std::uint32_t address, unsigned position, unsigned size) {
        return (word(rt, address) >> position) & ((1u << size) - 1u);
    };
    const auto capped = [](std::uint32_t value, std::int32_t limit) {
        return signed_of(value) < limit ? value : static_cast<std::uint32_t>(limit);
    };
    const GuestResult id = get(0x54u);
    put(rt, self + 0x50u, id.v0);
    put(rt, self + 0x54u, id.v1);
    constexpr std::uint32_t kFloats[][2] = {{0x58u, 0x58u}, {0x5Cu, 0x5Cu}, {0x60u, 0x60u}, {0x64u, 0x64u}, {0x68u, 0x68u},
                                            {0x6Cu, 0x6Cu}, {0x70u, 0x70u}, {0x7Cu, 0x74u}, {0x90u, 0x78u}, {0xE0u, 0x7Cu},
                                            {0xE4u, 0x80u}, {0xE8u, 0x84u}, {0xECu, 0x88u}};
    for (const auto &entry : kFloats) put_float(rt, self + entry[1], get(entry[0]).f0);
    put16(rt, self + 0xAB4u, get(0x80u).v0);
    put16(rt, self + 0xAB6u, get(0x84u).v0);
    const std::uint32_t flags = self + 0xAB8u;
    const std::uint32_t counts = self + 0xABCu;
    insert(flags, get(0x98u).v0, 0u, 10u);
    insert(flags, get(0x94u, 5u).v0, 25u, 1u);
    insert(flags, get(0xB4u, 5u).v0, 10u, 4u);
    insert(flags, get(0xB8u, 5u).v0, 14u, 7u);
    insert(flags, get(0xBCu, 5u).v0, 21u, 4u);
    for (unsigned bit = 26u; bit < 32u; ++bit) insert(flags, get(0xC0u + (bit - 26u) * 4u, 5u).v0, bit, 1u);
    insert(counts, get(0xD8u, 5u).v0, 0u, 1u);
    insert(counts, get(0xDCu, 5u).v0, 1u, 1u);
    insert(counts, get(0xFCu, 5u).v0, 2u, 1u);
    put_float(rt, self + 0x8Cu, get(0xF0u).f0);
    method(source, 0x2Cu, {source, frame.at(0x30u), frame.at(0x3Cu)}, 3u);
    put_float(rt, self + 0x98u, float_at(rt, frame.at(0x3Cu)));
    put_float(rt, self + 0x94u, float_at(rt, frame.at(0x44u)));
    put_float(rt, self + 0x90u, -float_at(rt, frame.at(0x38u)));
    put_float(rt, self + 0x9Cu, float_at(rt, frame.at(0x40u)));
    insert(counts, capped(get(0x78u).v0, 4), 3u, 3u);
    for (std::uint32_t index = 0u; index < field(counts, 3u, 3u); ++index) {
        put_float(rt, self + 0xB8u + index * 4u, method(source, 0x74u, {source, index}, 3u).f0);
    }
    insert(counts, capped(get(0xA0u).v0, 4), 6u, 3u);
    for (std::uint32_t index = 0u; index < field(counts, 6u, 3u); ++index) {
        put_float(rt, self + 0xC8u + index * 4u, method(source, 0x9Cu, {source, index}, 3u).f0);
    }
    insert(counts, capped(get(0xACu).v0, 4), 9u, 4u);
    for (std::uint32_t index = 0u; index < field(counts, 9u, 4u); ++index) {
        method(source, 0xA8u, {source, self + 0x138u + index * 0x10u, index}, 3u);
    }
    insert(counts, capped(get(0x3Cu).v0, 4), 13u, 3u);
    for (std::uint32_t index = 0u; index < field(counts, 13u, 3u); ++index) {
        const std::uint32_t part = method(source, 0x40u, {source, index}, 3u).v0;
        if (part != 0u) call_set(rt, ctx, 0x088A84B0u, {self + 0x178u + index * 0xB8u, part});
        const std::uint32_t shape = method(source, 0x44u, {source, index}, 3u).v0;
        if (shape != 0u) call_set(rt, ctx, 0x088CDD7Cu, {self + 0x458u + index * 0x24u, shape});
        put_float(rt, self + 0x4E8u + index * 4u, method(source, 0xA4u, {source, index}, 3u).f0);
    }
    insert(counts, capped(get(0xF4u).v0, 0x20), 16u, 6u);
    for (std::uint32_t index = 0u; index < field(counts, 16u, 6u); ++index) {
        const std::uint32_t entry = self + 0x4F0u + index * 0x20u;
        put8(rt, entry + 0x24u, method(source, 0xF8u, {source, index, entry + 8u, entry + 0x18u}, 3u).v0);
    }
    const std::uint32_t sub = source + 4u;
    insert(counts, capped(method(sub, 8u, {sub}, 3u).v0, 8), 22u, 4u);
    for (std::uint32_t index = 0u; index < field(counts, 22u, 4u); ++index) {
        const std::uint32_t block = method(sub, 0xCu, {sub, index}, 3u).v0;
        const std::uint32_t to = self + 0x8F8u + index * 0x30u;
        for (std::uint32_t offset = 0u; offset < 0x30u; ++offset) put8(rt, to + offset, byte_u(rt, block + offset));
    }
    put8(rt, self + 0xAC0u, get(0x100u).v0);
    method(source, 0x8Cu, {source, self + 0xA0u}, 2u);
    method(source, 0x110u, {source, self + 0xA78u}, 6u);
    if (extended == 0u) return;
    insert(self + 0xAC0u, get(0x108u).v0, 8u, 24u);
    put8(rt, self + 0xAC4u, get(0x10Cu, 5u).v0);
    const std::uint32_t name = get(0x104u).v0;
    call_set(rt, ctx, 0x08B7C830u, {self + 0xAC5u, name, 0x10u});
}


// func_0889BAB0(self, scene): draws the car model self+4 (`car`; its body car->0x20->8->0x68, model list `list`): only
// when func_08899B38(car->0xB04) allows it and the visibility (car->0xB04 slot 0x48) is positive (func_08899BE4 below
// 0.9). Its transform (self slot 0x10 into the stack), the scene's two light queries func_08AF27C0 and the colours
// (func_08BAC0D0) set up a light object (stack, table 0x08CC23D0, given to the second light's slot 8). The ground plane
// (car->0xB04 slot 0x20) gives the shadow: projected through func_08AF52E4 when in front, drawn flattened with the
// shadow matrices (func_08B56364 .. func_08AFA170 pass 1), then the body pass 2 in the car's colours (func_0889B810).
// The scene's fog (func_08AF2924 / func_0889A19C) picks the final pass; the four wheels' dirty flags are set, and with
// self+8 and a reflection list car->0x68 the environment pass (func_08AF4B4C, blend states func_08B55AAC.., passes 3
// and 4) runs, else pass 0 or 5. The state is restored (func_08AF7DE8, func_08B54FB8(0x71)) and the light released
// (slot 0xC).
void func_0889BAB0(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t self = ctx.gpr[4];
    const std::uint32_t scene = ctx.gpr[5];
    GuestFrame frame(ctx, 0x180u);
    const auto f = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto car = [&] { return word(rt, self + 4u); };
    const auto vcall = [&](std::uint32_t object, std::uint32_t slot, std::initializer_list<std::uint32_t> arguments) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
        return call_setf(rt, ctx, ctx.gpr[2], arguments, {});
    };
    const auto call = [&](std::uint32_t function, std::initializer_list<std::uint32_t> arguments,
                          std::initializer_list<float> float_arguments = {}) {
        return call_setf(rt, ctx, function, arguments, float_arguments);
    };
    if (call(0x08899B38u, {word(rt, car() + 0xB04u)}).v0 == 0u) return;
    const std::uint32_t body_owner = word(rt, car() + 0x20u);
    ctx.gpr[2] = body_owner;
    if (body_owner == 0u) return;
    const std::uint32_t body = word(rt, body_owner + 8u);
    if (body == 0u) return;
    const std::uint32_t list = word(rt, body + 0x68u);
    if (list == 0u) return;
    if (vcall(word(rt, car() + 0xB04u), 0x48u, {word(rt, car() + 0xB04u)}).f0 <= 0.0f) return;
    if (vcall(word(rt, car() + 0xB04u), 0x48u, {word(rt, car() + 0xB04u)}).f0 < 0.9f) call(0x08899BE4u, {});
    const std::uint32_t transform = frame.at(0x28u);
    {
        ctx.gpr[2] = word(rt, self);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 0x10u);
        call_set(rt, ctx, ctx.gpr[3], {self, transform});
    }
    const bool lit = call(0x08AF27C0u, {scene}).v0 != 0u;
    const std::uint32_t light = call(0x08AF27C0u, {scene}).v0;
    put(rt, frame.at(0x130u), 0u);
    const GuestResult tint = vcall(word(rt, car() + 0xB04u), 0x4Cu, {word(rt, car() + 0xB04u)});
    const std::uint32_t colour = frame.at(0x70u);
    const std::uint32_t white = frame.at(0x88u);
    put(rt, frame.at(0x20u), tint.v0);
    put(rt, frame.at(0x120u), tint.v0);
    put(rt, frame.at(0x24u), tint.v1);
    put(rt, frame.at(0x124u), tint.v1);
    put_float(rt, frame.at(0x14u), 0.0f);
    put_float(rt, frame.at(0x1Cu), 0.0f);
    put_float(rt, frame.at(0x18u), 0.0f);
    put_float(rt, frame.at(0x10u), 1.0f);
    call(0x08BAC0D0u, {colour, frame.at(0x1Cu), frame.at(0x18u), frame.at(0x14u), frame.at(0x10u)});
    for (std::uint32_t offset = 0u; offset < 0x10u; offset += 4u) put_float(rt, frame.at(offset), 1.0f);
    call(0x08BAC0D0u, {white, frame.at(0xCu), frame.at(8u), frame.at(4u), frame.at(0u)});
    const float tint_level = f(frame.at(0x20u));
    const std::uint32_t light_object = frame.at(0x40u);
    put_float(rt, frame.at(0x84u), 1.0f);
    put(rt, light_object, 0x08CC23D0u);
    put(rt, light_object + 8u, word(rt, frame.at(0x24u)));
    put(rt, light_object + 0xCu, colour);
    put_float(rt, frame.at(0x80u), 1.0f);
    put(rt, light_object + 4u, word(rt, frame.at(0x20u)));
    if (light != 0u) {
        put(rt, frame.at(0x130u), 1u);
        ctx.gpr[2] = word(rt, light);
        ctx.gpr[3] = word(rt, ctx.gpr[2] + 8u);
        call_set(rt, ctx, ctx.gpr[3], {light, scene, light_object});
    }
    const std::uint32_t projection = frame.at(0x98u);
    put(rt, light_object, 0x08CC23E0u);
    call(0x08B56790u, {1u, projection, 0u, 0u});
    const std::uint32_t plane = frame.at(0x50u);
    vcall(word(rt, car() + 0xB04u), 0x20u, {word(rt, car() + 0xB04u), plane});
    const std::uint32_t point = frame.at(0x34u);
    put_float(rt, point + 8u, f(frame.at(0x30u)));
    put_float(rt, point, f(transform));
    put_float(rt, point + 4u,
              -((psp_mul(f(plane), f(transform)) + psp_mul(f(plane + 8u), f(frame.at(0x30u)))) + f(plane + 0xCu)) /
                  f(plane + 4u));
    const float depth = call(0x08AF52E4u, {plane, point, projection}).f0;
    const std::uint32_t matrix = frame.at(0xD8u);
    if (0.0f < depth && !(f(plane + 4u) == 0.0f)) {
        call(0x08B5894Cu, {}, {psp_mul(-depth, f(0x08CE2FE4u))});
        if (!(tint_level == 0.0f)) {
            call(0x08B569A0u, {});
            call(0x08B56364u, {}, {0.0f, std::bit_cast<float>(0x3C23D70Au), 0.0f});
            const std::uint32_t flat = frame.at(0x60u);
            call(0x08B55140u, {0x65u, 0xDu, flat});
            call(0x08AF5394u, {matrix, flat, plane});
            call(0x08B566BCu, {matrix});
            call(0x08B566BCu, {car() + 0x460u});
            call(0x08B52E00u, {}, {f(colour), f(colour + 4u), f(colour + 8u), f(colour + 0xCu)});
            call(0x08AFA170u, {word(rt, list), 1u, list, 0u});
            call(0x08B56940u, {});
        }
        call(0x08B569A0u, {});
        call(0x08B56364u, {}, {0.0f, std::bit_cast<float>(0x3C23D70Au), 0.0f});
        for (std::uint32_t offset = 0u; offset < 0x40u; offset += 4u) put(rt, matrix + offset, word(rt, 0x08CDD0C0u + offset));
        const float height = f(plane + 4u);
        put_float(rt, frame.at(0x10Cu), -f(plane + 0xCu) / height);
        put_float(rt, frame.at(0xDCu), -f(plane) / height);
        put_float(rt, frame.at(0xFCu), -f(plane + 8u) / height);
        call(0x08B566BCu, {matrix});
        call(0x08B566BCu, {car() + 0x460u});
        const float fade = vcall(word(rt, car() + 0xB04u), 0xECu, {word(rt, car() + 0xB04u)}).f0;
        call(0x08B52E00u, {}, {f(colour), f(colour + 4u), f(colour + 8u), psp_mul(fade, f(colour + 0x14u))});
        call(0x08AFA170u, {word(rt, list), 2u, list, 0u});
        call(0x08B52E00u, {}, {f(white), f(white + 4u), f(white + 8u), f(white + 0xCu)});
        call(0x0889B810u, {car(), 1u});
        call(0x08B52E00u, {}, {1.0f, 1.0f, 1.0f, 1.0f});
        call(0x08B56940u, {});
        call(0x08B5894Cu, {}, {0.0f});
    }
    call(0x08B569A0u, {});
    call(0x08B566BCu, {car() + 0x460u});
    bool foggy = true;
    if (call(0x08AF2924u, {scene}).v0 == 0u) {
        const std::uint32_t target = car();
        const float distance = call(0x08AF2B64u, {scene}).f0;
        foggy = call(0x0889A19Cu, {target, 1u}, {distance}).v0 != 0u;
    }
    call(0x0889B394u, {car(), word(rt, car() + 0xB04u)});
    if (lit) call(0x08B52DDCu, {}, {f(frame.at(0x80u)), f(frame.at(0x80u)), f(frame.at(0x80u)), 1.0f});
    const std::uint32_t wheels = word(rt, car() + 0x58u);
    const std::uint32_t flags = wheels != 0u ? word(rt, wheels + 0x10u) : 0u;
    put8(rt, car() + 0x149u, 1u);
    put8(rt, car() + 0x21Du, 1u);
    put8(rt, car() + 0x2F1u, 1u);
    put8(rt, car() + 0x3C5u, 1u);
    if (byte_u(rt, self + 8u) != 0u && word(rt, car() + 0x68u) != 0u) {
        call(0x08B56A00u, {1u});
        call(0x08B569A0u, {});
        call(0x08AF4B4Cu, {projection}, {0.1f, 100.0f});
        call(0x08B568DCu, {projection});
        call(0x08B56A00u, {0u});
        call(0x08B58960u, {}, {0.0f, std::bit_cast<float>(0x3C23D70Au)});
        call(0x08AFA170u, {word(rt, car() + 0x68u), 0u, list, 0u});
        call(0x08B5A838u, {}, {1.0f, 1.0f, 1.0f, 1.0f});
        constexpr std::uint32_t kStates[][2] = {{3u, 1u}, {4u, 1u}, {5u, 1u}, {6u, 1u}, {0u, 0u}, {8u, 0u}, {9u, 0u}};
        for (const auto &state : kStates) call(0x08B55AACu, {state[0], state[1]});
        const std::uint32_t texture = call(0x08B58E1Cu, {}).v0;
        call(0x08B55AF8u, {0u, texture, 1u, 0x200u});
        call(0x08B55924u, {0u, 0x200u, 0x200u});
        call(0x08B55820u, {}, {std::bit_cast<float>(0x3D72FC95u), std::bit_cast<float>(0xBD651EB8u)});
        for (std::uint32_t pass = 0u; pass < 2u; ++pass) {
            call(0x08B557E0u, {}, {pass == 0u ? std::bit_cast<float>(0x3E9E0000u) : std::bit_cast<float>(0x3F210000u),
                                   std::bit_cast<float>(0x3CE51EB8u)});
            call(0x08AFA170u, {word(rt, car() + 0x68u), pass + 3u, list, 0u});
        }
        if (flags != 0u && (half_u(rt, flags) & 0x40u) != 0u) call(0x0889A3C0u, {car()});
        call(0x08B58960u, {}, {0.0f, 1.0f});
        call(0x08B56A00u, {1u});
        call(0x08B56940u, {});
        call(0x08B56A00u, {0u});
    } else {
        call(0x08AFA170u, {word(rt, list), foggy ? 5u : 0u, list, 0u});
        call(0x0889A3C0u, {car()});
        call(0x08B52E00u, {}, {f(white), f(white + 4u), f(white + 8u), f(white + 0xCu)});
        call(0x0889B810u, {car(), 0u});
    }
    call(0x08B56940u, {});
    if (lit) call(0x08B52DDCu, {}, {1.0f, 1.0f, 1.0f, 1.0f});
    call(0x08AF7DE8u, {0u});
    call(0x08B54FB8u, {0x71u});
    ctx.gpr[2] = word(rt, frame.at(0x130u));
    if (ctx.gpr[2] != 0u) vcall(light, 0xCu, {light, scene});
}


// func_0894DD9C(world): one physics step for the world's cars (count world+8; func_0894CF40(world, i)->8 says the
// slot is live, func_0894CFF8(world, i) gives the car; constants = car+8). Per car: func_08948184, the controller
// world+0x10 (slots 0x1C active, 8 mode, 0xC input, 0x10 / 0x24 / 0x28 assists, 0x30 output) fills a stack input
// record (func_08948AE4 / func_08948B78) that drives the car through func_08952B68, func_08952A5C or func_089525A0 (kind
// 4 and mode 2), with the gear request +0x732 / +0x733 from func_0895DD80 below the controller's speed; then (except
// kind 4) the drive chain func_0894E9C0, func_08946EC0, func_0894A15C, func_0894E738, func_0894F6C8, func_0894B310, and
// func_08954FF8 / func_0893AE44. After the world hooks (+0x20: func_089590A4 / func_08958F20) and func_089596D4 per
// car, the recorder world+0x18 either stores each car's position, velocity, angles and step (slot 0x18 record, slot
// 0x1C commit) and plays them back (angles kept within +-4pi, a held car nudged above its floor), or the positions and
// heading integrate their velocities. Then the aids (func_08954B78 for state+0x52 = 8, func_08957C3C, func_08956930),
// func_08956EF4, the suspension trio (func_0893D188, func_08956DC8, func_0895F3BC), func_0895F7C0(world), and the
// outputs (func_0895EC4C, func_08960D4C, controller slot 0x30 with func_08949AF4, func_08957154).
void func_0894DD9C(psprecomp::Runtime &rt, psprecomp::AllegrexContext &ctx) {
    const std::uint32_t world = ctx.gpr[4];
    GuestFrame frame(ctx, 0x70u);
    const auto f = [&](std::uint32_t address) { return float_at(rt, address); };
    const auto count = [&] { return signed_of(word(rt, world + 8u)); };
    const auto live = [&](std::uint32_t index) { return word(rt, call_set(rt, ctx, 0x0894CF40u, {world, index}) + 8u) != 0u; };
    const auto car_of = [&](std::uint32_t index) { return call_set(rt, ctx, 0x0894CFF8u, {world, index}); };
    const auto vcall = [&](std::uint32_t object, std::uint32_t slot, std::initializer_list<std::uint32_t> arguments) {
        ctx.gpr[3] = word(rt, object);
        ctx.gpr[2] = word(rt, ctx.gpr[3] + slot);
        return call_setf(rt, ctx, ctx.gpr[2], arguments, {});
    };
    const auto each = [&](auto &&body) {
        for (std::uint32_t index = 0u; signed_of(index) < count(); ++index) {
            if (live(index)) body(index);
        }
    };
    const std::uint32_t input = frame.at(0x20u);
    for (std::uint32_t index = 0u; signed_of(index) < count(); ++index) {
        if (!live(index)) continue;
        const std::uint32_t car = car_of(index);
        const std::uint32_t constants = word(rt, car + 8u);
        call_set(rt, ctx, 0x08948184u, {car});
        put8(rt, constants + 0xDu, 0u);
        if (word(rt, world + 0x10u) != 0u && vcall(word(rt, world + 0x10u), 0x1Cu, {word(rt, world + 0x10u), index}).v0 != 0u) {
            put8(rt, constants + 0xDu, 1u);
        }
        call_setf(rt, ctx, 0x08958AD8u, {car}, {f(constants + 0x6C4u)});
        call_set(rt, ctx, 0x08948AE4u, {input});
        for (std::uint32_t offset = 4u; offset < 0x20u; offset += 4u) put(rt, frame.at(offset), 0u);
        put_float(rt, frame.at(0x18u), 1.0f);
        const std::uint32_t drive = word(rt, car + 0x14u);
        put_float(rt, drive + 8u, 1.0f);
        put8(rt, constants + 0xEu, 0u);
        const std::uint32_t controller = word(rt, world + 0x10u);
        const auto gear_request = [&] {
            vcall(word(rt, world + 0x10u), 0x24u, {word(rt, world + 0x10u), index, constants + 0x764u});
            put(rt, frame.at(0u), 0u);
            const float limit = vcall(word(rt, world + 0x10u), 0x28u, {word(rt, world + 0x10u), index, frame.at(0u)}).f0;
            std::uint32_t gear = 0xFFFFFFFFu;
            if (limit < f(constants + 0x6C4u)) gear = sext8(call_setf(rt, ctx, 0x0895DD80u, {car, 1u}, {limit}).v0);
            put8(rt, constants + 0x732u, gear);
            put8(rt, constants + 0x733u, word(rt, frame.at(0u)));
        };
        if (controller == 0u) {
            call_set(rt, ctx, 0x08952B68u, {car, input});
        } else {
            const std::uint32_t mode = vcall(controller, 8u, {controller, index}).v0;
            if (mode == 0u) {
                if (signed_of(sext8(byte_u(rt, constants + 3u))) == 4) {
                    call_set(rt, ctx, 0x089525A0u, {car});
                } else {
                    vcall(word(rt, world + 0x10u), 0xCu, {word(rt, world + 0x10u), index, input});
                    call_set(rt, ctx, 0x08948B78u, {input});
                    vcall(word(rt, world + 0x10u), 0x10u, {word(rt, world + 0x10u), index, frame.at(4u)});
                    gear_request();
                    call_set(rt, ctx, 0x08952B68u, {car, input});
                }
            } else if (mode == 1u) {
                vcall(word(rt, world + 0x10u), 0x10u, {word(rt, world + 0x10u), index, frame.at(4u)});
                const float grip = f(frame.at(0x18u));
                if (sext8(byte_u(rt, constants + 3u)) == 0u) {
                    put8(rt, constants + 0xEu, 1u);
                } else {
                    put_float(rt, drive + 8u, grip);
                    if (grip == 0.0f) put_float(rt, drive + 8u, 1.0f);
                }
                gear_request();
                call_set(rt, ctx, 0x08952A5Cu, {car, frame.at(4u)});
            } else if (mode == 2u) {
                call_set(rt, ctx, 0x089525A0u, {car});
            }
        }
        if (signed_of(sext8(byte_u(rt, word(rt, car + 8u) + 3u))) != 4) {
            for (std::uint32_t function : {0x0894E9C0u, 0x08946EC0u, 0x0894A15Cu, 0x0894E738u, 0x0894F6C8u, 0x0894B310u}) {
                call_set(rt, ctx, function, {car});
            }
        }
        call_set(rt, ctx, 0x08954FF8u, {car});
        call_set(rt, ctx, 0x0893AE44u, {car});
    }
    if (word(rt, world + 0x20u) != 0u) {
        call_set(rt, ctx, 0x089590A4u, {world});
        if (word(rt, world + 0x20u) != 0u) call_set(rt, ctx, 0x08958F20u, {world});
    }
    {
        std::int32_t total = count();
        for (std::uint32_t index = 0u; signed_of(index) < total; ++index) {
            if (!live(index)) continue;
            call_set(rt, ctx, 0x089596D4u, {world, index});
            total = count();
        }
    }
    const std::uint32_t recorder = word(rt, world + 0x18u);
    if (recorder != 0u) {
        for (std::uint32_t index = 0u; signed_of(index) < count(); ++index) {
            if (!live(index)) continue;
            const std::uint32_t car = car_of(index);
            const std::uint32_t constants = word(rt, car + 8u);
            const std::uint32_t record = vcall(word(rt, world + 0x18u), 0x18u, {word(rt, world + 0x18u), index}).v0;
            for (std::uint32_t k = 0u; k < 12u; k += 4u) {
                put_float(rt, record + k, f(constants + 0x10u + k));
                put_float(rt, record + 0xCu + k, f(constants + 0x6CCu + k));
            }
            put_float(rt, record + 0x20u, f(constants + 0x704u));
            put_float(rt, record + 0x1Cu, f(constants + 0x700u));
            put_float(rt, record + 0x18u, f(constants + 0x6FCu));
            put_float(rt, record + 0x2Cu, f(constants + 0x6F8u));
            put_float(rt, record + 0x28u, f(constants + 0x6F4u));
            put_float(rt, record + 0x24u, f(constants + 0x6F0u));
            put(rt, record + 0x30u, word(rt, constants + 0x690u));
            put(rt, record + 0x34u, word(rt, constants + 0x694u));
            put_float(rt, record + 0x38u, call_setf(rt, ctx, 0x0895549Cu, {car}, {}).f0);
        }
        vcall(word(rt, world + 0x18u), 0x1Cu, {word(rt, world + 0x18u)});
        constexpr float kFullTurn = std::bit_cast<float>(0x41490FDBu);
        for (std::uint32_t index = 0u; signed_of(index) < count(); ++index) {
            if (!live(index)) continue;
            const std::uint32_t car = car_of(index);
            const std::uint32_t constants = word(rt, car + 8u);
            const std::uint32_t record = vcall(word(rt, world + 0x18u), 0x18u, {word(rt, world + 0x18u), index}).v0;
            for (std::uint32_t k = 0u; k < 12u; k += 4u) {
                put_float(rt, constants + 0x10u + k, f(record + k));
                put_float(rt, constants + 0x6CCu + k, f(record + 0xCu + k));
            }
            put_float(rt, constants + 0x704u, f(record + 0x20u));
            put_float(rt, constants + 0x6F8u, f(record + 0x2Cu));
            // a0 still points 12 bytes into the record after the copy loop
            if (call_set(rt, ctx, 0x0894CCB8u, {record + 0xCu}) != 0u && call_set(rt, ctx, 0x089557ACu, {car}) != 0u &&
                f(constants + 0x18u) < f(constants + 0x48u)) {
                put(rt, constants + 0x6D4u, 0u);
                put_float(rt, constants + 0x18u, f(constants + 0x48u) + std::bit_cast<float>(0x38D1B718u));
            }
            for (std::uint32_t field : {0x6F8u, 0x6F4u, 0x6F0u}) {
                const float angle = f(constants + field);
                if (kFullTurn < angle) {
                    put_float(rt, constants + field, kFullTurn);
                } else if (angle < -kFullTurn) {
                    put_float(rt, constants + field, -kFullTurn);
                }
            }
        }
    } else {
        each([&](std::uint32_t index) {
            const std::uint32_t car = car_of(index);
            const std::uint32_t constants = word(rt, car + 8u);
            const float dt = call_setf(rt, ctx, 0x0895549Cu, {car}, {}).f0;
            for (std::uint32_t k = 0u; k < 12u; k += 4u) {
                put_float(rt, constants + 0x10u + k, f(constants + 0x10u + k) + psp_mul(dt, f(constants + 0x6CCu + k)));
            }
            put_float(rt, constants + 0x704u, f(constants + 0x704u) + psp_mul(dt, f(constants + 0x6F8u)));
        });
    }
    if (count() > 0) {
        each([&](std::uint32_t index) {
            const std::uint32_t car = car_of(index);
            if (byte_u(rt, word(rt, car + 0xCu) + 0x52u) == 8u) call_set(rt, ctx, 0x08954B78u, {car});
            call_set(rt, ctx, 0x08957C3Cu, {car});
            call_set(rt, ctx, 0x08956930u, {car});
        });
        if (count() > 0) {
            each([&](std::uint32_t index) { call_set(rt, ctx, 0x08956EF4u, {car_of(index)}); });
            if (count() > 0) {
                each([&](std::uint32_t index) {
                    const std::uint32_t car = car_of(index);
                    call_set(rt, ctx, 0x0893D188u, {car});
                    call_set(rt, ctx, 0x08956DC8u, {car});
                    call_set(rt, ctx, 0x0895F3BCu, {car});
                });
            }
        }
    }
    call_set(rt, ctx, 0x0895F7C0u, {world});
    if (count() <= 0) return;
    for (std::uint32_t index = 0u; signed_of(index) < count(); ++index) {
        if (!live(index)) continue;
        const std::uint32_t car = car_of(index);
        call_set(rt, ctx, 0x0895EC4Cu, {car});
        call_set(rt, ctx, 0x08960D4Cu, {car});
        const std::uint32_t controller = word(rt, world + 0x10u);
        if (controller != 0u) {
            const std::uint32_t output = word(rt, word(rt, controller) + 0x30u);
            const std::uint32_t state = call_set(rt, ctx, 0x08949AF4u, {car});
            call_set(rt, ctx, output, {controller, index, state});
        }
        call_set(rt, ctx, 0x08957154u, {car});
    }
    ctx.gpr[2] = 0u;
}


// func_08B708C4(a0:a1 = n, a2:a3 = d) -> v0:v1: unsigned 64-bit remainder, libgcc's umoddi3 shape over the same core as
// func_08B702B4 (the remainder is the normalised remainder shifted back); a zero divisor takes the core's `d0 = 1 / d0`
// step, which the Allegrex divu answers with 0xFFFFFFFF, so n is then reduced modulo 0xFFFFFFFF.
void func_08B708C4(psprecomp::Runtime &, psprecomp::AllegrexContext &ctx) {
    const std::uint64_t n = (std::uint64_t{ctx.gpr[5]} << 32) | ctx.gpr[4];
    const std::uint64_t d = (std::uint64_t{ctx.gpr[7]} << 32) | ctx.gpr[6];
    const std::uint64_t r = n % (d != 0u ? d : 0xFFFFFFFFu);
    ctx.gpr[2] = static_cast<std::uint32_t>(r);
    ctx.gpr[3] = static_cast<std::uint32_t>(r >> 32);
}


} // namespace hot_batch_123
} // namespace gt::game

#define HOT123(address, name, kind) GT_DECOMP(address, gt::game::hot_batch_123::name, gt::ReturnKind::kind)
HOT123(0x089223B8u, func_089223B8, Word);
HOT123(0x08C28D70u, func_08C28D70, Word);
HOT123(0x0889F3A8u, func_0889F3A8, Word);
HOT123(0x0889BAB0u, func_0889BAB0, Word);
HOT123(0x0894DD9Cu, func_0894DD9C, Word);
// HOT123(0x08B708C4u, func_08B708C4, DoubleWord);  // batch 123: compared 0 in the full gate (reached by the probe, but no case of it was comparable)
