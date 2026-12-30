// Structured rewrites of functions from 089344D8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089344D8 {

using namespace gt::game::structured;

} // namespace st_089344D8
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089344D8;

// (source, dest): copies the byte at source+0x110 to dest+0x140C, or when zero the halfword at dest+0x2A6 / 100; the byte at
// source+0x111 to dest+0x140D, or when zero (halfword at dest+0x23C + 900) / 100.
GT_FUNCTION(0x0893C2C0u, copy_bytes_with_defaults, Void, (Game &game, Ptr<Object_0893C2C0> source, Ptr<CarRecord> dest)) {
    const u32 flag = source->f110;
    if (flag != 0u) {
        dest->hundreds_value = flag;
    } else {
        const u32 scaled = static_cast<u32>(high_product(dest->vehicle_state.rpm_offsets[0u], 0x51EB851Fu) >> 5);
        dest->hundreds_value = scaled;
    }
    const u32 second = source->f111;
    if (second != 0u) {
        dest->thousands_value = second;
    } else {
        const s32 value = static_cast<s32>(dest->engine.limit) + 0x384;
        const u32 result = static_cast<u32>(high_product_signed(value, 0x10624DD3) >> 6);
        dest->thousands_value = result;
    }
}

} // namespace gt::game

