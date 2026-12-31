// Functions that share the helpers of this file.
#include "gt/globals/08D74.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/08A3.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/088E.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/08A3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A6.hpp"
#include "gt/functions/08A9.hpp"
#include "gt/functions/08AB.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08B8.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// Checks entry count-1 of the owner's table for the object and updates bit 1 of the object's flag byte at +0x4F.
// Arguments: object, owner (table at +0x10), value, count. Returns the object's word +0, or 0 for a count of 0.
GT_FUNCTION(0x088F13A4u, update_element_flag, Word, (Game &game, Ptr<Object_088F1098> self, Ptr<Object_088F024C_1> owner, u32 value, u32 count)) {
    GT_FRAME(0x40u);
    clear_and_visit_elements(game, pointer_cast<Object_088F1288>(self));
    if (count == 0u) return 0u;
    const u32 index = count - 1u;
    const Ptr<Object_08BB8758_result> table = owner->table;
    u32 kind = 0u;
    if (index < 8u) kind = table->entries[index].f0;
    if (func_088EF910(game, owner->f18) == 0u) return self->count;
    const auto finish = [&](bool set) {
        const u32 flags = self->flags;
        self->flags = set ? flags | 2u : flags & ~2u;
        return u32(self->count);
    };
    if (table->remaining_count == 0u) return finish(true);
    const u32 object = get_entry_vehicle_2(game, owner->vehicle, value);
    if (object == 0u) return finish(false);
    const s32 total = static_cast<s32>(call_virtual(game, object, 0x8Cu, {object}).v0);
    s32 hits = 0;
    for (s32 i = 0; i < total; ++i) {
        if (call_virtual(game, object, 0x94u, {object, static_cast<u32>(i)}).v0 != 0u) ++hits;
    }
    if (total <= 0 || hits != total) return finish(true);
    const u32 second = owner->watcher;
    const float amount = call_virtual(game, second, 0x14u, {second}).f0;
    float level = self->level;
    if (level < amount * 0.5f) level += amount;
    if (call_virtual(game, second, 0x3Cu, {second, frame.at(0u)}).v0 != 0u && !(level < float_at(game, frame.at(0u)))) return finish(true);
    if ((self->flags & 2u) != 0u && self->f50 == 0u) {
        const u32 result = compute_stepped_amount(game, kind, 0x64u);
        append_pair(game, self, result, 5u);
    }
    return finish(false);
}

// MMusic::getGroups(out, music): builds a list with one string holder for each group of the music object and copies its holder to `out`.
GT_FUNCTION(0x08A3C544u, MMusic_getGroups, Word, (Game &game, u32 out, u32 source_music)) {
    GT_FRAME(0x60u);
    const u32 allocator = frame.at(1u);
    GT_LOCAL(u32, text, 4u);
    GT_LOCAL(u32, element_holder, 8u);
    GT_LOCAL(u32, music_holder, 0xCu);
    const u32 list_holder = frame.at(0x10u);
    const u32 saved_out = frame.at(0x20u);
    put(game, saved_out, out);
    mMusic_holder_from(game, &music_holder, source_music);
    const Ptr<Object_08A3C544_object> object = music_holder;
    if (object == 0u) gt_core_null_object_check(game);
    const Ptr<Object_08ABCA48> source = object->source;
    gt_core_holder_destroy(game, &music_holder);
    const u32 count = get_group_count(game, source);
    ArrayObject_make(game, list_holder, count);
    u32 destination = word(game, saved_out);
    if (static_cast<s32>(count) > 0) {
        u32 index = 0u;
        do {
            const Ptr<Object_08A3C544_vector> vector = word(game, list_holder);
            const u32 element = vector->f14 + (index << 2);
            const u32 item = get_group(game, source, index);
            String_from_text(game, pointer_cast<Object_08B85EB8>(&text), item, allocator);
            StringObject_make(game, &element_holder, &text);
            if (element != address_of(element_holder)) gt_core_holder_reset(game, element, element_holder);
            gt_core_holder_destroy(game, &element_holder);
            const u32 data = text;
            if (data - 0xCu != &g_empty_string_sentinel) {
                const u32 references = exchange_and_add(game, data - 4u, 0xFFFFFFFFu);
                if (static_cast<s32>(references) <= 0) String_free_block(game, data - 0xCu);
            }
            ++index;
        } while (count != index);
        destination = word(game, saved_out);
    }
    if (destination != list_holder) gt_core_holder_reset(game, destination, word(game, list_holder));
    return gt_core_holder_destroy(game, list_holder);
}

} // namespace gt::game
