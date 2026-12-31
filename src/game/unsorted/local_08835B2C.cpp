// Functions that share the helpers of this file.
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CBF.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 map_insert(Game &game, u32 map, u32 holder, u32 key_function) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    u32 inserted = 1u;
    const u32 tree = word(game, holder);
    if (tree == 0u) {
        gt_core_holder_reset(game, map, 0u);
        low_word_before(game, inserted);
        return inserted;
    }
    const u32 key = call_address(game, key_function, {map, 0u}).v0;
    if (gt_game_isInstanceOf(game, tree, key) != 0u) {
        gt_core_holder_reset(game, map, word(game, holder));
        return inserted;
    }
    inserted = 0u;  // the call's delay slot
    Holder_make_empty(game, address_of(local_0));
    const u32 node = local_0;
    if (node != 0u) {
        inserted = 1u;  // that call's delay slot
        gt_core_holder_reset(game, map, node);
    }
    gt_core_holder_destroy(game, &local_0);
    return inserted;
}

// --- a map erase through the holder's node (3 addresses) -----------------------------------------------------
// a1 = the argument `prepare` takes in a0 (with a1 = the pair at sp+8 it fills), a2 = the holder. With no node,
// `erase` runs on the pair at sp+4 with the two words `prepare` returned, the holder is released when it is not
// that pair, and the temporary is destroyed. With a node, `erase` runs on the frame and the node's virtual at
// vtable + 0xF4 (a0 = node, a1 = the frame) does the work before the same destruction. v0 = gt_core_holder_destroy's.
u32 map_erase(Game &game, u32 argument_value, u32 holder, u32 prepare, u32 erase) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const u32 pair_value = frame.at(8u);
    GT_LOCAL(u32, temporary, 4u);
    call_address(game, prepare, {argument_value, pair_value});
    const u32 node = word(game, holder);
    if (node == 0u) {
        call_address(game, erase, {address_of(temporary), pair_value, word(game, pair_value), word(game, pair_value + 4u)});
        if (holder != address_of(temporary)) gt_core_holder_reset(game, holder, temporary);
        return gt_core_holder_destroy(game, &temporary);
    }
    const u32 target = word(game, word(game, node) + 0xF4u);
    call_address(game, erase, {address_of(local_0), pair_value, word(game, pair_value), word(game, pair_value + 4u)});
    call_address(game, target, {node, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0);
}

// --- assign into a string object (2 addresses) ---------------------------------------------------------------
// a0 = the string object, a1 = a value passed through, a2 = an offset added to the object's data pointer. The
// first call (a0 = data + offset, a1 = the object's length, a2 = a1) returns the destination block; its byte
// content (0xC) is copied when the length is 1 (gt_libc_memcpy otherwise), the length is stored at +0, a marker byte
// (the const char at `marker`) follows the content, +8 is zeroed, and v0 = the block + 0xC.
u32 string_assign(Game &game, u32 self, u32 value, u32 offset, u32 first_call, u32 marker) {
    GT_FRAME(0x10u);
    const u32 block = call_address(game, first_call, {word(game, self) + offset, word(game, self + 4u), value}).v0;
    u32 length = word(game, self);
    const u32 content = block + 0xCu;
    if (length != 0u) {
        if (length == 1u) put8(game, content, u8_at(game, self + 0xCu));
        else gt_libc_memcpy(game, content, self + 0xCu, length);
        length = word(game, self);
    }
    const u32 terminator = u8_at(game, marker);
    put(game, block, length);
    put(game, block + 8u, 0u);
    put8(game, content + length, terminator);
    return content;
}

} // namespace

GT_FUNCTION(0x08835B2Cu, mRaceSound_take_or_empty, Word, (Game &game, Ptr<u32> map, u32 holder)) {
    return map_insert(game, map, holder, 0x08835940u);
}

GT_FUNCTION(0x088434FCu, mRaceBuildParameter_take_or_empty, Word, (Game &game, Ptr<u32> map, u32 holder)) {
    return map_insert(game, map, holder, 0x088433FCu);
}

GT_FUNCTION(0x08A324ECu, mXml_take_or_empty, Word, (Game &game, Ptr<u32> map, u32 holder)) {
    return map_insert(game, map, holder, 0x08A32270u);
}

GT_FUNCTION(0x08A93B7Cu, hByteStream_take_or_empty, Void, (Game &game, u32 map, u32 holder)) {
    map_insert(game, map, holder, 0x08A93690u);
}

GT_FUNCTION(0x08B854DCu, assign_substring, Word, (Game &game, Ptr<Object_08B854DC> self, u32 value, u32 offset)) {
    return string_assign(game, self, value, offset, 0x08B8543Cu, &g_narrow_string_terminator);
}

GT_FUNCTION(0x08B94288u, assign_string_at_offset, Word, (Game &game, Ptr<Object_08B854DC> self, u32 value, u32 offset)) {
    return string_assign(game, self, value, offset, 0x08B93B20u, &g_counted_string_terminator);
}

GT_FUNCTION(0x08C3253Cu, Class_08CD5448_erase_keyed_entry, Word, (Game &game, Ptr<Object_08C313F4>, u32 argument_value, Ptr<Object_08C3253C_2> holder)) {
    return map_erase(game, argument_value, holder, 0x08C31954u, 0x08C3150Cu);
}

} // namespace gt::game
