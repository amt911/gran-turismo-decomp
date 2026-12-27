// Functions that share the helpers of this file.
#include "gt/types/08A0.hpp"
#include "gt/types/08A2.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Stores a boolean object in slot, resets target to it unless target is slot, then destroys slot; returns the destroy result.
u32 assign_bool_582(Game &game, u32 target, u32 slot, u32 value) {
    adhoc_new_bool_object(game, slot, value);
    if (target != slot) gt_core_holder_reset(game, target, word(game, slot));
    return gt_core_holder_destroy(game, slot);
}

} // namespace

// Writes the path's name (mode 0) or passes it to the owner object (mode 1); source is forwarded to the name lookup.
GT_FUNCTION(0x08A09274u, func_08A09274, Word, (Game &game, u32 out, u32 source, u32 mode, Ptr<Object_08A09274_3> args)) {
    Frame frame(game, 0x40u);
    const auto release = [&](u32 data) {
        if (data - 0xCu != 0x08D74FD0u) {
            if (s32(func_08B60804(game, data - 4u, 0xFFFFFFFFu)) <= 0) func_08B8542C(game, data - 0xCu);
        }
    };
    if (mode == 0u) {
        func_08A08228(game, frame.at(0xCu), source);
        const Ptr<Object_08A08384_1> name = word(game, frame.at(0xCu));
        if (name == 0u) gt_core_null_object_check(game);
        func_08A08384(game, frame.at(0x10u), name);
        func_08A6D2D4(game, frame.at(0x14u), frame.at(0x10u));
        if (out != frame.at(0x14u)) gt_core_holder_reset(game, out, word(game, frame.at(0x14u)));
        gt_core_holder_destroy(game, frame.at(0x14u));
        release(word(game, frame.at(0x10u)));
        return gt_core_holder_destroy(game, frame.at(0xCu));
    }
    if (mode == 1u) {
        func_08A08228(game, frame.at(8u), source);
        const u32 owner = word(game, frame.at(8u));
        if (owner == 0u) gt_core_null_object_check(game);
        const u32 object = args->f0;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0xCu, {frame.at(4u), object});
        func_08A07468(game, owner, frame.at(4u));
        release(word(game, frame.at(4u)));
        return gt_core_holder_destroy(game, frame.at(8u));
    }
    return 1u;
}

// Takes the settings record reached from the object, refreshes it when its byte +4 is set, and stores the value of
// 0x08B327AC(0x08D69170, 0) as a boolean object in the holder `object`.
GT_FUNCTION(0x08A2B5DCu, MSystemUtility_disconnectAdHoc, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08B0980C> owner = func_08B0979C(game);
    const Ptr<Object_08B2F44C> record = func_08B09A04(game, owner);
    if (record->f4 != 0u) func_08B3027C(game, record);
    const u32 value = func_08B327AC(game, 0x08D69170u, 0u);
    return assign_bool_582(game, object, frame.at(0u), value);
}

// Stores a boolean object in the holder target. With mode (a2) 1 the value is looked up by the key that the object in the
// holder holder gives (virtual +0x3C), otherwise by key 0.
GT_FUNCTION(0x08A2F1C8u, MPDINetwork_isInitializedCommunicator, Word, (Game &game, u32 target, u32, u32 mode, Ptr<Object_08A2F1C8_3> holder)) {
    Frame frame(game, 0x20u);
    u32 key = 0u;
    u32 slot = frame.at(0u);
    if (mode == 1u) {
        const u32 source = holder->f0;
        if (source == 0u) gt_core_null_object_check(game);
        key = call_virtual(game, source, 0x3Cu, {source, 0u}).v0;
        slot = frame.at(4u);
    }
    const u32 value = func_08B0A83C(game, word(game, 0x08CF6648u), key);
    return assign_bool_582(game, target, slot, value);
}

// Stores byte +6 of the singleton's settings record as a boolean object in the holder a0.
GT_FUNCTION(0x08A30918u, MPDINetwork_isAdHocMatchingEntryOpen, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x20u);
    const Ptr<Object_08A30918_record> record = func_08B09A04(game, word(game, 0x08CF6648u));
    return assign_bool_582(game, target, frame.at(0u), record->f6);
}

// Stores the value of 0x08B31AB4(0x08D69170) as a boolean object in the holder a0.
GT_FUNCTION(0x08A30D5Cu, MNetworkInterface_isUp, Word, (Game &game, u32 target)) {
    Frame frame(game, 0x20u);
    const u32 value = func_08B31AB4(game, 0x08D69170u);
    return assign_bool_582(game, target, frame.at(0u), value);
}

} // namespace gt::game
