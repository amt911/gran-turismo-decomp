// Structured rewrites of functions from 08A00D00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CAA.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/types/08A5.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A1.hpp"
#include "gt/functions/08A1.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/video_memory.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// (a0, argc, args): when argc > 0 and args[0] is an instance of 0x08A80ED0, builds two member records from args, sets
// their holders (a1 = record 0x08A6BA34) and releases both held objects; the records are destroyed in order.
GT_FUNCTION(0x08A1F174u, MAX_LAPTIME1000_DeleteTextureSet, Void, (Game &game, u32, s32 argc, Ptr<Object_08A1F174_2> args)) {
    GT_FRAME(0x30u);
    GT_LOCAL(Object_08A6BE64, record, 0u);
    GT_LOCAL(Object_08A5BAD8, first_holder, 4u);
    GT_LOCAL(Object_08A5BAD8, second_holder, 8u);
    if (argc <= 0) return;
    const u32 value = args->f0;
    if (value == 0u) gt_core_null_object_check(game);
    const u32 type = hMap_the_class(game);
    if (gt_game_isInstanceOf(game, value, type) == 0u) return;
    func_08A6BA34(game, address_of(record), args);
    if (call_method_with_name(game, &record, text_08CAA624) == 0u) {
        gt_core_holder_destroy(game, pointer_cast<u32>(&record));
        return;
    }
    if (call_method_with_name(game, &record, text_08CAA62C) != 0u) {
        Holder_copy_2(game, address_of(first_holder), &g_empty_holder);
        const Ptr<Object_08A1F174_first_source> first_source = get_or_insert_value_by_text(game, pointer_cast<u32>(&record), text_08CAA62C);
        if (address_of(first_holder) != first_source) gt_core_holder_reset(game, &first_holder, first_source->reset_value);
        const u32 first = first_holder.core;
        if (first == 0u) gt_core_null_object_check(game);
        const u32 first_result = call_virtual(game, first, 0xDCu, {first, 0u}).v0;
        if (first_result != 0u) render::give_video_memory(game, first_result);
        Holder_copy_2(game, address_of(second_holder), &g_empty_holder);
        const Ptr<Object_08A1F174_second_source> second_source = get_or_insert_value_by_text(game, pointer_cast<u32>(&record), text_08CAA624);
        if (address_of(second_holder) != second_source) gt_core_holder_reset(game, &second_holder, second_source->reset_value);
        const u32 second = second_holder.core;
        if (second == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0890153C> second_result = call_virtual(game, second, 0xDCu, {second, 0u}).v0;
        if (second_result != 0u) {
            reset_entries_if_held(game, second_result);
            gt_libc_free(game, second_result);
        }
        gt_core_holder_destroy(game, &second_holder.core);
        gt_core_holder_destroy(game, &first_holder.core);
    }
    gt_core_holder_destroy(game, pointer_cast<u32>(&record));
}

} // namespace gt::game
