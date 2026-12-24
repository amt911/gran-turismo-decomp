// Structured rewrites of functions from 08BA3EEC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BA3EEC {

using namespace gt::game::structured;

// Erases the shared pointers [a1, a2) from the vector a0: the tail is assigned down keeping the reference counts,
// 0x08BA8FB0 destroys the leftover ones and the end pointer moves back. Returns a1.
void func_08BA9710(Runtime &rt, AllegrexContext &ctx) {
    const u32 vector = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 last = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const Saved saved(rt, ctx, frame, {{30u, 0x40u}, {23u, 0x3Cu}, {22u, 0x38u}, {17u, 0x24u}, {31u, 0x44u},
                                       {21u, 0x34u}, {20u, 0x30u}, {19u, 0x2Cu}, {18u, 0x28u}, {16u, 0x20u}});
    u32 destination = first;
    const s32 count = signed_of(word(rt, vector + 4u) - last) >> 3;
    if (count > 0) {
        put(rt, frame.at(0x10u), last);
        u32 source = last;
        for (s32 index = 0; index != count; ++index, source += 8u, destination += 8u) {
            put(rt, destination, word(rt, source));
            const u32 previous = word(rt, destination + 4u);
            const u32 block = word(rt, source + 4u);
            if (block == previous) continue;
            retain_block(rt, ctx, block);
            release_block(rt, ctx, word(rt, destination + 4u));
            put(rt, destination + 4u, block);
        }
    }
    call(rt, ctx, 0x08BA8FB0u, {destination, word(rt, vector + 4u), frame.at(0u)});
    const u32 removed = (word(rt, frame.at(0x10u)) - first) & ~7u;
    put(rt, vector + 4u, word(rt, vector + 4u) - removed);
    give(ctx, first);
}

