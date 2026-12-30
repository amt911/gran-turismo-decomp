// Structured rewrites of functions from 089426C4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CDE.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/0894.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089426C4 {

using namespace gt::game::structured;

namespace {

// Addition and multiplication that keep the original's operand order: of two NaNs the first one comes back, quieted.
static float quiet_zr926(float value) { return float_of(bits_of(value) | 0x00400000u); }
static float add_zr926(float a, float b) { return std::isnan(a) ? quiet_zr926(a) : std::isnan(b) ? quiet_zr926(b) : a + b; }
static float mul_zr926(float a, float b) { return std::isnan(a) ? quiet_zr926(a) : std::isnan(b) ? quiet_zr926(b) : psp_mul(a, b); }

} // namespace

} // namespace st_089426C4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089426C4;

// Builds a car's physics state (argument 0) from its parameter record (argument 1): geometry, suspension, engine and gear
// data, then finds the top speed. Argument 3 is handed to the sub-builders, t1 is the engine data, t2 goes to the torque helpers.
GT_FUNCTION(0x089426C4u, build_physics_from_record, Word, (Game &game, Ptr<CarRecord> self, Ptr<Object_0893C2C0> rec, u32, u32 option, u32, Ptr<Object_089426C4_5> engine_data, u32 torque_mode)) {
    constexpr Ptr<Object_089426C4_settings> settings = pointer_cast<Object_089426C4_settings>(&g_08CDE508);
    constexpr Ptr<u8> axle_shares = table_08CDE050;
    constexpr Ptr<u8> slip_override = table_08CDE04C;

    GT_FRAME(0x1C0u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float[2], local_8, 8u);
    put(game, frame.at(0x160u), engine_data);
    put(game, frame.at(0x164u), torque_mode);

    // The record's mode bytes and drivetrain kind.
    self->f53 = rec->f23;
    self->f149D = 4u;
    self->f52 = rec->f1;
    self->f50 = 0u;
    u32 kind = rec->f3;
    if (kind == 0u) {
        const u32 layout = rec->f128;
        kind = layout == 3u ? 2u : (layout == 4u ? 3u : 1u);
    }
    self->f146E = kind;
    self->f140E = rec->fA8;
    if (rec->f128 >= 5u) rec->f128 = 0u;

    // Mass, and its percentage adjustment.
    self->f13E0 = rec->f20;
    const s32 record_mass = s16(rec->f20);
    float mass = record_mass != 0 ? static_cast<float>(record_mass) : float_of(0x44960000u);  // 1200
    self->f68 = mass;
    float power_scale = 1.0f;
    put(game, frame.at(0x150u), settings->f19A);
    put(game, frame.at(0x154u), 0u);
    const u32 mass_percent = rec->f8;
    if (mass_percent != 0u && mass_percent != 100u) {
        put(game, frame.at(0x154u), 1u);
        power_scale = static_cast<float>(mass_percent) / 100.0f;
        const s32 scaled = self->f13E0 * static_cast<s32>(mass_percent);
        self->f13E0 = static_cast<u32>(scaled / 100);
        mass = mul_zr926(power_scale, mass);
        self->f68 = mass;
    }

    // Dimensions: millimetres and hundredths to metres.
    const float milli = float_of(0x3A83126Fu);  // 0.001
    const float centi = float_of(0x3C23D70Au);  // 0.01
    const float x_position = mul_zr926(static_cast<float>(s16(rec->f12)), milli);
    float front_share = mul_zr926(static_cast<float>(rec->f22), centi);  // read before the store
    self->f0 = x_position;
    self->f4 = mul_zr926(static_cast<float>(s16(rec->f14)), milli);
    const float wheelbase = mul_zr926(static_cast<float>(rec->f1A), milli);
    self->wheel_base = wheelbase;

    // Ballast: extra mass at a position moves the balance and adds inertia.
    float ballast_inertia = 0.0f;
    if (rec->f5 != 0u) {
        const float ballast = static_cast<float>(rec->f5);
        const float ballast_share = mul_zr926(static_cast<float>(50 - rec->f6), centi);
        const float total = add_zr926(ballast, mass);
        self->f68 = total;
        self->f13E0 = u16(self->f13E0) + rec->f5;
        const float share = add_zr926(mul_zr926(front_share, mass), mul_zr926(ballast, ballast_share)) / total;
        const float car_arm = mul_zr926(wheelbase, front_share - share);
        const float ballast_arm = mul_zr926(wheelbase, share - ballast_share);
        const float car_moment = mul_zr926(mass, car_arm);
        const float ballast_moment = mul_zr926(ballast, ballast_arm);
        front_share = share;
        mass = total;
        ballast_inertia = add_zr926(mul_zr926(car_arm, car_moment), mul_zr926(ballast_arm, ballast_moment));
    }

    // Where the two axles sit relative to the centre of mass.
    {
        const float base = self->wheel_base;
        const float rear_share = 1.0f - front_share;
        const float rear_arm = mul_zr926(front_share, base);
        const float x0 = self->f0;
        const float x1 = self->f4;
        const float front_arm = base - rear_arm;
        self->f10[1u] = rear_arm;
        const float shift = mul_zr926(front_arm - rear_arm, float_of(0xBF000000u));  // -0.5
        self->f10[0u] = front_arm;
        self->f20[0u] = rear_share;
        self->f70 = shift;
        self->f20[1u] = front_share;
        self->f0 = x0 - shift;
        self->f4 = add_zr926(x1, shift);

        // Height, half tracks (less the offsets) and the centre of mass height.
        self->width = mul_zr926(static_cast<float>(rec->f16), milli);
        const s32 front_track = rec->f1C - 2 * rec->f96;
        self->f28[0u] = mul_zr926(mul_zr926(static_cast<float>(front_track), milli), 0.5f);
        const s32 rear_track = rec->f1E - 2 * rec->f97;
        self->f28[1u] = mul_zr926(mul_zr926(static_cast<float>(rear_track), milli), 0.5f);
        self->height = mul_zr926(static_cast<float>(rec->f18), milli);
    }

    // Driver weight.
    if (self->f270.f0 == 7u) {
        mass = add_zr926(mass, static_cast<float>(settings->f3));
        self->f68 = mass;
    } else {
        const u32 weight = settings->f3 + settings->f4;
        self->f68 = add_zr926(mass, static_cast<float>(weight));
    }

    // The two sub-blocks at +0x170 and +0x270.
    put(game, frame.at(0x15Cu), self + 0x170u);
    put(game, frame.at(0x158u), self + 0x270u);
    build_engine_curve(game, address_of(self->f170), rec, 0u, option);
    build_drivetrain_parameters(game, rec, word(game, frame.at(0x158u)), word(game, frame.at(0x15Cu)));
    self->f13E4 = static_cast<float>(rec->f112);
    self->f13E3 = rec->f11C;
    self->f146D = rec->f15A;

    // Each axle's half track is narrowed by the record's percentage setting.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 percent = rec->f1E4[axle];
        const s32 width = rec->f30[axle];
        if (percent == 0u || percent == 100u || width == 0) continue;
        const float outer = mul_zr926(self->f270.fB8[axle], 0.5f);
        const float half_track = self->f28[axle];
        const float half_width = mul_zr926(mul_zr926(static_cast<float>(width), milli), 0.5f);
        const float edge = add_zr926(half_track, outer);
        const float excess = edge - half_width;
        if (half_width < edge) self->f28[axle] = half_track - excess;
    }

    {
        const float share = self->f20[1u];
        const float other_share = 1.0f - share;
        const float front = self->f28[0u];
        const float rear = self->f28[1u];
        const float mean = add_zr926(mul_zr926(rear, other_share), mul_zr926(share, front));
        self->track = add_zr926(mean, mean);
    }
    self->f1470 = mul_zr926(static_cast<float>(rec->f11D), centi);
    self->f1474 = static_cast<float>(100 * rec->f11E);
    copy_bytes_with_defaults(game, rec, self);

    // Steering speed limits (km/h settings, 50 when zero).
    {
        const u32 first = settings->f164;
        const float first_speed = first != 0u ? static_cast<float>(first) : float_of(0x42480000u);  // 50
        self->f134C = float_of(0x3FC90FDBu) / mul_zr926(first_speed, float_of(0x3E8E38E4u));
        const u32 second = settings->f165;
        const float second_speed = second != 0u ? static_cast<float>(second) : float_of(0x42480000u);
        self->f1348 = 1.0f / mul_zr926(second_speed, float_of(0x3E8E38E4u));
    }

    // The 24-entry gear table.
    for (u32 i = 0u; i < 24u; ++i) {
        u32 entry = rec->f1F0[i];
        if (entry >= 3u) entry = 0u;
        self->f1330[i] = entry + 3u;
        self->f1318[i] = entry;
    }

    // The two tyre blocks: the rear one has its own data when the record says so.
    if (rec->f1E0 != 0u) {
        unpack_tyre_parameters(game, self, address_of(rec->f210), 0u);
        unpack_tyre_parameters(game, self, address_of(rec->f450), 1u);
    } else {
        unpack_tyre_parameters(game, self, address_of(rec->f210), 0u);
        unpack_tyre_parameters(game, self, address_of(rec->f210), 1u);
    }

    // Per axle, the curve points (stored last first) and their interpolation tables.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 count = rec->f1CE[axle];
        const u32 source = rec + 0x1D0u + 4u * axle;
        const u32 last_point = self + 0x45Cu + (count + 4u * axle) * 4u;
        for (u32 i = 0u; i < count; ++i) {
            const float ratio = static_cast<float>(u8_at(game, source + 8u + i)) / float_of(0x43480000u);  // 200
            const s32 raw_angle = signed_of(0x80u - u8_at(game, source + i));
            const float angle = mul_zr926(mul_zr926(static_cast<float>(raw_angle), float_of(0x3D8EFA35u)), float_of(0x3D000000u));
            put_float(game, last_point - i * 4u, angle);
            put_float(game, last_point - i * 4u + 0x20u, ratio);
        }
        check_three_conditions_and_clear(game, address_of(self->f448[axle]), count, address_of(self->f460[axle].f0), address_of(self->f480[axle].f0));
    }

    for (u32 axle = 0u; axle < 2u; ++axle) self->f4A0[axle] = float_of(0x4198C9EBu);
    // Spring force scales.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const float low = mul_zr926(static_cast<float>(settings->f108), float_of(0x42C40000u));  // 98
        const float high = mul_zr926(static_cast<float>(settings->f109), float_of(0x42C40000u));
        const float difference = high - low;
        self->f1420[axle] = low - difference;
        self->f1428[axle] = difference / mul_zr926(self->f270.fB8[axle], float_of(0x46192000u));  // 9800
    }

    // Two speed thresholds, optionally scaled by a percentage.
    put(game, frame.at(0x50u), rec->f2A);
    put(game, frame.at(0x54u), rec->f2B);
    for (u32 i = 0u; i < 2u; ++i) {
        const s32 value = signed_of(word(game, frame.at(0x50u + 4u * i)) + 0x384u);
        self->f1350[i] = mul_zr926(static_cast<float>(value), milli);
    }
    const u32 threshold_percent = rec->fA;
    if (threshold_percent != 0u && threshold_percent != 100u) {
        const float scale = mul_zr926(static_cast<float>(threshold_percent), centi);
        for (u32 i = 0u; i < 2u; ++i)
            self->f1350[i] = mul_zr926(scale, self->f1350[i]);
    }

    // Aerodynamic drag and downforce.
    float drag;
    if (rec->f40 != 0) {
        drag = mul_zr926(static_cast<float>(rec->f40) / float_of(0x461C4000u),  // 10000
                       mul_zr926(float_at(game, word(game, frame.at(0x160u)) + 0x29Cu), 0.5f));
    } else {
        drag = mul_zr926(mul_zr926(mul_zr926(self->width, self->height),
                               float_at(game, word(game, frame.at(0x160u)) + 0x29Cu)),
                       0.5f);
    }
    self->f13FC = mul_zr926(static_cast<float>(rec->f42), centi);
    self->f1400 = mul_zr926(drag, mul_zr926(static_cast<float>(rec->f42), centi));
    self->f1404[0u] = mul_zr926(drag, mul_zr926(static_cast<float>(rec->f43), centi));
    self->f1404[1u] = mul_zr926(drag, mul_zr926(static_cast<float>(rec->f44), centi));

    // The optional extra aerodynamic device.
    const u32 device = rec->f4C;
    self->f140F = device;
    if (device != 0u) {
        self->f1410 = mul_zr926(static_cast<float>(rec->f4D), float_of(0x3E8E38E4u));
        self->f1414 = mul_zr926(static_cast<float>(rec->f4E), float_of(0x3E8E38E4u));
        const u32 response = rec->f4F;
        self->f1418 = response != 0u ? 10.0f / static_cast<float>(response) : float_of(0x43960000u);  // 300
        const float force = mul_zr926(drag, mul_zr926(static_cast<float>(rec->f50), centi));
        const u32 device_kind = self->f140F;
        self->f141C = force;
        if (device_kind == 7u)
            self->f141C = mul_zr926(static_cast<float>(rec->f50), float_of(0x42C40000u));  // 98
    } else {
        self->f1410 = 0.0f;
        self->f1414 = 0.0f;
        self->f1418 = 0.0f;
        self->f141C = 0.0f;
    }

    {
        const float downforce = add_zr926(self->f1404[0u], self->f1404[1u]);
        const float extra = mul_zr926(mul_zr926(static_cast<float>(settings->fA), milli), downforce);
        self->f1400 = add_zr926(self->f1400, extra);
        self->f146C = rec->f2C;
        self->f1468 = mul_zr926(static_cast<float>(rec->f2D), centi);
        if (self->f52 == 6u) self->f146C = 5u;
    }

    // Eleven of the record's bytes, gathered in the frame for the helper (the other bytes keep what the frame holds).
    put8(game, frame.at(0x50u), rec->f1C0);
    put8(game, frame.at(0x51u), rec->f1C1);
    put8(game, frame.at(0x52u), rec->f1C2);
    put8(game, frame.at(0x53u), rec->f1C3);
    put8(game, frame.at(0x55u), rec->f1B8);
    put8(game, frame.at(0x58u), rec->f1BA);
    put8(game, frame.at(0x59u), rec->f1BB);
    put8(game, frame.at(0x5Au), rec->f1BC);
    put8(game, frame.at(0x5Cu), rec->f1BD);
    put8(game, frame.at(0x5Du), rec->f1BE);
    put8(game, frame.at(0x5Eu), rec->f1BF);
    unpack_byte_record(game, address_of(self->f1430), frame.at(0x50u), 0u);

    // Steering lock, raised to the record's minimum.
    {
        const float radians_per_degree = float_of(0x3C8EFA35u);
        self->f1464 = 0u;
        self->f78 = mul_zr926(static_cast<float>(rec->f28), radians_per_degree);
        const u32 minimum = rec->f3C;
        float lock = self->f78;
        if (minimum != 0u && u32(rec->f28) < minimum) {
            self->f149E = 1u;
            lock = mul_zr926(static_cast<float>(minimum), radians_per_degree);
        } else {
            self->f149E = 0u;
        }
        self->f7C = lock;
        self->f80 = float_of(0x40FB53D1u) / lock;  // 2.5 pi / lock
    }
    // The three suspension geometry curves.
    build_curve_from_byte_arrays(game, address_of(self->f84), address_of(self->f90), address_of(self->fA8), rec->f180, address_of(rec->f184), address_of(rec->f18A));
    build_curve_from_byte_arrays(game, address_of(self->fC0), address_of(self->fCC), address_of(self->fE4), rec->f182, address_of(rec->f19C.f0), address_of(rec->f19C.f6));
    build_curve_from_byte_arrays(game, address_of(self->fFC), address_of(self->f108), address_of(self->f120), rec->f181, address_of(rec->f190.f0), address_of(rec->f190.f6));

    // Ackermann: the angles of the inner and outer wheels, in units of pi / 4.
    {
        const float base = self->wheel_base;
        const float track = self->f28[0u];
        const float inner = compute_arctangent2(game, base, base - track);
        self->f138[0u] = inner / float_of(0x3F490FDBu);
        const float outer = compute_arctangent2(game, base, add_zr926(base, track));
        self->f138[1u] = outer / float_of(0x3F490FDBu);
    }
    // A fixed angle with its sine and cosine.
    if (rec->f29 != 0u) {
        const float angle = mul_zr926(static_cast<float>(rec->f29), float_of(0x3AE4C388u));
        compute_sine_cosine(game, address_of(local_4), &local_0, angle);
        self->f138C = angle;
        self->f1394 = local_4;
        self->f1390 = local_0;
    } else {
        self->f1390 = 1.0f;
        self->f138C = 0.0f;
        self->f1394 = 0.0f;
    }

    // Per axle: camber, toe and the related curve value.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const Ptr<Object_089426C4_source> source = rec + axle;
        self->f1398[axle] = mul_zr926(mul_zr926(static_cast<float>(source->f8E), centi), float_of(0x3C8EFA35u));
        const float camber = mul_zr926(mul_zr926(static_cast<float>(source->f88), float_of(0x3DCCCCCDu)),
                                     float_of(0xBC8EFA35u));
        self->f136C[axle] = camber;
        const float toe = mul_zr926(static_cast<float>(source->f90), float_of(0x3C8EFA35u));
        self->f1374[axle] = toe;
        const float grip = evaluate_curve_by_bisection(game, address_of(self->f448[axle]), camber);
        self->f137C[axle] = grip;
        self->f1384[axle] = mul_zr926(static_cast<float>(source->f98), centi);
    }

    // Whether the two suspension blocks are limited.
    u32 limited = 0u;
    if (word(game, frame.at(0x154u)) != 0u) {
        const u32 limit_mode = settings->f19D;
        if (limit_mode == 1u)
            limited = 1u;
        else if (limit_mode == 2u)
            limited = power_scale < 1.0f ? 1u : 0u;
    }
    set_values_from_record_byte(game, address_of(self->f360[0u]), address_of(rec->f58[0u]), limited, power_scale);
    set_values_from_record_byte(game, address_of(self->f360[1u]), address_of(rec->f58[1u]), limited, power_scale);

    // Per wheel position vectors, built in the frame.
    const u32 wheels = self->f149D;
    for (u32 i = 0u; i < wheels; ++i) {
        const u32 axle = i >> 1;
        const float across = self->f28[axle];
        put_float(game, frame.at(0x10u + 4u * i), (i & 1u) != 0u ? across : -across);
        const float along = self->f10[axle];
        put_float(game, frame.at(0x20u + 4u * i), i < 2u ? along : -along);
        put(game, frame.at(0x30u + 4u * i), 0u);
        put_float(game, frame.at(0x40u + 4u * i), self->f360[axle].f3C[1u]);
    }

    // Ratio of sprung mass after and before the percentage adjustment.
    float ratio = 1.0f;
    if (word(game, frame.at(0x154u)) != 0u && s32_at(game, frame.at(0x150u)) > 0) {
        float numerator = mul_zr926(power_scale, self->f68);
        float denominator = self->f68;
        for (u32 i = 0u; i < wheels; ++i) {
            const float unsprung = float_at(game, frame.at(0x40u + 4u * i));
            numerator = numerator - unsprung;
            denominator = denominator - unsprung;
        }
        ratio = numerator / denominator;
        const u32 strength = power_scale >= 1.0f ? u32(settings->f19B) : u32(settings->f19C);
        if (strength == 0u)
            ratio = 1.0f;
        else if (strength != 100u)
            ratio = add_zr926(mul_zr926(static_cast<float>(strength) / 100.0f, ratio - 1.0f), 1.0f);
    }
    for (u32 i = 0u; i < wheels; ++i) {
        self->f30[i] = float_at(game, frame.at(0x10u + 4u * i));
        self->f40[i] = float_at(game, frame.at(0x20u + 4u * i));
    }

    // The three moments of inertia.
    const u32 record_inertia = rec->f24;
    const u32 third_percent = settings->f1A0;
    const u32 first_percent = settings->f19E;
    const u32 second_percent = settings->f19F;
    float inertia = float_of(0x45BB8000u);  // 6000
    if (record_inertia != 0u) inertia = mul_zr926(static_cast<float>(record_inertia), 100.0f);

    float first_inertia = inertia;
    if (first_percent != 0u) first_inertia = mul_zr926(inertia, static_cast<float>(first_percent) / 100.0f);
    if (word(game, frame.at(0x154u)) != 0u && s32_at(game, frame.at(0x150u)) > 0)
        first_inertia = compute_blended_moment_of_inertia(game, self, frame.at(0x10u), frame.at(0x20u), frame.at(0x40u), ratio, first_inertia);
    if (rec->f5 != 0u) first_inertia = add_zr926(first_inertia, ballast_inertia);
    self->f140 = first_inertia;
    self->f14C = 1.0f / first_inertia;

    float second_inertia = inertia;
    if (second_percent != 0u) second_inertia = mul_zr926(inertia, static_cast<float>(second_percent) / 100.0f);
    if (word(game, frame.at(0x154u)) != 0u && s32_at(game, frame.at(0x150u)) >= 2)
        second_inertia = compute_blended_moment_of_inertia(game, self, frame.at(0x20u), frame.at(0x30u), frame.at(0x40u), ratio, second_inertia);
    {
        const float front_arm = self->f10[0u];
        const float rear_arm = self->f10[1u];
        self->f144 = second_inertia;
        self->f150 = front_arm / second_inertia;
        self->f154 = rear_arm / second_inertia;
    }

    float third_inertia = inertia;
    if (third_percent != 0u) third_inertia = mul_zr926(inertia, static_cast<float>(third_percent) / 100.0f);
    if (word(game, frame.at(0x154u)) != 0u && s32_at(game, frame.at(0x150u)) >= 3)
        third_inertia = compute_blended_moment_of_inertia(game, self, frame.at(0x10u), frame.at(0x30u), frame.at(0x40u), ratio, third_inertia);
    {
        const float front_track = self->f28[0u];
        const float rear_track = self->f28[1u];
        self->f148 = third_inertia;
        self->f158 = front_track / third_inertia;
        self->f15C = rear_track / third_inertia;
    }

    // Roll centre heights.
    const float gravity = float_of(0x411CCCCDu);  // 9.8
    const u32 device_kind = self->f140F;
    const s32 front_height_mm = s16(rec->f9A);
    const float front_height = mul_zr926(static_cast<float>(front_height_mm), milli);
    self->f60[0u] = front_height;
    const s32 rear_height_mm = s16(rec->f9C);
    const float rear_height = mul_zr926(static_cast<float>(rear_height_mm), milli);
    self->f60[1u] = rear_height;
    if (device_kind == 7u) {
        float difference = front_height - rear_height;
        if (difference < 0.0f) difference = -difference;
        if (float_of(0x3CF5C28Fu) < difference) {  // 0.03
            self->f141C = 0.0f;
            self->f140F = 0u;
        }
    }
    const float roll_height = add_zr926(mul_zr926(self->f60[0u], self->f20[1u]),
                                        mul_zr926(self->f60[1u], self->f20[0u]));
    self->f74 = 0u;
    self->f5C = roll_height;

    float half_height;
    {
        u32 extra_height_mm = rec->f27;
        if (settings->f15F != 0u) extra_height_mm = 5u * extra_height_mm;
        const float extra = mul_zr926(static_cast<float>(extra_height_mm), milli);
        const float height = add_zr926(extra, roll_height);
        self->f13F8 = extra;
        half_height = mul_zr926(height, 0.5f);
        const float track = self->track;
        if (track > 0.0f)
            self->f54 = half_height / track;
        else
            self->f54 = 0.0f;
    }

    // Weight and the sprung part of it on each axle.
    {
        const float base = self->wheel_base;
        const float pitch = half_height / base;
        const float total_mass = self->f68;
        const float rear_share = self->f20[0u];
        const float share = self->f20[1u];
        const float sprung = add_zr926(total_mass, mul_zr926(add_zr926(self->f360[0u].f3C[1u], self->f360[1u].f3C[1u]), -2.0f));
        self->f13CC = mul_zr926(total_mass, gravity);
        self->f58 = pitch;
        if (sprung > 0.0f) {
            const float sprung_part = sprung / total_mass;
            const float weight = mul_zr926(sprung, gravity);
            const float rear_weight = mul_zr926(weight, rear_share);
            const float front_weight = mul_zr926(weight, share);
            const float front_unsprung = self->f360[0u].f44;
            const float rear_unsprung = self->f360[1u].f44;
            const float roll = mul_zr926(self->f54, sprung);
            self->f6C = sprung;
            const float front_load = add_zr926(front_weight, add_zr926(front_unsprung, front_unsprung));
            const float rear_load = add_zr926(rear_weight, add_zr926(rear_unsprung, rear_unsprung));
            self->f54 = roll;
            self->f13D8 = front_load;
            self->f13DC = rear_load;
            self->f13D0[0u] = front_weight;
            self->f13D0[1u] = rear_weight;
            self->f58 = mul_zr926(sprung_part, pitch);
            self->f13E8[0u] = static_cast<float>(rec->f38);
            self->f13E8[1u] = static_cast<float>(rec->f39);
            const s32 rated_mass = rec->f3A;
            float rear_reference = rear_load;
            float front_reference = front_load;
            if (rated_mass != 0) {
                const float rated_weight = mul_zr926(static_cast<float>(rated_mass), gravity);
                rear_reference = mul_zr926(rated_weight, rear_share);
                front_reference = mul_zr926(rated_weight, share);
            }
            self->f13F0[1u] = 2.0f / rear_reference;
            self->f13F0[0u] = 2.0f / front_reference;
        }
    }

    load_byte_table_as_floats(game);
    divide_value_pair(game, self, &local_8[0]);
    unpack_axle_suspension_params(game, address_of(self->f360[0u]), address_of(rec->f58[0u]), rec->f8C, rec->f9E, option, local_8[0]);
    unpack_axle_suspension_params(game, address_of(self->f360[1u]), address_of(rec->f58[1u]), rec->f8D, rec->f9E, option, local_8[1]);

    // Inverse effective masses for impulses at the two axles.
    {
        const float front_arm = self->f10[0u];
        const float rear_arm = self->f10[1u];
        const float total_mass = self->f68;
        const float step = mul_zr926(static_cast<float>(settings->f7), centi);
        const float rear_sum = add_zr926(second_inertia, mul_zr926(rear_arm, mul_zr926(total_mass, rear_arm)));
        const float front_sum = add_zr926(second_inertia, mul_zr926(front_arm, mul_zr926(total_mass, front_arm)));
        self->f168[1u] = step / rear_arm;
        self->f160[0u] = step / front_sum;
        self->f160[1u] = step / rear_sum;
        self->f168[0u] = step / front_arm;
    }
    scale_tyre_values_by_curve(game, self, 0xFFFFFFFFu);

    // Per axle: the drive force available and the wheel lock-up terms.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const Ptr<Object_089426C4_tyre> tyre = get_slot_by_row_and_column(game, self, 2u * axle, 0u);
        u32 slip_setting = rec->f178[axle];
        const float friction = tyre->f8;
        const float friction_gain = tyre->f16C;
        const float grip = self->f137C[axle];
        const float threshold = self->f1350[axle];
        float force;
        if (axle == 1u && axle_shares[2u] != 1u) {
            const float previous = static_cast<float>(signed_of(10u * word(game, frame.at(0x50u))));
            const float rear_twice = add_zr926(self->f360[1u].f44, self->f360[1u].f44);
            const float rear_half = mul_zr926(add_zr926(self->f13D0[1u], rear_twice), 0.5f);
            float transfer = mul_zr926(previous, gravity);
            transfer = mul_zr926(transfer, self->f270.fB0[0u]);
            transfer = mul_zr926(transfer, rear_half);
            force = transfer / mul_zr926(self->f13CC, 0.5f);
        } else {
            float load;
            if (axle == 0u)
                load = mul_zr926(self->f13CC, 0.5f);
            else
                load = add_zr926(mul_zr926(self->f13D0[axle], 0.5f), self->f360[axle].f44);
            const float relative_load = load / self->f270.fB8[axle];
            const float curve = evaluate_curve_at(game, address_of(tyre->f224), relative_load);
            float product = mul_zr926(load, friction);
            product = mul_zr926(friction_gain, product);
            product = mul_zr926(grip, product);
            product = mul_zr926(threshold, product);
            force = mul_zr926(curve, product);
        }
        const float radius = self->f270.fA8[axle];
        const float torque = mul_zr926(force, radius);
        const float torque_share = static_cast<float>(axle_shares[axle]) / 100.0f;
        const float brake = mul_zr926(torque, torque_share);
        const float brake_kgfm = brake / float_of(0x42C40000u);  // 98
        self->f13A0[axle] = brake;
        self->f13B4[axle] = mul_zr926(static_cast<float>(rec->f1A8[axle]), float_of(0x3DCCCCCDu));
        self->f13BC[axle] = mul_zr926(static_cast<float>(rec->f1AA[axle]), centi);
        const u32 whole = static_cast<u32>(gt::trunc_word(brake_kgfm));
        if (*slip_override != 0u) slip_setting = whole;
        if (slip_setting == 0u)
            self->f13C4[axle] = 0.0f;
        else
            self->f13C4[axle] = radius / brake;
        put(game, frame.at(0x50u + 4u * axle), whole);
    }

    self->f13A8 = mul_zr926(static_cast<float>(10u * rec->f17A), gravity);
    const Ptr<Object_089426C4_torque_curve> torque_curve = word(game, frame.at(0x160u)) + 0x4u;

    // Static suspension travel of the two axles.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const Ptr<Object_0893D6A4> spring = address_of(self->f360[axle]);
        const Ptr<Object_089426C4_source_v2> source = rec + axle;
        const float height = self->f60[axle];
        const float rate = spring->f10[1u];
        if (rate != 0.0f) spring->f10[0u] = mul_zr926(-self->f13D0[axle], 0.5f) / rate;
        const float compression = spring->f10[0u];
        spring->fC = add_zr926(self->f270.fA8[axle] - height, compression);
        float limit = height;
        const float bound = mul_zr926(static_cast<float>(source->f92), milli);
        const float change = compression - height;
        if (!(limit < bound)) limit = bound;
        const float reached = add_zr926(limit, change);
        spring->f0[1u] = reached;
        const s32 cap_mm = s16(rec->f58[axle].fE);
        const float cap = mul_zr926(static_cast<float>(cap_mm), milli);
        const float smaller = height < cap ? height : cap;
        if (cap_mm == 0 || smaller <= limit)
            spring->f0[0u] = reached;
        else
            spring->f0[0u] = add_zr926(smaller, change);
        const float maximum = spring->f44 / rate;
        const float rebound = add_zr926(compression, mul_zr926(static_cast<float>(source->f94), milli));
        spring->f8 = rebound;
        if (maximum < rebound) spring->f8 = maximum;
    }

    // Level the two axles' travel so both have the same span.
    {
        const float front = self->f360[0u].f8;
        const float rear = self->f360[1u].f8;
        const float front_end = self->f360[0u].fC;
        const float rear_end = self->f360[1u].fC;
        self->f360[0u].f4C = front;
        const float front_span = front_end - front;
        const float rear_span = rear_end - rear;
        self->f360[1u].f4C = rear;
        if (rear_span < front_span)
            self->f360[1u].f4C = rear - (front_span - rear_span);
        else if (front_span < rear_span)
            self->f360[0u].f4C = front - (rear_span - front_span);
    }
    // Speed at the engine's rev limit in the selected gear.
    {
        const u32 revs = self->f170.fCC;
        const float limit = mul_zr926(static_cast<float>(revs), float_of(0x3DD67750u)) /
                            self->f270.f80[self->f270.f10];
        self->f1360 = limit;
        if (float_of(0x43A6AAABu) < limit) self->f1360 = float_of(0x43A6AAABu);
    }
    {
        const float scaled = mul_zr926(self->f13A0[0u], self->f270.fB0[0u]);
        const float doubled = add_zr926(scaled, scaled);
        const float quadrupled = add_zr926(doubled, doubled);
        self->f13B0 = doubled;
        self->f13AC = self->f68 / quadrupled;
    }
    build_power_torque_summary(game, word(game, frame.at(0x15Cu)), frame.at(0x50u), word(game, frame.at(0x164u)));
    self->f1358 = float_at(game, frame.at(0x50u));
    self->f135C = mul_zr926(float_at(game, frame.at(0x54u)), gravity);
    if (func_0895BBA4(game, word(game, frame.at(0x158u))) != 0u) {
        const Ptr<Object_089426C4_gearbox> gearbox = word(game, frame.at(0x158u));
        const s32 wanted = static_cast<s32>(u16_at(game, frame.at(0x58u)));
        const s32 cap = static_cast<s32>(gearbox->f36) - 0x1F4;
        gearbox->f48 = static_cast<u32>(wanted < cap ? wanted : cap);
    }

    // Top speed: step up through the speeds while the drive force beats the resistance.
    if (func_0893EB40(game, word(game, frame.at(0x158u))) == 0u) {
        const s32 end_speed =
            gt::trunc_word(mul_zr926(self->f1360, float_of(0x40666666u)));  // 3.6, km/h
        const u32 speed_step = static_cast<u32>(end_speed / 500 + 1);
        float traction;
        const u32 driven = self->f270.f0;
        if (driven == 0u) {
            const float cosine = compute_sine(game, self->f1398[1u]);
            traction = mul_zr926(cosine, self->f137C[1u]);
        } else if (driven == 1u) {
            const float cosine = compute_sine(game, self->f1398[0u]);
            traction = mul_zr926(cosine, self->f137C[0u]);
        } else {
            const float front_cosine = compute_sine(game, self->f1398[0u]);
            const float front = mul_zr926(front_cosine, self->f137C[0u]);
            const float rear_cosine = compute_sine(game, self->f1398[1u]);
            const float rear = mul_zr926(rear_cosine, self->f137C[1u]);
            traction = mul_zr926(add_zr926(front, rear), 0.5f);
        }
        if (end_speed > 0) {
            u32 gear = 1u;
            Ptr<u16> shift_revs = word(game, frame.at(0x158u)) + 0x38u;
            u32 gear_entry = word(game, frame.at(0x158u)) + 0x4u;
            for (s32 speed = 0; speed < end_speed; speed = signed_of(static_cast<u32>(speed) + speed_step)) {
                const float metres_per_second = mul_zr926(static_cast<float>(speed), float_of(0x3E8E38E4u));
                local_4 = 1.0f;
                local_0 = mul_zr926(metres_per_second, float_at(game, gear_entry + 0x80u));
                scale_value_to_floor(game, word(game, frame.at(0x158u)), &local_0, &local_4);
                const s32 revs = gt::trunc_word(
                    mul_zr926(local_0, 60.0f) / float_of(0x40C90FDBu));
                const float throttle =
                    evaluate_curve_at_input(game, word(game, frame.at(0x15Cu)), local_0);
                const float engine_torque = apply_soft_limit_curve(game, word(game, frame.at(0x15Cu)), throttle, local_0);
                float drive = mul_zr926(traction, mul_zr926(engine_torque, float_at(game, gear_entry + 0x80u)));
                const float squared = mul_zr926(metres_per_second, metres_per_second);
                if (func_0895BBA4(game, word(game, frame.at(0x158u))) != 0u)
                    drive = mul_zr926(drive, local_4);
                const float front_load = add_zr926(mul_zr926(squared, self->f1404[0u]), self->f13CC);
                const float total_load = add_zr926(mul_zr926(squared, self->f1404[1u]), front_load);
                const float curve = evaluate_curve_at(game, address_of(torque_curve->f0), metres_per_second);
                const float rolling = mul_zr926(mul_zr926(curve, torque_curve->f148), total_load);
                float resistance;
                if (self->f52 == 8u) {
                    const float air_scale = func_08954AE0(game);
                    resistance = add_zr926(rolling, mul_zr926(mul_zr926(squared, self->f1400), air_scale));
                } else {
                    resistance = add_zr926(rolling, mul_zr926(squared, self->f1400));
                }
                if (resistance < drive) self->f1360 = metres_per_second;
                if (func_0895BBA4(game, word(game, frame.at(0x158u))) == 0u &&
                    gear < u8_at(game, word(game, frame.at(0x158u)) + 0x10u) &&
                    static_cast<s32>(*shift_revs) < revs) {
                    gear += 1u;
                    gear_entry += 4u;
                    ++shift_revs;
                }
            }
        }
    } else {
        self->f1360 = float_of(0x42480001u);  // 50.000004
    }
    const u32 final_setting = rec->f122;
    update_shift_light(game, self, final_setting, float_at(game, frame.at(0x50u)));
    self->f1368 = compute_performance_score(game, self, frame.at(0x50u));
    return 0u;
}

} // namespace gt::game
