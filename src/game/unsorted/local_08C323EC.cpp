// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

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

GT_FUNCTION(0x08C323ECu, Class_08CD5488_insert_u16_key, Word, (Game &game, Ptr<Object_08C313D4>, u32 tree, Ptr<Object_08C323EC_2> holder)) {
    return tree_insert(game, tree, holder, 0x08C31AD8u, 0x08C31490u, KeyKind::UnsignedHalf);
}

} // namespace gt::game
