// Structured rewrites of functions from 08BC9A34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0893.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BC.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BC9A34 {

using namespace gt::game::structured;

namespace {

// Zeroes a new 0xA4-byte shared object and sets its table, its callback and its owner word at +0x38.
static void init_object_658(Runtime &rt, u32 object, u32 table, u32 callback, u32 owner_word) {
    put(rt, object + 0x20u, 0u);
    put(rt, object + 0x24u, 0u);
    put(rt, object, table);
    put(rt, object + 0x30u, callback);
    put(rt, object + 0x38u, owner_word);
    put(rt, object + 0x28u, 0u);
    put(rt, object + 0x2Cu, 0u);
    put(rt, object + 0x34u, 0u);
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x88u, 0u);
    put(rt, object + 0x8Cu, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x98u, 0u);
    put(rt, object + 0x9Cu, 0u);
    put(rt, object + 0xA0u, 0u);
}

// Adds one use to the holder (count at +0x2C) under its lock.
static void add_use_658(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x08B34888u, {holder});
    const u32 uses = word(rt, holder + 0x2Cu) + 1u;
    put(rt, holder + 0x2Cu, uses);
    give(ctx, uses);
    call(rt, ctx, 0x08B34B24u, {holder});
}

// Drops one use of the holder under its lock. The last use releases what it keeps at +0x34 / +0x38; a holder that had no
// use left is torn down instead.
static void drop_use_658(Runtime &rt, AllegrexContext &ctx, u32 holder) {
    call(rt, ctx, 0x08B34888u, {holder});
    const u32 uses = word(rt, holder + 0x2Cu);
    if (uses == 0u) {
        give(ctx, 0u);
        call(rt, ctx, 0x08B34B24u, {holder});
        const u32 deleter = word(rt, holder + 0x38u);
        if (deleter != 0u) {
            call_virtual(rt, ctx, deleter, 0u, {deleter, word(rt, holder + 0x34u)});
            put(rt, holder + 0x38u, 0u);
            put(rt, holder + 0x34u, 0u);
        }
        call(rt, ctx, 0x08B28BE0u, {holder});
        call(rt, ctx, 0x08B64654u, {holder});
        return;
    }
    u32 kept = 0u;
    u32 deleter = 0u;
    put(rt, holder + 0x2Cu, uses - 1u);
    if (word(rt, holder + 0x2Cu) == 0u) {
        const u32 value = word(rt, holder + 0x34u);
        if (value != 0u) {
            deleter = word(rt, holder + 0x38u);
            kept = value;
            put(rt, holder + 0x34u, 0u);
            put(rt, holder + 0x38u, 0u);
        }
        const u32 flag = u8_at(rt, holder + 0x30u);
        give(ctx, flag);
        if (flag != 0u) call(rt, ctx, 0x08B34C1Cu, {holder});
    } else {
        give(ctx, uses - 1u);
    }
    call(rt, ctx, 0x08B34B24u, {holder});
    if (kept != 0u) call_virtual(rt, ctx, kept, 8u, {kept});
    if (deleter != 0u) call_virtual(rt, ctx, deleter, 0u, {deleter, kept});
}

// Stores {object, control block} into the pair at out, the control block holding the holder, and hands the object's +0x20
// part to attach. The holder's use count is raised and dropped around it.
static void share_object_658(Runtime &rt, AllegrexContext &ctx, u32 out, u32 object, u32 holder, u32 control_table,
                             u32 attach) {
    add_use_658(rt, ctx, holder);
    put(rt, out, object);
    add_use_658(rt, ctx, holder);
    add_use_658(rt, ctx, holder);
    const u32 control = call(rt, ctx, 0x08B62344u, {0x14u});
    put(rt, control + 4u, 1u);
    put(rt, control + 8u, 1u);
    put(rt, control, control_table);
    put(rt, control + 0xCu, object);
    put(rt, control + 0x10u, holder);
    add_use_658(rt, ctx, holder);
    put(rt, out + 4u, control);
    drop_use_658(rt, ctx, holder);
    const u32 stored = word(rt, out + 4u);
    give(ctx, stored);
    if (stored == 0u) call_virtual(rt, ctx, object, 4u, {object});
    drop_use_658(rt, ctx, holder);
    call(rt, ctx, attach, {out + 4u, object + 0x20u, object});
    drop_use_658(rt, ctx, holder);
    give(ctx, out);
}

} // namespace

} // namespace st_08BC9A34
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC9A34;

// Builds a shared 0xA4-byte object with two names formatted from (name_a, name_b) and returns out, which receives
// {object, control block}. a0 = out, a1 = word for +0x38, a2/a3 = the name sources, t0 = pointer to the holder.
GT_FUNCTION(0x08BC9A34u, func_08BC9A34, Void, (Game &game, u32 out, u32 owner_word, u32 name_a, u32 name_b, u32 holder_slot)) {
    Frame frame(game, 0x30u);
    const u32 object = static_cast<u32>(func_08B62344(game, 0xA4u));
    func_08AC0640(game, object);
    init_object_658(game, object, 0x08CC5200u, 0x08BC7ED8u, owner_word);
    const u32 first_name = func_089312DC(game, name_a, name_b);
    gt_libc_snprintf(game, object + 0x3Cu, 0x20u, 0x08CA0F38u, first_name);
    const u32 second_name = func_089312DC(game, name_a, name_b);
    gt_libc_snprintf(game, object + 0x5Cu, 0x20u, 0x08CA0F40u, second_name);
    share_object_658(game.rt, game.ctx, out, object, word(game, holder_slot), 0x08CC5240u, 0x08BBD79Cu);
}

