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


namespace gt::game {

using namespace structured;

namespace {

// Looks up the object of the first entry of `list` (its virtual at +0x50), turns it into a number with `lookup`,
// and stores an integer object holding that number in the holder at `out`. Nothing is done when `count` is not positive.
void store_lookup(Game &game, u32 out, u32 count, u32 list, u32 (*lookup)(Game &, u32, u32)) {
    Frame frame(game, 0x20u);
    if (static_cast<s32>(count) <= 0) return;
    const u32 object = word(game, list);
    if (object == 0u) gt_core_null_object_check(game);
    const GuestResult value = call_virtual(game, object, 0x50u, {object});
    const u32 found = lookup(game, value.v0, value.v1);
    const u32 text = frame.at(0u);
    adhoc_new_integer_object(game, text, found);
    if (out != text) gt_core_holder_reset(game, out, word(game, text));
    gt_core_holder_destroy(game, text);
}

} // namespace

// Script method: gives in `out` what 0x0892FFA0 finds for the first of the `count` entries at `list`.
GT_FUNCTION(0x0883BB54u, MSpecDB_isExistID, Void, (Game &game, u32 out, u32 count, u32 list)) {
    store_lookup(game, out, count, list, func_0892FFA0);
}

// Script method: gives in `out` what 0x08930204 finds for the first of the `count` entries at `list`.
GT_FUNCTION(0x0883DC54u, MSpecDB_getIndexByCourseCode, Void, (Game &game, u32 out, u32 count, u32 list)) {
    store_lookup(game, out, count, list, func_08930204);
}

// Reads three floats from `source` and applies them to `object`: one reader and writer below 0.9 of its progress, another from there on.
GT_FUNCTION(0x08B4F548u, func_08B4F548, Word, (Game &game, Ptr<Vector4> object, Ptr<Object_08B4F548_1> source)) {
    Frame frame(game, 0x20u);
    const float progress = func_08C524CC(game, source);
    if (progress < float_of(0x3F666666u)) {
        func_08B50994(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
        return func_08B4C6BC(game, object, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    }
    func_08B5099C(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
    return func_08B4C804(game, object, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
}

// As 0x08B4F548, with the three floats read from the record at `source` by the readers of 0x08C52718 / 0x08C52670.
GT_FUNCTION(0x08B4F82Cu, func_08B4F82C, Word, (Game &game, Ptr<Vector4> object, Ptr<Object_08B4F548_1> source)) {
    Frame frame(game, 0x20u);
    const float progress = func_08C524CC(game, source);
    if (progress < float_of(0x3F666666u)) {
        func_08C52718(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
        return func_08B4C6BC(game, object, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
    }
    func_08C52670(game, source, frame.at(0u), frame.at(4u), frame.at(8u));
    return func_08B4C804(game, object, float_at(game, frame.at(0u)), float_at(game, frame.at(4u)), float_at(game, frame.at(8u)));
}

// Turns `code` into an answer (0, 1 and 2 go through their own library call, others are the answer themselves).
// A non-negative answer is passed to 0x08C7A840 and its result returned; a negative one gives -9.
GT_FUNCTION(0x08B77954u, func_08B77954, Word, (Game &game, u32 code)) {
    Frame frame(game, 0x10u);
    u32 answer = code;
    // On code 1 the second argument of both calls is the caller's own, which stays in its register.
    if (code == 1u) {
        answer = call_address(game, 0x08C7A918u, {code}).v0;
        if (static_cast<s32>(answer) < 0) return 0xFFFFFFF7u;
        return call_address(game, 0x08C7A840u, {answer}).v0;
    }
    if (code == 0u) {
        answer = call_address(game, 0x08C7A910u, {code, 0x2u}).v0;
    } else if (code == 2u) {
        answer = call_address(game, 0x08C7A920u, {code, 0x2u}).v0;
    }
    if (static_cast<s32>(answer) < 0) return 0xFFFFFFF7u;
    return call_address(game, 0x08C7A840u, {answer, 0x2u}).v0;
}

} // namespace gt::game
