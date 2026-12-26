// Structured rewrites of functions from 08940328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0894.hpp"
#include "gt/functions/0895.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08940328 {

using namespace gt::game::structured;

} // namespace st_08940328
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08940328;

// Configures the record writer (argument 0) from the source bytes (argument 1) and the owner (argument 2): six fields
// through 0x089448AC, then, when the target's byte +3 is zero, rebuilds its flags byte +7.
GT_FUNCTION(0x08940328u, func_08940328, Void, (Game &game, u32 writer, u32 source, u32 owner)) {
    Frame frame(game, 0x30u);
    s32 byte6 = s8_at(game, source + 6u);
    const u32 target = word(game, writer + 8u);
    const u32 object = word(game, writer);
    s32 byte3 = s8_at(game, source + 3u);
    s32 byte2 = s8_at(game, source + 2u);
    if (func_0895B58C(game, owner) != 0u) byte6 = 0;
    u32 enabled = byte3 != 0 ? 1u : 0u;
    if (func_0894D050(game, object) != 0u) {
        enabled = 0u;
        byte3 = 0;
        byte2 = 0;
    }
    func_089448AC(game, writer, 3u, enabled);
    func_089448AC(game, writer, 1u, static_cast<u32>(s8_at(game, owner + 0x1C4u)));
    const u32 count = func_08944418(game, owner);
    func_089448AC(game, writer, 2u, count);
    func_089448AC(game, writer, 5u, static_cast<u32>(s8_at(game, owner + 0x1ACu)));
    func_089448AC(game, writer, 6u, static_cast<u32>(s8_at(game, owner + 0x1ADu)));
    func_089448AC(game, writer, 4u, static_cast<u32>(s8_at(game, owner + 0x1AEu)));
    const u32 flags = target + 7u;
    const s32 locked = s8_at(game, target + 3u);
    put8(game, flags, 0u);
    if (locked != 0) return;
    if (byte2 != 0) put8(game, flags, 1u);
    if (byte3 != 0) put8(game, flags, u8_at(game, flags) | 4u);
    const u32 mode = u8_at(game, 0x08CDE685u);
    u32 result = 1u;
    bool set_bit = false;
    switch (mode) {
    case 0u:
        break;
    case 1u:
        set_bit = byte2 != 0;
        break;
    case 2u:
        set_bit = byte3 != 0;
        break;
    case 3u:
        set_bit = true;
        break;
    case 4u:
        result = func_089499F8(game, owner);
        set_bit = result != 0u;
        break;
    default:
        result = 4u;
        break;
    }
    if (set_bit) {
        result = u8_at(game, flags) | 2u;
        put8(game, flags, result);
    }
    if (byte6 != 0) {
        const u32 first = u8_at(game, flags);
        put8(game, flags, first | 8u);
        if (byte6 == 1) put8(game, flags, first | 0x48u);
        const u32 second = u8_at(game, flags);
        result = second | 0x10u;
        put8(game, flags, result);
        if (byte6 == 1) {
            result = second | 0x50u;
            put8(game, flags, result);
        }
    }
}

// Builds a new record (0x08955300) for the object (argument 0): scale 1.0 at +0x5C, zeroed fields +0xA4..+0xB9, then
// sets +0xB4, +0xB9, +0x5C and +0xB0 from the block at word(object) + 0x64 as 0x0895EA38 / 0x0895EA44 say.
GT_FUNCTION(0x08940A98u, func_08940A98, Void, (Game &game, u32 object, u32 a1)) {
    Frame frame(game, 0x10u);
    const u32 record = func_08955300(game, object, a1);
    put_float(game, record + 0x5Cu, 1.0f);
    put(game, record + 0xA4u, 0u);
    put_float(game, record + 0xA8u, 1.0f);
    put(game, record + 0xB4u, 0u);
    put8(game, record + 0xB9u, 0u);
    put8(game, record + 0xB8u, 0u);
    put(game, record + 0xACu, 0u);
    put(game, record + 0xB0u, 0u);
    const u32 block = word(game, object);
    const u32 source = block + 0x64u;
    if (func_0895EA38(game, source) != 0u) {
        put_float(game, record + 0xB4u, float_at(game, block + 0x64u));
        if (func_0895EA44(game, source) == 0u) {
            if (float_at(game, record + 0xB4u) < 0.0f) {
                put8(game, record + 0xB9u, 0xC1u);
            } else {
                put8(game, record + 0xB9u, 0u);
            }
        }
        put_float(game, record + 0x5Cu, 1.0f - float_at(game, source + 4u));
    }
    if (func_0895EA44(game, source) != 0u) {
        const float value = float_at(game, source + 0x50u);
        put_float(game, record + 0xB0u, value);
        if (value < 0.0f) {
            put8(game, record + 0xB9u, 0xC1u);
        } else {
            put8(game, record + 0xB9u, 0u);
        }
        put_float(game, record + 0x5Cu, psp_mul(float_at(game, record + 0x5Cu), 1.0f - float_at(game, source + 0x54u)));
    }
}

// From the mode byte +0x510 and the speeds of the car at object + 8 decides a direction (0 or 1) and, when the byte
// +0x5F8 asks for a change, calls 0x0895DCAC(object, direction) and may mark +0x5F9 with 2.
GT_FUNCTION(0x0894A01Cu, func_0894A01C, Void, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 car = word(game, object + 8u);
    const s32 mode = s8_at(game, car + 0x510u);
    const u32 current = u8_at(game, car + 0x5F8u);
    u32 direction = 0u;
    if (mode == 0) {
        const float speed = float_at(game, car + 0x6C4u);
        if (float_of(0x3E8E38E4u) < speed || 0.0f < float_at(game, car + 0x534u)) {
            direction = 1u;
        } else if (!(speed < float_of(0xBE8E38E4u))) {
            return;
        }
    }
    if (direction == 1u ? current != 0u : current == 0u) return;
    func_0895DCAC(game, object, direction);
    const u32 marked = func_0895BBC4(game, word(game, object + 0xCu) + 0x270u);
    if (marked != 0u) put8(game, car + 0x5F9u, 2u);
}

} // namespace gt::game

