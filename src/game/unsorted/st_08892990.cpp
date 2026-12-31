// Structured rewrites of functions from 08892990 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC1.hpp"
#include "gt/globals/08CDD.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0884.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/08B1.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08892990 {

using namespace gt::game::structured;

namespace {

// Runs the one-time set-up of a guarded static: the first caller to take `guard` stores `value` in `holder`.
// v0 ends as the guard byte (already set), 0 (not taken) or whatever the release leaves.
static void init_static_317(Runtime &rt, AllegrexContext &ctx, u32 guard, u32 holder, u32 value) {
    const s32 state = s8_at(rt, guard);
    give(ctx, static_cast<u32>(state));
    if (state != 0 || call(rt, ctx, 0x08B6441Cu, {guard}) == 0u) return;
    put(rt, holder, value);
    give(ctx, value);
    call(rt, ctx, 0x08B64494u, {guard});
}

} // namespace

} // namespace st_08892990
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08892990;

// Creates the 0xB0-byte object of the handle at argument 0: clears its fields, stores it at +0 and the shared static
// 0x08D75EA0 at +4, and points the object's +0x14 back at the handle. Returns the object.
GT_FUNCTION(0x08892990u, Class_08CC1D48_construct, Word, (Game &game, Ptr<Object_08892990> handle)) {
    const u32 holder = &g_08D75EA0;
    GT_FRAME(0x20u);
    const Ptr<Object_08892990_result> object = static_cast<u32>(operator_new(game, 0xB0u));
    object->f0 = 0u;
    object->f4 = 0u;
    func_0888F3CC(game, address_of(object->f8));
    object->f10 = 0u;
    object->f11 = 0u;
    init_entry_record_2(game, address_of(object->f14));
    for (u32 offset = 0x8Cu; offset <= 0x9Cu; offset += 4u) put(game, object + offset, 0u);
    object->fA0 = 0u;
    object->fA4 = 0u;
    object->fA8 = 0u;
    object->fAC = 0u;
    object->fAD = 0u;
    handle->f0 = object;
    init_static_317(game.rt, game.ctx, &g_08D75E98, holder, methods_08CC1D48);
    const Ptr<Object_08892990_result> stored = handle->f0;
    handle->holder = holder;
    stored->f14.f0 = handle;
    return stored;
}

// Creates the 0xB0-byte object of the handle at argument 0: clears its fields, stores it at +0 and the shared static
// 0x08D75EA0 at +4, and points the object's +0x14 back at the handle. Returns the object.
GT_FUNCTION(0x08892A7Cu, Class_08CC1D48_construct_2, Void, (Game &game, Ptr<Object_08889BB4> handle)) {
    const Ptr<Object_08BBB6C8> holder = pointer_cast<Object_08BBB6C8>(&g_08D75EA0);
    GT_FRAME(0x20u);
    const Ptr<Object_08892A7C_object> object = static_cast<u32>(operator_new(game, 0xB0u));
    object->f0 = 0u;
    object->f4 = 0u;
    func_0888F3CC(game, address_of(object->f8));
    object->f10 = 0u;
    object->f11 = 0u;
    init_entry_record_2(game, address_of(object->entry_record));
    for (u32 offset = 0x8Cu; offset <= 0x9Cu; offset += 4u) put(game, object + offset, 0u);
    object->fA0 = 0u;
    object->fA4 = 0u;
    object->fA8 = 0u;
    object->fAC = 0u;
    object->fAD = 0u;
    handle->f0 = pointer_cast<Object_08893280>(object);
    init_static_317(game.rt, game.ctx, &g_08D75E98, holder, methods_08CC1D48);
    const Ptr<Object_08892A7C_object> stored = pointer_cast<Object_08892A7C_object>(handle->f0);
    handle->deleter = holder;
    stored->entry_record.f0 = handle;
}

