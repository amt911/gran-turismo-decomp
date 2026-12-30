// Functions that share the helpers of this file.
#include "gt/types/shared.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B5.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/game/typed.hpp"
#include "gt/platform/files.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Looks up the object of the first entry of `list` (its virtual at +0x50), turns it into a number with `lookup`,
// and stores an integer object holding that number in the holder at `out`. Nothing is done when `count` is not positive.
void store_lookup(Game &game, u32 out, u32 count, u32 list, u32 (*lookup)(Game &, u32, u32)) {
    GT_FRAME(0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(game, list);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult value = call_virtual(game, object, 0x50u, {object});
    const u32 found = lookup(game, value.v0, value.v1);
    GT_LOCAL(u32, text, 0u);
    adhoc_new_integer_object(game, address_of(text), found);
    if (out != address_of(text)) gt_core_holder_reset(game, out, text);
    gt_core_holder_destroy(game, &text);
}

} // namespace

// Script method: gives in `out` what 0x0892FFA0 finds for the first of the `count` entries at `list`.
GT_FUNCTION(0x0883BB54u, MSpecDB_isExistID, Void, (Game &game, u32 out, u32 count, u32 list)) {
    store_lookup(game, out, count, list, has_key_for_ids_2);
}

// Script method: gives in `out` what 0x08930204 finds for the first of the `count` entries at `list`.
GT_FUNCTION(0x0883DC54u, MSpecDB_getIndexByCourseCode, Void, (Game &game, u32 out, u32 count, u32 list)) {
    store_lookup(game, out, count, list, find_name_index_in_table_34);
}

// Reads three floats from `source` and applies them to `object`: one reader and writer below 0.9 of its progress, another from there on.
GT_FUNCTION(0x08B4F548u, set_from_source_euler_angles, Word, (Game &game, Ptr<Vector4> object, Ptr<Object_08B4F548_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    const float progress = get_absolute_value(game, source);
    if (progress < float_of(0x3F666666u)) {
        func_08B50994(game, source, &local_0, &local_4, &local_8);
        return set_from_euler_zyx(game, object, local_0, local_4, local_8);
    }
    func_08B5099C(game, source, &local_0, &local_4, &local_8);
    return quaternion_from_euler_add_y(game, object, local_0, local_4, local_8);
}

// As 0x08B4F548, with the three floats read from the record at `source` by the readers of 0x08C52718 / 0x08C52670.
GT_FUNCTION(0x08B4F82Cu, set_from_mat3, Word, (Game &game, Ptr<Vector4> object, Ptr<Object_08B4F548_1> source)) {
    GT_FRAME(0x20u);
    GT_LOCAL(float, local_0, 0u);
    GT_LOCAL(float, local_4, 4u);
    GT_LOCAL(float, local_8, 8u);
    const float progress = get_absolute_value(game, source);
    if (progress < float_of(0x3F666666u)) {
        get_euler_zyx_from_mat3(game, source, &local_0, &local_4, &local_8);
        return set_from_euler_zyx(game, object, local_0, local_4, local_8);
    }
    get_euler_yzx_from_mat3(game, source, &local_0, &local_4, &local_8);
    return quaternion_from_euler_add_y(game, object, local_0, local_4, local_8);
}

// Turns `code` into an answer (0, 1 and 2 go through their own library call, others are the answer themselves).
// A non-negative answer is passed to platform::close and its result returned; a negative one gives -9.
GT_FUNCTION(0x08B77954u, close_file_or_standard_stream, Word, (Game &game, u32 code)) {
    GT_FRAME(0x10u);
    u32 answer = code;
    // On code 1 the second argument of both calls is the caller's own, which stays in its register.
    if (code == 1u) {
        answer = platform::standard_output(game);
        if (static_cast<s32>(answer) < 0) return 0xFFFFFFF7u;
        return platform::close(game, answer);
    }
    if (code == 0u) {
        answer = platform::standard_input(game);
    } else if (code == 2u) {
        answer = platform::standard_error(game);
    }
    if (static_cast<s32>(answer) < 0) return 0xFFFFFFF7u;
    return platform::close(game, answer);
}

} // namespace gt::game
