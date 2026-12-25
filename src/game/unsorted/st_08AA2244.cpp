// Structured rewrites of functions from 08AA2244 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AA2244 {

using namespace gt::game::structured;

// Tail jump to the virtual 0x50 of the object held by *a0 (assert 0x08CB2B50 when null); v0 holds the method and v1 the
// vtable as the tail callee starts.
void func_08AA28DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = word(rt, argument(ctx, 0));
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {31u, 0x4u}});
    if (holder == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB2B50u});
    const u32 table = word(rt, holder);
    const u32 method = word(rt, table + 0x50u);
    give_pair(ctx, method, table);
    tail_call(ctx, method, {holder});
}

// argument 1 (container, +0x18/+0x1C) and argument 2 (pointer to an object; argument 0 unused): takes the word at +0x1C
// or, when zero, the object at +0x18 (assert 0x08CB31E0 when null) and its +0xC word as the destination; when *pointer is
// non-null stores its virtual +0x48 halfword there. v0 holds the destination, or the virtual call's result.
void func_08AABDA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 container = argument(ctx, 1);
    const u32 pointer = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{16u, 0x0u}, {17u, 0x4u}, {31u, 0x8u}});
    u32 dest = word(rt, container + 0x1Cu);
    give(ctx, dest);
    if (dest == 0u) {
        const u32 owner = word(rt, container + 0x18u);
        if (owner == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CB31E0u});
        dest = word(rt, owner + 0xCu);
    }
    const u32 object = word(rt, pointer);
    if (object != 0u) {
        const u32 value = call_virtual(rt, ctx, object, 0x48u, {object});
        put16(rt, dest, value);
    }
}

} // namespace st_08AA2244
} // namespace gt::game

GT_DECOMP(0x08AA28DCu, gt::game::st_08AA2244::func_08AA28DC, gt::ReturnKind::DoubleWord);
GT_DECOMP(0x08AABDA4u, gt::game::st_08AA2244::func_08AABDA4, gt::ReturnKind::Word);
