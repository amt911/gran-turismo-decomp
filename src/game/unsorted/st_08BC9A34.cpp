// Structured rewrites of functions from 08BC9A34 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/08B2.hpp"
#include "gt/globals/08CA0.hpp"
#include "gt/globals/08CC5.hpp"
#include "gt/types/0896.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BC.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/shared.hpp"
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
static void init_object_658(Game &game, u32 object, u32 table, u32 callback, u32 owner_word) {
    put(game, object + 0x20u, 0u);
    put(game, object + 0x24u, 0u);
    put(game, object, table);
    put(game, object + 0x30u, callback);
    put(game, object + 0x38u, owner_word);
    put(game, object + 0x28u, 0u);
    put(game, object + 0x2Cu, 0u);
    put(game, object + 0x34u, 0u);
    put(game, object + 0x80u, 0u);
    put(game, object + 0x84u, 0u);
    put(game, object + 0x88u, 0u);
    put(game, object + 0x8Cu, 0u);
    put(game, object + 0x94u, 0u);
    put(game, object + 0x98u, 0u);
    put(game, object + 0x9Cu, 0u);
    put(game, object + 0xA0u, 0u);
}

// Adds one use to the holder (count at +0x2C) under its lock.
static void add_use_658(Game &game, u32 holder) {
    call_address(game, 0x08B34888u, {holder});
    const u32 uses = word(game, holder + 0x2Cu) + 1u;
    put(game, holder + 0x2Cu, uses);
    low_word_before(game, uses);
    RecursiveLock_release(game, holder);
}

// Drops one use of the holder under its lock. The last use releases what it keeps at +0x34 / +0x38; a holder that had no
// use left is torn down instead.
static void drop_use_658(Game &game, u32 holder) {
    call_address(game, 0x08B34888u, {holder});
    const u32 uses = word(game, holder + 0x2Cu);
    if (uses == 0u) {
        low_word_before(game, 0u);
        RecursiveLock_release(game, holder);
        const u32 deleter = word(game, holder + 0x38u);
        if (deleter != 0u) {
            call_virtual(game, deleter, 0u, {deleter, word(game, holder + 0x34u)});
            put(game, holder + 0x38u, 0u);
            put(game, holder + 0x34u, 0u);
        }
        func_08B28BE0(game);
        operator_delete(game, holder);
        return;
    }
    u32 kept = 0u;
    u32 deleter = 0u;
    put(game, holder + 0x2Cu, uses - 1u);
    if (word(game, holder + 0x2Cu) == 0u) {
        const u32 value = word(game, holder + 0x34u);
        if (value != 0u) {
            deleter = word(game, holder + 0x38u);
            kept = value;
            put(game, holder + 0x34u, 0u);
            put(game, holder + 0x38u, 0u);
        }
        const u32 flag = u8_at(game, holder + 0x30u);
        low_word_before(game, flag);
        if (flag != 0u) pulse_first_waiter(game, holder);
    } else {
        low_word_before(game, uses - 1u);
    }
    RecursiveLock_release(game, holder);
    if (kept != 0u) call_virtual(game, kept, 8u, {kept});
    if (deleter != 0u) call_virtual(game, deleter, 0u, {deleter, kept});
}

// Stores {object, control block} into the pair at out, the control block holding the holder, and hands the object's +0x20
// part to attach. The holder's use count is raised and dropped around it.
static void share_object_658(Game &game, u32 out, u32 object, u32 holder, u32 control_table,
                             u32 attach) {
    add_use_658(game, holder);
    put(game, out, object);
    add_use_658(game, holder);
    add_use_658(game, holder);
    const u32 control = operator_new(game, 0x14u);
    put(game, control + 4u, 1u);
    put(game, control + 8u, 1u);
    put(game, control, control_table);
    put(game, control + 0xCu, object);
    put(game, control + 0x10u, holder);
    add_use_658(game, holder);
    put(game, out + 4u, control);
    drop_use_658(game, holder);
    const u32 stored = word(game, out + 4u);
    low_word_before(game, stored);
    if (stored == 0u) call_virtual(game, object, 4u, {object});
    drop_use_658(game, holder);
    call_address(game, attach, {out + 4u, object + 0x20u, object});
    drop_use_658(game, holder);
    low_word_before(game, out);
}

} // namespace

} // namespace st_08BC9A34
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BC9A34;

