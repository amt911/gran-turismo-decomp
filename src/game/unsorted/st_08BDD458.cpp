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
static void destroy_members_660(Game &game, u32 first) {
    for (u32 index = 3u; index != 0u; --index) {
        const u32 member = first + (index - 1u) * 0x2Cu;
        const u32 vtable = word(game, member);
        low_word_before(game, vtable);
        call_address(game, word(game, vtable), {member});
    }
}

// The destructor part 08BDD458 and 08BDD558 share: both member arrays go and ten vtable words drop to the base one.
static void destroy_arrays_660(Game &game, u32 object) {
    put(game, object, methods_08CC5FC0);
    low_word_before(game, methods_08CC5FC0);
    if (object + 0x264u != 0u) destroy_members_660(game, object + 0x264u);
    low_word_before(game, object + 0x1E0u);
    if (object + 0x1E0u != 0u) destroy_members_660(game, object + 0x1E0u);
    const u32 base_vtable = methods_08CC6130;
    low_word_before(game, base_vtable);
    for (const u32 offset : {0x10u, 0x1A0u, 0x174u, 0x144u, 0x118u, 0xECu, 0xC0u, 0x94u, 0x68u, 0x3Cu}) {
        put(game, object + offset, base_vtable);
    }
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
        destroy_arrays_660(game, object);
    }
    return release_owned_object_pointer(game, pointer_cast<Object_08925F98>(object));
}

// Deleting form of the destructor of `object` (a0): as 08BDD458, then hands the object to 0x08B64654.
GT_FUNCTION(0x08BDD558u, Class_08CC5FC0_destroy_and_free, Void, (Game &game, Ptr<Object_08920E78_1> object)) {
    {
        GT_FRAME(0x20u);
        destroy_arrays_660(game, object);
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

