// Structured rewrites of functions from 089178AC on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_089178AC {

using namespace gt::game::structured;

// Sets the word at +0x18 of the object pointed to by the global at 0x08CFFAAC to 1.
void func_089178AC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = word(rt, 0x08CFFAACu);
    put(rt, object + 0x18u, 1u);
    give(ctx, 0x08D00000u);  // the upper half of the global's address
}

// Passes element `index` of the word array at owner + 8 on to 0x08927B04.
void func_08917A58(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 slot = owner + index * 4u;
    tail_call(ctx, 0x08927B04u, {word(rt, slot + 8u), slot});
}

// Passes element `index` (the third argument) of the word array at owner + 8 on to 0x089281E4.
void func_08917E70(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 2);
    const u32 slot = owner + index * 4u;
    tail_call(ctx, 0x089281E4u, {word(rt, slot + 8u), argument(ctx, 1), slot});
}

// Forwards the object at owner + 8 to 0x089281E4 when the third argument is negative, else to 0x08927550.
void func_08917ECC(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const s32 selector = signed_of(argument(ctx, 2));
    const u32 object = word(rt, owner + 8u);
    if (selector < 0) {
        tail_call(ctx, 0x089281E4u, {object});
    } else {
        tail_call(ctx, 0x08927550u, {object});
    }
}

// Clears the byte at +0x2180 of the object at owner + 8, then passes that object to 0x08927278.
void func_08917F44(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 object = word(rt, owner + 8u);
    put8(rt, object + 0x2180u, 0u);
    give(ctx, object);
    tail_call(ctx, 0x08927278u, {word(rt, owner + 8u)});
}

// Returns 0x10 past what 0x089277B4 gives for element `index` of the word array at owner + 8.
void func_08918040(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const u32 slot = owner + index * 4u;
    const u32 result = call(rt, ctx, 0x089277B4u, {word(rt, slot + 8u), slot});
    give(ctx, result + 0x10u);
}

// Whether the byte at +0xC0 of what 0x089277A4 gives for (owner's word +0xC, 3) is set.
void func_08918148(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 entry = call(rt, ctx, 0x089277A4u, {word(rt, owner + 0xCu), 3u});
    give(ctx, u8_at(rt, entry + 0xC0u) != 0u ? 1u : 0u);
}

// With the byte +0x2180 of the object at self + 8 set and index <= 0: whether virtual +0x24 (self, 0, index)
// returns `expected`. Otherwise 0.
void func_08918438(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 expected = argument(ctx, 1);
    const s32 index = signed_of(argument(ctx, 2));
    GuestFrame frame(ctx, 0x10u);
    bool matches = false;
    if (u8_at(rt, word(rt, self + 8u) + 0x2180u) != 0u && index <= 0) {
        matches = call_virtual(rt, ctx, self, 0x24u, {self, 0u, static_cast<u32>(index), self}) == expected;
    }
    give(ctx, matches ? 1u : 0u);
}

// Stores (first, second) at object +0x1F8 / +0x1FC, resets its state, then searches the table `first` (count at +0x20,
// 0x7C-byte entries at +0x24, three word pointers at +0x34) for a word equal to 0x64; sets byte 0x08CF212C if none.
void func_089191DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 first = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    const u32 block = word(rt, object + 0x204u);
    put(rt, object + 0x1F8u, first);
    put(rt, object + 0x1FCu, second);
    put(rt, object + 0x200u, 0u);
    call(rt, ctx, 0x089262ECu, {block, first, second});
    put(rt, object + 0x208u, 0u);
    put8(rt, 0x08CF212Cu, 0u);
    const u32 table = word(rt, object + 0x1F8u);
    const s32 count = s32_at(rt, table + 0x20u);
    give(ctx, table);
    s32 index = 0;
    if (count > 0) {
        const u32 entries = word(rt, table + 0x24u);
        for (; index < count; ++index) {
            const u32 entry = entries + static_cast<u32>(index) * 0x7Cu;
            const u32 pointer_34 = word(rt, entry + 0x34u);
            if (word(rt, pointer_34) == 0x64u) {
                give(ctx, 0x64u);
                return;
            }
            const u32 pointer_38 = word(rt, entry + 0x38u);
            if (word(rt, pointer_38) == 0x64u) {
                give(ctx, pointer_38);
                return;
            }
            const u32 pointer_3c = word(rt, entry + 0x3Cu);
            if (word(rt, pointer_3c) == 0x64u) {
                // The first entry's third test leaves the word in v0, the later entries the pointer.
                give(ctx, index == 0 ? 0x64u : pointer_3c);
                return;
            }
        }
    }
    if (index == count) {
        give(ctx, 1u);
        put8(rt, 0x08CF212Cu, 1u);
    }
}

} // namespace st_089178AC
} // namespace gt::game

GT_DECOMP(0x089178ACu, gt::game::st_089178AC::func_089178AC, gt::ReturnKind::Word);
GT_DECOMP(0x08917A58u, gt::game::st_089178AC::func_08917A58, gt::ReturnKind::Word);
GT_DECOMP(0x08917E70u, gt::game::st_089178AC::func_08917E70, gt::ReturnKind::Word);
GT_DECOMP(0x08917ECCu, gt::game::st_089178AC::func_08917ECC, gt::ReturnKind::Word);
GT_DECOMP(0x08917F44u, gt::game::st_089178AC::func_08917F44, gt::ReturnKind::Word);
GT_DECOMP(0x08918040u, gt::game::st_089178AC::func_08918040, gt::ReturnKind::Word);
GT_DECOMP(0x08918148u, gt::game::st_089178AC::func_08918148, gt::ReturnKind::Word);
GT_DECOMP(0x08918438u, gt::game::st_089178AC::func_08918438, gt::ReturnKind::Word);
GT_DECOMP(0x089191DCu, gt::game::st_089178AC::func_089191DC, gt::ReturnKind::Word);
