// Structured rewrites of functions from 089C4DCC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C4DCC {

using namespace gt::game::structured;

// Tail-calls 0x089C4CD0 with a0 = 0 and a1 = 0xFFFF.
void func_089C4DCC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C4CD0u, {0u, 0xFFFFu});
}

// Calls 0x089C4FD4, then tail-calls 0x089785BC with its result as a0 and a1 = -1.
void func_089C4FDC(Runtime &rt, AllegrexContext &ctx) {
    u32 value;
    {
        GuestFrame frame(ctx, 0x10u);
        value = call(rt, ctx, 0x089C4FD4u);
    }
    tail_call(ctx, 0x089785BCu, {value, 0xFFFFFFFFu});
}

// Calls 0x089C6610 with the caller's a0-a2 and a3 = its own stack pointer; returns the call's result.
void func_089C6760(Runtime &rt, AllegrexContext &ctx) {
    const u32 arg0 = argument(ctx, 0);
    const u32 arg1 = argument(ctx, 1);
    const u32 arg2 = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    call(rt, ctx, 0x089C6610u, {arg0, arg1, arg2, frame.at(0u)});
}

// Tail-calls 0x089C7710 with the global pointer at 0x08CF4E90 as a0.
void func_089C79E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C7710u, {word(rt, 0x08CF4E90u)});
}

// Tail-calls 0x089C84D8 with the global pointer at 0x08CF4E78 as a0.
void func_089C85A0(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C84D8u, {word(rt, 0x08CF4E78u)});
}

// Tail-calls 0x089C85AC with the global pointer at 0x08CF4E60 as a0.
void func_089C8674(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089C85ACu, {word(rt, 0x08CF4E60u)});
}

// Fills the result string at a0 from the name pointed to by a2 (via 0x08B10204); when the lookup is empty the result is
// the shared empty string, otherwise it is built with 0x08C00AD4 and 0x08B88F44. Returns the result pointer.
static void release_text_778(Runtime &rt, AllegrexContext &ctx, u32 text, u32 scratch) {
    const u32 header = text - 0xCu;
    if (header == 0x08D74FD0u) return;
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) <= 0) call(rt, ctx, 0x08B8542Cu, {header, scratch});
}
void func_089C8B14(Runtime &rt, AllegrexContext &ctx) {
    const u32 result = argument(ctx, 0);
    const u32 name = argument(ctx, 2);
    const u32 empty_text = 0x08D74FD0u + 0xCu;
    GuestFrame frame(ctx, 0xB0u);
    put(rt, frame.at(8u), empty_text);
    call(rt, ctx, 0x08B10204u, {frame.at(0x50u), word(rt, name), 1u});
    for (u32 offset = 0u; offset < 0x30u; offset += 0x10u) {
        put(rt, frame.at(0x10u) + offset, word(rt, frame.at(0x50u) + offset));
        put(rt, frame.at(0x14u) + offset, word(rt, frame.at(0x54u) + offset));
        put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0x58u) + offset));
        put(rt, frame.at(0x1Cu) + offset, word(rt, frame.at(0x5Cu) + offset));
    }
    put(rt, frame.at(0x48u), word(rt, frame.at(0x88u)));
    put(rt, frame.at(0x40u), word(rt, frame.at(0x80u)));
    put(rt, frame.at(0x44u), word(rt, frame.at(0x84u)));
    if (word(rt, frame.at(0x10u)) != 0u) {
        put(rt, result, empty_text);
    } else {
        const u32 found = word(rt, frame.at(0x30u));
        call(rt, ctx, 0x08C00AD4u, {frame.at(4u), found, word(rt, frame.at(0x20u)), frame.at(2u)});
        call(rt, ctx, 0x08B855E0u, {frame.at(8u), frame.at(4u)});
        release_text_778(rt, ctx, word(rt, frame.at(4u)), frame.at(1u));
        call(rt, ctx, guest::free, {found});
        call(rt, ctx, 0x08B88F44u, {result, frame.at(8u)});
    }
    release_text_778(rt, ctx, word(rt, frame.at(8u)), frame.at(0u));
    give(ctx, result);
}

// Tail-calls 0x089CA7B0 with a0 = 1 and a1 = 0xFFFF.
void func_089CA940(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089CA7B0u, {1u, 0xFFFFu});
}

// Tail-calls 0x089CAEA0 with the global pointer at 0x08CF4EE4 as a0.
void func_089CAF80(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089CAEA0u, {word(rt, 0x08CF4EE4u)});
}

// Calls 0x08C021D0; when the word at result + 0x14 is zero, tail-calls 0x08A0E050 with a0 (self). Otherwise returns.
void func_089CB0C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 found = call(rt, ctx, 0x08C021D0u);
        if (word(rt, found + 0x14u) != 0u) return;
    }
    tail_call(ctx, 0x08A0E050u, {self});
}

// Tail-calls 0x089CBF78 with a0 = 1 and a1 = 0xFFFF.
void func_089CBFBC(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089CBF78u, {1u, 0xFFFFu});
}

// Tail-calls 0x089CBF78 with a0 = 0 and a1 = 0xFFFF.
void func_089CBFC8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x089CBF78u, {0u, 0xFFFFu});
}

} // namespace st_089C4DCC
} // namespace gt::game

GT_DECOMP(0x089C4DCCu, gt::game::st_089C4DCC::func_089C4DCC, gt::ReturnKind::Word);
GT_DECOMP(0x089C4FDCu, gt::game::st_089C4DCC::func_089C4FDC, gt::ReturnKind::Word);
GT_DECOMP(0x089C6760u, gt::game::st_089C4DCC::func_089C6760, gt::ReturnKind::Word);
GT_DECOMP(0x089C79E4u, gt::game::st_089C4DCC::func_089C79E4, gt::ReturnKind::Word);
GT_DECOMP(0x089C85A0u, gt::game::st_089C4DCC::func_089C85A0, gt::ReturnKind::Word);
GT_DECOMP(0x089C8674u, gt::game::st_089C4DCC::func_089C8674, gt::ReturnKind::Word);
GT_DECOMP(0x089C8B14u, gt::game::st_089C4DCC::func_089C8B14, gt::ReturnKind::Word);
GT_DECOMP(0x089CA940u, gt::game::st_089C4DCC::func_089CA940, gt::ReturnKind::Word);
GT_DECOMP(0x089CAF80u, gt::game::st_089C4DCC::func_089CAF80, gt::ReturnKind::Word);
GT_DECOMP(0x089CB0C0u, gt::game::st_089C4DCC::func_089CB0C0, gt::ReturnKind::Word);
GT_DECOMP(0x089CBFBCu, gt::game::st_089C4DCC::func_089CBFBC, gt::ReturnKind::Word);
GT_DECOMP(0x089CBFC8u, gt::game::st_089C4DCC::func_089CBFC8, gt::ReturnKind::Word);
