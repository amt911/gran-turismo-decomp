// Structured rewrites of functions from 08A6C328 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A7.hpp"
#include "gt/functions/08C2.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A6C328 {

using namespace gt::game::structured;

namespace {

// Releases one use of the string whose text starts at `data` (header 0xC bytes before it, use count at data - 4); the shared empty
// string at 0x08D74FD0 is left alone. `flag` is the stack byte handed to the deallocator.
static void release_string_813(Runtime &rt, AllegrexContext &ctx, u32 data, u32 flag) {
    const u32 header = data - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, flag});
}

} // namespace

// (holder, source): asks *source (virtual slot 0xC) for a text, removes at most one character at the match of 0x08CB07C4 and of
// 0x08CB07C8, and stores the result in *holder.
void func_08A6EB58(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
    const u32 original = frame.at(8u);
    const u32 text = frame.at(0xCu);
    call_virtual(rt, ctx, object, 0xCu, {original, object});
    call(rt, ctx, 0x08B88F44u, {text, original});

    for (const u32 pattern : {0x08CB07C4u, 0x08CB07C8u}) {
        u32 position = call(rt, ctx, 0x08C008DCu, {text, pattern, 0xFFFFFFFFu, 1u});
        if (position == 0xFFFFFFFFu) continue;
        const u32 length = word(rt, word(rt, text) - 0xCu);
        u32 remaining = length - position;
        const bool past_end = length < position;
        if (past_end) {
            // Should the report return, its result is taken as the remaining length and a1 is whatever it left.
            remaining = call(rt, ctx, 0x08B5AEDCu, {0x08CB0740u});
            position = argument(ctx, 1);
        }
        call(rt, ctx, 0x08B8634Cu, {text, position, remaining < 2u ? remaining : 1u, 0u});
        if (past_end) break;
    }

    const u32 result = frame.at(4u);
    call(rt, ctx, 0x08A6D2D4u, {result, text});
    if (holder != result) call(rt, ctx, guest::holder_reset, {holder, word(rt, result)});
    call(rt, ctx, guest::holder_destroy, {result});
    const u32 data = word(rt, text);
    give(ctx, 0x08D70000u);
    release_string_813(rt, ctx, data, frame.at(1u));
    release_string_813(rt, ctx, word(rt, original), frame.at(0u));
}

} // namespace st_08A6C328
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08A6C328;

// Calls 0x08A6C258 with (0, 0xFFFF).
GT_FUNCTION(0x08A6C328u, func_08A6C328, Void, (Game &game)) {
    func_08A6C258(game, 0u, 0xFFFFu);
}

// Calls 0x08A6C258 with (1, 0xFFFF).
GT_FUNCTION(0x08A6C334u, func_08A6C334, Void, (Game &game)) {
    func_08A6C258(game, 1u, 0xFFFFu);
}

// Calls 0x08A6F010 with the word at 0x08CFF360.
GT_FUNCTION(0x08A6F4CCu, func_08A6F4CC, Word, (Game &game)) {
    return func_08A6F010(game, word(game, 0x08CFF360u));
}

// (target): 0x08A6C410 makes a holder, 0x08A6FA6C builds a second one from its value, and that one is stored in *target.
GT_FUNCTION(0x08A6FBD0u, adhoc_init_26B010_downcase, Word, (Game &game, u32 target, u32 a1)) {
    Frame frame(game, 0x20u);
    const u32 source = frame.at(0u);
    const u32 built = frame.at(4u);
    func_08A6C410(game, source, a1);
    const u32 value = word(game, source);
    if (value == 0u) gt_core_null_object_check(game);
    func_08A6FA6C(game, built, value);
    if (target != built) gt_core_holder_reset(game, target, word(game, built));
    gt_core_holder_destroy(game, built);
    return gt_core_holder_destroy(game, source);
}

// Calls 0x08A701FC with (1, 0xFFFF).
GT_FUNCTION(0x08A7024Cu, func_08A7024C, Word, (Game &game)) {
    return func_08A701FC(game, 1u, 0xFFFFu);
}

// Calls 0x08A70820 with the word at 0x08CFF37C.
GT_FUNCTION(0x08A70934u, func_08A70934, Word, (Game &game)) {
    return func_08A70820(game, word(game, 0x08CFF37Cu));
}

// Calls 0x08A70C88 with (1, 0xFFFF).
GT_FUNCTION(0x08A70CD8u, func_08A70CD8, Word, (Game &game)) {
    return func_08A70C88(game, 1u, 0xFFFFu);
}

// Calls 0x08A71844 with the word at 0x08CFF398.
GT_FUNCTION(0x08A719A0u, func_08A719A0, Word, (Game &game)) {
    return func_08A71844(game, word(game, 0x08CFF398u));
}

// (reader): reads a UTF-8 style variable-length number with 0x08C24C50: the leading 1 bits of the first byte say how many
// bytes follow, each adds 8 bits, and the mask keeps the value bits.
GT_FUNCTION(0x08A71C1Cu, func_08A71C1C, Word, (Game &game, u32 reader)) {
    Frame frame(game, 0x20u);
    u32 mask = 0x7Fu;
    u32 value = func_08C24C50(game, reader);
    if ((value & 0x80u) != 0u) {
        u32 lead = value;
        do {
            const u32 next = func_08C24C50(game, reader);
            lead <<= 1;
            value = (value << 8) | next;
            mask = ((mask >> 1) << 8) | 0xFFu;
        } while ((lead & 0x80u) != 0u);
    }
    return mask & value;
}

// Calls 0x08A71C9C with (1, 0xFFFF).
GT_FUNCTION(0x08A71CECu, func_08A71CEC, Word, (Game &game)) {
    return func_08A71C9C(game, 1u, 0xFFFFu);
}

} // namespace gt::game

GT_DECOMP(0x08A6EB58u, gt::game::st_08A6C328::func_08A6EB58, gt::ReturnKind::Word);
