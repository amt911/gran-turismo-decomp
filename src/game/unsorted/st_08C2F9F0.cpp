// Structured rewrites of functions from 08C2F9F0 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Writes the signed 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
void func_08C37B00(Runtime &rt, AllegrexContext &ctx) {
    write_halfword_445(rt, ctx, argument(ctx, 0), static_cast<s16>(argument(ctx, 1)));
}

// Writes the unsigned 16-bit `value` through the object's virtual slot 0x108, in the byte order its flag at +0x1C picks.
void func_08C37C64(Runtime &rt, AllegrexContext &ctx) {
    write_halfword_445(rt, ctx, argument(ctx, 0), static_cast<s32>(argument(ctx, 1) & 0xFFFFu));
}

} // namespace st_08C2F9F0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08C2F9F0;

// Destroys every node of the list whose sentinel is the argument.
GT_FUNCTION(0x08C2F9F0u, func_08C2F9F0, Void, (Game &game, u32 a0)) {
    destroy_nodes_445(game.rt, game.ctx, a0);
}

// Makes a counted string from the characters [begin, end) and returns its character pointer; an empty range gives the shared
// empty text.
GT_FUNCTION(0x08C308D4u, func_08C308D4, Word, (Game &game, u32 begin, u32 end)) {
    const u32 length = end - begin;
    Frame frame(game, 0x20u);
    u32 text = 0x08D74FDCu;
    if (begin != end) {
        const u32 block = func_08B8543C(game, length, 0u);
        text = block + 0xCu;
        if (length == 1u) {
            put8(game, text, u8_at(game, begin));
        } else {
            gt_libc_memcpy(game, text, begin, length);
        }
        const u32 terminator = u8_at(game, 0x08CB7430u);
        put(game, block, length);
        put(game, block + 8u, 0u);
        put8(game, text + length, terminator);
    }
    return text;
}

// Calls 0x08B88F44(destination, source) for each word in [first, end), skipping the call while destination is null; returns
// the destination after the last word.
GT_FUNCTION(0x08C30DACu, func_08C30DAC, Void, (Game &game, u32 first, u32 end, u32 destination)) {
    Frame frame(game, 0x10u);
    for (u32 source = first; source != end; source += 4u) {
        if (destination != 0u) func_08B88F44(game, destination, source);
        destination += 4u;
    }
}

// Calls 0x08B855E0(element, extra) for each 4-byte element in [begin, end).
GT_FUNCTION(0x08C30ED8u, func_08C30ED8, Void, (Game &game, u32 begin, u32 end, u32 extra)) {
    Frame frame(game, 0x10u);
    for (u32 element = begin; element != end; element += 4u) func_08B855E0(game, element, extra);
}

// Turns `source` into a pair with 0x08C31444 and passes it on to 0x08C318F8 for `object` (the second argument).
GT_FUNCTION(0x08C31920u, func_08C31920, Word, (Game &game, u32, u32 object, u32 source)) {
    u64 pair = 0u;
    {
        Frame frame(game, 0x10u);
        pair = func_08C31444(game, source);
    }
    // The second argument register is whatever 0x08C31444 left in it.
    return func_08C318F8(game, object, object, static_cast<u32>(pair), static_cast<u32>(pair >> 32));
}

// Passes `holder` to 0x08C32AD4(target, ...). When the held object's virtual slot 0xEC answers the word at 0x08CDF7C4, an
// empty string is passed instead, the object's slot 0xF4 then gets that string, and the string is destroyed.
GT_FUNCTION(0x08C32FCCu, func_08C32FCC, Word, (Game &game, u32, u32 target, u32 holder)) {
    Frame frame(game, 0x20u);
    u32 object = word(game, holder);
    if (object == 0u) {
        return func_08C32AD4(game, target, holder);
    }
    const u32 kind = call_virtual(game, object, 0xECu, {object, holder, holder}).v0;
    const u32 text_kind = word(game, 0x08CDF7C4u);
    if (kind != text_kind) {
        return func_08C32AD4(game, target, holder);
    }
    func_08A76AA0(game, frame.at(0u));
    func_08C32AD4(game, target, frame.at(0u));
    object = word(game, holder);
    if (object == 0u) gt_core_null_object_check(game);
    call_virtual(game, object, 0xF4u, {object, frame.at(0u)});
    return gt_core_holder_destroy(game, frame.at(0u));
}

// Destroys every node of the list whose sentinel is the argument.
GT_FUNCTION(0x08C35220u, func_08C35220, Void, (Game &game, u32 a0)) {
    destroy_nodes_445(game.rt, game.ctx, a0);
}

} // namespace gt::game

GT_DECOMP(0x08C37B00u, gt::game::st_08C2F9F0::func_08C37B00, gt::ReturnKind::Word);
GT_DECOMP(0x08C37C64u, gt::game::st_08C2F9F0::func_08C37C64, gt::ReturnKind::Word);
