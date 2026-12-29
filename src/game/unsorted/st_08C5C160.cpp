// Structured rewrites of functions from 08C5C160 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CB5.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5C160 {

using namespace gt::game::structured;

// String member (a0 = string, a1 = pointer to the string data, a2 = position, a3 = count): cuts count to what the
// string has past position and tail-calls 0x08C74DD8(a0, data + position, min(count, rest), count); a position past
// the length throws (0x08B5AEDC with the text at 0x08CB58A0).
void func_08C74F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 data = word(rt, argument(ctx, 1));
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 length = word(rt, data - 0xCu);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x0u}});
        if (length < position) {
            give(ctx, 1u);
            throw_call(frame, ctx, 0x08B5AEDCu, 0x08C74F6Cu, {text_08CB58A0});  // the out-of-range throw: does not return
            return;
        }
        give(ctx, count < length - position ? 1u : 0u);
    }
    tail_call(ctx, 0x08C74DD8u, {string, data + position, count < length - position ? count : length - position, count});
}

// String member (a0 = string, a1 = position, a2 = count, a3 unused, t0 = a signed byte): cuts count to what the string
// has past position and tail-calls 0x08C74FAC(a0, position, min(count, rest), a3, (s32)(s8)t0); a position past the
// length throws (0x08B5AEDC with the text at 0x08CB58D8).
void func_08C75080(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 unused = argument(ctx, 3);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    const u32 length = word(rt, word(rt, string) - 0xCu);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x0u}});
        if (length < position) {
            give(ctx, 1u);
            throw_call(frame, ctx, 0x08B5AEDCu, 0x08C750C0u, {text_08CB58D8});  // the out-of-range throw: does not return
            return;
        }
        const u32 rest = length - position;
        give(ctx, count < rest ? 1u : 0u);
    }
    tail_call(ctx, 0x08C74FACu, {string, position, count < length - position ? count : length - position, unused, filler});
}

// String member (a0 = string, a1 = position, a2 = value, a3 = a signed byte): tail-calls 0x08C74FAC(a0, position, 0,
// value, (s32)(s8)a3); a position past the length throws (0x08B5AEDC with the text at 0x08CB58F0).
void func_08C75118(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    {
        GuestFrame frame(ctx, 0x10u);
        Saved saved(rt, ctx, frame, {{31u, 0x0u}});
        if (length < position) {
            give(ctx, data);
            throw_call(frame, ctx, 0x08B5AEDCu, 0x08C75158u, {text_08CB58F0});  // the out-of-range throw: does not return
            return;
        }
    }
    tail_call(ctx, 0x08C74FACu, {string, position, 0u, value, filler});
}

} // namespace st_08C5C160
} // namespace gt::game

GT_DECOMP(0x08C74F24u, gt::game::st_08C5C160::func_08C74F24, gt::ReturnKind::Word);
GT_DECOMP(0x08C75080u, gt::game::st_08C5C160::func_08C75080, gt::ReturnKind::Word);
GT_DECOMP(0x08C75118u, gt::game::st_08C5C160::func_08C75118, gt::ReturnKind::Word);
