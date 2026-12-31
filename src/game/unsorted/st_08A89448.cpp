// Structured rewrites of functions from 08A89448 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CCF.hpp"
#include "gt/globals/08CFF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08A8.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A89448 {

using namespace gt::game::structured;

namespace {

// Releases the string reference at `slot` unless it is the empty string sentinel 0x08D74FD0: 0x08B60804(ref - 4, -1) is asked
// whether the reference was the last one; if so (or when the slot is not 0x08D74FD0 and the count went to zero) 0x08B8542C(ref - 0xC, flag) runs.
static void release_string_818(Runtime &rt, AllegrexContext &ctx, u32 ref, u32 flag) {
    if (ref - 0xCu == &g_empty_string_sentinel) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {ref - 4u, 0xFFFFFFFFu})) > 0) return;
    call(rt, ctx, 0x08B8542Cu, {ref - 0xCu, flag});
}

} // namespace

} // namespace st_08A89448
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A89448;

// Constructor of an object at `self` (arg 1 = optional buffer pointer): base constructors 0x08A719F0(self) and
// 0x08B0CC04(self + 0x20), vtables at +0 and +0x1C, +0x138 = arg, +0x13C/+0x140 = 0, +0x144 = 0; when arg is 0,
// 0x08B6461C(0x1000) allocates the buffer and +0x144 is set to 1.
GT_FUNCTION(0x08A89448u, hFileStream_construct, Void, (Game &game, Ptr<Object_08A88C48> self, Ptr<u8> buffer)) {
    GT_FRAME(0x10u);
    hStream_construct(game, pointer_cast<Object_08A719F0>(self));
    self->method_table = pointer_cast<Object_08A88C48_table>(methods_of_hFileStream);
    self->text = &g_empty_string_table;
    Class_08CD7B80_construct(game, address_of(self->buffer));
    self->buffer.archive_data.file_request.method_table = buffer;
    self->buffer.archive_data.file_request.f4 = 0u;
    put(game, self + 0x140u, 0u);
    put8(game, self + 0x144u, 0u);
    if (buffer == 0u) {
        const Ptr<u8> answer = static_cast<u32>(operator_new_array(game, 0x1000u));
        put8(game, self + 0x144u, 1u);
        self->buffer.archive_data.file_request.method_table = answer;
    }
}

// Tail call to 0x08A8964C with the global pointer at 0x08CFF574 (v0 = 0x08D00000 is left in place for it).
GT_FUNCTION(0x08A89744u, hFileStream_fill_class, Word, (Game &game)) {
    return hFileStream_register_members(game, g_file_stream_class_handle);
}

// Tail call to 0x08A8990C with arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A8995Cu, hException_enlist_at_start, Word, (Game &game)) {
    return hException_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A89B78 with the global pointer at 0x08CFF590 (v0 = 0x08D00000 is left in place for it).
GT_FUNCTION(0x08A89C90u, hException_fill_class, Word, (Game &game)) {
    return hException_register_members(game, g_exception_class_handle);
}

// Tail call to 0x08A8A1B8 with arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A8A208u, hElementVariable_enlist_at_start, Word, (Game &game)) {
    return hElementVariable_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A8A720 with the global pointer at 0x08CFF5AC (v0 = 0x08D00000 is left in place for it).
GT_FUNCTION(0x08A8A7E8u, hElementVariable_fill_class, Word, (Game &game)) {
    return hElementVariable_register_members(game, g_element_variable_class_handle);
}

// Tail call to 0x08A8AC90 with arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A8ACE0u, hDouble_enlist_at_start, Word, (Game &game)) {
    return hDouble_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A8BD64 with the global pointer at 0x08CFF5C8 (v0 = 0x08D00000 is left in place for it).
GT_FUNCTION(0x08A8BEF4u, hDouble_fill_class, Word, (Game &game)) {
    return hDouble_register_members(game, g_double_class_handle);
}

// Tail call to 0x08A8C010 with arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A8C060u, hCompiler_enlist_at_start, Word, (Game &game)) {
    return hCompiler_enlist_class(game, 1u, 0xFFFFu);
}

// Tail call to 0x08A8E554 with the global pointer at 0x08CFF5E4 (v0 = 0x08D00000 is left in place for it).
GT_FUNCTION(0x08A8E634u, hCompiler_fill_class, Word, (Game &game)) {
    return hCompiler_register_members(game, g_compiler_class_handle);
}

// Tail call to 0x08A903A0 with arguments 1 and 0xFFFF.
GT_FUNCTION(0x08A903F0u, hCode_enlist_at_start, Word, (Game &game)) {
    return hCode_enlist_class(game, 1u, 0xFFFFu);
}

} // namespace gt::game
