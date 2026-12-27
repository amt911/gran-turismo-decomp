// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <bit>
#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (value != value) return 0x7FFFFFFF;
    if (value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

float psp_div(float a, float b) {
    if ((a == 0.0f && b == 0.0f) || (std::isinf(a) && std::isinf(b))) return float_of(0x7FC00000u);
    return a / b;
}

} // namespace

// --- 0x088C5BF0 (a0 = owner, a1 = a "NLDA" track block, a2 = a context for 0x088C5834 / 0x088C58F0, a3 = an optional object with a vtable
// (+8 count, +0xC fetch a point)): for each of the ten mode bytes at 0x08CDD1AC..0x08CDD1B6 it fetches the mode's table (0x088C544C),
// walks its 64-byte entries fixing their positions, spacing and turn angles, and stores the results. v0 = 1 once a mode 6 table was
// handled, else 0 (also 0 for a null or foreign block).
GT_FUNCTION(0x088C5BF0u, func_088C5BF0, Word, (Game &game, u32 owner, u32 source, u32 scene, u32 probe)) {
    Frame frame(game, 0xD0u);
    const float frame_time = float_at(game, owner + 8u);
    if (source == 0u) { return 0u;  }
    if (word(game, source) != 0x4E4C4441u) { return 0u;  }
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    func_088C75C4(game, source, source);
    put(game, owner + 0xCu, word(game, source + 0x14u));
    const float half_time = hot::psp_mul(frame_time, 0.5f);
    put(game, owner + 0x10u, word(game, source + 0x18u));
    u32 result = 0u;
    for (u32 mode_address = 0x08CDD1ACu; mode_address != 0x08CDD1B6u; ++mode_address) {
        const u32 mode = u8_at(game, mode_address);
        const u32 table = func_088C544C(game, owner, mode);
        if (table == 0u) continue;
        const s32 count = static_cast<s32>(word(game, table));
        if (count <= 0) {
            put(game, word(game, owner + 0x10u) + (mode << 2), 0u);
            continue;
        }
        const bool track = ((mode ^ 4u) < 1u);
        float previous_distance = 0.0f;   // f25: the previous entry's e[0x14]
        float previous_x = 0.0f;          // f1
        float previous_z = 0.0f;          // f2
        float spacing = 1000.0f;          // f24
        bool wrapped = false;             // sp5C
        bool descending = false;          // sp60
        for (s32 index = 0; index < count; ++index) {
            const u32 entry = table + (static_cast<u32>(index) << 6) + 0x40u;
            float x = float_at(game, entry + 4u);   // f23
            float z = float_at(game, entry + 8u);   // f22
            put(game, frame.at(0x14u), 0u);
            if (index > 0) {
                const float dx = x - previous_x;
                const float dz = z - previous_z;
                const float distance = func_08B49D7C(game, hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz));
                const float reach = spacing + (hot::psp_mul(distance, std::bit_cast<float>(0x3DCCCCCDu)) + 1.0f);
                put(game, frame.at(0x28u), 0xFFFFFFFFu);
                put(game, frame.at(0x2Cu), 0xFFFFFFFFu);
                float answer = func_088C5834(game, scene, frame.at(0x28u), frame.at(0x18u), x, z, reach);
                s32 whole = trunc_w_s(answer);
                if (word(game, frame.at(0x18u)) != 0u) {
                    answer = func_088C5834(game, scene, frame.at(0x28u), frame.at(0x18u), x, z, reach + 100.0f);
                    whole = trunc_w_s(answer);
                    if (word(game, frame.at(0x18u)) != 0u) whole = trunc_w_s(spacing + 3.0f);
                }
                spacing = static_cast<float>(whole + 2);
            }
            const u32 kind = u8_at(game, entry);
            const u32 stored_a = word(game, entry + 0x38u);   // s2
            const u32 stored_b = word(game, entry + 0x3Cu);   // s3
            if (kind != 0u) put8(game, entry, float_at(game, entry + 0x18u) > 0.0f ? 1u : 2u);
            float ref_z = z;      // f20
            float ref_x = x;      // f21
            if (probe != 0u && track && index >= 3 && !((count - 4) < index)) {
                const u32 total = static_cast<u32>(call_pointer(game, word(game, word(game, probe) + 8u), {probe}).v0);
                if (static_cast<s32>(total) > 0) {
                    float best = 100000.0f;
                    s32 best_index = -1;
                    u32 candidate = 0u;
                    do {
                        const u32 found = call_pointer(game, word(game, word(game, probe) + 0xCu), {probe, candidate, frame.at(0x30u)}).v0;
                        if (found != 0u) {
                            const float rx = float_at(game, frame.at(0x30u)) - x;
                            const float rz = -float_at(game, frame.at(0x38u)) - z;
                            const float d = func_08B49D7C(game, hot::psp_mul(rx, rx) + hot::psp_mul(rz, rz));
                            if (!(5.0f < d)) {
                                if (d < best) { best = d; best_index = static_cast<s32>(candidate); }
                                else if (best_index == -1) { best = d; best_index = static_cast<s32>(candidate); }
                            }
                        }
                        ++candidate;
                    } while (candidate != total);
                    if (best_index != -1) {
                        call_pointer(game, word(game, word(game, probe) + 0xCu), {probe, static_cast<u32>(best_index), frame.at(0x30u)});
                        ref_x = float_at(game, frame.at(0x30u));
                        put_float(game, entry + 4u, ref_x);
                        ref_z = -float_at(game, frame.at(0x38u));
                        put_float(game, entry + 8u, ref_z);
                        put_float(game, frame.at(0x10u), float_at(game, frame.at(0x3Cu)) + kPi);
                        put_float(game, entry + 0x24u, func_0893C54C(game, frame.at(0x10u)));
                    }
                }
            }
            const u32 lane_object = word(game, owner + 4u);
            put_float(game, frame.at(0x38u), ref_x);
            put_float(game, frame.at(0x40u), -ref_z);
            put_float(game, frame.at(0x3Cu), spacing);
            put(game, frame.at(0x30u), stored_a);
            put(game, frame.at(0x34u), stored_b);
            put_float(game, entry + 0x14u, call_slot(game, lane_object, 8u, {lane_object, frame.at(0x30u)}).f0);
            put(game, entry + 0xCu, 0u);
            put(game, entry + 0x1Cu, 0u);
            put(game, entry + 0x20u, 0u);
            put8(game, entry + 0x12u, 0u);
            put8(game, entry + 0x13u, 0u);
            put(game, frame.at(0x0u), stored_a);
            put(game, frame.at(0x4u), stored_b);
            const u32 resolved = func_088C58F0(game, scene, frame.at(0x18u), frame.at(0x1Cu), frame.at(0x20u), frame.at(0x24u), frame.at(0x28u), frame.at(0x14u), float_at(game, entry + 4u), float_at(game, entry + 8u), spacing, float_at(game, entry + 0x24u));
            if (resolved != 0u) {
                spacing = float_at(game, frame.at(0x18u));
                put_float(game, entry + 0xCu, spacing);
                put(game, entry + 0x1Cu, word(game, frame.at(0x1Cu)));
                put(game, entry + 0x20u, word(game, frame.at(0x20u)));
                put8(game, entry + 0x12u, word(game, frame.at(0x24u)) & 0xFFu);
                put8(game, entry + 0x13u, word(game, frame.at(0x28u)) & 0xFFu);
            }
            float distance = float_at(game, entry + 0x14u);
            if (track) {
                if (distance < half_time) {
                    distance = frame_time + distance;
                    wrapped = true;
                    put_float(game, entry + 0x14u, distance);
                } else if (wrapped) {
                    distance = frame_time + distance;
                    put_float(game, entry + 0x14u, distance);
                }
            }
            if (distance <= previous_distance) descending = true;
            previous_x = x;
            previous_z = z;
            previous_distance = distance;
        }
        // Second pass: segment lengths and turn angles between each entry and the next (the last wraps to the first).
        const s32 last = count - 1;
        for (s32 index = 0; index < count;) {
            const u32 entry = table + (static_cast<u32>(index) << 6) + 0x40u;
            const s32 next_index = index < last ? index + 1 : 0;
            ++index;
            const u32 next = table + (static_cast<u32>(next_index) << 6) + 0x40u;
            const float dx = float_at(game, next + 4u) - float_at(game, entry + 4u);
            put8(game, entry + 0x28u, 0u);
            const float dz = float_at(game, next + 8u) - float_at(game, entry + 8u);
            put8(game, entry + 0x29u, 0u);
            put8(game, entry + 0x2Au, 0u);
            put8(game, entry + 0x2Bu, 0u);
            const float length = func_08B49D7C(game, hot::psp_mul(dx, dx) + hot::psp_mul(dz, dz));
            const u32 kind = u8_at(game, entry);
            put_float(game, entry + 0x2Cu, length);
            if (((kind - 1u) & 0xFFu) < 2u) {
                float slope = float_at(game, entry + 0x18u);
                if (slope < 0.0f) slope = -slope;
                float other = float_at(game, next + 0x24u);
                float own = float_at(game, entry + 0x24u);
                float turn;
                if (kind == 1u) {
                    if (other < own) own = own - std::bit_cast<float>(0x40C90FDBu);
                    turn = other - own;
                } else {
                    if (own < other) other = other - std::bit_cast<float>(0x40C90FDBu);
                    turn = other - own;
                }
                if (turn < 0.0f) turn = -turn;
                put_float(game, entry + 0x2Cu, hot::psp_mul(slope, turn));
            }
            const float rise = float_at(game, next + 0xCu) - float_at(game, entry + 0xCu);
            const float arc = float_at(game, entry + 0x2Cu);
            put_float(game, entry + 0x30u, rise);
            if (0.0f < arc) put_float(game, entry + 0x34u, func_08B4A430(game, rise, arc));
        }
        {
            const u32 previous_of_first = static_cast<u32>(last);
            u32 entry = table + 0x40u;
            for (s32 index = 0; index < count; ++index, entry += 0x40u) {
                const u32 before = index > 0 ? static_cast<u32>(index - 1) : previous_of_first;
                const float before_value = float_at(game, table + (before << 6) + 0x74u);
                const float step = float_at(game, entry + 0x34u) - before_value;
                if (step < std::bit_cast<float>(0xBC8EFA35u)) put8(game, entry + 0x28u, 1u);
            }
        }
        if (descending) {
            if (((mode - 1u) < 2u) || mode == 7u) put(game, word(game, owner + 0x10u) + (mode << 2), 0u);
        }
        if (mode == 6u) result = 1u;
    }
    return result;
}

