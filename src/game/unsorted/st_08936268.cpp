// Structured rewrites of functions from 08936268 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08936268 {

using namespace gt::game::structured;

namespace {

// Copies `count` words from `from` to `to`, lowest address first.
static void copy_words_755(Runtime &rt, u32 from, u32 to, u32 count) {
    for (u32 i = 0u; i < count; ++i) put(rt, to + i * 4u, word(rt, from + i * 4u));
}

} // namespace

// Forwards the signed byte at object+0x10 to 0x08936238 with the object, unless the byte is -1 (then answers 0).
void func_08936268(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const s32 value = s8_at(rt, object + 0x10u);
    give(ctx, 0u);
    if (value == -1) return;
    tail_call(ctx, 0x08936238u, {object, static_cast<u32>(value), static_cast<u32>(value)});
}

// Calls virtual +4 of the object held in the global at 0x08CF298C (when there is one) and clears that global.
void func_089363BC(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 global = 0x08CF298Cu;
    const u32 object = word(rt, global);
    give(ctx, object);
    if (object != 0u) {
        const u32 vtable = word(rt, object);
        give(ctx, vtable);
        call(rt, ctx, word(rt, vtable + 4u), {object});
    }
    put(rt, global, 0u);
}

// Passes entry `index` (a2) of the pointer table at owner+0x8C to 0x08938018, or answers 0 when the entry is null.
void func_0893651C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 element = owner + argument(ctx, 2) * 4u;
    const u32 object = word(rt, element + 0x8Cu);
    give(ctx, 0u);
    if (object == 0u) return;
    tail_call(ctx, 0x08938018u, {object, argument(ctx, 1), element});
}

// Calls 0x08938CB4(entry `index` (a2) of the table at owner+0x13C, a1, a3), or answers 0 when the entry is null.
void func_08936544(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 2);
    const u32 object = word(rt, owner + index * 4u + 0x13Cu);
    if (object == 0u) {
        give(ctx, 0u);
        return;
    }
    give(ctx, object);
    tail_call(ctx, 0x08938CB4u, {object, argument(ctx, 1), argument(ctx, 3)});
}

// 1 when entry `index` (a2, below 0x2C) of the table at owner+0x13C is set and 0x08938684 on it does not return -1, else 0.
void func_08936894(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 index = argument(ctx, 2);
    GuestFrame frame(ctx, 0x10u);
    if (index < 0x2Cu) {
        const u32 object = word(rt, owner + index * 4u + 0x13Cu);
        if (object != 0u) {
            const u32 found = call(rt, ctx, 0x08938684u, {object, argument(ctx, 1), 1u});
            give(ctx, found + 1u != 0u ? 1u : 0u);
            return;
        }
    }
    give(ctx, 0u);
}

// Loads the 15-word header of a1 into `object`: block at +4, its word +0x10 at +8. For a 'BDTG' block it also sets up the object
// and returns object+8, otherwise -1.
void func_08938BEC(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    GuestFrame frame(ctx, 0x90u);
    call(rt, ctx, 0x08938DC8u, {frame.at(0x40u), argument(ctx, 1)});
    copy_words_755(rt, frame.at(0x40u), frame.at(0u), 15u);
    const u32 block = word(rt, frame.at(0x20u));
    const u32 field_10 = word(rt, frame.at(0x10u));
    put(rt, object + 4u, block);
    put(rt, object + 8u, field_10);
    if (word(rt, block) != 0x42445447u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    call(rt, ctx, 0x08938AA4u, {object, block, frame.at(0x30u), 0xFFFFFFFFu});
    const u32 header = word(rt, object + 4u);
    call(rt, ctx, 0x0893A31Cu, {object + 0x28u, word(rt, header + 0xCu), 3u});
    give(ctx, word(rt, object + 8u));
}

// Fills the 15-word structure at `output` (a0) with what 0x08B10204 builds from a1, and returns `output`.
void func_08938DC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 output = argument(ctx, 0);
    GuestFrame frame(ctx, 0x50u);
    call(rt, ctx, 0x08B10204u, {frame.at(0u), argument(ctx, 1), 1u});
    copy_words_755(rt, frame.at(0u), output, 15u);
    give(ctx, output);
}

