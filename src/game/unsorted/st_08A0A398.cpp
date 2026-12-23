// Structured rewrites of functions from 08A0A398 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08A0A398 {

using namespace gt::game::structured;

// self, object: runs object's virtual slot 8 with (object, &record, self+0x11C, vtable) where record is
// {0x08CCD9F0, empty string 0x08D74FD0+0xC, -1, self+0x11C}; then replaces the record's first word with
// 0x08CCD990 and releases the record's string (unless it is the empty one, when func_08B60804(text-4, -1) is not
// positive, func_08B8542C(rep, &record) frees it).
void func_08A0A398(Runtime &rt, AllegrexContext &ctx) {
    constexpr u32 kEmpty = 0x08D74FD0u;
    const u32 self = argument(ctx, 0);
    const u32 object = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 record = frame.at(4u);
    put(rt, record, 0x08CCD9F0u);
    put(rt, frame.at(8u), kEmpty + 0xCu);
    put(rt, frame.at(0xCu), 0xFFFFFFFFu);
    put(rt, frame.at(0x10u), self + 0x11Cu);
    call_virtual(rt, ctx, object, 8u, {object, record, self + 0x11Cu, word(rt, object)});
    const u32 text = word(rt, frame.at(8u));
    put(rt, record, 0x08CCD990u);
    const u32 rep = text - 0xCu;
    if (rep == kEmpty) {
        give(ctx, 0x08CCD990u);
        return;
    }
    if (signed_of(call(rt, ctx, 0x08B60804u, {text - 4u, 0xFFFFFFFFu})) > 0) {
        give(ctx, 0x08CCD990u);
        return;
    }
    call(rt, ctx, 0x08B8542Cu, {rep, frame.at(0u)});
    give(ctx, 0x08CCD990u);
}

} // namespace st_08A0A398
} // namespace gt::game

GT_DECOMP(0x08A0A398u, gt::game::st_08A0A398::func_08A0A398, gt::ReturnKind::Word);
