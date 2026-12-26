// Functions that share the helpers of this file.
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
    Frame frame(game, 0x20u);
    func_08A3A9D0(game, frame.at(0u), source);
    const u32 target = word(game, frame.at(0u));
    if (target == 0u) gt_core_null_object_check(game);
    const u32 object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    apply(target, object);
    gt_core_holder_destroy(game, frame.at(0u));
}

} // namespace

// Gives `value` to the record of entry `index` (unless the entry's byte +0x18 is set). When the record's word +0x28 changes,
// rebuilds the entry's outputs in a local workspace and tells the owner the new value.
GT_FUNCTION(0x08860740u, func_08860740, Void, (Game &game, u32 self, u32 index, u32 value)) {
    Frame frame(game, 0xC0u);
    const u32 entry = self + index * 0x50u + 0x4120u;
    if (u8_at(game, entry + 0x18u) != 0u) return;
    const u32 record = word(game, word(game, self + 0x3F50u)) + static_cast<u32>(s16_at(game, entry + 0x1Eu)) * 0x188u;
    const u32 before = word(game, record + 0x28u);
    func_0885D478(game, record, value);
    const u32 after = word(game, record + 0x28u);
    if (before == after) return;
    const u32 workspace = frame.at(0x0u);
    const u32 outcome = frame.at(0x8u);
    const u32 first = frame.at(0x40u);
    const u32 end = frame.at(0xA0u);
    func_088A79AC(game, workspace, 0u);
    for (u32 part = first; part != end; part += 0x30u) func_08897B8C(game, part);
    func_08866510(game, word(game, entry + 0x44u), word(game, entry + 0x48u), outcome, workspace, first);
    const u32 size = word(game, entry + 0x48u);
    const s32 count = s8_at(game, frame.at(0x12u));
    const u32 out = word(game, entry + 0x44u);
    put8(game, frame.at(0x13u), after);
    func_088661B8(game, out, size, outcome, workspace, count, first);
    func_08860664(game, self, index, after);
    func_0885DFE4(game, self, index);
    for (u32 part = end - 0x30u;; part -= 0x30u) {
        func_088978B4(game, part);
        if (part == first) break;
    }
    func_088A7548(game, workspace);
}

// For count > 0: func_08A3A330(target, the float of the held object (virtual +0x54)).
GT_FUNCTION(0x08A3B428u, func_08A3B428, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    with_call_target(game, source, static_cast<s32>(count), holder, [&](u32 target, u32 object) {
        const float value = call_virtual(game, object, 0x54u, {object}).f0;
        func_08A3A330(game, target, value);
    });
}

// For count > 0: func_08A3A338(target, the byte of the held object (virtual +0x30)).
GT_FUNCTION(0x08A3B540u, func_08A3B540, Void, (Game &game, u32, u32 source, u32 count, u32 holder)) {
    with_call_target(game, source, static_cast<s32>(count), holder, [&](u32 target, u32 object) {
        const u32 value = call_virtual(game, object, 0x30u, {object}).v0 & 0xFFu;
        func_08A3A338(game, target, value);
    });
}

} // namespace gt::game
