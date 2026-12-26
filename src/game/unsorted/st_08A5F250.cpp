// Structured rewrites of functions from 08A5F250 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Formats the 64-bit field at source+0x18 through a text stream on the stack and assigns the text to *result.
GT_FUNCTION(0x08A5F250u, func_08A5F250, Word, (Game &game, u32 result, u32 source)) {
    Frame frame(game, 0x20u);
    const u32 stream = frame.at(4u);
    func_08AAB5DC(game, stream);
    const u32 low = word(game, source + 0x18u);  // read before the call's delay slot stores a3
    func_08AAB98C(game, stream, 0u, low, word(game, source + 0x1Cu));
    const u32 text = func_08AAB540(game, stream);
    func_08B88F44(game, result, text);
    const u32 data = word(game, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        const s32 count = static_cast<s32>(func_08B60804(game, data - 4u, 0xFFFFFFFFu));
        if (count <= 0) func_08B8542C(game, header);
    }
    return result;
}

// Tail call to 0x08A5F730 with build 1 and priority 0xFFFF.
GT_FUNCTION(0x08A5F780u, func_08A5F780, Word, (Game &game)) {
    return func_08A5F730(game, 1u, 0xFFFFu);
}

// Stores into the holder target a new bool object from 0x08A97A6C telling whether self+0x14 equals virtual slot 0x4C
// of the object at *holder (a null object is reported through 0x08A5BB7C), then destroys the temporary holder.
GT_FUNCTION(0x08A600E4u, func_08A600E4, Word, (Game &game, u32 self, u32 target, u32, u32 a3)) {
    const u32 object = word(game, a3);
    Frame frame(game, 0x20u);
    const u32 expected = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 actual = call_virtual(game, object, 0x4Cu, {object}).v0;
    adhoc_new_bool_object(game, frame.at(0u), expected == actual ? 1u : 0u);
    if (target != frame.at(0u)) gt_core_holder_reset(game, target, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Stores into the holder out a new bool object from 0x08A97A6C telling whether self+0x14 differs from virtual slot 0x4C
// of the object at *holder (a null object is reported through 0x08A5BB7C), then destroys the temporary holder.
GT_FUNCTION(0x08A60168u, func_08A60168, Word, (Game &game, u32 self, u32 out, u32, u32 a3)) {
    const u32 object = word(game, a3);
    Frame frame(game, 0x20u);
    const u32 mine = word(game, self + 0x14u);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 theirs = call_virtual(game, object, 0x4Cu, {object}).v0;
    adhoc_new_bool_object(game, frame.at(0u), mine != theirs ? 1u : 0u);
    if (out != frame.at(0u)) gt_core_holder_reset(game, out, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Tail call to 0x08A608E4 with the object at 0x08CFF1B8; v0 is preset to 0x08D00000.
GT_FUNCTION(0x08A60A84u, func_08A60A84, Word, (Game &game)) {
    return func_08A608E4(game, word(game, 0x08CFF1B8u));
}

// Tail call to 0x08A60BFC with build 1 and priority 0xFFFF.
GT_FUNCTION(0x08A60C4Cu, func_08A60C4C, Word, (Game &game)) {
    return func_08A60BFC(game, 1u, 0xFFFFu);
}

// Constructor of self: base init 0x08A76ACC, vtable 0x08CD2468, member +0x14 constructed by 0x08A61BC0, and the two-word
// ring at +0x18 pointing at itself; returns self+0x18.
GT_FUNCTION(0x08A60E10u, func_08A60E10, Void, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    func_08A76ACC(game, self);
    put(game, self, 0x08CD2468u);
    func_08A61BC0(game, self + 0x14u, 0x08CF6ED8u);
    const u32 ring = self + 0x18u;
    put(game, self + 0x18u, ring);
    put(game, ring + 4u, ring);
}

// Tail call to 0x08A61310 with the object at 0x08CFF1D4; v0 is preset to 0x08D00000.
GT_FUNCTION(0x08A61438u, func_08A61438, Word, (Game &game)) {
    return func_08A61310(game, word(game, 0x08CFF1D4u));
}

// Tail call to 0x08A619FC with build 1 and priority 0xFFFF.
GT_FUNCTION(0x08A61A78u, func_08A61A78, Word, (Game &game)) {
    return func_08A619FC(game, 1u, 0xFFFFu);
}

// Index of the element at self+0x38 in the table at self+0x34: 0 when the table is null, else
// (self+0x38 - table.owner+0x1C) / 4 with owner at table+0x30 (null owner is reported through 0x08A5BB7C).
GT_FUNCTION(0x08A61D78u, func_08A61D78, Word, (Game &game, u32 self)) {
    Frame frame(game, 0x10u);
    const u32 table = word(game, self + 0x34u);
    if (table == 0u) {
        return 0u;
    }
    const u32 owner = word(game, table + 0x30u);
    const u32 end = word(game, self + 0x38u);
    if (owner == 0u) gt_core_null_object_check(game);
    const u32 base = word(game, owner + 0x1Cu);
    return static_cast<u32>(static_cast<s32>(end - base) >> 2);
}

// Tail call to 0x08A62010 with the object at 0x08CFF1F4; v0 is preset to 0x08D00000.
GT_FUNCTION(0x08A62170u, func_08A62170, Word, (Game &game)) {
    return func_08A62010(game, word(game, 0x08CFF1F4u));
}

} // namespace gt::game
