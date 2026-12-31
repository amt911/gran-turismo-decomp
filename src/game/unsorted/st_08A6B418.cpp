// Structured rewrites of functions from 08A6B418 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCD.hpp"
#include "gt/globals/08CD2.hpp"
#include "gt/globals/08CF6.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A6.hpp"
#include "gt/types/08A7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6B418 {

using namespace gt::game::structured;

namespace {

// Drops one reference on the reference-counted text whose header is 0xC bytes before `data`; the shared empty string
// (0x08D74FD0) is never counted. v0 is the empty string's header address when nothing was called.
static void release_text_373(Runtime &rt, AllegrexContext &ctx, u32 data, u32 scratch) {
    constexpr u32 kEmptyString = &g_empty_string_sentinel;
    const u32 header = data - 0xCu;
    give(ctx, kEmptyString);
    if (header == kEmptyString) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08B8542Cu, {header, scratch});
    }
}

} // namespace

} // namespace st_08A6B418
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6B418;

// Destructor of an object: installs vtable 0x08CD2338, runs 0x08A6AFBC, unlinks the node at self+0x1C (through
// 0x08B60804 / 0x08B8542C unless it is the list head 0x08D74FD0), then 0x08A72308(self) and frees self (0x24 bytes).
GT_FUNCTION(0x08A6B418u, hStringStream_destroy_and_free, Void, (Game &game, Ptr<hStringStream> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hStringStream;
    clear_buffer(game, self);
    const u32 link = self->buffer;
    const u32 node = link - 0xCu;
    if (node != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, node);
        }
    }
    func_08A72308(game, pointer_cast<hStream>(self));
    free_memory(game, self);
}

// Builds a temporary string and holder from `name` (a1) and calls the virtual +0x98 method of *this (a0) with the
// holder; destroys the holder and releases the string; v0 = the method's result.
GT_FUNCTION(0x08A6BE64u, call_method_with_name, Word, (Game &game, Ptr<Object_08A6BE64> self, u32 name)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, holder, 8u);
    const Ptr<Object_08A6BE64_object> object = self->f0;
    if (object == 0u) gt_core_null_object_check(game);
    const u32 function = object->method_table->f98;
    String_from_text(game, pointer_cast<Object_08B85EB8>(&text), name, frame.at(1u));
    StringObject_make(game, &holder, &text);
    const u32 result = call_address(game, function, {object, address_of(holder)}).v0;
    gt_core_holder_destroy(game, &holder);
    release_text_373(game.rt, game.ctx, text, frame.at(0u));
    return result;
}

// When a2 is zero: builds a handle (0x08A6C410), an integer object from 0x08A6BFCC(handle) and moves it into self
// (a0) unless it is the temporary; releases both. Nothing when a2 is not zero.
GT_FUNCTION(0x08A6C620u, hString_size, Void, (Game &game, u32 self, Ptr<u32> source, u32 flag)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, handle_holder, 0u);
    GT_LOCAL(u32, object_holder, 4u);
    if (flag != 0u) return;
    convert_to_string(game, &handle_holder, source);
    const Ptr<Object_08A6BFCC> handle = handle_holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const u32 value = func_08A6BFCC(game, handle);
    adhoc_new_integer_object(game, address_of(object_holder), value);
    if (self != address_of(object_holder)) gt_core_holder_reset(game, self, object_holder);
    gt_core_holder_destroy(game, &object_holder);
    gt_core_holder_destroy(game, &handle_holder);
}