// Reads a 15-word record of the list owner (a1) with 0x08B0EC60; when its word +0x14 is 0 and `limit` (a3) is not below
// its word +0x10, calls 0x08B10170 for `output` (a2) and returns `output`, else 0.
void func_08939044(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 1);
    const u32 output = argument(ctx, 2);
    const u32 limit = argument(ctx, 3);
    GuestFrame frame(ctx, 0x120u);
    call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), owner, output, limit});
    copy_words_755(rt, frame.at(0x80u), frame.at(0u), 15u);
    if (word(rt, frame.at(0x14u)) != 0u || limit < word(rt, frame.at(0x10u))) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08B10170u, {frame.at(0xC0u), owner, output, limit, 1u});
    copy_words_755(rt, frame.at(0xC0u), frame.at(0x40u), 15u);
    give(ctx, output);
}

// Reads a 15-word record of a1; when its first word is 0, clears object+0x1C, calls 0x08B7BB6C(object+0x20, a1) and
// returns 1, else 0.
void func_089395C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0xE0u);
    call(rt, ctx, 0x08B0CE58u, {frame.at(0x40u), source});
    call(rt, ctx, 0x08B0EC60u, {frame.at(0x80u), source});
    copy_words_755(rt, frame.at(0x80u), frame.at(0u), 15u);
    copy_words_755(rt, frame.at(0u), frame.at(0x40u), 15u);
    if (word(rt, frame.at(0x40u)) != 0u) {
        give(ctx, 0u);
        return;
    }
    put(rt, object + 0x1Cu, 0u);
    call(rt, ctx, 0x08B7BB6Cu, {object + 0x20u, source});
    give(ctx, 1u);
}

// Address of element `index` (a1): the base at object+0x18, plus 8, plus index times the element size at (object+4)+0x18.
void func_089396D8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    const u32 info = word(rt, object + 4u);
    const u32 base = word(rt, object + 0x18u);
    give(ctx, word(rt, info + 0x18u) * index + 8u + base);
}

// Sets the section pointers of a view (a0) from the data at view+4: entries (8 bytes each when data+8 is 1, else 16, count at
// data+0x14), then the areas after them; returns the last one.
void func_08939AE8(Runtime &rt, AllegrexContext &ctx) {
    const u32 view = argument(ctx, 0);
    const u32 data = word(rt, view + 4u);
    const u32 entries = data + 0x20u;
    put(rt, view + 8u, entries);
    // Read again for every pointer: the stores to the view come in between.
    const auto entries_end = [&] {
        const u32 size = word(rt, data + 8u) == 1u ? 8u : 16u;
        return entries + word(rt, data + 0x14u) * size;
    };
    put(rt, view + 0xCu, entries_end());
    put(rt, view + 0x10u, entries_end() + 8u);
    put(rt, view + 0x14u, entries_end() + 0x208u);
    const u32 end = entries_end();
    const u32 last = end + word(rt, end);
    put(rt, view + 0x18u, last);
    give(ctx, last);
}

// Increments the counter whose address 0x0893A104 returns, saturating at 0x7FFFFFFF.
void func_0893A13C(Runtime &rt, AllegrexContext &ctx) {
    GuestFrame frame(ctx, 0x10u);
    const u32 counter = call(rt, ctx, 0x0893A104u);
    const u32 value = word(rt, counter);
    if (value != 0x7FFFFFFFu) put(rt, counter, value + 1u);
    give(ctx, 0x7FFFFFFFu);
}

} // namespace st_08936268
} // namespace gt::game

GT_DECOMP(0x08936268u, gt::game::st_08936268::func_08936268, gt::ReturnKind::Word);
GT_DECOMP(0x089363BCu, gt::game::st_08936268::func_089363BC, gt::ReturnKind::Word);
GT_DECOMP(0x0893651Cu, gt::game::st_08936268::func_0893651C, gt::ReturnKind::Word);
GT_DECOMP(0x08936544u, gt::game::st_08936268::func_08936544, gt::ReturnKind::Word);
GT_DECOMP(0x08936894u, gt::game::st_08936268::func_08936894, gt::ReturnKind::Word);
GT_DECOMP(0x08938BECu, gt::game::st_08936268::func_08938BEC, gt::ReturnKind::Word);
GT_DECOMP(0x08938DC8u, gt::game::st_08936268::func_08938DC8, gt::ReturnKind::Word);
GT_DECOMP(0x08939044u, gt::game::st_08936268::func_08939044, gt::ReturnKind::Word);
GT_DECOMP(0x089395C0u, gt::game::st_08936268::func_089395C0, gt::ReturnKind::Word);
GT_DECOMP(0x089396D8u, gt::game::st_08936268::func_089396D8, gt::ReturnKind::Word);
GT_DECOMP(0x08939AE8u, gt::game::st_08936268::func_08939AE8, gt::ReturnKind::Word);
GT_DECOMP(0x0893A13Cu, gt::game::st_08936268::func_0893A13C, gt::ReturnKind::Word);
