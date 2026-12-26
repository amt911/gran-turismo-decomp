// Functions that share the helpers of this file.
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

GuestResult own_call_virtual(Game &game, u32 object, u32 offset, std::initializer_list<u32> arguments) {
    const u32 table = word(game, object);
    const u32 function = word(game, table + offset);
    low_word_before(game, table);
    return call_address(game, function, arguments);
}

} // namespace

// 0x08A7210C (a0 = destination, a1 = name, a2 = mode, a3 = pair of objects): mode 3 clamps the length of one object (+4's virtual
// 0x3C) plus the other's (+8) against the size (virtual 0xD8) of the one at sp+8 built by 0x08A76ABC, and hands the slice (virtual
// 0xDC at the start) to the builder 0x08A71E70 makes; the result (0 when the start is past the end) goes into the destination.
GT_FUNCTION(0x08A7210Cu, adhoc_init_26E364_write, Word, (Game &game, u32 destination, u32 name, u32 mode, u32 pair_value)) {
    Frame frame(game, 0x40u);
    if (mode != 3u) {
        return 3u;
    }
    const u32 source_slot = frame.at(8);
    func_08A76ABC(game, source_slot, pair_value);
    u32 first = word(game, pair_value + 4u);
    if (first == 0u) gt_core_null_object_check(game);
    const u32 start = own_call_virtual(game, first, 0x3Cu, {first}).v0;
    u32 second = word(game, pair_value + 8u);
    if (second == 0u) gt_core_null_object_check(game);
    u32 length = own_call_virtual(game, second, 0x3Cu, {second}).v0;
    u32 source = word(game, source_slot);
    if (source == 0u) gt_core_null_object_check(game);
    u32 size = own_call_virtual(game, source, 0xD8u, {source}).v0;
    u32 value = 0u;
    if (start < size) {
        source = word(game, source_slot);
        if (source == 0u) gt_core_null_object_check(game);
        size = own_call_virtual(game, source, 0xD8u, {source, 0u}).v0;  // a1 = 0 from the delay slot at 0x08A721D8
        if (size < start + length) {
            source = word(game, source_slot);
            if (source == 0u) gt_core_null_object_check(game);
            length = own_call_virtual(game, source, 0xD8u, {source, 0u}).v0 - start;
        }
        const u32 builder_slot = frame.at(4);
        func_08A71E70(game, builder_slot, name);
        const u32 builder = word(game, builder_slot);
        if (builder == 0u) gt_core_null_object_check(game);
        const u32 build = word(game, word(game, builder) + 0x10Cu);
        source = word(game, source_slot);
        if (source == 0u) gt_core_null_object_check(game);
        const u32 piece = own_call_virtual(game, source, 0xDCu, {source, start}).v0;
        value = call_address(game, build, {builder, piece, length}).v0;
        gt_core_holder_destroy(game, builder_slot);
    }
    adhoc_new_integer_object(game, frame.at(0), value);
    {
        u32 temporary = frame.at(0);
        if (destination != temporary) gt_core_holder_reset(game, destination, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    return gt_core_holder_destroy(game, source_slot);
}

} // namespace gt::game
