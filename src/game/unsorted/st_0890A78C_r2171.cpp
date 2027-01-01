// Structured rewrites of functions from 0890A78C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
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
// a2 (builds +0x54 through 0x08B93CD8), flag flag_word (+0x64 through 0x0890AD68) and t0 (holder whose word is the control
// block), then builds a 0x14-byte holder for the object and releases the block's extra counts; v0: last call.
GT_FUNCTION(0x0890A78Cu, start_resource_load, Void, (Game &game, u32 at_40, Ptr<Object_0889C2C0_2> source, u32 built_from, u32 flag_word, Ptr<Object_0889C2C0_5> holder_slot, Ptr<Object_0890A78C_5> pair)) {
    const u32 flag = flag_word & 0xFFu;
    GT_FRAME(0x40u);
    GT_LOCAL(u32, local_8, 8u);
    Saved saved(game.rt, game.ctx, frame, {{19u, 0x1Cu}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u}, {20u, 0x20u},
                                 {17u, 0x14u}, {16u, 0x10u}, {31u, 0x30u}, {18u, 0x18u}});

    const u32 body = pair->body;
    const u32 pair_block = pair->f0;
    retain_block(game, body);

    const Ptr<Object_08BD668C_2> object = static_cast<u32>(operator_new(game, 0x14Cu));
    Class_08CC3000_construct_2(game, pointer_cast<Object_08AC0640>(object));
    object->f30 = 0x08BD7974u;
    object->method_table = pointer_cast<Object_08BD5ED8_table>(methods_08CC5608);
    object->pair_block = pair_block;
    object->f20 = 0u;
    object->f24 = 0u;
    object->f28 = 0u;
    object->f2C = 0u;
    object->f34 = 0u;
    object->body = body;
    retain_block(game, body);
    object->f40 = at_40;
    const Ptr<Object_0890A78C_fields> fields = address_of(object->f44);
    fields->f0 = source->f0;
    const Ptr<Object_08873ADC_node> first_counted = source->first_counted;
    fields->first_counted = first_counted;
    retain_block(game, first_counted);
    fields->f8 = source->f8;
    const Ptr<Object_08873ADC_node> second_counted = source->second_counted;
    fields->second_counted = second_counted;
    retain_block(game, second_counted);
    String_construct_characters(game, address_of(object->built_string), built_from, frame.at(0u));
    object->f64 = 0u;
    object->f68.f0 = 0u;
    object->f13C = 0u;
    object->f140 = 0u;
    object->f144 = 0u;
    object->f148 = 0u;
    if (flag != 0u) {
        const Ptr<Object_0890AD68> built = open_entry_by_key(game, address_of(object->entry), address_of(object->f68), object->built_string.string_data);
        object->f64 = built;
    }

    // The block is taken from the holder slot; each temporary is held in the frame slots 0 and 4.
    const Ptr<Object_0890A188_user> block = holder_slot->user;
    RecursiveLock_acquire(game, address_of(block->lock));
    block->lock.node.f0 += 1u;
    RecursiveLock_release(game, address_of(block->lock));
    put(game, frame.at(4u), object);
    RecursiveLock_acquire(game, address_of(block->lock));
    block->lock.node.f0 += 1u;
    RecursiveLock_release(game, address_of(block->lock));
    RecursiveLock_acquire(game, address_of(block->lock));
    block->lock.node.f0 += 1u;
    RecursiveLock_release(game, address_of(block->lock));
    const Ptr<Object_08BD5ED8> holder = static_cast<u32>(operator_new(game, 0x14u));
    holder->f4 = 1u;
    holder->f8 = 1u;
    holder->method_table = methods_08CC5648;
    holder->child = object;
    holder->state = block;
    RecursiveLock_acquire(game, address_of(block->lock));
    block->lock.node.f0 += 1u;
    RecursiveLock_release(game, address_of(block->lock));
    local_8 = holder;
    RecursiveLock_acquire(game, address_of(block->lock));

    // Three times the block's extra count is released and the block unlocked.
    drop_extra_r2171(game.rt, game.ctx, block);
    if (local_8 == 0u) call_virtual(game, object, 4u, {object});

    RecursiveLock_acquire(game, address_of(block->lock));
    drop_extra_r2171(game.rt, game.ctx, block);

    assign_weak_pointer_2(game, address_of(local_8), object + 0x20u, object);
    step_resource_load(game, word(game, frame.at(4u)));
    release_block(game, local_8);

    RecursiveLock_acquire(game, address_of(block->lock));
    drop_extra_r2171(game.rt, game.ctx, block);

    release_block(game, body);
}

} // namespace gt::game
