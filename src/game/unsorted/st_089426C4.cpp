// Structured rewrites of functions from 089426C4 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a car's physics state (argument 0) from its parameter record (argument 1): geometry, suspension, engine and gear
// data, then finds the top speed. Argument 3 is handed to the sub-builders, t1 is the engine data, t2 goes to the torque helpers.
void func_089426C4(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 settings = 0x08CDE508u;
    constexpr u32 axle_shares = 0x08CDE050u;
    constexpr u32 slip_override = 0x08CDE04Cu;

    const u32 self = argument(ctx, 0);
    const u32 rec = argument(ctx, 1);
    const u32 option = argument(ctx, 3);
    const u32 engine_data = argument(ctx, 5);
    const u32 torque_mode = argument(ctx, 6);
    GuestFrame frame(ctx, 0x1C0u);
    put(rt, frame.at(0x160u), engine_data);
    put(rt, frame.at(0x164u), torque_mode);

    // The record's mode bytes and drivetrain kind.
    put8(rt, self + 0x53u, u8_at(rt, rec + 0x23u));
    put8(rt, self + 0x149Du, 4u);
    put8(rt, self + 0x52u, u8_at(rt, rec + 0x1u));
    put8(rt, self + 0x50u, 0u);
    u32 kind = u8_at(rt, rec + 0x3u);
    if (kind == 0u) {
        const u32 layout = u8_at(rt, rec + 0x128u);
        kind = layout == 3u ? 2u : (layout == 4u ? 3u : 1u);
    }
    put8(rt, self + 0x146Eu, kind);
    put8(rt, self + 0x140Eu, u8_at(rt, rec + 0xA8u));
    if (u8_at(rt, rec + 0x128u) >= 5u) put8(rt, rec + 0x128u, 0u);

    // Mass, and its percentage adjustment.
    put16(rt, self + 0x13E0u, u16_at(rt, rec + 0x20u));
    const s32 record_mass = s16_at(rt, rec + 0x20u);
    float mass = record_mass != 0 ? static_cast<float>(record_mass) : float_of(0x44960000u);  // 1200
    put_float(rt, self + 0x68u, mass);
    float power_scale = 1.0f;
    put(rt, frame.at(0x150u), u8_at(rt, settings + 0x19Au));
    put(rt, frame.at(0x154u), 0u);
    const u32 mass_percent = u8_at(rt, rec + 0x8u);
    if (mass_percent != 0u && mass_percent != 100u) {
        put(rt, frame.at(0x154u), 1u);
        power_scale = static_cast<float>(mass_percent) / 100.0f;
        const s32 scaled = s16_at(rt, self + 0x13E0u) * static_cast<s32>(mass_percent);
        put16(rt, self + 0x13E0u, static_cast<u32>(scaled / 100));
        mass = mul_zr926(power_scale, mass);
        put_float(rt, self + 0x68u, mass);
    }

    // Dimensions: millimetres and hundredths to metres.
    const float milli = float_of(0x3A83126Fu);  // 0.001
    const float centi = float_of(0x3C23D70Au);  // 0.01
    const float x_position = mul_zr926(static_cast<float>(s16_at(rt, rec + 0x12u)), milli);
    float front_share = mul_zr926(static_cast<float>(u8_at(rt, rec + 0x22u)), centi);  // read before the store
    put_float(rt, self + 0x0u, x_position);
    put_float(rt, self + 0x4u, mul_zr926(static_cast<float>(s16_at(rt, rec + 0x14u)), milli));
    const float wheelbase = mul_zr926(static_cast<float>(s16_at(rt, rec + 0x1Au)), milli);
    put_float(rt, self + 0x18u, wheelbase);

    // Ballast: extra mass at a position moves the balance and adds inertia.
    float ballast_inertia = 0.0f;
    if (u8_at(rt, rec + 0x5u) != 0u) {
        const float ballast = static_cast<float>(u8_at(rt, rec + 0x5u));
        const float ballast_share = mul_zr926(static_cast<float>(50 - s8_at(rt, rec + 0x6u)), centi);
        const float total = add_zr926(ballast, mass);
        put_float(rt, self + 0x68u, total);
        put16(rt, self + 0x13E0u, u16_at(rt, self + 0x13E0u) + u8_at(rt, rec + 0x5u));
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
        const float base = float_at(rt, self + 0x18u);
        const float rear_share = 1.0f - front_share;
        const float rear_arm = mul_zr926(front_share, base);
        const float x0 = float_at(rt, self + 0x0u);
        const float x1 = float_at(rt, self + 0x4u);
        const float front_arm = base - rear_arm;
        put_float(rt, self + 0x14u, rear_arm);
        const float shift = mul_zr926(front_arm - rear_arm, float_of(0xBF000000u));  // -0.5
        put_float(rt, self + 0x10u, front_arm);
        put_float(rt, self + 0x20u, rear_share);
        put_float(rt, self + 0x70u, shift);
        put_float(rt, self + 0x24u, front_share);
        put_float(rt, self + 0x0u, x0 - shift);
        put_float(rt, self + 0x4u, add_zr926(x1, shift));

        // Height, half tracks (less the offsets) and the centre of mass height.
        put_float(rt, self + 0x8u, mul_zr926(static_cast<float>(s16_at(rt, rec + 0x16u)), milli));
        const s32 front_track = s16_at(rt, rec + 0x1Cu) - 2 * s8_at(rt, rec + 0x96u);
        put_float(rt, self + 0x28u, mul_zr926(mul_zr926(static_cast<float>(front_track), milli), 0.5f));
        const s32 rear_track = s16_at(rt, rec + 0x1Eu) - 2 * s8_at(rt, rec + 0x97u);
        put_float(rt, self + 0x2Cu, mul_zr926(mul_zr926(static_cast<float>(rear_track), milli), 0.5f));
        put_float(rt, self + 0xCu, mul_zr926(static_cast<float>(s16_at(rt, rec + 0x18u)), milli));
    }

    // Driver weight.
    if (u8_at(rt, self + 0x270u) == 7u) {
        mass = add_zr926(mass, static_cast<float>(u8_at(rt, settings + 0x3u)));
        put_float(rt, self + 0x68u, mass);
    } else {
        const u32 weight = u8_at(rt, settings + 0x3u) + u8_at(rt, settings + 0x4u);
        put_float(rt, self + 0x68u, add_zr926(mass, static_cast<float>(weight)));
    }

    // The two sub-blocks at +0x170 and +0x270.
    put(rt, frame.at(0x15Cu), self + 0x170u);
    put(rt, frame.at(0x158u), self + 0x270u);
    call(rt, ctx, 0x0894C460u, {self + 0x170u, rec, 0u, option});
    call(rt, ctx, 0x0895077Cu, {rec, word(rt, frame.at(0x158u)), word(rt, frame.at(0x15Cu)), option});
    put_float(rt, self + 0x13E4u, static_cast<float>(u8_at(rt, rec + 0x112u)));
    put8(rt, self + 0x13E3u, u8_at(rt, rec + 0x11Cu));
    put8(rt, self + 0x146Du, u8_at(rt, rec + 0x15Au));

    // Each axle's half track is narrowed by the record's percentage setting.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 percent = u8_at(rt, rec + 0x1E4u + axle);
        const s32 width = s16_at(rt, rec + 0x30u + 2u * axle);
        if (percent == 0u || percent == 100u || width == 0) continue;
        const u32 at = self + 4u * axle;
        const float outer = mul_zr926(float_at(rt, at + 0x328u), 0.5f);
        const float half_track = float_at(rt, at + 0x28u);
        const float half_width = mul_zr926(mul_zr926(static_cast<float>(width), milli), 0.5f);
        const float edge = add_zr926(half_track, outer);
        const float excess = edge - half_width;
        if (half_width < edge) put_float(rt, at + 0x28u, half_track - excess);
    }

    {
        const float share = float_at(rt, self + 0x24u);
        const float other_share = 1.0f - share;
        const float front = float_at(rt, self + 0x28u);
        const float rear = float_at(rt, self + 0x2Cu);
        const float mean = add_zr926(mul_zr926(rear, other_share), mul_zr926(share, front));
        put_float(rt, self + 0x1Cu, add_zr926(mean, mean));
    }
    put_float(rt, self + 0x1470u, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x11Du)), centi));
    put_float(rt, self + 0x1474u, static_cast<float>(100 * s16_at(rt, rec + 0x11Eu)));
    call(rt, ctx, 0x0893C2C0u, {rec, self, static_cast<u32>(s16_at(rt, rec + 0x11Eu)) * 16u, 2u});

    // Steering speed limits (km/h settings, 50 when zero).
    {
        const u32 first = u8_at(rt, settings + 0x164u);
        const float first_speed = first != 0u ? static_cast<float>(first) : float_of(0x42480000u);  // 50
        put_float(rt, self + 0x134Cu, float_of(0x3FC90FDBu) / mul_zr926(first_speed, float_of(0x3E8E38E4u)));
        const u32 second = u8_at(rt, settings + 0x165u);
        const float second_speed = second != 0u ? static_cast<float>(second) : float_of(0x42480000u);
        put_float(rt, self + 0x1348u, 1.0f / mul_zr926(second_speed, float_of(0x3E8E38E4u)));
    }

    // The 24-entry gear table.
    for (u32 i = 0u; i < 24u; ++i) {
        u32 entry = u8_at(rt, rec + 0x1F0u + i);
        if (entry >= 3u) entry = 0u;
        put8(rt, self + 0x1330u + i, entry + 3u);
        put8(rt, self + 0x1318u + i, entry);
    }

    // The two tyre blocks: the rear one has its own data when the record says so.
    if (u8_at(rt, rec + 0x1E0u) != 0u) {
        call(rt, ctx, 0x08941D74u, {self, rec + 0x210u, 0u, option});
        call(rt, ctx, 0x08941D74u, {self, rec + 0x450u, 1u, option});
    } else {
        call(rt, ctx, 0x08941D74u, {self, rec + 0x210u, 0u, option});
        call(rt, ctx, 0x08941D74u, {self, rec + 0x210u, 1u, option});
    }

    // Per axle, the curve points (stored last first) and their interpolation tables.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 count = u8_at(rt, rec + 0x1CEu + axle);
        const u32 source = rec + 0x1D0u + 4u * axle;
        const u32 last_point = self + 0x45Cu + (count + 4u * axle) * 4u;
        for (u32 i = 0u; i < count; ++i) {
            const float ratio = static_cast<float>(u8_at(rt, source + 8u + i)) / float_of(0x43480000u);  // 200
            const s32 raw_angle = signed_of(0x80u - u8_at(rt, source + i));
            const float angle = mul_zr926(mul_zr926(static_cast<float>(raw_angle), float_of(0x3D8EFA35u)), float_of(0x3D000000u));
            put_float(rt, last_point - i * 4u, angle);
            put_float(rt, last_point - i * 4u + 0x20u, ratio);
        }
        call(rt, ctx, 0x08946734u,
             {self + 0x448u + 12u * axle, count, self + 0x460u + 16u * axle, self + 0x480u + 16u * axle, 0u, 0u});
    }

    for (u32 axle = 0u; axle < 2u; ++axle) put_float(rt, self + 0x4A0u + 4u * axle, float_of(0x4198C9EBu));
    // Spring force scales.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const float low = mul_zr926(static_cast<float>(u8_at(rt, settings + 0x108u)), float_of(0x42C40000u));  // 98
        const float high = mul_zr926(static_cast<float>(u8_at(rt, settings + 0x109u)), float_of(0x42C40000u));
        const float difference = high - low;
        put_float(rt, self + 0x1420u + 4u * axle, low - difference);
        put_float(rt, self + 0x1428u + 4u * axle,
                  difference / mul_zr926(float_at(rt, self + 0x328u + 4u * axle), float_of(0x46192000u)));  // 9800
    }

    // Two speed thresholds, optionally scaled by a percentage.
    put(rt, frame.at(0x50u), u8_at(rt, rec + 0x2Au));
    put(rt, frame.at(0x54u), u8_at(rt, rec + 0x2Bu));
    for (u32 i = 0u; i < 2u; ++i) {
        const s32 value = signed_of(word(rt, frame.at(0x50u + 4u * i)) + 0x384u);
        put_float(rt, self + 0x1350u + 4u * i, mul_zr926(static_cast<float>(value), milli));
    }
    const u32 threshold_percent = u8_at(rt, rec + 0xAu);
    if (threshold_percent != 0u && threshold_percent != 100u) {
        const float scale = mul_zr926(static_cast<float>(threshold_percent), centi);
        for (u32 i = 0u; i < 2u; ++i)
            put_float(rt, self + 0x1350u + 4u * i, mul_zr926(scale, float_at(rt, self + 0x1350u + 4u * i)));
    }

    // Aerodynamic drag and downforce.
    float drag;
    if (s16_at(rt, rec + 0x40u) != 0) {
        drag = mul_zr926(static_cast<float>(s16_at(rt, rec + 0x40u)) / float_of(0x461C4000u),  // 10000
                       mul_zr926(float_at(rt, word(rt, frame.at(0x160u)) + 0x29Cu), 0.5f));
    } else {
        drag = mul_zr926(mul_zr926(mul_zr926(float_at(rt, self + 0x8u), float_at(rt, self + 0xCu)),
                               float_at(rt, word(rt, frame.at(0x160u)) + 0x29Cu)),
                       0.5f);
    }
    put_float(rt, self + 0x13FCu, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x42u)), centi));
    put_float(rt, self + 0x1400u, mul_zr926(drag, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x42u)), centi)));
    put_float(rt, self + 0x1404u, mul_zr926(drag, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x43u)), centi)));
    put_float(rt, self + 0x1408u, mul_zr926(drag, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x44u)), centi)));

    // The optional extra aerodynamic device.
    const u32 device = u8_at(rt, rec + 0x4Cu);
    put8(rt, self + 0x140Fu, device);
    if (device != 0u) {
        put_float(rt, self + 0x1410u, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x4Du)), float_of(0x3E8E38E4u)));
        put_float(rt, self + 0x1414u, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x4Eu)), float_of(0x3E8E38E4u)));
        const u32 response = u8_at(rt, rec + 0x4Fu);
        put_float(rt, self + 0x1418u,
                  response != 0u ? 10.0f / static_cast<float>(response) : float_of(0x43960000u));  // 300
        const float force = mul_zr926(drag, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x50u)), centi));
        const u32 device_kind = u8_at(rt, self + 0x140Fu);
        put_float(rt, self + 0x141Cu, force);
        if (device_kind == 7u)
            put_float(rt, self + 0x141Cu,
                      mul_zr926(static_cast<float>(u8_at(rt, rec + 0x50u)), float_of(0x42C40000u)));  // 98
    } else {
        put(rt, self + 0x1410u, 0u);
        put(rt, self + 0x1414u, 0u);
        put(rt, self + 0x1418u, 0u);
        put(rt, self + 0x141Cu, 0u);
    }

    {
        const float downforce = add_zr926(float_at(rt, self + 0x1404u), float_at(rt, self + 0x1408u));
        const float extra = mul_zr926(mul_zr926(static_cast<float>(u8_at(rt, settings + 0xAu)), milli), downforce);
        put_float(rt, self + 0x1400u, add_zr926(float_at(rt, self + 0x1400u), extra));
        put8(rt, self + 0x146Cu, u8_at(rt, rec + 0x2Cu));
        put_float(rt, self + 0x1468u, mul_zr926(static_cast<float>(s8_at(rt, rec + 0x2Du)), centi));
        if (u8_at(rt, self + 0x52u) == 6u) put8(rt, self + 0x146Cu, 5u);
    }

    // Eleven of the record's bytes, gathered in the frame for the helper (the other bytes keep what the frame holds).
    put8(rt, frame.at(0x50u), u8_at(rt, rec + 0x1C0u));
    put8(rt, frame.at(0x51u), u8_at(rt, rec + 0x1C1u));
    put8(rt, frame.at(0x52u), u8_at(rt, rec + 0x1C2u));
    put8(rt, frame.at(0x53u), u8_at(rt, rec + 0x1C3u));
    put8(rt, frame.at(0x55u), u8_at(rt, rec + 0x1B8u));
    put8(rt, frame.at(0x58u), u8_at(rt, rec + 0x1BAu));
    put8(rt, frame.at(0x59u), u8_at(rt, rec + 0x1BBu));
    put8(rt, frame.at(0x5Au), u8_at(rt, rec + 0x1BCu));
    put8(rt, frame.at(0x5Cu), u8_at(rt, rec + 0x1BDu));
    put8(rt, frame.at(0x5Du), u8_at(rt, rec + 0x1BEu));
    put8(rt, frame.at(0x5Eu), u8_at(rt, rec + 0x1BFu));
    call(rt, ctx, 0x0894F1C8u,
         {self + 0x1430u, frame.at(0x50u), 0u, u8_at(rt, rec + 0x1C2u), u8_at(rt, rec + 0x1C3u), u8_at(rt, rec + 0x1B8u),
          u8_at(rt, rec + 0x1BAu), u8_at(rt, rec + 0x1BBu), u8_at(rt, rec + 0x1BCu), u8_at(rt, rec + 0x1BDu),
          u8_at(rt, rec + 0x1BEu), u8_at(rt, rec + 0x1BFu)});

    // Steering lock, raised to the record's minimum.
    {
        const float radians_per_degree = float_of(0x3C8EFA35u);
        put(rt, self + 0x1464u, 0u);
        put_float(rt, self + 0x78u, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x28u)), radians_per_degree));
        const u32 minimum = u8_at(rt, rec + 0x3Cu);
        float lock = float_at(rt, self + 0x78u);
        if (minimum != 0u && u8_at(rt, rec + 0x28u) < minimum) {
            put8(rt, self + 0x149Eu, 1u);
            lock = mul_zr926(static_cast<float>(minimum), radians_per_degree);
        } else {
            put8(rt, self + 0x149Eu, 0u);
        }
        put_float(rt, self + 0x7Cu, lock);
        put_float(rt, self + 0x80u, float_of(0x40FB53D1u) / lock);  // 2.5 pi / lock
    }
    // The three suspension geometry curves.
    call(rt, ctx, 0x0894161Cu,
         {self + 0x84u, self + 0x90u, self + 0xA8u, u8_at(rt, rec + 0x180u), rec + 0x184u, rec + 0x18Au});
    call(rt, ctx, 0x0894161Cu,
         {self + 0xC0u, self + 0xCCu, self + 0xE4u, u8_at(rt, rec + 0x182u), rec + 0x19Cu, rec + 0x1A2u});
    call(rt, ctx, 0x0894161Cu,
         {self + 0xFCu, self + 0x108u, self + 0x120u, u8_at(rt, rec + 0x181u), rec + 0x190u, rec + 0x196u});

    // Ackermann: the angles of the inner and outer wheels, in units of pi / 4.
    {
        const float base = float_at(rt, self + 0x18u);
        const float track = float_at(rt, self + 0x28u);
        const float inner = call_float(rt, ctx, 0x08B4A430u, {}, {base, base - track});
        put_float(rt, self + 0x138u, inner / float_of(0x3F490FDBu));
        const float outer = call_float(rt, ctx, 0x08B4A430u, {}, {base, add_zr926(base, track)});
        put_float(rt, self + 0x13Cu, outer / float_of(0x3F490FDBu));
    }
    // A fixed angle with its sine and cosine.
    if (u8_at(rt, rec + 0x29u) != 0u) {
        const float angle = mul_zr926(static_cast<float>(u8_at(rt, rec + 0x29u)), float_of(0x3AE4C388u));
        call(rt, ctx, 0x08B498ACu, {frame.at(0x4u), frame.at(0x0u)}, {angle});
        put_float(rt, self + 0x138Cu, angle);
        put_float(rt, self + 0x1394u, float_at(rt, frame.at(0x4u)));
        put_float(rt, self + 0x1390u, float_at(rt, frame.at(0x0u)));
    } else {
        put_float(rt, self + 0x1390u, 1.0f);
        put(rt, self + 0x138Cu, 0u);
        put(rt, self + 0x1394u, 0u);
    }

    // Per axle: camber, toe and the related curve value.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 source = rec + axle;
        const u32 state = self + 4u * axle;
        put_float(rt, state + 0x1398u,
                  mul_zr926(mul_zr926(static_cast<float>(s8_at(rt, source + 0x8Eu)), centi), float_of(0x3C8EFA35u)));
        const float camber = mul_zr926(mul_zr926(static_cast<float>(u8_at(rt, source + 0x88u)), float_of(0x3DCCCCCDu)),
                                     float_of(0xBC8EFA35u));
        put_float(rt, state + 0x136Cu, camber);
        const float toe = mul_zr926(static_cast<float>(s8_at(rt, source + 0x90u)), float_of(0x3C8EFA35u));
        put_float(rt, state + 0x1374u, toe);
        const float grip = call_float(rt, ctx, 0x089468C0u, {self + 0x448u + 12u * axle}, {camber});
        put_float(rt, state + 0x137Cu, grip);
        put_float(rt, state + 0x1384u, mul_zr926(static_cast<float>(u8_at(rt, source + 0x98u)), centi));
    }

    // Whether the two suspension blocks are limited.
    u32 limited = 0u;
    if (word(rt, frame.at(0x154u)) != 0u) {
        const u32 limit_mode = u8_at(rt, settings + 0x19Du);
        if (limit_mode == 1u)
            limited = 1u;
        else if (limit_mode == 2u)
            limited = power_scale < 1.0f ? 1u : 0u;
    }
    call(rt, ctx, 0x08941978u, {self + 0x360u, rec + 0x58u, limited}, {power_scale});
    call(rt, ctx, 0x08941978u, {self + 0x3D4u, rec + 0x70u, limited}, {power_scale});

    // Per wheel position vectors, built in the frame.
    const u32 wheels = u8_at(rt, self + 0x149Du);
    for (u32 i = 0u; i < wheels; ++i) {
        const u32 axle = i >> 1;
        const float across = float_at(rt, self + 0x28u + axle * 4u);
        put_float(rt, frame.at(0x10u + 4u * i), (i & 1u) != 0u ? across : -across);
        const float along = float_at(rt, self + 0x10u + axle * 4u);
        put_float(rt, frame.at(0x20u + 4u * i), i < 2u ? along : -along);
        put(rt, frame.at(0x30u + 4u * i), 0u);
        put_float(rt, frame.at(0x40u + 4u * i), float_at(rt, self + 0x3A0u + 116u * axle));
    }

    // Ratio of sprung mass after and before the percentage adjustment.
    float ratio = 1.0f;
    if (word(rt, frame.at(0x154u)) != 0u && s32_at(rt, frame.at(0x150u)) > 0) {
        float numerator = mul_zr926(power_scale, float_at(rt, self + 0x68u));
        float denominator = float_at(rt, self + 0x68u);
        for (u32 i = 0u; i < wheels; ++i) {
            const float unsprung = float_at(rt, frame.at(0x40u + 4u * i));
            numerator = numerator - unsprung;
            denominator = denominator - unsprung;
        }
        ratio = numerator / denominator;
        const u32 strength = power_scale >= 1.0f ? u8_at(rt, settings + 0x19Bu) : u8_at(rt, settings + 0x19Cu);
        if (strength == 0u)
            ratio = 1.0f;
        else if (strength != 100u)
            ratio = add_zr926(mul_zr926(static_cast<float>(strength) / 100.0f, ratio - 1.0f), 1.0f);
    }
    for (u32 i = 0u; i < wheels; ++i) {
        put_float(rt, self + 0x30u + 4u * i, float_at(rt, frame.at(0x10u + 4u * i)));
        put_float(rt, self + 0x40u + 4u * i, float_at(rt, frame.at(0x20u + 4u * i)));
    }

    // The three moments of inertia.
    const u32 record_inertia = u8_at(rt, rec + 0x24u);
    const u32 third_percent = u8_at(rt, settings + 0x1A0u);
    const u32 first_percent = u8_at(rt, settings + 0x19Eu);
    const u32 second_percent = u8_at(rt, settings + 0x19Fu);
    float inertia = float_of(0x45BB8000u);  // 6000
    if (record_inertia != 0u) inertia = mul_zr926(static_cast<float>(record_inertia), 100.0f);

    float first_inertia = inertia;
    if (first_percent != 0u) first_inertia = mul_zr926(inertia, static_cast<float>(first_percent) / 100.0f);
    if (word(rt, frame.at(0x154u)) != 0u && s32_at(rt, frame.at(0x150u)) > 0)
        first_inertia = call_float(rt, ctx, 0x089424ECu, {self, frame.at(0x10u), frame.at(0x20u), frame.at(0x40u)},
                                   {ratio, first_inertia});
    if (u8_at(rt, rec + 0x5u) != 0u) first_inertia = add_zr926(first_inertia, ballast_inertia);
    put_float(rt, self + 0x140u, first_inertia);
    put_float(rt, self + 0x14Cu, 1.0f / first_inertia);

    float second_inertia = inertia;
    if (second_percent != 0u) second_inertia = mul_zr926(inertia, static_cast<float>(second_percent) / 100.0f);
    if (word(rt, frame.at(0x154u)) != 0u && s32_at(rt, frame.at(0x150u)) >= 2)
        second_inertia = call_float(rt, ctx, 0x089424ECu, {self, frame.at(0x20u), frame.at(0x30u), frame.at(0x40u)},
                                    {ratio, second_inertia});
    {
        const float front_arm = float_at(rt, self + 0x10u);
        const float rear_arm = float_at(rt, self + 0x14u);
        put_float(rt, self + 0x144u, second_inertia);
        put_float(rt, self + 0x150u, front_arm / second_inertia);
        put_float(rt, self + 0x154u, rear_arm / second_inertia);
    }

    float third_inertia = inertia;
    if (third_percent != 0u) third_inertia = mul_zr926(inertia, static_cast<float>(third_percent) / 100.0f);
    if (word(rt, frame.at(0x154u)) != 0u && s32_at(rt, frame.at(0x150u)) >= 3)
        third_inertia = call_float(rt, ctx, 0x089424ECu, {self, frame.at(0x10u), frame.at(0x30u), frame.at(0x40u)},
                                   {ratio, third_inertia});
    {
        const float front_track = float_at(rt, self + 0x28u);
        const float rear_track = float_at(rt, self + 0x2Cu);
        put_float(rt, self + 0x148u, third_inertia);
        put_float(rt, self + 0x158u, front_track / third_inertia);
        put_float(rt, self + 0x15Cu, rear_track / third_inertia);
    }

    // Roll centre heights.
    const float gravity = float_of(0x411CCCCDu);  // 9.8
    const u32 device_kind = u8_at(rt, self + 0x140Fu);
    const s32 front_height_mm = s16_at(rt, rec + 0x9Au);
    const float front_height = mul_zr926(static_cast<float>(front_height_mm), milli);
    put_float(rt, self + 0x60u, front_height);
    const s32 rear_height_mm = s16_at(rt, rec + 0x9Cu);
    const float rear_height = mul_zr926(static_cast<float>(rear_height_mm), milli);
    put_float(rt, self + 0x64u, rear_height);
    if (device_kind == 7u) {
        float difference = front_height - rear_height;
        if (difference < 0.0f) difference = -difference;
        if (float_of(0x3CF5C28Fu) < difference) {  // 0.03
            put_float(rt, self + 0x141Cu, 0.0f);
            put8(rt, self + 0x140Fu, 0u);
        }
    }
    const float roll_height = add_zr926(mul_zr926(float_at(rt, self + 0x60u), float_at(rt, self + 0x24u)),
                                        mul_zr926(float_at(rt, self + 0x64u), float_at(rt, self + 0x20u)));
    put(rt, self + 0x74u, 0u);
    put_float(rt, self + 0x5Cu, roll_height);

    float half_height;
    {
        u32 extra_height_mm = u8_at(rt, rec + 0x27u);
        if (u8_at(rt, settings + 0x15Fu) != 0u) extra_height_mm = 5u * extra_height_mm;
        const float extra = mul_zr926(static_cast<float>(extra_height_mm), milli);
        const float height = add_zr926(extra, roll_height);
        put_float(rt, self + 0x13F8u, extra);
        half_height = mul_zr926(height, 0.5f);
        const float track = float_at(rt, self + 0x1Cu);
        if (track > 0.0f)
            put_float(rt, self + 0x54u, half_height / track);
        else
            put_float(rt, self + 0x54u, 0.0f);
    }

    // Weight and the sprung part of it on each axle.
    {
        const float base = float_at(rt, self + 0x18u);
        const float pitch = half_height / base;
        const float total_mass = float_at(rt, self + 0x68u);
        const float rear_share = float_at(rt, self + 0x20u);
        const float share = float_at(rt, self + 0x24u);
        const float sprung = add_zr926(total_mass, mul_zr926(add_zr926(float_at(rt, self + 0x3A0u), float_at(rt, self + 0x414u)), -2.0f));
        put_float(rt, self + 0x13CCu, mul_zr926(total_mass, gravity));
        put_float(rt, self + 0x58u, pitch);
        if (sprung > 0.0f) {
            const float sprung_part = sprung / total_mass;
            const float weight = mul_zr926(sprung, gravity);
            const float rear_weight = mul_zr926(weight, rear_share);
            const float front_weight = mul_zr926(weight, share);
            const float front_unsprung = float_at(rt, self + 0x3A4u);
            const float rear_unsprung = float_at(rt, self + 0x418u);
            const float roll = mul_zr926(float_at(rt, self + 0x54u), sprung);
            put_float(rt, self + 0x6Cu, sprung);
            const float front_load = add_zr926(front_weight, add_zr926(front_unsprung, front_unsprung));
            const float rear_load = add_zr926(rear_weight, add_zr926(rear_unsprung, rear_unsprung));
            put_float(rt, self + 0x54u, roll);
            put_float(rt, self + 0x13D8u, front_load);
            put_float(rt, self + 0x13DCu, rear_load);
            put_float(rt, self + 0x13D0u, front_weight);
            put_float(rt, self + 0x13D4u, rear_weight);
            put_float(rt, self + 0x58u, mul_zr926(sprung_part, pitch));
            put_float(rt, self + 0x13E8u, static_cast<float>(u8_at(rt, rec + 0x38u)));
            put_float(rt, self + 0x13ECu, static_cast<float>(u8_at(rt, rec + 0x39u)));
            const s32 rated_mass = s16_at(rt, rec + 0x3Au);
            float rear_reference = rear_load;
            float front_reference = front_load;
            if (rated_mass != 0) {
                const float rated_weight = mul_zr926(static_cast<float>(rated_mass), gravity);
                rear_reference = mul_zr926(rated_weight, rear_share);
                front_reference = mul_zr926(rated_weight, share);
            }
            put_float(rt, self + 0x13F4u, 2.0f / rear_reference);
            put_float(rt, self + 0x13F0u, 2.0f / front_reference);
        }
    }

    call(rt, ctx, 0x089418ACu, {static_cast<u32>(front_height_mm), self, static_cast<u32>(rear_height_mm)});
    call(rt, ctx, 0x0895EDA0u, {self, frame.at(0x8u)});
    call(rt, ctx, 0x089419D8u,
         {self + 0x360u, rec + 0x58u, u8_at(rt, rec + 0x8Cu), u8_at(rt, rec + 0x9Eu), option},
         {float_at(rt, frame.at(0x8u))});
    call(rt, ctx, 0x089419D8u,
         {self + 0x3D4u, rec + 0x70u, u8_at(rt, rec + 0x8Du), u8_at(rt, rec + 0x9Eu), option},
         {float_at(rt, frame.at(0xCu))});

    // Inverse effective masses for impulses at the two axles.
    {
        const float front_arm = float_at(rt, self + 0x10u);
        const float rear_arm = float_at(rt, self + 0x14u);
        const float total_mass = float_at(rt, self + 0x68u);
        const float step = mul_zr926(static_cast<float>(u8_at(rt, settings + 0x7u)), centi);
        const float rear_sum = add_zr926(second_inertia, mul_zr926(rear_arm, mul_zr926(total_mass, rear_arm)));
        const float front_sum = add_zr926(second_inertia, mul_zr926(front_arm, mul_zr926(total_mass, front_arm)));
        put_float(rt, self + 0x16Cu, step / rear_arm);
        put_float(rt, self + 0x160u, step / front_sum);
        put_float(rt, self + 0x164u, step / rear_sum);
        put_float(rt, self + 0x168u, step / front_arm);
    }
    call(rt, ctx, 0x08942548u, {self, 0xFFFFFFFFu, option});

    // Per axle: the drive force available and the wheel lock-up terms.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 state = self + 4u * axle;
        const u32 tyre = call(rt, ctx, 0x0894268Cu, {self, 2u * axle, 0u});
        u32 slip_setting = u8_at(rt, rec + 0x178u + axle);
        const float friction = float_at(rt, tyre + 0x8u);
        const float friction_gain = float_at(rt, tyre + 0x16Cu);
        const float grip = float_at(rt, state + 0x137Cu);
        const float threshold = float_at(rt, state + 0x1350u);
        float force;
        if (axle == 1u && u8_at(rt, axle_shares + 2u) != 1u) {
            const float previous = static_cast<float>(signed_of(10u * word(rt, frame.at(0x50u))));
            const float rear_twice = add_zr926(float_at(rt, self + 0x418u), float_at(rt, self + 0x418u));
            const float rear_half = mul_zr926(add_zr926(float_at(rt, self + 0x13D4u), rear_twice), 0.5f);
            float transfer = mul_zr926(previous, gravity);
            transfer = mul_zr926(transfer, float_at(rt, self + 0x320u));
            transfer = mul_zr926(transfer, rear_half);
            force = transfer / mul_zr926(float_at(rt, self + 0x13CCu), 0.5f);
        } else {
            float load;
            if (axle == 0u)
                load = mul_zr926(float_at(rt, self + 0x13CCu), 0.5f);
            else
                load = add_zr926(mul_zr926(float_at(rt, state + 0x13D0u), 0.5f), float_at(rt, self + 0x3A4u + 0x74u * axle));
            const float relative_load = load / float_at(rt, state + 0x328u);
            const float curve = call_float(rt, ctx, 0x089467ACu, {tyre + 0x224u}, {relative_load});
            float product = mul_zr926(load, friction);
            product = mul_zr926(friction_gain, product);
            product = mul_zr926(grip, product);
            product = mul_zr926(threshold, product);
            force = mul_zr926(curve, product);
        }
        const float radius = float_at(rt, state + 0x318u);
        const float torque = mul_zr926(force, radius);
        const float torque_share = static_cast<float>(u8_at(rt, axle_shares + axle)) / 100.0f;
        const float brake = mul_zr926(torque, torque_share);
        const float brake_kgfm = brake / float_of(0x42C40000u);  // 98
        put_float(rt, state + 0x13A0u, brake);
        put_float(rt, state + 0x13B4u,
                  mul_zr926(static_cast<float>(u8_at(rt, rec + 0x1A8u + axle)), float_of(0x3DCCCCCDu)));
        put_float(rt, state + 0x13BCu, mul_zr926(static_cast<float>(u8_at(rt, rec + 0x1AAu + axle)), centi));
        const u32 whole = static_cast<u32>(gt::trunc_word(brake_kgfm));
        if (u8_at(rt, slip_override) != 0u) slip_setting = whole;
        if (slip_setting == 0u)
            put(rt, state + 0x13C4u, 0u);
        else
            put_float(rt, state + 0x13C4u, radius / brake);
        put(rt, frame.at(0x50u + 4u * axle), whole);
    }

    put_float(rt, self + 0x13A8u, mul_zr926(static_cast<float>(10u * u8_at(rt, rec + 0x17Au)), gravity));
    const u32 torque_curve = word(rt, frame.at(0x160u)) + 0x4u;

    // Static suspension travel of the two axles.
    for (u32 axle = 0u; axle < 2u; ++axle) {
        const u32 state = self + 4u * axle;
        const u32 spring = self + 0x360u + 0x74u * axle;
        const u32 source = rec + axle;
        const float height = float_at(rt, state + 0x60u);
        const float rate = float_at(rt, spring + 0x14u);
        if (rate != 0.0f) put_float(rt, spring + 0x10u, mul_zr926(-float_at(rt, state + 0x13D0u), 0.5f) / rate);
        const float compression = float_at(rt, spring + 0x10u);
        put_float(rt, spring + 0xCu, add_zr926(float_at(rt, state + 0x318u) - height, compression));
        float limit = height;
        const float bound = mul_zr926(static_cast<float>(u8_at(rt, source + 0x92u)), milli);
        const float change = compression - height;
        if (!(limit < bound)) limit = bound;
        const float reached = add_zr926(limit, change);
        put_float(rt, spring + 0x4u, reached);
        const s32 cap_mm = s16_at(rt, rec + 0x66u + 0x18u * axle);
        const float cap = mul_zr926(static_cast<float>(cap_mm), milli);
        const float smaller = height < cap ? height : cap;
        if (cap_mm == 0 || smaller <= limit)
            put_float(rt, spring, reached);
        else
            put_float(rt, spring, add_zr926(smaller, change));
        const float maximum = float_at(rt, spring + 0x44u) / rate;
        const float rebound = add_zr926(compression, mul_zr926(static_cast<float>(u8_at(rt, source + 0x94u)), milli));
        put_float(rt, spring + 0x8u, rebound);
        if (maximum < rebound) put_float(rt, spring + 0x8u, maximum);
    }

    // Level the two axles' travel so both have the same span.
    {
        const float front = float_at(rt, self + 0x368u);
        const float rear = float_at(rt, self + 0x3DCu);
        const float front_end = float_at(rt, self + 0x36Cu);
        const float rear_end = float_at(rt, self + 0x3E0u);
        put_float(rt, self + 0x3ACu, front);
        const float front_span = front_end - front;
        const float rear_span = rear_end - rear;
        put_float(rt, self + 0x420u, rear);
        if (rear_span < front_span)
            put_float(rt, self + 0x420u, rear - (front_span - rear_span));
        else if (front_span < rear_span)
            put_float(rt, self + 0x3ACu, front - (rear_span - front_span));
    }
    // Speed at the engine's rev limit in the selected gear.
    {
        const u32 revs = u16_at(rt, self + 0x23Cu);
        const float limit = mul_zr926(static_cast<float>(revs), float_of(0x3DD67750u)) /
                            float_at(rt, self + 0x2F0u + u8_at(rt, self + 0x280u) * 4u);
        put_float(rt, self + 0x1360u, limit);
        if (float_of(0x43A6AAABu) < limit) put_float(rt, self + 0x1360u, float_of(0x43A6AAABu));
    }
    {
        const float scaled = mul_zr926(float_at(rt, self + 0x13A0u), float_at(rt, self + 0x320u));
        const float doubled = add_zr926(scaled, scaled);
        const float quadrupled = add_zr926(doubled, doubled);
        put_float(rt, self + 0x13B0u, doubled);
        put_float(rt, self + 0x13ACu, float_at(rt, self + 0x68u) / quadrupled);
    }
    call(rt, ctx, 0x0894CA04u, {word(rt, frame.at(0x15Cu)), frame.at(0x50u), word(rt, frame.at(0x164u))});
    put_float(rt, self + 0x1358u, float_at(rt, frame.at(0x50u)));
    put_float(rt, self + 0x135Cu, mul_zr926(float_at(rt, frame.at(0x54u)), gravity));
    if (call(rt, ctx, 0x0895BBA4u, {word(rt, frame.at(0x158u))}) != 0u) {
        const u32 gearbox = word(rt, frame.at(0x158u));
        const s32 wanted = static_cast<s32>(u16_at(rt, frame.at(0x58u)));
        const s32 cap = static_cast<s32>(u16_at(rt, gearbox + 0x36u)) - 0x1F4;
        put16(rt, gearbox + 0x48u, static_cast<u32>(wanted < cap ? wanted : cap));
    }

    // Top speed: step up through the speeds while the drive force beats the resistance.
    if (call(rt, ctx, 0x0893EB40u, {word(rt, frame.at(0x158u))}) == 0u) {
        const s32 end_speed =
            gt::trunc_word(mul_zr926(float_at(rt, self + 0x1360u), float_of(0x40666666u)));  // 3.6, km/h
        const u32 speed_step = static_cast<u32>(end_speed / 500 + 1);
        float traction;
        const u32 driven = u8_at(rt, self + 0x270u);
        if (driven == 0u) {
            const float cosine = call_float(rt, ctx, 0x08B499B8u, {}, {float_at(rt, self + 0x139Cu)});
            traction = mul_zr926(cosine, float_at(rt, self + 0x1380u));
        } else if (driven == 1u) {
            const float cosine = call_float(rt, ctx, 0x08B499B8u, {}, {float_at(rt, self + 0x1398u)});
            traction = mul_zr926(cosine, float_at(rt, self + 0x137Cu));
        } else {
            const float front_cosine = call_float(rt, ctx, 0x08B499B8u, {}, {float_at(rt, self + 0x1398u)});
            const float front = mul_zr926(front_cosine, float_at(rt, self + 0x137Cu));
            const float rear_cosine = call_float(rt, ctx, 0x08B499B8u, {}, {float_at(rt, self + 0x139Cu)});
            const float rear = mul_zr926(rear_cosine, float_at(rt, self + 0x1380u));
            traction = mul_zr926(add_zr926(front, rear), 0.5f);
        }
        if (end_speed > 0) {
            u32 gear = 1u;
            u32 shift_revs = word(rt, frame.at(0x158u)) + 0x38u;
            u32 gear_entry = word(rt, frame.at(0x158u)) + 0x4u;
            for (s32 speed = 0; speed < end_speed; speed = signed_of(static_cast<u32>(speed) + speed_step)) {
                const float metres_per_second = mul_zr926(static_cast<float>(speed), float_of(0x3E8E38E4u));
                put_float(rt, frame.at(0x4u), 1.0f);
                put_float(rt, frame.at(0x0u), mul_zr926(metres_per_second, float_at(rt, gear_entry + 0x80u)));
                call(rt, ctx, 0x0895BBD8u, {word(rt, frame.at(0x158u)), frame.at(0x0u), frame.at(0x4u)});
                const s32 revs = gt::trunc_word(
                    mul_zr926(float_at(rt, frame.at(0x0u)), 60.0f) / float_of(0x40C90FDBu));
                const float throttle =
                    call_float(rt, ctx, 0x0894BF60u, {word(rt, frame.at(0x15Cu)), word(rt, frame.at(0x164u))},
                               {float_at(rt, frame.at(0x0u))});
                const float engine_torque = call_float(rt, ctx, 0x0894BFF4u, {word(rt, frame.at(0x15Cu))},
                                                       {throttle, float_at(rt, frame.at(0x0u))});
                float drive = mul_zr926(traction, mul_zr926(engine_torque, float_at(rt, gear_entry + 0x80u)));
                const float squared = mul_zr926(metres_per_second, metres_per_second);
                if (call(rt, ctx, 0x0895BBA4u, {word(rt, frame.at(0x158u))}) != 0u)
                    drive = mul_zr926(drive, float_at(rt, frame.at(0x4u)));
                const float front_load = add_zr926(mul_zr926(squared, float_at(rt, self + 0x1404u)), float_at(rt, self + 0x13CCu));
                const float total_load = add_zr926(mul_zr926(squared, float_at(rt, self + 0x1408u)), front_load);
                const float curve = call_float(rt, ctx, 0x089467ACu, {torque_curve}, {metres_per_second});
                const float rolling = mul_zr926(mul_zr926(curve, float_at(rt, torque_curve + 0x148u)), total_load);
                float resistance;
                if (u8_at(rt, self + 0x52u) == 8u) {
                    const float air_scale = call_float(rt, ctx, 0x08954AE0u);
                    resistance = add_zr926(rolling, mul_zr926(mul_zr926(squared, float_at(rt, self + 0x1400u)), air_scale));
                } else {
                    resistance = add_zr926(rolling, mul_zr926(squared, float_at(rt, self + 0x1400u)));
                }
                if (resistance < drive) put_float(rt, self + 0x1360u, metres_per_second);
                if (call(rt, ctx, 0x0895BBA4u, {word(rt, frame.at(0x158u))}) == 0u &&
                    gear < u8_at(rt, word(rt, frame.at(0x158u)) + 0x10u) &&
                    static_cast<s32>(u16_at(rt, shift_revs)) < revs) {
                    gear += 1u;
                    gear_entry += 4u;
                    shift_revs += 2u;
                }
            }
        }
    } else {
        put_float(rt, self + 0x1360u, float_of(0x42480001u));  // 50.000004
    }
    const u32 final_setting = u8_at(rt, rec + 0x122u);
    call(rt, ctx, 0x08957044u, {self, final_setting}, {float_at(rt, frame.at(0x50u))});
    put_float(rt, self + 0x1368u, call_float(rt, ctx, 0x08948D04u, {self, frame.at(0x50u)}));
    give(ctx, 0u);
}

} // namespace st_089426C4
} // namespace gt::game

GT_DECOMP(0x089426C4u, gt::game::st_089426C4::func_089426C4, gt::ReturnKind::Word);
