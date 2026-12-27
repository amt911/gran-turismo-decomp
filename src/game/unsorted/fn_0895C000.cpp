// Functions from 0895C000 on, in address order.
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <algorithm>
#include <bit>

namespace gt::game {

using namespace structured;

// ---------------------------------------------------------------------------------------------------
// ---------------------------------------------------------------------------------------------------
// 0x0895C140 (a0 = self): q = self[0xC], r = self[8], P = q + 0x270 (per-side data: bytes at P + 0x14 + i,
// floats at P + 0x1C + 4 * i). When P[0] == 7, 0x08948324(self, 7) runs first. For the sides i = 0, 1
// (a = 2 * i, b = a ^ 1) whose byte P[0x14 + i] - 6 is 0 or 1 and while r[0x6C4] is not below 0x4031C71D:
// g = the float 0x0895B5B0(self, sp) wrote to sp when it answers non-zero, otherwise (while r[0x6C4] is not
// above 0x42480001) g = min(|r[0x520]| * 0x40747645, 1.0f); p = P[0x1C + 4 * i] * g (nothing when p is
// 0.0f); A = 0x08955300(self, a), B = 0x08955300(self, b), m = (A[0x34] + B[0x34]) * 0.5f raised by m / 8
// when r[0x520] > 0 and lowered by m / 8 when r[0x520] < 0; B[0x34] < m gives B[0x9C] += p * 0x3EE00000 and
// A[0x9C] -= p * 0x3F100000, m < B[0x34] gives B[0x9C] -= p * 0x3F100000 and A[0x9C] += p * 0x3EE00000.
// v0 ends as 2 (the loop test's `addiu v0, zero, 2`), the value the compared cases of batch 96 left.
GT_FUNCTION(0x0895C140u, func_0895C140, Void, (Game &game, u32 self)) {
    const u32 q = word(game, self + 0xCu), r = word(game, self + 8u);
    Frame frame(game, 0x40u);
    const u32 block = q + 0x270u;
    if (u8_at(game, block) == 7u) (void)func_08948324(game, self);
    const u32 slot = frame.at(0u);
    for (u32 i = 0u; i != 2u; ++i) {
        const u32 a = 2u * i, b = a ^ 1u;
        if (u8_at(game, block + i + 0x14u) - 6u > 1u) continue;
        put(game, slot, 0u);
        if (float_at(game, r + 0x6C4u) < std::bit_cast<float>(0x4031C71Du)) continue;
        float g;
        if (func_0895B5B0(game, self, slot) != 0u) {
            g = float_at(game, slot);
        } else {
            if (std::bit_cast<float>(0x42480001u) < float_at(game, r + 0x6C4u)) continue;
            g = float_at(game, r + 0x520u);
            put_float(game, slot, g);
            if (g < 0.0f) {
                g = -g;
                put_float(game, slot, g);
            }
            g = hot::psp_mul(float_at(game, slot), std::bit_cast<float>(0x40747645u));
            put_float(game, slot, g);
            if (1.0f < g) {
                g = 1.0f;
                put_float(game, slot, g);
            }
        }
        const float amount = hot::psp_mul(float_at(game, block + 0x1Cu + 4u * i), g);
        if (amount == 0.0f) continue;
        const u32 first = func_08955300(game, self, a);
        const u32 second = func_08955300(game, self, b);
        const float other = float_at(game, second + 0x34u);
        const float side = float_at(game, r + 0x520u);
        float middle = hot::psp_mul(float_at(game, first + 0x34u) + other, 0.5f);
        const float eighth = hot::psp_mul(middle, std::bit_cast<float>(0x3E000000u));
        if (0.0f < side)
            middle = middle + eighth;
        else if (side < 0.0f)
            middle = middle - eighth;
        const float big = hot::psp_mul(amount, std::bit_cast<float>(0x3F100000u));
        const float small = hot::psp_mul(amount, std::bit_cast<float>(0x3EE00000u));
        if (other < middle) {
            put_float(game, second + 0x9Cu, small + float_at(game, second + 0x9Cu));
            put_float(game, first + 0x9Cu, float_at(game, first + 0x9Cu) - big);
        } else if (middle < other) {
            put_float(game, second + 0x9Cu, float_at(game, second + 0x9Cu) - big);
            put_float(game, first + 0x9Cu, small + float_at(game, first + 0x9Cu));
        }
    }
}

// func_0895C394(car): engine torque into the differentials for one step (constants = car+8, state = car+0xC,
// drivetrain = state+0x270 with layout +0, driven axle +2, centre type +3/+4, gear ratios +0x58.., axle inertia
// +0xD8 / +0xDC). It flags the driven (bit 8) and coupled (bit 4) wheels, takes the engine torque (func_0893F088, the
// launch / gearbox models func_0895BD2C .. func_089479EC, the clutch states 1 / 3 and the slip boost against the rev
// difference +0x5E4 / +0x5E8) and integrates the engine speed +0x590 (floored at the idle state+0x23E rpm). The axles'
// reaction torques (wheel +0x9C, the centre ratio +0xA8 / +0xB0) and the layout pick the coupling: open, locked,
// viscous (func_0895B60C), or one of the limited-slip models (func_089448D4, the tables at 0x08CDE0A8.., func_0894A520,
// the yaw state +0x278 / +0x27C) that give a lock torque, 98000 meaning locked. Locked states +0x5FA integrate the
// shared spin +0x5FC / +0x600 (func_0895C0C8 clears reversals); open ones split the torque +0x604 / +0x608 by layout
// and integrate each axle; spins that cross over are merged by inertia. Finally the clutch torque filter +0x5AC / +0x5B0
// follows the drive torque (+0x5A8).
GT_FUNCTION(0x0895C394u, func_0895C394, Void, (Game &game, u32 car)) {
    Frame frame(game, 0x80u);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    const u32 settings = word(game, car + 8u);
    const u32 state = word(game, car + 0xCu);
    const float dt = func_0895549C(game, car);
    const u32 drive = state + 0x270u;
    constexpr float kLocked = std::bit_cast<float>(0x47BF6800u);
    const auto flag_axle = [&](u32 axle, u32 bit) {
        for (u32 index = axle * 2u; index < axle * 2u + 2u; ++index) {
            const u32 wheel = wheel_of(index);
            put8(game, wheel + 0x53u, u8_at(game, wheel + 0x53u) | bit);
        }
    };
    if (u8_at(game, settings + 0x5F9u) != 0u) {
        const u32 driven = u8_at(game, drive + 2u);
        flag_axle(driven, 8u);
        if (u8_at(game, drive + 3u) == 2u) flag_axle(1u - driven, 4u);
    }
    float torque = 0.0f;
    if (func_0893EB40(game, drive) != 0u) {
        const float engine = func_0893F088(game, car);
        if (u8_at(game, settings + 0x5F9u) != 0u) torque = engine;
    } else if (u8_at(game, settings + 0x5F9u) != 0u) {
        float produced;
        if (func_0895BBC4(game, drive) != 0u) {
            produced = func_0895BD2C(game, car);
        } else if (u8_at(game, drive) == 7u) {
            const float boost = func_08947AD8(game, car);
            const float base = func_089491A0(game, car, boost);
            produced = base + func_08947F70(game, car);
        } else if (u8_at(game, drive + 0x12u) == 4u) {  // +0x12, not the layout +0: the bnel's delay slot reloads v1
            const float throttle = f(settings + 0x534u);
            const float base = func_089491A0(game, car, throttle);
            produced = base + func_089479EC(game, static_cast<u32>(static_cast<s32>(static_cast<s16>(u16_at(game, settings + 0x58Eu)))), throttle);
        } else {
            produced = func_089491A0(game, car, f(settings + 0x534u));
        }
        const u32 clutch = u8_at(game, settings + 0x5F9u);
        torque = produced;
        if (clutch != 1u) {
            float load;
            if (clutch == 3u) {
                const u32 box = u8_at(game, drive + 0x11u);
                if (box == 6u) {
                    load = f(settings + 0x534u) == 0.0f ? f(settings + 0x57Cu) : f(settings + 0x580u);
                } else if (box == 8u || box == 9u) {
                    load = f(settings + 0x534u) == 0.0f ? f(settings + 0x57Cu) : 0.0f;
                } else {
                    load = 0.0f;
                }
            } else {
                load = hot::psp_mul(f(settings + 0x57Cu), std::bit_cast<float>(0x3D4CCCCDu));
                if (0.0f < produced) {
                    float gap = f(settings + 0x5E4u) - f(settings + 0x5E8u);
                    if (gap < 0.0f) gap = -gap;
                    const float over = gap - std::bit_cast<float>(0x42517084u);
                    float boost = 0.0f;
                    if (!(over < 0.0f)) boost = over / std::bit_cast<float>(0x44517084u);
                    float factor = boost + 1.0f;
                    if (std::bit_cast<float>(0x3F900000u) <= factor) factor = std::bit_cast<float>(0x3F900000u);
                    load = load + hot::psp_mul(produced, factor);
                }
            }
            if (f(settings + 0x5E4u) < f(settings + 0x5E8u)) load = -load;
            const float rpm = f(settings + 0x590u) + hot::psp_mul(dt, hot::psp_mul(produced - load, f(drive + 0xE4u)));
            put_float(game, settings + 0x590u, rpm);
            const float idle = hot::psp_mul(static_cast<float>(signed_of(u16_at(game, state + 0x23Eu))), std::bit_cast<float>(0x3DD67750u));
            if (rpm < idle) put_float(game, settings + 0x590u, idle);
            torque = load;
        }
    }
    if (u8_at(game, drive) != 7u) put_float(game, settings + 0x5F4u, torque < 0.0f ? -torque : torque);
    u32 gear = u8_at(game, settings + 0x5F8u);
    if (func_0895BBB4(game, drive) != 0u) gear = std::min(gear, 1u);
    const float axle_torque = hot::psp_mul(torque, f(drive + gear * 4u + 0x58u));
    // The axles' reaction pair lives in the guest frame (+0xC front, +0x10 rear) as in the original: the drivetrain's axle byte
    // indexes it unchecked, and a host array would be read outside its bounds for a byte above 1.
    const auto reaction = [&](u32 axle) { return frame.at(0xCu) + axle * 4u; };
    put_float(game, reaction(0u), 0.0f);
    put_float(game, reaction(1u), 0.0f);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 axle = index >> 1;
        const float before = f(reaction(axle));
        put_float(game, reaction(axle), before + f(wheel_of(index) + 0x9Cu));
    }
    if (u8_at(game, drive + 4u) != 0u) {
        const u32 driven = u8_at(game, drive + 2u);
        const u32 other = 1u - driven;
        put_float(game, reaction(other), hot::psp_mul(f(reaction(other)), hot::psp_mul(f(drive + other * 4u + 0xA8u), f(drive + driven * 4u + 0xB0u))));
    }
    const float front = f(reaction(0u));
    const float rear = f(reaction(1u));
    float total = front + rear;
    const u32 layout = u8_at(game, drive);
    float lock = 0.0f;
    float viscous = 0.0f;
    bool coupled = false;
    u32 mode = 0u;
    bool use_lock = false;
    float lock_torque = 0.0f;
    switch (layout) {
    case 0u:
    case 7u: total = rear; break;
    case 1u: total = front; break;
    case 2u: mode = 1u; break;
    case 3u: mode = 2u; break;
    case 10u: {
        put_float(game, frame.at(0u), 0.0f);
        float engage;
        if (func_0895B60C(game, car, frame.at(0u)) != 0u) {
            engage = f(frame.at(0u));
        } else {
            float steer = f(settings + 0x520u);
            const float brake = f(settings + 0x530u);
            const float pedal = f(settings + 0x538u);
            if (steer < 0.0f) steer = -steer;
            float cut = hot::psp_mul(steer, std::bit_cast<float>(0x40747645u));
            if (1.0f < cut) cut = 1.0f;
            put_float(game, frame.at(0u), brake);
            if (brake < pedal) put_float(game, frame.at(0u), pedal);
            engage = f(frame.at(0u)) - cut;
            put_float(game, frame.at(0u), engage);
            if (engage < 0.0f) {
                engage = 0.0f;
                put_float(game, frame.at(0u), 0.0f);
            }
        }
        viscous = hot::psp_mul(f(drive + 0xCu), engage);
        coupled = true;
        if (u8_at(game, settings + 0x5FAu) == 0u) {
            mode = 2u;
        } else {
            float split = front - rear;
            if (split < 0.0f) split = -split;
            if (viscous < split) {
                mode = 2u;
                put8(game, settings + 0x5FAu, 0u);
            } else {
                mode = 3u;
            }
        }
        break;
    }
    case 4u:
    case 5u:
    case 6u:
    case 8u:
    case 9u:
    case 11u: {
        use_lock = true;
        const float ratio = f(drive + 8u);
        float result = kLocked;
        bool to_result = false;
        if (layout == 4u) {
            const float share = func_089448D4(game, car, ratio);  // a1 still holds the switch value
            if (share == 1.0f) {
                to_result = true;
            } else if (!(f(settings + 0x53Cu) <= 0.2f)) {
                result = 0.0f;
            } else if (axle_torque <= 0.0f) {
                result = kLocked;
            } else if (u16_at(game, settings + 0x5F8u) != 0x100u) {
                result = hot::psp_mul(axle_torque, share);
            }
        } else if (layout == 5u) {
            const u32 lsd_state = word(game, car + 0xCu);
            const u32 kind = u8_at(game, lsd_state + 0x271u);
            const u32 model = u8_at(game, 0x08CDE0C8u + kind);
            const u32 lsd = word(game, car + 8u);
            float sense;
            if (model == 1u) {
                sense = f(lsd + 0x6C0u);
            } else if (model == 0u) {
                sense = hot::psp_mul(f(lsd + 0x6B8u), 4.0f);
                sense = sense / func_0894A520(game, car);
            } else if (model == 2u) {
                sense = hot::psp_mul(hot::psp_mul(f(lsd + 0x6C4u), f(lsd + 0x560u)), 4.0f);
                sense = sense / func_0894A520(game, car);
            } else if (model == 3u) {
                sense = hot::psp_mul(hot::psp_mul(f(lsd + 0x6C4u), f(lsd + 0x560u)), 4.0f);
                sense = sense / func_0894A520(game, car);
                sense = hot::psp_mul(f(lsd + 0x6C0u), f(0x08CDE0B0u + kind * 4u)) + hot::psp_mul(sense, f(0x08CDE0A8u + kind * 4u));
            } else {
                sense = 0.0f;
            }
            const bool one_way = hot::psp_mul(sense, f(lsd + 0x520u)) < 0.0f && u8_at(game, 0x08CF2F84u + kind) != 0u;
            if (sense < 0.0f) sense = -sense;
            const float threshold = f(0x08CDE0C0u + kind * 4u);
            float preload = 1.0f;
            if (!(sense <= threshold) && !one_way) {
                const float floor = f(0x08CDE0B8u + kind * 4u);
                if (1.0f <= sense) {
                    preload = floor;
                } else {
                    preload = 1.0f - hot::psp_mul(1.0f - floor, sense - threshold) / (1.0f - threshold);
                }
            }
            float spin = f(lsd + 0x600u) - f(lsd + 0x5FCu);
            if (spin < 0.0f) spin = -spin;
            const float yaw = hot::psp_mul(spin, f(lsd_state + 0x278u));
            float signed_torque = u8_at(game, lsd + 0x5F8u) == 0u ? -axle_torque : axle_torque;
            const float yaw_lock = f(lsd_state + 0x27Cu);
            bool locked = false;
            bool done = false;
            result = hot::psp_mul(preload, yaw);
            if (u8_at(game, 0x08CDE0CCu + kind) != 0u && signed_torque < 0.0f) {
                result = -kLocked;
                to_result = true;
                done = true;
            }
            if (!done && !(yaw_lock == 0.0f)) {
                const float sum = rear + (signed_torque + front);
                if (u16_at(game, lsd + 0x5F8u) == 0x100u || u8_at(game, lsd + 0x5F9u) == 0u) {
                    locked = true;
                } else if (preload == 1.0f) {
                    const u32 clutch = u8_at(game, lsd + 0x5F9u);
                    if (clutch == 2u || 0.75f < f(lsd + 0x538u)) {
                        locked = true;
                    } else if (0.0f < signed_torque) {
                        locked = 0.0f < sum;
                    } else if (signed_torque < 0.0f) {
                        locked = sum < 0.0f;
                    }
                }
                if (locked) {
                    result = kLocked;
                    done = true;
                }
            }
            if (!done) {
                if (1.0f <= result) {
                    if (!(yaw_lock == 0.0f)) {
                        result = kLocked;
                        to_result = true;
                    } else {
                        result = hot::psp_mul(hot::psp_mul(axle_torque, 1.0f), 0.5f);
                    }
                } else if (result == kLocked || result == -kLocked) {
                    to_result = true;
                } else {
                    result = hot::psp_mul(hot::psp_mul(axle_torque, result), 0.5f);
                }
            }
        } else if (layout == 6u) {
            if (!(f(settings + 0x53Cu) <= 0.2f)) {
                result = hot::psp_mul(hot::psp_mul(0.0f, axle_torque), 0.5f);
            } else if (u16_at(game, settings + 0x5F8u) == 0x100u) {
                result = kLocked;
            } else {
                float steer = f(settings + 0x520u);
                if (steer < 0.0f) steer = -steer;
                const float open = 1.0f - hot::psp_mul(steer, ratio);
                if (open < 0.0f) {
                    result = hot::psp_mul(hot::psp_mul(0.0f, axle_torque), 0.5f);
                } else if (!(open < std::bit_cast<float>(0x3F7D70A4u))) {
                    result = kLocked;
                } else if (open == kLocked || open == -kLocked) {
                    result = open;
                } else {
                    result = hot::psp_mul(hot::psp_mul(open, axle_torque), 0.5f);
                }
            }
        } else if (layout == 8u || layout == 9u) {
            result = hot::psp_mul(axle_torque, ratio);
        } else {
            float slip = f(settings + 0x564u) - std::bit_cast<float>(0x3D9374BCu);
            const float scaled = hot::psp_mul(axle_torque, ratio);
            if (slip < 0.0f) slip = 0.0f;
            slip = slip - f(settings + 0x534u);
            float ramp;
            bool use_ramp = true;
            if (slip < 0.0f) {
                ramp = 1.0f;
            } else if (1.0f < slip) {
                const float over = slip - 1.0f;
                const float band = std::bit_cast<float>(0x3E4CCCD0u);
                use_ramp = false;
                result = band <= over ? 0.0f : hot::psp_mul(scaled, (band - over) / band);
            } else {
                ramp = 1.0f - slip;
            }
            if (use_ramp) {
                const float share = ramp / std::bit_cast<float>(0x3E99999Au);
                if (1.0f <= share) {
                    result = kLocked;
                    to_result = true;
                } else {
                    result = hot::psp_mul(axle_torque, hot::psp_mul(ratio, 1.0f - share) + hot::psp_mul(share, 0.5f));
                }
            }
        }
        (void)to_result;
        lock_torque = result;
        break;
    }
    default: break;
    }
    if (use_lock) {
        const u32 driven = u8_at(game, drive + 2u);
        bool locked_state = u8_at(game, settings + 0x5FAu) != 0u;
        bool free_spin = false;
        if (locked_state) {
            if (lock_torque == kLocked) {
                mode = 3u;
                flag_axle(1u - driven, 4u);
                free_spin = true;
            } else if (lock_torque == -kLocked) {
                put8(game, settings + 0x5FAu, 0u);
                locked_state = false;
            } else {
                float slip = (f(reaction(1u - driven)) - f(reaction(driven))) - axle_torque;
                if (slip < 0.0f) slip = -slip;
                const float limit = lock_torque < 0.0f ? -lock_torque : lock_torque;
                if (limit < slip) {
                    put8(game, settings + 0x5FAu, 0u);
                    locked_state = false;
                } else {
                    mode = 3u;
                    flag_axle(1u - driven, 4u);
                    free_spin = true;
                }
            }
        }
        if (!free_spin) {
            float coupling = 0.0f;
            if (!(lock_torque == -kLocked)) {
                if (lock_torque == kLocked) {
                    coupling = f(drive + 0xCu);
                } else {
                    coupling = lock_torque < 0.0f ? -lock_torque : lock_torque;
                }
            }
            if (!(lock_torque == -kLocked) && !(coupling == 0.0f)) {
                mode = 1u;
                flag_axle(1u - u8_at(game, drive + 2u), 4u);
            } else {
                total = f(reaction(u8_at(game, drive + 2u)));
                mode = 0u;
            }
            lock = coupling;
        }
        viscous = 0.0f;
        coupled = false;
    }
    float input = 0.0f;
    if (func_0893EB40(game, drive) == 0u && u8_at(game, settings + 0x5F9u) == 1u) {
        u32 gear_index = u8_at(game, settings + 0x5F8u);
        if (func_0895BBB4(game, drive) != 0u && !(signed_of(gear_index) < 2)) gear_index = 1u;
        input = hot::psp_mul(f(drive + 0x18u), f(drive + gear_index * 4u + 0x58u));
        if (u8_at(game, settings + 0x5F8u) == 0u) input = -input;
        if (func_0895BBC4(game, drive) != 0u) input = hot::psp_mul(input, f(settings + 0x5F0u));
    }
    float spin_gap = 0.0f;
    if (mode == 3u) {
        const float spin = f(settings + 0x5FCu);
        const float inertia = input + (f(drive + 0xD8u) + f(drive + 0xDCu));
        float value = hot::psp_mul(dt, (rear + (axle_torque + front)) / inertia) + spin;
        put_float(game, settings + 0x5FCu, value);
        if (func_0895C0C8(game, car) != 0u) {
            value = f(settings + 0x5FCu);
            if (hot::psp_mul(spin, value) < 0.0f || spin == 0.0f) {
                value = 0.0f;
                put_float(game, settings + 0x5FCu, 0.0f);
            }
        } else {
            value = f(settings + 0x5FCu);
        }
        const float half = hot::psp_mul(axle_torque, 0.5f);
        put_float(game, settings + 0x600u, value);
        put_float(game, settings + 0x608u, half);
        put_float(game, settings + 0x604u, half);
    } else if (mode == 2u) {
        const float inertia = input + (f(drive + 0xD8u) + f(drive + 0xDCu));
        const float mean = hot::psp_mul(f(settings + 0x5FCu) + f(settings + 0x600u), 0.5f);
        float shared = mean + hot::psp_mul(dt, (rear + (axle_torque + front)) / inertia);
        float split_spin;
        if (func_0895C0C8(game, car) != 0u) {
            if (hot::psp_mul(mean, shared) < 0.0f || mean == 0.0f) shared = 0.0f;
        }
        split_spin = f(settings + 0x5FCu) - f(settings + 0x600u);
        float couple;
        if (coupled) {
            couple = 0.0f < split_spin ? viscous : -viscous;
        } else {
            couple = hot::psp_mul(split_spin, f(drive + 8u));
        }
        const float half_split = hot::psp_mul(split_spin, 0.5f);
        float delta = hot::psp_mul(dt, hot::psp_mul((front - rear) - couple, f(drive + 0xE0u))) + half_split;
        const float half = hot::psp_mul(axle_torque, 0.5f);
        if (hot::psp_mul(half_split, delta) < 0.0f) {
            delta = 0.0f;
            put8(game, settings + 0x5FAu, 1u);
        }
        put_float(game, settings + 0x608u, half);
        put_float(game, settings + 0x5FCu, shared + delta);
        put_float(game, settings + 0x600u, shared - delta);
        put_float(game, settings + 0x604u, half);
    } else {
        const u32 inertia_front = frame.at(4u);
        const u32 inertia_rear = frame.at(8u);
        const float d8 = f(drive + 0xD8u);
        const float dc = f(drive + 0xDCu);
        const u32 kind = u8_at(game, drive);  // read again: the calls above may have changed it
        if (kind < 12u) {
            switch (kind) {
            case 1u:
                put(game, inertia_rear, 0u);
                put_float(game, inertia_front, input + d8);
                put_float(game, settings + 0x604u, axle_torque);
                put(game, settings + 0x608u, 0u);
                break;
            case 2u: {
                put_float(game, inertia_front, input + d8);
                put_float(game, inertia_rear, dc);
                const float couple = hot::psp_mul(f(drive + 8u), f(settings + 0x5FCu) - f(settings + 0x600u));
                put_float(game, settings + 0x608u, couple);
                put_float(game, settings + 0x604u, axle_torque - couple);
                break;
            }
            case 0u:
            case 7u:
                put(game, inertia_front, 0u);
                put_float(game, inertia_rear, input + dc);
                put_float(game, settings + 0x608u, axle_torque);
                put(game, settings + 0x604u, 0u);
                break;
            case 4u:
            case 5u:
            case 6u:
            case 8u:
                put_float(game, inertia_front, d8);
                put_float(game, inertia_rear, input + dc);
                if (f(settings + 0x600u) < f(settings + 0x5FCu)) {
                    put_float(game, settings + 0x608u, lock + axle_torque);
                    put_float(game, settings + 0x604u, -lock);
                } else {
                    put_float(game, settings + 0x604u, lock);
                    put_float(game, settings + 0x608u, axle_torque - lock);
                }
                break;
            case 9u:
            case 11u:
                put_float(game, inertia_front, input + d8);
                put_float(game, inertia_rear, dc);
                if (f(settings + 0x600u) < f(settings + 0x5FCu)) {
                    put_float(game, settings + 0x608u, lock);
                    put_float(game, settings + 0x604u, axle_torque - lock);
                } else {
                    put_float(game, settings + 0x604u, lock + axle_torque);
                    put_float(game, settings + 0x608u, -lock);
                }
                break;
            default: break;
            }
        }
        if (mode == 1u) spin_gap = f(settings + 0x5FCu) - f(settings + 0x600u);
        for (u32 axle = 0u; axle < 2u; ++axle) {
            if (u8_at(game, drive + 0x14u + axle) == 0u) continue;
            const u32 spin_address = settings + 0x5FCu + axle * 4u;
            const float inertia = f(frame.at(4u) + axle * 4u);
            const float old = f(spin_address);
            float step = 0.0f;
            if (!(inertia == 0.0f)) {
                step = hot::psp_mul(dt, (f(settings + 0x604u + axle * 4u) + f(reaction(axle))) / inertia);
            }
            put_float(game, spin_address, step + old);
            const u32 first = axle * 2u;
            if (f(wheel_of(first) + 0x90u) == 0.0f && f(wheel_of(first + 1u) + 0x90u) == 0.0f) continue;
            if (hot::psp_mul(old, f(spin_address)) < 0.0f || old == 0.0f) put_float(game, spin_address, 0.0f);
        }
        if (mode == 1u) {
            const float now = f(settings + 0x5FCu) - f(settings + 0x600u);
            const bool crossed = spin_gap <= 0.0f ? (spin_gap < 0.0f && 0.0f <= now) : now <= 0.0f;
            if (crossed) {
                const u32 driven = u8_at(game, drive + 2u);
                const u32 other = 1u - driven;
                const float own = f(drive + driven * 4u + 0xD8u) + hot::psp_mul(f(drive + u8_at(game, settings + 0x5F8u) * 4u + 0x58u), f(drive + 0x18u));
                float far = f(drive + other * 4u + 0xD8u);
                if (u8_at(game, drive + 4u) != 0u) far = hot::psp_mul(far, f(drive + other * 4u + 0xA8u)) / f(drive + driven * 4u + 0xA8u);
                const float merged = (hot::psp_mul(own, f(settings + 0x5FCu + driven * 4u)) + hot::psp_mul(far, f(settings + 0x5FCu + other * 4u))) / (far + own);
                put_float(game, settings + 0x5FCu, merged);
                put_float(game, settings + 0x600u, merged);
                const u32 kind = u8_at(game, drive);
                if (((kind - 4u) & 0xFFu) < 3u || kind == 9u || kind == 10u || kind == 11u) put8(game, settings + 0x5FAu, 1u);
            }
        }
    }
    float drag = 0.0f;
    if (((u8_at(game, settings + 0x5F9u) - 1u) & 0xFFu) < 2u) {
        u32 gear_index = u8_at(game, settings + 0x5F8u);
        float ratio;
        if (func_0895BBC4(game, drive) != 0u) {
            if (func_0895BBB4(game, drive) != 0u) gear_index = std::min(gear_index, 1u);
            ratio = hot::psp_mul(f(drive + gear_index * 4u + 0x58u), f(settings + 0x5F0u));
        } else {
            ratio = f(drive + gear_index * 4u + 0x58u);
        }
        drag = -total / ratio;
        if (hot::psp_mul(drag, f(settings + 0x5A8u)) < 0.0f) drag = 0.0f;
    }
    const float position = f(settings + 0x5ACu);
    float velocity = f(settings + 0x5B0u);
    const float sixtieth = std::bit_cast<float>(0x3C88AB7Cu);
    velocity = velocity + hot::psp_mul(hot::psp_mul(drag - position, 1000.0f) + hot::psp_mul(velocity, -50.0f), sixtieth);
    put_float(game, settings + 0x5B0u, velocity);
    put_float(game, settings + 0x5ACu, position + hot::psp_mul(velocity, sixtieth));
}