// --- 0x0894E9C0 (a0 = scene object; *(a0 + 8) a table of floats, *(a0 + 0xC) the per-lane arrays): the per-frame update of the four lane items
// (object + 08955300 / 089554A8): a first pass stores the lane timing, a second moves each item towards a target with a speed and
// clamps it, a third (when the byte at 0x08CDE700 is set) integrates a second set of values, then each lane's pose is
// rebuilt (positions through 0x08B498AC, an angle through 0x0893C60C) and the last pass stores a vector length (0x08B49D7C).
// v0 = the last 0x08B49D7C call's result.
GT_FUNCTION(0x0894E9C0u, func_0894E9C0, Void, (Game &game, Ptr<Car> object)) {
    const Ptr<CarState> settings = object->state;
    const Ptr<CarRecord> lanes = object->record;
    constexpr float kPi = std::bit_cast<float>(0x40490FDBu);
    Frame frame(game, 0x70u);
    float lead = 0.0f;                  // f20
    u32 has_lead = 0u;                  // s5
    if (func_08958904(game, object) != 0u) {
        func_08958974(game, object);
        lead = func_08958940(game, object);
        has_lead = 1u;
    }
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Wheel> item = func_08955300(game, object, lane);
        const float value = func_0894E87C(game, lanes, lane, has_lead, settings->f520, lead);
        item->f10 = value;
    }
    func_08950314(game, object);
    if (func_0894E714(game) != 0u) {
        const u32 kTable = 0x08CF2F0Cu;
        const float half = 0.5f;
        for (u32 lane = 0u; lane != 4u; ++lane) {
            const Ptr<Wheel> item = func_08955300(game, object, lane);
            const float speed = func_0895549C(game, object);
            const u32 kind = u8_at(game, 0x08CDE0E8u + item->fE9);
            const bool direct = (kind ^ 1u) < 1u;
            const u32 pair_value = static_cast<u32>(static_cast<s32>(lane) >> 1) << 2;
            const u32 mode = func_0894E714(game);
            float target;
            float position;
            if (mode != 2u) {
                if (direct) {
                    target = 0.0f;
                    position = item->f14;
                } else if (item->f70 == 0.0f) {
                    float lead_value = item->f10;
                    const Ptr<Object_089551B0_result> other = func_089551B0(game, object);
                    lead_value = lead_value - other->f58[lane];
                    const float limit = float_at(game, pair_value + kTable + 8u);
                    position = item->f14;
                    lead_value = hot::psp_mul(lead_value, half);
                    const float negative = -limit;
                    target = position - lead_value;
                    if (target < negative) target = negative;
                    else if (limit < target) target = limit;
                } else if (item->f30 < 0.0f) {
                    put_float(game, frame.at(0xCu), item->f28 - kPi);
                    target = hot::psp_mul(func_0893C60C(game, frame.at(0xCu), address_of(item->f10)), half);
                    position = item->f14;
                } else {
                    position = item->f14;
                    target = hot::psp_mul(item->f28 - item->f10, half);
                }
            } else {
                if (direct) {
                    target = item->f10;
                    position = item->f14;
                } else if (item->f70 == 0.0f) {
                    position = item->f14;
                    target = position;
                } else if (item->f30 < 0.0f) {
                    put_float(game, frame.at(0x8u), half);
                    put_float(game, frame.at(0x0u), half);
                    put_float(game, frame.at(0x4u), item->f28 - kPi);
                    target = func_0893C6A8(game, frame.at(0x8u), frame.at(0x4u), frame.at(0x0u), address_of(item->f10));
                    position = item->f14;
                } else {
                    const float angle = item->f28;
                    const float base = item->f10;
                    position = item->f14;
                    target = hot::psp_mul(angle + base, half);
                }
            }
            float delta = target - position;
            const Ptr<Object_0894E9C0_entry> entry = pair_value + kTable;
            const float rate = item->f18;
            float gain = hot::psp_mul(entry->f10, delta);
            const float damping = hot::psp_mul(entry->f18, rate);
            float limit = entry->f8;
            float scale = 1.0f;
            const u32 style = word(game, kTable + 4u);
            delta = gain - damping;
            if (style != 0u) {
                const float twice = item->f58 + item->f58;
                scale = psp_div(twice, float_at(game, lanes + pair_value + 0x13D8u));
            }
            float acceleration;
            if (style == 2u) {
                delta = hot::psp_mul(delta, scale);
                acceleration = hot::psp_mul(delta, speed);
            } else if (style == 3u) {
                delta = hot::psp_mul(delta, scale);
                limit = hot::psp_mul(limit, scale);
                acceleration = hot::psp_mul(delta, speed);
            } else if (style == 1u) {
                acceleration = hot::psp_mul(delta, speed);
                limit = hot::psp_mul(limit, scale);
            } else {
                acceleration = hot::psp_mul(delta, speed);
            }
            acceleration = rate + acceleration;
            position = position + hot::psp_mul(speed, acceleration);
            item->f18 = acceleration;
            item->f14 = position;
            if (func_0894E714(game) == 2u) {
                const float reference = item->f10;
                const float offset = position - reference;
                if (limit < offset) {
                    item->f14 = limit + reference;
                    item->f18 = 0.0f;
                } else if (offset < -limit) {
                    item->f18 = 0.0f;
                    item->f14 = reference - limit;
                }
            } else if (limit < position) {
                item->f14 = limit;
                item->f18 = 0.0f;
            } else if (position < -limit) {
                item->f14 = -limit;
                item->f18 = 0.0f;
            }
        }
    }
    if (u8_at(game, 0x08CDE700u) != 0u) {
        const u32 kLimits = 0x08CF35F0u;
        for (u32 lane = 0u; lane != 4u; ++lane) {
            const Ptr<Wheel> item = func_08955300(game, object, lane);
            const u32 pair_value = static_cast<u32>(static_cast<s32>(lane) >> 1);
            float f21 = hot::psp_mul(item->f74, lanes->f13F0[pair_value]);
            float f20 = lanes->f13E8[pair_value];
            func_08945ECC(game, object);
            f20 = f20 + func_089468C0(game, 0x08CF3614u, 0.0f);
            float curve = func_089468C0(game, 0x08CF3630u, f20);
            bool settled = false;
            if (0.0f <= f21) {
                f21 = f21 - curve;
                if (f21 < 0.0f) { f21 = 0.0f; settled = true; }
            } else {
                f21 = f21 + curve;
                if (0.0f < f21) { f21 = 0.0f; settled = true; }
            }
            if (!settled && f21 != 0.0f) {
                curve = func_089468C0(game, 0x08CF3644u, f20);
                f21 = hot::psp_mul(f21, curve);
                float bound = float_at(game, kLimits + 4u);
                if (bound < f21) f21 = bound;
                else if (f21 < -bound) f21 = -bound;
                if (pair_value == 1u) f21 = -f21;
            }
            const float step = func_0895549C(game, object);
            float f4 = item->fF0;
            const float spring = float_at(game, kLimits + 8u);
            const float drag = float_at(game, kLimits + 0xCu);
            const float error = f21 - f4;
            float velocity = item->fF4;
            float total = item->f10;
            const float drag_term = hot::psp_mul(drag, velocity);
            const float spring_term = hot::psp_mul(spring, error);
            velocity = velocity + hot::psp_mul(step, spring_term - drag_term);
            const float moved = hot::psp_mul(step, velocity);
            item->fF4 = velocity;
            f4 = f4 + moved;
            total = f4 + total;
            item->fF0 = f4;
            item->f10 = total;
        }
    }
    u32 table = lanes;
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Wheel> source = func_08955300(game, object, lane);
        const Ptr<Object_089554A8_result> pose = func_089554A8(game, object, lane);
        const u32 mode = func_0894E714(game);
        if (mode == 1u) pose->f8 = source->f10 + source->f14;
        else if (mode != 2u) pose->f8 = source->f10;
        else pose->f8 = source->f14;
        func_08B498AC(game, pose, pose + 4u, source->f10);
        func_08B498AC(game, pose + 0xCu, pose + 0x10u, pose->f8);
        pose->f14 = float_at(game, table + 0x30u);
        pose->f18 = float_at(game, table + 0x40u);
        table += 4u;
        source->f24 = 0.0f;
        if (source->f70 != 0.0f) {
            float angle = pose->f8;
            put_float(game, frame.at(0x10u), angle);
            if (source->f30 < 0.0f) put_float(game, frame.at(0x10u), angle + kPi);
            const float wrapped = func_0893C60C(game, frame.at(0x10u), address_of(source->f28));
            put_float(game, frame.at(0x10u), wrapped);
            source->f24 = wrapped;
        }
    }
    for (u32 lane = 0u; lane != 4u; ++lane) {
        const Ptr<Wheel> source = func_08955300(game, object, lane);
        const Ptr<Object_089554A8_result> pose = func_089554A8(game, object, lane);
        const float vx = pose->fC;
        const float vy = pose->f10;
        const float scale = source->f34;
        const float base_x = source->f2C;
        const float base_y = source->f30;
        const float x = hot::psp_mul(vx, scale) + base_x;
        const float y = base_y - hot::psp_mul(scale, vy);
        source->f44 = x;
        const float length = func_08B49D7C(game, hot::psp_mul(x, x) + hot::psp_mul(y, y));
        source->f48 = y;
        source->f40 = length;
    }
}

} // namespace gt::game
