// Structured rewrites of functions from 08BA51C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/0887.hpp"
#include "gt/types/0888.hpp"
#include "gt/types/08BA.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0888.hpp"
#include "gt/functions/08AF.hpp"
#include "gt/functions/08B4.hpp"
#include "gt/functions/08B7.hpp"
#include "gt/functions/08B9.hpp"
#include "gt/functions/08BA.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"
#include "gt/render/matrices.hpp"
#include "gt/render/visibility.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA51C0 {

using namespace gt::game::structured;

namespace {

// Assigns the (value, shared block) pair at `source` to the one at `destination`; v0 keeps the value unless a count changes it.
static void assign_pair_140(Runtime &rt, AllegrexContext &ctx, u32 destination, u32 source) {
    const u32 value = word(rt, source);
    give(ctx, value);
    const u32 current = word(rt, destination + 4u);
    put(rt, destination, value);
    const u32 block = word(rt, source + 4u);
    if (block != current) {
        retain_block(rt, ctx, block);
        release_block(rt, ctx, word(rt, destination + 4u));
        put(rt, destination + 4u, block);
    }
}

} // namespace

} // namespace st_08BA51C0
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_08BA51C0;

// Assigns the pair at a2 to every pair in [a0, a1).
static void fill_pairs_140(Game &game, u32 first, u32 last, u32 source) {
    GT_FRAME(0x20u);
    for (u32 slot = first; slot != last; slot += 8u) {
        assign_pair_140(game.rt, game.ctx, slot, source);
    }
}

// Copy-constructs the pairs of [value, a1) at a2 (a null cursor skips the record) and returns the cursor past the last one.
static u32 copy_construct_pairs_140(Game &game, u32 value, u32 end, u32 destination) {
    for (u32 source = value; source != end; source += 8u, destination += 8u) {
        if (destination == 0u) continue;
        put(game, destination, word(game, source));
        const u32 block = word(game, source + 4u);
        put(game, destination + 4u, block);
        retain_block(game, block);
    }
    return destination;
}

// Takes [a1, a2) out of the buffer object a0 (end pointer at +4): moves the tail down over it, hands the leftover tail to
// 0x08B9A584 and drops the end pointer by the range size rounded down to words. Returns a1.
GT_FUNCTION(0x08BA51C0u, erase_range, Void, (Game &game, Ptr<Object_08BA51C0> buffer, Ptr<u8> begin, Ptr<u8> end)) {
    GT_FRAME(0x30u);
    const u32 removed = (end - begin) & ~3u;
    const u32 tail_size = buffer->end - end;
    gt_libc_memmove(game, begin, end, tail_size);
    func_08B9A584(game, tail_size + begin, buffer->end);
    buffer->end = buffer->end - removed;
}

// a0 = object, a1 = out (three floats). Builds a position (x, y, z, 1) from the member at +8 (through 0x088854DC) or from the
// block of the member at +0x10, runs 0x08B4A774 on it and copies x, y, z to a1.
GT_FUNCTION(0x08BA61DCu, Class_08CC1710_get_transformed_position, Void, (Game &game, Ptr<Object_08BA61DC> self, Ptr<Object_08BA61DC_1> out)) {
    GT_FRAME(0x20u);
    GT_LOCAL(Object_088854DC_1, local_0, 0u);
    const u32 one = bits_of(1.0f);
    const Ptr<Object_088737EC> object = self->slot.matrix;
    const s32 count = s16_at(game, object + 0x7Au);
    if (count > 0) {
        local_0.w = one;
        local_0.x = 0u;
        local_0.y = 0u;
        local_0.z = 0u;
        copy_listed_entry_words(game, object, &local_0, 0u);
        transform_vector4_by_matrix(game, address_of(local_0), self->slot.matrix, address_of(local_0));
    } else {
        const Ptr<Object_088853F0_1> source = self->slot.context.f4;
        const Ptr<Object_088737EC> transform = self->slot.context.held_object;
        const Ptr<Object_08BA61DC_block> block = source->entries;
        const u32 z = word(game, block + 0xCu);
        const u32 x = word(game, block + 4u);
        const u32 y = word(game, block + 8u);
        local_0.z = z;
        local_0.x = x;
        local_0.y = y;
        local_0.w = one;
        transform_vector4_by_matrix(game, address_of(local_0), transform, address_of(local_0));
    }
    const u32 y = local_0.y;
    const u32 z = local_0.z;
    const u32 x = local_0.x;
    out->y = y;
    out->x = x;
    out->f8 = z;
}

