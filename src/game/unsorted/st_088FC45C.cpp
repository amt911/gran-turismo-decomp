// Structured rewrites of functions from 088FC45C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0896.hpp"
#include "gt/types/088C.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0896.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_088FC45C {

using namespace gt::game::structured;

namespace {

// The sides of the area (left, top, right, bottom) a point lies beyond: 1 left, 2 right, 4 above, 8 below.
static u32 side_bits_043(float x, float z, float left, float top, float right, float bottom) {
    u32 bits = x < left ? 1u : 0u;
    if (right < x) bits |= 2u;
    if (z < top) bits |= 4u;
    if (bottom < z) bits |= 8u;
    return bits;
}

} // namespace

} // namespace st_088FC45C
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_088FC45C;

// (object): the word at object+0x10 with its bytes reversed.
GT_FUNCTION(0x088FDA54u, func_088FDA54, Word, (Game &game, Ptr<Object_088FDA54> self)) {
    return __builtin_bswap32(self->f10);
}

// (self): after 0x088FE308, 0x08963418 makes two {value, block} pairs from {0x03200000, 0x05A00000}; they are assigned to
// the holders at +0x10 and +0x18 of the object at self+0, and the byte self+0xB is set. Returns 1.
GT_FUNCTION(0x088FED3Cu, recreate_shared_buffer_pair, Word, (Game &game, Ptr<Object_088CEF14_4> self)) {
    GT_FRAME(0x40u);
    reset_contents_under_lock(game, self);
    const Ptr<Object_08898918_1> object = self->f0;
    GT_LOCAL(Object_08963418_1, request, 0u);
    const u32 result = frame.at(8u);
    request.first_id = 0x03200000u;
    request.second_id = 0x05A00000u;
    construct_shared_object_pair(game, result, &request);

    for (u32 i = 0u; i < 2u; ++i) {
        const Ptr<Object_088FED3C_source> source = result + i * 8u;
        const Ptr<Object_088FED3C_holder> holder = address_of(object->shared_buffer_holders[i]);
        const u32 value = source->f0;
        const u32 current = holder->current;
        const u32 block = source->f4;
        holder->f0 = value;
        if (block != current) {
            retain_block(game, block);
            release_block(game, holder->current);
            holder->current = block;
        }
    }

    release_block(game, word(game, result + 0xCu));
    release_block(game, word(game, result + 4u));
    self->shared_sources_ready = 1u;
    return 1u;
}

// (tree, node reference {index, sign}, callback, callback argument; f12-f15 = left, top, right, bottom): calls
// callback(entry, argument) for every entry of the node whose two points are not beyond the same side of the area.
GT_FUNCTION(0x089012D4u, visit_node_segments_in_area, Void,
            (Game &game, Ptr<Object_08900DE8> tree, Ptr<Object_088FACE8_1> reference, u32 callback, Ptr<Object_088AB42C> callback_argument, float left, float top, float right, float bottom)) {
    GT_FRAME(0x30u);
    if (callback == 0u) return;
    const s32 sign = signed_of(reference->f4);
    if (sign < 0) return;
    const Ptr<Object_089012D4_node> node = tree->triangles + reference->f0 * 20u;
    const u32 packed = node->f10;
    const u32 first = bit_field(packed, 0u, 24u);
    const u32 end = first + (packed >> 24u);
    if (signed_of(first) >= signed_of(end)) {
        return;
    }
    for (u32 index = first; index != end; ++index) {
        const Ptr<s16> slot = address_of(tree->fA8[index]);
        const Ptr<Object_089012D4_entries> entries = tree->fA0;
        const u32 entry = entries + static_cast<u32>(*slot) * 16u;
        const float x = float_at(game, entry);
        const float z = float_at(game, entry + 8u);
        const u32 here = side_bits_043(x, z, left, top, right, bottom);
        if (here == 0u) {
        } else {
            const s32 link = s16_at(game, entry + 0xCu);
            u32 other = entry + 0x10u;
            if (link < 0) other += static_cast<u32>(link) * 16u;
            const float other_x = float_at(game, other);
            const float other_z = float_at(game, other + 8u);
            const u32 shared = side_bits_043(other_x, other_z, left, top, right, bottom) & here;
            if (shared != 0u) continue;
        }
        call_address(game, callback, {entry, callback_argument});
    }
}

// (object): when the object has moved (word +4 holds its old address), shifts its fifteen pointers at +0x48..+0xB8 by the
// distance and relocates the elements of the three lists (counts at +0x44, +0x8C, +0xB4).
GT_FUNCTION(0x0890153Cu, relocate_moved_object, Void, (Game &game, Ptr<Object_0890153C> object)) {
    GT_FRAME(0x20u);
    const Ptr<Object_0890153C> old_address = object->old_address;
    const u32 delta = object - old_address;
    if (delta == 0u) return;
    object->old_address = object;
    for (u32 offset = 0x48u; offset <= 0xB8u; offset += 8u) {
        const u32 pointer = word(game, object + offset);
        if (pointer != 0u) put(game, object + offset, delta + pointer);
    }
    for (s32 i = 0; i < object->f44; ++i) {
        func_088FB578(game, object->resource_holder.f0 + static_cast<u32>(i) * 8u, delta);
    }
    for (s32 i = 0; i < object->parts[3u].f4; ++i) {
        func_08900F7C(game, object->parts[3u].f8 + static_cast<u32>(i) * 12u, delta);
    }
    const s32 count = object->count;
    if (count <= 0) {
        return;
    }
    for (s32 i = 0; i < object->count; ++i) {
        relocate_list_element_pointers(game, object->fB8 + static_cast<u32>(i) * 40u, delta);
    }
}

} // namespace gt::game

