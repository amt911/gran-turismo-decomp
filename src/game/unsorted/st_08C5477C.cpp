// Structured rewrites of functions from 08C5477C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C5477C {

using namespace gt::game::structured;

// Looks up `byte` in the 256-byte table of the object at self+0x7C (+0x1D; state at +0x1C: 0 empty, 1 built, 2 mismatch).
// An empty table is built by virtual +0x1C and checked against the identity; virtual +0x18 then answers for the byte.
void func_08C5477C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = static_cast<u32>(static_cast<s8>(argument(ctx, 1)));
    GuestFrame frame(ctx, 0x110u);
    const u32 object = word(rt, self + 0x7Cu);
    if (object == 0u) {
        // No object: after the report the original runs on into the next function (ra just past the jal), with its frame
        // still open and s1 left at the null object.
        const SavedAndReloaded left(rt, ctx, frame, {{17u, 0x104u}});
        {
            VisibleRegisters registers(ctx);
            registers.set(1, object);
            call(rt, ctx, 0x08B5A9FCu, {self, byte});
        }
        put(rt, frame.at(0x104u), object);
        throw_call(frame, ctx, 0x08C54880u, 0x08C54880u, {});
        return;
    }
    if (s8_at(rt, object + 0x1Cu) != 0) {
        give(ctx, static_cast<u32>(s8_at(rt, object + 0x1Du + (byte & 0xFFu))));
        return;
    }
    for (u32 i = 0u; i != 0x100u; ++i) put8(rt, frame.at(i), i);
    const u32 table = object + 0x1Du;
    call_virtual(rt, ctx, object, 0x1Cu, {object, frame.at(0u), frame.at(0x100u), table});
    put8(rt, object + 0x1Cu, 1u);
    if (call(rt, ctx, guest::memcmp, {frame.at(0u), table, 0x100u}) != 0u) put8(rt, object + 0x1Cu, 2u);
    call_virtual(rt, ctx, object, 0x18u, {object, byte});
    give(ctx, static_cast<u32>(static_cast<s8>(given(ctx))));
}

} // namespace st_08C5477C
} // namespace gt::game

GT_DECOMP(0x08C5477Cu, gt::game::st_08C5477C::func_08C5477C, gt::ReturnKind::Word);
