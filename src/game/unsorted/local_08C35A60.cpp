// Functions that share the helpers of this file.
#include "gt/types/08C3.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08AA.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08C3.hpp"
#include "gt/game/typed.hpp"

namespace gt::game {

using namespace structured;

namespace {

u32 object_of(Game &game, u32 slot) {
    const u32 object = word(game, slot);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

} // namespace

GT_FUNCTION(0x08C35A60u, insertion_sort_by_rank_and_text, Void, (Game &game, Ptr<Object_08C35A60> first, Ptr<Object_08C356C8_1> end)) {
    GT_FRAME(0x60u);
    const u32 temporary = frame.at(0x0u);
    const u32 temporary_slot = frame.at(0x4u);
    const u32 key_slot = frame.at(0xCu);
    const u32 copy = frame.at(0x10u);
    const u32 copy_byte = frame.at(0x14u);
    if (first == end) return;
    u32 element = first + 0xCu;
    if (element == end) return;
    for (;;) {
        const Ptr<u8> key = word(game, element);
        put(game, key_slot, key);
        func_08AAE214(game, copy, element + 4u);
        put8(game, copy_byte, u8_at(game, element + 8u));
        u32 rank = static_cast<u32>(Ptr<Object_08C35A60_given_v2>(object_of(game, copy))->f14);
        Ptr<Object_08C356C8_1> head = object_of(game, first + 4u);
        bool to_front = static_cast<s32>(rank) < static_cast<s32>(head->rank);
        if (!to_front) {
            rank = Ptr<Object_08C35A60_given_v3>(object_of(game, copy))->f14;
            head = object_of(game, first + 4u);
            if (!(static_cast<s32>(head->rank) < static_cast<s32>(rank))) {
                to_front = static_cast<s32>(gt_libc_strcmp(game, key, first->text)) < 0;
            }
        }
        if (to_front) {
            const s32 before = static_cast<s32>(static_cast<u32>(static_cast<s32>(element - first) >> 2) * 0xAAAAAAABu);
            u32 destination = element;
            u32 source = element - 12u;
            for (s32 done = 0; done < before; ++done) {
                put(game, destination, Ptr<Object_08C35A60_source>(source)->f0);
                gt_core_holder_reset(game, destination + 4u, Ptr<Object_08C35A60_source>(source)->f4);
                put8(game, destination + 8u, Ptr<Object_08C35A60_source>(source)->f8);
                source -= 12u;
                destination -= 12u;
            }
            first->text = word(game, key_slot);
            gt_core_holder_reset(game, first + 4u, word(game, copy));
            first->f8 = u8_at(game, copy_byte);
        } else {
            put(game, temporary, key);
            func_08AAE214(game, temporary_slot, copy);
            put8(game, temporary + 8u, u8_at(game, copy_byte));
            insert_record_into_sorted(game, element, temporary, head);
            gt_core_holder_destroy(game, temporary_slot);
        }
        element += 12u;
        gt_core_holder_destroy(game, copy);
        if (element == end) return;
    }
}

} // namespace gt::game
