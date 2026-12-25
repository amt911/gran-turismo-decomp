// Structured rewrites of functions from 08850B84 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08850B84_r59 {

using namespace gt::game::structured;

// Converts the script value made from `source` (a1) through a stack holder, lists its float pairs with 0x088A5B3C
// into a 0x804-byte buffer, formats them with 0x08A44D9C and assigns the result to the output string (a0).
void func_08850B84(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x430u);
    const Saved saved(rt, ctx, frame, {{16u, 0x410u}, {17u, 0x414u}, {18u, 0x418u}, {19u, 0x41Cu}, {31u, 0x420u}});
    const u32 holder_slot = frame.at(4u);
    const u32 buffer = call(rt, ctx, 0x08B2B5E0u, {0x804u});
    call(rt, ctx, 0x088547C4u, {holder_slot, source});
    const u32 holder = word(rt, holder_slot);
    if (holder == 0u) call(rt, ctx, guest::null_object_check, {0x08C9D3BCu});
    const u32 converted = call(rt, ctx, 0x08854678u, {holder});
    call(rt, ctx, guest::holder_destroy, {holder_slot});
    call(rt, ctx, 0x088A5B3Cu, {converted, frame.at(8u)});
    const u32 count = word(rt, frame.at(8u));
    put(rt, buffer, count);
    if (signed_of(count) > 0) {
        u32 from = frame.at(0xCu);
        u32 to = buffer;
        u32 done = 0u;
        do {
            const float first = float_at(rt, from);
            ++done;
            put_float(rt, to + 4u, first);
            const float second = float_at(rt, from + 4u);
            from += 8u;
            put_float(rt, to + 8u, second);
            to += 8u;
        } while (count != done);
        give(ctx, to);
    }
    call(rt, ctx, 0x08A44D9Cu, {frame.at(0u), buffer, 0x804u, 1u});
    const u32 text = word(rt, frame.at(0u));
    if (output != frame.at(0u)) call(rt, ctx, guest::holder_reset, {output, text});
    call(rt, ctx, guest::holder_destroy, {frame.at(0u)});
}

} // namespace st_08850B84_r59
} // namespace gt::game

GT_DECOMP(0x08850B84u, gt::game::st_08850B84_r59::func_08850B84, gt::ReturnKind::Word);
