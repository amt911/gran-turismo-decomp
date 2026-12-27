// Structured rewrites of functions from 08938808 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/car_physics.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/0894.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Sets the value a2 for key a1 in the object a0: 0x08939F4C locks, 0x0893A174 looks the key up; a found index runs
// 0x0893A3DC, copies the value with 0x08B79A88 and commits with 0x0893A13C; 0x08939F54 unlocks. Returns 1 if it ran.
GT_FUNCTION(0x0893A414u, func_0893A414, Word, (Game &game, Ptr<Object_08939F4C> object, u32 key, Ptr<u8> value)) {
    Frame frame(game, 0x20u);
    func_08939F4C(game, object);
    const u32 index = func_0893A174(game, object, key);
    u32 ran = 0u;
    if (index != 0xFFFFFFFFu) {
        ran = 1u;
        const Ptr<Object_0893A104_result> destination = func_0893A3DC(game, object, index);
        gt_libc_memcpy(game, value, destination, object->f4);
        func_0893A13C(game, object, index);
    }
    func_08939F54(game, object);
    return ran;
}

// Converts four byte channels arg4..arg7 (a0..a3 point at the outputs): a0 = arg4 * 0.01, a1 = arg5 * 5 * 9.8,
// a2 = arg6 * 0.01, a3 = arg7 * 5 * 9.8.
GT_FUNCTION(0x089416D4u, func_089416D4, Void, (Game &game, Ptr<float> a0, Ptr<float> a1, Ptr<float> a2, Ptr<float> a3, u32 a4, u32 a5, u32 a6, u32 a7)) {
    const float arg4 = static_cast<float>(static_cast<s32>(a4 & 0xFFu));
    const float arg5 = static_cast<float>(static_cast<s32>(a5 & 0xFFu));
    const float arg6 = static_cast<float>(static_cast<s32>(a6 & 0xFFu));
    const float arg7 = static_cast<float>(static_cast<s32>(a7 & 0xFFu));
    *a0 = arg4 * 0.01f;
    *a1 = arg5 * 5.0f * 9.8f;
    *a2 = arg6 * 0.01f;
    *a3 = arg7 * 5.0f * 9.8f;
}

} // namespace gt::game
