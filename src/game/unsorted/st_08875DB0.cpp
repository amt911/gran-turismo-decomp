// Structured rewrites of functions from 08875DB0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0887.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Object method (a0 = holder): calls the virtual +0x14 and +0x18 (with f12 = 0x3C888889) of holder->field_0, then for
// each index below holder->+0xC whose bit in the mask at +0x28 is set calls holder->field_0's virtual +0x50 and the
// picked object's virtual +0xD8. Leaves v0 = 0.
GT_FUNCTION(0x0887AB44u, func_0887AB44, Void, (Game &game, u32 holder, u32 a1, float f0)) {
    Frame frame(game, 0x10u);
    const u32 object = word(game, holder);
    if (object == 0u) return;
    call_virtual(game, object, 0x14u, {object, a1, 0u, 0u}, {f0});
    const u32 again = word(game, holder);
    call_virtual(game, again, 0x18u, {again, 0u, 0u, 0u}, {float_of(0x3C888889u)});
    if (signed_of(word(game, holder + 0xCu)) <= 0) return;
    for (s32 index = 0; index < signed_of(word(game, holder + 0xCu)); ++index) {
        bool set = false;
        if (index >= 0 && index < 0x18) {
            const u32 slot = holder + 0x28u + (static_cast<u32>(index) >> 5u) * 4u;
            set = ((word(game, slot) >> (static_cast<u32>(index) & 31u)) & 1u) != 0u;
        }
        if (set) {
            const u32 owner = word(game, holder);
            const u32 pick = call_virtual(game, owner, 0x50u, {owner, static_cast<u32>(index)}).v0;
            if (pick != 0u) call_virtual(game, pick, 0xD8u, {pick});
        }
    }
}

// Constructor of a shared pointer: a new 0x60-byte block at +0 and its control block at +4, then stores in the block
// (+0x50) the 64-bit value 0x088854A8 gives for `value` on the owner's list. Returns the object.
GT_FUNCTION(0x0887FA54u, func_0887FA54, Word, (Game &game, u32 object, u32 owner, u32 value)) {
    Frame frame(game, 0x40u);
    const u32 created = static_cast<u32>(func_08B62344(game, 0x60u));
    put(game, created, 0x08CC1218u);
    put(game, object, created);
    const u32 control = static_cast<u32>(func_08B62344(game, 0x10u));
    put(game, control + 0x4u, 1u);
    put(game, control + 0x8u, 1u);
    put(game, control + 0xCu, created);
    put(game, control, 0x08CC1258u);
    put(game, object + 0x4u, control);
    func_08B8E380(game, object + 0x4u, created, created, 1u);
    const u32 block = word(game, object);
    const u64 entry = func_088854A8(game, word(game, owner + 0x74u) + 0x4u);
    const u32 low = static_cast<u32>(entry);
    const u32 high = static_cast<u32>(entry >> 32);
    put(game, frame.at(0x0u), low);
    put(game, frame.at(0x4u), high);
    put(game, frame.at(0x10u), low);
    put(game, frame.at(0x14u), high);
    put(game, block + 0x50u, low);
    put(game, block + 0x54u, high);
    func_08B4E648(game, block + 0x10u);
    return object;
}

} // namespace gt::game
