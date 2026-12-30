// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C4.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// fill_halves(dest, n, source): n halfwords from dest get *source; a null dest is skipped (dest still advances).
void fill_halves(Game &game, u32 dest, u32 n, u32 source) {
    u32 done = 0u;
    if (n != 0u) {
        do {
            ++done;
            if (dest != 0u) {
                const u32 half = u16_at(game, source);
                put16(game, dest, static_cast<u16>(half));
            }
            dest += 2u;
        } while (n != done);
    }
}

} // namespace

GT_FUNCTION(0x08B8A684u, func_08B8A684, Void, (Game &game, Ptr<u16> dest, u32 n, Ptr<u16> source)) {
    fill_halves(game, dest, n, source);
}

GT_FUNCTION(0x08B8A7D0u, func_08B8A7D0, Void, (Game &game, Ptr<u16> dest, u32 n, Ptr<u16> source)) {
    fill_halves(game, dest, n, source);
}

GT_FUNCTION(0x08C4AE20u, func_08C4AE20, Void, (Game &game, Ptr<u16> dest, u32 n, Ptr<u16> source)) {
    fill_halves(game, dest, n, source);
}

GT_FUNCTION(0x08C4B13Cu, func_08C4B13C, Void, (Game &game, Ptr<u16> dest, u32 n, Ptr<u16> source)) {
    fill_halves(game, dest, n, source);
}

GT_FUNCTION(0x08C4FD44u, call_fill_halves, Void, (Game &game, Ptr<u16> dest, u32 n, Ptr<u16> source)) {
    fill_halves(game, dest, n, source);
}

} // namespace gt::game