// a0 = object, a1 = argument for 0x08884B1C. When the member at +8 answers 0x08884D6C, rebuilds the members and registers
// them again (unless 0x08B543B4 refuses the entries at +8's +0x9C), then ends in 0x08B56940.
GT_FUNCTION(0x08BA6544u, Class_08CC1748_apply_tracks_to_entry, Word, (Game &game, Ptr<Object_08BA60BC> self, u32 extra)) {
    u32 result = 0u;
    {
        GT_FRAME(0x20u);
        if ((result = is_flag_set(game, self->flags, self->index)) == 0u) return result;
        render::push_matrix(game);
        render::multiply_matrix(game, self->flags);
        const Ptr<Object_088737EC> table = self->flags;
        const s32 count = s16_at(game, table + 0x9Au);
        const u32 entries = table + 0x9Cu;
        bool accepted = true;
        if (count > 0) accepted = render::any_point_visible(game, static_cast<u32>(count), entries) != 0u;
        if (accepted) {
            const u32 created = count > 0 ? get_valid_state_code(game, extra) : get_valid_state_code(game, extra);
            self->created = created;
            const u32 reference = self->index;
            update_held_object_value(game, self->transform, reference);
            run_one_or_all_track_entries(game, self->table, reference, self->f14, self->created);
        }
    }
    return render::pop_matrix(game);
}

// Fills the (value, shared block) pairs in [a0, a1) with the pair at a2, keeping the reference counts.
GT_FUNCTION(0x08BA7770u, fill_shared_pairs, Void, (Game &game, u32 first, u32 last, u32 source)) {
    fill_pairs_140(game, first, last, source);
}

// Fills the (value, shared block) pairs in [a0, a1) with the pair at a2, keeping the reference counts.
GT_FUNCTION(0x08BA7880u, fill_inserted_shared_pairs, Void, (Game &game, Ptr<Object_08BA76B8_1> first, Ptr<Object_08BA76B8_1> last, u32 source)) {
    fill_pairs_140(game, first, last, source);
}

// Copy-constructs the shared pairs of [value, a1) at a2; returns the end of the copy.
GT_FUNCTION(0x08BA7F84u, copy_construct_shared_pair_range, Word, (Game &game, u32 value, u32 end, Ptr<Object_08BA76B8> destination)) {
    return copy_construct_pairs_140(game, value, end, destination);
}

// Copy-constructs the shared pairs of [value, a1) at a2; returns the end of the copy.
GT_FUNCTION(0x08BA8074u, func_08BA8074, Void, (Game &game, u32 value, u32 end, Ptr<Object_08BA8074_2> destination)) {
    copy_construct_pairs_140(game, value, end, destination);
}

// Copy-constructs the shared pairs of [value, a1) at a2; returns the end of the copy.
GT_FUNCTION(0x08BA9158u, func_08BA9158, Word, (Game &game, u32 value, u32 end, Ptr<Object_08BA8D90> destination)) {
    return copy_construct_pairs_140(game, value, end, destination);
}

// Copy-constructs the shared pairs of [value, a1) at a2; returns the end of the copy.
GT_FUNCTION(0x08BA91A8u, copy_shared_pairs_for_vector, Void, (Game &game, u32 value, Ptr<Object_08BA8D90_1> end, Ptr<Object_08BA8D90_1> destination)) {
    copy_construct_pairs_140(game, value, end, destination);
}

// Copy-constructs the shared pairs of [value, a1) at a2; returns the end of the copy.
GT_FUNCTION(0x08BA9248u, func_08BA9248, Void, (Game &game, u32 value, u32 end, Ptr<Object_08BA8074_2> destination)) {
    copy_construct_pairs_140(game, value, end, destination);
}

// Copy-constructs the shared pairs of [value, a1) at a2; returns the end of the copy.
GT_FUNCTION(0x08BA92E8u, func_08BA92E8, Word, (Game &game, u32 value, u32 end, Ptr<Object_08BA8074_2> destination)) {
    return copy_construct_pairs_140(game, value, end, destination);
}

} // namespace gt::game
