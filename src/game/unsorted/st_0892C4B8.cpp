// Structured rewrites of functions from 0892C4B8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892C4B8 {

using namespace gt::game::structured;

// Fills the table entries of owner (a0) for keys 0x19 and 0x1A of source (a1) at index (a2) with option (a3), unless the key answers (-1,-1).
void func_0892C4B8(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    const u32 index = argument(ctx, 2);
    const u32 option = argument(ctx, 3);
    GuestFrame frame(ctx, 0x190u);
    const Saved saved(rt, ctx, frame,
                      {{23u, 0x17Cu}, {19u, 0x16Cu}, {30u, 0x180u}, {17u, 0x164u}, {16u, 0x160u}, {31u, 0x184u},
                       {22u, 0x178u}, {21u, 0x174u}, {20u, 0x170u}, {18u, 0x168u}});
    put(rt, frame.at(0x150u), owner);
    const u32 first_buffer = frame.at(0xC8u);
    const u32 second_buffer = frame.at(0u);

    const u64 first = call_wide(rt, ctx, 0x0892F95Cu, {source, 0x19u, option});
    if (first != ~u64{0}) {
        const u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, static_cast<u32>(first), static_cast<u32>(first >> 32), frame.at(0x48u)});
        const u32 entries = word(rt, owner + 4u) + index * 0x240u;
        for (u32 offset = 0u; offset != 24u; offset += 4u) {
            put(rt, frame.at(0x30u) + offset, word(rt, frame.at(0x50u) + offset));
            put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0x68u) + offset));
        }
        for (u32 offset = 0u; offset != 24u; offset += 8u) {
            const u32 context = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u,
                 {context, 0u, word(rt, frame.at(0x30u) + offset), word(rt, frame.at(0x30u) + offset + 4u), first_buffer});
            const u32 context2 = call(rt, ctx, 0x089363FCu);
            call(rt, ctx, 0x08936584u,
                 {context2, 0u, word(rt, frame.at(0x18u) + offset), word(rt, frame.at(0x18u) + offset + 4u),
                  second_buffer});
            call(rt, ctx, 0x0892C0C8u, {entries + offset * 0x18u, first_buffer, second_buffer});
        }
    }

    const u64 second = call_wide(rt, ctx, 0x0892F95Cu, {source, 0x1Au, option});
    if (second == ~u64{0}) {
        give(ctx, 0xFFFFFFFFu);  // the addiu $v0, -1 before the pair test
        return;
    }
    const u32 context = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u,
         {context, 0u, static_cast<u32>(second), static_cast<u32>(second >> 32), frame.at(0x88u)});
    const u32 entries = word(rt, owner + 8u) + index * 0x240u;
    for (u32 offset = 0u; offset != 24u; offset += 4u) {
        put(rt, frame.at(0x30u) + offset, word(rt, frame.at(0x98u) + offset));
        put(rt, frame.at(0x18u) + offset, word(rt, frame.at(0xB0u) + offset));
    }
    for (u32 offset = 0u; offset != 24u; offset += 8u) {
        const u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, frame.at(0x18u) + offset), word(rt, frame.at(0x18u) + offset + 4u), first_buffer});
        const u32 context2 = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context2, 0u, word(rt, frame.at(0x30u) + offset), word(rt, frame.at(0x30u) + offset + 4u), second_buffer});
        call(rt, ctx, 0x0892C0C8u, {entries + offset * 0x18u, first_buffer, second_buffer});
    }
}

// Looks up the 64-bit id at self (a0); returns 1 when it is not (-1,-1), found, kind (a1) is 20 and record words +0xB8/+0xBC are -1, else 0.
void func_089343A8(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 kind = argument(ctx, 1);
    GuestFrame frame(ctx, 0x100u);
    const Saved saved(rt, ctx, frame, {{16u, 0xF0u}, {31u, 0xF8u}, {17u, 0xF4u}});
    const u32 manager = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {manager, kind, word(rt, self), word(rt, self + 4u), frame.at(0u)});
    const u32 id_low = word(rt, frame.at(0u));
    const u32 id_high = word(rt, frame.at(4u));
    if (id_low == 0xFFFFFFFFu && id_high == id_low) {
        give(ctx, 0u);
        return;
    }
    const u32 owner = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {owner, kind, id_low, id_high}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 owner2 = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {owner2, kind, id_low, id_high, frame.at(0x20u)});
    if (kind != 20u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, word(rt, frame.at(0xB8u)) == 0xFFFFFFFFu && word(rt, frame.at(0xBCu)) == 0xFFFFFFFFu ? 1u : 0u);
}

