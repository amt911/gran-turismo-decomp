// Structured rewrites of functions from 0882D758 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds an 8-byte holder for the byte `kind` (a1) and makes it the one of `self` (a0) at +0x14: the old helper at +0x18
// releases the previous holder and is replaced by the static one at 0x08D751E8, set up once.
GT_FUNCTION(0x08857FC4u, func_08857FC4, Void, (Game &game, u32 self, u32 a1)) {
    const u32 kind = a1 & 0xFFu;
    Frame frame(game, 0x10u);
    const u32 holder = static_cast<u32>(func_08B62344(game, 8u));
    func_088A79AC(game, holder, kind);
    const u32 current = word(game, self + 0x14u);
    if (holder == current) return;
    const u32 helper = word(game, self + 0x18u);
    if (helper != 0u) {
        call_virtual(game, helper, 0u, {helper, current});
        put(game, self + 0x18u, 0u);
        put(game, self + 0x14u, 0u);
    }
    put(game, self + 0x14u, holder);
    const u32 guard = 0x08D751E0u;
    const u32 static_helper = 0x08D751E8u;
    const s32 initialised = s8_at(game, guard);
    if (initialised == 0 && static_cast<u32>(func_08B6441C(game, guard)) != 0u) {
        put(game, static_helper, 0x08CBF2D8u);
        func_08B64494(game, guard);
    }
    put(game, self + 0x18u, static_helper);
}

// For the record a1 of the table behind a0 (unless its id is -1): offers its two entries to 0x08860FF8, and when fewer than
// two were there, offers the two spare ones and stores those accepted.
GT_FUNCTION(0x0885CA48u, func_0885CA48, Void, (Game &game, u32 self, u32 record_index)) {
    Frame frame(game, 0x20u);
    const u32 table = word(game, self);
    const u32 record = word(game, table) + record_index * 392u;
    const u32 id = word(game, record + 0x1Cu);
    if (id == 0xFFFFFFFFu) {
        return;
    }
    s32 count = 0;
    for (u32 slot = 0u; slot != 2u; ++slot) {
        const u32 entry = func_0885D56C(game, record, slot);
        if (entry != 0u) {
            func_08860FF8(game, word(game, self + 4u), id, static_cast<u32>(count), entry);
            ++count;
        }
    }
    if (count >= 2) {
        return;
    }
    for (u32 slot = 0u; slot != 2u; ++slot) {
        const u32 entry = func_0885DA7C(game, record, slot);
        if (entry != 0u) {
            func_08860FF8(game, word(game, self + 4u), id, static_cast<u32>(count), entry);
            func_0885D8CC(game, record, static_cast<u32>(count), slot);
            ++count;
        }
    }
}

} // namespace gt::game
