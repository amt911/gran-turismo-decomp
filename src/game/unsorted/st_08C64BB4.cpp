// Structured rewrites of functions from 08C64BB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C64BB4 {

using namespace gt::game::structured;

namespace {

// Drops one reference of the reference-counted std::string at `slot` (its representation is the word there; the shared
// empty representation 0x08D77498 is never counted). With the count dropped to zero or below, 0x08C74884 disposes it
// with `scratch` as the allocator slot. v0 is the empty representation when the slot held nothing else, else the last
// call's answer.
static void release_string_r195(Runtime &rt, AllegrexContext &ctx, u32 slot, u32 scratch) {
    const u32 text = word(rt, slot);
    const u32 representation = text - 0xCu;
    give(ctx, 0x08D77498u);
    if (representation == 0x08D77498u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) {
        call(rt, ctx, 0x08C74884u, {representation, scratch});
    }
}

} // namespace

// Compares the string *a0 (length at -0xC) with the C string a1: memcmp of the shorter length, else the difference of the lengths.
void func_08C73E84(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {19u, 0x1Cu}, {31u, 0x20u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0u), length);
    const u32 text_length = call(rt, ctx, guest::strlen, {text});
    put(rt, frame.at(4u), text_length);
    const u32 shorter = text_length < length ? text_length : length;
    const u32 answer = call(rt, ctx, guest::memcmp, {data, text, shorter});
    const u32 difference = length - text_length;
    give(ctx, answer == 0u ? difference : answer);
}

// Compares a2 characters from position a1 of the string *a0 with the string *a3 (lengths at -0xC); throws if a1 is past the end.
void func_08C73FE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 position = argument(ctx, 1);
    const u32 count = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const Saved callers(rt, ctx, frame, {{16u, 0x20u}, {17u, 0x24u}, {31u, 0x28u}});
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    put(rt, frame.at(0x10u), count);
    if (length < position) {
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
        return;
    }
    const u32 other = word(rt, argument(ctx, 3));
    const u32 rest = length - position;
    const u32 other_length = word(rt, other - 0xCu);
    const u32 cut = count < rest ? count : rest;
    put(rt, frame.at(0x10u), cut);
    put(rt, frame.at(0u), other_length);
    const u32 shorter = other_length < cut ? other_length : cut;
    const u32 answer = call(rt, ctx, guest::memcmp, {data + position, other, shorter});
    const u32 difference = cut - other_length;
    give(ctx, answer == 0u ? difference : answer);
}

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
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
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
        give(ctx, 1u);
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});  // the out-of-range throw: does not return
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

} // namespace st_08C64BB4
} // namespace gt::game

GT_DECOMP(0x08C73E84u, gt::game::st_08C64BB4::func_08C73E84, gt::ReturnKind::Word);
GT_DECOMP(0x08C73FE0u, gt::game::st_08C64BB4::func_08C73FE0, gt::ReturnKind::Word);
GT_DECOMP(0x08C74110u, gt::game::st_08C64BB4::func_08C74110, gt::ReturnKind::Word);
GT_DECOMP(0x08C741BCu, gt::game::st_08C64BB4::func_08C741BC, gt::ReturnKind::Word);