// Sets up the tables of the object at argument 0: header bytes, 4 groups of 3 records of 0x14C bytes, 3 blocks 0x26D0
// apart from +0xFD8, and the cleared fields from +0x8448.
GT_FUNCTION(0x08893054u, construct_grouped_record_tables, Void, (Game &game, Ptr<Object_08893054> object)) {
    GT_FRAME(0x20u);
    object->f2 = 2u;
    object->f3 = 1u;
    object->f0 = 0u;
    object->f1 = 1u;
    LightMutex_create(game, address_of(object->mutex));
    object->mutex.channel.f4 = 0u;
    object->mutex.channel.head = 0u;
    u32 group = object + 0x38u;
    for (u32 i = 0u; i < 4u; ++i, group += 0x3E8u) {
        for (u32 j = 0u; j < 3u; ++j) clear_table_record_fields(game, group + j * 0x14Cu);
        for (u32 j = 0u; j < 3u; ++j) gt_libc_memset(game, group + j * 0x14Cu, 0u, 0x14Cu);
    }
    for (u32 i = 0u; i < 3u; ++i) clear_and_reset_2(game, address_of(object->fFD8[i]));
    object->f8460 = 0u;
    object->f8448 = 0u;
    for (u32 offset = 0x844Cu; offset <= 0x845Cu; offset += 4u) put(game, object + offset, 0u);
}

// Sets up the tables of the object at argument 0: header bytes, 4 groups of 3 records of 0x14C bytes, 3 blocks 0x26D0
// apart from +0xFD8, and the cleared fields from +0x8448.
GT_FUNCTION(0x08893884u, init_tables_and_return_tail, Word, (Game &game, Ptr<Object_08893884> object)) {
    GT_FRAME(0x20u);
    object->f2 = 2u;
    object->f3 = 1u;
    object->f0 = 0u;
    object->f1 = 1u;
    LightMutex_create(game, address_of(object->light_mutex));
    object->light_mutex.channel.f4 = 0u;
    object->light_mutex.channel.head = 0u;
    u32 group = object + 0x38u;
    for (u32 i = 0u; i < 4u; ++i, group += 0x3E8u) {
        for (u32 j = 0u; j < 3u; ++j) clear_table_record_fields(game, group + j * 0x14Cu);
        for (u32 j = 0u; j < 3u; ++j) gt_libc_memset(game, group + j * 0x14Cu, 0u, 0x14Cu);
    }
    for (u32 i = 0u; i < 3u; ++i) clear_and_reset_2(game, address_of(object->fFD8[i]));
    object->f8460 = 0u;
    object->f8448 = 0u;
    for (u32 offset = 0x844Cu; offset <= 0x845Cu; offset += 4u) put(game, object + offset, 0u);
    return object + 0x10000u;
}

// Entry argument 1 of the word table at 0x08CDD054, or 0 when the index is outside 0..10.
GT_FUNCTION(0x08893B80u, get_gadget_name_by_id, Word, (Game &game, u32, s32 index)) {
    u32 value = 0u;
    if (index >= 0 && index < 11) value = word(game, table_gadget_names + static_cast<u32>(index) * 4u);
    return value;
}

// Gives the handle at argument 0 a cleared 0xC-byte block and the shared static 0x08D75EC0, then tail-calls
// 0x08893BAC(handle, 0x40).
GT_FUNCTION(0x08893F7Cu, Class_08CC1DA8_construct_2, Void, (Game &game, Ptr<Object_08890418_1> handle)) {
    const Ptr<Object_08893CC0_object> holder = &g_08D75EC0;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_08893E30_record> block = static_cast<u32>(operator_new(game, 0xCu));
        block->f0 = 0u;
        block->count = 0u;
        block->f8 = 0u;
        handle->record = block;
        init_static_317(game.rt, game.ctx, table_08D75EB8, holder, methods_08CC1DA8);
        handle->f4 = holder;
    }
    reallocate_cleared_entries(game, pointer_cast<Object_08893BAC>(handle), 0x40u);
}

