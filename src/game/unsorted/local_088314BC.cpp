// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/0893.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0882.hpp"
#include "gt/functions/0883.hpp"
#include "gt/functions/0885.hpp"
#include "gt/functions/088D.hpp"
#include "gt/functions/0893.hpp"
#include "gt/functions/08A5.hpp"
#include "gt/functions/08A8.hpp"
#include "gt/functions/08B0.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

namespace {

// Sums the pages reported by the virtual member of every object in the global list.
u32 sum_pages_of_list(Game &game, u32 member_offset) {
    GT_FRAME(0x10u);
    u32 node = g_item_list_head;
    u32 total = 0u;
    while (node != 0u) {
        const u32 object = word(game, node + 4u);
        const GuestResult result = call_virtual(game, object, member_offset, {object});
        const u32 size = result.v0;
        const u32 high = result.v1;
        const u32 rounded = size + 0x3FFu;
        const u32 carry = rounded < size ? 1u : 0u;
        node = word(game, node);
        total += ((carry + high) << 22) | (rounded >> 10);
    }
    return total;
}

// Resolves the holder's object into a script context and destroys the holder.
u32 script_context_010(Game &game, u32 holder, u32 source) {
    mOrganizer_holder_from(game, holder, source);
    const u32 held = word(game, holder);
    if (held == 0u) gt_core_null_object_check(game);
    const u32 context = func_088294D0(game, held);
    gt_core_holder_destroy(game, holder);
    return context;
}

// Reads the object pointer, checking it is non-null.
u32 checked_object_010(Game &game, u32 pointer) {
    const u32 object = word(game, pointer);
    if (object == 0u) gt_core_null_object_check(game);
    return object;
}

// Moves the holder's object into the destination holder and destroys the source holder; answers the destroy result.
u32 move_holder_010(Game &game, u32 destination, u32 holder) {
    if (destination != holder) gt_core_holder_reset(game, destination, word(game, holder));
    return gt_core_holder_destroy(game, holder);
}

} // namespace

// Calls 0x088DF324 with the context's converted value and the virtual +0x3C of the object at a3 (-1 when count (a2) is
// not positive) and stores the integer answer in the destination (a0).
GT_FUNCTION(0x088314BCu, MOrganizer_getDisplayBestLapTime, Word, (Game &game, u32 destination, u32 source, u32 count, Ptr<Object_088314BC_3> pointer)) {
    GT_FRAME(0x30u);
    GT_LOCAL(u32, local_0, 0u);
    GT_LOCAL(u32, local_4, 4u);
    const Ptr<Object_0885EDEC> context = script_context_010(game, address_of(local_4), source);
    const Ptr<Object_08865F04_2> converted = func_0885EDEC(game, context);
    u32 value = 0xFFFFFFFFu;
    if (signed_of(count) > 0) {
        const u32 object = checked_object_010(game, pointer);
        value = call_virtual(game, object, 0x3Cu, {object}).v0;
    }
    const u32 result = get_best_lap_time(game, converted, value, 0u);
    adhoc_new_integer_object(game, address_of(local_0), result);
    return move_holder_010(game, destination, address_of(local_0));
}

// Looks up the record of the 64-bit id at self+0xE0/+0xE4, passes its bytes +7 and +8 to 0x089324EC and stores the answer
// at self+0x14E. Answers 1 when the lookup of the id succeeds, else 0.
GT_FUNCTION(0x08934090u, load_one_converted_byte, Word, (Game &game, Ptr<Object_0892C9F0> self)) {
    Frame frame(game, 0x20u);
    auto &[runtime, context] = game;
    SavedAndReloaded saved(runtime, context, frame, {{16u, 0x10u}, {17u, 0x14u}, {18u, 0x18u}, {31u, 0x1Cu}});
    const u32 key_low = word(game, self + 0xE0u);
    const u32 key_high = word(game, self + 0xE4u);
    const Ptr<Object_089364AC> holder = SpecDB_instance(game);
    u32 answer = 0u;
    if (has_key_for_ids(game, holder, 0u, key_low, key_high) != 0u) {
        const Ptr<Object_089364AC> again = SpecDB_instance(game);
        load_record_by_key(game, again, 0u, key_low, key_high, frame.at(0u));
        const u32 first = u8_at(game, frame.at(7u));
        const u32 second = u8_at(game, frame.at(8u));
        put8(game, self + 0x14Eu, func_089324EC(game, self, 1u, first, second));
        answer = 1u;
    }
    return answer;
}

// Looks up the record of the 64-bit id at self+0x68/+0x6C and copies its byte +0x25 to self+0x155. Answers 1 when the
// lookup of the id succeeds, else 0.
GT_FUNCTION(0x08934120u, load_record_flag_byte, Word, (Game &game, Ptr<Object_08934120> self)) {
    Frame frame(game, 0x40u);
    auto &[runtime, context] = game;
    SavedAndReloaded saved(runtime, context, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {31u, 0x3Cu}});
    const u32 key_low = self->key_low;
    const u32 key_high = self->key_high;
    const Ptr<Object_089364AC> holder = SpecDB_instance(game);
    u32 answer = 0u;
    if (has_key_for_ids(game, holder, 0u, key_low, key_high) != 0u) {
        const Ptr<Object_089364AC> again = SpecDB_instance(game);
        load_record_by_key(game, again, 0u, key_low, key_high, frame.at(0u));
        self->f155 = u8_at(game, frame.at(0x25u));
        answer = 1u;
    }
    return answer;
}

// Sums the pages reported by the virtual member at +0x44 of every object in the global list.
GT_FUNCTION(0x08B0D510u, sum_needed_pages, Word, (Game &game)) {
    return sum_pages_of_list(game, 0x44u);
}

// Sums the pages reported by the virtual member at +0x40 of every object in the global list.
GT_FUNCTION(0x08B0D790u, sum_freeable_pages, Word, (Game &game)) {
    return sum_pages_of_list(game, 0x40u);
}

} // namespace gt::game
