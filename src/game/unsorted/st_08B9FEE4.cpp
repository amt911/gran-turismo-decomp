// Structured rewrites of functions from 08B9FEE4 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08D74.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/088B.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0887.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B9FEE4 {

using namespace gt::game::structured;

namespace {

// The slot release shared by 0x08BA3EEC and 0x08BA68F0. The slot not selected by the byte at object+0x25 takes the
// {value, block} pair at `source`; the block it held loses a use, and the temporary use taken on the new one is dropped.
static void assign_spare_slot_432(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    u32 last_table = 0u;
    u32 last_block = 0u;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 slot = object + (1u - u8_at(rt, object + 0x25u)) * 8u + 0x14u;
        const u32 block = word(rt, source + 4u);
        const u32 value = word(rt, source);
        give(ctx, 1u);
        retain_block(rt, ctx, block);
        const u32 previous = word(rt, slot + 4u);
        give(ctx, previous);
        put(rt, slot, value);
        if (block != previous) {
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, slot + 4u));
            put(rt, slot + 4u, block);
        }
        if (block == 0u || !count_down(rt, ctx, block + 4u)) return;
        call_virtual(rt, ctx, block, 8u, {block});
        if (!count_down(rt, ctx, block + 8u)) return;
        last_block = block;
        last_table = word(rt, block);
    }
    // The destroy function is a tail call, made with the frame already closed.
    give(ctx, last_table);
    tail_call(ctx, word(rt, last_table + 0xCu), {last_block});
}

} // namespace

} // namespace st_08B9FEE4
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B9FEE4;

// Constructor of the object in a0: allocates and builds a 0x14-byte item, hands it to 0x08B9D5B4 and marks the byte at +8. Returns the object.
GT_FUNCTION(0x08B9FEE4u, Class_08CC0BF8_construct, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9FEE4_item> item = static_cast<u32>(operator_new(game, 0x14u));
    func_08B9FE44(game);
    item->f10 = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08B9D5B4(game, object, item, 0u);
    object->f8 = 1u;
    return object;
}

// Constructor of the object in a0: allocates and builds an 8-byte item, hands it to 0x08B9E774 and marks the byte at +8. Returns the object.
GT_FUNCTION(0x08BA029Cu, Class_08CC0028_construct, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA029C_item> item = static_cast<u32>(operator_new(game, 8u));
    func_08BA0210(game);
    item->f4 = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08B9E774(game, object, item, 0u);
    object->f8 = 1u;
    return object;
}

// Constructor of the object in a0: allocates an 8-byte node, initialises it twice over, hands it to 0x08B9E548 and marks the byte at +8.
// Returns the object.
GT_FUNCTION(0x08BA0304u, Class_08CC0110_construct, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA0304_node> node = static_cast<u32>(operator_new(game, 8u));
    func_08BA0210(game);
    func_08BA0140(game);
    node->f4 = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    func_08B9E548(game, object, node, 0u);
    object->f8 = 1u;
    return object;
}

// Constructor of the object in a0: allocates and builds a 0x400-byte item, hands it to 0x08B9BD70 and marks the byte at +8. Returns the object.
GT_FUNCTION(0x08BA3824u, Class_08CBFF28_construct, Word, (Game &game, Ptr<Object_08B9BD70> object)) {
    GT_FRAME(0x10u);
    const Ptr<Object_0887C894> item = static_cast<u32>(operator_new(game, 0x400u));
    construct_allocated_block(game, item);
    item->f3FC = 0u;
    object->f0 = 0u;
    object->f4 = 0u;
    object->f8 = 0u;
    construct_global_list_record_handle(game, object, item, 0u);
    object->f8 = 1u;
    return object;
}

// Returns the static object at 0x08D7524C, building it (table, name) the first time, under the guard at 0x08D74FF0.
GT_FUNCTION(0x08BA4F74u, get_named_type_info, Word, (Game &game)) {
    constexpr Ptr<s8> guard = pointer_cast<s8>(&g_linked_static_object_is_ready);
    constexpr Ptr<Object_08BA4F74_result> object = pointer_cast<Object_08BA4F74_result>(&g_08D7524C);
    constexpr u32 name = data_type_name;
    GT_FRAME(0x10u);
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        object->type_info = data_static_type_info;
        object->name = name;
        object->f0 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    return object;
}

// Updates the item at a0+8 with the word at a0+0x10; when 0x08AF7FEC then answers 0, releases the item and tail calls 0x08AF93DC
// with the handle at item+0x68.
GT_FUNCTION(0x08BA616Cu, Class_08CC1768_relocate_and_start_playback, Void, (Game &game, Ptr<Object_08BA616C> object)) {
    Ptr<Object_08AF7FF8_1> handle = 0u;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088853F0_1> item = object->item;
        if (item == 0u) return;
        relocate_to_new_base(game, item, object->f10);
        if (func_08AF7FEC(game, item) != 0u) return;
        set_up_loaded_resources(game, item);
        handle = item->track;
    }
    initialize_playback_state(game, handle->header, handle, 0u, 0u);
}