// Two passes over the pairs of 0x9C-float records of `self` (slots 0/1, then 2/3): by the mode byte of the pass it moves their +0x9C apart
// or together, then limits, sets from the table or blends their +0x34.
GT_FUNCTION(0x0895D7CCu, func_0895D7CC, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x60u);
    const float half = 0.5f;
    const u32 base = word(game, self + 0xCu) + 0x270u;
    const u32 state = word(game, self + 8u);
    put(game, frame.at(0x1Cu), 0u);
    put(game, frame.at(0x10u), base);
    const float factor = func_0895549C(game, self);
    put(game, frame.at(0x18u), state);
    put(game, frame.at(0x14u), state);
    // Word +0xA8 of the pass, or of the entry that byte +2 of the base selects when byte +4 is set.
    const auto table_value = [&](u32 scale_base, u32 base) {
        float value = float_at(game, scale_base + 0xA8u);
        if (u8_at(game, base + 4u) != 0u) value = float_at(game, base + u8_at(game, base + 2u) * 4u + 0xA8u);
        return value;
    };
    // The index, the base and the two cursors into the state live in the frame and are read back from it after the calls.
    u32 entry_cursor = word(game, frame.at(0x10u));
    u32 scale_base = entry_cursor;
    do {
        const u32 mode = u8_at(game, entry_cursor + 0x14u);
        const u32 slot = word(game, frame.at(0x1Cu)) * 2u;
        const u32 other_slot = slot == 0x7Eu ? slot : slot ^ 1u;
        const u32 first = func_08955300(game, self, slot);
        put(game, frame.at(0x0u), first);
        const u32 second = func_08955300(game, self, other_slot);
        put(game, frame.at(0x4u), second);
        float difference = float_at(game, func_08955300(game, self, slot) + 0x34u);
        difference = difference - float_at(game, func_08955300(game, self, other_slot) + 0x34u);

        bool use_table = mode == 1u;
        bool limit_records = mode == 0u;
        if (mode == 3u || mode == 4u) {
            float amount = float_at(game, word(game, frame.at(0x18u)) + 0x604u);
            float push;
            if (0.0f <= amount) {
                push = psp_mul(amount, float_at(game, scale_base + 0x24u));
            } else {
                amount = -amount;
                push = psp_mul(float_at(game, scale_base + 0x2Cu), amount);
            }
            const float least = float_at(game, scale_base + 0x1Cu);
            if (push < least) push = least;
            if (u8_at(game, word(game, frame.at(0x14u)) + 0x60Cu) != 0u) {
                const float gap = float_at(game, first + 0x9Cu) - float_at(game, second + 0x9Cu);
                const float twice = push + push;
                if (twice < gap || gap < -twice) {
                    put8(game, word(game, frame.at(0x14u)) + 0x60Cu, 0u);
                } else {
                    use_table = true;
                }
            }
            if (!use_table) {
                if (0.0f < difference) {
                    put_float(game, first + 0x9Cu, float_at(game, first + 0x9Cu) - push);
                    put_float(game, second + 0x9Cu, push + float_at(game, second + 0x9Cu));
                } else if (difference < 0.0f) {
                    put_float(game, first + 0x9Cu, push + float_at(game, first + 0x9Cu));
                    put_float(game, second + 0x9Cu, float_at(game, second + 0x9Cu) - push);
                }
            }
        } else if (mode == 5u) {
            float push = psp_mul(difference, difference);
            const float most = float_at(game, scale_base + 0x1Cu);
            if (most < push) push = most;
            push = psp_mul(push, float_at(game, scale_base + 0x24u));
            if (0.0f < difference) {
                put_float(game, first + 0x9Cu, float_at(game, first + 0x9Cu) - push);
                put_float(game, second + 0x9Cu, push + float_at(game, second + 0x9Cu));
            } else if (difference < 0.0f) {
                put_float(game, first + 0x9Cu, push + float_at(game, first + 0x9Cu));
                put_float(game, second + 0x9Cu, float_at(game, second + 0x9Cu) - push);
            }
        }

        if (limit_records) {
            for (u32 pass = 0u; pass < 2u; ++pass) {
                const u32 target = func_08955300(game, self, pass == 0u ? slot : other_slot);
                const u32 record = word(game, frame.at(pass * 4u));
                const float scale = float_at(game, scale_base + 0xD0u);
                float value = float_at(game, record + 0x9Cu);
                const float switch_value = float_at(game, record + 0x90u);
                const float current = float_at(game, target + 0x34u);
                value = psp_mul(value, scale);
                value = psp_mul(factor, value);
                value = value + current;
                if (!(switch_value == 0.0f)) {
                    if (0.0f < current) {
                        if (value < 0.0f) value = 0.0f;
                    } else if (current < 0.0f) {
                        if (0.0f < value) value = 0.0f;
                    } else {
                        value = 0.0f;
                    }
                }
                put_float(game, target + 0x34u, value);
            }
        } else if (use_table) {
            const float entry = table_value(scale_base, word(game, frame.at(0x10u)));
            const u32 one = func_08955300(game, self, slot);
            const u32 two = func_08955300(game, self, other_slot);
            const float result = psp_mul(entry, float_at(game, word(game, frame.at(0x18u)) + 0x5FCu));
            put_float(game, two + 0x34u, result);
            put_float(game, one + 0x34u, result);
        } else {
            const float second_value = float_at(game, second + 0x9Cu);
            float blend = float_at(game, word(game, frame.at(0x0u)) + 0x9Cu);
            const float scale = float_at(game, scale_base + 0xD0u);
            const float half_difference = psp_mul(difference, half);
            blend = blend - second_value;
            blend = psp_mul(blend, scale);
            blend = psp_mul(blend, half);
            blend = psp_mul(factor, blend);
            float offset = blend + half_difference;
            if (psp_mul(difference, offset) < 0.0f) {
                offset = 0.0f;
                if (mode - 3u < 2u) put8(game, word(game, frame.at(0x14u)) + 0x60Cu, 1u);
            }
            const float entry = table_value(scale_base, word(game, frame.at(0x10u)));
            float middle = float_at(game, word(game, frame.at(0x18u)) + 0x5FCu);
            middle = psp_mul(entry, middle);
            const u32 one = func_08955300(game, self, slot);
            const float raised = offset + middle;
            middle = middle - offset;
            put_float(game, one + 0x34u, raised);
            const u32 two = func_08955300(game, self, other_slot);
            put_float(game, two + 0x34u, middle);
        }
        const u32 next_index = word(game, frame.at(0x1Cu)) + 1u;
        const u32 next_words = word(game, frame.at(0x18u)) + 4u;
        ++entry_cursor;
        put(game, frame.at(0x1Cu), next_index);
        const u32 next_flags = word(game, frame.at(0x14u)) + 1u;
        put(game, frame.at(0x18u), next_words);
        put(game, frame.at(0x14u), next_flags);
        scale_base += 4u;
    } while (word(game, frame.at(0x1Cu)) != 2u);
}

