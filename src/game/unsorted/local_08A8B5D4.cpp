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
// Shared shape: callable_holder's callable is invoked through vtable slot 0x58 with (self = the callable, a1 = the slot); the words at
// self-entry +0x18 / +0x1C, that answer and the v1 the virtual call left go to a comparison helper (0x08B712B0 / 0x08B71394 /
// 0x08B6683C / 0x08B71B30), whose answer and v1 build the predicate with 0x08A8B098. 0x08A8B098 reads self/a2/callable_holder only.
u32 predicate_from_member_call(Game &game, u32 self, u32 destination, u32 callable_holder, u32 compare) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 first = word(game, self + 0x18u);
    const u32 second = word(game, self + 0x1Cu);
    const u32 callable = word(game, callable_holder);
    if (callable == 0u) gt_core_null_object_check(game);
    const u32 vtable = word(game, callable);
    const u32 slot = word(game, vtable + 0x58u);
    const GuestResult both = call_pointer(game, slot, {callable, slot});
    const u32 answer = both.v0;
    const u32 left_v1 = both.v1;  // the delay slot of the compare call copies the virtual call's v1 into callable_holder
    const GuestResult compared = call_address(game, compare, {first, second, answer, left_v1});
    construct_double_holder_in_place(game, &local_0, second, compared.v0, compared.v1);
    if (destination != address_of(local_0)) gt_core_holder_reset(game, destination, local_0);
    return gt_core_holder_destroy(game, &local_0);
}

// 0x08C3216C / 0x08C322AC (a0 = unused, a1 = tree, a2 = holder of the node): find the node (0x08C317CC / 0x08C318D0) into
// the frame, then either release the helper's temporary with 0x08C3141C / 0x08C3144C or destroy the found node's value
// through vtable slot 0xF4 and release the temporary. v0 = 0x08A5B9EC's answer.
u32 map_erase(Game &game, u32 tree, u32 holder, u32 find, u32 release) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 position = frame.at(8u);
    GT_LOCAL(u32, temporary, 4u);
    call_address(game, find, {tree, position});
    const u32 node = word(game, holder);
    u32 result;
    if (node == 0u) {
        call_address(game, release, {address_of(temporary), position, word(game, position), word(game, position + 4u)});
        if (holder != address_of(temporary)) gt_core_holder_reset(game, holder, temporary);
        result = gt_core_holder_destroy(game, &temporary);
    } else {
        const u32 vtable = word(game, node);
        const u32 destructor = word(game, vtable + 0xF4u);
        call_address(game, release, {address_of(local_0), position, word(game, position), word(game, position + 4u)});
        call_pointer(game, destructor, {node, address_of(local_0)});
        result = gt_core_holder_destroy(game, &local_0);
    }
    return result;
}

enum class KeyKind { UnsignedHalf, UnsignedByte, SignedHalf };

u32 shape_key(Game &game, u32 at, KeyKind kind) {
    switch (kind) {
    case KeyKind::UnsignedHalf: return u16_at(game, at);
    case KeyKind::UnsignedByte: return u8_at(game, at);
    case KeyKind::SignedHalf: return static_cast<u32>(s16_at(game, at));
    }
    return 0u;
}

u32 tree_insert(Game &game, u32 tree, u32 holder, u32 find, u32 insert, KeyKind kind) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_8, 8u);
    const u32 key_at = frame.at(0u);
    GT_LOCAL(u32, temporary, 4u);
    call_address(game, find, {tree, key_at});
    const u32 node = word(game, holder);
    u32 result;
    if (node == 0u) {
        call_address(game, insert, {address_of(local_8), shape_key(game, key_at, kind)});
        if (holder != address_of(local_8)) gt_core_holder_reset(game, holder, local_8);
        result = gt_core_holder_destroy(game, &local_8);
    } else {
        const u32 vtable = word(game, node);
        const u32 destructor = word(game, vtable + 0xF4u);
        call_address(game, insert, {address_of(temporary), shape_key(game, key_at, kind)});
        call_pointer(game, destructor, {node, address_of(temporary)});
        result = gt_core_holder_destroy(game, &temporary);
    }
    return result;
}

} // namespace

GT_FUNCTION(0x08A8B5D4u, predicate_from_member_call_2, Word, (Game &game, Ptr<Object_08A8B5D4> self, u32 destination, u32, Ptr<Object_08A8B5D4_3> callable_holder)) {
    return predicate_from_member_call(game, self, destination, callable_holder, 0x08B6683Cu);
}

GT_FUNCTION(0x08C3216Cu, Class_08CD5508_erase_map_entry, Word, (Game &game, Ptr<Object_08C313BC>, u32 tree, Ptr<Object_08C3216C_2> holder)) {
    return map_erase(game, tree, holder, 0x08C317CCu, 0x08C3141Cu);
}

GT_FUNCTION(0x08C32494u, Class_08CD5468_insert_u8_key, Word, (Game &game, Ptr<Object_08C313DC>, u32 tree, Ptr<Object_08C32494_2> holder)) {
    return tree_insert(game, tree, holder, 0x08C31BE0u, 0x08C314D8u, KeyKind::UnsignedByte);
}

} // namespace gt::game
