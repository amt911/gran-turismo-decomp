// Functions that share the helpers of this file.
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Once-only setup of six guarded static tables; returns the last table's address (kZ) on every path.
u32 initialize_tables(Game &game) {
    GT_FRAME(0x20u);
    constexpr u32 kG1 = &g_08D75148;
    constexpr u32 kG2 = &g_08D75158;
    constexpr u32 kG3 = &g_08D75140;
    constexpr u32 kG4 = &g_08D75150;
    constexpr u32 kG5 = &g_linked_static_object_is_ready;
    constexpr u32 kG6 = &g_08D75138;
    constexpr u32 kX = &g_08D7524C;
    constexpr u32 kY = &g_08D75240;
    constexpr u32 kW = &g_08D75264;
    constexpr u32 kZ = &g_at_record;
    constexpr u32 kSlot270 = &g_08D75270;
    constexpr u32 kSlot288 = &g_at_record_target;

    if (s8_at(game, kG1) == 0 && static_cast<u32>(cxa_guard_acquire(game, kG1)) != 0) {
        if (s8_at(game, kG2) == 0 && static_cast<u32>(cxa_guard_acquire(game, kG2)) != 0) {
            if (s8_at(game, kG5) == 0 && static_cast<u32>(cxa_guard_acquire(game, kG5)) != 0) {
                put(game, kX + 8u, data_static_type_info);
                put(game, kX + 4u, data_type_name);
                put(game, kX, 0u);
                cxa_guard_release(game, kG5);
            }
            put(game, kSlot270, kX);
            if (s8_at(game, kG6) == 0 && static_cast<u32>(cxa_guard_acquire(game, kG6)) != 0) {
                put(game, kY + 8u, 0u);
                put(game, kY + 4u, 0u);
                put(game, kY, 0u);
                cxa_guard_release(game, kG6);
            }
            put(game, kSlot270 + 4u, kY);
            cxa_guard_release(game, kG2);
        }
        if (s8_at(game, kG4) == 0 && static_cast<u32>(cxa_guard_acquire(game, kG4)) != 0) {
            put(game, kW + 8u, data_static_type_info);
            put(game, kW + 4u, kSlot270);
            put(game, kW, 0u);
            cxa_guard_release(game, kG4);
        }
        put(game, kSlot288, kW);
        cxa_guard_release(game, kG1);
    }

    const s32 flag3 = s8_at(game, kG3);
    high_word_before(game, static_cast<u32>(flag3));
    if (flag3 == 0 && static_cast<u32>(cxa_guard_acquire(game, kG3)) != 0) {
        put(game, kZ + 8u, data_static_type_record);
        put(game, kZ + 4u, kSlot288);
        put(game, kZ, 0u);
        cxa_guard_release(game, kG3);
    }
    return kZ;
}

} // namespace

// Once-only setup of six guarded static tables; returns the last table's address (kZ) on every path.
GT_FUNCTION(0x08B8F4B0u, initialize_static_tables, Word, (Game &game)) {
    return initialize_tables(game);
}

// Once-only setup of six guarded static tables; returns the last table's address (kZ) on every path.
GT_FUNCTION(0x08BA5A54u, initialize_static_tables_2, Word, (Game &game)) {
    return initialize_tables(game);
}

} // namespace gt::game
