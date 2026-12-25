// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0890A78C_r2171 {

using namespace gt::game::structured;

namespace {

// With the block locked: drops one extra count (+0x2C) and unlocks. The last one also detaches and destroys the child
// (+0x34) and its owner (+0x38); with no extra count left to drop, the block itself is torn down.
static void drop_extra_r2171(Runtime &rt, AllegrexContext &ctx, u32 block) {
    const u32 held = word(rt, block + 0x2Cu);
    give(ctx, held);
    if (held != 0u) {
        put(rt, block + 0x2Cu, held - 1u);
        give(ctx, held - 1u);
        u32 child = 0u;
        u32 owner = 0u;
        if (word(rt, block + 0x2Cu) == 0u) {
            child = word(rt, block + 0x34u);
            give(ctx, child);
            if (child != 0u) {
                owner = word(rt, block + 0x38u);
                put(rt, block + 0x34u, 0u);
                put(rt, block + 0x38u, 0u);
            }
            const u32 signalled = u8_at(rt, block + 0x30u);
            give(ctx, signalled);
            if (signalled != 0u) call(rt, ctx, 0x08B34C1Cu, {block});
        }
        call(rt, ctx, 0x08B34B24u, {block});
        if (child != 0u) call_virtual(rt, ctx, child, 8u, {child});
        if (owner != 0u) call_virtual(rt, ctx, owner, 0u, {owner, child});
    } else {
        call(rt, ctx, 0x08B34B24u, {block});
        const u32 slot = block + 0x34u;
        const u32 owner = word(rt, slot + 4u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, slot)});
            put(rt, slot + 4u, 0u);
            put(rt, slot, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {block});
        call(rt, ctx, 0x08B64654u, {block});
    }
}

} // namespace

// Counted-pointer constructor of a 0x14C-byte object: retains the counted body of the {block, body} pair (t1),
// allocates and fills the object from a0 (+0x40), a1 (four words at +0x44, counted ones at +4/+0xC retained),
// a2 (builds +0x54 through 0x08B93CD8), flag a3 (+0x64 through 0x0890AD68) and t0 (holder whose word is the control
// block), then builds a 0x14-byte holder for the object and releases the block's extra counts; v0: last call.
void func_0890A78C(Runtime &rt, AllegrexContext &ctx) {
    const u32 at_40 = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 built_from = argument(ctx, 2);
    const u32 flag = argument(ctx, 3) & 0xFFu;
    const u32 holder_slot = argument(ctx, 4);
    const u32 pair = argument(ctx, 5);
    GuestFrame frame(ctx, 0x40u);
    Saved saved(rt, ctx, frame, {{19u, 0x1Cu}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                 {17u, 0x14u}, {16u, 0x10u}, {31u, 0x30u}, {18u, 0x18u}});

    const u32 body = word(rt, pair + 4u);
    const u32 pair_block = word(rt, pair);
    retain_block(rt, ctx, body);

    const u32 object = call(rt, ctx, 0x08B62344u, {0x14Cu});
    call(rt, ctx, 0x08AC0640u, {object});
    put(rt, object + 0x30u, 0x08BD7974u);
    put(rt, object + 0x00u, 0x08CC5608u);
    put(rt, object + 0x38u, pair_block);
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x3Cu, body);
    retain_block(rt, ctx, body);
    put(rt, object + 0x40u, at_40);
    const u32 fields = object + 0x44u;
    put(rt, fields, word(rt, source));
    const u32 first_counted = word(rt, source + 4u);
    put(rt, fields + 4u, first_counted);
    retain_block(rt, ctx, first_counted);
    put(rt, fields + 8u, word(rt, source + 8u));
    const u32 second_counted = word(rt, source + 0xCu);
    put(rt, fields + 0xCu, second_counted);
    retain_block(rt, ctx, second_counted);
    call(rt, ctx, 0x08B93CD8u, {object + 0x54u, built_from, frame.at(0u)});
    put(rt, object + 0x64u, 0u);
    put(rt, object + 0x68u, 0u);
    put(rt, object + 0x13Cu, 0u);
    put(rt, object + 0x140u, 0u);
    put(rt, object + 0x144u, 0u);
    put(rt, object + 0x148u, 0u);
    if (flag != 0u) {
        const u32 built = call(rt, ctx, 0x0890AD68u, {object + 0x58u, object + 0x68u, word(rt, object + 0x54u)});
        put(rt, object + 0x64u, built);
    }

    // The block is taken from the holder slot; each temporary is held in the frame slots 0 and 4.
    const u32 block = word(rt, holder_slot);
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    put(rt, frame.at(4u), object);
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    const u32 holder = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, holder + 4u, 1u);
    put(rt, holder + 8u, 1u);
    put(rt, holder + 0u, 0x08CC5648u);
    put(rt, holder + 0xCu, object);
    put(rt, holder + 0x10u, block);
    call(rt, ctx, 0x08B34888u, {block});
    put(rt, block + 0x2Cu, word(rt, block + 0x2Cu) + 1u);
    call(rt, ctx, 0x08B34B24u, {block});
    put(rt, frame.at(8u), holder);
    call(rt, ctx, 0x08B34888u, {block});

    // Three times the block's extra count is released and the block unlocked.
    drop_extra_r2171(rt, ctx, block);
    give(ctx, word(rt, frame.at(8u)));
    if (word(rt, frame.at(8u)) == 0u) call_virtual(rt, ctx, object, 4u, {object});

    call(rt, ctx, 0x08B34888u, {block});
    drop_extra_r2171(rt, ctx, block);

    call(rt, ctx, 0x08BD668Cu, {frame.at(8u), object + 0x20u, object});
    call(rt, ctx, 0x08BD7974u, {word(rt, frame.at(4u))});
    release_block(rt, ctx, word(rt, frame.at(8u)));

    call(rt, ctx, 0x08B34888u, {block});
    drop_extra_r2171(rt, ctx, block);

    release_block(rt, ctx, body);
}

} // namespace st_0890A78C_r2171
} // namespace gt::game

GT_DECOMP(0x0890A78Cu, gt::game::st_0890A78C_r2171::func_0890A78C, gt::ReturnKind::Void);
