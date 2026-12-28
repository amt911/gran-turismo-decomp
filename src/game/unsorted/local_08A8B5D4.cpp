// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// ---- The two-argument predicate builders -----------------------------------------------------------------------------
// Shared shape: a3's callable is invoked through vtable slot 0x58 with (a0 = the callable, a1 = the slot); the words at
// a0-entry +0x18 / +0x1C, that answer and the v1 the virtual call left go to a comparison helper (0x08B712B0 / 0x08B71394 /
// 0x08B6683C / 0x08B71B30), whose answer and v1 build the predicate with 0x08A8B098. 0x08A8B098 reads a0/a2/a3 only.
u32 predicate_from_member_call(Game &game, u32 a0, u32 destination, u32 a3, u32 compare) {
    Frame frame(game, 0x30u);
    const u32 first = word(game, a0 + 0x18u);
    const u32 second = word(game, a0 + 0x1Cu);
    const u32 callable = word(game, a3);
    if (callable == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, callable);
    const u32 slot = word(game, vtable + 0x58u);
    const GuestResult both = call_pointer(game, slot, {callable, slot});
    const u32 answer = both.v0;
    const u32 left_v1 = both.v1;  // the delay slot of the compare call copies the virtual call's v1 into a3
    const GuestResult compared = call_address(game, compare, {first, second, answer, left_v1});
    func_08A8B098(game, frame.at(0u), second, compared.v0, compared.v1);
    if (destination != frame.at(0u)) gt_core_holder_reset(game, destination, word(game, frame.at(0u)));
    return gt_core_holder_destroy(game, frame.at(0u));
}

// 0x08C3216C / 0x08C322AC (a0 = unused, a1 = tree, a2 = holder of the node): find the node (0x08C317CC / 0x08C318D0) into
// the frame, then either release the helper's temporary with 0x08C3141C / 0x08C3144C or destroy the found node's value
// through vtable slot 0xF4 and release the temporary. v0 = 0x08A5B9EC's answer.
u32 map_erase(Game &game, u32 tree, u32 holder, u32 find, u32 release) {
    Frame frame(game, 0x20u);
    const u32 position = frame.at(8u);
    const u32 temporary = frame.at(4u);
    call_address(game, find, {tree, position});
    const u32 node = word(game, holder);
    u32 result;
    if (node == 0u) {
        call_address(game, release, {temporary, position, word(game, position), word(game, position + 4u)});
        if (holder != temporary) gt_core_holder_reset(game, holder, word(game, temporary));
        result = gt_core_holder_destroy(game, temporary);
    } else {
        const u32 vtable = word(game, node);
        const u32 destructor = word(game, vtable + 0xF4u);
        call_address(game, release, {frame.at(0u), position, word(game, position), word(game, position + 4u)});
        call_pointer(game, destructor, {node, frame.at(0u)});
        result = gt_core_holder_destroy(game, frame.at(0u));
    }
    return result;
}

enum class KeyKind { UnsignedHalf, UnsignedByte, SignedHalf };

u32 shape_key(Runtime &rt, u32 at, KeyKind kind) {
    switch (kind) {
    case KeyKind::UnsignedHalf: return u16_at(rt, at);
    case KeyKind::UnsignedByte: return u8_at(rt, at);
    case KeyKind::SignedHalf: return static_cast<u32>(s16_at(rt, at));
    }
    return 0u;
}

u32 tree_insert(Game &game, u32 tree, u32 holder, u32 find, u32 insert, KeyKind kind) {
    Frame frame(game, 0x30u);
    const u32 key_at = frame.at(0u);
    const u32 temporary = frame.at(4u);
    call_address(game, find, {tree, key_at});
    const u32 node = word(game, holder);
    u32 result;
    if (node == 0u) {
        call_address(game, insert, {frame.at(8u), shape_key(game, key_at, kind)});
        if (holder != frame.at(8u)) gt_core_holder_reset(game, holder, word(game, frame.at(8u)));
        result = gt_core_holder_destroy(game, frame.at(8u));
    } else {
        const u32 vtable = word(game, node);
        const u32 destructor = word(game, vtable + 0xF4u);
        call_address(game, insert, {temporary, shape_key(game, key_at, kind)});
        call_pointer(game, destructor, {node, temporary});
        result = gt_core_holder_destroy(game, temporary);
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08A8B5D4u, func_08A8B5D4, Word, (Game &game, Ptr<Object_08A8B5D4> a0, u32 destination, u32, Ptr<Object_08A8B5D4_3> a3)) {
    return predicate_from_member_call(game, a0, destination, a3, 0x08B6683Cu);
}

GT_FUNCTION(0x08C3216Cu, func_08C3216C, Word, (Game &game, Ptr<Object_08C313BC>, u32 tree, Ptr<Object_08C3216C_2> holder)) {
    return map_erase(game, tree, holder, 0x08C317CCu, 0x08C3141Cu);
}

GT_FUNCTION(0x08C32494u, func_08C32494, Word, (Game &game, Ptr<Object_08C313DC>, u32 tree, Ptr<Object_08C32494_2> holder)) {
    return tree_insert(game, tree, holder, 0x08C31BE0u, 0x08C314D8u, KeyKind::UnsignedByte);
}

} // namespace gt::game
