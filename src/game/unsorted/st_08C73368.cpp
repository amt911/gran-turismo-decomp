// Structured rewrites of functions from 08C73368 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C73368 {

using namespace gt::game::structured;

// Runs 0x08B5C450(out, object + 0x1C), then the object's virtual +8 and 0x08B5D1E0(object + 0x1C, argument) on the same argument.
// Returns `out` (a0); a1 is the object, a2 the argument.
void func_08C73368(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B5C450u, {out, object + 0x1Cu});
    call_virtual(rt, ctx, object, 8u, {object, value});
    call(rt, ctx, 0x08B5D1E0u, {object + 0x1Cu, value});
    give(ctx, out);
}

// First index from a2 on whose byte differs from the character a1 in the string a0 points to (length at -0xC), or -1.
void func_08C73830(Runtime &rt, AllegrexContext &ctx) {
    const u32 text = word(rt, argument(ctx, 0));
    const u32 length = word(rt, text - 0xCu);
    const s32 character = static_cast<s8>(argument(ctx, 1));
    for (u32 index = argument(ctx, 2); index < length; ++index) {
        if (s8_at(rt, text + index) != character) {
            give(ctx, index);
            return;
        }
    }
    give(ctx, 0xFFFFFFFFu);
}

// Returns a0 + 0xC; unless a0 is the block at 0x08D77498, first runs 0x08B6085C(a0 + 8, 1).
void func_08C73F80(Runtime &rt, AllegrexContext &ctx) {
    const u32 block = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    if (block != 0x08D77498u) call(rt, ctx, 0x08B6085Cu, {block + 8u, 1u});
    give(ctx, block + 0xCu);
}

// Compares a substring of the string a0 points to (offset a1, at most a2 bytes) with one of the string a3 points to (offset t0,
// at most t1 bytes): memcmp of the common part, else the difference of the two lengths. An offset past the end calls 0x08B5AEDC.
void func_08C74068(Runtime &rt, AllegrexContext &ctx) {
    const u32 left_offset = argument(ctx, 1);
    const u32 left_limit = argument(ctx, 2);
    const u32 right_offset = argument(ctx, 4);
    const u32 right_limit = argument(ctx, 5);
    const u32 left = word(rt, argument(ctx, 0));
    GuestFrame frame(ctx, 0x20u);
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
    const u32 left_count = left_limit < left_room ? left_limit : left_room;
    const u32 right_count = right_limit < right_room ? right_limit : right_room;
    const u32 common = right_count < left_count ? right_count : left_count;
    const u32 order = call(rt, ctx, guest::memcmp, {left + left_offset, right + right_offset, common, right});
    give(ctx, order != 0u ? order : left_count - right_count);
}

// Stores in *a0 the result of 0x08C746F0(a1, a2 as a signed byte, a3).
void func_08C747B4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    put(rt, out, call(rt, ctx, 0x08C746F0u, {argument(ctx, 1), byte, argument(ctx, 3)}));
}

// Stores in *a0 the result of 0x08C746F0(a1, a2 as a signed byte, a3).
void func_08C747E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 byte = static_cast<u32>(static_cast<s32>(static_cast<s8>(argument(ctx, 2))));
    put(rt, out, call(rt, ctx, 0x08C746F0u, {argument(ctx, 1), byte, argument(ctx, 3)}));
}

// Stores in *a0 the result of 0x08C746F0(0, 0, a1).
void func_08C7481C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, call(rt, ctx, 0x08C746F0u, {0u, 0u, argument(ctx, 1)}));
}

// Stores in *a0 the result of 0x08C746F0(0, 0, a1).
void func_08C74850(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, call(rt, ctx, 0x08C746F0u, {0u, 0u, argument(ctx, 1)}));
}

// Stores in *a0 the result of 0x08C7488C(a1, a2, a3).
void func_08C74968(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, call(rt, ctx, 0x08C7488Cu, {argument(ctx, 1), argument(ctx, 2), argument(ctx, 3)}));
}

// Stores in *a0 the result of 0x08C7488C(a1, a1 + a2, a3): a1 is a start, a2 a length.
void func_08C7499C(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, call(rt, ctx, 0x08C7488Cu, {first, argument(ctx, 2) + first, argument(ctx, 3)}));
}

// Stores in *a0 the result of 0x08C7488C(a1, a1 + a2, a3): a1 is a start, a2 a length.
void func_08C749D0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    put(rt, out, call(rt, ctx, 0x08C7488Cu, {first, argument(ctx, 2) + first, argument(ctx, 3)}));
}

// Stores in *a0 the result of 0x08C7488C(a1, end of the C string a1, a2, a1); the end is -1 when a1 is null.
void func_08C74A04(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    const u32 extra = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    u32 end = 0xFFFFFFFFu;
    if (text != 0u) end = text + call(rt, ctx, guest::strlen, {text, 0xFFFFFFFFu});
    put(rt, out, call(rt, ctx, 0x08C7488Cu, {text, end, extra, text}));
}

} // namespace st_08C73368
} // namespace gt::game

GT_DECOMP(0x08C73368u, gt::game::st_08C73368::func_08C73368, gt::ReturnKind::Word);
GT_DECOMP(0x08C73830u, gt::game::st_08C73368::func_08C73830, gt::ReturnKind::Word);
GT_DECOMP(0x08C73F80u, gt::game::st_08C73368::func_08C73F80, gt::ReturnKind::Word);
GT_DECOMP(0x08C74068u, gt::game::st_08C73368::func_08C74068, gt::ReturnKind::Word);
GT_DECOMP(0x08C747B4u, gt::game::st_08C73368::func_08C747B4, gt::ReturnKind::Word);
GT_DECOMP(0x08C747E8u, gt::game::st_08C73368::func_08C747E8, gt::ReturnKind::Word);
GT_DECOMP(0x08C7481Cu, gt::game::st_08C73368::func_08C7481C, gt::ReturnKind::Word);
GT_DECOMP(0x08C74850u, gt::game::st_08C73368::func_08C74850, gt::ReturnKind::Word);
GT_DECOMP(0x08C74968u, gt::game::st_08C73368::func_08C74968, gt::ReturnKind::Word);
GT_DECOMP(0x08C7499Cu, gt::game::st_08C73368::func_08C7499C, gt::ReturnKind::Word);
GT_DECOMP(0x08C749D0u, gt::game::st_08C73368::func_08C749D0, gt::ReturnKind::Word);
GT_DECOMP(0x08C74A04u, gt::game::st_08C73368::func_08C74A04, gt::ReturnKind::Word);
