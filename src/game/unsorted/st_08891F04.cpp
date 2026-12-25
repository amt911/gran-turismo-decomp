// Structured rewrites of functions from 08891F04 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08891F04 {

using namespace gt::game::structured;

// Builds the car of entry a2 of the data a1 for the object a0 (a3 = context, t0 = car table, t1 = owner of the parts,
// t2 = mode): sets up its parameter, fills one part per 16-byte item of the entry, then applies the item values.
void func_088921E0(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry_offset = argument(ctx, 2) * 32u;
    const u32 context = argument(ctx, 3);
    const u32 owner = argument(ctx, 5);
    const u32 mode = argument(ctx, 6) & 0xFFu;
    GuestFrame frame(ctx, 0x90u);
    const u32 parameter = frame.at(0x0u);
    const u32 item = frame.at(0x8u);
    // Spill slots: the calls may change them, so they are read back from the frame.
    const u32 items_slot = frame.at(0x40u);
    const u32 object_slot = frame.at(0x44u);
    const u32 header_slot = frame.at(0x48u);
    const u32 table_slot = frame.at(0x4Cu);
    const u32 count_slot = frame.at(0x50u);
    put(rt, header_slot, argument(ctx, 1));
    const u32 data = word(rt, argument(ctx, 1) + 0xDCu);
    put(rt, object_slot, argument(ctx, 0));
    const u32 entry = __builtin_bswap32(data) + entry_offset;
    put(rt, table_slot, argument(ctx, 4));

    call(rt, ctx, 0x088A79ACu, {parameter, 0u, entry_offset, context});
    const u32 found = call(rt, ctx, 0x088DCD28u, {word(rt, table_slot), context});
    call(rt, ctx, 0x088A6DE4u, {parameter, __builtin_bswap32(word(rt, entry + 4u))});
    if (mode != 0u) {
        call(rt, ctx, guest::deep_copy, {found + 8u, parameter});
        call(rt, ctx, 0x088A1A3Cu, {word(rt, word(rt, object_slot) + 0x90u), context, parameter, 0u});
    } else {
        call(rt, ctx, 0x088A4068u, {found, parameter});
    }

    const u32 items = __builtin_bswap32(word(rt, entry + 0x14u));
    put(rt, count_slot, entry + 0x10u);
    put(rt, items_slot, items);
    u32 source = items;
    for (s32 index = 0; index < signed_of(__builtin_bswap32(word(rt, entry + 0x10u))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        call(rt, ctx, 0x08897B8Cu, {item});
        const u32 value = word(rt, source);
        const u64 code = call_wide(rt, ctx, guest::car_code, {parameter});
        call(rt, ctx, 0x08897F60u, {item, __builtin_bswap32(value), static_cast<u32>(code), static_cast<u32>(code >> 32)});
        if (mode != 0u) {
            call(rt, ctx, 0x08897470u, {part + 0x20u, item});
        } else {
            call(rt, ctx, 0x088981E0u, {part, item});
        }
        call(rt, ctx, 0x088978B4u, {item});
        source += 0x10u;
    }

    if (mode == 1u) {
        const u32 value = __builtin_bswap32(word(rt, entry + 8u));
        call(rt, ctx, 0x088A13F4u, {word(rt, word(rt, object_slot) + 0x90u), context, value});
        call(rt, ctx, 0x088DD714u, {word(rt, table_slot), context, context});
    }
    call(rt, ctx, 0x088A2240u, {word(rt, word(rt, object_slot) + 0x90u), context, __builtin_bswap32(word(rt, entry + 8u))});
    const u32 header = word(rt, header_slot);
    if (word(rt, header + 0xE4u) != 0u) {
        const u32 object = word(rt, object_slot);
        const u32 flag = word(rt, header + 0x68u);
        const u32 value = __builtin_bswap32(word(rt, entry + 0xCu));
        call(rt, ctx, 0x088DA7ACu, {word(rt, object + 0x8Cu), context, value, flag != 0u ? 1u : 0u});
    }

    u32 record = word(rt, items_slot);
    s32 index = 0;
    for (; index < signed_of(__builtin_bswap32(word(rt, word(rt, count_slot)))); ++index) {
        const u32 part = call(rt, ctx, 0x088984C4u, {owner, context, static_cast<u32>(index)});
        const u32 value = __builtin_bswap32(word(rt, record + 4u));
        call_virtual(rt, ctx, part, 0x70u, {part, context, value});
        record += 0x10u;
    }
    call(rt, ctx, 0x088A7548u, {parameter, context, static_cast<u32>(index)});
}

} // namespace st_08891F04
} // namespace gt::game

GT_DECOMP(0x088921E0u, gt::game::st_08891F04::func_088921E0, gt::ReturnKind::Word);
