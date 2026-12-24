// Structured rewrites of functions from 089A1CC4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089A1CC4 {

using namespace gt::game::structured;

// Forwards the object held in the global at 0x08CF47C8 to 0x089A1AFC.
void func_089A1CC4(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089A1AFCu, {word(rt, 0x08CF47C8u)});
}

// Calls 0x089A2650 with the constants (1, 0xFFFF).
void func_089A26A0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A2650u, {1u, 0xFFFFu});
}

// Sets the two vtable pointers of the object (+0x38 and +0), then runs 0x08A0DD40 on it.
void func_089A29E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x38u, 0x08CBAD00u);
    put(rt, object, 0x08CBAAA8u);
    tail_call(ctx, 0x08A0DD40u, {object, 0x08CBAAA8u});
}

// Sets the two vtable pointers of the object (+0x38 and +0), then runs 0x08A0DD40 on it.
void func_089A2A00(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object + 0x38u, 0x08CBAD00u);
    put(rt, object, 0x08CBAAA8u);
    tail_call(ctx, 0x08A0DD40u, {object, 0x08CBAAA8u});
}

// Forwards the object held in the global at 0x08CF4834 to 0x089A2A64.
void func_089A2B44(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089A2A64u, {word(rt, 0x08CF4834u)});
}

// Calls 0x089A2C00 with the constants (1, 0xFFFF).
void func_089A2FB4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A2C00u, {1u, 0xFFFFu});
}

// Calls 0x089A2C00 with the constants (0, 0xFFFF).
void func_089A2FC0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A2C00u, {0u, 0xFFFFu});
}

// Forwards the object held in the global at 0x08CF4860 to 0x089A4648.
void func_089A4AD8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089A4648u, {word(rt, 0x08CF4860u)});
}

// Runs 0x08A0E050 on the object unless field +0x14 of what 0x08BF6DC0 returns is set.
void func_089A4C18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08BF6DC0u, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A0E050u, {object});
}

// Calls 0x089A698C with the constants (1, 0xFFFF).
void func_089A6A1C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A698Cu, {1u, 0xFFFFu});
}

// Calls 0x089A698C with the constants (0, 0xFFFF).
void func_089A6A28(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089A698Cu, {0u, 0xFFFFu});
}

// Stores the value (argument 1) in field +0x18 of the object, under the heap lock at 0x08CF4994.
void func_089A6EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, guest::heap_lock, {0x08CF4994u});
        put(rt, object + 0x18u, value);
    }
    tail_call(ctx, guest::heap_unlock, {0x08CF4994u});
}

} // namespace st_089A1CC4
} // namespace gt::game

GT_DECOMP(0x089A1CC4u, gt::game::st_089A1CC4::func_089A1CC4, gt::ReturnKind::Word);
GT_DECOMP(0x089A26A0u, gt::game::st_089A1CC4::func_089A26A0, gt::ReturnKind::Word);
GT_DECOMP(0x089A29E4u, gt::game::st_089A1CC4::func_089A29E4, gt::ReturnKind::Word);
GT_DECOMP(0x089A2A00u, gt::game::st_089A1CC4::func_089A2A00, gt::ReturnKind::Word);
GT_DECOMP(0x089A2B44u, gt::game::st_089A1CC4::func_089A2B44, gt::ReturnKind::Word);
GT_DECOMP(0x089A2FB4u, gt::game::st_089A1CC4::func_089A2FB4, gt::ReturnKind::Word);
GT_DECOMP(0x089A2FC0u, gt::game::st_089A1CC4::func_089A2FC0, gt::ReturnKind::Word);
GT_DECOMP(0x089A4AD8u, gt::game::st_089A1CC4::func_089A4AD8, gt::ReturnKind::Word);
GT_DECOMP(0x089A4C18u, gt::game::st_089A1CC4::func_089A4C18, gt::ReturnKind::Word);
GT_DECOMP(0x089A6A1Cu, gt::game::st_089A1CC4::func_089A6A1C, gt::ReturnKind::Word);
GT_DECOMP(0x089A6A28u, gt::game::st_089A1CC4::func_089A6A28, gt::ReturnKind::Word);
GT_DECOMP(0x089A6EF0u, gt::game::st_089A1CC4::func_089A6EF0, gt::ReturnKind::Word);
