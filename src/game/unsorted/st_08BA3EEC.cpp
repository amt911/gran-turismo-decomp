// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA3EEC {

using namespace gt::game::structured;

// Applies 0x08AF2978 to each code in [a1, a2) that 0x089063A8 accepts, using the record at a3, then copies the record to
// a0 and returns a0.
void func_08BD32F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), word(rt, record));
    const Saved saved(rt, ctx, frame, {{30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {23u, 0x3Cu},
                                       {20u, 0x30u}, {18u, 0x28u}, {31u, 0x44u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 field_10 = word(rt, record + 0x10u);
    const u32 table = word(rt, record + 0xCu);
    const u32 field_4 = word(rt, record + 4u);
    const u32 filter = word(rt, record + 8u);
    for (u32 cursor = first; cursor != end;) {
        const u32 code = u16_at(rt, cursor);
        const u32 accepted = call(rt, ctx, 0x089063A8u, {table, filter, code});
        cursor += 2u;
        if (accepted == 0u) continue;
        put16(rt, frame.at(0u), code);
        const u32 found = call(rt, ctx, 0x08BD32A8u, {field_4, frame.at(0u)});
        const u32 entry = word(rt, table + 0x30u) + code * 48u + 4u;
        const float value = call_float(rt, ctx, 0x08906304u, {field_10, entry});
        call(rt, ctx, 0x08AF2978u, {word(rt, frame.at(0x10u)), found}, {value});
    }
    put(rt, destination + 0x10u, field_10);
    give(ctx, destination);
    put(rt, destination + 4u, field_4);
    put(rt, destination + 8u, filter);
    put(rt, destination, word(rt, frame.at(0x10u)));
    put(rt, destination + 0xCu, table);
}

// Applies 0x08AF10C4 to each code in [a1, a2) that 0x089063A8 accepts, using the record at a3, then copies the record to
// a0 and returns a0.
void func_08BD344C(Runtime &rt, AllegrexContext &ctx) {
    const u32 destination = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 end = argument(ctx, 2);
    const u32 record = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(0x10u), word(rt, record));
    const Saved saved(rt, ctx, frame, {{30u, 0x40u}, {22u, 0x38u}, {21u, 0x34u}, {19u, 0x2Cu}, {23u, 0x3Cu},
                                       {20u, 0x30u}, {18u, 0x28u}, {31u, 0x44u}, {17u, 0x24u}, {16u, 0x20u}});
    const u32 field_10 = word(rt, record + 0x10u);
    const u32 table = word(rt, record + 0xCu);
    const u32 field_4 = word(rt, record + 4u);
    const u32 filter = word(rt, record + 8u);
    for (u32 cursor = first; cursor != end;) {
        const u32 code = u16_at(rt, cursor);
        const u32 accepted = call(rt, ctx, 0x089063A8u, {table, filter, code});
        cursor += 2u;
        if (accepted == 0u) continue;
        put16(rt, frame.at(0u), code);
        const u32 found = call(rt, ctx, 0x08BD32A8u, {field_4, frame.at(0u)});
        const u32 entry = word(rt, table + 0x30u) + code * 48u + 4u;
        const float value = call_float(rt, ctx, 0x08906304u, {field_10, entry});
        call(rt, ctx, 0x08AF10C4u, {word(rt, frame.at(0x10u)), found}, {value});
    }
    put(rt, destination + 0x10u, field_10);
    give(ctx, destination);
    put(rt, destination + 4u, field_4);
    put(rt, destination + 8u, filter);
    put(rt, destination, word(rt, frame.at(0x10u)));
    put(rt, destination + 0xCu, table);
}

} // namespace st_08BA3EEC
} // namespace gt::game

GT_DECOMP(0x08BD32F8u, gt::game::st_08BA3EEC::func_08BD32F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD344Cu, gt::game::st_08BA3EEC::func_08BD344C, gt::ReturnKind::Word);
