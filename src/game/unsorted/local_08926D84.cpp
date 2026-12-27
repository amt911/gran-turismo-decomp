// Functions that share the helpers of this file.
#include "gt/types/car_physics.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Polls the level (0x08B1ED60 / 0x08B1EFF8) and eases the object's +4 value towards its +8 target; returns +4 times 0.00390625.
// With the byte at 0x08CF28AC set it only returns the scaled +4. Every third call with a loud level polls again for a new target,
// and a requested value above 1.0 forces the target to 256.0.
GT_FUNCTION(0x08926D84u, func_08926D84, Float, (Game &game, u32 self, float requested)) {
    Frame frame(game, 0x20u);
    const float level = func_08B1EFF8(game, func_08B1ED60(game, 0x08CF28A8u));
    if (u8_at(game, 0x08CF28ACu) != 0u) return psp_mul(float_at(game, self + 4u), float_of(0x3B800000u));
    const u32 counter = word(game, self + 0x2Cu);
    const bool loud = float_of(0x3F55F92Du) < level;
    if (signed_of(counter) < 2) {
        put(game, self + 0x2Cu, counter + 1u);
    } else {
        put(game, self + 0x2Cu, 0u);
        if (loud) {
            const float fresh = func_08B1EFF8(game, func_08B1ED60(game, 0x08CF28A8u));
            put_float(game, self + 8u, psp_mul(fresh, float_of(0x43800000u)));
        }
    }
    if (1.0f < requested) put_float(game, self + 8u, float_of(0x43800000u));
    const float top = float_at(game, self + 8u);
    const float base = float_at(game, self + 4u);
    func_08926564(game, self, top - base);
    const float increment = psp_mul(float_at(game, self + 0xCu), float_at(game, 0x08CDDD68u));
    const float total = float_at(game, self + 4u) + increment;
    put_float(game, self + 4u, total);
    return psp_mul(total, float_of(0x3B800000u));
}

// Places entry `index` of `list` at `position` (z negated) with the heading rotation[1], advanced by `steps` steps when positive.
// Does nothing when the index is out of range or the system (0x0894CF40) is not ready.
GT_FUNCTION(0x0894D484u, func_0894D484, Void, (Game &game, Ptr<World> list, u32 index, Ptr<Vector3> position, Ptr<Object_0894D484_3> rotation, u32 steps)) {
    Frame frame(game, 0x20u);
    if (signed_of(index) >= s32_at(game, list + 8u)) return;
    const Ptr<Object_0894CF40_result> system = static_cast<u32>(func_0894CF40(game, list, index));
    if (system->f4 == 0u) return;
    system->f8 = 0u;
    // a1 is not set for the placing call: it is passed on as this call leaves it.
    const GuestResult found = call_address(game, 0x0894CFF8u, {list, index});
    const Ptr<Car> object = found.v0;
    const float z = -position->z;
    const float y = position->y;
    const float heading = rotation->f4;
    const float x = position->x;
    func_08941510(game, object, found.a1, 0xFFFFFFFFu, 0xFFFFFFFFu, 0u, x, z, y, heading);
    func_089559B8(game, object, 0.0f);
    if (signed_of(steps) > 0) func_08940610(game, object, static_cast<float>(signed_of(steps)) * float_of(0x3E8E38E4u));
    func_08945EE8(game, object);
    func_08956540(game, object);
    func_089567C0(game, object);
    func_08956B20(game, object);
    func_0895900C(game, list, index);
}

} // namespace gt::game