GT_FUNCTION(0x0895DC6Cu, func_0895DC6C, Word, (Game &game)) {
    return u8_at(game, 0x08CDE234u);
}

// True when the member's kind byte is in the set 0x7A.
GT_FUNCTION(0x0895DC78u, func_0895DC78, Word, (Game &game, u32 a0)) {
    const u32 member = word(game, a0 + 0x8u);
    const u32 kind = u8_at(game, member + 0x4u);
    const u32 bit = (1u << (kind & 31u)) & 0x7Au;
    return (kind < 7u && bit != 0u) ? 1u : 0u;
}

// func_0895DCAC(this, value): the byte at +0x5F8 of the object at +0x8 (func_0895534C reads it).
GT_FUNCTION(0x0895DCACu, func_0895DCAC, Void, (Game &game, u32 a0, u32 a1)) {
    const u32 object = word(game, a0 + 0x8u);
    put8(game, object + 0x5F8u, static_cast<u8>(a1));
}

// func_0895DD80(this, sport, rpm) -> the gear for the engine speed: 0 when negative, 1 when func_0893EB40 or
// func_0895BBA4 says so; else the first gear (from 1, of the count at +0x10 of +0xC's +0x270) whose shift
// point (func_0895DD1C less 2000 / 500 — 1500 / 0 in sport — x 0.1047 over the ratio +0x80) exceeds rpm,
// the count when none does.
GT_FUNCTION(0x0895DD80u, func_0895DD80, Word, (Game &game, u32 self, u32 a1, float rpm)) {
    const u32 sport = a1 & 0xFFu;
    const u32 box = word(game, self + 12u) + 624u;
    if (rpm < 0.0f) return 0u;
    Frame frame(game, 0x40u);
    if (func_0893EB40(game, box) != 0u) return 1u;
    if (func_0895BBA4(game, box) != 0u) return 1u;
    const u32 count = u8_at(game, box + 16u);
    if (static_cast<s32>(count) < 2) return count;
    for (u32 gear = 1u; static_cast<s32>(gear) < static_cast<s32>(count); ++gear) {
        const u32 margin = gear == 1u ? (sport != 0u ? 1500u : 2000u) : (sport != 0u ? 0u : 500u);
        const u32 point = func_0895DD1C(game, self, gear);
        const float shift = hot::psp_mul(static_cast<float>(static_cast<s32>(point - margin)), std::bit_cast<float>(0x3DD67750u)) /
                            float_at(game, box + 128u + gear * 4u);
        if (rpm < shift) {
            return gear;
        }
    }
    return count;
}

