// Structured rewrites of functions from 08844D1C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C9C.hpp"
#include "gt/types/0884.hpp"
#include "gt/functions/0884.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08844D1C {

using namespace gt::game::structured;

namespace {

// The temporary handle built from `self_handle` by `lookup` is turned into the native object by `convert`, then destroyed.
static u32 self_object_015(Runtime &rt, AllegrexContext &ctx, u32 temporary, u32 self_handle, u32 lookup, u32 convert,
                           u32 class_name) {
    call(rt, ctx, lookup, {temporary, self_handle});
    const u32 object = word(rt, temporary);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    const u32 converted = call(rt, ctx, convert, {object});
    call(rt, ctx, guest::holder_destroy, {temporary});
    return converted;
}
// The value (virtual +0x3C) of the object held by `holder`.
static u32 held_value_015(Runtime &rt, AllegrexContext &ctx, u32 holder, u32 class_name) {
    const u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {class_name});
    return call_virtual(rt, ctx, object, 0x3Cu, {object});
}
// Boxes `value` into a new integer object at `temporary` and gives it to the handle `output`.
static void give_integer_015(Runtime &rt, AllegrexContext &ctx, u32 output, u32 temporary, u32 value) {
    call(rt, ctx, guest::new_integer_object, {temporary, value});
    if (output != temporary) call(rt, ctx, guest::holder_reset, {output, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}

} // namespace

} // namespace st_08844D1C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08844D1C;

// With count (a2) > 0, gives `output` (destination) a pair: the vector of the three floats and the byte at +0xC of the record that
// the object of `self_handle` (object_handle) has for the value held by `holder` (key_holder).
GT_FUNCTION(0x08844D1Cu, MGadgetCondition_getUnit, Void, (Game &game, u32 destination, u32 object_handle, s32 count, u32 key_holder)) {
    const u32 output = destination;
    const u32 self_handle = object_handle;
    const u32 holder = key_holder;
    GT_FRAME(0x40u);
    if (count <= 0) return;
    GT_LOCAL(u32, vector, 0x14u);
    GT_LOCAL(u32, result, 0x18u);
    const u32 boxed = frame.at(0u);
    const u32 self = self_object_015(game.rt, game.ctx, frame.at(0x10u), self_handle, 0x088447E8u, 0x08844634u, text_08C9C948);
    const u32 key = held_value_015(game.rt, game.ctx, holder, text_08C9C908);
    const Ptr<Object_08844D1C_record> record = func_08893D38(game, self, key);
    ArrayObject_make(game, &vector, 3u);
    for (u32 i = 0u; i < 3u; ++i) {
        const u32 temporary = frame.at(0xCu - i * 4u);
        const u32 data = word(game, vector + 0x14u);
        const float value = record->f0[i];
        const u32 element = data + i * 4u;
        adhoc_new_float_object(game, temporary, value);
        if (element != temporary) gt_core_holder_reset(game, element, word(game, temporary));
        gt_core_holder_destroy(game, temporary);
    }
    ArrayObject_make(game, &result, 2u);
    const u32 first = word(game, result + 0x14u);
    if (first != address_of(vector)) gt_core_holder_reset(game, first, vector);
    const u32 second = word(game, result + 0x14u) + 4u;
    adhoc_new_integer_object(game, boxed, static_cast<u32>(record->fC));
    if (second != boxed) gt_core_holder_reset(game, second, word(game, boxed));
    gt_core_holder_destroy(game, boxed);
    if (output != address_of(result)) gt_core_holder_reset(game, output, result);
    gt_core_holder_destroy(game, &result);
    gt_core_holder_destroy(game, &vector);
}

// Allocates 0x1C bytes (alignment 4), builds an object there from condition with 0x088455D4 and passes it to 0x08A76AB4 for the
// output handle (value).
GT_FUNCTION(0x08845694u, mGadgetCondition_new_object_for, Void, (Game &game, Ptr<u32> value, u32 condition)) {
    const Ptr<u32> output = value;
    const u32 source = condition;
    GT_FRAME(0x20u);
    const Ptr<mGadgetCondition> object = allocate_memory(game, 0x1Cu, 4u);
    mGadgetCondition_construct_2(game, object, source);
    put(game, frame.at(0u), object);
    Holder_copy(game, output, frame.at(0u));
}

// Flag attribute (getter 0x088D47D4, setter 0x088D47DC) of the object of `self_handle` (object_handle): with count (a2) > 0 sets it
// from the value held by `holder` (value_holder), otherwise gives it to `output` (destination).
GT_FUNCTION(0x0884A4BCu, mRaceParameter_is_lan, Void, (Game &game, u32 destination, u32 object_handle, s32 count, u32 value_holder)) {
    const u32 output = destination;
    const u32 self_handle = object_handle;
    const u32 holder = value_holder;
    GT_FRAME(0x30u);
    if (count > 0) {
        const u32 self = self_object_015(game.rt, game.ctx, frame.at(8u), self_handle, 0x08847008u, 0x08846E50u, text_08C9CBBC);
        const u32 value = held_value_015(game.rt, game.ctx, holder, text_08C9CB80);
        func_088D47DC(game);
    } else {
        const u32 self = self_object_015(game.rt, game.ctx, frame.at(4u), self_handle, 0x08847008u, 0x08846E50u, text_08C9CBBC);
        const u32 value = func_088D47D4(game);
        give_integer_015(game.rt, game.ctx, output, frame.at(0u), value);
    }
}

} // namespace gt::game

