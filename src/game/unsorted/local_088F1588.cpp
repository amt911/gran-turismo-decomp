// Functions that share the helpers of this file.
#include "gt/types/088A.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088C.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/game/typed.hpp"

#include <cmath>

namespace gt::game {

using namespace structured;

namespace {

// A square that keeps the sign of a NaN: the host would otherwise fold (-q) * (-q) into q * q.
inline float nan_keeping_square(float a) { return std::isnan(a) ? a + a : psp_mul(a, a); }
// The FPU's add with a fixed NaN: when both are NaN the first one stays, whichever order the host adds them in.
inline float first_nan_add(float a, float b) { return std::isnan(a) ? a + a : a + b; }

} // namespace

// Camera-style follower: looks `key` up in *(holder) and updates the `result` block (state byte, heading pair, direction, counters)
// from the found object and from the watcher at holder + 4. With no object it hands `result` to 0x088F0FBC.
GT_FUNCTION(0x088F1588u, update_follow_state, Void, (Game &game, Ptr<Object_088F1588> result, Ptr<Object_088F024C_1> holder, u32 key)) {
    GT_FRAME(0x40u);
    GT_LOCAL(Object_088A444C, local_0, 0u);
    const Ptr<Object_088A444C_1> object = get_entry_vehicle_2(game, holder->vehicle, key);
    if (object == 0u) {
        clear_record_set_sentinel_halfwords(game, address_of(result->f0));
        return;
    }
    const Ptr<float> value = get_entry_data(game, holder->vehicle, key);
    put_float(game, result, *value);
    const s32 elements = static_cast<s32>(call_virtual(game, object, 0x8Cu, {object}).v0);
    u32 answered = 0u;
    if (elements > 0) {
        s32 index = 0;
        do {
            const u32 answer = call_virtual(game, object, 0x90u, {object, static_cast<u32>(index)}).v0;
            ++index;
            answered += answer != 0u ? 1u : 0u;
        } while (static_cast<u32>(elements) != static_cast<u32>(index));
    }
    bool alive = false;
    if (elements > 0 && static_cast<s32>(answered) == elements) alive = func_088EF924(game, holder->f18) == 0u;
    const s32 state = result->f3A;
    if (state == 1) {
        result->f3A = alive ? 2u : 0xFFFFFFFFu;
    } else if (state == 2) {
        if (!alive) result->f3A = 0xFFFFFFFFu;
    } else if (state == -1) {
        result->f3A = alive ? 1u : 0u;
    } else if (alive) {
        result->f3A = 1u;
    }
    const Ptr<float> first = call_virtual(game, object, 0x3Cu, {object}).v0;
    const float heading = *first;
    const Ptr<Object_088F1588_second> second = call_virtual(game, object, 0x3Cu, {object}).v0;
    result->angle = second->f4;
    const float turn = compute_sine(game, heading);
    const float side = -turn;
    // 0x08B498AC writes the pair at +8 / +0xC, read back after the call.
    compute_sine_cosine(game, result + 8u, address_of(result->cosine), result->angle);
    const float cosine = result->cosine;
    const float sine = result->sine;
    const float scaled_cos = psp_mul(turn, cosine);
    const float scaled_sin = psp_mul(sine, side);
    result->cosine = scaled_cos;
    result->sine = scaled_sin;
    get_car_velocity(game, &local_0, object);
    const float up = -float_of(local_0.f8);
    const float x = float_of(local_0.x);
    const float z = float_of(local_0.z);
    const float length = first_nan_add(first_nan_add(psp_mul(x, x), nan_keeping_square(up)), psp_mul(z, z));
    result->x = x;
    result->up = up;
    result->length = sqrt_or_zero(game, length);
    do_nothing(game, object);
    const u32 watcher = holder->watcher;
    const float asked = call_virtual(game, watcher, 0x14u, {watcher}).f0;
    const float position = float_at(game, result);  // read before the 0x18 query runs
    if (call_virtual(game, watcher, 0x18u, {watcher, 6u}).v0 != 0u) {
        func_088C50B8(game, pointer_cast<Object_088C50B8>(&local_0), watcher, 6u);
        const u32 start = static_cast<u32>(result->start);
        const u32 slot = find_key_index_near(game, pointer_cast<Object_088C50B8>(&local_0), start, position, asked);
        const u32 narrowed = static_cast<u32>(static_cast<s32>(static_cast<s16>(slot)));
        result->start = narrowed;
        u32 index = narrowed - 1u;
        if (static_cast<s32>(index) < 0) index = local_0.x - 1u;
        result->heading_angle = compute_heading_angle(game, index, watcher, 6u, position);
    }
    const u32 fade = result->fade;
    if (fade != 0u) {
        const u32 next = (fade - 1u) & 0xFFu;
        result->fade = next;
        if (next == 0u) {
            result->f34 = 0xFFFFFFFFu;
            result->f32 = 0u;
            result->f30 = 0u;
        }
    }
    const u32 blink = result->blink;
    if (blink != 0u) {
        const u32 next = (blink - 1u) & 0xFFu;
        result->blink = next;
        if (next == 0u) {
            result->f38 = 0u;
        } else {
            result->f38 += 1u;
        }
    }
    const u32 countdown = result->countdown;
    if (countdown != 0u) result->countdown = countdown - 1u;
}

} // namespace gt::game
