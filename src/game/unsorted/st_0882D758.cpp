// Structured rewrites of functions from 0882D758 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0882D758 {

using namespace gt::game::structured;

// Builds an 8-byte holder for the byte `kind` (a1) and makes it the one of `self` (a0) at +0x14: the old helper at +0x18
// releases the previous holder and is replaced by the static one at 0x08D751E8, set up once.
void func_08857FC4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    const u32 holder = call(rt, ctx, 0x08B62344u, {8u});
    call(rt, ctx, 0x088A79ACu, {holder, kind});
    const u32 current = word(rt, self + 0x14u);
    if (holder == current) return;
    const u32 helper = word(rt, self + 0x18u);
    if (helper != 0u) {
        call_virtual(rt, ctx, helper, 0u, {helper, current});
        put(rt, self + 0x18u, 0u);
        put(rt, self + 0x14u, 0u);
    }
    put(rt, self + 0x14u, holder);
    const u32 guard = 0x08D751E0u;
    const u32 static_helper = 0x08D751E8u;
    const s32 initialised = s8_at(rt, guard);
    give_pair(ctx, static_cast<u32>(initialised), 0x08D70000u);
    if (initialised == 0 && call(rt, ctx, 0x08B6441Cu, {guard}) != 0u) {
        give_pair(ctx, 0x08CBF2D8u, 0x08D70000u);
        put(rt, static_helper, 0x08CBF2D8u);
        call(rt, ctx, 0x08B64494u, {guard});
    } else {
        give(ctx, 0x08D70000u);
    }
    put(rt, self + 0x18u, static_helper);
}

// For the record a1 of the table behind a0 (unless its id is -1): offers its two entries to 0x08860FF8, and when fewer than
// two were there, offers the two spare ones and stores those accepted.
void func_0885CA48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 record_index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 table = word(rt, self);
    const u32 record = word(rt, table) + record_index * 392u;
    const u32 id = word(rt, record + 0x1Cu);
    if (id == 0xFFFFFFFFu) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    s32 count = 0;
    for (u32 slot = 0u; slot != 2u; ++slot) {
        const u32 entry = call(rt, ctx, 0x0885D56Cu, {record, slot});
        if (entry != 0u) {
            call(rt, ctx, 0x08860FF8u, {word(rt, self + 4u), id, static_cast<u32>(count), entry});
            ++count;
        }
    }
    if (count >= 2) {
        give(ctx, 0u);
        return;
    }
    for (u32 slot = 0u; slot != 2u; ++slot) {
        const u32 entry = call(rt, ctx, 0x0885DA7Cu, {record, slot});
        if (entry != 0u) {
            call(rt, ctx, 0x08860FF8u, {word(rt, self + 4u), id, static_cast<u32>(count), entry});
            call(rt, ctx, 0x0885D8CCu, {record, static_cast<u32>(count), slot});
            ++count;
        }
    }
}

} // namespace st_0882D758
} // namespace gt::game

GT_DECOMP(0x08857FC4u, gt::game::st_0882D758::func_08857FC4, gt::ReturnKind::Word);
GT_DECOMP(0x0885CA48u, gt::game::st_0882D758::func_0885CA48, gt::ReturnKind::Word);
