// Functions that share the helpers of this file.
#include "gt/globals/08CA3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0898.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

// The same as update_float_field, with the asm's `lw $object_holder` (the delay slot of the `beq` on `out == text`) made explicit: it runs
// on both paths, so the release of the text sees the text's word in $object_holder even when no assignment is made. The other family
// members keep update_float_field until they are checked the same way.
u32 update_float_field_a1(Game &game, u32 out, u32 object_holder, u32 count, u32 source, u32 lookup, u32 read_offset, u32 write_offset, u32 second_write_offset, u32 missing_object_message, u32 missing_source_message) {
    GT_FRAME(0x20u);
    // The s-registers hold what the original keeps in them at each call (a callee spills them to its frame).
    if (static_cast<s32>(count) > 0) {
        GT_LOCAL(u32, handle, 0u);
        call_address(game, lookup, {address_of(handle), object_holder});
        const u32 holder = handle;
        if (holder == 0u) gt_core_null_object_check(game);
        const u32 object = word(game, source);
        if (object == 0u) gt_core_null_object_check(game);
        const float value = call_pointer(game, word(game, word(game, object) + 0x54u), {object}).f0;
        const u32 fields = holder + 0xF0u;
        put8(game, fields + 0xC4u, 1u);
        put_float(game, fields + write_offset, value);
        put_float(game, fields + second_write_offset, value);
        return gt_core_holder_destroy(game, &handle);
    }
    GT_LOCAL(u32, handle, 4u);
    call_address(game, lookup, {address_of(handle), object_holder});
    const u32 object = handle;
    if (object == 0u) gt_core_null_object_check(game);
    const float value = float_at(game, object + read_offset);
    GT_LOCAL(u32, text, 8u);
    adhoc_new_float_object(game, address_of(text), value);
    const u32 text_word = text;
      // the asm's `lw $object_holder` in the delay slot of the `beq` below: loaded on both paths
    if (out != address_of(text)) gt_core_holder_reset(game, out, text_word);
    gt_core_holder_destroy(game, &text);
    return gt_core_holder_destroy(game, &handle);
}

} // namespace

GT_FUNCTION(0x08981620u, mToolTipFace_scale_x, Word, (Game &game, u32 out, u32 object_holder, u32 count, Ptr<Object_08981620_3> source)) {
    return update_float_field_a1(game, out, object_holder, count, source, 0x0897E844u, 0x1ACu, 0xBCu, 0x40u, text_08CA3400, text_08CA3390);
}

} // namespace gt::game
