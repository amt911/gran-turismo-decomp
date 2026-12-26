// Functions that share the helpers of this file.
#include "gt/functions/0880.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/0899.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089B.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/089D.hpp"
#include "gt/functions/089E.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A2.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Reloads the object member at +0x38 of `self`: builds the member's name as a string and hands it to the virtual method +0x108,
// drops the string, takes the new object from `getter` (weak reference), releases the old one and registers `callback`.
u32 named_member_refresh(Game &game, u32 self, u32 name, u32 (*getter)(Game &), u32 callback) {
    Frame frame(game, 0x20u);
    const u32 string = frame.at(4u);
    const u32 method = word(game, word(game, self) + 0x108u);
    func_08B85EB8(game, string, name, frame.at(1u));
    call_address(game, method, {self, string});
    const u32 chars = word(game, string);
    const u32 rep = chars - 12u;
    if (rep != 0x08D74FD0u) {  // not the shared empty string
        const u32 old_count = func_08B60804(game, chars - 4u, 0xFFFFFFFFu);
        if (static_cast<s32>(old_count) <= 0) func_08B8542C(game, rep);
    }
    const u32 object = getter(game);
    if (object != 0u) gt_core_object_retain_weak(game, object);
    const u32 old_object = word(game, self + 0x38u);
    if (old_object != 0u) gt_core_object_release_weak(game, old_object);
    put(game, self + 0x38u, object);
    return func_08B8850C(game, self, 0x08CF6F14u, callback);
}

} // namespace

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x0880A924u, func_0880A924, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08C982DCu, func_08965B18, 0x0880A864u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x0880DA5Cu, func_0880DA5C, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08C98650u, func_08965B18, 0x0880D99Cu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08976BE4u, func_08976BE4, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA2EBCu, func_08993234, 0x08976B24u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08977108u, func_08977108, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA2F28u, func_089FE414, 0x08977048u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089921F0u, func_089921F0, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA4030u, func_089FF128, 0x08992130u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08992E7Cu, func_08992E7C, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA40A8u, func_08A0CF80, 0x08993068u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089A2A64u, func_089A2A64, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA4BD4u, func_08A0CF80, 0x089A29A4u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089B56F8u, func_089B56F8, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA58ACu, func_089FF128, 0x089B5638u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089CAEA0u, func_089CAEA0, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA674Cu, func_08A0CF80, 0x089CBB98u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089D52D0u, func_089D52D0, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA6D34u, func_089D5B30, 0x089D53BCu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089ED3D4u, func_089ED3D4, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA7D54u, func_08993234, 0x089ED314u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089ED8F8u, func_089ED8F8, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA7DC0u, func_089FE414, 0x089ED838u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x089FC7D0u, func_089FC7D0, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA870Cu, func_08A0CF80, 0x089FC710u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A0398Cu, func_08A0398C, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA8CF8u, func_08A003B4, 0x08A038CCu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A0C338u, func_08A0C338, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA9358u, func_08A0C918, 0x08A0C424u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A0C794u, func_08A0C794, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CA93D8u, func_08A0C918, 0x08A0C880u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A2A50Cu, func_08A2A50C, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CABC1Cu, func_08A76A94, 0x08A2A470u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A31FD8u, func_08A31FD8, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CACB40u, func_08A76A94, 0x08A32224u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A51FD0u, func_08A51FD0, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAF428u, func_08A5261C, 0x08A520BCu);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A52494u, func_08A52494, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAF4A0u, func_08A5261C, 0x08A52580u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A55BB8u, func_08A55BB8, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAF740u, func_08A5261C, 0x08A55CA4u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A594A8u, func_08A594A8, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAF980u, func_08A5261C, 0x08A59594u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A5996Cu, func_08A5996C, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAF9F8u, func_08A5261C, 0x08A59A58u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A59E34u, func_08A59E34, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAFA70u, func_08A5261C, 0x08A59F20u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A5A2FCu, func_08A5A2FC, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CAFAE8u, func_08A5261C, 0x08A5A3E8u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08A8E554u, func_08A8E554, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CB1D84u, func_08A76A94, 0x08A8C6E4u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08AABE14u, func_08AABE14, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CB322Cu, func_08A5261C, 0x08AABF00u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08AAC2DCu, func_08AAC2DC, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CB32A8u, func_08A5261C, 0x08AAC3C8u);
}

// Refreshes the named member of `self` (see named_member_refresh).
GT_FUNCTION(0x08AAC7A8u, func_08AAC7A8, Word, (Game &game, u32 self)) {
    return named_member_refresh(game, self, 0x08CB3320u, func_08A5261C, 0x08AAC894u);
}

} // namespace gt::game
