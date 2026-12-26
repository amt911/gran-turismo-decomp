// Structured rewrites of functions from 0888D8B4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0888D8B4 {

using namespace gt::game::structured;

} // namespace st_0888D8B4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0888D8B4;

// For each of the count halfword keys, when the entry from 0x088DA788(self->+4, key) has byte +0x26 clear, the
// value from 0x0889417C(self->+0xC, key) has bit 1 set and 0x088DB2C8(self->+4, key) finds it, clears byte
// +0x618 of *(self->+4) and runs virtual slot 0x70 with (self, second, &key, 1, 0, 0).
GT_FUNCTION(0x0888D8B4u, func_0888D8B4, Void, (Game &game, u32 self, u32 second, u32 keys, u32 count)) {
    if (signed_of(count) <= 0) return;
    Frame frame(game, 0x30u);
    for (u32 index = 0u; index != count; ++index) {
        const u32 key = u16_at(game, keys + index * 2u);
        const u32 entry = func_088DA788(game, word(game, self + 4u), key);
        const u32 flags = func_0889417C(game, word(game, self + 0xCu));
        const u32 busy = u8_at(game, entry + 0x26u);
        if (busy != 0u) {
            continue;
        }
        const u32 wanted = word(game, flags) & 2u;
        if (wanted == 0u) continue;
        const u32 found = func_088DB2C8(game, word(game, self + 4u), key);
        if (found == 0u) continue;
        put16(game, frame.at(0u), key);
        put8(game, word(game, word(game, self + 4u) + 0x618u), 0u);
        call_virtual(game, self, 0x70u, {self, second, frame.at(0u), 1u, 0u, 0u});
    }
}

} // namespace gt::game

