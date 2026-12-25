// Structured rewrites of functions from 089EDED0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089EDED0 {

using namespace gt::game::structured;

// Tail-calls 0x089EDC38 with (0, 0xFFFF).
void func_089EDED0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089EDC38u, {0u, 0xFFFFu});
}

// Calls 0x08C0B2D8 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x089E2EE4 with self.
void func_089EF1F4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C0B2D8u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089E2EE4u, {self});
}

// Tail-calls 0x089EF278 with the word at 0x08CF57E4 (the base 0x08CF0000 stays in v0 as the asm leaves it).
void func_089EF564(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089EF278u, {word(rt, 0x08CF57E4u)});
}

// Tail-calls 0x089F0C34 with (1, 0xFFFF).
void func_089F0C84(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089F0C34u, {0x1u, 0xFFFFu});
}

// Tail-calls 0x089F0F5C with the word at 0x08CF58C0.
void func_089F1054(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089F0F5Cu, {word(rt, 0x08CF58C0u)});
}

// Tail-calls 0x089F1850 with (1, 0xFFFF).
void func_089F1AE0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089F1850u, {0x1u, 0xFFFFu});
}

// Fills self's eight string slots self[0x24C..0x268] with fresh func_089E4C14(&temporary, 0x08CF6ED8) values, each stored via
// 0x08A5BAD8 and the temporary destroyed with 0x08A5B9EC, then calls 0x089E1F4C(self, other).
// When other is non-null, copies its eight strings at 0x22C..0x248 (0x08B855E0) and the floats at 0x26C/0x270.
void func_089F37AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 other = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    for (u32 i = 0u; i != 8u; ++i) {
        const u32 temporary = frame.at(0x1Cu - 4u * i);
        const u32 slot = self + 0x24Cu + 4u * i;
        call(rt, ctx, 0x089E4C14u, {temporary, 0x08CF6ED8u});
        if (slot != temporary) call(rt, ctx, 0x08A5BAD8u, {slot, word(rt, temporary)});
        call(rt, ctx, 0x08A5B9ECu, {temporary});
    }
    call(rt, ctx, 0x089E1F4Cu, {self, other});
    if (other == 0u) return;
    for (u32 offset = 0x22Cu; offset != 0x24Cu; offset += 4u) call(rt, ctx, 0x08B855E0u, {self + offset, other + offset});
    const float high = float_at(rt, other + 0x270u);
    const float low = float_at(rt, other + 0x26Cu);
    put_float(rt, self + 0x270u, high);
    put_float(rt, self + 0x26Cu, low);
}

// Tail-calls 0x089F4360 with the word at 0x08CF58EC.
void func_089F4500(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089F4360u, {word(rt, 0x08CF58ECu)});
}

// Calls 0x08C0B478 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x089E2EE4 with self.
void func_089F4640(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C0B478u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x089E2EE4u, {self});
}

// Tail-calls 0x089F54AC with (1, 0xFFFF).
void func_089F54FC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089F54ACu, {0x1u, 0xFFFFu});
}

// Tail-calls 0x089F57A8 with the word at 0x08CF59AC.
void func_089F58A0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089F57A8u, {word(rt, 0x08CF59ACu)});
}

} // namespace st_089EDED0
} // namespace gt::game

GT_DECOMP(0x089EDED0u, gt::game::st_089EDED0::func_089EDED0, gt::ReturnKind::Word);
GT_DECOMP(0x089EF1F4u, gt::game::st_089EDED0::func_089EF1F4, gt::ReturnKind::Word);
GT_DECOMP(0x089EF564u, gt::game::st_089EDED0::func_089EF564, gt::ReturnKind::Word);
GT_DECOMP(0x089F0C84u, gt::game::st_089EDED0::func_089F0C84, gt::ReturnKind::Word);
GT_DECOMP(0x089F1054u, gt::game::st_089EDED0::func_089F1054, gt::ReturnKind::Word);
GT_DECOMP(0x089F1AE0u, gt::game::st_089EDED0::func_089F1AE0, gt::ReturnKind::Word);
GT_DECOMP(0x089F37ACu, gt::game::st_089EDED0::func_089F37AC, gt::ReturnKind::Word);
GT_DECOMP(0x089F4500u, gt::game::st_089EDED0::func_089F4500, gt::ReturnKind::Word);
GT_DECOMP(0x089F4640u, gt::game::st_089EDED0::func_089F4640, gt::ReturnKind::Word);
GT_DECOMP(0x089F54FCu, gt::game::st_089EDED0::func_089F54FC, gt::ReturnKind::Word);
GT_DECOMP(0x089F58A0u, gt::game::st_089EDED0::func_089F58A0, gt::ReturnKind::Word);
