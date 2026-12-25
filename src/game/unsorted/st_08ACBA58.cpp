// Structured rewrites of functions from 08ACBA58 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08ACBA58 {

using namespace gt::game::structured;

// Returns 1 (in v0 and v1) when the object a0 points to has both bytes +0xA4 and +0xA5 clear; otherwise 0 in both.
void func_08ACBA58(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, argument(ctx, 0));
    u32 result = 1u;
    if (u8_at(rt, object + 0xA4u) != 0u || u8_at(rt, object + 0xA5u) != 0u) result = 0u;
    give_pair(ctx, result, result);
}

// Tail call of 0x08ACC314 with (1, 0xFFFF).
void func_08ACC440(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACC314u, {1u, 0xFFFFu});
}

// Tail call of 0x08ACC314 with (0, 0xFFFF).
void func_08ACC44C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACC314u, {0u, 0xFFFFu});
}

// Tail call of 0x08ACC8F0 with the word a0 points to.
void func_08ACC93C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACC8F0u, {word(rt, argument(ctx, 0))});
}

// Record a0 + index (a1) * 236; if its byte +0x41D is clear, sets it, stores value (a2) at +0x3E0 and tail-calls
// 0x08ACE96C(a0, record + 0x334, value, record). An already-set record returns v0 = index.
void func_08ACE9DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 base = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    const u32 record = base + index * 236u;
    if (u8_at(rt, record + 0x41Du) != 0u) {
        give(ctx, index);
        return;
    }
    put8(rt, record + 0x41Du, 1u);
    put(rt, record + 0x3E0u, value);
    tail_call(ctx, 0x08ACE96Cu, {base, record + 0x334u, value, record});
}

// Tail call of 0x08ACF190 with (1, 0xFFFF).
void func_08ACF2BC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACF190u, {1u, 0xFFFFu});
}

// Tail call of 0x08ACF190 with (0, 0xFFFF).
void func_08ACF2C8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACF190u, {0u, 0xFFFFu});
}

// Tail call of 0x08ACFF50 with (1, 0xFFFF).
void func_08ACFF74(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08ACFF50u, {1u, 0xFFFFu});
}

// Tail call of 0x08AD00F8 with (1, 0xFFFF).
void func_08AD0224(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD00F8u, {1u, 0xFFFFu});
}

// Tail call of 0x08AD00F8 with (0, 0xFFFF).
void func_08AD0230(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08AD00F8u, {0u, 0xFFFFu});
}

} // namespace st_08ACBA58
} // namespace gt::game

GT_DECOMP(0x08ACBA58u, gt::game::st_08ACBA58::func_08ACBA58, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC440u, gt::game::st_08ACBA58::func_08ACC440, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC44Cu, gt::game::st_08ACBA58::func_08ACC44C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACC93Cu, gt::game::st_08ACBA58::func_08ACC93C, gt::ReturnKind::Word);
GT_DECOMP(0x08ACE9DCu, gt::game::st_08ACBA58::func_08ACE9DC, gt::ReturnKind::Word);
GT_DECOMP(0x08ACF2BCu, gt::game::st_08ACBA58::func_08ACF2BC, gt::ReturnKind::Word);
GT_DECOMP(0x08ACF2C8u, gt::game::st_08ACBA58::func_08ACF2C8, gt::ReturnKind::Word);
GT_DECOMP(0x08ACFF74u, gt::game::st_08ACBA58::func_08ACFF74, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0224u, gt::game::st_08ACBA58::func_08AD0224, gt::ReturnKind::Word);
GT_DECOMP(0x08AD0230u, gt::game::st_08ACBA58::func_08AD0230, gt::ReturnKind::Word);
