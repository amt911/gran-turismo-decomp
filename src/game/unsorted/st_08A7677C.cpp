// Structured rewrites of functions from 08A7677C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A7677C {

using namespace gt::game::structured;

// Initialises `object`: formats a text (0x08B85EB8) into the frame, calls the object's virtual +0x108(object, text), drops
// the text (release string 0x08D74FD0 skipped), creates a handle (0x08A76A94), retains it, releases the old +0x38 and stores
// it, registers a handler (0x08B878E8) and two 8-byte pairs from 0x08C8F1B8 / 0x08C8F1B0 via 0x08C28510.
void func_08A80D88(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x30u);
    const u32 text = frame.at(4u);
    const u32 method = word(rt, word(rt, object) + 0x108u);
    call(rt, ctx, 0x08B85EB8u, {text, 0x08CB1574u, frame.at(1u)});
    call(rt, ctx, method, {object, text});
    const u32 data = word(rt, frame.at(4u));
    const u32 header = data - 0xCu;
    if (header != 0x08D74FD0u) {
        if (signed_of(call(rt, ctx, 0x08B60804u, {data - 4u, 0xFFFFFFFFu})) <= 0) {
            call(rt, ctx, 0x08B8542Cu, {header, frame.at(0u)});
        }
    }
    const u32 handle = call(rt, ctx, 0x08A76A94u, {});
    if (handle != 0u) call(rt, ctx, 0x08A5BA08u, {handle});
    const u32 old = word(rt, object + 0x38u);
    if (old != 0u) call(rt, ctx, 0x08A5B930u, {old});
    put(rt, object + 0x38u, handle);
    call(rt, ctx, 0x08B878E8u, {object, 0x08CB1584u, 0x08A80BECu, 0x08A80BECu});
    const u32 pair_hi = word(rt, 0x08C8F1B8u + 4u);
    const u32 pair_lo = word(rt, 0x08C8F1B8u);
    put(rt, frame.at(0x10u), pair_lo);
    put(rt, frame.at(0x14u), pair_hi);
    call(rt, ctx, 0x08C28510u, {object, 0x08CF6FC0u, frame.at(0x10u)});
    const u32 second_hi = word(rt, 0x08C8F1B0u + 4u);
    const u32 second_lo = word(rt, 0x08C8F1B0u);
    put(rt, frame.at(8u), second_lo);
    put(rt, frame.at(0xCu), second_hi);
    call(rt, ctx, 0x08C28510u, {object, 0x08CF6F9Cu, frame.at(8u)});
}

} // namespace st_08A7677C
} // namespace gt::game

GT_DECOMP(0x08A80D88u, gt::game::st_08A7677C::func_08A80D88, gt::ReturnKind::Word);
