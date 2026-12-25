// Structured rewrites of functions from 089D7524 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089D7524 {

using namespace gt::game::structured;

// Tail-calls 0x089D7300 with (1, 0xFFFF).
void func_089D7524(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089D7300u, {0x1u, 0xFFFFu});
}

// Calls 0x08C044BC on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x0897D66C with self.
void func_089D7D14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C044BCu);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x0897D66Cu, {self});
}

// Tail-calls 0x089D84E8 with (1, 0xFFFF).
void func_089D86DC(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089D84E8u, {0x1u, 0xFFFFu});
}

// Calls 0x08C04F64 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x08A10154 with self.
void func_089D8EB8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C04F64u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A10154u, {self});
}

// Returns 0x08CF0000 and tail-calls 0x089D9080 with the word at 0x08CF5294.
void func_089D95C4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089D9080u, {word(rt, 0x08CF5294u)});
}

// Copies the word at src+0x10 into self+0x170+0x10 after 0x089641C4(self+0x170), unless src is already self+0x170.
void func_089DA90C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 member = argument(ctx, 0) + 0x170u;
    const u32 source = argument(ctx, 1);
    if (member != source) {
        call(rt, ctx, 0x089641C4u, {member, source});
        put(rt, member + 0x10u, word(rt, source + 0x10u));
    }
}

// Tail-calls 0x089DA994 with (1, 0xFFFF).
void func_089DAD84(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089DA994u, {0x1u, 0xFFFFu});
}

// Tail-calls 0x089DA994 with (0, 0xFFFF).
void func_089DAD90(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x089DA994u, {0u, 0xFFFFu});
}

// Locks the 0x08CF5400 mutex, ORs flags into self+0x140 from the low bytes of a1/a2/a3 (0x400/0x800/0x1000),
// sets self+0x1BC to 1 when any is set, then unlocks and tail-calls 0x08B3457C.
void func_089DB14C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 flags_a1 = argument(ctx, 1) & 0xFFu;
    const u32 flags_a2 = argument(ctx, 2) & 0xFFu;
    const u32 flags_a3 = argument(ctx, 3) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x20u);
        call(rt, ctx, 0x08B344E0u, {0x08CF5400u});
        if (flags_a1 != 0u) put(rt, self + 0x140u, word(rt, self + 0x140u) | 0x400u);
        if (flags_a2 != 0u) put(rt, self + 0x140u, word(rt, self + 0x140u) | 0x800u);
        if (flags_a3 != 0u) put(rt, self + 0x140u, word(rt, self + 0x140u) | 0x1000u);
        if (flags_a1 != 0u || flags_a2 != 0u || flags_a3 != 0u) {
            give(ctx, 1u);
            put(rt, self + 0x1BCu, 1u);
        }
    }
    tail_call(ctx, 0x08B3457Cu, {0x08CF5400u});
}

// Copies the word at src+0x10 into self+0x190+0x10 after 0x089641C4(self+0x190), unless src is already self+0x190.
void func_089DB588(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 member = argument(ctx, 0) + 0x190u;
    const u32 source = argument(ctx, 1);
    if (member != source) {
        call(rt, ctx, 0x089641C4u, {member, source});
        put(rt, member + 0x10u, word(rt, source + 0x10u));
    }
}

// Copies the word at other+0x10 into self+0x150+0x10 after 0x089641C4(self+0x150), unless other is already self+0x150.
void func_089DB5CC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 member = argument(ctx, 0) + 0x150u;
    const u32 other = argument(ctx, 1);
    if (member != other) {
        call(rt, ctx, 0x089641C4u, {member, other});
        put(rt, member + 0x10u, word(rt, other + 0x10u));
    }
}

// Calls 0x08C07064 on self; unless the returned object has a non-zero word at +0x14, tail-calls 0x0896BA38 with self.
void func_089DB74C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08C07064u);
        if (word(rt, given(ctx) + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x0896BA38u, {self});
}

} // namespace st_089D7524
} // namespace gt::game

GT_DECOMP(0x089D7524u, gt::game::st_089D7524::func_089D7524, gt::ReturnKind::Word);
GT_DECOMP(0x089D7D14u, gt::game::st_089D7524::func_089D7D14, gt::ReturnKind::Word);
GT_DECOMP(0x089D86DCu, gt::game::st_089D7524::func_089D86DC, gt::ReturnKind::Word);
GT_DECOMP(0x089D8EB8u, gt::game::st_089D7524::func_089D8EB8, gt::ReturnKind::Word);
GT_DECOMP(0x089D95C4u, gt::game::st_089D7524::func_089D95C4, gt::ReturnKind::Word);
GT_DECOMP(0x089DA90Cu, gt::game::st_089D7524::func_089DA90C, gt::ReturnKind::Word);
GT_DECOMP(0x089DAD84u, gt::game::st_089D7524::func_089DAD84, gt::ReturnKind::Word);
GT_DECOMP(0x089DAD90u, gt::game::st_089D7524::func_089DAD90, gt::ReturnKind::Word);
GT_DECOMP(0x089DB14Cu, gt::game::st_089D7524::func_089DB14C, gt::ReturnKind::Word);
GT_DECOMP(0x089DB588u, gt::game::st_089D7524::func_089DB588, gt::ReturnKind::Word);
GT_DECOMP(0x089DB5CCu, gt::game::st_089D7524::func_089DB5CC, gt::ReturnKind::Void);
GT_DECOMP(0x089DB74Cu, gt::game::st_089D7524::func_089DB74C, gt::ReturnKind::Word);