// Constructor: the object (a0) gets a new 0x2C-byte block of ten parts with their default factors, is bound to it by
// 0x08BC5E74 and is flagged ready at +8. Returns the object.
GT_FUNCTION(0x08BCBDF4u, func_08BCBDF4, Word, (Game &game, u32 object)) {
    Frame frame(game, 0x10u);
    const u32 block = static_cast<u32>(func_08B62344(game, 0x2Cu));
    func_08BCBD68(game);
    func_08BCBCDC(game);
    func_08BCBBEC(game);
    func_08BCBAFC(game);
    func_08BCBA0C(game);
    func_08BCB91C(game);
    func_08BCB82C(game);
    func_08BCB73C(game);
    func_08BCB64C(game);
    func_08BCB55C(game);
    put_float(game, block, 1.0f);
    put_float(game, block + 0x20u, 0.5f);
    put_float(game, block + 0x24u, 0.1f);
    put_float(game, block + 0x4u, 0.5f);
    put_float(game, block + 0x8u, 0.5f);
    put_float(game, block + 0xCu, 0.1f);
    put_float(game, block + 0x10u, 0.5f);
    put_float(game, block + 0x14u, 0.1f);
    put_float(game, block + 0x18u, 0.5f);
    put_float(game, block + 0x1Cu, 0.1f);
    put(game, block + 0x28u, 0u);
    put(game, object, 0u);
    put(game, object + 0x4u, 0u);
    put8(game, object + 0x8u, 0u);
    func_08BC5E74(game, object, block, 0u);
    put8(game, object + 0x8u, 1u);
    return object;
}

// Calls 0x08961928 with a copy of the shared pair pointed to by t1 (a0-a3 and t0 are passed on, reordered), holding a
// reference for the duration of the call.
GT_FUNCTION(0x08BCF9E4u, func_08BCF9E4, Void, (Game &game, u32 first, u32 second, u32 third, u32 fourth, u32 fifth, u32 pair)) {
    Frame frame(game, 0x20u);
    const u32 block = word(game, pair + 4u);
    const u32 value = word(game, pair);
    put(game, frame.at(4u), block);
    put(game, frame.at(0u), value);
    retain_block(game, block);
    func_08961928(game, second, third, 0x088FEFC0u, first, fourth, fifth, frame.at(0u));
    release_block(game, word(game, frame.at(4u)));
}

// Constructor: a0 = object, a1 = word for +4, a2 = byte for +0x14, t0/t1 = words for +0xC and +0x10. Sets bit 16 and
// clears bit 17 of the flags word at +0x14.
GT_FUNCTION(0x08BD3650u, func_08BD3650, Void, (Game &game, u32 object, u32 a1, u32 a2, u32, u32 a4, u32 a5)) {
    put8(game, object + 0x14u, a2);
    put8(game, object + 0x15u, 0u);
    const u32 flags = word(game, object + 0x14u);
    put(game, object, 0x08CC54A8u);
    put(game, object + 0x4u, a1);
    put(game, object + 0xCu, a4);
    put(game, object + 0x10u, a5);
    put(game, object + 0x14u, with_bit_field(flags | 0x10000u, 0u, 17u, 1u));
    put(game, object + 0x18u, 0u);
}

// Constructor: a0 = object, a1 = word for +4, a2 = byte for +0x24, t0 = five words copied to +0xC, t1 = word for +0x20.
// Sets bit 16 and clears bit 17 of the flags word at +0x24.
GT_FUNCTION(0x08BD3F30u, func_08BD3F30, Void, (Game &game, u32 object, u32 a1, u32 a2, u32, u32 source, u32 a5)) {
    put(game, object, 0x08CC54E0u);
    put(game, object + 0x4u, a1);
    const u32 word_4 = word(game, source + 0x10u);
    const u32 word_0 = word(game, source);
    const u32 word_1 = word(game, source + 0x4u);
    const u32 word_2 = word(game, source + 0x8u);
    const u32 word_3 = word(game, source + 0xCu);
    put8(game, object + 0x24u, a2);
    put8(game, object + 0x25u, 0u);
    const u32 flags = word(game, object + 0x24u);
    put(game, object + 0xCu, word_0);
    put(game, object + 0x10u, word_1);
    put(game, object + 0x14u, word_2);
    put(game, object + 0x18u, word_3);
    put(game, object + 0x1Cu, word_4);
    put(game, object + 0x20u, a5);
    put(game, object + 0x24u, with_bit_field(flags | 0x10000u, 0u, 17u, 1u));
    put(game, object + 0x28u, 0u);
}

} // namespace gt::game
