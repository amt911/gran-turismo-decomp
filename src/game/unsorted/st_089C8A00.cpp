// Structured rewrites of functions from 089C8A00 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089C8A00 {

using namespace gt::game::structured;

// Builds a name string into a frame buffer, looks up a holder object and calls its virtual +0x108 with value,
// then calls the context member at +0x3C with the holder, passes the holder to out and releases it. Args: out, context, value.
void func_089C8A00(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 context = argument(ctx, 1);
    const u32 value = argument(ctx, 2);
    GuestFrame frame(ctx, 0x30u);
    const u32 name = frame.at(4u);
    const u32 holder = frame.at(8u);
    call(rt, ctx, 0x08B85EB8u, {name, 0x08CA6654u, frame.at(1u)});
    call(rt, ctx, 0x089C7234u, {holder, context, name});
    const u32 data = word(rt, name);
    const u32 string = data - 0xCu;
    if (string != 0x08D74FD0u) {
        const u32 count = call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu});
        if (static_cast<s32>(count) <= 0) call(rt, ctx, 0x08B8542Cu, {string, frame.at(0u)});
    }
    u32 object = word(rt, holder);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA665Cu});
    call_virtual(rt, ctx, object, 0x108u, {object, value});
    object = word(rt, context + 0x3Cu);
    if (object == 0u) call(rt, ctx, 0x08A5BB7Cu, {0x08CA6384u});
    call(rt, ctx, 0x08A7CE50u, {object, holder});
    call(rt, ctx, 0x089B3840u, {out, holder});
    call(rt, ctx, 0x08A5B9ECu, {holder});
    give(ctx, out);
}

} // namespace st_089C8A00
} // namespace gt::game

GT_DECOMP(0x089C8A00u, gt::game::st_089C8A00::func_089C8A00, gt::ReturnKind::Word);
