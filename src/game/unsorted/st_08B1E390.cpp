// Structured rewrites of functions from 08B1E390 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B1E390 {

using namespace gt::game::structured;

// With `self` (a0) null the result is the low byte of `byte` (a1). Otherwise 0x08B7DF7C(self, 0, 10) nonzero gives 1; else
// 0x08B7B8C4(self, string, 10) is asked for four strings, 1 at the first zero answer, 0 when none is zero.
void func_08B1E390(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 byte = argument(ctx, 1) & 0xFFu;
    GuestFrame frame(ctx, 0x10u);
    u32 result = byte;
    if (self != 0u) {
        result = 1u;
        if (call(rt, ctx, 0x08B7DF7Cu, {self, 0u, 0xAu}) == 0u) {
            static constexpr u32 strings[4] = {0x08CB5374u, 0x08CB537Cu, 0x08CB5380u, 0x08CB5388u};
            result = 0u;
            for (const u32 string : strings) {
                if (call(rt, ctx, 0x08B7B8C4u, {self, string, 0xAu}) == 0u) {
                    result = 1u;
                    break;
                }
            }
        }
    }
    give(ctx, result);
}

// Looks up `text` (a1) in the table of `self` (a0): +0 the searcher object, +4 the entry count, +8 the entries (two words
// each). Entries are filled with -1, then 0x08B37954/0x08B1AC1C walk the text; 1 when the searcher hits, else 0.
void func_08B1EA48(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 text = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    u32 result = 0u;
    if (text != 0u) {
        const u32 searcher = word(rt, self);
        if (searcher != 0u) {
            u32 end = text;
            while (u8_at(rt, end) != 0u) end += 1u;
            const s32 count = s32_at(rt, self + 4u);
            const u32 entries = word(rt, self + 8u);
            put(rt, frame.at(0u), text);
            put(rt, frame.at(4u), end);
            put(rt, frame.at(8u), static_cast<u32>(count));
            put(rt, frame.at(0xCu), entries);
            put(rt, frame.at(0x10u), text);
            put(rt, frame.at(0x14u), text);
            u32 limit = end;
            if (count > 0) {
                limit = 0xFFFFFFFFu;
                for (s32 index = 0; index < count; ++index) {
                    const u32 entry = entries + static_cast<u32>(index) * 8u;
                    put(rt, entry, 0xFFFFFFFFu);
                    put(rt, entry + 4u, 0xFFFFFFFFu);
                }
            }
            for (;;) {
                if (call(rt, ctx, 0x08B37954u, {searcher, frame.at(0u), limit}) != 0u) {
                    result = 1u;
                    break;
                }
                if (word(rt, frame.at(0x10u)) == word(rt, frame.at(4u))) break;
                call(rt, ctx, 0x08B1AC1Cu, {frame.at(0x10u)});
                const u32 current = word(rt, frame.at(0x10u));
                if (current == word(rt, frame.at(4u))) break;
                put(rt, frame.at(0x14u), current);
            }
        }
    }
    give(ctx, result);
}

// Compares the two lists `first` (a0) and `second` (a1): 0x08B1F4E8/0x08B1F6D8 prepare the second, then the loop walks
// both through 0x08B1F67C and 0x08B1F4F4, and 0x08B1F5DC reports; returns the last 0x08B1F5DC result.
void func_08B1F1C4(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 second = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    const u32 size = call(rt, ctx, 0x08B1F4E8u, {second});
    call(rt, ctx, 0x08B1F6D8u, {second, 0u, size});
    for (;;) {
        const u32 p = call(rt, ctx, 0x08B1F67Cu, {first, frame.at(0u)});
        const u32 q = call(rt, ctx, 0x08B1F67Cu, {p, frame.at(4u)});
        const u32 slot = word(rt, frame.at(0u));
        if ((call(rt, ctx, 0x08B1F4F4u, {first, p, slot}) & 0xFFu) == 0u) continue;
        if (q != 0u) {
            call(rt, ctx, 0x08B1F5DCu, {first, p, q, slot, slot + 1u});
            continue;
        }
        const u32 slot4 = word(rt, frame.at(4u));
        const u32 done = call(rt, ctx, 0x08B1F5DCu, {p, 0u, second, slot4, slot4 + 1u});
        if ((done & 0xFFu) == 0u) continue;
        const u32 last_slot = word(rt, frame.at(0u));
        call(rt, ctx, 0x08B1F5DCu, {first, p, second, last_slot, last_slot + 1u});
        break;
    }
}

// Steps the cursor `self` (a0): 0x08B34D40(self + 8, out) (a1 = out), stores self + 4 to *out, calls 0x08B34D80(self + 8)
// and returns the word at self.
void func_08B1F67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    call(rt, ctx, 0x08B34D40u, {self + 8u, out});
    put(rt, out, word(rt, self + 4u));
    const u32 result = word(rt, self);
    call(rt, ctx, 0x08B34D80u, {self + 8u});
    give(ctx, result);
}

// Calls 0x08B1FC48(self, value) on the value at self + 4 when nonzero and returns that value.
void func_08B1FDD0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, self + 4u);
    if (value != 0u) call(rt, ctx, 0x08B1FC48u, {self, value});
    give(ctx, value);
}

// Calls 0x08B1FC48(self, value) on the value at self + 8 when nonzero and returns that value.
void func_08B1FE04(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 value = word(rt, self + 8u);
    if (value != 0u) call(rt, ctx, 0x08B1FC48u, {self, value});
    give(ctx, value);
}

// Tail call 0x08B20008 with a1 = byte at self + index + 0x14, a2 = self[8], a3 = self[0xC].
void func_08B20064(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    tail_call(ctx, 0x08B20008u, {self, u8_at(rt, self + index + 0x14u), word(rt, self + 8u), word(rt, self + 0xCu)});
}

// Tail call 0x08B20008 with a1 = byte at self + index + 0x118, a2 = self[8], a3 = self[0xC].
void func_08B20078(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 index = argument(ctx, 1);
    tail_call(ctx, 0x08B20008u, {self, u8_at(rt, self + index + 0x118u), word(rt, self + 8u), word(rt, self + 0xCu)});
}

// Tail call 0x08B24D20(self + 0x40, self + 0x70, 0xF8, 2).
void func_08B21A98(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    tail_call(ctx, 0x08B24D20u, {self + 0x40u, self + 0x70u, 0xF8u, 2u});
}

} // namespace st_08B1E390
} // namespace gt::game

GT_DECOMP(0x08B1E390u, gt::game::st_08B1E390::func_08B1E390, gt::ReturnKind::Word);
GT_DECOMP(0x08B1EA48u, gt::game::st_08B1E390::func_08B1EA48, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F1C4u, gt::game::st_08B1E390::func_08B1F1C4, gt::ReturnKind::Word);
GT_DECOMP(0x08B1F67Cu, gt::game::st_08B1E390::func_08B1F67C, gt::ReturnKind::Word);
GT_DECOMP(0x08B1FDD0u, gt::game::st_08B1E390::func_08B1FDD0, gt::ReturnKind::Word);
GT_DECOMP(0x08B1FE04u, gt::game::st_08B1E390::func_08B1FE04, gt::ReturnKind::Word);
GT_DECOMP(0x08B20064u, gt::game::st_08B1E390::func_08B20064, gt::ReturnKind::Word);
GT_DECOMP(0x08B20078u, gt::game::st_08B1E390::func_08B20078, gt::ReturnKind::Word);
GT_DECOMP(0x08B21A98u, gt::game::st_08B1E390::func_08B21A98, gt::ReturnKind::Word);