// Resolves the record in a0 through 0x089363FC / 0x08936584 / 0x089368DC and compares its words with the resolved copy.
// Answers 0 when the key is all-ones, the lookup fails, a field differs or byte +0x15E is zero; else 1.
void func_089344D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 record = argument(ctx, 0);
    GuestFrame frame(ctx, 0x100u);
    const Saved saved(rt, ctx, frame, {{16u, 0xF0u}, {31u, 0xF4u}});

    const u32 reader = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {reader, 0u, word(rt, record), word(rt, record + 4u), frame.at(0u)});
    const u32 key_lo = word(rt, frame.at(0u));
    const u32 key_hi = word(rt, frame.at(4u));
    if (key_lo == 0xFFFFFFFFu && key_hi == 0xFFFFFFFFu) {
        give(ctx, 0u);
        return;
    }
    const u32 lookup_reader = call(rt, ctx, 0x089363FCu);
    if (call(rt, ctx, 0x089368DCu, {lookup_reader, 0u, key_lo, key_hi}) == 0u) {
        give(ctx, 0u);
        return;
    }
    const u32 copy_reader = call(rt, ctx, 0x089363FCu);
    call(rt, ctx, 0x08936584u, {copy_reader, 0u, key_lo, key_hi, frame.at(0x20u)});

    static const u32 kPairs[][2] = {
        {0x18u, 0x20u},   {0x1Cu, 0x24u},   {0x20u, 0x28u},   {0x24u, 0x2Cu},   {0x28u, 0x48u},   {0x2Cu, 0x4Cu},
        {0x30u, 0x78u},   {0x34u, 0x7Cu},   {0x38u, 0x68u},   {0x3Cu, 0x6Cu},   {0x40u, 0x70u},   {0x44u, 0x74u},
        {0x48u, 0x30u},   {0x4Cu, 0x34u},   {0x50u, 0xD8u},   {0x54u, 0xDCu},   {0x68u, 0x60u},   {0x6Cu, 0x64u},
        {0x70u, 0x58u},   {0x74u, 0x5Cu},   {0x78u, 0x50u},   {0x7Cu, 0x54u},   {0x80u, 0x90u},   {0x84u, 0x94u},
        {0x88u, 0x98u},   {0x8Cu, 0x9Cu},   {0x90u, 0xA0u},   {0x94u, 0xA4u},   {0x98u, 0xA8u},   {0x9Cu, 0xACu},
        {0xA0u, 0x80u},   {0xA4u, 0x84u},   {0xA8u, 0x88u},   {0xACu, 0x8Cu},   {0xB0u, 0xC8u},   {0xB4u, 0xCCu},
        {0xB8u, 0xC0u},   {0xBCu, 0xC4u},   {0xC0u, 0xD0u},   {0xC4u, 0xD4u},   {0xC8u, 0xB8u},   {0xCCu, 0xBCu},
        {0xD0u, 0xB0u},   {0xD4u, 0xB4u},   {0xD8u, 0x38u},   {0xDCu, 0x3Cu},   {0xE0u, 0x40u},   {0xE4u, 0x44u},
    };
    for (const auto &pair : kPairs) {
        if (word(rt, record + pair[0]) != word(rt, frame.at(pair[1]))) {
            give(ctx, 1u);
            return;
        }
    }
    if (word(rt, record + 0xF0u) != 0xFFFFFFFFu) {
        give(ctx, 1u);
        return;
    }
    for (u32 offset = 0xF4u; offset != 0x108u; offset += 4u) {
        if (word(rt, record + offset) != word(rt, record + offset - 4u)) {
            give(ctx, 1u);
            return;
        }
    }
    if (u8_at(rt, record + 0x15Eu) != 0u) {
        give(ctx, 1u);
        return;
    }
    give(ctx, 0u);
}

// Computes 0x0893656C(this, a, b) and 0x08936578(this, a, b) for a2/a3 and tail-calls 0x08936544(this, second, first, c) with c = t0.
void func_08936584(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 a = argument(ctx, 2);
    const u32 b = argument(ctx, 3);
    const u32 c = argument(ctx, 4);
    u32 first;
    u32 second;
    {
        GuestFrame frame(ctx, 0x20u);
        const Saved saved(rt, ctx, frame,
                          {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0x14u}, {20u, 0x10u}, {19u, 0xCu}});
        first = call(rt, ctx, 0x0893656Cu, {self, argument(ctx, 1), a, b});
        second = call(rt, ctx, 0x08936578u, {self, argument(ctx, 1), a, b});
    }
    tail_call(ctx, 0x08936544u, {self, second, first, c});
}

} // namespace st_0892C4B8
} // namespace gt::game

GT_DECOMP(0x0892C4B8u, gt::game::st_0892C4B8::func_0892C4B8, gt::ReturnKind::Word);
GT_DECOMP(0x089343A8u, gt::game::st_0892C4B8::func_089343A8, gt::ReturnKind::Word);
GT_DECOMP(0x089344D8u, gt::game::st_0892C4B8::func_089344D8, gt::ReturnKind::Word);
GT_DECOMP(0x08936584u, gt::game::st_0892C4B8::func_08936584, gt::ReturnKind::Word);