// A menu-cursor step for the object `self` (record at +8, list at +0xC): by the record's state byte either hands over to
// func_0895DEC8 or returns the next item index (-1 for none), arming or counting down the repeat timer at record +0x512.
GT_FUNCTION(0x0895E3F4u, func_0895E3F4, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 record = word(game, self + 8u);
    const u32 wait = u16_at(game, record + 0x50Cu) != 3u ? 1u : 0xCu;
    if (u8_at(game, record + 0xEu) != 0u) {
        frame.close();
        return func_0895DEC8(game, self, 0u);
    }
    const u32 state = u8_at(game, record + 4u);
    if (state >= 7u) return 0xFFFFFFFFu;
    const u32 list = word(game, self + 0xCu);
    if (state == 0u || state == 2u) {
        frame.close();
        return func_0895DEC8(game, self, state == 2u ? 1u : 0u);
    }
    const u32 item = u8_at(game, record + 0x5F8u);
    if (state == 1u) {
        if (s8_at(game, record + 0x510u) != 0) return item != 0u ? 0u : 0xFFFFFFFFu;
        if (item == 0u && 0.0f < float_at(game, record + 0x530u)) {
            const u32 answer = func_0895DD80(game, self, 0u, float_at(game, record + 0x6C4u));
            return answer != 0u ? answer : 1u;
        }
    }
    if (u8_at(game, record + 0x512u) != 0u) {
        const u32 timer = (u8_at(game, record + 0x512u) - 1u) & 0xFFu;
        put8(game, record + 0x512u, timer);
        if (timer == 0u) {
            const bool rearm = state == 1u || state == 5u ? s8_at(game, record + 0x511u) != 0 : u16_at(game, record + 0x510u) != 0u;
            if (rearm) put8(game, record + 0x512u, 1u);
        }
        return 0xFFFFFFFFu;
    }
    if (state != 1u && state != 5u && s8_at(game, record + 0x510u) != 0) {
        if (item == 0u) return 0xFFFFFFFFu;
        put8(game, record + 0x512u, wait);
        return 0u;
    }
    const s32 direction = s8_at(game, record + 0x511u);
    if (direction > 0 && item < u8_at(game, list + 0x280u)) {
        put8(game, record + 0x512u, wait);
        return item + 1u;
    }
    if (direction >= 0) return 0xFFFFFFFFu;
    if (state == 5u ? item == 0u : item < 2u) return 0xFFFFFFFFu;
    put8(game, record + 0x512u, wait);
    return item - 1u;
}