// Gives the handle at argument 0 a 0x24-byte block (+0x1C cleared) and the shared static 0x08D75ED0, then tail-calls
// 0x0889406C(handle).
GT_FUNCTION(0x08894444u, Class_08CC1DD8_construct, Void, (Game &game, Ptr<Object_08890448_1> handle)) {
    const Ptr<Object_08894028_object> holder = &g_condition_handle;
    {
        GT_FRAME(0x10u);
        const Ptr<Object_088940EC_result> block = static_cast<u32>(operator_new(game, 0x24u));
        block->f1C = 0u;
        handle->f0 = block;
        init_static_317(game.rt, game.ctx, data_singleton_guard, holder, methods_08CC1DD8);
        handle->f4 = holder;
    }
    clear_block(game, pointer_cast<Object_0889406C>(handle));
}

// Copy-constructs the handle at argument 0 from the one at argument 1: a new 0x24-byte block, the shared static
// 0x08D75ED0, then the nine words of the source block. Returns the last word copied.
GT_FUNCTION(0x08894574u, copy_condition_handle, Void, (Game &game, Ptr<Object_08894574> handle, Ptr<Object_08846374_1> other)) {
    const u32 holder = &g_condition_handle;
    GT_FRAME(0x20u);
    const Ptr<Object_08894574_block> block = static_cast<u32>(operator_new(game, 0x24u));
    block->f1C = 0u;
    handle->block = block;
    init_static_317(game.rt, game.ctx, data_singleton_guard, holder, methods_08CC1DD8);
    const Ptr<Object_08894574_source> source = other->source;
    const Ptr<Object_08894574_block> target = handle->block;
    handle->method_table = holder;
    for (u32 chunk = 0u; chunk < 0x20u; chunk += 0x10u) {
        u32 words[4];
        for (u32 i = 0u; i < 4u; ++i) words[i] = word(game, source + chunk + i * 4u);
        for (u32 i = 0u; i < 4u; ++i) put(game, target + chunk + i * 4u, words[i]);
    }
    const u32 last = source->f20;
    target->f20 = last;
}

// Stores the unaligned word at argument 2 into +0x54 of the object (argument 0), calls 0x08898230 and returns the
// pointer argument plus its result.
GT_FUNCTION(0x088947C4u, Class_08CC1E08_deserialize_from_buffer, Word, (Game &game, Ptr<Object_0889464C> object, u32, u32 source)) {
    GT_FRAME(0x10u);
    const u32 value = unaligned_word(game, source);
    object->count = value;
    const u32 length = get_aligned_size(game);
    return source + length;
}

// Counts the non-zero answers of 0x08B1C958(stream, 1) on the stream at +0x28, then returns
// (1 << count) + 0x08B1C958(stream, count).
GT_FUNCTION(0x08894C6Cu, read_gamma_coded_number, Word, (Game &game, Ptr<Object_08894B70> reader)) {
    const Ptr<Object_08B1C920> stream = address_of(reader->bit_stream);
    GT_FRAME(0x10u);
    u32 count = 0u;
    while (read_bits(game, stream, 1u) != 0u) ++count;
    const u32 low = static_cast<u32>(read_bits(game, stream, count));
    return (1u << (count & 31u)) + low;
}

// Once per object (flag byte +0x18): if +0 is set, refreshes the size at +0xC when needed and writes the words +8, +0xC
// and +0x10, byte-reversed, into the header 0x08894B60 gives. Returns the flag (1 after the set-up).
GT_FUNCTION(0x08894EC4u, write_header_once, Void, (Game &game, Ptr<Object_08894B70> object)) {
    GT_FRAME(0x10u);
    const u32 done = object->is_done;
    if (done != 0u) {
        return;
    }
    Ptr<Object_08894B60> data = object->header;
    if (data != 0u) {
        if (object->mode == 0u) {
            const s32 count = signed_of(object->repeat_count);
            if (count > 0) {
                write_gamma_coded_number(game, object, static_cast<u32>(count));
                const Ptr<u8> end = object->bit_stream.cursor;
                const Ptr<u8> begin = object->bit_stream.f0;
                data = object->header;
                object->buffer_offset = end - begin + 0x21u;
            }
        }
        const Ptr<Object_08894EC4_header> header = func_08894B60(game, data);
        header->fC = __builtin_bswap32(object->record_count);
        header->f8 = __builtin_bswap32(object->buffer_offset);
        header->f10 = __builtin_bswap32(object->f10);
    }
    object->is_done = 1u;
}

} // namespace gt::game
