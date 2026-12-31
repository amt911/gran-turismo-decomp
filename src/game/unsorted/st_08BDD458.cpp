// Structured rewrites of functions from 08BDD458 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CC5.hpp"
#include "gt/globals/08CC6.hpp"
#include "gt/types/0892.hpp"
#include "gt/types/08BD.hpp"
#include "gt/types/08BE.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/08B2.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08BD.hpp"
#include "gt/functions/08BE.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDD458 {

using namespace gt::game::structured;

namespace {

// Destroys three 0x2C-byte members starting at `first`, last one first, through the first entry of each one's vtable.
static void destroy_members_660(Runtime &rt, AllegrexContext &ctx, u32 first) {
    for (u32 index = 3u; index != 0u; --index) {
        const u32 member = first + (index - 1u) * 0x2Cu;
        const u32 vtable = word(rt, member);
        give(ctx, vtable);
        call(rt, ctx, word(rt, vtable), {member});
    }
}

// The destructor part 08BDD458 and 08BDD558 share: both member arrays go and ten vtable words drop to the base one.
static void destroy_arrays_660(Runtime &rt, AllegrexContext &ctx, u32 object) {
    put(rt, object, methods_08CC5FC0);
    give(ctx, methods_08CC5FC0);
    if (object + 0x264u != 0u) destroy_members_660(rt, ctx, object + 0x264u);
    give(ctx, object + 0x1E0u);
    if (object + 0x1E0u != 0u) destroy_members_660(rt, ctx, object + 0x1E0u);
    const u32 base_vtable = methods_08CC6130;
    give(ctx, base_vtable);
    for (const u32 offset : {0x10u, 0x1A0u, 0x174u, 0x144u, 0x118u, 0xECu, 0xC0u, 0x94u, 0x68u, 0x3Cu}) {
        put(rt, object + offset, base_vtable);
    }
}

// Copy-constructs the vector of 2-byte elements {begin, end, capacity end} at `vector` from the one at `source`; `copy` moves the elements.
static void copy_vector_660(Runtime &rt, AllegrexContext &ctx, u32 vector, u32 source, u32 copy, u32 scratch) {
    const u32 source_end = word(rt, source + 4u);
    const u32 source_begin = word(rt, source);
    put(rt, vector + 4u, 0u);
    const s32 count = signed_of(source_end - source_begin) >> 1;
    put(rt, vector, 0u);
    put(rt, vector + 8u, 0u);
    u32 bytes = 0u;
    u32 buffer = 0u;
    if (count != 0) {
        bytes = static_cast<u32>(count) * 2u;
        buffer = call(rt, ctx, guest::malloc, {bytes});
    }
    put(rt, vector + 4u, buffer);
    put(rt, vector, buffer);
    const u32 from = word(rt, source);
    const u32 to = word(rt, source + 4u);
    put(rt, vector + 8u, buffer + bytes);
    give(ctx, buffer + bytes);
    const u32 end = call(rt, ctx, copy, {from, to, buffer, scratch});
    put(rt, vector + 4u, end);
}

// Fills `count` records of 0x1C bytes with copies of `source`: a word and two vectors at +4 and +0x10.
static void fill_records_660(Runtime &rt, AllegrexContext &ctx, u32 record, u32 count, u32 source, u32 scratch) {
    for (u32 index = 0u; index != count; ++index, record += 0x1Cu) {
        if (record != 0u) {
            put(rt, record, word(rt, source));
            copy_vector_660(rt, ctx, record + 4u, source + 4u, 0x08BDD8D8u, scratch + 1u);
            copy_vector_660(rt, ctx, record + 0x10u, source + 0x10u, 0x08BDD910u, scratch);
        }
        give(ctx, count);
    }
}

// Releases the shared blocks at +0x10 and +8 of `object`. Returns the second block when its destroy call is still due (the caller makes it).
static u32 release_children_660(Runtime &rt, AllegrexContext &ctx, u32 object) {
    release_block(rt, ctx, word(rt, object + 0x10u));
    const u32 block = word(rt, object + 8u);
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return 0u;
    call_virtual(rt, ctx, block, 8u, {block});
    return count_down(rt, ctx, block + 8u) ? block : 0u;
}

} // namespace

} // namespace st_08BDD458
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BDD458;

// Destructor of `object` (a0): destroys its two arrays of three members, resets the vtable words and ends in 0x08925F98(object).
GT_FUNCTION(0x08BDD458u, Class_08CC5FC0_destroy, Word, (Game &game, Ptr<Object_08920E78_1> object)) {
    {
        GT_FRAME(0x20u);
        destroy_arrays_660(game.rt, game.ctx, object);
    }
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(object));
}

// Deleting form of the destructor of `object` (a0): as 08BDD458, then hands the object to 0x08B64654.
GT_FUNCTION(0x08BDD558u, Class_08CC5FC0_destroy_and_free, Void, (Game &game, Ptr<Object_08920E78_1> object)) {
    {
        GT_FRAME(0x20u);
        destroy_arrays_660(game.rt, game.ctx, object);
        release_owned_object_pointer(game, pointer_cast<Object_08925F98>(object));
    }
    operator_delete(game, object);
}

// Walks the 16-byte records of [first, end): passes words +4 and +8 to 0x08BDD7D8, then frees the block at +4 if there is one.
GT_FUNCTION(0x08BDDC68u, destroy_vector_range_2, Void, (Game &game, Ptr<Object_0892A58C> first, Ptr<Object_08BDD878_1> end)) {
    GT_FRAME(0x20u);
    for (Ptr<Object_0892A58C> record = first; record != end; ++record) {
        destroy_records(game, pointer_cast<Object_08BDD7D8>(record->records.begin), record->records.end);
        const u32 block = record->records.begin;
        if (block != 0u) gt_libc_free(game, block);
    }
}

// Deleting destructor of `object` (a0): releases +0x18 and the shared blocks at +0x10 and +8, then hands the object to 0x08B64654.
GT_FUNCTION(0x08BE0128u, Class_08CC6838_destroy_and_free, Void, (Game &game, Ptr<Object_08961468> object)) {
    {
        GT_FRAME(0x10u);
        object->method_table = methods_08CC6838;
        LightMutex_delete_mutex(game, object + 0x18u);
        release_block(game, object->second_block);
        release_block(game, object->third_block);
    }
    operator_delete(game, object);
}

// Deleting destructor of `object` (a0): runs the pointer-to-member at +0xC/+0x10 on the sub-object at +8, then hands the object to 0x08B64654.
GT_FUNCTION(0x08BE0724u, Class_08CC68C0_destroy_and_free, Void, (Game &game, Ptr<Object_08BE06B0> object)) {
    {
        GT_FRAME(0x10u);
        const u32 flags = object->flags;
        object->method_table = methods_08CC68C0;
        const u32 adjustment = static_cast<u32>(signed_of(flags) >> 1);
        const Ptr<Object_08BE0724_target> target = object->base + adjustment;
        u32 method = 0u;
        if ((flags & 1u) != 0u) {
            const u32 vtable = target->f0;
            method = word(game, vtable + object->method_offset);
        } else {
            method = object->method_offset;
        }
        call_pointer(game, method, {target, adjustment});
        object->method_table = methods_08CC52E0;
    }
    operator_delete(game, object);
}

} // namespace gt::game

