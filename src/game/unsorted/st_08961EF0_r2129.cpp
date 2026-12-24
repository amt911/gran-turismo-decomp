// Structured rewrites of functions from 08961EF0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08961EF0_r2129 {

using namespace gt::game::structured;

namespace {

// One unlock of the owner (count at +0x2C): a free lock runs the pending +0x38 callback, otherwise the count drops and
// the last holder takes the pair at +0x34/+0x38 and notifies it after 0x08B34B24.
static void unlock_owner_r2129(Runtime &rt, AllegrexContext &ctx, u32 owner) {
    if (word(rt, owner + 0x2Cu) == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08B34B24u, {owner});
        const u32 callback = word(rt, owner + 0x38u);
        if (callback != 0u) {
            call_virtual(rt, ctx, callback, 0u, {callback, word(rt, owner + 0x34u)});
            put(rt, owner + 0x38u, 0u);
            put(rt, owner + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {owner});
        call(rt, ctx, 0x08B64654u, {owner});
        return;
    }
    u32 pending = 0u;
    u32 callback = 0u;
    put(rt, owner + 0x2Cu, word(rt, owner + 0x2Cu) - 1u);
    const u32 count = word(rt, owner + 0x2Cu);
    give(ctx, count);
    if (count == 0u) {
        const u32 value = word(rt, owner + 0x34u);
        if (value != 0u) {
            callback = word(rt, owner + 0x38u);
            pending = value;
            put(rt, owner + 0x34u, 0u);
            put(rt, owner + 0x38u, 0u);
        }
        const u32 flag = u8_at(rt, owner + 0x30u);
        give(ctx, flag);
        if (flag != 0u) call(rt, ctx, 0x08B34C1Cu, {owner});
    }
    call(rt, ctx, 0x08B34B24u, {owner});
    if (pending != 0u) call_virtual(rt, ctx, pending, 8u, {pending});
    if (callback != 0u) call_virtual(rt, ctx, callback, 0u, {callback, pending});
}

} // namespace

// Builds a 0x88-byte job from `source`, `name`, a setting, the owner cell (a3), four fields (t0-t3) and the shared
// pointer at the ninth argument; wraps it in a counted handle, passes it through the owner and drops the local references.
void func_08961EF0(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0);
    const u32 name = argument(ctx, 1);
    const u32 setting = argument(ctx, 2);
    const u32 owner_cell = argument(ctx, 3);
    const u32 field_58 = argument(ctx, 4);
    const u32 field_5C = argument(ctx, 5);
    const u32 field_60 = argument(ctx, 6);
    const u32 field_64 = argument(ctx, 7);
    GuestFrame frame(ctx, 0x50u);
    const u32 shared = word(rt, frame.at(0x50u));
    const u32 counted = word(rt, shared + 4u);
    put(rt, frame.at(0x10u), setting);
    put(rt, frame.at(0x14u), owner_cell);
    const u32 first = word(rt, shared);
    give(ctx, shared);
    retain_block(rt, ctx, counted);

    const u32 job = call(rt, ctx, 0x08B62344u, {0x88u});
    call(rt, ctx, 0x08AC0640u, {job});
    put(rt, job + 0x30u, 0x08BE2F7Cu);
    put(rt, job, 0x08CC6868u);
    put(rt, job + 0x38u, first);
    put(rt, job + 0x20u, 0u);
    put(rt, job + 0x24u, 0u);
    put(rt, job + 0x28u, 0u);
    put(rt, job + 0x2Cu, 0u);
    put(rt, job + 0x34u, 0u);
    put(rt, job + 0x3Cu, counted);
    retain_block(rt, ctx, counted);

    put(rt, job + 0x40u, word(rt, source));
    const u32 first_block = word(rt, source + 4u);
    put(rt, job + 0x44u, first_block);
    retain_block(rt, ctx, first_block);
    put(rt, job + 0x48u, word(rt, source + 8u));
    const u32 second_block = word(rt, source + 0xCu);
    put(rt, job + 0x4Cu, second_block);
    give(ctx, second_block);
    retain_block(rt, ctx, second_block);

    call(rt, ctx, 0x08B93CD8u, {job + 0x50u, name, frame.at(0u)});
    const u32 stored_setting = word(rt, frame.at(0x10u));
    put(rt, job + 0x58u, field_58);
    put(rt, job + 0x54u, stored_setting);
    put(rt, job + 0x5Cu, field_5C);
    put(rt, job + 0x60u, field_60);
    put(rt, job + 0x64u, field_64);
    put(rt, job + 0x70u, 0u);
    put(rt, job + 0x74u, 0u);
    put(rt, job + 0x78u, 0u);
    put(rt, job + 0x7Cu, 0u);
    put(rt, job + 0x80u, 0u);
    put(rt, job + 0x84u, 0u);

    const u32 cell = word(rt, frame.at(0x14u));
    const u32 owner = word(rt, cell);
    give(ctx, cell);
    call(rt, ctx, 0x08B34888u, {owner});
    u32 count = word(rt, owner + 0x2Cu) + 1u;
    put(rt, owner + 0x2Cu, count);
    give(ctx, count);
    call(rt, ctx, 0x08B34B24u, {owner});
    put(rt, frame.at(4u), job);
    call(rt, ctx, 0x08B34888u, {owner});
    count = word(rt, owner + 0x2Cu) + 1u;
    put(rt, owner + 0x2Cu, count);
    give(ctx, count);
    call(rt, ctx, 0x08B34B24u, {owner});
    call(rt, ctx, 0x08B34888u, {owner});
    count = word(rt, owner + 0x2Cu) + 1u;
    put(rt, owner + 0x2Cu, count);
    give(ctx, count);
    call(rt, ctx, 0x08B34B24u, {owner});

    const u32 handle = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, handle + 4u, 1u);
    put(rt, handle + 8u, 1u);
    put(rt, handle, 0x08CC68A8u);
    put(rt, handle + 0xCu, job);
    put(rt, handle + 0x10u, owner);
    give(ctx, 0x08CC68A8u);
    call(rt, ctx, 0x08B34888u, {owner});
    count = word(rt, owner + 0x2Cu) + 1u;
    put(rt, owner + 0x2Cu, count);
    give(ctx, count);
    call(rt, ctx, 0x08B34B24u, {owner});
    put(rt, frame.at(8u), handle);
    call(rt, ctx, 0x08B34888u, {owner});

    unlock_owner_r2129(rt, ctx, owner);
    const u32 queued = word(rt, frame.at(8u));
    give(ctx, queued);
    if (queued == 0u) call_virtual(rt, ctx, job, 4u, {job});

    call(rt, ctx, 0x08B34888u, {owner});
    unlock_owner_r2129(rt, ctx, owner);
    call(rt, ctx, 0x08BE079Cu, {frame.at(8u), job + 0x20u, job});
    call(rt, ctx, 0x08BE2F7Cu, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));

    call(rt, ctx, 0x08B34888u, {owner});
    unlock_owner_r2129(rt, ctx, owner);
    release_block(rt, ctx, counted);
}

} // namespace st_08961EF0_r2129
} // namespace gt::game

GT_DECOMP(0x08961EF0u, gt::game::st_08961EF0_r2129::func_08961EF0, gt::ReturnKind::Word);