// Constructor: allocates a 0x4B0-byte object, initialises all its members with their defaults and stores it in the holder
// at a0 (object at +0, zero at +4, flag byte at +8). Returns the holder.
void func_08BCCA54(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    put(rt, frame.at(4u), holder);
    const Saved saved(rt, ctx, frame, {{31u, 0x34u}, {30u, 0x30u}, {23u, 0x2Cu}, {22u, 0x28u}, {21u, 0x24u},
                                       {20u, 0x20u}, {19u, 0x1Cu}, {18u, 0x18u}, {17u, 0x14u}, {16u, 0x10u}});
    const u32 object = call(rt, ctx, 0x08B62344u, {0x4B0u});
    call(rt, ctx, 0x08BA0210u, {object});
    call(rt, ctx, 0x08BA0140u, {object});
    call(rt, ctx, 0x08BA1C34u, {object});
    call(rt, ctx, 0x08BA2360u, {object + 4u});
    put_float(rt, object + 4u, 1.0f);
    call(rt, ctx, 0x08BA22D4u, {object + 8u});
    put_float(rt, object + 8u, 0.9f);
    call(rt, ctx, 0x08BA21E4u, {object + 0xCu});
    put_float(rt, object + 0xCu, 1000.0f);
    call(rt, ctx, 0x08BA20F4u, {object + 0x10u});
    put_float(rt, object + 0x10u, 1.0f);
    call(rt, ctx, 0x08BA2004u, {object + 0x14u});
    put(rt, object + 0x14u, 0u);
    call(rt, ctx, 0x08BA1F14u, {object + 0x18u});
    put_float(rt, object + 0x18u, 200.0f);
    call(rt, ctx, 0x08BA1E24u, {object + 0x1Cu});
    put(rt, object + 0x1Cu, 0u);
    call(rt, ctx, 0x08BA1BA8u, {object + 4u});
    call(rt, ctx, 0x08BA1704u, {object + 0x20u});
    call(rt, ctx, 0x08BA1678u, {object + 0x30u});
    put_float(rt, object + 0x30u, 100.0f);
    call(rt, ctx, 0x08BA1588u, {object + 0x34u});
    put_float(rt, object + 0x34u, 1000.0f);
    call(rt, ctx, 0x08BA1498u, {object + 0x38u});
    put(rt, object + 0x38u, 0u);
    call(rt, ctx, 0x08BA1AB8u, {object + 0x20u});

    call(rt, ctx, 0x08BA3718u, {object + 0x3Cu});
    call(rt, ctx, 0x08B9FE44u, {object + 0x3DCu});
    call(rt, ctx, 0x08BA1964u, {object + 0x3DCu});
    call(rt, ctx, 0x08BC624Cu, {object + 0x3ECu});
    put_float(rt, object + 0x3ECu, 1.0f);
    put_float(rt, object + 0x3F0u, 1.0f);
    put_float(rt, object + 0x3F4u, 1.0f);
    put_float(rt, object + 0x3F8u, 0.5f);
    put(rt, frame.at(0u), object + 0x458u);
    call(rt, ctx, 0x08BCC9C8u, {object + 0x3ECu});

    call(rt, ctx, 0x08BCBD68u, {object + 0x3FCu});
    call(rt, ctx, 0x08BCBCDCu, {object + 0x400u});
    call(rt, ctx, 0x08BCBBECu, {object + 0x404u});
    call(rt, ctx, 0x08BCBAFCu, {object + 0x408u});
    call(rt, ctx, 0x08BCBA0Cu, {object + 0x40Cu});
    call(rt, ctx, 0x08BCB91Cu, {object + 0x410u});
    call(rt, ctx, 0x08BCB82Cu, {object + 0x414u});
    call(rt, ctx, 0x08BCB73Cu, {object + 0x418u});
    call(rt, ctx, 0x08BCB64Cu, {object + 0x41Cu});
    call(rt, ctx, 0x08BCB55Cu, {object + 0x420u});
    put_float(rt, object + 0x420u, 0.1f);
    put_float(rt, object + 0x408u, 0.1f);
    put_float(rt, object + 0x410u, 0.1f);
    put_float(rt, object + 0x418u, 0.1f);
    put_float(rt, object + 0x41Cu, 0.5f);
    put_float(rt, object + 0x3FCu, 1.0f);
    put_float(rt, object + 0x400u, 0.5f);
    put_float(rt, object + 0x404u, 0.5f);
    put_float(rt, object + 0x40Cu, 0.5f);
    put_float(rt, object + 0x414u, 0.5f);
    call(rt, ctx, 0x08BCC93Cu, {object + 0x3FCu});

    call(rt, ctx, 0x08BC5B70u, {object + 0x424u});
    call(rt, ctx, 0x08BC5C54u, {object + 0x434u});
    put(rt, object + 0x424u, 0u);
    put_float(rt, object + 0x430u, 1.0f);
    put(rt, object + 0x428u, 0u);
    put(rt, object + 0x42Cu, 0u);
    put_float(rt, object + 0x434u, 1.0f);
    call(rt, ctx, 0x08BCC84Cu, {object + 0x424u});

    call(rt, ctx, 0x08BBA094u, {object + 0x438u});
    call(rt, ctx, 0x08BCC75Cu, {object + 0x438u});
    call(rt, ctx, 0x08BBA094u, {object + 0x448u});
    call(rt, ctx, 0x08BCC66Cu, {object + 0x448u});
    call(rt, ctx, 0x08BBA094u, {object + 0x458u});
    call(rt, ctx, 0x08BCC57Cu, {object + 0x458u});
    call(rt, ctx, 0x08BBA094u, {object + 0x468u});
    call(rt, ctx, 0x08BCC48Cu, {object + 0x468u});
    call(rt, ctx, 0x08BBA094u, {object + 0x478u});
    call(rt, ctx, 0x08BCC39Cu, {object + 0x478u});
    call(rt, ctx, 0x08BBA094u, {object + 0x488u});
    call(rt, ctx, 0x08BCC2ACu, {object + 0x488u});
    call(rt, ctx, 0x08BBA1DCu, {object + 0x498u});
    call(rt, ctx, 0x08BCC1BCu, {object + 0x498u});

    call(rt, ctx, 0x08BC52E0u, {object + 0x49Cu});
    put_float(rt, object + 0x49Cu, 100.0f);
    call(rt, ctx, 0x08BC53B0u, {object + 0x4A0u});
    put_float(rt, object + 0x4A0u, 1000.0f);
    call(rt, ctx, 0x08BC5480u, {object + 0x4A4u});
    put(rt, object + 0x4A4u, 0u);
    call(rt, ctx, 0x08BC5550u, {object + 0x4A8u});
    put8(rt, object + 0x4A8u, 0u);
    call(rt, ctx, 0x08BCC0CCu, {object + 0x49Cu});
    put(rt, object + 0x4ACu, 0u);

    put(rt, holder, 0u);
    put(rt, holder + 4u, 0u);
    put8(rt, holder + 8u, 0u);
    call(rt, ctx, 0x08BBD0E4u, {holder, object, 0u});
    put8(rt, holder + 8u, 1u);
    give(ctx, holder);
}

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

GT_DECOMP(0x08BA9710u, gt::game::st_08BA3EEC::func_08BA9710, gt::ReturnKind::Word);
GT_DECOMP(0x08BCCA54u, gt::game::st_08BA3EEC::func_08BCCA54, gt::ReturnKind::Word);
GT_DECOMP(0x08BD32F8u, gt::game::st_08BA3EEC::func_08BD32F8, gt::ReturnKind::Word);
GT_DECOMP(0x08BD344Cu, gt::game::st_08BA3EEC::func_08BD344C, gt::ReturnKind::Word);
