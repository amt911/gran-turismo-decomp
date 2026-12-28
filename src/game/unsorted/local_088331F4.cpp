// Functions that share the helpers of this file.
#include "gt/types/0883.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

s32 trunc_w_s(float value) {
    if (!(value == value) || value >= 2147483648.0f) return 0x7FFFFFFF;
    if (value <= -2147483648.0f) return static_cast<s32>(0x80000000u);
    return static_cast<s32>(value);
}

} // namespace

GT_FUNCTION(0x088331F4u, MOrganizer_sec_to_finish_all_complete, Word, (Game &game, u32 result_slot, u32 self_ref, u32 argc, Ptr<Object_088331F4_3> argv)) {
    Frame frame(game, 0x30u);
    if (static_cast<s32>(argc) > 0) {
        const Ptr<Object_088331F4_object> object = argv->f0;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_088331F4_table> table = object->f0;
        const float value = call_pointer(game, table->f54, {object}).f0;
        const u32 cast = frame.at(8);
        func_088297A8(game, cast, self_ref);
        const Ptr<Object_0881B068> owner = word(game, cast);
        if (owner == 0u) gt_core_null_object_check(game);
        const Ptr<Object_0881B068> holder = func_088294D0(game, owner);
        gt_core_holder_destroy(game, cast);
        const Ptr<Object_088331F4_record> record = func_0885EDF8(game, holder);
        record->f648 = static_cast<u32>(trunc_w_s(value * 1000.0f));
        return record;
    }
    const u32 cast = frame.at(4);
    func_088297A8(game, cast, self_ref);
    const Ptr<Object_0881B068> owner = word(game, cast);
    if (owner == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0885EDEC> holder = func_088294D0(game, owner);
    gt_core_holder_destroy(game, cast);
    const Ptr<Object_088331F4_record_v2> record = func_0885EDEC(game, holder);
    const float thousandths = static_cast<float>(static_cast<s32>(record->f648)) / 1000.0f;
    adhoc_new_float_object(game, frame.at(0), thousandths);
    const u32 made = word(game, frame.at(0));
    if (result_slot != frame.at(0)) gt_core_holder_reset(game, result_slot, made);
    return gt_core_holder_destroy(game, frame.at(0));
}

} // namespace gt::game
