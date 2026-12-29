// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/types/shared.hpp"
#include "gt/types/0889.hpp"
#include "gt/types/088A.hpp"
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the car of entry `entry_index` of `data` for the object `target` (`owner` is the owner of the parts):
// sets up its parameter, fills one part per 16-byte item of the entry, then applies the item values.
GT_FUNCTION(0x088921E0u, func_088921E0, Word, (Game &game, u32 target, Ptr<Object_088921E0_1> data, u32 entry_index, u32 context, u32 car_table, Ptr<Object_08865F04_2> owner, u32 mode_word)) {
    const u32 entry_offset = entry_index * 32u;
    const u32 mode = mode_word & 0xFFu;
    GT_FRAME(0x90u);
    GT_LOCAL(Object_0881AFA0_1, parameter, 0u);
    const u32 item = frame.at(0x8u);
    // Spill slots: the calls may change them, so they are read back from the frame.
    const u32 items_slot = frame.at(0x40u);
    const u32 object_slot = frame.at(0x44u);
    const u32 header_slot = frame.at(0x48u);
    const u32 table_slot = frame.at(0x4Cu);
    const u32 count_slot = frame.at(0x50u);
    put(game, header_slot, data);
    const u32 entries = data->fDC;
    put(game, object_slot, target);
    const Ptr<Object_088921E0_entry> entry = __builtin_bswap32(entries) + entry_offset;
    put(game, table_slot, car_table);

    func_088A79AC(game, &parameter, 0u);
    const Ptr<Object_088A3654> found = func_088DCD28(game, word(game, table_slot), context);
    func_088A6DE4(game, &parameter, __builtin_bswap32(entry->f4));
    if (mode != 0u) {
        CarParameter_deep_copy(game, address_of(found->f8), &parameter);
        func_088A1A3C(game, word(game, word(game, object_slot) + 0x90u), context, &parameter, 0u);
    } else {
        func_088A4068(game, found, pointer_cast<Object_088A4068_1>(&parameter));
    }

    const Ptr<Object_088921E0_items> items = __builtin_bswap32(entry->f14);
    put(game, count_slot, entry + 0x10u);
    put(game, items_slot, items);
    Ptr<Object_088921E0_items> source = items;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(entry->f10)); ++index) {
        const Ptr<Object_088981E0> part = func_088984C4(game, owner, context, static_cast<u32>(index));
        func_08897B8C(game, item);
        const u32 item_word = source->f0;
        CarParameter_car_code(game, address_of(parameter));
        func_08897F60(game, item, __builtin_bswap32(item_word));
        if (mode != 0u) {
            func_08897470(game, address_of(part->f20), item);
        } else {
            func_088981E0(game, part, item);
        }
        func_088978B4(game, item);
        ++source;
    }

    if (mode == 1u) {
        const u32 entry_value = __builtin_bswap32(entry->f8);
        func_088A13F4(game, word(game, word(game, object_slot) + 0x90u), context, entry_value);
        func_088DD714(game, word(game, table_slot), context, context);
    }
    func_088A2240(game, word(game, word(game, object_slot) + 0x90u), context, __builtin_bswap32(entry->f8));
    const Ptr<Object_088921E0_header> header = word(game, header_slot);
    if (header->fE4 != 0u) {
        const Ptr<Object_088921E0_object> object = word(game, object_slot);
        const u32 flag = header->f68;
        const u32 entry_value = __builtin_bswap32(entry->fC);
        func_088DA7AC(game, object->f8C, context, entry_value, flag != 0u ? 1u : 0u);
    }

    Ptr<Object_088921E0_record> record = word(game, items_slot);
    s32 index = 0;
    for (; index < signed_of(__builtin_bswap32(word(game, word(game, count_slot)))); ++index) {
        const u32 part = func_088984C4(game, owner, context, static_cast<u32>(index));
        const u32 record_value = __builtin_bswap32(record->f4);
        call_virtual(game, part, 0x70u, {part, context, record_value});
        ++record;
    }
    return func_088A7548(game, &parameter);
}

} // namespace gt::game