// func_0895E63C(this): the words and bytes of the record cleared.
GT_FUNCTION(0x0895E63Cu, func_0895E63C, Void, (Game &game, u32 self)) {
    put(game, self + 100u, 0u);
    put8(game, self + 104u, 0u);
    for (const u32 offset : {24u, 28u, 32u, 0u, 4u, 8u, 12u, 16u, 20u, 36u, 40u, 44u}) put(game, self + offset, 0u);
    put8(game, self + 105u, 0u);
    for (const u32 offset : {48u, 52u, 56u, 60u, 68u, 72u, 76u, 84u, 80u, 88u, 92u}) put(game, self + offset, 0u);
}

// func_0895EA38(this) -> whether the byte at +0x68 is set.
GT_FUNCTION(0x0895EA38u, func_0895EA38, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x68u) != 0u ? 1u : 0u;
}

GT_FUNCTION(0x0895EA44u, func_0895EA44, Word, (Game &game, u32 a0)) {
    return u8_at(game, a0 + 0x69u) != 0u ? 1u : 0u;
}

// ---- 0x0895EA50: v0 = 0x0895EA38(this) != 0 || 0x0895EA44(this) != 0 (the second call only when the first is 0). ----
GT_FUNCTION(0x0895EA50u, func_0895EA50, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    u32 result = 1u;
    if (func_0895EA38(game, self) == 0u && func_0895EA44(game, self) == 0u) result = 0u;
    return result;
}

// Fills a nine-byte preset for mode 1 or 2, clears it otherwise; true when the mode is not 0.
GT_FUNCTION(0x0895EA94u, func_0895EA94, Word, (Game &game, u32 out, u32 mode)) {
    const auto set = [&](u32 offset, u32 value) { put8(game, out + offset, static_cast<u8>(value)); };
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
    return result;
}

// func_0895EC4C(this): each wheel's (func_08955300) wear +0xA4 moves by dt (func_0895549C) x its rate —
// up from |slip| (+0x34) x the surface factor (+0xD4 + 4 x surface of the course +0xE4 block; x +0x134 on
// surface 4) when sliding (+0xED), down by |slip| x +0x13C + +0x40 x +0x140 otherwise (while positive) —
// kept in [0, 1]; wheels without load (+0x54 == 0) are skipped.
GT_FUNCTION(0x0895EC4Cu, func_0895EC4C, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x30u);
    const float dt = func_0895549C(game, self);
    const u32 surface = u8_at(game, word(game, self + 8u) + 1693u);
    const u32 course = word(game, self) + 228u;
    for (u32 i = 0u; i < 4u; ++i) {
        const u32 wheel = func_08955300(game, self, i);
        if (float_at(game, wheel + 84u) == 0.0f) continue;
        float slip = float_at(game, wheel + 52u);
        if (slip < 0.0f) slip = -slip;
        float rate;
        float wear;
        if (u8_at(game, wheel + 237u) != 0u) {
            float up = hot::psp_mul(slip, float_at(game, course + 212u + u8_at(game, wheel + 233u) * 4u));
            if (surface == 4u) up = hot::psp_mul(up, float_at(game, course + 308u));
            rate = up + 0.0f;
            wear = float_at(game, wheel + 164u);
        } else {
            wear = float_at(game, wheel + 164u);
            rate = 0.0f;
            if (0.0f < wear)
                rate = (0.0f - hot::psp_mul(slip, float_at(game, course + 316u))) - hot::psp_mul(float_at(game, wheel + 64u), float_at(game, course + 320u));
        }
        wear = wear + hot::psp_mul(rate, dt);
        put_float(game, wheel + 164u, wear);
        if (1.0f < wear) put_float(game, wheel + 164u, 1.0f);
        else if (wear < 0.0f) put_float(game, wheel + 164u, 0.0f);
    }
}

// Forwards a0 with a constant table and the counts 4 and 2.
GT_FUNCTION(0x0895F0C8u, func_0895F0C8, Word, (Game &game, u32 a0)) {
    static_cast<void>(game.rt);
    return func_0895EEF8(game, a0, 0x08CDE700u, 0x4u, 0x2u);
}

// func_0895F0C8 with other constants:
GT_FUNCTION(0x0895F0DCu, func_0895F0DC, Word, (Game &game, u32 a0)) {
    static_cast<void>(game.rt);
    return func_0895EEF8(game, a0, 0x08CDE700u, 0x4u, 0x2u);
}

GT_FUNCTION(0x0895F0F0u, func_0895F0F0, Float, (Game &game, u32 self)) {
    return float_at(game, self + 24u);
}

