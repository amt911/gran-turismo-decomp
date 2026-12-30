// Structured rewrites of functions from 08AB2468 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08C90.hpp"
#include "gt/globals/08CD4.hpp"
#include "gt/globals/08CD5.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AB.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C0.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AB2468 {

using namespace gt::game::structured;

namespace {

// Drops one reference to the reference-counted string whose characters start at `text` (its header is 0xC bytes before
// it); the shared empty string 0x08D74FD0 is never counted. Leaves v0 = 0x08D74FD0, or the last call's result.
static void release_string_385(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    give(ctx, &g_empty_string_sentinel);
    if (header == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08AB2468
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08AB2468;

// Counts one more use of the object at `self` (byte at +0x14), then stores an integer object holding the old count into the
// holder at `target` through a local slot; v0 is the destructor's result.
GT_FUNCTION(0x08AB2468u, post_increment_byte_value, Word, (Game &game, Ptr<Object_08AB2468> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = self->f14;
    self->f14 = old + 1u;
    adhoc_new_integer_object(game, address_of(slot), old);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Drops one use of the object at `self` (byte at +0x14), then stores an integer object holding the old count into the holder
// at `target` through a local slot; v0 is the destructor's result.
GT_FUNCTION(0x08AB24BCu, post_decrement_byte_value, Word, (Game &game, Ptr<Object_08AB24BC> self, u32 target)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, slot, 0u);
    const u32 old = self->f14;
    self->f14 = old - 1u;
    adhoc_new_integer_object(game, address_of(slot), old);
    if (target != address_of(slot)) gt_core_holder_reset(game, target, slot);
    return gt_core_holder_destroy(game, &slot);
}

// Callback for the object at `out`: builds a text from a freshly created handle (0x08AB2D80), turns the handle's value
// (0x08AB2BCC) into a byte, converts the record at frame+4 into a text, assigns it to `out`, releases the texts and then
// drops the record's string reference; returns 0x08D74FD0 or 0x08B8542C's result.
GT_FUNCTION(0x08AB3168u, adhoc_init_2AF034_readChar, Void, (Game &game, u32 out, u32 source)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u8, local_2, 2u);
    GT_LOCAL(u32, handle_slot, 0xCu);
    GT_LOCAL(u32, record, 4u);
    GT_LOCAL(u32, text_slot, 8u);
    hTextReader_holder_from(game, address_of(handle_slot), source);
    const Ptr<Object_08A70D40> handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 value = read_signed_char(game, handle);
    local_2 = value;
    gt_core_holder_destroy(game, &handle_slot);
    create_chars_from_bytes(game, pointer_cast<mBlob>(&record), &local_2, 1u, frame.at(1u));
    StringObject_make(game, &text_slot, &record);
    if (out != address_of(text_slot)) gt_core_holder_reset(game, out, text_slot);
    gt_core_holder_destroy(game, &text_slot);
    release_string_385(game.rt, game.ctx, record, frame.at(0u));
}

// Sets the vtable 0x08CD5768 on the object at `object` after 0x08A9E820, and stores the three arguments at +0x20, +0x24,
// +0x28 and zero at +0x2C; v0 is 0x08CD5768.
GT_FUNCTION(0x08AB3560u, Class_08CD5768_construct_2, Void, (Game &game, Ptr<Object_08AB34FC> object, u32 arg1, u32 arg2, Ptr<u32> arg3)) {
    GT_FRAME(0x20u);
    func_08A9E820(game, pointer_cast<Object_08A9E820>(object));
    object->method_table = methods_08CD5768;
    object->target_string = arg1;
    object->item_count = arg2;
    object->items = arg3;
    object->index = 0u;
}

// Callback (owner = a0, -, flag = a2): with a non-zero flag it does nothing. Otherwise it reads a handle through
// 0x08AB3FC0 into a frame slot, takes the object's value (0x08AB3DF0), stores it in the holder at `owner`, releases the
// frame slots and ends with the second slot's destructor.
GT_FUNCTION(0x08AB4000u, hRegexp_size, Void, (Game &game, u32 owner, u32 source, u32 flag)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, handle_slot, 4u);
    if (flag != 0u) return;
    hRegexp_holder_from_2(game, &handle_slot, source);
    const Ptr<Object_08AB3DF0> handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 value = func_08AB3DF0(game, handle);
    adhoc_new_integer_object(game, address_of(local_0), value);
    if (owner != address_of(local_0)) gt_core_holder_reset(game, owner, local_0);
    gt_core_holder_destroy(game, &local_0);
    gt_core_holder_destroy(game, &handle_slot);
}

// Callback (a1, a2 = mode, a3 = holder whose word is the source): v0 is 1. Only mode 1 acts: reads a handle through
// 0x08AB3FC0, calls the source's virtual +0xC into a text slot, runs 0x08AB3DF8(handle, slot), releases the text and the
// handle; v0 is the text release's result (0x08D74FD0 or 0x08B8542C's).
GT_FUNCTION(0x08AB45B4u, apply_source_text_to_regexp, Word, (Game &game, u32, u32 second, u32 mode, Ptr<Object_08AB45B4_3> holder)) {
    GT_FRAME(0x30u);
    if (mode != 1u) return 1u;
    GT_LOCAL(u32, handle_slot, 8u);
    const u32 text_slot = frame.at(4u);
    hRegexp_holder_from_2(game, &handle_slot, second);
    const Ptr<Object_08AB3DF8> handle = handle_slot;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 source = holder->f0;
    if (source == 0u) gt_core_null_object_check(game);
    call_virtual(game, source, 0xCu, {text_slot, source});
    func_08AB3DF8(game, handle, text_slot);
    release_string_385(game.rt, game.ctx, word(game, text_slot), frame.at(0u));
    return gt_core_holder_destroy(game, &handle_slot);
}

// Destructor for the object at `self`: sets the vtable 0x08CD4A58, drops the reference of the record at (+0x24) - 0xC,
// then runs 0x08B1E9F0 on +0x14, 0x08A780B0 on the object and 0x08A5BC54(self, 0x28, 4); v0 is the last call's result.
GT_FUNCTION(0x08AB4698u, hRegexp_destroy_and_free, Void, (Game &game, Ptr<hRegexp> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hRegexp;
    release_string_385(game.rt, game.ctx, self->string_data, frame.at(0u));
    destroy_hregexp_member(game, address_of(self->f14));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// Builds a 0x28-byte node from the text 0x08C902BC (0x08AB481C fills it), attaches it to `self` with 0x08A76AB4, then
// releases the temporary text; v0 is 0x08D74FD0 or the text release's last call.
GT_FUNCTION(0x08AB4864u, create_regexp_object, Void, (Game &game, Ptr<u32> self)) {
    GT_FRAME(0x20u);
    const u32 name_slot = frame.at(4u);
    String_from_text(game, name_slot, table_regexp_default_text, frame.at(1u));
    const Ptr<hRegexp> node = allocate_memory(game, 0x28u, 4u);
    hRegexp_construct(game, node);
    put(game, frame.at(8u), node);
    Holder_copy(game, self, frame.at(8u));
    release_string_385(game.rt, game.ctx, word(game, name_slot), frame.at(0u));
}

// Destructor for the object at `self`: sets the vtable 0x08CD5798, releases the two reference-counted strings at +0x2C and
// +0x28, then clears the vector at +0x1C and frees its storage before 0x08A5BB5C(self).
GT_FUNCTION(0x08AB5174u, destroy_string_vector_object, Word, (Game &game, Ptr<Object_08AB500C> self)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08C37A54> vector = address_of(self->elements);
    self->method_table = methods_08CD5798;
    release_string_385(game.rt, game.ctx, self->second_text, frame.at(2u));
    release_string_385(game.rt, game.ctx, self->first_text, frame.at(1u));
    func_08C2BF24(game, self->elements.begin, vector->end);
    const Ptr<u32> begin = pointer_cast<u32>(self->elements.begin);
    if (begin != 0u) free_memory(game, begin);
    // else: the asm still leaves a1 = bytes and a2 = 4 for the callee below (it reads a1)
    return func_08A5BB5C(game, address_of(self->method_table));
}

} // namespace gt::game
