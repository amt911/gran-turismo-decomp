// Structured rewrites of functions from 08C74110 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C74110 {

using namespace gt::game::structured;

// Compares a2 characters from position a1 of the string *a0 (length at -0xC) with the C string a3; throws if a1 is past the end.
void func_08C74110(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 text = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {18u, 0x28u}, {19u, 0x2Cu}, {20u, 0x30u}, {31u, 0x34u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0x10u), count);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        call(rt, ctx, 0x08C741BCu, {0u, 0u, 0u, 0u, 0u});  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0x10u), cut);
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    put(rt, frame.at(0u), text_length);
    const u32 shorter = text_length < cut ? text_length : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, text, shorter});
    const u32 difference = cut - text_length;
    give(ctx, answer == 0u ? difference : answer);
}

// Compare member (a0 = string, a1 = position, a2 = count, a3 = other characters, t0 = their number): a position past the length
// throws 0x08B5AEDC; 0x08B36170 compares the smaller of the count and the other number, and a zero answer yields cut - number.
void func_08C741BC(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 other = argument(ctx, 3);
    const u32 number = argument(ctx, 4);
    GuestFrame frame(ctx, 0x20u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 data = word(rt, string);
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0u), count);
    put(rt, frame.at(4u), number);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        call(rt, ctx, 0x08C74240u, {0u, 0u, 0u, 0u, 0u});  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0u), cut);
    const u32 compared = number < cut ? number : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, other, compared});
    const u32 difference = cut - number;
    give(ctx, answer == 0u ? difference : answer);
}

// String member (a0 = string, a1 = pointer to the string data, a2 = position, a3 = count): cuts count to what the
// string has past position and tail-calls 0x08C74DD8(a0, data + position, min(count, rest), count); a position past
// the length throws (0x08B5AEDC with the text at 0x08CB58A0).
void func_08C74F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 data = word(rt, argument(ctx, 1));
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{31u, 0x0u}});
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58A0u});
        call(rt, ctx, 0x08C74F6Cu, {0u, 0u, 0u, 0u});  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    {
        GuestFrame open(ctx, 0x10u);
        tail_call(ctx, 0x08C74DD8u, {string, data + position, taken, count});
    }
}

// String member (a0 = string, a1 = position, a2 = count, a3 unused, t0 = a signed byte): cuts count to what the string has
// past position and tail-calls 0x08C74FAC(a0, position, min(count, rest), a3, (s32)(s8)t0); a position past the length throws.
void func_08C75080(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 unused = argument(ctx, 3);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 4))));
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{31u, 0x0u}});
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58D8u});
        call(rt, ctx, 0x08C750C0u, {0u, 0u, 0u, 0u, 0u});  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    {
        GuestFrame open(ctx, 0x10u);
        tail_call(ctx, 0x08C74FACu, {string, position, taken, unused, filler});
    }
}

// String member (a0 = string, a1 = position, a2 = value, a3 = a signed byte): tail-calls 0x08C74FAC(a0, position, 0, value,
// (s32)(s8)a3); a position past the length throws.
void func_08C75118(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 filler = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 3))));
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{31u, 0x0u}});
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58F0u});
        call(rt, ctx, 0x08C75158u, {0u, 0u, 0u, 0u});  // no epilogue: falls into the next function
        return;
    }
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    {
        GuestFrame open(ctx, 0x10u);
        tail_call(ctx, 0x08C74FACu, {string, position, 0u, value, filler});
    }
}

// String member (a0 = string, a1 = position, a2 = count): cuts count to what is left past position, calls
// 0x08C74B68(string, position, taken, 0) and returns the string; a position past the length throws.
void func_08C75268(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    const u32 length = word(rt, word(rt, string) - 0xCu);
    if (length < position) {
        GuestFrame frame(ctx, 0x10u);
        Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5908u});
        call(rt, ctx, 0x08C752BCu, {0u, 0u, 0u});  // no epilogue: falls into the next function
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    call(rt, ctx, 0x08C74B68u, {string, position, taken, 0u});
    give(ctx, string);
}

} // namespace st_08C74110
} // namespace gt::game

GT_DECOMP(0x08C74110u, gt::game::st_08C74110::func_08C74110, gt::ReturnKind::Word);
GT_DECOMP(0x08C741BCu, gt::game::st_08C74110::func_08C741BC, gt::ReturnKind::Word);
GT_DECOMP(0x08C74F24u, gt::game::st_08C74110::func_08C74F24, gt::ReturnKind::Word);
GT_DECOMP(0x08C75080u, gt::game::st_08C74110::func_08C75080, gt::ReturnKind::Word);
GT_DECOMP(0x08C75118u, gt::game::st_08C74110::func_08C75118, gt::ReturnKind::Word);
GT_DECOMP(0x08C75268u, gt::game::st_08C74110::func_08C75268, gt::ReturnKind::Word);
