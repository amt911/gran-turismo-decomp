// Structured rewrites of functions from 08BC9A34 on, in address order (each was a register-style body before; same address, same behaviour).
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

// Builds a shared 0xA4-byte object with two names formatted from (name_a, name_b) and returns out, which receives
// {object, control block}. a0 = out, a1 = word for +0x38, a2/a3 = the name sources, t0 = pointer to the holder.
void func_08BC9A34(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner_word = argument(ctx, 1);
    const u32 name_a = argument(ctx, 2);
    const u32 name_b = argument(ctx, 3);
    const u32 holder_slot = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xA4u});
    call(rt, ctx, 0x08AC0640u, {object});
    init_object_658(rt, object, 0x08CC5200u, 0x08BC7ED8u, owner_word);
    const u32 first_name = call(rt, ctx, 0x089312DCu, {name_a, name_b});
    call(rt, ctx, guest::snprintf, {object + 0x3Cu, 0x20u, 0x08CA0F38u, first_name});
    const u32 second_name = call(rt, ctx, 0x089312DCu, {name_a, name_b});
    call(rt, ctx, guest::snprintf, {object + 0x5Cu, 0x20u, 0x08CA0F40u, second_name});
    share_object_658(rt, ctx, out, object, word(rt, holder_slot), 0x08CC5240u, 0x08BBD79Cu);
}

// Constructor: the object (a0) gets a new 0x2C-byte block of ten parts with their default factors, is bound to it by
// 0x08BC5E74 and is flagged ready at +8. Returns the object.
void func_08BCBDF4(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = call(rt, ctx, 0x08B62344u, {0x2Cu});
    call(rt, ctx, 0x08BCBD68u, {block});
    call(rt, ctx, 0x08BCBCDCu, {block + 0x4u});
    call(rt, ctx, 0x08BCBBECu, {block + 0x8u});
    call(rt, ctx, 0x08BCBAFCu, {block + 0xCu});
    call(rt, ctx, 0x08BCBA0Cu, {block + 0x10u});
    call(rt, ctx, 0x08BCB91Cu, {block + 0x14u});
    call(rt, ctx, 0x08BCB82Cu, {block + 0x18u});
    call(rt, ctx, 0x08BCB73Cu, {block + 0x1Cu});
    call(rt, ctx, 0x08BCB64Cu, {block + 0x20u});
    call(rt, ctx, 0x08BCB55Cu, {block + 0x24u});
    put_float(rt, block, 1.0f);
    put_float(rt, block + 0x20u, 0.5f);
    put_float(rt, block + 0x24u, 0.1f);
    put_float(rt, block + 0x4u, 0.5f);
    put_float(rt, block + 0x8u, 0.5f);
    put_float(rt, block + 0xCu, 0.1f);
    put_float(rt, block + 0x10u, 0.5f);
    put_float(rt, block + 0x14u, 0.1f);
    put_float(rt, block + 0x18u, 0.5f);
    put_float(rt, block + 0x1Cu, 0.1f);
    put(rt, block + 0x28u, 0u);
    put(rt, object, 0u);
    put(rt, object + 0x4u, 0u);
    put8(rt, object + 0x8u, 0u);
    call(rt, ctx, 0x08BC5E74u, {object, block, 0u});
    put8(rt, object + 0x8u, 1u);
    give(ctx, object);
}

// Calls 0x08961928 with a copy of the shared pair pointed to by t1 (a0-a3 and t0 are passed on, reordered), holding a
// reference for the duration of the call.
void func_08BCF9E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    const u32 third = argument(ctx, 2);
    const u32 fourth = argument(ctx, 3);
    const u32 fifth = argument(ctx, 4);
    const u32 pair = argument(ctx, 5);
    GuestFrame frame(ctx, 0x20u);
    const u32 block = word(rt, pair + 4u);
    const u32 value = word(rt, pair);
    put(rt, frame.at(4u), block);
    put(rt, frame.at(0u), value);
    give(ctx, value);
    retain_block(rt, ctx, block);
    call(rt, ctx, 0x08961928u, {second, third, 0x088FEFC0u, first, fourth, fifth, frame.at(0u)});
    release_block(rt, ctx, word(rt, frame.at(4u)));
}

