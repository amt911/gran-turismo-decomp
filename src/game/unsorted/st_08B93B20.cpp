// Structured rewrites of functions from 08B93B20 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/globals/08CBF.hpp"
#include "gt/globals/08CC0.hpp"
#include "gt/globals/08D75.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/08B9.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/08AC.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B93B20 {

using namespace gt::game::structured;

namespace {

// The slot swap shared by several of these: the inactive one of the two {value, block} slots at object+0x14 (byte +0x25 is
// the active index) takes the request's value and block. Returns the block whose destroy is still due (last weak use), or 0.
static u32 slot_release_431(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 request = argument(ctx, 1);
    const u32 slot = object + 0x14u + (1u - u8_at(rt, object + 0x25u)) * 8u;
    const u32 block = word(rt, request + 4u);
    const u32 value = word(rt, request);
    retain_block(rt, ctx, block);
    const u32 current = word(rt, slot + 4u);
    put(rt, slot, value);
    give(ctx, current);
    if (block != current) {
        retain_block(rt, ctx, block);
        release_block(rt, ctx, word(rt, slot + 4u));
        put(rt, slot + 4u, block);
    }
    if (block == 0u || !count_down(rt, ctx, block + 4u)) return 0u;
    call_virtual(rt, ctx, block, 8u, {block});
    return count_down(rt, ctx, block + 8u) ? block : 0u;
}

} // namespace

} // namespace st_08B93B20
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08B93B20;

// Calls 0x08B943A0 on the object (offset, old count, count), then writes `count` bytes from `source` at [object] + offset.
GT_FUNCTION(0x08B94540u, replace_string_range_2, Void, (Game &game, Ptr<Object_08B94540> object, u32 offset, u32 old_count, Ptr<u8> source, u32 count)) {
    GT_FRAME(0x20u);
    resize_string_gap(game, pointer_cast<Object_08B943A0>(object), offset, old_count, count);
    if (count != 0u) {
        const Ptr<Object_0880D054_2> destination = object->f0 + offset;
        if (count == 1u) {
            destination->buffer[0u] = *source;
        } else {
            gt_libc_memcpy(game, destination, source, count);
        }
    }
}

// Once-only setup of the static object at 0x08D752A8, behind the guard byte at 0x08D750F0. Returns the object.
GT_FUNCTION(0x08B95E40u, initialise_shared_type_info, Word, (Game &game)) {
    constexpr Ptr<s8> guard = pointer_cast<s8>(&g_static_type_info_is_ready);
    constexpr Ptr<Object_08B95E40_result> object = &g_static_type_info_record;
    constexpr u32 name = data_shared_type_name;
    GT_FRAME(0x10u);
    if (*guard == 0 && static_cast<u32>(cxa_guard_acquire(game, guard)) != 0u) {
        object->type_info_table = data_static_type_info_table;
        object->name = name;
        object->f0 = 0u;
        cxa_guard_release(game, pointer_cast<Object_08B64494>(guard));
    }
    return object;
}

// Passes the pointer at +8 (with the word at +0x10) to 0x08AF771C and 0x08AF6D14; when the latter returns 0, ends in
// 0x08AF7B0C(pointer, -1).
GT_FUNCTION(0x08B975B8u, Class_08CBFBC8_relocate_block_and_place_textures, Word, (Game &game, Ptr<Object_08B975B8> self)) {
    Ptr<Object_08B975B8> result = 0u;
    u32 target;
    bool finish = false;
    {
        GT_FRAME(0x10u);
        result = self;
        target = self->target;
        if (target != 0u) {
            relocate_track_block(game, target, self->f10);
            finish = (result = func_08AF6D14(game, pointer_cast<Object_08AF6D14>(Ptr<Object_0890153C>(target)))) == 0u;
        }
    }
    if (finish) return place_all_textures(game, target, 0xFFFFFFFFu);
    return result;
}

// Destroys the 12-byte entries of the object at argument 1 (48 from +0x124, then 24 from +4), last to first, through
// 0x08AC26B4(entry + 8), and ends in 0x08B64654(object). Nothing for a null object.
GT_FUNCTION(0x08B9AC68u, Class_08CBFED8_destroy, Void, (Game &game, Ptr<u32>, u32 object)) {
    if (object == 0u) return;
    {
        GT_FRAME(0x20u);
        const u32 second = object + 0x124u;
        const u32 first = object + 4u;
        if (second != 0u) {
            u32 entry = object + 0x364u;
            if (second != entry) {
                for (u32 left = 0x30u; left != 0u; --left) {
                    entry -= 0xCu;
                    func_08AC26B4(game);
                }
            }
        }
        if (first != 0u && first != second) {
            u32 entry = second;
            for (u32 left = 0x18u; left != 0u; --left) {
                entry -= 0xCu;
                func_08AC26B4(game);
            }
        }
    }
    operator_delete(game, object);
}

// Clone: allocates an 8-byte object with vtable 0x08CC02C0 and copies the float at +4. Returns the new object.
GT_FUNCTION(0x08B9EE80u, Class_08CC02C0_clone_object, Word, (Game &game, Ptr<Object_08B9C1F8> source)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9C1F8> copy = static_cast<u32>(operator_new(game, 8u));
    copy->method_table = pointer_cast<Object_08B9F434_table>(methods_08CC02C0);
    copy->bits = source->bits;
    return copy;
}

// Constructor of the object at argument 0: allocates a 0x10-byte block, clears it and attaches it through 0x08B9D388, then
// sets the byte at +8. Returns the object.
GT_FUNCTION(0x08B9FCD0u, Class_08CC0D08_construct, Word, (Game &game, Ptr<Object_08B9BD70> self)) {
    GT_FRAME(0x10u);
    const Ptr<Object_08B9FCD0_block> block = static_cast<u32>(operator_new(game, 0x10u));
    func_08B9FC30(game);
    block->f8 = 0u;
    block->f4 = 0u;
    block->f0 = 0u;
    block->fC = 0u;
    self->f0 = 0u;
    self->f4 = 0u;
    self->f8 = 0u;
    func_08B9D388(game, self, block, 0u);
    self->f8 = 1u;
    return self;
}

} // namespace gt::game

