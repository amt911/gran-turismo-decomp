// Structured rewrites of functions from 08A430A8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A430A8 {

using namespace gt::game::structured;

// Looks up in the list at self + 0x2C (self is argument 0): with *source (argument 2) zero through 0x08C1C5E0, otherwise
// builds a string and a holder from source and looks the string up through 0x08C1C1A8, then releases the holder and the
// string; returns what the last call leaves in v0 (the shared empty string address 0x08D74FD0 is in v0 on the early exits).
void func_08A430A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 list = self + 0x2Cu;
    const u32 text = frame.at(0xCu);
    const u32 holder = frame.at(0x10u);
    if (word(rt, source) == 0u) {
        call(rt, ctx, 0x08C1C5E0u, {list});
        return;
    }
    call(rt, ctx, 0x08B88F44u, {text});
    call(rt, ctx, 0x08A40C24u, {holder, source});
    call(rt, ctx, 0x08C1C1A8u, {list, text});
    const u32 low = given(ctx);
    const u32 high = given_high(ctx);
    put(rt, frame.at(0x24u), high);
    put(rt, frame.at(0x4u), low);
    put8(rt, frame.at(0x8u), u8_at(rt, frame.at(0x24u)));
    put(rt, frame.at(0x20u), low);
    call(rt, ctx, guest::holder_destroy, {holder});
    const u32 chars = word(rt, text);
    const u32 empty = 0x08D74FD0u;
    const u32 rep = chars - 0xCu;
    if (rep == empty) {
        give(ctx, empty);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {chars - 4u, 0xFFFFFFFFu})) > 0) {
        return;
    }
    call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
}

} // namespace st_08A430A8
} // namespace gt::game

GT_DECOMP(0x08A430A8u, gt::game::st_08A430A8::func_08A430A8, gt::ReturnKind::Word);
