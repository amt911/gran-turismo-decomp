// Structured rewrites of functions from 08A6C328 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Calls 0x08A6C258 with (0, 0xFFFF).
void func_08A6C328(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A6C258u, {0u, 0xFFFFu});
}

// Calls 0x08A6C258 with (1, 0xFFFF).
void func_08A6C334(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A6C258u, {1u, 0xFFFFu});
}

// (out, source): asks *source (virtual slot 0xC) for a text and stores in *out the part of it from the match of 0x08CB07C0 up to
// the one 0x08C246E4 finds, or the literal at 0x08C8EDDC when there is no match.
void func_08A6E974(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const u32 object = word(rt, source);
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CB06B8u});
    const u32 text = frame.at(0x10u);
    call_virtual(rt, ctx, object, 0xCu, {text, object});
    const u32 pattern = 0x08CB07C0u;
    const u32 first = call(rt, ctx, 0x08C24530u, {text, pattern, 0u, 1u});
    if (first == 0xFFFFFFFFu) {
        const u32 literal = frame.at(8u);
        const u32 copy = frame.at(0xCu);
        call(rt, ctx, 0x08B85EB8u, {literal, 0x08C8EDDCu, frame.at(3u), 1u});
        call(rt, ctx, 0x08A6D2D4u, {copy, literal});
        if (out != copy) call(rt, ctx, guest::holder_reset, {out, word(rt, copy)});
        call(rt, ctx, guest::holder_destroy, {copy});
        const u32 data = word(rt, literal);
        give(ctx, 0x08D70000u);
        release_string_813(rt, ctx, data, frame.at(2u));
    } else {
        const u32 last = call(rt, ctx, 0x08C246E4u, {text, pattern, 0xFFFFFFFFu, 1u});
        const u32 count = last - first + 1u;
        if (word(rt, word(rt, text) - 0xCu) < first) call(rt, ctx, 0x08B5AEDCu, {0x08CB07A8u});
        const u32 part = frame.at(0x14u);
        const u32 copy = frame.at(4u);
        call(rt, ctx, 0x08B8D96Cu, {part, text, first, count});
        call(rt, ctx, 0x08A6D2D4u, {copy, part});
        if (out != copy) call(rt, ctx, guest::holder_reset, {out, word(rt, copy)});
        call(rt, ctx, guest::holder_destroy, {copy});
        const u32 data = word(rt, part);
        give(ctx, 0x08D70000u);
        release_string_813(rt, ctx, data, frame.at(1u));
    }
    release_string_813(rt, ctx, word(rt, text), frame.at(0u));
}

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

// Calls 0x08A6F010 with the word at 0x08CFF360.
void func_08A6F4CC(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A6F010u, {word(rt, 0x08CFF360u)});
}

// (target): 0x08A6C410 makes a holder, 0x08A6FA6C builds a second one from its value, and that one is stored in *target.
void func_08A6FBD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    const u32 source = frame.at(0u);
    const u32 built = frame.at(4u);
    call(rt, ctx, 0x08A6C410u, {source});
    const u32 value = word(rt, source);
    if (value == 0u) call(rt, ctx, guest::null_object_check, {0x08CB0754u});
    call(rt, ctx, 0x08A6FA6Cu, {built, value});
    if (target != built) call(rt, ctx, guest::holder_reset, {target, word(rt, built)});
    call(rt, ctx, guest::holder_destroy, {built});
    call(rt, ctx, guest::holder_destroy, {source});
}

// Calls 0x08A701FC with (1, 0xFFFF).
void func_08A7024C(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A701FCu, {1u, 0xFFFFu});
}

// Calls 0x08A70820 with the word at 0x08CFF37C.
void func_08A70934(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A70820u, {word(rt, 0x08CFF37Cu)});
}

// Calls 0x08A70C88 with (1, 0xFFFF).
void func_08A70CD8(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A70C88u, {1u, 0xFFFFu});
}

// Calls 0x08A71844 with the word at 0x08CFF398.
void func_08A719A0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08D00000u);
    tail_call(ctx, 0x08A71844u, {word(rt, 0x08CFF398u)});
}

// (reader): reads a UTF-8 style variable-length number with 0x08C24C50: the leading 1 bits of the first byte say how many
// bytes follow, each adds 8 bits, and the mask keeps the value bits.
void func_08A71C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 reader = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    u32 mask = 0x7Fu;
    u32 value = call(rt, ctx, 0x08C24C50u, {reader});
    if ((value & 0x80u) != 0u) {
        u32 lead = value;
        do {
            const u32 next = call(rt, ctx, 0x08C24C50u, {reader});
            lead <<= 1;
            value = (value << 8) | next;
            mask = ((mask >> 1) << 8) | 0xFFu;
        } while ((lead & 0x80u) != 0u);
    }
    give(ctx, mask & value);
}

// Calls 0x08A71C9C with (1, 0xFFFF).
void func_08A71CEC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08A71C9Cu, {1u, 0xFFFFu});
}

} // namespace st_08A6C328
} // namespace gt::game

GT_DECOMP(0x08A6C328u, gt::game::st_08A6C328::func_08A6C328, gt::ReturnKind::Word);
GT_DECOMP(0x08A6C334u, gt::game::st_08A6C328::func_08A6C334, gt::ReturnKind::Word);
GT_DECOMP(0x08A6E974u, gt::game::st_08A6C328::func_08A6E974, gt::ReturnKind::Word);
GT_DECOMP(0x08A6EB58u, gt::game::st_08A6C328::func_08A6EB58, gt::ReturnKind::Word);
GT_DECOMP(0x08A6F4CCu, gt::game::st_08A6C328::func_08A6F4CC, gt::ReturnKind::Word);
GT_DECOMP(0x08A6FBD0u, gt::game::st_08A6C328::func_08A6FBD0, gt::ReturnKind::Word);
GT_DECOMP(0x08A7024Cu, gt::game::st_08A6C328::func_08A7024C, gt::ReturnKind::Word);
GT_DECOMP(0x08A70934u, gt::game::st_08A6C328::func_08A70934, gt::ReturnKind::Word);
GT_DECOMP(0x08A70CD8u, gt::game::st_08A6C328::func_08A70CD8, gt::ReturnKind::Word);
GT_DECOMP(0x08A719A0u, gt::game::st_08A6C328::func_08A719A0, gt::ReturnKind::Word);
GT_DECOMP(0x08A71C1Cu, gt::game::st_08A6C328::func_08A71C1C, gt::ReturnKind::Word);
GT_DECOMP(0x08A71CECu, gt::game::st_08A6C328::func_08A71CEC, gt::ReturnKind::Word);
