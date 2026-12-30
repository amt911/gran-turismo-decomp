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

// 0x08981620 family (a0 = the output string, object_holder unused, a2 = a count, a3 = pointer to the source object): with a count of at
// most 0 a float of the looked-up object is formatted and assigned to the output; otherwise the source object's virtual
// +0x54 supplies the float, which is written at +0xF0+write_offset and at +0xF0+second_write_offset of the looked-up
// object (and the flag byte at +0xF0+0xC4 set). v0 is the release call's result.
u32 update_float_field(Game &game, u32 out, u32 object_holder, u32 count, u32 source, u32 lookup, u32 read_offset, u32 write_offset, u32 second_write_offset, u32 missing_object_message, u32 missing_source_message, bool reload_text_into_a1 = false) {
    GT_FRAME(0x20u);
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
    // The asm loads object_holder = word(text) in the delay slot of `beq out, text`, so it holds on both paths.
    if (out != address_of(text)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &text);
    return gt_core_holder_destroy(game, &handle);
}

} // namespace

GT_FUNCTION(0x0898C440u, mTextFace_scale_x, Word, (Game &game, u32 out, u32 a1, u32 count, Ptr<Object_0898C440_3> source)) {
    return update_float_field(game, out, a1, count, source, 0x089896CCu, 0x1ACu, 0xBCu, 0x40u, text_08CA39F0, text_08CA39E8, true);
}

} // namespace gt::game