// Builds a shared 0xA4-byte object with two names formatted from (name_a, name_b) and returns out, which receives
// {object, control block}. a0 = out, a1 = word for +0x38, a2/a3 = the name sources, t0 = pointer to the holder.
GT_FUNCTION(0x08BC9A34u, make_shared_named_object, Void, (Game &game, u32 out, Ptr<Object_088FC794> owner_word, u32 name_a, u32 name_b, Ptr<u32> holder_slot)) {
    GT_FRAME(0x30u);
    const u32 object = static_cast<u32>(operator_new(game, 0xA4u));
    Class_08CC3000_construct_2(game, object);
    init_object_658(game, object, methods_08CC5200, 0x08BC7ED8u, owner_word);
    const u32 first_name = get_database_string_for_key(game, name_a, name_b);
    gt_libc_snprintf(game, object + 0x3Cu, 0x20u, text_08CA0F38, first_name);
    const u32 second_name = get_database_string_for_key(game, name_a, name_b);
    gt_libc_snprintf(game, object + 0x5Cu, 0x20u, text_08CA0F40, second_name);
    share_object_658(game, out, object, *holder_slot, methods_08CC5240, 0x08BBD79Cu);
}

// Constructor: the object (a0) gets a new 0x2C-byte block of ten parts with their default factors, is bound to it by
// 0x08BC5E74 and is flagged ready at +8. Returns the object.
GT_FUNCTION(0x08BCBDF4u, Class_08CC4560_construct, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BCBDF4_block> block = static_cast<u32>(operator_new(game, 0x2Cu));
    init_static_plain_once_2(game);
    init_4_byte_static_object(game);
    init_8_byte_static_object(game);
    init_12_byte_static_object(game);
    init_16_byte_static_object(game);
    init_20byte_static_object(game);
    init_24byte_static_object(game);
    init_28byte_static_object(game);
    init_32byte_static_object(game);
    init_36byte_static_object(game);
    block->f0 = 1.0f;
    block->f20 = 0.5f;
    block->f24 = 0.1f;
    block->f4 = 0.5f;
    block->f8 = 0.5f;
    block->fC = 0.1f;
    block->f10 = 0.5f;
    block->f14 = 0.1f;
    block->f18 = 0.5f;
    block->f1C = 0.1f;
    block->f28 = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08BC5E74(game, object, block, 0u);
    object->f8 = 1u;
    return object;
}

// Calls 0x08961928 with a copy of the shared pair pointed to by t1 (a0-a3 and t0 are passed on, reordered), holding a
// reference for the duration of the call.
GT_FUNCTION(0x08BCF9E4u, create_load_task_holding_block, Void, (Game &game, u32 first, Ptr<Object_088D8B20_1> second, u32 third, Ptr<Object_0889C2C0_5> fourth, u32 fifth, Ptr<Object_08BCF9E4_5> pair)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_08961928_6, local_0, 0u);
    const u32 block = pair->block;
    const u32 value = pair->f0;
    local_0.body = block;
    local_0.block = value;
    retain_block(game, block);
    create_and_step_load_task(game, second, third, 0x088FEFC0u, first, fourth, fifth, &local_0);
    release_block(game, local_0.body);
}

// Constructor: `word_4` goes to +4, `byte_14` to +0x14, `word_c` and `word_10` to +0xC and +0x10. Sets bit 16 and
// clears bit 17 of the flags word at +0x14.
GT_FUNCTION(0x08BD3650u, Class_08CC54A8_construct, Void, (Game &game, Ptr<Object_08BD2DF4> object, Ptr<Object_08AF7FF8_1> word_4, u32 byte_14, u32, u32 word_c, u32 word_10)) {
    put8(game, object + 0x14u, byte_14);
    put8(game, object + 0x15u, 0u);
    const u32 flags = object->flags;
    object->method_table = methods_08CC54A8;
    object->holder = word_4;
    object->fC = word_c;
    object->kind = word_10;
    object->flags = with_bit_field(flags | 0x10000u, 0u, 17u, 1u);
    object->weight = 0.0f;
}

// Constructor: `word_4_value` goes to +4, `byte_24` to +0x24, the five words of `source` to +0xC, `word_20` to +0x20.
// Sets bit 16 and clears bit 17 of the flags word at +0x24.
GT_FUNCTION(0x08BD3F30u, Class_08CC54E0_construct, Void, (Game &game, Ptr<Object_08BD343C> object, Ptr<Object_08AF7FF8_1> word_4_value, u32 byte_24, u32, Ptr<Object_08BD3F30_4> source, u32 word_20)) {
    object->method_table = methods_08CC54E0;
    object->holder = word_4_value;
    const u32 word_4 = source->f10;
    const u32 word_0 = source->f0;
    const u32 word_1 = source->f4;
    const u32 word_2 = source->f8;
    const u32 word_3 = source->fC;
    put8(game, object + 0x24u, byte_24);
    put8(game, object + 0x25u, 0u);
    const u32 flags = object->flags;
    object->list.child = word_0;
    bits(object->list.x) = word_1;
    bits(object->list.y) = word_2;
    bits(object->list.z) = word_3;
    object->list.table = word_4;
    object->kind = word_20;
    object->flags = with_bit_field(flags | 0x10000u, 0u, 17u, 1u);
    object->weight = 0.0f;
}

} // namespace gt::game
