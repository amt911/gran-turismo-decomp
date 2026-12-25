// Structured rewrites of functions from 0885D868 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0885D868 {

using namespace gt::game::structured;

// Fills row a1 of the table a0 from a2 (0x08897470 on the 48-byte cell at +0x58), marks its byte at +0x40 and sets its word at +0x44 to -1.
void func_0885D868(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08897470u, {table + row * 48u + 0x58u, source});
    put8(rt, table + row + 0x40u, 1u);
    put(rt, table + row * 4u + 0x44u, 0xFFFFFFFFu);
    give(ctx, 1u);
}

// Copies (0x08897470) the cell of row a2 of the table a0 into row a1 and gives row a1 the word at +0x118 of column a2, unless that word is -1.
void func_0885D8CC(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    const u32 row = argument(ctx, 1);
    const u32 column = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 key_address = table + column * 4u;
    const u32 key = word(rt, key_address + 0x118u);
    give(ctx, 0xFFFFFFFFu);
    if (key != 0xFFFFFFFFu) {
        call(rt, ctx, 0x08897470u, {table + row * 48u + 0x58u, table + column * 48u + 0xB8u, key_address});
        put(rt, table + row * 4u + 0x44u, key);
    }
}

// Counts how many of the two words at a0+0x118 are not -1.
void func_0885D9E4(Runtime &rt, AllegrexContext &ctx) {
    const u32 table = argument(ctx, 0);
    u32 used = 0u;
    for (u32 i = 0u; i < 2u; ++i) {
        if (word(rt, table + i * 4u + 0x118u) != 0xFFFFFFFFu) ++used;
    }
    give(ctx, used);
}

// Resets the record a0: copies a1 into the parameters at +0x50 and those into +0x120, clears both slots, then loads slot 0 from a2.
void func_0885DB58(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    const u32 original = argument(ctx, 1);
    const u32 source = argument(ctx, 2);
    const u32 parameters = record + 0x50u;
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, guest::deep_copy, {parameters, original});
    call(rt, ctx, guest::set_target, {parameters, 0u});
    call(rt, ctx, guest::deep_copy, {record + 0x120u, parameters});
    put8(rt, record + 0x15u, 0u);
    for (u32 i = 0u; i < 2u; ++i) {
        put8(rt, record + 0x40u + i, 0u);
        put(rt, record + 0x44u + i * 4u, 0xFFFFFFFFu);
    }
    give(ctx, record + 8u);
    call(rt, ctx, 0x08897470u, {record + 0x58u, source, 0xFFFFFFFFu});
    put8(rt, record + 0x40u, 1u);
}

// Passes what 0x088CBFD4 returns for a0 to 0x088CB430 together with a1.
void func_0885E22C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 found = call(rt, ctx, 0x088CBFD4u, {object, value});
    call(rt, ctx, 0x088CB430u, {found, value});
}

// The signed halfword at +0x1E of 80-byte entry a1 (from +0x4120 of the data a0 points to), or -1 when the entry's byte +0x18 is set.
void func_0885E570(Runtime &rt, AllegrexContext &ctx) {
    const u32 entry = word(rt, argument(ctx, 0)) + argument(ctx, 1) * 80u + 0x4120u;
    s32 result = -1;
    if (u8_at(rt, entry + 0x18u) == 0u) result = s16_at(rt, entry + 0x1Eu);
    give(ctx, static_cast<u32>(result));
}

// Calls 0x0885E170 on the object a0 points to, the other arguments unchanged.
void func_0885EF5C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x0885E170u,
         {word(rt, argument(ctx, 0)), argument(ctx, 1), argument(ctx, 2), argument(ctx, 3), argument(ctx, 4), argument(ctx, 5),
          argument(ctx, 6), argument(ctx, 7)});
}

// When the flag a2 is set: asks 0x088DA588 about the handle of a0 and calls virtual +0x1C of the answer with 1;
// then, if the flag a3 is set too, goes on to 0x0885F66C(a0, a1).
void func_0885F6EC(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 slot = argument(ctx, 1);
    const u32 enabled = argument(ctx, 2) & 0xFFu;
    const u32 refresh = argument(ctx, 3) & 0xFFu;
    {
        GuestFrame frame(ctx, 0x10u);
        const u32 data = word(rt, self);
        const u32 handle = word(rt, data + 0x5ACu);
        give(ctx, data);
        if (enabled == 0u) return;
        const u32 object = call(rt, ctx, 0x088DA588u, {handle, slot, enabled, argument(ctx, 3)});
        if (object != 0u) {
            const u32 table = word(rt, object);
            give(ctx, table);
            call(rt, ctx, word(rt, table + 0x1Cu), {object, 1u});
        }
        if (refresh == 0u) return;
    }
    tail_call(ctx, 0x0885F66Cu, {self, slot});
}

