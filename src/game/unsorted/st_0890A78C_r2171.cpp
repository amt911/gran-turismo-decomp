// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0890.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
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

} // namespace st_0890A78C_r2171
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_0890A78C_r2171;

// Counted-pointer constructor of a 0x14C-byte object: retains the counted body of the {block, body} pair (t1),
// allocates and fills the object from a0 (+0x40), a1 (four words at +0x44, counted ones at +4/+0xC retained),
// a2 (builds +0x54 through 0x08B93CD8), flag a3 (+0x64 through 0x0890AD68) and t0 (holder whose word is the control
// block), then builds a 0x14-byte holder for the object and releases the block's extra counts; v0: last call.
GT_FUNCTION(0x0890A78Cu, func_0890A78C, Void, (Game &game, u32 at_40, u32 source, u32 built_from, u32 a3, u32 holder_slot, u32 pair)) {
    const u32 flag = a3 & 0xFFu;
    Frame frame(game, 0x40u);
    Saved saved(game.rt, game.ctx, frame, {{19u, 0x1Cu}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                 {17u, 0x14u}, {16u, 0x10u}, {31u, 0x30u}, {18u, 0x18u}});

    const u32 body = word(game, pair + 4u);
    const u32 pair_block = word(game, pair);
    retain_block(game, body);

    const u32 object = static_cast<u32>(func_08B62344(game, 0x14Cu));
    func_08AC0640(game, object);
    put(game, object + 0x30u, 0x08BD7974u);
    put(game, object + 0x00u, 0x08CC5608u);
    put(game, object + 0x38u, pair_block);
    put(game, object + 0x20u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x2Cu, 0u);
    put(game, object + 0x34u, 0u);
    put(game, object + 0x3Cu, body);
    retain_block(game, body);
    put(game, object + 0x40u, at_40);
    const u32 fields = object + 0x44u;
    put(game, fields, word(game, source));
    const u32 first_counted = word(game, source + 4u);
    put(game, fields + 4u, first_counted);
    retain_block(game, first_counted);
    put(game, fields + 8u, word(game, source + 8u));
    const u32 second_counted = word(game, source + 0xCu);
    put(game, fields + 0xCu, second_counted);
    retain_block(game, second_counted);
    func_08B93CD8(game, object + 0x54u, built_from, frame.at(0u));
    put(game, object + 0x64u, 0u);
    put(game, object + 0x68u, 0u);
    put(game, object + 0x13Cu, 0u);
    put(game, object + 0x140u, 0u);
    put(game, object + 0x144u, 0u);
    put(game, object + 0x148u, 0u);
    if (flag != 0u) {
        const u32 built = func_0890AD68(game, object + 0x58u, object + 0x68u, word(game, object + 0x54u));
        put(game, object + 0x64u, built);
    }

    // The block is taken from the holder slot; each temporary is held in the frame slots 0 and 4.
    const u32 block = word(game, holder_slot);
    func_08B34888(game, block);
    put(game, block + 0x2Cu, word(game, block + 0x2Cu) + 1u);
    func_08B34B24(game, block);
    put(game, frame.at(4u), object);
    func_08B34888(game, block);
    put(game, block + 0x2Cu, word(game, block + 0x2Cu) + 1u);
    func_08B34B24(game, block);
    func_08B34888(game, block);
    put(game, block + 0x2Cu, word(game, block + 0x2Cu) + 1u);
    func_08B34B24(game, block);
    const u32 holder = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, holder + 4u, 1u);
    put(game, holder + 8u, 1u);
    put(game, holder + 0u, 0x08CC5648u);
    put(game, holder + 0xCu, object);
    put(game, holder + 0x10u, block);
    func_08B34888(game, block);
    put(game, block + 0x2Cu, word(game, block + 0x2Cu) + 1u);
    func_08B34B24(game, block);
    put(game, frame.at(8u), holder);
    func_08B34888(game, block);

    // Three times the block's extra count is released and the block unlocked.
    drop_extra_r2171(game.rt, game.ctx, block);
    if (word(game, frame.at(8u)) == 0u) call_virtual(game, object, 4u, {object});

    func_08B34888(game, block);
    drop_extra_r2171(game.rt, game.ctx, block);

    func_08BD668C(game, frame.at(8u), object + 0x20u, object);
    func_08BD7974(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(8u)));

    func_08B34888(game, block);
    drop_extra_r2171(game.rt, game.ctx, block);

    release_block(game, body);
}

} // namespace gt::game
