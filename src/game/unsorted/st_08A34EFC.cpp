// Structured rewrites of functions from 08A34EFC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A34EFC {

using namespace gt::game::structured;

// Tail-calls 0x08A34EAC with a0 = 1 and a1 = 0xFFFF.
void func_08A34EFC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A34EACu, {1u, 0xFFFFu});
}

// Takes a float in f12; reads the pointer at self+0x1C (the object, in a0), runs the null check
// guest::null_object_check("...") when it is null, then tail-calls 0x08A3A480(object, f12).
void func_08A35040(Runtime &rt, AllegrexContext &ctx) {
    const float arg = float_argument(ctx, 0);
    const u32 object = argument(ctx, 0);
    const u32 member = word(rt, object + 0x1Cu);
    {
        GuestFrame frame(ctx, 0x20u);
        if (member == 0u) call(rt, ctx, guest::null_object_check, {0x08CACEC8u});
        call_full(rt, ctx, 0x08A3A480u, {member}, {arg});
    }
    tail_call(ctx, 0x08A3A480u, {member});
}

// Tail-calls 0x08A35C30 with a0 = the pointer stored at 0x08CF66F4; v0 is set to 0x08CF0000.
void func_08A35EE0(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A35C30u, {word(rt, 0x08CF66F4u)});
}

// Tail-calls 0x08A36DE8 with a0 = 1 and a1 = 0xFFFF.
void func_08A36E38(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A36DE8u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A37258 with a0 = the pointer stored at 0x08CF6710; v0 is set to 0x08CF0000.
void func_08A37398(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A37258u, {word(rt, 0x08CF6710u)});
}

// Tail-calls 0x08A37654 with a0 = 1 and a1 = 0xFFFF.
void func_08A376A4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A37654u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A37998 with a0 = the pointer stored at 0x08CF672C; v0 is set to 0x08CF0000.
void func_08A37AD8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A37998u, {word(rt, 0x08CF672Cu)});
}

// Tail-calls 0x08A37E34 with a0 = 1 and a1 = 0xFFFF.
void func_08A37E84(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A37E34u, {1u, 0xFFFFu});
}

// Tail-calls 0x08A388AC with a0 = the pointer stored at 0x08CF6748; v0 is set to 0x08CF0000.
void func_08A38A20(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A388ACu, {word(rt, 0x08CF6748u)});
}

// Returns a float from the fields of the object in a0: 1.0 when field+0x18 <= field+0x14, otherwise
// (field+0x20 + field+0x1C - field+0x14) / (field+0x18 - field+0x14).
void func_08A38BE0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const float base = float_at(rt, object + 0x14u);
    const float span = float_at(rt, object + 0x18u);
    float result = 1.0f;
    if (!(span <= base)) {
        const float offset = float_at(rt, object + 0x1Cu);
        const float top = float_at(rt, object + 0x20u);
        result = (top + offset - base) / (span - base);
    }
    give_float(ctx, result);
}

// Computes 0x08A38BE0(object) (nudging by 0x3A83126F when it equals the stored value at object+0xD4,
// otherwise storing it), then calls 0x08B29034(object+0x24, clamped value, scale) with scale 0x3E99999A
// (0.3), 0x3C23D70A (0.01) when value < 1.0, or the value clamped to 1.0; returns the float at object+0x2C.
void func_08A38C1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const float computed = call_float(rt, ctx, 0x08A38BE0u, {object});
        float value = computed;
        if (computed == float_at(rt, object + 0xD4u)) {
            value = computed + float_of(0x3A83126Fu);
        } else {
            put_float(rt, object + 0xD4u, computed);
        }
        float shown = value;
        float scale = float_of(0x3E99999Au);
        if (1.0f < value) {
            shown = 1.0f;
        } else if (value < 1.0f) {
            scale = float_of(0x3C23D70Au);
        }
        call(rt, ctx, 0x08B29034u, {object + 0x24u}, {shown, scale});
    }
    give_float(ctx, float_at(rt, object + 0x2Cu));
}

// Tail-calls 0x08A38CCC with a0 = 1 and a1 = 0xFFFF.
void func_08A38D1C(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A38CCCu, {1u, 0xFFFFu});
}

} // namespace st_08A34EFC
} // namespace gt::game

GT_DECOMP(0x08A34EFCu, gt::game::st_08A34EFC::func_08A34EFC, gt::ReturnKind::Word);
GT_DECOMP(0x08A35040u, gt::game::st_08A34EFC::func_08A35040, gt::ReturnKind::Word);
GT_DECOMP(0x08A35EE0u, gt::game::st_08A34EFC::func_08A35EE0, gt::ReturnKind::Word);
GT_DECOMP(0x08A36E38u, gt::game::st_08A34EFC::func_08A36E38, gt::ReturnKind::Word);
GT_DECOMP(0x08A37398u, gt::game::st_08A34EFC::func_08A37398, gt::ReturnKind::Word);
GT_DECOMP(0x08A376A4u, gt::game::st_08A34EFC::func_08A376A4, gt::ReturnKind::Word);
GT_DECOMP(0x08A37AD8u, gt::game::st_08A34EFC::func_08A37AD8, gt::ReturnKind::Word);
GT_DECOMP(0x08A37E84u, gt::game::st_08A34EFC::func_08A37E84, gt::ReturnKind::Word);
GT_DECOMP(0x08A38A20u, gt::game::st_08A34EFC::func_08A38A20, gt::ReturnKind::Word);
GT_DECOMP(0x08A38BE0u, gt::game::st_08A34EFC::func_08A38BE0, gt::ReturnKind::Float);
GT_DECOMP(0x08A38C1Cu, gt::game::st_08A34EFC::func_08A38C1C, gt::ReturnKind::Float);
GT_DECOMP(0x08A38D1Cu, gt::game::st_08A34EFC::func_08A38D1C, gt::ReturnKind::Word);
