// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/functions/0889.hpp"
#include "gt/functions/088A.hpp"
#include "gt/functions/088D.hpp"
#include "gt/game/typed.hpp"
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {

using namespace structured;

// Builds the car of entry a2 of the data a1 for the object a0 (a3 = context, t0 = car table, t1 = owner of the parts,
// t2 = mode): sets up its parameter, fills one part per 16-byte item of the entry, then applies the item values.
GT_FUNCTION(0x088921E0u, func_088921E0, Word, (Game &game, u32 a0, u32 a1, u32 a2, u32 context, u32 a4, u32 owner, u32 a6)) {
    const u32 entry_offset = a2 * 32u;
    const u32 mode = a6 & 0xFFu;
    Frame frame(game, 0x90u);
    const u32 parameter = frame.at(0x0u);
    const u32 item = frame.at(0x8u);
    // Spill slots: the calls may change them, so they are read back from the frame.
    const u32 items_slot = frame.at(0x40u);
    const u32 object_slot = frame.at(0x44u);
    const u32 header_slot = frame.at(0x48u);
    const u32 table_slot = frame.at(0x4Cu);
    const u32 count_slot = frame.at(0x50u);
    put(game, header_slot, a1);
    const u32 data = word(game, a1 + 0xDCu);
    put(game, object_slot, a0);
    const u32 entry = __builtin_bswap32(data) + entry_offset;
    put(game, table_slot, a4);

    func_088A79AC(game, parameter, 0u);
    const u32 found = func_088DCD28(game, word(game, table_slot), context);
    func_088A6DE4(game, parameter, __builtin_bswap32(word(game, entry + 4u)));
    if (mode != 0u) {
        CarParameter_deep_copy(game, found + 8u, parameter);
        func_088A1A3C(game, word(game, word(game, object_slot) + 0x90u), context, parameter, 0u);
    } else {
        func_088A4068(game, found, parameter);
    }

    const u32 items = __builtin_bswap32(word(game, entry + 0x14u));
    put(game, count_slot, entry + 0x10u);
    put(game, items_slot, items);
    u32 source = items;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(game, entry + 0x10u))); ++index) {
        const u32 part = func_088984C4(game, owner, context, static_cast<u32>(index));
        func_08897B8C(game, item);
        const u32 value = word(game, source);
        CarParameter_car_code(game, parameter);
        func_08897F60(game, item, __builtin_bswap32(value));
        if (mode != 0u) {
            func_08897470(game, part + 0x20u, item);
        } else {
            func_088981E0(game, part, item);
        }
        func_088978B4(game, item);
        source += 0x10u;
    }

    if (mode == 1u) {
        const u32 value = __builtin_bswap32(word(game, entry + 8u));
        func_088A13F4(game, word(game, word(game, object_slot) + 0x90u), context, value);
        func_088DD714(game, word(game, table_slot), context, context);
    }
    func_088A2240(game, word(game, word(game, object_slot) + 0x90u), context, __builtin_bswap32(word(game, entry + 8u)));
    const u32 header = word(game, header_slot);
    if (word(game, header + 0xE4u) != 0u) {
        const u32 object = word(game, object_slot);
        const u32 flag = word(game, header + 0x68u);
        const u32 value = __builtin_bswap32(word(game, entry + 0xCu));
        func_088DA7AC(game, word(game, object + 0x8Cu), context, value, flag != 0u ? 1u : 0u);
    }

    u32 record = word(game, items_slot);
    s32 index = 0;
    for (; index < signed_of(__builtin_bswap32(word(game, word(game, count_slot)))); ++index) {
        const u32 part = func_088984C4(game, owner, context, static_cast<u32>(index));
        const u32 value = __builtin_bswap32(word(game, record + 4u));
        call_virtual(game, part, 0x70u, {part, context, value});
        record += 0x10u;
    }
    return func_088A7548(game, parameter);
}

} // namespace gt::game