// Transforms (x, y, z, 1) of record number a0+0x1C (0x30 bytes each) through 0x08B4A774 and writes the three results to a1.
GT_FUNCTION(0x08BA62F0u, Class_08CC1748_get_transformed_record_position, Void, (Game &game, Ptr<Object_08BA60BC> object, Ptr<Vector3> out)) {
    GT_FRAME(0x20u);
    const Ptr<Object_088853F0_1> table = object->table;
    const u32 offset = object->index * 0x30u;
    const Ptr<Object_08BA62F0_record> record = table->entries + offset;
    const float y = record->f8;
    const float x = record->x;
    const float z = record->z;
    const Ptr<Object_088737EC> transform = object->transform;
    put_float(game, frame.at(4u), y);
    put_float(game, frame.at(0u), x);
    put_float(game, frame.at(8u), z);
    put_float(game, frame.at(0xCu), 1.0f);
    transform_vector4_by_matrix(game, frame.at(0u), transform, frame.at(0u));
    const float out_y = float_at(game, frame.at(4u));
    const float out_z = float_at(game, frame.at(8u));
    const float out_x = float_at(game, frame.at(0u));
    out->y = out_y;
    out->x = out_x;
    out->z = out_z;
}

// Allocates a 0x20-byte block for the object held at *a0, copying its words at +0x40 / +0x44 and the word at *a1. Returns the block or 0.
GT_FUNCTION(0x08BA6BA4u, create_owner_record_with_value, Word, (Game &game, Ptr<Object_08BA6BA4> holder, Ptr<Object_08BA6BA4_1> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08BA60BC> block = func_08AF1060(game, 0x20u);
    if (block == 0u) return block;
    const Ptr<Object_088737EC> object = holder->f0;
    const u32 value = source->f0;
    block->method_table = methods_08CC1748;
    block->f4 = object;
    block->flags = object;
    block->transform = object;
    block->table = object->container.f8[0u];
    const Ptr<Object_08AF7FF8_1> field_44 = bits(object->container.fC);
    block->created = 1u;
    block->f14 = field_44;
    block->index = value;
    return block;
}

// Builds a 0x2C-byte inner object and a 0x68-byte outer one from it and the shared pointer at a0, registers them
// (0x08B97820, 0x088B0C18) and drops the three temporary shared pointers.
GT_FUNCTION(0x08BA7404u, build_source_record_from_holder, Void, (Game &game, Ptr<Object_08BA7404> holder)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_C, 0xCu);

    const Ptr<Object_08BA616C> inner = static_cast<u32>(operator_new(game, 0x2Cu));
    Class_08CC2F78_construct(game, pointer_cast<Object_088AFB34>(inner));
    inner->method_table = pointer_cast<Object_08BA62A8_answer>(methods_08CC1768);
    put(game, frame.at(8u), inner);

    const Ptr<Object_08BA62A8> inner_block = static_cast<u32>(operator_new(game, 0x10u));
    inner_block->method_table = methods_08CC1780;
    inner_block->f4 = 1u;
    inner_block->f8 = 1u;
    inner_block->child = inner;
    local_C = inner_block;
    ignore_variadic_arguments(game, address_of(local_C), inner, inner, 1u);

    const u32 held_block = holder->f4;
    const Ptr<Object_08886B00_first_record> held_value = holder->source_record;
    put(game, frame.at(0x14u), held_block);
    put(game, frame.at(0x10u), held_value);
    retain_block(game, held_block);

    const Ptr<Object_088B0418> outer = static_cast<u32>(operator_new(game, 0x68u));
    Class_08CC2FC0_construct(game, outer, frame.at(0x10u), frame.at(8u));
    local_0 = outer;

    const Ptr<Object_08B97770> outer_block = static_cast<u32>(operator_new(game, 0x10u));
    outer_block->f4 = 1u;
    outer_block->child = outer;
    outer_block->method_table = methods_08CBFBF8;
    outer_block->f8 = 1u;
    put(game, frame.at(4u), outer_block);
    replace_refcounted_slot(game, frame.at(4u), outer == 0u ? 0u : outer + 0x20u, outer);

    load_next_listed_entry(game, local_0);
    release_block(game, word(game, frame.at(4u)));
    release_block(game, word(game, frame.at(0x14u)));
    release_block(game, local_C);
}

// Assigns the {value, shared block} pair at a2 to every 8-byte slot of [a0, a1), keeping the use counts.
GT_FUNCTION(0x08BA9388u, assign_shared_pairs_keeping_counts, Void, (Game &game, Ptr<Object_08BA9388> first, u32 end, Ptr<Object_08BA9388_2> source)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_08BA9388> slot = first; slot != end; ++slot) {
        const u32 value = source->f0;
        const u32 previous = slot->previous;
        slot->f0 = value;
        const u32 block = source->block;
        if (block != previous) {
            retain_block(game, block);
            release_block(game, slot->previous);
            slot->previous = block;
        }
    }
}

} // namespace gt::game

