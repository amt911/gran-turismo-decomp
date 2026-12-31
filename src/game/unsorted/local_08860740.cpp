// Functions that share the helpers of this file.
#include "gt/types/0885.hpp"
#include "gt/types/0886.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/0886.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// For a positive count: takes a local target from the source, checks it and the object the holder points at, hands both
// to apply and destroys the local holder.
template <typename Apply>
void with_call_target(Game &game, u32 source, s32 count, u32 holder, Apply apply) {
    if (count <= 0) return;
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    mMusic_holder_from(game, &local_0, source);
    const u32 target = local_0;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    apply(target, object);
    gt_core_holder_destroy(game, &local_0);
}

} // namespace

// Gives `value` to the record of entry `index` (unless the entry's byte +0x18 is set). When the record's word +0x28 changes,
// rebuilds the entry's outputs in a local workspace and tells the owner the new value.
GT_FUNCTION(0x08860740u, set_entry_value_and_rebuild, Void, (Game &game, Ptr<Object_0885DD70> self, u32 index, u32 value)) {
    GT_FRAME(0xC0u);
    const Ptr<Object_08860740_entry> entry = address_of(self->session_entry_slots[index]);
    if (entry->f18 != 0u) return;
    const Ptr<Object_0885D478> record = self->table->record_base + static_cast<u32>(entry->record_index) * 0x188u;
    const u32 before = record->entry_value;
    func_0885D478(game, record, value);
    const u32 after = record->entry_value;
    if (before == after) return;
    GT_LOCAL(Object_0881AFA0_1, workspace, 0u);
    const u32 outcome = frame.at(0x8u);
    const u32 first = frame.at(0x40u);
    const u32 end = frame.at(0xA0u);
    create_car_parameter(game, &workspace, 0u);
    for (Ptr<Object_08866510_4> part = first; part != end; ++part) Class_08CC1FF0_construct(game, part);
    load_parameters_from_record_2(game, entry->f44, entry->f48, outcome, pointer_cast<Object_08866510_3>(&workspace), first);
    const u32 size = entry->f48;
    const s32 count = s8_at(game, frame.at(0x12u));
    const Ptr<Object_08866510> out = entry->f44;
    put8(game, frame.at(0x13u), after);
    build_driver_parameters_from_record(game, address_of(out->driver_parameters), size, outcome, pointer_cast<Object_088661B8_3>(&workspace), count, first);
    set_record_link(game, self, index, after);
    func_0885DFE4(game, self, index);
    for (Ptr<Object_08866510_4> part = end - 0x30u;; --part) {
        release_held_object_2(game, part);
        if (part == first) break;
    }
    release_info_and_object(game, &workspace);
}

// For count > 0: func_08A3A330(target, the float of the held object (virtual +0x54)).
GT_FUNCTION(0x08A3B428u, apply_held_float_to_target, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    with_call_target(game, source, static_cast<s32>(count), holder, [&](u32 target, u32 object) {
        const float value = call_virtual(game, object, 0x54u, {object}).f0;
        func_08A3A330(game, target, value);
    });
}

// For count > 0: func_08A3A338(target, the byte of the held object (virtual +0x30)).
GT_FUNCTION(0x08A3B540u, apply_held_byte_to_target, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    with_call_target(game, source, static_cast<s32>(count), holder, [&](u32 target, u32 object) {
        const u32 value = call_virtual(game, object, 0x30u, {object}).v0 & 0xFFu;
        func_08A3A338(game, target, value);
    });
}

} // namespace gt::game