// Only for mode (a2) 1: takes a handle (0x08A6C410), calls the virtual +0xC of the source in *a3 into a text slot,
// hands it to 0x08A6C5C8, releases the text and the handle. Returns 1 for any other mode, otherwise the last call's v0.
GT_FUNCTION(0x08A6DE64u, set_handle_text_in_mode_one, Word, (Game &game, u32, Ptr<u32> handle_source, u32 mode, Ptr<Object_08A6DE64_3> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, handle_holder, 8u);
    if (mode != 1u) return 1u;
    convert_to_string(game, &handle_holder, handle_source);
    const Ptr<Object_08A6C5C8> handle = handle_holder;
    if (handle == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08A6DE64_source> source = holder->source;
    if (source == 0u) gt_core_null_object_check(game);
    call_pointer(game, source->f0->fC, {address_of(text), source});
    func_08A6C5C8(game, handle, &text);
    release_text_373(game.rt, game.ctx, text, frame.at(0u));
    return gt_core_holder_destroy(game, &handle_holder);
}

// Two-mode assignment into a holder's +0x14 slot: mode 0 releases the target (a0) and resets it from the holder found by
// 0x08A70338(a1); mode 1 copies `value` (a3) into the holder and assigns it; other modes return 1.
GT_FUNCTION(0x08A7051Cu, hStreamWriter_stream, Word, (Game &game, u32 target, u32 name, u32 mode, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    if (mode == 0u) {
        GT_LOCAL(u32, target_holder, 8u);
        hStreamWriter_holder_from(game, &target_holder, name);
        const Ptr<Object_08A7051C_holder> holder = target_holder;
        if (holder == 0u) gt_core_null_object_check(game);
        if (target != holder + 0x14u) gt_core_holder_reset(game, target, holder->stream);
        return gt_core_holder_destroy(game, &target_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    hStreamWriter_holder_from(game, &temporary, name);
    const u32 holder = temporary;
    if (holder == 0u) gt_core_null_object_check(game);
    hStream_holder_from_2(game, &local_0, value);
    if (holder + 0x14u != address_of(local_0)) gt_core_holder_reset(game, holder + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &temporary);
}

// Destructor of an object: sets vtable 0x08CCD860, unlinks the node at self+0x18 (0x08B60804 / 0x08B8542C unless the
// list head), destroys self+0x14, runs 0x08A780B0(self) and frees self (0x1C bytes).
GT_FUNCTION(0x08A70940u, hStreamWriter_destroy_and_free, Void, (Game &game, Ptr<hStreamWriter> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hStreamWriter;
    const u32 link = self->f18;
    const u32 node = link - 0xCu;
    if (node != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, node);
        }
    }
    gt_core_holder_destroy(game, address_of(self->f14));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

// Sets vtable 0x08CCD860, unlinks the node at self+0x18 (unless the list head 0x08D74FD0), destroys self+0x14 and runs
// 0x08A780B0(self).
GT_FUNCTION(0x08A709CCu, hStreamWriter_destroy, Word, (Game &game, Ptr<hStreamWriter> self)) {
    GT_FRAME(0x20u);
    const u32 link = self->f18;
    const u32 node = link - 0xCu;
    self->method_table = methods_of_hStreamWriter;
    if (node != &g_empty_string_sentinel) {
        if (signed_of(exchange_and_add(game, link - 4u, 0xFFFFFFFFu)) <= 0) {
            String_free_block(game, node);
        }
    }
    gt_core_holder_destroy(game, address_of(self->f14));
    return SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
}

// Calls virtual +0x11C on the object at self+0x14 when set, resets that slot to 0x08A71E18(sp, 0x08CF6ED8) and drops the
// temporary, then calls 0x08C24A70(self+0x18, word, word+4).
GT_FUNCTION(0x08A71214u, hStreamReader_close_and_clear_buffer, Word, (Game &game, Ptr<Object_08A71214> self)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    const Ptr<Object_08A71214_slot> slot = address_of(self->f14);
    const u32 object = slot->f0;
    if (object != 0u) call_virtual(game, object, 0x11Cu, {object});
    func_08A71E18(game, &local_0, &g_empty_holder);
    if (slot != address_of(local_0)) gt_core_holder_reset(game, pointer_cast<Object_08A5BAD8>(slot), local_0);
    gt_core_holder_destroy(game, &local_0);
    return erase_byte_range_2(game, address_of(self->buffer), self->buffer.f0, self->buffer.f4);
}

// Two-mode assignment like 08A7051C but with holder lookup 0x08A70F28 and assert name 0x08CB0A14: mode 0 releases the
// target (a0) and resets it, mode 1 copies `value` (a3) into the holder and assigns it; other modes return 1.
GT_FUNCTION(0x08A71294u, hStreamReader_stream, Word, (Game &game, u32 target, u32 name, u32 mode, u32 value)) {
    GT_FRAME(0x20u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, temporary, 4u);
    if (mode == 0u) {
        GT_LOCAL(u32, target_holder, 8u);
        hStreamReader_holder_from_2(game, &target_holder, name);
        const Ptr<Object_08A71294_holder> holder = target_holder;
        if (holder == 0u) gt_core_null_object_check(game);
        if (target != holder + 0x14u) gt_core_holder_reset(game, target, holder->stream);
        return gt_core_holder_destroy(game, &target_holder);
    }
    if (mode != 1u) {
        return 1u;
    }
    hStreamReader_holder_from_2(game, &temporary, name);
    const u32 holder = temporary;
    if (holder == 0u) gt_core_null_object_check(game);
    hStream_holder_from_2(game, &local_0, value);
    if (holder + 0x14u != address_of(local_0)) gt_core_holder_reset(game, holder + 0x14u, local_0);
    gt_core_holder_destroy(game, &local_0);
    return gt_core_holder_destroy(game, &temporary);
}

// Destructor of an object: sets vtable 0x08CCD748, calls 0x08C249F8(word at self+0x18, word at self+0x1C, sp), frees
// the array at self+0x18 when set, destroys self+0x14, runs 0x08A780B0(self) and frees self (0x24 bytes).
GT_FUNCTION(0x08A7161Cu, hStreamReader_destroy_and_free, Void, (Game &game, Ptr<hStreamReader> self)) {
    GT_FRAME(0x20u);
    self->method_table = methods_of_hStreamReader;
    destroy_byte_range(game, self->byte_range_begin, self->byte_range_end);
    const u32 first = self->byte_range_begin;
    if (first != 0u) free_memory(game, first);
    gt_core_holder_destroy(game, address_of(self->f14));
    SlotObject_destroy(game, pointer_cast<Object_0881C378>(self));
    free_memory(game, self);
}

} // namespace gt::game
