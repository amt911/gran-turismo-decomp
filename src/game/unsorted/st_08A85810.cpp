// Structured rewrites of functions from 08A85810 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A85810 {

using namespace gt::game::structured;

namespace {

// Moves the freshly built holder at `temporary` into `target` (unless they are the same) and destroys the temporary.
static void hand_over_817(Runtime &rt, AllegrexContext &ctx, u32 target, u32 temporary) {
    if (target != temporary) call(rt, ctx, guest::holder_reset, {target, word(rt, temporary)});
    call(rt, ctx, guest::holder_destroy, {temporary});
}
// Calls the virtual function at slot 0x120 of `self`, with the table in v0 and the target in v1 as the original has them.
static void call_slot_120_817(Runtime &rt, AllegrexContext &ctx, u32 self) {
    const u32 table = word(rt, self);
    const u32 method = word(rt, table + 0x120u);
    give_pair(ctx, table, method);
    call(rt, ctx, method, {self});
}

} // namespace

} // namespace st_08A85810
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A85810;

// Tail-calls 0x08A857C0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A85810u, hInt_enlist_at_start, Word, (Game &game)) {
    return hInt_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A86910 with the global word at 0x08CFF51C.
GT_FUNCTION(0x08A86AB0u, hInt_fill_class, Word, (Game &game)) {
    return hInt_register_members(game, g_int_class_handle);
}

// Tail-calls 0x08A86DC4 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A86E14u, hFunctionObject_enlist_at_start, Word, (Game &game)) {
    return hFunctionObject_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A87558 with the global word at 0x08CFF53C.
GT_FUNCTION(0x08A87678u, hFunctionObject_fill_class, Word, (Game &game)) {
    return hFunctionObject_register_members(game, g_function_object_class_handle);
}

// Tail-calls 0x08A87AF4 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A87B44u, hFloat_enlist_at_start, Word, (Game &game)) {
    return hFloat_enlist_class(game, 1u, 0xFFFFu);
}

// Tail-calls 0x08A889E4 with the global word at 0x08CFF558.
GT_FUNCTION(0x08A88B74u, hFloat_fill_class, Word, (Game &game)) {
    return hFloat_register_members(game, g_float_class_handle);
}

// Calls self's virtual slot 0x120, then returns the result of 0x08B0C56C(self+0x20) minus (field_13C - field_140).
GT_FUNCTION(0x08A88D0Cu, hFileStream_get_read_position, Word, (Game &game, Ptr<Object_08A88C48> self)) {
    GT_FRAME(0x10u);
    call_slot_120_817(game.rt, game.ctx, self);
    const u32 total = static_cast<u32>(call_handle_virtual_doubleword(game, address_of(self->buffer)));
    const u32 used = self->buffer.archive_data.file_request.f4 - word(game, self + 0x140u);
    return total - used;
}

// Calls self's virtual slot 0x120 and 0x08B0C778(self+0x20), then sets field_14 to 2 and clears field_13C and field_140.
GT_FUNCTION(0x08A88DA4u, close_file_stream_state, Word, (Game &game, Ptr<Object_08A88C48> self)) {
    GT_FRAME(0x10u);
    call_slot_120_817(game.rt, game.ctx, self);
    const u32 result = close_and_release_file(game, address_of(self->buffer));
    self->mode = 2u;
    put(game, self + 0x140u, 0u);
    self->buffer.archive_data.file_request.f4 = 0u;
    return result;
}

// Tail-calls 0x08A88DF0 with the constants (1, 0xFFFF).
GT_FUNCTION(0x08A88E40u, hFileStream_enlist_at_start, Word, (Game &game)) {
    return hFileStream_enlist_class(game, 1u, 0xFFFFu);
}

// Destructor of self: stops it (0x08A88DA4), frees the object at +0x138 when the byte at +0x144 says so, destroys the
// member at +0x20, releases the reference-counted block behind +0x1C and ends with 0x08A72308.
GT_FUNCTION(0x08A893A8u, hFileStream_destroy_2, Word, (Game &game, Ptr<Object_08A88C48> self)) {
    GT_FRAME(0x20u);
    self->method_table = pointer_cast<Object_08A88C48_table>(methods_of_hFileStream);
    close_file_stream_state(game, self);
    if (u8_at(game, self + 0x144u) != 0u) {
        const Ptr<u8> owned = self->buffer.archive_data.file_request.method_table;
        if (owned != 0u) operator_delete_array(game, owned);
    }
    Class_08CD7B80_destroy(game, address_of(self->buffer));
    const u32 data = self->text;
    const u32 header = data - 0xCu;
    if (header != &g_empty_string_sentinel) {  // not the shared empty one
        const s32 count = signed_of(exchange_and_add(game, data - 4u, 0xFFFFFFFFu));
        if (count <= 0) String_free_block(game, header);
    }
    return func_08A72308(game, pointer_cast<hStream>(self));
}

} // namespace gt::game

