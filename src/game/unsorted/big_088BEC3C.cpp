// Big function 0x088BEC3C (a0 = a vehicle-follower object, answers a float "blend" in f0): one step of a path-following state machine
// over a keyed track (the provider at +0x1C, 0x40-byte points whose key float sits at +0x14) held by the state block at +0x24.
//   * state byte +0x10 == 4 answers 1.0 at once; otherwise +0x96 of the state is cleared and the track's point count and length are
//     read through 0x088C50B8 / the provider's virtual +0x14;
//   * the state's point index (byte +0x11) is moved by one in the direction the first float of the world entry (0x088DF13C of
//     self +8 / +0xC) says (0x088BE160 rebuilds the state after a move; a wrap to 0 / count is handled);
//   * with a valid index the next point (0x088C5324) and the target speed (0x088BD288 over the world, the path record at +0x18 and the
//     follower at +0x14) give the blend: f21 is the distance budget (path record scaled, plus bonuses by the state's flags), and
//     the squared distance to the point is tested against it: inside, the state byte +0x12 (3 / 4) and +0x96 (2) are set and the blend
//     is 1.0; outside, +0x96 = 1 when the distance minus the budget is under the margin and the blend is the ratio inside the margin;
//   * state byte +0x10 != 3 scales the blend by the path record's +0x40 (weighted by the world's +0x57C / +0x580).
// v0 is untouched; the result is f0.
#include "decomp_registry.hpp"
#include "gt/game/hot_common.hpp"
#include "guest_call.hpp"

#include <bit>
#include <cstdint>

