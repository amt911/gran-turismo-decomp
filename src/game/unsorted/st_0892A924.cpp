// Structured rewrites of functions from 0892A924 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0892A924 {

using namespace gt::game::structured;

namespace {

// Three rows of 0x08936584 / 0x0892C0C8: each 8-byte item of the two halves is expanded into a buffer and the entry takes both.
static void fill_entries_752(Runtime &rt, AllegrexContext &ctx, u32 entry, u32 first_half, u32 second_half, u32 first_buffer,
                             u32 second_buffer) {
    for (u32 offset = 0u; offset != 0x18u; offset += 8u, entry += 0xC0u) {
        u32 context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, first_half + offset), word(rt, first_half + offset + 4u), first_buffer});
        context = call(rt, ctx, 0x089363FCu);
        call(rt, ctx, 0x08936584u,
             {context, 0u, word(rt, second_half + offset), word(rt, second_half + offset + 4u), second_buffer});
        call(rt, ctx, 0x0892C0C8u, {entry, first_buffer, second_buffer});
    }
}

} // namespace

// Tail call to 0x08B20BA0 with the fourth argument as the first.
void func_0892A924(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B20BA0u, {argument(ctx, 3)});
}

// (size + 4) / 8 capped at 0x1000; 0 for a negative size.
void func_0892A958(Runtime &rt, AllegrexContext &ctx) {
    const s32 size = signed_of(argument(ctx, 0));
    s32 count = 0;
    if (size >= 0) {
        count = signed_of(argument(ctx, 0) + 4u) >> 3;
        if (count > 0x1000) count = 0x1000;
    }
    give(ctx, static_cast<u32>(count));
}

// Classifies a value: 0 below 8, 1 from 8 to 15, -1 from 16 on.
void func_0892B240(Runtime &rt, AllegrexContext &ctx) {
    const u32 value = argument(ctx, 0);
    if (value < 8u) {
        give(ctx, 0u);
    } else if (value - 8u < 8u) {
        give(ctx, 1u);
    } else {
        give(ctx, 0xFFFFFFFFu);
    }
}

// Unless the kind (+0x98) of the object's record (+0x260) is negative: clears the record's halfwords +0x5E / +0x60 when the
// kind's flag is clear, calls 0x08B21A4C(object, record) and points object +0x6C at record + 0x40.
void func_0892BB9C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 record = word(rt, object + 0x260u);
    const s32 kind = s32_at(rt, record + 0x98u);
    if (kind < 0) return;
    if (u8_at(rt, 0x08CF2948u + static_cast<u32>(kind)) == 0u) {
        put16(rt, record + 0x5Eu, 0u);
        put16(rt, word(rt, object + 0x260u) + 0x60u, 0u);
    }
    call(rt, ctx, 0x08B21A4Cu, {object, record});
    put(rt, object + 0x6Cu, word(rt, object + 0x260u) + 0x40u);
}

// Destructor step of the object: sets its class table, hands the value at +0x260 to the owner at +0x264 (first virtual) and
// clears both, then continues in 0x08B22550.
void func_0892BC60(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    {
        GuestFrame frame(ctx, 0x10u);
        put(rt, object, 0x08CC6740u);
        give(ctx, 0x08CC6740u);
        const u32 owner = word(rt, object + 0x264u);
        if (owner != 0u) {
            call_virtual(rt, ctx, owner, 0u, {owner, word(rt, object + 0x260u)});
            put(rt, object + 0x264u, 0u);
            put(rt, object + 0x260u, 0u);
        }
    }
    tail_call(ctx, 0x08B22550u, {object});
}

// Tail call to 0x08B20968 on the object at 0x08CF2958 with the argument.
void func_0892C8B8(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x08B20968u, {0x08CF2958u, argument(ctx, 0)});
}

// Tail call to 0x0892C974(1, 0xFFFF).
void func_0892C9E4(Runtime &rt, AllegrexContext &ctx) {
    tail_call(ctx, 0x0892C974u, {1u, 0xFFFFu});
}

// Constructs the object: class table 0x08CC6798, +8 and +0xC set to -1, +0x10 and +0x14 cleared.
void func_0892F7F8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CC6798u);
    put(rt, object + 8u, 0xFFFFFFFFu);
    put(rt, object + 0xCu, 0xFFFFFFFFu);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x10u, 0u);
    give(ctx, 0x08CC6798u);
}

// Constructs the object: class table 0x08CC6798, +8 and +0xC set to -1, +0x10 and +0x14 cleared.
void func_0892F820(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    put(rt, object, 0x08CC6798u);
    put(rt, object + 8u, 0xFFFFFFFFu);
    put(rt, object + 0xCu, 0xFFFFFFFFu);
    put(rt, object + 0x14u, 0u);
    put(rt, object + 0x10u, 0u);
    give(ctx, 0x08CC6798u);
}

// True when the object's pair at +8 / +0xC equals the 64-bit key in a2 / a3.
void func_0892F848(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const bool equal = word(rt, object + 8u) == argument(ctx, 2) && word(rt, object + 0xCu) == argument(ctx, 3);
    give(ctx, equal ? 1u : 0u);
}

// The first word of what the object's pointer at +0x10 refers to, widened to 64 bits.
void func_0892F868(Runtime &rt, AllegrexContext &ctx) {
    const u32 target = word(rt, argument(ctx, 0) + 0x10u);
    give_pair(ctx, word(rt, target), 0u);
}

} // namespace st_0892A924
} // namespace gt::game

GT_DECOMP(0x0892A924u, gt::game::st_0892A924::func_0892A924, gt::ReturnKind::Word);
GT_DECOMP(0x0892A958u, gt::game::st_0892A924::func_0892A958, gt::ReturnKind::Word);
GT_DECOMP(0x0892B240u, gt::game::st_0892A924::func_0892B240, gt::ReturnKind::Word);
GT_DECOMP(0x0892BB9Cu, gt::game::st_0892A924::func_0892BB9C, gt::ReturnKind::Void);
GT_DECOMP(0x0892BC60u, gt::game::st_0892A924::func_0892BC60, gt::ReturnKind::Word);
GT_DECOMP(0x0892C8B8u, gt::game::st_0892A924::func_0892C8B8, gt::ReturnKind::Word);
GT_DECOMP(0x0892C9E4u, gt::game::st_0892A924::func_0892C9E4, gt::ReturnKind::Word);
GT_DECOMP(0x0892F7F8u, gt::game::st_0892A924::func_0892F7F8, gt::ReturnKind::Word);
GT_DECOMP(0x0892F820u, gt::game::st_0892A924::func_0892F820, gt::ReturnKind::Word);
GT_DECOMP(0x0892F848u, gt::game::st_0892A924::func_0892F848, gt::ReturnKind::Word);
GT_DECOMP(0x0892F868u, gt::game::st_0892A924::func_0892F868, gt::ReturnKind::DoubleWord);
