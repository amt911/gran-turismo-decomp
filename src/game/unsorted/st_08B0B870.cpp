// Structured rewrites of functions from 08B0B870 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0B870 {

using namespace gt::game::structured;

// Tail-calls guest::strcmp on the byte-reversed word stored at *arg0.
void func_08B0B870(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = __builtin_bswap32(word(rt, argument(ctx, 1)));
    tail_call(ctx, 0x08B35FD8u, {argument(ctx, 0), value});
}

// Calls 0x08B0B34C with a stack out-parameter, then 0x08B0B104 on the returned object; if that fails returns the
// out-parameter, otherwise returns the negated unaligned word at object+4 (0 when the object is null).
void func_08B0B87C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x08B0B34Cu, {argument(ctx, 0), argument(ctx, 1), frame.at(0u)});
    const u32 object = given(ctx);
    give(ctx, 0u);
    if (object != 0u) {
        call(rt, ctx, 0x08B0B104u, {object});
        if (given(ctx) == 0u) give(ctx, word(rt, frame.at(0u)));
        else give(ctx, 0u - unaligned_word(rt, object + 4u));
    }
}

// Calls 0x08B34D40 and 0x08B34D80 on 0x08D47454; if the flag at self+0x30 was set, takes the pointer at self+0x28
// (clearing the flag and the pointer) and tail-calls 0x08B154C0 on it.
void func_08B0C290(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    bool tail = false;
    u32 pending = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        call(rt, ctx, 0x08B34D40u, {0x08D47454u});
        if (u8_at(rt, self + 0x30u) != 0u) {
            pending = word(rt, self + 0x28u);
            put8(rt, self + 0x30u, 0u);
            put(rt, self + 0x28u, 0u);
        }
        call(rt, ctx, 0x08B34D80u, {0x08D47454u});
        tail = pending != 0u;
    }
    if (tail) tail_call(ctx, 0x08B154C0u, {pending});
}

// Detaches the pointer at self+8 (clearing the slot); if it was non-null, tail-calls 0x08B0EA58 on it.
void func_08B0C358(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 8u);
    put(rt, self + 8u, 0u);
    give(ctx, object);
    if (object != 0u) tail_call(ctx, 0x08B0EA58u, {object});
}

// Tail-calls 0x08B0C380 with (1, 0xFFFF).
void func_08B0C3C4(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B0C380u, {1u, 0xFFFFu});
}

// Tail-calls 0x08B0C380 with (0, 0xFFFF).
void func_08B0C3D0(Runtime &rt, AllegrexContext &ctx) {
    (void)rt;
    tail_call(ctx, 0x08B0C380u, {0u, 0xFFFFu});
}

// If self+0x38 is non-null calls 0x08B0DF0C on self, then tail-calls 0x08B0DEB0 with self.
void func_08B1029C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        if (word(rt, self + 0x38u) != 0u) call(rt, ctx, 0x08B0DF0Cu, {self});
    }
    tail_call(ctx, 0x08B0DEB0u, {self});
}

// Calls virtual slot +0x10 of self to get a value, creates the block 0x08B1B900 for self+0x94, stores it at self+0x90
// and links it: back pointer at +8, function pointer 0x08B102D0 at +4 (which is also the return value).
void func_08B1039C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 self = argument(ctx, 0);
    call_virtual(rt, ctx, self, 0x10u, {self});
    const u32 value = given(ctx);
    call(rt, ctx, 0x08B1B900u, {self + 0x94u, value});
    const u32 block = given(ctx);
    put(rt, self + 0x90u, block);
    put(rt, block + 8u, self);
    put(rt, block + 4u, 0x08B102D0u);
    give(ctx, 0x08B102D0u);
}

// Clears holder+0xC; if it held an object, calls the object's virtual slot +0x14 and tail-calls 0x08B18088 on it.
void func_08B104F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 1);
    bool tail = false;
    u32 object = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        object = word(rt, holder + 0xCu);
        put(rt, holder + 0xCu, 0u);
        if (object != 0u) {
            call_virtual(rt, ctx, object, 0x14u, {object});
            tail = true;
        }
    }
    if (tail) tail_call(ctx, 0x08B18088u, {object});
}

// Gets the object at self+0x54; if non-null, calls its virtual slot +8 and, when that returns nonzero, tail-calls
// 0x08B0C290 on the result.
void func_08B106AC(Runtime &rt, AllegrexContext &ctx) {
    bool tail = false;
    u32 result = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 object = word(rt, argument(ctx, 0) + 0x54u);
        if (object != 0u) {
            call_virtual(rt, ctx, object, 8u, {object});
            result = given(ctx);
            tail = result != 0u;
        }
    }
    if (tail) tail_call(ctx, 0x08B0C290u, {result});
}

} // namespace st_08B0B870
} // namespace gt::game

GT_DECOMP(0x08B0B870u, gt::game::st_08B0B870::func_08B0B870, gt::ReturnKind::Word);
GT_DECOMP(0x08B0B87Cu, gt::game::st_08B0B870::func_08B0B87C, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C290u, gt::game::st_08B0B870::func_08B0C290, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C358u, gt::game::st_08B0B870::func_08B0C358, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C3C4u, gt::game::st_08B0B870::func_08B0C3C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B0C3D0u, gt::game::st_08B0B870::func_08B0C3D0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1029Cu, gt::game::st_08B0B870::func_08B1029C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1039Cu, gt::game::st_08B0B870::func_08B1039C, gt::ReturnKind::Word);
GT_DECOMP(0x08B104F8u, gt::game::st_08B0B870::func_08B104F8, gt::ReturnKind::Word);
GT_DECOMP(0x08B106ACu, gt::game::st_08B0B870::func_08B106AC, gt::ReturnKind::Word);