// 0x0895F0F8 (a0 = object): f0 = 0x089468C0(a0 + 0x24) * the float at +0x10; v0 stays the call's answer.
GT_FUNCTION(0x0895F0F8u, func_0895F0F8, Float, (Game &game, u32 self, float f0)) {
    Frame frame(game, 0x10u);
    const float result = func_089468C0(game, self + 0x24u, f0);
    return hot::psp_mul(result, float_at(game, self + 0x10u));
}

// func_08944A7C with other constants:
GT_FUNCTION(0x0895F128u, func_0895F128, Word, (Game &game, u32 initialise, u32 priority)) {
    if (initialise == 1u && priority == 0xFFFFu) return func_0895F0C8(game, 0x08CF35F0u);
    return 0xFFFFu;
}

// Copies the three floats at +0x10/+0x14/+0x18 of word(self + 8) into a1's first three words;
// v0 is that base, f0 the third float and f1 the second, as the last loads leave them.
GT_FUNCTION(0x0895F174u, func_0895F174, Void, (Game &game, u32 a0, u32 a1)) {
    float kept_f0 = 0.0f;
    float kept_f1 = 0.0f;
    const u32 source = word(game, a0 + 8u);
    const float first = float_at(game, source + 0x10u);
    put(game, a1, bits_of(first));
    kept_f1 = float_at(game, source + 0x14u);
    put(game, a1 + 4u, bits_of(kept_f1));
    kept_f0 = float_at(game, source + 0x18u);
    put(game, a1 + 8u, bits_of(kept_f0));
}

// ---- 0x0895F194 ----
// a0 = the object whose word at +8 is the track data, a1 = the segment index, a2 = the out xyz, a3 = a float out:
// samples the 12-byte point records at data + 0x610. With the state byte at +0x67A equal to 20 it copies the record of
// (byte + 0x678 - index, wrapped by 5) and returns (4 - index) * 20 / 80; with index 0 it runs 0x0895F174(a0, out) and
// returns 1; past index 4 it interpolates the records of (byte + 0x678 - index + 2, wrapped by 7) and (byte + 0x679) by
// state / 20 and returns 0; otherwise it copies the record of (byte + 0x678 - index + 1, wrapped by 6) and returns
// ((4 - index) * 20 + state) / 80. The float out is state / 60 (1/3 in the copy paths). v0 is never set: the result is
// in f0.
GT_FUNCTION(0x0895F194u, func_0895F194, Float, (Game &game, u32 object, u32 index, u32 out, u32 out_float)) {
    Frame frame(game, 0x10u);
    const u32 data = word(game, object + 8u);
    const u32 state = u8_at(game, data + 0x67Au);
    const auto record = [&](u32 slot) { return data + 0x610u + slot * 12u; };
    float result;
    if (state == 0x14u) {
        u32 slot = u8_at(game, data + 0x678u) - index;
        if (static_cast<s32>(slot) < 0) slot += 5u;
        const u32 base = record(slot);
        put_float(game, out, float_at(game, base + 8u));
        put_float(game, out + 4u, float_at(game, base + 0xCu));
        put_float(game, out + 8u, float_at(game, base + 0x10u));
        put_float(game, out_float, std::bit_cast<float>(0x3EAAAAABu));
        result = static_cast<float>(static_cast<s32>((4u - index) * 20u)) / 80.0f;
    } else if (index == 0u) {
        func_0895F174(game, object, out);
        const u32 fresh = u8_at(game, data + 0x67Au);
        put_float(game, out_float, static_cast<float>(static_cast<s32>(0x14u - fresh)) / 60.0f);
        result = 1.0f;
    } else if (static_cast<s32>(index) >= 5) {  // `slti`: a huge index takes the last branch
        const u32 offset = u8_at(game, data + 0x678u) - index;
        u32 slot = offset + 2u;
        if (static_cast<s32>(slot) < 0) slot = offset + 7u;
        const u32 first = record(slot);
        const u32 second = record(u8_at(game, data + 0x679u));
        const float ratio = static_cast<float>(static_cast<s32>(state)) / 20.0f;
        put_float(game, out, float_at(game, first + 8u) +
                              hot::psp_mul(ratio, float_at(game, second + 8u) - float_at(game, first + 8u)));
        put_float(game, out + 4u, float_at(game, first + 0xCu) +
                                    hot::psp_mul(ratio, float_at(game, second + 0xCu) - float_at(game, first + 0xCu)));
        put_float(game, out + 8u, float_at(game, first + 0x10u) +
                                    hot::psp_mul(ratio, float_at(game, second + 0x10u) - float_at(game, first + 0x10u)));
        put_float(game, out_float, static_cast<float>(static_cast<s32>(u8_at(game, data + 0x67Au))) / 60.0f);
        result = 0.0f;
    } else {
        const u32 offset = u8_at(game, data + 0x678u) - index;
        u32 slot = offset + 1u;
        if (static_cast<s32>(slot) < 0) slot = offset + 6u;
        const u32 base = record(slot);
        put_float(game, out, float_at(game, base + 8u));
        put_float(game, out + 4u, float_at(game, base + 0xCu));
        put_float(game, out + 8u, float_at(game, base + 0x10u));
        put_float(game, out_float, std::bit_cast<float>(0x3EAAAAABu));
        result = static_cast<float>(static_cast<s32>((4u - index) * 20u + state)) / 80.0f;
    }
    return result;
}

// func_0895F3BC(this): counts this->ptr8's byte at +0x67A down; at 0 it restarts it at 20, steps
// the index at +0x679 (0..4, wrapping), keeps the previous index at +0x678 and applies that entry
// (12-byte entries at +0x618) with func_0895F174.
GT_FUNCTION(0x0895F3BCu, func_0895F3BC, Void, (Game &game, u32 a0)) {
    const u32 q = word(game, a0 + 0x8u);
    const u32 countdown = (u8_at(game, q + 0x67Au) - 1u) & 0xFFu;
    put8(game, q + 0x67Au, static_cast<u8>(countdown));
    if (countdown != 0u) return;
    const u32 index = u8_at(game, q + 0x679u);
    put8(game, q + 0x67Au, 0x14u);
    const u32 entry = index * 12u + q + 0x618u;
    const u32 next = (index + 1u) & 0xFFu;
    put8(game, q + 0x679u, static_cast<u8>(next));
    if (next >= 5u) put8(game, q + 0x679u, 0u);
    put8(game, q + 0x678u, static_cast<u8>(index));
    func_0895F174(game, a0, entry);
}

// func_0895F41C(this): resets the car's (+0x8) position history — 4 entries back (+0x678), length 20
// (+0x67A), cursor +0x679 — five 12-byte points (+0x618 + 12 x index) stepped back from the current
// position (func_0895F174) by a third of the velocity (+0x6CC..+0x6D4) each.
GT_FUNCTION(0x0895F41Cu, func_0895F41C, Void, (Game &game, u32 self)) {
    const u32 car = word(game, self + 8u);
    constexpr float kThird = std::bit_cast<float>(0x3EAAAAABu);
    put8(game, car + 1656u, 4u);
    put8(game, car + 1658u, 20u);
    put8(game, car + 1657u, 0u);
    Frame frame(game, 0x20u);
    (void)func_0895F174(game, self, frame.at(0u));
    for (u32 i = 0u; i < 5u; ++i) {
        const u32 slot = car + 1552u + (u8_at(game, car + 1656u) - i) * 12u + 8u;
        for (u32 k = 0u; k < 3u; ++k) put(game, slot + k * 4u, word(game, frame.at(k * 4u)));
        for (u32 k = 0u; k < 3u; ++k)
            put_float(game, frame.at(k * 4u), float_at(game, frame.at(k * 4u)) - hot::psp_mul(float_at(game, car + 1740u + k * 4u), kThird));
    }
}

