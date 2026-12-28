// Structured rewrites of functions from 08A00D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0, argc, args): when argc > 0 and args[0] is an instance of 0x08A80ED0, builds two member records from args, sets
// their holders (a1 = record 0x08A6BA34) and releases both held objects; the records are destroyed in order.
GT_FUNCTION(0x08A1F174u, MAX_LAPTIME1000_DeleteTextureSet, Void, (Game &game, u32, s32 argc, Ptr<Object_08A1F174_2> args)) {
    Frame frame(game, 0x30u);
    const u32 record = frame.at(0u);
    const u32 first_holder = frame.at(4u);
    const u32 second_holder = frame.at(8u);
    if (argc <= 0) return;
    const u32 value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = func_08A80ED0(game);
    if (gt_game_isInstanceOf(game, value, type) == 0u) return;
    func_08A6BA34(game, record, args);
    if (func_08A6BE64(game, record, 0x08CAA624u) == 0u) {
        gt_core_holder_destroy(game, record);
        return;
    }
    if (func_08A6BE64(game, record, 0x08CAA62Cu) != 0u) {
        func_08A76AAC(game, first_holder, 0x08CF6ED8u);
        const Ptr<Object_08A1F174_first_source> first_source = func_08A6BBE8(game, record, 0x08CAA62Cu);
        if (first_holder != first_source) gt_core_holder_reset(game, first_holder, first_source->f0);
        const u32 first = word(game, first_holder);
        if (first == 0u) gt_core_null_object_check(game);
        const u32 first_result = call_virtual(game, first, 0xDCu, {first, 0u}).v0;
        if (first_result != 0u) func_08B59ADC(game, first_result);
        func_08A76AAC(game, second_holder, 0x08CF6ED8u);
        const Ptr<Object_08A1F174_second_source> second_source = func_08A6BBE8(game, record, 0x08CAA624u);
        if (second_holder != second_source) gt_core_holder_reset(game, second_holder, second_source->f0);
        const u32 second = word(game, second_holder);
        if (second == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0890153C> second_result = call_virtual(game, second, 0xDCu, {second, 0u}).v0;
        if (second_result != 0u) {
            func_08AF75A0(game, second_result);
            gt_libc_free(game, second_result);
        }
        gt_core_holder_destroy(game, second_holder);
        gt_core_holder_destroy(game, first_holder);
    }
    gt_core_holder_destroy(game, record);
}

} // namespace gt::game
