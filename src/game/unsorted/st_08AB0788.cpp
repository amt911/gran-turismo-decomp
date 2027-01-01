// Structured rewrites of functions from 08AB0788 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB3.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/0880.hpp"
#include "gt/types/08AB.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB0788 {

using namespace gt::game::structured;

namespace {

// The guest stack pointer, for the temporary buffer 0x08AC972C places below its frame.
static u32 stack_pointer_r296(Runtime &rt, AllegrexContext &ctx) { return ctx.gpr[29]; }
static void set_stack_pointer_r296(Runtime &rt, AllegrexContext &ctx, u32 value) { ctx.gpr[29] = value; }

} // namespace

} // namespace st_08AB0788
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB0788;

// Sets the holder `target` (a1) to an integer object holding the value that 0x08B67720 gives for the float of the
// unsigned halfword at holder+0x14 and the signed virtual +0x48 of the object at *other (null fails through
// 0x08A5BB7C with 0x08CB3A78). Returns the holder's last v0 (the release count).
GT_FUNCTION(0x08AB0788u, raise_halfword_to_power, Word, (Game &game, Ptr<Object_08AB0788> holder, u32 target, u32, Ptr<Object_08AB0788_3> other)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, slot, 0u);
    const float number = static_cast<float>(holder->f14);
    const Ptr<Object_08AB0788_object> object = other->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08AB0788_table> table = object->f0;
    const u32 method = table->method;
    const u32 scaled = call_pointer(game, method, {object}).v0;
    const float answer = raise_to_power_checked(game, number, static_cast<float>(signed_of(scaled)));
    adhoc_new_integer_object(game, address_of(slot), static_cast<u32>(gt::trunc_word(answer)));
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Initialiser for the object at `object`: formats 0x08CB3DA8 into a text, passes it to the object's virtual +0x108,
// releases the text, stores a fresh handle at +0x38 and registers the six callbacks.
GT_FUNCTION(0x08AB4248u, hRegexp_register_members, Word, (Game &game, Ptr<Object_08808D54> object)) {
    GT_FRAME(0x30u);
    const u32 text = frame.at(4u);
    const u32 method = object->method_table->registration_method;
    String_from_text(game, text, text_08CB3DA8, frame.at(1u));
    call_pointer(game, method, {object, text});
    const u32 header = word(game, text) - 0xCu;
    if (header != &g_empty_string_sentinel) {
        const u32 header_hold = header;
        if (signed_of(exchange_and_add(game, word(game, text) - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, header_hold);
        }
    }
    const Ptr<Object_08808D54> handle = hObject_the_class(game);
    if (handle != 0u) gt_core_object_retain_weak(game, handle);
    const Ptr<Object_08808D54> old = word(game, object + 0x38u);
    if (old != 0u) gt_core_object_release_weak(game, old);
    put(game, object + 0x38u, handle);
    register_method_by_symbol(game, object, &g_method_symbol, 0x08AB4910u);
    register_value_member_with_pair(game, object, table_member_registrations, 0x08AB45B4u);
    register_native_method(game, object, text_08CB3DB0, 0x08AB44C0u);
    register_value_member_with_pair(game, object, table_attribute_methods, 0x08AB44C0u);
    register_native_method(game, object, text_08CB3DB8, 0x08AB43B4u);
    return register_attribute_with_one_handler(game, object, text_08CB3DC0, 0x08AB4000u, 0u);
}

// object: if object and *object are set, calls the virtual slot +0x1C of *object with it and returns its answer;
// returns 0 when null. The frame stays open during the call and closes before the return.
GT_FUNCTION(0x08ABBB20u, forward_query_to_object, Word, (Game &game, Ptr<Object_08ABBB20> object, u32 a1)) {
    GT_FRAME(0x10u);
    if (object == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABBB20_inner> inner = object->inner;
    if (inner == 0u) {
        return 0u;
    }
    const Ptr<Object_08ABBB20_table> table = inner->f0;
    const u32 target = table->f1C;
    return call_pointer(game, target, {inner, a1}).v0;
}

} // namespace gt::game