// ---------------------------------------------------------------------------------------------------------------------------
// 0x0895F4EC (a0 = body, a1 = track object): impact accumulation along the track's 4 or 5 segments. 0x0895F174 copies the
// body's position into sp+0x10 and 0x0895F194(body, i, sp+4, sp) samples segment i into sp+4/+8/+0xC, its scalar into sp+0
// and returns that sample's own scalar. For each segment the step length is compared with the previous scalar, the
// segment's position is projected on the step (sp+0x10..+0x18, parameter t in [0, 1.1]), the impact scaled by
// t*(current-base) must stay positive, and the cross product's norm against the step feeds a falloff
// 1.1 - 0.6*(1-impact)^2 clamped to 1, scaled by the reach (half the sums of both +8 fields), then 1.2 - 1.2*x^2 clamped
// to 1, and added to float(word(body+8)+0x67C). Ends the first time it applies; v0 = 1 while looping, else the body word.
GT_FUNCTION(0x0895F4ECu, func_0895F4EC, Void, (Game &game, u32 body, u32 track)) {
    Frame frame(game, 0x70u);
    const u32 body_parts = word(game, body + 0xCu);
    const u32 track_parts = word(game, track + 0xCu);
    const float reach = hot::psp_mul(float_at(game, body_parts + 8u) + float_at(game, track_parts + 8u), 0.5f);
    func_0895F174(game, body, frame.at(0x10u));
    const s32 segments = static_cast<s32>(func_0895F158(game, track));
    float base = func_0895F194(game, track, 0u, frame.at(4u), frame.at(0u));
    if (segments <= 0) return;
    for (u32 index = 1u;; ++index) {
        const float old_x = float_at(game, frame.at(4u));
        const float old_y = float_at(game, frame.at(8u));
        const float old_z = float_at(game, frame.at(0xCu));
        float old_scale = float_at(game, frame.at(0u));
        const float current = func_0895F194(game, track, index, frame.at(4u), frame.at(0u));
        const float dx = float_at(game, frame.at(4u)) - old_x;
        const float dy = float_at(game, frame.at(8u)) - old_y;
        const float dz = float_at(game, frame.at(0xCu)) - old_z;
        const float length = func_08B49D7C(game, hot::psp_mul(dx, dx) + hot::psp_mul(dy, dy) + hot::psp_mul(dz, dz));
        if (index != 1u) old_scale = float_at(game, frame.at(0u));
        const float ratio = length / old_scale;
        if (!(ratio < float_of(0x4131C71Du))) {
            const float ex = float_at(game, frame.at(0x10u)) - old_x;
            const float ey = float_at(game, frame.at(0x14u)) - old_y;
            const float ez = float_at(game, frame.at(0x18u)) - old_z;
            const float dot = hot::psp_mul(dx, ex) + hot::psp_mul(dy, ey) + hot::psp_mul(dz, ez);
            const float t = dot / hot::psp_mul(length, length);
            if (!(t < 0.0f) && !(float_of(0x3F8CCCCDu) < t)) {
                const float impact = base + hot::psp_mul(t, current - base);
                if (!(impact <= 0.0f)) {
                    const float c0 = hot::psp_mul(dy, ez) - hot::psp_mul(dz, ey);
                    const float c1 = hot::psp_mul(dz, ex) - hot::psp_mul(dx, ez);
                    const float c2 = hot::psp_mul(dx, ey) - hot::psp_mul(dy, ex);
                    const float cross = func_08B49D7C(game, hot::psp_mul(c0, c0) + hot::psp_mul(c1, c1) + hot::psp_mul(c2, c2));
                    const float side = cross / length;
                    const float one = 1.0f;
                    const float rest = one - impact;
                    float falloff = hot::psp_mul(hot::psp_mul(rest, rest), float_of(0xBF19999Au)) + float_of(0x3F8CCCCDu);
                    if (one < falloff) falloff = one;
                    const float scaled = hot::psp_mul(reach, falloff);
                    if (!(scaled < side)) {
                        const float amount = side / scaled;
                        float curve = hot::psp_mul(hot::psp_mul(amount, amount), float_of(0xBF99999Au)) + float_of(0x3F99999Au);
                        if (one < curve) curve = one;
                        const u32 entity = word(game, body + 8u);
                        const float total = hot::psp_mul(curve, falloff) + float_at(game, entity + 0x67Cu);
                        put_float(game, entity + 0x67Cu, total);
                        return;
                    }
                }
            }
        }
        if (segments == static_cast<s32>(index)) break;
        base = current;
    }
}

// Zeroes the weight (float at +0x67C of its block) of every present entry of `group`. When func_0894D040 allows it, calls func_0895F4EC
// for the near pairs of present entries (at most 200.0f apart), then clamps every present entry's weight down to 1.0f.
GT_FUNCTION(0x0895F7C0u, func_0895F7C0, Word, (Game &game, u32 group)) {
    Frame frame(game, 0x40u);
    const s32 count = s32_at(game, group + 8u);
    if (count > 0) {
        u32 index = 0u;
        do {
            const u32 present = word(game, func_0894CF40(game, group, index) + 8u);
            const u32 current = index++;
            if (present != 0u) put(game, func_0894CFB8(game, group, current) + 0x67Cu, 0u);
        } while (index != static_cast<u32>(count));
    }
    const u32 enabled = func_0894D040(game, group);
    if (enabled == 0u) return enabled;
    if (count <= 0) return enabled;
    for (s32 outer = 0; outer < count; ++outer) {
        if (word(game, func_0894CF40(game, group, static_cast<u32>(outer)) + 8u) == 0u) continue;
        const u32 first = func_0894CFF8(game, group, static_cast<u32>(outer));
        for (s32 inner = outer + 1; inner < count; ++inner) {
            if (word(game, func_0894CF40(game, group, static_cast<u32>(inner)) + 8u) == 0u) continue;
            const u32 second = func_0894CFF8(game, group, static_cast<u32>(inner));
            const u32 first_body = word(game, first + 8u);
            const u32 second_body = word(game, second + 8u);
            if (func_08955774(game, first) != 0u) continue;
            if (func_08955774(game, second) != 0u) continue;
            if ((u8_at(game, first_body + 0xCu) & 0x10u) != (u8_at(game, second_body + 0xCu) & 0x10u)) continue;
            float delta[3];
            for (u32 axis = 0u; axis < 3u; ++axis) {
                delta[axis] = float_at(game, second_body + 0x10u + 4u * axis) - float_at(game, first_body + 0x10u + 4u * axis);
            }
            const float squared = (psp_mul(delta[0], delta[0]) + psp_mul(delta[1], delta[1])) + psp_mul(delta[2], delta[2]);
            const float distance = func_08B49D7C(game, squared);
            if (200.0f < distance) continue;
            if (s8_at(game, word(game, first + 8u) + 3u) != 4) func_0895F4EC(game, first, second);
            if (s8_at(game, word(game, second + 8u) + 3u) != 4) func_0895F4EC(game, second, first);
        }
    }
    u32 index = 0u;
    u32 left = 0u;
    do {
        left = func_0894CF40(game, group, index);
        const u32 present = word(game, left + 8u);
        const u32 current = index++;
        if (present != 0u) {
            left = func_0894CFB8(game, group, current);
            if (1.0f < float_at(game, left + 0x67Cu)) put_float(game, left + 0x67Cu, 1.0f);
        }
    } while (index != static_cast<u32>(count));
    return left;
}

// func_0895FE28(this): func_0894419C(this); a non-null this also func_0895FE5C(this); then a tail call of func_0894F438(this).
// Branches the routes do not take (checked against the asm by hand, reading the branch targets): a null this (the second call is skipped; a0 = this still goes to the tail call from the delay slot; the routes always pass a set this).
GT_FUNCTION(0x0895FE28u, func_0895FE28, Void, (Game &game, u32 self)) {
    {
        Frame frame(game, 0x10u);
        func_0894419C(game);
        if (self != 0u) func_0895FE5C(game, self);
    }
    func_0894F438(game);
}

