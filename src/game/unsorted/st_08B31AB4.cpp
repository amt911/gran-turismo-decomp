// Structured rewrites of functions from 08B31AB4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B31AB4 {

using namespace gt::game::structured;

// Tests the object's status: when virtual slot 0x64 answers non-zero, func_08C7AF30 fills a status word and the result is
// (status == 4); otherwise when slot 0x60 answers non-zero, func_08C7AEF0 fills it and the result is (status == 1);
// 0 when neither applies or the import call fails.
void func_08B31AB4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x20u);
    if (call_virtual(rt, ctx, object, 0x64u, {object}) != 0u) {
        if (signed_of(call(rt, ctx, 0x08C7AF30u, {frame.at(0u)})) < 0) {
            give(ctx, 0u);
            return;
        }
        give(ctx, word(rt, frame.at(0u)) == 4u ? 1u : 0u);
        return;
    }
    if (call_virtual(rt, ctx, object, 0x60u, {object}) == 0u) {
        give(ctx, 0u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08C7AEF0u, {frame.at(0u)})) < 0) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, frame.at(0u)) == 1u ? 1u : 0u);
}

// Reads the console's MAC address into the 6-byte buffer `out` (a1) when `length` (a2) is at least 6: calls
// sceWlanGetEtherAddr (0x08C7B1F0) into a stack buffer and copies the six bytes on success. Returns 1 on success, 0 otherwise.
void func_08B31C14(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 1);
    const u32 length = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    u32 result = 0u;
    if (length >= 6u) {
        if (call(rt, ctx, 0x08C7B1F0u, {frame.at(0u)}) == 0u) {
            put(rt, out, word(rt, frame.at(0u)));
            put8(rt, out + 4u, u8_at(rt, frame.at(4u)));
            put8(rt, out + 5u, u8_at(rt, frame.at(5u)));
            result = 1u;
        }
    }
    give(ctx, result);
}

// If the global word at 0x08CE0C88 is non-negative, calls func_08C7AF28 with it; then calls func_08C7AF40 and func_08C7AF58
// and tail-calls 0x08B2EE2C with the descriptor at 0x08D690FC.
void func_08B32350(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, 0x08CE0C88u);
    if (signed_of(value) >= 0) call(rt, ctx, 0x08C7AF28u, {value});
    call(rt, ctx, 0x08C7AF40u);
    call(rt, ctx, 0x08C7AF58u);
    tail_call(ctx, 0x08B2EE2Cu, {0x08D690FCu});
}

// Tail-calls func_08B329D8 with (0, 0xFFFF).
void func_08B32A1C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B329D8u, {0u, 0xFFFFu});
}

// Tail-calls func_08B329D8 with (1, 0xFFFF).
void func_08B32A28(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B329D8u, {1u, 0xFFFFu});
}

// Tail-calls func_08B32DA0 with (1, 0xFFFF).
void func_08B32EAC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B32DA0u, {1u, 0xFFFFu});
}

// Tail-calls func_08B32DA0 with (0, 0xFFFF).
void func_08B32EB8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B32DA0u, {0u, 0xFFFFu});
}

// Tail-calls func_08B330E0 with (1, 0xFFFF).
void func_08B33198(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B330E0u, {1u, 0xFFFFu});
}

// Tail-calls func_08B330E0 with (0, 0xFFFF).
void func_08B331A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B330E0u, {0u, 0xFFFFu});
}

// Tail-calls func_08B33328 with (1, 0xFFFF).
void func_08B333B0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B33328u, {1u, 0xFFFFu});
}

// Tail-calls func_08B33328 with (0, 0xFFFF).
void func_08B333BC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B33328u, {0u, 0xFFFFu});
}

// Tail-calls func_08B338EC with (1, 0xFFFF).
void func_08B33930(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B338ECu, {1u, 0xFFFFu});
}

} // namespace st_08B31AB4
} // namespace gt::game

GT_DECOMP(0x08B31AB4u, gt::game::st_08B31AB4::func_08B31AB4, gt::ReturnKind::Word);
GT_DECOMP(0x08B31C14u, gt::game::st_08B31AB4::func_08B31C14, gt::ReturnKind::Word);
GT_DECOMP(0x08B32350u, gt::game::st_08B31AB4::func_08B32350, gt::ReturnKind::Word);
GT_DECOMP(0x08B32A1Cu, gt::game::st_08B31AB4::func_08B32A1C, gt::ReturnKind::Word);
GT_DECOMP(0x08B32A28u, gt::game::st_08B31AB4::func_08B32A28, gt::ReturnKind::Word);
GT_DECOMP(0x08B32EACu, gt::game::st_08B31AB4::func_08B32EAC, gt::ReturnKind::Word);
GT_DECOMP(0x08B32EB8u, gt::game::st_08B31AB4::func_08B32EB8, gt::ReturnKind::Word);
GT_DECOMP(0x08B33198u, gt::game::st_08B31AB4::func_08B33198, gt::ReturnKind::Word);
GT_DECOMP(0x08B331A4u, gt::game::st_08B31AB4::func_08B331A4, gt::ReturnKind::Word);
GT_DECOMP(0x08B333B0u, gt::game::st_08B31AB4::func_08B333B0, gt::ReturnKind::Word);
GT_DECOMP(0x08B333BCu, gt::game::st_08B31AB4::func_08B333BC, gt::ReturnKind::Word);
GT_DECOMP(0x08B33930u, gt::game::st_08B31AB4::func_08B33930, gt::ReturnKind::Word);
