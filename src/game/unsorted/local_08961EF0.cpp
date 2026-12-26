// Functions that share the helpers of this file.
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Takes one more reference of the owner (count at +0x2C); the caller holds the owner's lock.
void add_owner_reference(Game &game, u32 owner) {
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) + 1u);
    func_08B34B24(game, owner);
}

// Drops one owner reference under the owner's lock (taken by the caller); the last one tears the owner down.
void drop_owner_reference(Game &game, u32 owner) {
    if (word(game, owner + 0x2Cu) == 0u) {
        func_08B34B24(game, owner);
        const u32 slot = owner + 0x34u;
        const u32 target = word(game, slot + 0x4u);
        if (target != 0u) {
            call_virtual(game, target, 0u, {target, word(game, owner + 0x34u)});
            put(game, slot + 0x4u, 0u);
            put(game, owner + 0x34u, 0u);
        }
        func_08B28BE0(game);
        func_08B64654(game, owner);
        return;
    }
    u32 deleter = 0u;
    u32 object = 0u;
    put(game, owner + 0x2Cu, word(game, owner + 0x2Cu) - 1u);
    if (word(game, owner + 0x2Cu) == 0u) {
        const u32 held = word(game, owner + 0x34u);
        if (held != 0u) {
            deleter = word(game, owner + 0x38u);
            object = held;
            put(game, owner + 0x34u, 0u);
            put(game, owner + 0x38u, 0u);
        }
        if (u8_at(game, owner + 0x30u) != 0u) func_08B34C1C(game, owner);
    }
    func_08B34B24(game, owner);
    if (object != 0u) call_virtual(game, object, 0x8u, {object});
    if (deleter != 0u) call_virtual(game, deleter, 0u, {deleter, object});
}

} // namespace

// Constructs a 0x88-byte job from the source record and the context, wraps it in a counted handle, hands it to the owner's
// queue under the owner's lock and drops the local references. A ninth argument on the stack points to a counted pair.
GT_FUNCTION(0x08961EF0u, func_08961EF0, Void, (Game &game, u32 source, u32 name, u32 word_a2, u32 word_a3,
            u32 value_58, u32 value_5c, u32 value_60, u32 value_64)) {
    Frame frame(game, 0x50u);
    const u32 pair_argument = word(game, frame.at(0x50u));
    const u32 counted = word(game, pair_argument + 0x4u);
    put(game, frame.at(0x10u), word_a2);
    put(game, frame.at(0x14u), word_a3);
    const u32 first = word(game, pair_argument);
    retain_block(game, counted);

    const u32 job = static_cast<u32>(func_08B62344(game, 0x88u));
    func_08AC0640(game, job);
    put(game, job + 0x30u, 0x08BE2F7Cu);
    put(game, job, 0x08CC6868u);
    put(game, job + 0x38u, first);
    put(game, job + 0x20u, 0u);
    put(game, job + 0x24u, 0u);
    put(game, job + 0x28u, 0u);
    put(game, job + 0x2Cu, 0u);
    put(game, job + 0x34u, 0u);
    put(game, job + 0x3Cu, counted);
    retain_block(game, counted);

    put(game, job + 0x40u, word(game, source));
    const u32 shared_a = word(game, source + 0x4u);
    put(game, job + 0x44u, shared_a);
    retain_block(game, shared_a);
    put(game, job + 0x48u, word(game, source + 0x8u));
    const u32 shared_b = word(game, source + 0xCu);
    put(game, job + 0x4Cu, shared_b);
    retain_block(game, shared_b);

    func_08B93CD8(game, job + 0x50u, name, frame.at(0u));
    put(game, job + 0x58u, value_58);
    put(game, job + 0x54u, word(game, frame.at(0x10u)));
    put(game, job + 0x5Cu, value_5c);
    put(game, job + 0x60u, value_60);
    put(game, job + 0x64u, value_64);
    put(game, job + 0x70u, 0u);
    put(game, job + 0x74u, 0u);
    put(game, job + 0x78u, 0u);
    put(game, job + 0x7Cu, 0u);
    put(game, job + 0x80u, 0u);
    put(game, job + 0x84u, 0u);
    const u32 owner = word(game, word(game, frame.at(0x14u)));

    func_08B34888(game, owner);
    add_owner_reference(game, owner);
    put(game, frame.at(0x4u), job);
    func_08B34888(game, owner);
    add_owner_reference(game, owner);
    func_08B34888(game, owner);
    add_owner_reference(game, owner);

    const u32 handle = static_cast<u32>(func_08B62344(game, 0x14u));
    put(game, handle + 0x4u, 1u);
    put(game, handle + 0x8u, 1u);
    put(game, handle, 0x08CC68A8u);
    put(game, handle + 0xCu, job);
    put(game, handle + 0x10u, owner);
    func_08B34888(game, owner);
    add_owner_reference(game, owner);
    put(game, frame.at(0x8u), handle);
    func_08B34888(game, owner);

    drop_owner_reference(game, owner);
    if (word(game, frame.at(0x8u)) == 0u) call_virtual(game, job, 0x4u, {job});

    func_08B34888(game, owner);
    drop_owner_reference(game, owner);

    func_08BE079C(game, frame.at(0x8u), job + 0x20u, job);
    func_08BE2F7C(game, word(game, frame.at(0x4u)));
    release_block(game, word(game, frame.at(0x8u)));

    func_08B34888(game, owner);
    drop_owner_reference(game, owner);

    release_block(game, counted);
}

} // namespace gt::game
