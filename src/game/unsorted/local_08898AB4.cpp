// Functions that share the helpers of this file.
#include "gt/types/0886.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/08A0.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088B.hpp"
#include "gt/functions/088F.hpp"
#include "gt/functions/0896.hpp"
#include "gt/functions/08A0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

static void copy_sub_object_355(Game &game, u32 target, u32 source) {
    if (source == target) return;
    Vector4_assign(game, target, source);
    put(game, target + 0x10u, word(game, source + 0x10u));
}

} // namespace

// Refreshes `self`: asks the object at +0x40 about its four entries, updates its 4x2 cells and hands its type-1 attributes to that object.
GT_FUNCTION(0x08898AB4u, Class_08CC20A8_refresh_slot_entries, Word, (Game &game, Ptr<Object_08865F04_2> self)) {
    GT_FRAME(0x20u);
    Ptr<Object_08898AB4_result> result = func_088B1330(game);
    if (result != 0u) {
        for (u32 i = 0u; i < 4u; ++i) {
            const Ptr<Object_088984E4> object = word(game, self + 0x40u);
            const Ptr<Object_08898AB4_result> accepted = call_virtual(game, object, 0x1Cu, {object, i}).v0;
            result = accepted;
            if (accepted != 0u) {
                result = pass_entry_record_to_object(game, word(game, self + 0x34u), word(game, self + 0x40u), i);
            }
        }
    }
    const Ptr<Object_088984E4> object = word(game, self + 0x40u);
    call_virtual(game, object, 0x18u, {object});
    for (u32 row = 0u; row < 4u; ++row) {
        for (u32 column = 0u; column < 2u; ++column) {
            const u32 cell = get_slot_object(game, self, row, column);
            if (cell != 0u) func_08898EB0(game);
        }
    }
    for (u32 index = 0u; index < 4u; ++index) {
        const Ptr<Object_08898AB4_result> entry = get_selected_slot_object(game, self, index);
        result = entry;
        if (entry == 0u) continue;
        const Ptr<Object_0885C1D0_3> handler = address_of(entry->handler);
        result = CarDriverParameter_type(game, handler);
        if (result != 1u) continue;
        const u32 found = is_key_result_one(game, self, index);
        const Ptr<Object_088984E4> receiver = word(game, self + 0x40u);
        const Ptr<Object_088984E4_2> attribute = func_088970E0(game, handler);
        result = apply_expanded_byte_groups(game, receiver, index, attribute, found);
    }
    return result;
}

// Copies `source` into record `index` at object+0xA8, propagating to the previous record in state 1 or the next one in state 0.
GT_FUNCTION(0x08A05FA4u, mColorInterpolator_setStartValue, Word, (Game &game, Ptr<Object_08A05FA4> object, u32 index, Ptr<Object_08A05FA4_2> source)) {
    GT_FRAME(0x20u);
    const Ptr<Object_08A05FA4_vector> vector = address_of(object->fA8);
    const u32 offset = index * 96u;
    copy_sub_object_355(game, vector->begin + offset + 0x20u, source);
    Ptr<Object_08A05FA4_begin> begin = vector->begin;
    if (word(game, begin + offset + 8u) == 0u && signed_of(index - 1u) >= 0) {
        const Ptr<Object_08A05FA4_begin> previous = begin + (index - 1u) * 96u;
        if (previous->f8 == 1u) copy_sub_object_355(game, previous + 0x20u, source);
    }
    begin = vector->begin;
    const Ptr<Object_08A05FA4_record> record = begin + offset;
    if (record->f8 != 1u) return record;
    const s32 shifted = signed_of(vector->f4 - begin) >> 5;
    const s32 count = static_cast<s32>(static_cast<u32>(shifted) * 0xAAAAAAABu);
    const u32 next_index = index + 1u;
    if (signed_of(next_index) >= count) return 0xAAAAAAABu;
    const Ptr<Object_08A05FA4_begin> next = begin + next_index * 96u;
    if (next->f8 != 0u) return next;
    const Ptr<Object_08A05FA4_target> target = address_of(next->target);
    if (source == target) return next;
    const u32 left = Vector4_assign(game, target, source);
    target->start_value = source->start_value;
    return left;
}

} // namespace gt::game