// When the handle of a0 passes 0x088D9FAC, fails 0x088DA0BC and a1 is set: reports every entry that 0x088DC90C answers 1 for
// to 0x088D4D04 with a1, then goes on to 0x088D6B6C(handle, a1).
void func_0885F844(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    u32 handle = 0u;
    {
        GuestFrame frame(ctx, 0x20u);
        const u32 data = word(rt, self);
        handle = word(rt, data + 0x5ACu);
        give(ctx, data);
        if (call(rt, ctx, 0x088D9FACu, {handle}) == 0u) return;
        if (call(rt, ctx, 0x088DA0BCu, {handle}) != 0u) return;
        if (value == 0u) return;
        for (s32 index = 0; index < signed_of(call(rt, ctx, 0x088D9F80u, {handle})); ++index) {
            const u32 status = call(rt, ctx, 0x088DC90Cu, {handle, static_cast<u32>(index)});
            const u32 offset = static_cast<u32>(index) * 80u;
            if (status == 1u) {
                const u32 entry = offset + word(rt, self);
                const u32 built =
                    call(rt, ctx, 0x0885E41Cu, {self, offset, word(rt, entry + 0x4158u), word(rt, entry + 0x415Cu)});
                call(rt, ctx, 0x088D4D04u, {value, static_cast<u32>(index), static_cast<u32>(s8_at(rt, built + 0x16u))});
            }
        }
        give(ctx, 0u);  // the failed `index < count` test
    }
    tail_call(ctx, 0x088D6B6Cu, {handle, value});
}

// When a0+4 is set: stores the byte a1 at a0+0x24 and at +0xB of each of the (up to 4) objects 0x088F8EE8 lists for a0+0xC.
void func_08865F7C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 value = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const u32 owner = word(rt, self + 4u);
    if (owner == 0u) return;
    put8(rt, self + 0x24u, value & 0xFFu);
    const u32 key = call(rt, ctx, 0x0892BB04u, {owner, value});
    const s32 count = signed_of(call(rt, ctx, 0x088F8EE8u, {word(rt, self + 0xCu), key, frame.at(0u), 4u}));
    if (count <= 0) return;
    u32 object = 0u;
    for (s32 i = 0; i < count; ++i) {
        object = word(rt, frame.at(static_cast<u32>(i) * 4u));
        put8(rt, object + 0xBu, value & 0xFFu);
    }
    give(ctx, object);
}

} // namespace st_0885D868
} // namespace gt::game

GT_DECOMP(0x0885D868u, gt::game::st_0885D868::func_0885D868, gt::ReturnKind::Word);
GT_DECOMP(0x0885D8CCu, gt::game::st_0885D868::func_0885D8CC, gt::ReturnKind::Word);
GT_DECOMP(0x0885D9E4u, gt::game::st_0885D868::func_0885D9E4, gt::ReturnKind::Word);
GT_DECOMP(0x0885DB58u, gt::game::st_0885D868::func_0885DB58, gt::ReturnKind::Word);
GT_DECOMP(0x0885E22Cu, gt::game::st_0885D868::func_0885E22C, gt::ReturnKind::Word);
GT_DECOMP(0x0885E570u, gt::game::st_0885D868::func_0885E570, gt::ReturnKind::Word);
GT_DECOMP(0x0885EF5Cu, gt::game::st_0885D868::func_0885EF5C, gt::ReturnKind::Word);
GT_DECOMP(0x0885F6ECu, gt::game::st_0885D868::func_0885F6EC, gt::ReturnKind::Word);
GT_DECOMP(0x0885F844u, gt::game::st_0885D868::func_0885F844, gt::ReturnKind::Word);
GT_DECOMP(0x08865F7Cu, gt::game::st_0885D868::func_08865F7C, gt::ReturnKind::Word);
