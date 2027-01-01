// Structured rewrites of functions from 08978E78 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C8B.hpp"
#include "gt/globals/08CA3.hpp"
#include "gt/globals/08CF4.hpp"
#include "gt/globals/08D69.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/089A.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/0897.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0897.hpp"
#include "gt/functions/089C.hpp"
#include "gt/functions/08A4.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08978E78 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the string whose characters start at `text` (the count is 4 bytes before them) and frees it on the
// last one; the shared empty string is left alone. `scratch` is a stack slot the deallocation receives.
static void release_string_056(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 empty_header = &g_empty_string_sentinel;
    const u32 header = text - 0xCu;
    give(ctx, empty_header);
    if (header == empty_header) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08978E78
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08978E78;

// Script accessor of the float at +0x170 of the object 0x08978000 finds. a0 = result holder, a2 = argument count: 0 returns the
// value in a new float object, 1 sets it from the script value whose holder a3 points at.
GT_FUNCTION(0x08978E78u, access_float_attribute, Word, (Game &game, u32 result, u32 source, u32 count, Ptr<Object_08978E78_3> arguments)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, lookup, 4u);
    if (count == 0u) {
        mUpdateContext_holder_from(game, &lookup, source);
        const Ptr<Object_08978E78_object> object = lookup;
        if (object == 0u) gt_core_null_object_check(game);
        GT_LOCAL(u32, holder, 0u);
        adhoc_new_float_object(game, address_of(holder), object->f170);
        const u32 created = holder;
        if (result != address_of(holder)) gt_core_holder_reset(game, result, created);
        gt_core_holder_destroy(game, &holder);
        return gt_core_holder_destroy(game, &lookup);
    } else if (count == 1u) {
        mUpdateContext_holder_from(game, &lookup, source);
        const Ptr<Object_08978E78_object_v2> object = lookup;
        if (object == 0u) gt_core_null_object_check(game);
        const Ptr<Object_08978E78_value> value = arguments->f0;
        if (value == 0u) gt_core_null_object_check(game);
        const u32 to_float = value->f0->f54;
        low_word_before(game, to_float);
        object->f170 = call_pointer(game, to_float, {value}).f0;
        return gt_core_holder_destroy(game, &lookup);
    } else {
        return 1u;
    }
}

