// Structured rewrites of functions from 089FEC18 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089FEC18 {

using namespace gt::game::structured;

// Calls 0x08A0E050(object) unless the word at +0x14 of what 0x08C0EEA8 returns is set (then returns that pointer).
void func_089FEC18(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08C0EEA8u, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A0E050u, {object});
}

// Tail call of 0x089FEE40(1, 0xFFFF).
void func_089FEE90(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FEE40u, {1u, 0xFFFFu});
}

// Passes the word at 0x08CF5C44 to 0x089FEE9C.
void func_089FEF64(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x089FEE9Cu, {word(rt, 0x08CF5C44u)});
}

// Tail call of 0x089FF260(1, 0xFFFF).
void func_089FF388(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089FF260u, {1u, 0xFFFFu});
}

// Teardown of an object: sets its two vtables (+0 and +0x38), runs 0x089B8884 on the member at +0x78, then 0x08A101F8.
void func_089FFDA0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC73A8u);
        put(rt, object + 0x38u, 0x08CC7588u);
        give(ctx, 0x08CC7588u);
        call(rt, ctx, 0x089B8884u, {object + 0x78u});
    }
    tail_call(ctx, 0x08A101F8u, {object});
}

// Calls 0x08A10154(object) unless the word at +0x14 of what 0x08C0F084 returns is set (then returns that pointer).
void func_089FFF6C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08C0F084u, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A10154u, {object});
}

// Passes the word at 0x08CF5C70 to 0x08A00010.
void func_08A001C8(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A00010u, {word(rt, 0x08CF5C70u)});
}

// Tail call of 0x08A00648(1, 0xFFFF).
void func_08A00844(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A00648u, {1u, 0xFFFFu});
}

// Tail call of 0x08A00648(0, 0xFFFF).
void func_08A00850(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08A00648u, {0u, 0xFFFFu});
}

// Script call on virtual slot +0x23C of the object 0x08A01338 returns; a2 = mode, a3 = the argument values.
// Mode 2 calls it with (object, 0, args[0], args[1]), mode 3 with (object, args[0] by 0x089AB370, args[1], args[2]).
void func_08A01A24(Runtime &rt, AllegrexContext &ctx) {
    const u32 mode = argument(ctx, 2);
    const u32 args = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    if (mode == 2u) {
        give(ctx, 2u);
        call(rt, ctx, 0x08A01338u, {frame.at(8u)});
        call(rt, ctx, 0x08969244u, {frame.at(4u), args});
        call(rt, ctx, 0x08969244u, {frame.at(0u), args + 4u});
        const u32 object = word(rt, frame.at(8u));
        if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B14u});
        const u32 table = word(rt, object);
        const u32 first = word(rt, frame.at(4u)), second = word(rt, frame.at(0u));
        give(ctx, table);
        call(rt, ctx, word(rt, table + 0x23Cu), {object, 0u, first, second});
        call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
        call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
        return;
    }
    give(ctx, 3u);
    if (mode != 3u) return;
    call(rt, ctx, 0x08A01338u, {frame.at(0u)});
    call(rt, ctx, 0x089AB370u, {frame.at(4u), args});
    call(rt, ctx, 0x08969244u, {frame.at(8u), args + 4u});
    call(rt, ctx, 0x08969244u, {frame.at(0xCu), args + 8u});
    const u32 object = word(rt, frame.at(0u));
    if (object == 0u) call(rt, ctx, guest::null_object_check, {0x08CA8B14u});
    const u32 table = word(rt, object);
    const u32 first = word(rt, frame.at(4u)), second = word(rt, frame.at(8u));
    const u32 third = word(rt, frame.at(0xCu));
    give(ctx, table);
    call(rt, ctx, word(rt, table + 0x23Cu), {object, first, second, third});
    call(rt, ctx, guest::holder_destroy, {frame.at(0xCu)});
    call(rt, ctx, guest::holder_destroy, {frame.at(8u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(4u)});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

// Calls 0x0896BA38(object) unless the word at +0x14 of what 0x08C0FAF0 returns is set (then returns that pointer).
void func_08A027C8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 state = call(rt, ctx, 0x08C0FAF0u, {object});
        if (word(rt, state + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x0896BA38u, {object});
}

// Passes the word at 0x08CF5CCC to 0x08A02D70.
void func_08A03070(Runtime &rt, AllegrexContext &ctx) {
    give(ctx, 0x08CF0000u);
    tail_call(ctx, 0x08A02D70u, {word(rt, 0x08CF5CCCu)});
}

} // namespace st_089FEC18
} // namespace gt::game

GT_DECOMP(0x089FEC18u, gt::game::st_089FEC18::func_089FEC18, gt::ReturnKind::Word);
GT_DECOMP(0x089FEE90u, gt::game::st_089FEC18::func_089FEE90, gt::ReturnKind::Word);
GT_DECOMP(0x089FEF64u, gt::game::st_089FEC18::func_089FEF64, gt::ReturnKind::Word);
GT_DECOMP(0x089FF388u, gt::game::st_089FEC18::func_089FF388, gt::ReturnKind::Word);
GT_DECOMP(0x089FFDA0u, gt::game::st_089FEC18::func_089FFDA0, gt::ReturnKind::Word);
GT_DECOMP(0x089FFF6Cu, gt::game::st_089FEC18::func_089FFF6C, gt::ReturnKind::Word);
GT_DECOMP(0x08A001C8u, gt::game::st_089FEC18::func_08A001C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A00844u, gt::game::st_089FEC18::func_08A00844, gt::ReturnKind::Word);
GT_DECOMP(0x08A00850u, gt::game::st_089FEC18::func_08A00850, gt::ReturnKind::Word);
GT_DECOMP(0x08A01A24u, gt::game::st_089FEC18::func_08A01A24, gt::ReturnKind::Word);
GT_DECOMP(0x08A027C8u, gt::game::st_089FEC18::func_08A027C8, gt::ReturnKind::Word);
GT_DECOMP(0x08A03070u, gt::game::st_089FEC18::func_08A03070, gt::ReturnKind::Word);
