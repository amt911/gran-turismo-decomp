// Functions that share the helpers of this file.
#include "gt/globals/08D77.hpp"
#include "gt/types/088F.hpp"
#include "gt/types/0890.hpp"
#include "gt/types/0891.hpp"
#include "gt/types/08C5.hpp"
#include "gt/types/08C7.hpp"
#include "gt/types/shared.hpp"
#include "gt/functions/0890.hpp"
#include "gt/functions/0891.hpp"
#include "gt/functions/08B3.hpp"
#include "gt/functions/08B6.hpp"
#include "gt/functions/08C5.hpp"
#include "gt/functions/08C7.hpp"
#include "gt/game/typed.hpp"


namespace gt::game {

using namespace structured;

// When 0x08906398(object) holds: applies +0x154 of *object to the engine (+0x48 of *object's +0x14) if positive,
// then ends with 0x089061F4(engine, source's +0x1C).
GT_FUNCTION(0x0890640Cu, update_engine_playback, Void, (Game &game, Ptr<Object_0890640C> object, Ptr<Object_088FBDC0_1> source)) {
    GT_FRAME(0x20u);
    if (func_08906398(game, pointer_cast<Object_08906378>(object)) == 0u) return;
    const float first = object->f0->f154;
    const float second = source->f1C;  // read before the first call
    if (0.0f < first) adjust_children_by_playback_value(game, object->f0->f14->f48, first);
    const Ptr<Object_08905EB4> engine = object->f0->f14->f48;
    frame.close();
    advance_playback_time(game, engine, second);
}

// Tests the entry (word at array + index * 4 + 8): 1 when 0x089277BC(entry) is 0 and the object 0x08918040(array, 0)
// has a null word at +0x9C, or when 0x089277BC(entry) is 0 and 0x0891FF94(entry) is non-zero; otherwise 0.
// The second argument of 0x089277BC (entry address, then 0) reaches the method behind it, so it is passed by address.
GT_FUNCTION(0x08918068u, test_entry_outside_set_or_null, Word, (Game &game, Ptr<Object_08917938> array, u32 index)) {
    GT_FRAME(0x10u);
    const u32 address = array + index * 4u;
    const Ptr<Object_0891FF94> entry = array->entries[index];
    if (call_address(game, 0x089277BCu, {entry, address}).v0 == 0u) {
        const Ptr<Object_08918040_result> found = get_indexed_entry_data(game, array, 0u);
        if (found->f9C == 0u) return 1u;
    }
    if (call_address(game, 0x089277BCu, {entry, 0u}).v0 == 0u) {
        if (is_state_outside_set(game, entry) != 0u) return 1u;
    }
    return 0u;
}

// Calls 0x08B3F838 on the object, then ends with 0x08B3F7A8 on it.
GT_FUNCTION(0x08B3FA6Cu, clear_record_and_forward, Word, (Game &game, Ptr<u8> object)) {
    GT_FRAME(0x10u);
    clear_record_words_and_bytes(game, object);
    frame.close();
    return func_08B3F7A8(game, pointer_cast<Object_08B3F7A8>(object));
}

// Calls virtual +8 of the object on a copy of the record; mode, option and extra are passed as signed bytes.
// Returns the method's v0, and as high word the frame word whose low byte is the method's v1.
GT_FUNCTION(0x08C5A2B4u, func_08C5A2B4, DoubleWord, (Game &game, Ptr<Object_08C5A2B4> object, Ptr<Object_08C5A2B4_1> record, u32 third, u32 mode, u32 fifth, u32 option, u32 extra)) {
    GT_FRAME(0x30u);
    const Ptr<Object_08C5A2B4_table> table = object->table;
    const u32 tag = record->tag;
    const u32 value = record->f0;
    const u32 method = table->f8;
    put8(game, frame.at(0xCu), tag);
    put(game, frame.at(8u), value);
    high_word_before(game, tag);
    const u32 signed_mode = static_cast<u32>(static_cast<s32>(static_cast<s8>(mode)));
    const u32 signed_option = static_cast<u32>(static_cast<s32>(static_cast<s8>(option)));
    const u32 signed_extra = static_cast<u32>(static_cast<s32>(static_cast<s8>(extra)));
    const GuestResult result = call_pointer(game, method, {object, frame.at(8u), third, signed_mode, fifth, signed_option, signed_extra});
    put(game, frame.at(0x14u), result.v1);
    put8(game, frame.at(4u), result.v1);
    return pair(result.v0, word(game, frame.at(4u)));
}

// Drops a reference of the block (count at +8) unless it is the sentinel 0x08D77498; when no positive count is
// left, ends with 0x08C74884 on the block. The second argument is not read here.
GT_FUNCTION(0x08C74B00u, release_string_block, Void, (Game &game, Ptr<Object_08C74B00> block, u32)) {
    GT_FRAME(0x10u);
    if (block == &g_empty_string_rep) return;
    if (static_cast<s32>(exchange_and_add(game, address_of(block->reference_count), 0xFFFFFFFFu)) > 0) return;
    frame.close();
    func_08C74884(game, block);
}

} // namespace gt::game
