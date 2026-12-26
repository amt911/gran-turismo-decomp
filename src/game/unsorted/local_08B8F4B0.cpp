// Functions that share the helpers of this file.
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Once-only setup of six guarded static tables; returns the last table's address (kZ) on every path.
u32 initialize_tables(Game &game) {
    Frame frame(game, 0x20u);
    constexpr u32 kG1 = 0x08D75148u;
    constexpr u32 kG2 = 0x08D75158u;
    constexpr u32 kG3 = 0x08D75140u;
    constexpr u32 kG4 = 0x08D75150u;
    constexpr u32 kG5 = 0x08D74FF0u;
    constexpr u32 kG6 = 0x08D75138u;
    constexpr u32 kX = 0x08D7524Cu;
    constexpr u32 kY = 0x08D75240u;
    constexpr u32 kW = 0x08D75264u;
    constexpr u32 kZ = 0x08D7527Cu;
    constexpr u32 kSlot270 = 0x08D75270u;
    constexpr u32 kSlot288 = 0x08D75288u;

    if (s8_at(game, kG1) == 0 && static_cast<u32>(func_08B6441C(game, kG1)) != 0) {
        if (s8_at(game, kG2) == 0 && static_cast<u32>(func_08B6441C(game, kG2)) != 0) {
            if (s8_at(game, kG5) == 0 && static_cast<u32>(func_08B6441C(game, kG5)) != 0) {
                put(game, kX + 8u, 0x08CBF5C0u);
                put(game, kX + 4u, 0x08D75258u);
                put(game, kX, 0u);
                func_08B64494(game, kG5);
            }
            put(game, kSlot270, kX);
            if (s8_at(game, kG6) == 0 && static_cast<u32>(func_08B6441C(game, kG6)) != 0) {
                put(game, kY + 8u, 0u);
                put(game, kY + 4u, 0u);
                put(game, kY, 0u);
                func_08B64494(game, kG6);
            }
            put(game, kSlot270 + 4u, kY);
            func_08B64494(game, kG2);
        }
        if (s8_at(game, kG4) == 0 && static_cast<u32>(func_08B6441C(game, kG4)) != 0) {
            put(game, kW + 8u, 0x08CBF5C0u);
            put(game, kW + 4u, kSlot270);
            put(game, kW, 0u);
            func_08B64494(game, kG4);
        }
        put(game, kSlot288, kW);
        func_08B64494(game, kG1);
    }

    const s32 flag3 = s8_at(game, kG3);
    high_word_before(game, static_cast<u32>(flag3));
    if (flag3 == 0 && static_cast<u32>(func_08B6441C(game, kG3)) != 0) {
        put(game, kZ + 8u, 0x08CBF5C8u);
        put(game, kZ + 4u, kSlot288);
        put(game, kZ, 0u);
        func_08B64494(game, kG3);
    }
    return kZ;
}

} // namespace

// Once-only setup of six guarded static tables; returns the last table's address (kZ) on every path.
GT_FUNCTION(0x08B8F4B0u, func_08B8F4B0, Word, (Game &game)) {
    return initialize_tables(game);
}

// Once-only setup of six guarded static tables; returns the last table's address (kZ) on every path.
GT_FUNCTION(0x08BA5A54u, func_08BA5A54, Word, (Game &game)) {
    return initialize_tables(game);
}

} // namespace gt::game
