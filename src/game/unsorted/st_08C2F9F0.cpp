// Structured rewrites of functions from 08C2F9F0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB7.hpp"
#include "gt/globals/08CDF.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/types/08AA.hpp"
#include "gt/types/08C3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C2F9F0 {

using namespace gt::game::structured;

namespace {

// Empties the list behind `sentinel`: each node's holder (at +8) is destroyed and the 0xC-byte node freed; the walk of 08C35220.
static void destroy_nodes_445(Runtime &rt, AllegrexContext &ctx, u32 sentinel) {
    GuestFrame frame(ctx, 0x10u);
    u32 node = word(rt, sentinel);
    while (node != sentinel) {
        const u32 next = word(rt, node);
        call(rt, ctx, guest::holder_destroy, {node + 8u});
        call(rt, ctx, 0x08A5BC54u, {node, 0xCu, 4u});
        node = next;
    }
}
// Puts the low 16 bits `value` in a 2-byte stack buffer (low byte first when the flag at object + 0x1C is zero, else high
// byte first) and hands it to the object's virtual slot 0x108 as (buffer, 2).
static void write_halfword_445(Runtime &rt, AllegrexContext &ctx, u32 object, s32 value) {
    const u32 flag = word(rt, object + 0x1Cu);
    GuestFrame frame(ctx, 0x20u);
    for (u32 i = 0u; i < 2u; ++i) {
        const u32 byte = flag == 0u ? i : 1u - i;
        put8(rt, frame.at(i), static_cast<u32>(value >> (byte * 8u)));
    }
    call_virtual(rt, ctx, object, 0x108u, {object, frame.at(0u), 2u, flag});
}

} // namespace

} // namespace st_08C2F9F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C2F9F0;

// Destroys every node of the list whose sentinel is the argument.
GT_FUNCTION(0x08C2F9F0u, destroy_list_nodes, Void, (Game &game, Ptr<Object_08C2F9F0> sentinel)) {
    destroy_nodes_445(game.rt, game.ctx, sentinel);
}

// Makes a counted string from the characters [begin, end) and returns its character pointer; an empty range gives the shared
// empty text.
GT_FUNCTION(0x08C308D4u, create_counted_string_from_range, Word, (Game &game, Ptr<u8> begin, u32 end)) {
    const u32 length = end - begin;
    GT_FRAME(0x20u);
    Ptr<Object_0880D054_2> text = pointer_cast<Object_0880D054_2>(&g_empty_string_table);
    if (begin != end) {
        const Ptr<Object_08C308D4_block> block = func_08B8543C(game, length, 0u);
        text = address_of(block->text);
        if (length == 1u) {
            text->buffer[0u] = *begin;
        } else {
            gt_libc_memcpy(game, text, begin, length);
        }
        const u32 terminator = g_narrow_string_terminator;
        block->f0 = length;
        block->f8 = 0u;
        text->buffer[length] = terminator;
    }
    return text;
}

// Calls 0x08B88F44(destination, source) for each word in [first, end), skipping the call while destination is null; returns
// the destination after the last word.
GT_FUNCTION(0x08C30DACu, copy_construct_strings, Void, (Game &game, Ptr<u32> first, Ptr<u32> end, u32 destination)) {
    GT_FRAME(0x10u);
    for (u32 source = first; source != end; source += 4u) {
        if (destination != 0u) String_copy(game, destination, source);
        destination += 4u;
    }
}

// Calls 0x08B855E0(element, extra) for each 4-byte element in [begin, end).
GT_FUNCTION(0x08C30ED8u, assign_string_to_range, Void, (Game &game, Ptr<u32> begin, Ptr<u32> end, Ptr<u32> extra)) {
    GT_FRAME(0x10u);
    for (u32 element = begin; element != end; element += 4u) String_assign(game, element, extra);
}

// Turns `source` into a pair with 0x08C31444 and passes it on to 0x08C318F8 for `object` (the second argument).
GT_FUNCTION(0x08C31920u, Class_08CD54C8_convert_and_assign_doubleword, Word, (Game &game, Ptr<Object_08C313C4>, Ptr<Object_08AA9100> object, Ptr<Object_08AA28DC> source)) {
    u64 pair = 0u;
    {
        GT_FRAME(0x10u);
        pair = func_08C31444(game, source);
    }
    // The second argument register is whatever 0x08C31444 left in it.
    return forward_three_and_return_self_2(game, object, object, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
}

// Passes `holder` to 0x08C32AD4(target, ...). When the held object's virtual slot 0xEC answers the word at 0x08CDF7C4, an
// empty string is passed instead, the object's slot 0xF4 then gets that string, and the string is destroyed.
GT_FUNCTION(0x08C32FCCu, Class_08CD55A8_read_value_into_holder, Word, (Game &game, Ptr<Object_08C32FCC>, Ptr<Object_08AA8F38> target, Ptr<Object_08AA9B68_1> holder)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08AA9B68_1, local_0, 0u);
    u32 object = holder->f0;
    if (object == 0u) {
        return invoke_handler_and_return_self(game, target, holder);
    }
    const u32 kind = call_virtual(game, object, 0xECu, {object, holder, holder}).v0;
    const u32 text_kind = g_named_entry_kind_0b;
    if (kind != text_kind) {
        return invoke_handler_and_return_self(game, target, holder);
    }
    Holder_make_empty(game, address_of(local_0));
    invoke_handler_and_return_self(game, target, &local_0);
    object = holder->f0;
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xF4u, {object, address_of(local_0)});
    return gt_core_holder_destroy(game, &local_0.f0);
}

// Destroys every node of the list whose sentinel is the argument.
GT_FUNCTION(0x08C35220u, destroy_list_nodes_2, Void, (Game &game, u32 list)) {
    destroy_nodes_445(game.rt, game.ctx, list);
}

} // namespace gt::game

