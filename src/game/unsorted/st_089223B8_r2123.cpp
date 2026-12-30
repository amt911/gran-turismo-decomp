// Structured rewrites of functions from 089223B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/functions/0892.hpp"
#include "gt/functions/0893.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089223B8_r2123 {

using namespace gt::game::structured;

namespace {

static float virtual_float_r2123(Runtime &rt, AllegrexContext &ctx, u32 object, u32 slot, std::initializer_list<u32> arguments,
                                 std::initializer_list<float> floats = {}) {
    return call_float(rt, ctx, word(rt, word(rt, object) + slot), arguments, floats);
}

} // namespace

} // namespace st_089223B8_r2123
} // namespace gt::game

namespace gt::game {

using namespace structured;
using namespace st_089223B8_r2123;

// Fills the table entries of owner (a0) for keys 0x19 and 0x1A of source (a1) at index (a2) with option (a3), unless the key answers (-1,-1).
GT_FUNCTION(0x0892C4B8u, load_converted_table_entries, Void, (Game &game, Ptr<Object_088A3710_1> owner, Ptr<Object_0892C4B8_1> source, u32 index, u32 option)) {
    GT_FRAME(0x190u);
    const Saved saved(game.rt, game.ctx, frame,
                      {{23u, 0x17Cu}, {19u, 0x16Cu}, {30u, 0x180u}, {17u, 0x164u}, {16u, 0x160u}, {31u, 0x184u},
                       {22u, 0x178u}, {21u, 0x174u}, {20u, 0x170u}, {18u, 0x168u}});
    put(game, frame.at(0x150u), owner);
    const u32 first_buffer = frame.at(0xC8u);
    const u32 second_buffer = frame.at(0u);

    const u64 first = find_entry_by_rank_and_value(game, source, 0x19u, option);
    if (first != ~u64{0}) {
        const Ptr<Object_089364AC> context = SpecDB_instance(game);
        load_record_by_key(game, context, 0u, static_cast<u32>(first), static_cast<u32>(first >> 32), frame.at(0x48u));
        const u32 entries = word(game, word(game, frame.at(0x150u)) + 4u) + index * 0x240u;
        for (u32 offset = 0u; offset != 24u; offset += 4u) {
            put(game, frame.at(0x30u) + offset, word(game, frame.at(0x50u) + offset));
            put(game, frame.at(0x18u) + offset, word(game, frame.at(0x68u) + offset));
        }
        for (u32 offset = 0u; offset != 24u; offset += 8u) {
            const Ptr<Object_089364AC> context = SpecDB_instance(game);
            load_record_by_key(game, context, 0u, word(game, frame.at(0x30u) + offset), word(game, frame.at(0x30u) + offset + 4u), first_buffer);
            const Ptr<Object_089364AC> context2 = SpecDB_instance(game);
            load_record_by_key(game, context2, 0u, word(game, frame.at(0x18u) + offset), word(game, frame.at(0x18u) + offset + 4u), second_buffer);
            convert_record_2(game, entries + offset * 0x18u, first_buffer, second_buffer);
        }
    }

    const u64 second = find_entry_by_rank_and_value(game, source, 0x1Au, option);
    if (second == ~u64{0}) {
          // the addiu $v0, -1 before the pair test
        return;
    }
    const Ptr<Object_089364AC> context = SpecDB_instance(game);
    load_record_by_key(game, context, 0u, static_cast<u32>(second), static_cast<u32>(second >> 32), frame.at(0x88u));
    const u32 entries = word(game, word(game, frame.at(0x150u)) + 8u) + index * 0x240u;
    for (u32 offset = 0u; offset != 24u; offset += 4u) {
        put(game, frame.at(0x18u) + offset, word(game, frame.at(0x90u) + offset));
        put(game, frame.at(0x30u) + offset, word(game, frame.at(0xA8u) + offset));
    }
    for (u32 offset = 0u; offset != 24u; offset += 8u) {
        const Ptr<Object_089364AC> context = SpecDB_instance(game);
        load_record_by_key(game, context, 0u, word(game, frame.at(0x18u) + offset), word(game, frame.at(0x18u) + offset + 4u), first_buffer);
        const Ptr<Object_089364AC> context2 = SpecDB_instance(game);
        load_record_by_key(game, context2, 0u, word(game, frame.at(0x30u) + offset), word(game, frame.at(0x30u) + offset + 4u), second_buffer);
        convert_record_2(game, entries + offset * 0x18u, first_buffer, second_buffer);
    }
}

} // namespace gt::game
