// Structured rewrites of functions from 08C7359C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C7359C {

using namespace gt::game::structured;

// a0 = string object (characters pointer at +0), a1 = position: returns the address of the character at the position,
// or throws std::out_of_range (0x08B5AEDC) with the text at 0x08CB581C when the position is not below the length.
void func_08C7359C(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 position = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    if (position < word(rt, data - 0xCu)) {
        give(ctx, data + position);
        return;
    }
    give(ctx, 0x08CB581Cu);
    call(rt, ctx, 0x08B5AEDCu, {0x08CB581Cu});
}

// Searches the string a0 points to (length at -0xC) for the range [offset, offset + size) via
// 0x08B8D5D8(base + offset, end, value, size + value); returns the found address minus base, or -1 when the length is too
// small or the result is the end with size non-zero.
void func_08C735D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 slot = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    const u32 offset = argument(ctx, 2);
    const u32 size = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {18u, 0x8u}, {31u, 0xCu}});
    const u32 base = word(rt, slot);
    const u32 length = word(rt, base - 0xCu);
    const u32 end = base + length;
    const u32 wanted = offset + size;
    if (length < wanted) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 found = call(rt, ctx, 0x08B8D5D8u, {base + offset, end, value, size + value});
    if (found == end && size != 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    give(ctx, found - base);
}

// a0 = string object (data pointer at +0), a1 = position, a2 = count, a3 = helper argument: returns 0 when
// 0x3FFFFFFC - (length - position) is not below count, else calls the length-error helper 0x08B5ADDC(a3) (v0 = a3).
void func_08C73EFC(Runtime &rt, AllegrexContext &ctx) {
    const u32 data = word(rt, argument(ctx, 0));
    const u32 length = word(rt, data - 0xCu);
    const u32 remaining = length - argument(ctx, 1);
    const bool too_long = 0x3FFFFFFCu - remaining < argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    give(ctx, 0u);
    if (too_long) {
        give(ctx, argument(ctx, 3));
        call(rt, ctx, 0x08B5ADDCu, {argument(ctx, 3)});
    }
}

// Compares a substring of the string a0 points to (offset a1, at most a2 bytes) with one of the string a3 points to
// (offset t0, at most t1 bytes): memcmp (0x08B36170) of the common part, else the difference of the two lengths.
// An offset past the end calls 0x08B5AEDC with the text at 0x08CB5830.
void func_08C74068(Runtime &rt, AllegrexContext &ctx) {
    const u32 left_offset = argument(ctx, 1);
    const u32 left_limit = argument(ctx, 2);
    const u32 right_offset = argument(ctx, 4);
    const u32 right_limit = argument(ctx, 5);
    const u32 left = word(rt, argument(ctx, 0));
    GuestFrame frame(ctx, 0x20u);
    Saved(rt, ctx, frame, {{16u, 0x10u}, {17u, 0x14u}, {31u, 0x18u}});
    const u32 left_length = word(rt, left - 0xCu);
    if (left_length < left_offset) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        return;
    }
    const u32 right = word(rt, argument(ctx, 3));
    const u32 right_length = word(rt, right - 0xCu);
    if (right_length < right_offset) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB5830u});
        return;
    }
    const u32 left_room = left_length - left_offset;
    const u32 right_room = right_length - right_offset;
    put(rt, frame.at(0x0u), left_limit);
    put(rt, frame.at(0x4u), right_limit);
    const u32 left_count = left_limit < left_room ? left_limit : left_room;
    const u32 right_count = right_limit < right_room ? right_limit : right_room;
    put(rt, frame.at(0x0u), left_count);
    put(rt, frame.at(0x4u), right_count);
    const u32 common = right_count < left_count ? right_count : left_count;
    const u32 order = call(rt, ctx, 0x08B36170u, {left + left_offset, right + right_offset, common});
    give(ctx, order != 0u ? order : left_count - right_count);
}

// Locks the guard at self + 8 when its flag word is non-negative: tail-calls 0x08C74458(self, a1, 0) when the flag is
// negative; otherwise increments the guard (unless self is the sentinel 0x08D77498) and returns self + 0xC.
void func_08C7452C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flag = word(rt, self + 8u);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (static_cast<s32>(flag) < 0) {
        tail_call(ctx, 0x08C74458u, {self, argument(ctx, 1), 0u});
        return;
    }
    if (self != 0x08D77498u) call(rt, ctx, 0x08B6085Cu, {self + 8u, 1u});
    give(ctx, self + 0xCu);
}

// String member (a0 = string, a1 = pointer to the string data, a2 = position, a3 = count): cuts count to what the
// string has past position and tail-calls 0x08C74DD8(a0, data + position, min(count, rest), count); a position past
// the length throws (0x08B5AEDC with the text at 0x08CB58A0).
void func_08C74F24(Runtime &rt, AllegrexContext &ctx) {
    const u32 string = argument(ctx, 0);
    const u32 data = word(rt, argument(ctx, 1));
    const u32 position = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x10u);
    Saved(rt, ctx, frame, {{31u, 0x0u}});
    const u32 length = word(rt, data - 0xCu);
    if (length < position) {
        call(rt, ctx, 0x08B5AEDCu, {0x08CB58A0u});
        return;
    }
    const u32 rest = length - position;
    const u32 taken = count < rest ? count : rest;
    give(ctx, count < rest ? 1u : 0u);
    tail_call(ctx, 0x08C74DD8u, {string, data + position, taken, count});
}

} // namespace st_08C7359C
} // namespace gt::game

GT_DECOMP(0x08C7359Cu, gt::game::st_08C7359C::func_08C7359C, gt::ReturnKind::Word);
GT_DECOMP(0x08C735D0u, gt::game::st_08C7359C::func_08C735D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C73EFCu, gt::game::st_08C7359C::func_08C73EFC, gt::ReturnKind::Word);
GT_DECOMP(0x08C74068u, gt::game::st_08C7359C::func_08C74068, gt::ReturnKind::Word);
GT_DECOMP(0x08C7452Cu, gt::game::st_08C7359C::func_08C7452C, gt::ReturnKind::Word);
GT_DECOMP(0x08C74F24u, gt::game::st_08C7359C::func_08C74F24, gt::ReturnKind::Word);