// func_0895FFBC(car, aids, active): the per-wheel drive / brake factors +0x84 (course = car->0, constants = car+8,
// state = car+0xC). When func_08944588(car) is clear each factor only takes func_08944768(car, axle, 1.0) (capped at 1).
// Otherwise (unless func_089557BC(car)) each wheel starts from its tyre's +0x168 (func_0894268C), blended toward the
// course grip (+0x3B4 / +0x3B8, through func_08946B38 / func_089446C0) for tyres with +0x250 set; per-axle factors come
// from the steering (constants+0x520 against course +0x3C8 / +0x3C0, only with func_0894D050 and byte 0x08CDE639) and
// state+0x13BC (through func_08944768 unless byte 0x08CF2B28). With `active` the aid record (TCS: +0x30/+0x31 with the
// slip thresholds +0..+0xF; stability: +0x32/+0x33 with +0x10..+0x1F) cuts or brakes single wheels from
// func_0895B668's brake requests and the throttle / brake pedals (+0x538 / +0x530, slips +0x558 / +0x550), may cut the
// throttle +0x534 (0x08CF2F90), and sets +0x730 (2 engaged, 1 armed by func_0895FF70). Finally +0x84 is clamped to 1
// and reshaped by the wheel's slip against the tyre curve (0.001 instead of 0).
GT_FUNCTION(0x0895FFBCu, func_0895FFBC, Void, (Game &game, u32 car, u32 aids, u32 a2)) {
    const u32 active = a2 & 0xFFu;
    Frame frame(game, 0xD0u);
    const auto f = [&](u32 address) { return float_at(game, address); };
    const auto wheel_of = [&](u32 index) { return func_08955300(game, car, index); };
    const u32 course = word(game, car);
    const u32 constants = word(game, car + 8u);
    const u32 state = word(game, car + 0xCu);
    const auto tyre_of = [&](u32 wheel, u32 index) {
        return func_0894268C(game, state, index, u8_at(game, wheel + 0xE9u));
    };
    if (func_08944588(game, car) == 0u) {
        for (u32 index = 0u; index < 4u; ++index) {
            const u32 wheel = wheel_of(index);
            const float factor = f(wheel + 0x84u);
            const float value = hot::psp_mul(factor, func_08944768(game, car, index >> 1, 1.0f));
            put_float(game, wheel + 0x84u, value);
            if (1.0f < value) put_float(game, wheel + 0x84u, 1.0f);
        }
        return;
    }
    if (func_089557BC(game, car) != 0u) return;
    float steer_axle[2] = {1.0f, 1.0f};
    float grip_axle[2] = {1.0f, 1.0f};
    float cut[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float lock[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float brake[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    float grip[4];
    for (u32 index = 0u; index < 4u; ++index) grip[index] = f(tyre_of(wheel_of(index), index) + 0x168u);
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const u32 tyre = tyre_of(wheel, index);
        if (u8_at(game, tyre + 0x250u) != 1u) continue;
        float target = 0.0f;
        u32 source = 2u;
        if (signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, constants + 3u))))) == 2 || u8_at(game, constants + 0xEu) != 0u) {
            source = 1u;
            target = hot::psp_mul(func_08946B38(game, tyre + 0x1ACu, f(wheel + 0x6Cu)), f(course + 0x3B4u));
        }
        if (!(target < grip[index])) continue;
        float blend = f(course + (index >> 1) * 4u + 0x3B8u);
        blend = blend + func_089446C0(game, car, blend);
        if (source != 2u) {
            grip[index] = hot::psp_mul(target, blend) + hot::psp_mul(1.0f - blend, grip[index]);
            continue;
        }
        if (blend == 0.0f) continue;
        const u32 contact = func_089554A8(game, car, index);
        float speed = hot::psp_mul(f(contact + 0x10u), f(wheel + 0x2Cu)) + hot::psp_mul(f(contact + 0xCu), f(wheel + 0x30u));
        if (speed < 0.0f) speed = -speed;
        float amount = hot::psp_mul(speed, std::bit_cast<float>(0x3D9374BCu));
        if (1.0f < amount) amount = 1.0f;
        float keep = 1.0f - hot::psp_mul(amount, blend);
        if (1.0f < keep) {
            keep = 1.0f;
        } else if (keep < 0.0f) {
            keep = 0.0f;
        }
        grip[index] = hot::psp_mul(keep, grip[index]);
    }
    if (func_0894D050(game, word(game, car)) != 0u && u8_at(game, 0x08CDE639u) != 0u) {
        float steering = f(constants + 0x520u);
        if (steering < 0.0f) steering = -steering;
        const float full = f(course + 0x3C8u);
        const float share = full <= steering ? 1.0f : steering / full;
        for (u32 axle = 0u; axle < 2u; ++axle) {
            steer_axle[axle] = hot::psp_mul(1.0f - hot::psp_mul(share, f(course + 0x3C0u + axle * 4u)), steer_axle[axle]);
        }
    }
    const u32 settings = word(game, car + 8u);
    const u32 axle_state = word(game, car + 0xCu);
    for (u32 axle = 0u; axle < 2u; ++axle) {
        float value = f(axle_state + 0x13BCu + axle * 4u);
        if (u8_at(game, 0x08CF2B28u) == 0u) value = func_08944768(game, car, axle, value);
        grip_axle[axle] = hot::psp_mul(value, grip_axle[axle]);
    }
    if (active != 0u) {
        bool assisted = true;
        bool armed = true;
        if (!(signed_of(static_cast<u32>(static_cast<s32>(static_cast<s8>(u8_at(game, settings + 3u))))) == 2 || u8_at(game, settings + 0xEu) != 0u)) {
            assisted = false;
            armed = signed_of(func_089445D8(game, car, 3u)) > 0 &&
                    signed_of(func_089444F8(game, car, 3u, 0u, 0u)) > 0;
        }
        const float drive_slip = f(settings + 0x558u);
        const float brake_slip = f(settings + 0x550u);
        const u32 lead = 0.0f < f(settings + 0x6F8u) ? 0u : 1u;
        const u32 other = 1u - lead;
        u32 engaged = 0u;
        if (f(settings + 0x538u) == 0.0f) {
            if (func_0895B668(game, car, frame.at(0u), frame.at(4u), frame.at(8u), frame.at(0xCu)) != 0u) {
                const float first = float_at(game, frame.at(0u));
                brake[lead] = brake[lead] + first;
                if (word(game, frame.at(8u)) != 0u) brake[lead + 2u] = first + brake[lead + 2u];
                const float second = float_at(game, frame.at(4u));
                brake[other] = brake[other] + second;
                if (word(game, frame.at(0xCu)) != 0u) brake[other + 2u] = second + brake[other + 2u];
            }
            if (u8_at(game, aids + 0x30u) != 0u && armed) {
                const float push = hot::psp_mul(drive_slip - f(aids + 4u), f(aids));
                if (0.0f < push) {
                    if (u8_at(game, aids + 0xCu) != 0u) brake[other] = push + brake[other];
                    engaged = 1u;
                    if (u8_at(game, aids + 0xDu) != 0u) brake[other + 2u] = push + brake[other + 2u];
                }
            }
            if ((u8_at(game, 0x08CDE70Cu) != 0u || f(settings + 0x530u) == 0.0f) && u8_at(game, aids + 0x32u) != 0u && armed) {
                const float push = hot::psp_mul(brake_slip - f(aids + 0x14u), f(aids + 0x10u));
                if (0.0f < push) {
                    if (u8_at(game, 0x08CDE70Du) != 0u) engaged |= 2u;
                    if (u8_at(game, aids + 0x1Cu) != 0u) brake[lead] = push + brake[lead];
                    if (u8_at(game, aids + 0x1Du) != 0u) brake[lead + 2u] = push + brake[lead + 2u];
                }
            }
        } else {
            if (u8_at(game, aids + 0x31u) != 0u && armed) {
                float keep = 1.0f - hot::psp_mul(drive_slip - 0.1f, f(aids + 8u));
                bool apply = true;
                if (keep < 0.0f) {
                    keep = 0.0f;
                } else if (!(keep < 1.0f)) {
                    apply = false;
                }
                if (apply) {
                    if (u8_at(game, aids + 0xEu) != 0u) {
                        cut[lead] = hot::psp_mul(keep, cut[lead]);
                        lock[lead] = hot::psp_mul(keep, lock[lead]);
                    }
                    engaged = 1u;
                    if (u8_at(game, aids + 0xFu) != 0u) {
                        cut[lead + 2u] = hot::psp_mul(cut[lead + 2u], keep);
                        lock[lead + 2u] = hot::psp_mul(lock[lead + 2u], keep);
                    }
                }
            }
            if (u8_at(game, aids + 0x33u) != 0u && armed) {
                float keep = 1.0f - hot::psp_mul(brake_slip - 0.1f, f(aids + 0x18u));
                bool apply = true;
                if (keep < 0.0f) {
                    keep = 0.0f;
                } else if (!(keep < 1.0f)) {
                    apply = false;
                }
                if (apply) {
                    if (u8_at(game, 0x08CDE70Du) != 0u && u8_at(game, 0x08CF3650u) == 0u) engaged |= 2u;
                    if (u8_at(game, aids + 0x1Eu) != 0u) {
                        cut[other] = hot::psp_mul(cut[other], keep);
                        lock[other] = hot::psp_mul(lock[other], keep);
                    }
                    if (u8_at(game, aids + 0x1Fu) != 0u) {
                        cut[other + 2u] = hot::psp_mul(cut[other + 2u], keep);
                        lock[other + 2u] = hot::psp_mul(lock[other + 2u], keep);
                    }
                }
            }
        }
        if ((engaged & 2u) != 0u && u8_at(game, 0x08CDE68Cu) != 0u && !assisted) {
            float keep = 1.0f - hot::psp_mul(brake_slip, f(0x08CF2F90u));
            if (keep < 0.0f) keep = 0.0f;
            put_float(game, settings + 0x534u, hot::psp_mul(keep, f(settings + 0x534u)));
        }
        if (engaged != 0u) {
            put8(game, settings + 0x730u, 2u);
        } else if (func_0895FF70(game, aids) != 0u && armed) {
            put8(game, settings + 0x730u, 1u);
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const u32 axle = index >> 1;
        const float factor = hot::psp_mul(steer_axle[axle], f(wheel + 0x84u));
        put_float(game, wheel + 0x84u, factor);
        grip[index] = hot::psp_mul(hot::psp_mul(grip_axle[axle], grip[index]), cut[index]);
        const float value = hot::psp_mul(lock[index], f(wheel + 0x84u)) + brake[index];
        put_float(game, wheel + 0x84u, value);
        if (1.0f < value) put_float(game, wheel + 0x84u, 1.0f);
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const u32 wheel = wheel_of(index);
        const u32 axle_base = state + (index >> 1) * 4u;
        float curve = f(axle_base + 0x13B4u);
        float limit = hot::psp_mul(f(wheel + 0x58u), f(axle_base + 0x13C4u));
        const float factor = f(wheel + 0x84u);
        if (u8_at(game, 0x08CF2B28u) == 1u) limit = func_08944768(game, car, index >> 1, limit);
        if (factor == 0.0f) continue;
        const float scale = hot::psp_mul(curve, f(wheel + 0x38u));
        float slip = f(wheel + 0x3Cu);
        const u32 tyre = tyre_of(wheel, index);
        if (u8_at(game, tyre + 0x250u) != 0u) {
            const float slide = hot::psp_mul(f(wheel + 0x40u), f(state + 0x1348u));
            slip = slip < 0.0f ? -slide : slide;
        }
        float value = hot::psp_mul(limit, 1.0f - hot::psp_mul(scale, slip - grip[index]));
        if (value < 0.0f) {
            value = 0.0f;
        } else if (1.0f < value) {
            value = 1.0f;
        }
        const float result = hot::psp_mul(value, factor);
        put_float(game, wheel + 0x84u, result == 0.0f ? std::bit_cast<float>(0x3A83126Fu) : result);
    }
}

} // namespace gt::game