// Script method: a0 = result holder, a2 = argument count, a3 = arguments. With an argument, converts it (virtual +0xC) to a
// string, runs 0x089C677C on it with the object of 0x089C9C34 and returns the answer as a new integer object.
GT_FUNCTION(0x0897A8BCu, MUpdateContext_existGpbBinary, Void, (Game &game, u32 result, u32, u32 count, Ptr<Object_0897A8BC_3> arguments)) {
    GT_FRAME(0x30u);
    if (signed_of(count) <= 0) return;

    GT_LOCAL(u32, lookup, 8u);
    get_shared_manager_singleton(game, address_of(lookup));
    const Ptr<Object_089C677C> target = lookup;
    if (target == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0897A8BC_value> value = arguments->f0;
    if (value == 0u) gt_core_null_object_check(game);

    GT_LOCAL(Object_089A32C4_1, text, 4u);
    const Ptr<Object_0897A8BC_table> table = value->method_table;
    low_word_before(game, table);
    call_address(game, table->fC, {address_of(text), value});

    const u32 answer = has_key_in_entries(game, target, &text);
    GT_LOCAL(u32, holder, 0xCu);
    adhoc_new_integer_object(game, address_of(holder), answer);
    const u32 created = holder;
    if (result != address_of(holder)) gt_core_holder_reset(game, result, created);
    gt_core_holder_destroy(game, &holder);

    release_string_056(game.rt, game.ctx, text.string_rep, frame.at(0u));
    gt_core_holder_destroy(game, &lookup);
}

// Script method: a0 = result holder, a2 = argument count, a3 = arguments. With two or more, converts the first (virtual +0xC) to
// a string, calls 0x089C4BA8 with it and two fields of the object from the second, and returns the answer as an integer object.
GT_FUNCTION(0x0897ABF8u, MUpdateContext_saveHostFile, Void, (Game &game, u32 result, u32, u32 count, Ptr<Object_0897ABF8_3> arguments)) {
    GT_FRAME(0x40u);
    if (signed_of(count) < 2) return;

    GT_LOCAL(u32, second_lookup, 0x10u);
    mBlob_holder_from_2(game, &second_lookup, arguments + 4u);
    GT_LOCAL(u32, lookup, 0xCu);
    get_shared_manager_singleton(game, address_of(lookup));
    const u32 target = lookup;
    if (target == 0u) gt_core_null_object_check(game);
    const u32 value = arguments->f0;
    if (value == 0u) gt_core_null_object_check(game);

    GT_LOCAL(u32, text, 8u);
    call_virtual(game, value, 0xCu, {address_of(text), value});

    const u32 first_read = second_lookup;
    u32 object = first_read;
    if (first_read == 0u) {
        gt_core_null_object_check(game);
        object = second_lookup;
    }
    if (object == 0u) gt_core_null_object_check(game);
    const u32 answer = func_089C4BA8(game);

    release_string_056(game.rt, game.ctx, text, frame.at(0u));
    gt_core_holder_destroy(game, &lookup);

    GT_LOCAL(u32, holder, 4u);
    adhoc_new_integer_object(game, address_of(holder), answer);
    const u32 created = holder;
    if (result != address_of(holder)) gt_core_holder_reset(game, result, created);
    gt_core_holder_destroy(game, &holder);
    gt_core_holder_destroy(game, &second_lookup);
}

// Script method taking one argument (a2 = count, a3 = arguments, a0 = result holder): converts it (virtual +0x3C), passes it to
// virtual +0x108 of the object 0x08978000 finds, which fills a string, and returns that string through 0x08A6D2D4.
GT_FUNCTION(0x0897AFF0u, MUpdateContext_getPadDeviceName, Word, (Game &game, u32 result, u32 source, u32 count, Ptr<Object_0897AFF0_3> arguments)) {
    GT_FRAME(0x30u);
    if (count != 1u) {
        return 1u;
    }

    GT_LOCAL(u32, lookup, 0xCu);
    mUpdateContext_holder_from(game, &lookup, source);
    const Ptr<Object_0897AFF0_object> object = lookup;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_0897AFF0_table> table = object->f0;
    const u32 value = arguments->f0;
    const u32 method = table->f108;
    if (value == 0u) gt_core_null_object_check(game);

    const u32 converted = call_virtual(game, value, 0x3Cu, {value}).v0;
    GT_LOCAL(u32, text, 4u);
    call_address(game, method, {address_of(text), object, converted});
    GT_LOCAL(u32, holder, 8u);
    StringObject_make(game, &holder, &text);
    const u32 created = holder;
    if (result != address_of(holder)) gt_core_holder_reset(game, result, created);
    gt_core_holder_destroy(game, &holder);

    release_string_056(game.rt, game.ctx, text, frame.at(0u));
    return gt_core_holder_destroy(game, &lookup);
}

// Resets a timer of the object in a0: +0x238 gets a duration chosen by the mode at 0x08D69524, scaled by half the float at +0x200.
// Also clears +0x205 and +0x234, and sets the byte at +0x206 to 20 when the state at +0x1EC is 3.
GT_FUNCTION(0x0897E2E0u, reset_timer, Word, (Game &game, Ptr<mToolTipFace> self)) {
    put8(game, self + 0x205u, 0u);
    float duration;
    switch (s32_at(game, &g_language_setting)) {
    case 10: duration = 6.0f; break;
    case 0: duration = 7.0f; break;
    case 11:
    case 12: duration = 5.0f; break;
    default: duration = 11.25f; break;
    }
    self->duration = duration;
    const float half_rate = float_at(game, self + 0x200u) * 0.5f;
    const float base = self->duration;
    const u32 state = word(game, self + 0x1ECu);
    self->scroll_rate = 0.0f;
    self->duration = base * half_rate;
    if (state == 3u) {
        put8(game, self + 0x206u, 20u);
        return 20u;
    } else {
        put8(game, self + 0x206u, 0u);
        return 3u;
    }
}

// Static constructor / destructor of the globals at 0x08CF40C4..0x08CF4100: a0 = 1 constructs, a0 = 0 destroys, both only when
// the priority a1 is 0xFFFF.
GT_FUNCTION(0x0897E594u, mToolTipFace_enlist_class, Word, (Game &game, u32 construct, u32 priority)) {
    {
        GT_FRAME(0x20u);
        GT_LOCAL(Object_08BEEA60_2, local_0, 0u);
        if (construct == 1u) {
            if (priority != 0xFFFFu) return 0xFFFFu;
            LightMutex_create(game, &g_tooltip_text_mutex);
            ClassRecord_enlist(game, &g_tooltip_face_class_record, text_08CA33B8, 0x240u, 0x0897E298u, 0x0897F128u, 0x0897E2BCu);
            func_0897D534(game, &g_tooltip_face_registry_entry, text_08CA33B8, 0x0897FCCCu, 0x0897FC88u);
            const u32 pair_high = g_08C8BF1C;
            const u32 pair_low = method_08C8BF18[0u];
            local_0.f0 = pair_low;
            local_0.f4 = pair_high;
            return initialize_free_list_node(game, &g_tooltip_face_free_list_node, text_08CA33C8, &local_0);
        }
        if (construct != 0u) {
            return 1u;
        }
        if (priority != 0xFFFFu) return 0xFFFFu;
    }
    return LightMutex_delete_mutex(game, &g_tooltip_text_mutex);
}

} // namespace gt::game