// Builds a shared 0xA4-byte object with two strings copied from a2 and a3 and returns out, which receives
// {object, control block}. a0 = out, a1 = word for +0x38, t0 = pointer to the holder.
void func_08BD25E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 owner_word = argument(ctx, 1);
    const u32 first_text = argument(ctx, 2);
    const u32 second_text = argument(ctx, 3);
    const u32 holder_slot = argument(ctx, 4);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xA4u});
    call(rt, ctx, 0x08AC0640u, {object});
    init_object_658(rt, object, 0x08CC53A0u, 0x08BD0C84u, owner_word);
    call(rt, ctx, 0x08B7BB6Cu, {object + 0x3Cu, first_text});
    call(rt, ctx, 0x08B7BB6Cu, {object + 0x5Cu, second_text});
    share_object_658(rt, ctx, out, object, word(rt, holder_slot), 0x08CC53E0u, 0x08BCF958u);
}

// Constructor: a0 = object, a1 = word for +4, a2 = byte for +0x14, t0/t1 = words for +0xC and +0x10. Sets bit 16 and
// clears bit 17 of the flags word at +0x14.
void func_08BD3650(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put8(rt, object + 0x14u, argument(ctx, 2));
    put8(rt, object + 0x15u, 0u);
    const u32 flags = word(rt, object + 0x14u);
    put(rt, object, 0x08CC54A8u);
    put(rt, object + 0x4u, argument(ctx, 1));
    put(rt, object + 0xCu, argument(ctx, 4));
    put(rt, object + 0x10u, argument(ctx, 5));
    put(rt, object + 0x14u, with_bit_field(flags | 0x10000u, 0u, 17u, 1u));
    put(rt, object + 0x18u, 0u);
    give(ctx, 0x08CC54A8u);
}

// Constructor: a0 = object, a1 = word for +4, a2 = byte for +0x24, t0 = five words copied to +0xC, t1 = word for +0x20.
// Sets bit 16 and clears bit 17 of the flags word at +0x24.
void func_08BD3F30(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 4);
    put(rt, object, 0x08CC54E0u);
    put(rt, object + 0x4u, argument(ctx, 1));
    const u32 word_4 = word(rt, source + 0x10u);
    const u32 word_0 = word(rt, source);
    const u32 word_1 = word(rt, source + 0x4u);
    const u32 word_2 = word(rt, source + 0x8u);
    const u32 word_3 = word(rt, source + 0xCu);
    put8(rt, object + 0x24u, argument(ctx, 2));
    put8(rt, object + 0x25u, 0u);
    const u32 flags = word(rt, object + 0x24u);
    put(rt, object + 0xCu, word_0);
    put(rt, object + 0x10u, word_1);
    put(rt, object + 0x14u, word_2);
    put(rt, object + 0x18u, word_3);
    put(rt, object + 0x1Cu, word_4);
    put(rt, object + 0x20u, argument(ctx, 5));
    put(rt, object + 0x24u, with_bit_field(flags | 0x10000u, 0u, 17u, 1u));
    put(rt, object + 0x28u, 0u);
    give(ctx, 0x10000u);
}

} // namespace st_08BC9A34
} // namespace gt::game

GT_DECOMP(0x08BC9A34u, gt::game::st_08BC9A34::func_08BC9A34, gt::ReturnKind::Word);
GT_DECOMP(0x08BCBDF4u, gt::game::st_08BC9A34::func_08BCBDF4, gt::ReturnKind::Word);
GT_DECOMP(0x08BCF9E4u, gt::game::st_08BC9A34::func_08BCF9E4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD25E4u, gt::game::st_08BC9A34::func_08BD25E4, gt::ReturnKind::Word);
GT_DECOMP(0x08BD3650u, gt::game::st_08BC9A34::func_08BD3650, gt::ReturnKind::Word);
GT_DECOMP(0x08BD3F30u, gt::game::st_08BC9A34::func_08BD3F30, gt::ReturnKind::Word);
