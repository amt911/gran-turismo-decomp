// Structured rewrites of functions from 08B0FD48 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B0FD48 {

using namespace gt::game::structured;

namespace {

// Copies the 0x3C-byte record at from to dst: three blocks of four words (each read whole, then written), then the last three.
static void copy_record_zr462(Runtime &rt, u32 dst, u32 from) {
    for (u32 offset = 0u; offset != 0x30u; offset += 0x10u) {
        u32 block[4];
        for (u32 index = 0u; index < 4u; ++index) block[index] = word(rt, from + offset + index * 4u);
        for (u32 index = 0u; index < 4u; ++index) put(rt, dst + offset + index * 4u, block[index]);
    }
    const u32 last = word(rt, from + 0x38u);
    const u32 first = word(rt, from + 0x30u);
    const u32 middle = word(rt, from + 0x34u);
    put(rt, dst + 0x38u, last);
    put(rt, dst + 0x30u, first);
    put(rt, dst + 0x34u, middle);
}

} // namespace

// Calls 0x08B0F448(record, value1, value2, &block, flag) with block {0, 0, pair.lo, pair.hi} from the pair at a3,
// then copies the 0x3C-byte record (built at frame+0x10) to dst and returns dst.
void func_08B0FD48(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = word(rt, pair + 4u);
    const u32 low = word(rt, pair);
    put(rt, frame.at(0xCu), high);
    put(rt, frame.at(8u), low);
    put(rt, frame.at(0u), 0u);
    put(rt, frame.at(4u), 0u);
    call(rt, ctx, 0x08B0F448u, {frame.at(0x10u), value1, value2, frame.at(0u), flag});
    copy_record_zr462(rt, dst, frame.at(0x10u));
    give(ctx, dst);
}

// Calls 0x08B0F4E0(record, value1, value2, &block, flag) with block {pair.lo, pair.hi, 0, 0} from the pair at a3,
// then copies the 0x3C-byte record (built at frame+0x10) to dst and returns dst.
void func_08B0FF00(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = word(rt, pair + 4u);
    const u32 low = word(rt, pair);
    put(rt, frame.at(4u), high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B0F4E0u, {frame.at(0x10u), value1, value2, frame.at(0u), flag});
    copy_record_zr462(rt, dst, frame.at(0x10u));
    give(ctx, dst);
}

// Calls 0x08B0F448(record, value1, value2, &block, flag) with block {pair.lo, pair.hi, 0, 0} from the pair at a3,
// then copies the 0x3C-byte record (built at frame+0x10) to dst and returns dst.
void func_08B0FFA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 dst = argument(ctx, 0);
    const u32 value1 = argument(ctx, 1);
    const u32 value2 = argument(ctx, 2);
    const u32 pair = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    const Saved saved(rt, ctx, frame, {{16u, 0x50u}, {17u, 0x54u}, {31u, 0x58u}});
    const u32 high = word(rt, pair + 4u);
    const u32 low = word(rt, pair);
    put(rt, frame.at(4u), high);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(8u), 0u);
    put(rt, frame.at(0xCu), 0u);
    call(rt, ctx, 0x08B0F448u, {frame.at(0x10u), value1, value2, frame.at(0u), flag});
    copy_record_zr462(rt, dst, frame.at(0x10u));
    give(ctx, dst);
}

} // namespace st_08B0FD48
} // namespace gt::game

GT_DECOMP(0x08B0FD48u, gt::game::st_08B0FD48::func_08B0FD48, gt::ReturnKind::Word);
GT_DECOMP(0x08B0FF00u, gt::game::st_08B0FD48::func_08B0FF00, gt::ReturnKind::Word);
GT_DECOMP(0x08B0FFA4u, gt::game::st_08B0FD48::func_08B0FFA4, gt::ReturnKind::Word);
