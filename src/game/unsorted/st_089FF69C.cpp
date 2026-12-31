// Structured rewrites of functions from 089FF69C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CA8.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089F.hpp"
#include "gt/types/08A0.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/089A.hpp"
#include "gt/functions/089F.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FF69C {

using namespace gt::game::structured;

namespace {

// The float that virtual `slot` of the object pointed to by `holder` returns.
static float member_value_081(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 slot) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {text_08CA8B0C});
    const u32 table = word(rt, object);
    const u32 method = word(rt, table + slot);
    give_pair(ctx, method, table);
    return call_float(rt, ctx, method, {object});
}

} // namespace

} // namespace st_089FF69C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089FF69C;

// Converts the script values at a3 (two or three of them, a2 says how many) into holders, calls virtual `slot` of the target that
// `make_target` builds from a1, then destroys the holders. `class_name` goes to the null check of the target.
static u32 call_setter_081(Game &game, u32 script, u32 count, u32 values, u32 make_target, u32 convert, u32 slot, u32 class_name) {
    GT_FRAME(0x30u);
    if (count == 2u) {
        GT_LOCAL(u32, target, 8u);
        GT_LOCAL(u32, first, 4u);
        GT_LOCAL(u32, second, 0u);
        low_word_before(game, 2u);
        call_address(game, make_target, {address_of(target), script, count, values});
        call_address(game, convert, {address_of(first), values});
        call_address(game, convert, {address_of(second), values + 4u});
        const u32 object = target;
        if (object == 0u) gt_core_null_object_check(game);
        const u32 table = word(game, object);
        const u32 method = word(game, table + slot);
        low_word_before(game, table);
        call_address(game, method, {object, 0u, first, second});
        gt_core_holder_destroy(game, &second);
        gt_core_holder_destroy(game, &first);
        return gt_core_holder_destroy(game, &target);
    }
    if (count != 3u) return 3u;
    GT_LOCAL(u32, target, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    GT_LOCAL(u32, third, 0xCu);
    call_address(game, make_target, {address_of(target), script, count, values});
    mRenderContext_holder_from(game, &first, values);
    call_address(game, convert, {address_of(second), values + 4u});
    call_address(game, convert, {address_of(third), values + 8u});
    const u32 object = target;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 table = word(game, object);
    const u32 method = word(game, table + slot);
    low_word_before(game, table);
    call_address(game, method, {object, first, second, third});
    gt_core_holder_destroy(game, &third);
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
    return gt_core_holder_destroy(game, &target);
}

// With three or more values at a3: reads an integer and two floats from their objects and passes them, with `flag`, to
// 0x08A01C8C on the target that 0x08A01338 builds from a1.
static void apply_three_values_081(Game &game, u32 script, s32 count, u32 values, u32 flag) {
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_0, 0u);
    if (count < 3) return;
    u32 object = word(game, values);
    if (object == 0u) gt_core_null_object_check(game);
    const u32 first = call_virtual(game, object, 0x3Cu, {object}).v0;
    const float second = member_value_081(game.rt, game.ctx, values + 4u, 0x54u);
    const float third = member_value_081(game.rt, game.ctx, values + 8u, 0x54u);
    mComposite_holder_from(game, address_of(local_0), script);
    object = local_0;
    if (object == 0u) gt_core_null_object_check(game);
    lay_out_nodes_in_grid(game, object, flag, first, second, third);
    gt_core_holder_destroy(game, &local_0);
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x1D0.
GT_FUNCTION(0x089FF69Cu, MCompositeActor_replaceChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    return call_setter_081(game, script, count, values, 0x089FF65Cu, 0x08A0FD80u, 0x1D0u, text_08CA8A30);
}

// Script binding: sets one or two values (a3, count a2) on the object of script a1 through virtual slot 0x1CC.
GT_FUNCTION(0x089FF904u, MCompositeActor_appendChild, Word, (Game &game, u32, u32 script, u32 count, Ptr<Object_089FF904_3> values)) {
    GT_FRAME(0x20u);
    if (count == 1u) {
        GT_LOCAL(u32, target, 4u);
        GT_LOCAL(u32, value, 0u);
        mCompositeActor_holder_from(game, address_of(target), script);
        mActor_holder_from_2(game, address_of(value), address_of(values->f0));
        const u32 object = target;
        if (object == 0u) gt_core_null_object_check(game);
        call_virtual(game, object, 0x1CCu, {object, 0u, value});
        gt_core_holder_destroy(game, &value);
        return gt_core_holder_destroy(game, &target);
    }
    if (count != 2u) return 2u;
    GT_LOCAL(u32, target, 0u);
    GT_LOCAL(u32, first, 4u);
    GT_LOCAL(u32, second, 8u);
    mCompositeActor_holder_from(game, address_of(target), script);
    mRenderContext_holder_from(game, &first, pointer_cast<Object_089AB2C4_1>(values));
    mActor_holder_from_2(game, address_of(second), address_of(values->second_holder));
    const u32 object = target;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0x1CCu, {object, first, second});
    gt_core_holder_destroy(game, &second);
    gt_core_holder_destroy(game, &first);
    return gt_core_holder_destroy(game, &target);
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x1C4.
GT_FUNCTION(0x089FFA1Cu, MCompositeActor_insertChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    return call_setter_081(game, script, count, values, 0x089FF65Cu, 0x08A0FD80u, 0x1C4u, text_08CA8A30);
}

// Script binding: when a2 > 0, passes the value at a3 to 0x08A003F8 on the object of script a1.
GT_FUNCTION(0x08A014DCu, MComposite_movetoLast, Void, (Game &game, u32, u32 script, s32 count, Ptr<Object_0880B184_2> values)) {
    GT_FRAME(0x20u);
    if (count <= 0) return;
    GT_LOCAL(u32, target, 0u);
    GT_LOCAL(u32, value, 4u);
    mComposite_holder_from(game, address_of(target), script);
    mWidget_holder_from(game, address_of(value), values);
    const Ptr<Object_08A003F8> object = target;
    if (object == 0u) gt_core_null_object_check(game);
    move_child_to_last(game, object, value);
    gt_core_holder_destroy(game, &value);
    gt_core_holder_destroy(game, &target);
}

// Script binding: sets two or three values (a3, count a2) on the object of script a1 through virtual slot 0x230.
GT_FUNCTION(0x08A01780u, MComposite_insertChild, Word, (Game &game, u32, u32 script, u32 count, u32 values)) {
    return call_setter_081(game, script, count, values, 0x08A01338u, 0x08969244u, 0x230u, text_08CA8B14);
}

// Script binding: with three or more values (a3, count a2) calls 0x08A01C8C with flag 0 on the object of script a1.
GT_FUNCTION(0x08A01EE8u, MComposite_arrangeRowAuto, Void, (Game &game, u32, u32 script, s32 count, u32 values)) {
    apply_three_values_081(game, script, count, values, 0u);
}

// Script binding: with three or more values (a3, count a2) calls 0x08A01C8C with flag 1 on the object of script a1.
GT_FUNCTION(0x08A01FFCu, MComposite_arrangeColAuto, Void, (Game &game, u32, u32 script, s32 count, u32 values)) {
    apply_three_values_081(game, script, count, values, 1u);
}

// Stores into the string at a0 the text that 0x08A76AAC makes from the value of the object of script source.
GT_FUNCTION(0x08A0255Cu, mComposite_first_window, Word, (Game &game, u32 string, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, target, 8u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, value, 0u);
    mComposite_holder_from(game, address_of(target), source);
    const Ptr<Object_08A00B0C> object = target;
    if (object == 0u) gt_core_null_object_check(game);
    value = find_first_unflagged_child_2(game, object);
    Holder_copy_2(game, address_of(text), address_of(value));
    if (string != address_of(text)) gt_core_holder_reset(game, string, text);
    gt_core_holder_destroy(game, &text);
    return gt_core_holder_destroy(game, &target);
}

// Assigns the string a1 points to (length at text - 0xC) to the one at a0 + 0x104, then calls 0x08A02110(a0, 1). An equal
// string is skipped if it is empty or the word at a0 + 0x108 is set; an empty new string releases the old block instead.
GT_FUNCTION(0x08A0268Cu, mComposite_set_mask_path, Word, (Game &game, Ptr<Object_08A02110> self, Ptr<u32> source, u32, u32, u32, u32, u32, u32)) {
    const Ptr<u32> string = address_of(self->mask_path);
    GT_FRAME(0x30u);
    const Ptr<Object_08838DA8_1> incoming = *source;
    const Ptr<Object_08838DA8_1> current = *string;
    const u32 incoming_length = word(game, incoming - 0xCu);
    put(game, frame.at(8u), incoming_length);
    const u32 current_length = word(game, current - 0xCu);
    const Ptr<Object_08A0268C_shorter> shorter = current_length < incoming_length ? frame.at(0xCu) : frame.at(8u);
    put(game, frame.at(0xCu), current_length);
    const u32 difference = gt_libc_memcmp(game, incoming, current, shorter->length);
    if (difference == 0u && incoming_length == current_length) {
        if (word(game, current - 0xCu) == 0u) {
            return 0u;
        }
        const u32 field_108 = self->mask_path_id;
        if (field_108 != 0u) {
            return field_108;
        }
    }
    const u32 length = word(game, incoming - 0xCu);
    if (length != 0u) {
        String_assign(game, string, source);
    } else {
        const u32 empty_block = &g_empty_string_sentinel;
        const u32 previous = frame.at(4u);
        put(game, previous, empty_block + 0xCu);
        swap_strings(game, previous, string);
        const u32 text = word(game, previous);
        const u32 block = text - 0xCu;
        if (block != empty_block && signed_of(exchange_and_add(game, text - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, block);
        }
    }
    return reload_object_from_name(game, self, 1u);
}

} // namespace gt::game