namespace gt::game {
namespace big_088BEC3C {
namespace {

using namespace gt::game::hot;
using psprecomp::AllegrexContext;
using psprecomp::Runtime;
using u32 = std::uint32_t;
using s32 = std::int32_t;

constexpr u32 kIterInit = 0x088C50B8u;    // (iterator *, provider, key): count and base through the provider's virtual +0x50
constexpr u32 kPointAt = 0x088C50C4u;     // (iterator *, index): base + index * 0x40
constexpr u32 kWorldEntry = 0x088DF13Cu;  // (world, index): the entry whose first float is read
constexpr u32 kStep = 0x088BE160u;        // (self): rebuilds the state after the index moved
constexpr u32 kNextPoint = 0x088C5324u;   // (iterator *, index): the next usable point index
constexpr u32 kBlendAdjust = 0x088BEB4Cu; // (self, point index), f12
constexpr u32 kPhase = 0x088B1A0Cu;       // (holder): the phase word
constexpr u32 kSpeed = 0x088BD288u;       // (point, self + 4, path record, follower, mode), f12, f13: a float
constexpr u32 kPointScale = 0x088BD23Cu;  // (point), f12: a float
constexpr u32 kTwo = 0x088C4A30u;         // (self): 2.0
constexpr u32 kHolderLookup = 0x088B29FCu; // (holder, index)
constexpr u32 kPercent = 0x088C4A08u;     // (self): 0..100
constexpr u32 kPercentScale = 0x088C4B30u; // (self, percent): a float
constexpr u32 kSqrt = 0x08B49D7Cu;        // f12 -> f0: sqrt, 0 for a negative

float float_at(Runtime &rt, u32 address) { return std::bit_cast<float>(word(rt, address)); }
u32 byte_at(Runtime &rt, u32 address) { return rt.memory().load8(address); }
s32 signed_byte(Runtime &rt, u32 address) { return static_cast<std::int8_t>(rt.memory().load8(address)); }
void put_byte(Runtime &rt, u32 address, u32 value) { rt.memory().store8(address, static_cast<std::uint8_t>(value)); }

void func_088BEC3C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x50u);
    const u32 self = ctx.gpr[4];
    const u32 pair = self + 4u;  // s3: +0 the vehicle, +4 the world, +8 / +0xC the world table and index
    const u32 state = word(rt, self + 0x24u);
    const u32 record = word(rt, self + 0x18u);
    const u32 iterator = frame.at(0u);
    const u32 mode = byte_at(rt, state + 0x10u);
    put_byte(rt, state + 0x96u, 0u);
    if (mode == 4u) {
        ctx.fpr[0] = 1.0f;
        return;
    }
    const u32 provider = word(rt, self + 0x1Cu);
    call_guest(rt, ctx, kIterInit, {iterator, provider, mode}, {});
    const u32 count = word(rt, iterator);
    const float length = call_guest(rt, ctx, word(rt, word(rt, provider) + 0x14u), {provider}, {}).f0;
    const u32 entry = call_guest(rt, ctx, kWorldEntry, {word(rt, pair + 8u), word(rt, pair + 0xCu)}, {}).v0;
    float along = float_at(rt, entry);
    const u32 index = byte_at(rt, state + 0x11u);
    u32 current = index;
    bool step = false;
    bool settled = false;  // reached BEDB0 with the index in the state byte
    if (index == 0u) {
        if (!(along <= length * 0.5f)) {
            put_byte(rt, state + 0x11u, count);
            step = true;
        }
    }
    if (!step) {
        bool in_range = static_cast<s32>(current) < static_cast<s32>(count);
        if (!in_range) {
            current = index;
        } else {
            const u32 point = call_guest(rt, ctx, kPointAt, {iterator, current}, {}).v0;
            const float key = float_at(rt, point + 0x14u);
            if (!(along < key)) {
                put_byte(rt, state + 0x11u, byte_at(rt, state + 0x11u) + 1u);
                step = true;
            } else {
                current = byte_at(rt, state + 0x11u);
            }
        }
        if (!step) {
            bool go_78 = count != current;
            if (!go_78) {
                if (!(length * 0.5f <= along)) {
                    put_byte(rt, state + 0x11u, 0u);
                    settled = true;
                    current = 0u;
                }
            }
            if (!settled) {
                if (current != 0u) {
                    const u32 point = call_guest(rt, ctx, kPointAt, {iterator, current - 1u}, {}).v0;
                    const float key = float_at(rt, point + 0x14u);
                    if (key <= along) {
                        current = byte_at(rt, state + 0x11u);
                    } else {
                        put_byte(rt, state + 0x11u, byte_at(rt, state + 0x11u) - 1u);
                        step = true;
                    }
                } else {
                    current = index;
                }
            }
        }
    }
    if (step) {
        call_guest(rt, ctx, kStep, {self}, {});
        current = byte_at(rt, state + 0x11u);
    }
    u32 slot = current & 0xFFu;
    if (count == slot) slot = 0u;
    const u32 flag = byte_at(rt, state + 0x13u);
    const float reach = float_at(rt, state + 0x1Cu);
    const u32 s5 = call_guest(rt, ctx, kNextPoint, {iterator, slot}, {}).v0;
    float f2 = 1.0f;  // the blend
    u32 world = word(rt, pair + 4u);
    if (((byte_at(rt, state + 0x12u) - 3u) & 0xFFu) < 2u) {
        put_byte(rt, state + 0x96u, 2u);
    } else if (flag != 0u && reach < float_at(rt, world + 0x6C4u)) {
        const s32 kind = signed_byte(rt, world + 3u);
        const float f21_record = float_at(rt, record);
        float f0 = float_at(rt, record + 4u);
        if (kind == 0) f0 = 1.0f;
        const u32 follower = word(rt, self + 0x14u);
        if (byte_at(rt, follower + 0xFu) != 0u && kind == 2 && byte_at(rt, state + 0xA5u) == 0u) {
            f0 = call_guest(rt, ctx, kBlendAdjust, {self, s5}, {f0}).f0;
            world = word(rt, pair + 4u);
        }
        const float f23 = f0 * f21_record;
        float f21 = float_at(rt, world + 0x6C4u);
        const u32 s4 = call_guest(rt, ctx, kPointAt, {iterator, s5}, {}).v0;
        const u32 phase = call_guest(rt, ctx, kPhase, {word(rt, self)}, {}).v0;
        u32 phase_mode = 1u;
        if (phase != 2u) phase_mode = (phase ^ 3u) != 0u ? 0u : 2u;
        float f20 = call_guest(rt, ctx, kSpeed, {s4, pair, record, follower, phase_mode}, {f21, reach}).f0;
        world = word(rt, pair + 4u);
        if (signed_byte(rt, world + 3u) != 2 && byte_at(rt, world + 0xEu) == 0u) f20 = f20 + float_at(rt, world + 0x6C4u);
        const u32 target = call_guest(rt, ctx, kPointAt, {iterator, s5}, {}).v0;
        const float f24 = call_guest(rt, ctx, kPointScale, {target}, {f20}).f0;
        if (1.0f < f23) {
            f21 = f24 / f23;
        } else {
            f21 = f24;
            if (float_at(rt, record + 4u) < 1.0f && byte_at(rt, word(rt, self + 0x14u) + 1u) != 0u) {
                float inverse = 1.0f / (f23 + f23);
                inverse = inverse + 0.5f;
                f21 = f24 * inverse;
            }
        }
        world = word(rt, pair + 4u);
        if (signed_byte(rt, world + 3u) == 2) {
            const float two = call_guest(rt, ctx, kTwo, {self}, {}).f0;
            const float boost = static_cast<float>(static_cast<s32>(byte_at(rt, state + 0x50u)));
            f21 = f21 + two * boost;
            const bool to_percent = static_cast<std::int16_t>(rt.memory().load16(state + 0xCu)) != 0 ||
                                    float_at(rt, state + 0x44u) <= 0.0f;
            if (!to_percent) {
                const s32 holder_index = signed_byte(rt, state + 0x51u);
                f21 = f21 + 10.0f;
                if (holder_index != -1) {
                    const u32 holder = call_guest(rt, ctx, kHolderLookup, {word(rt, self), static_cast<u32>(holder_index)}, {}).v0;
                    if (holder != 0u) {
                        const u32 inner = word(rt, holder + 0x28u);
                        if (!(float_at(rt, inner + 0x44u) <= 0.0f)) f21 = f21 + 8.0f;
                    }
                }
            } else {
                const u32 flags = rt.memory().load16(state + 0x48u);
                if ((flags & 3u) == 0u && (flags & 0x3Eu) != 0u) {
                    const u32 percent = call_guest(rt, ctx, kPercent, {self}, {}).v0;
                    if (percent != 0u) f21 = f21 * call_guest(rt, ctx, kPercentScale, {self, percent}, {}).f0;
                }
            }
        }
        const u32 p1 = call_guest(rt, ctx, kPointAt, {iterator, s5}, {}).v0;
        float lateral = float_at(rt, p1 + 4u);
        world = word(rt, pair + 4u);
        lateral = lateral - float_at(rt, world + 0x10u);
        const u32 p2 = call_guest(rt, ctx, kPointAt, {iterator, s5}, {}).v0;
        world = word(rt, pair + 4u);
        float forward = float_at(rt, p2 + 8u);
        lateral = lateral * lateral;
        const float budget_squared = f21 * f21;
        forward = forward - float_at(rt, world + 0x14u);
        forward = forward * forward;
        const float distance_squared = lateral + forward;
        if (!(budget_squared < distance_squared)) {
            put_byte(rt, state + 0x12u, byte_at(rt, state + 0x12u) != 0u ? 4u : 3u);
            put_byte(rt, state + 0x96u, 2u);
        } else {
            float f22 = 25.0f;
            float margin = 0.0f;
            if (f23 < 1.0f) {
                margin = f24 / f23 - f21;
                if (margin < 0.0f) margin = 0.0f;
                else f22 = margin + 25.0f;
            }
            const float root = call_guest(rt, ctx, kSqrt, {}, {distance_squared}).f0;
            f2 = root - f21;
            if (f2 < f22) put_byte(rt, state + 0x96u, 1u);
            if (0.0f < margin && f2 < margin) f2 = f2 / margin;
            else f2 = 1.0f;
        }
    }
    float result = f2;
    if (byte_at(rt, state + 0x10u) != 3u) {
        const float f1 = float_at(rt, record + 0x40u);
        if (!(f1 < 1.0f)) {
            result = f2 * f1;
        } else {
            world = word(rt, pair + 4u);
            const float f5 = float_at(rt, world + 0x580u);
            const float f3 = float_at(rt, world + 0x57Cu);
            const float f4 = f3 + f5;
            if (f4 == 0.0f) {
                result = f2 * f1;
            } else {
                float ratio = f1 * f3;
                ratio = f5 + ratio;
                ratio = ratio / f4;
                result = f2 * ratio;
            }
        }
    }
    ctx.fpr[0] = result;
}

} // namespace
} // namespace big_088BEC3C
} // namespace gt::game

GT_DECOMP(0x088BEC3Cu, gt::game::big_088BEC3C::func_088BEC3C, gt::ReturnKind::Float);
