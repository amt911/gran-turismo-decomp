// Structured rewrites of functions from 08BDDCC8 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08BDDCC8 {

using namespace gt::game::structured;

// Destroys the 0x1C-byte records in [first, end): 0x08BDD7C8 on the words at +0x10/+0x14 and free of the +0x10 pointer,
// then 0x08BDD7B8 on the words at +0/+4 and free of the +0 pointer. Leaves the last free's result in v0.
void func_08BDDCC8(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0);
    const u32 end = argument(ctx, 1);
    GuestFrame frame(ctx, 0x30u);
    if (first == end) return;
    u32 current = first;
    u32 slot = first + 4u;
    for (;;) {
        const u32 upper = word(rt, slot + 0xCu);
        call(rt, ctx, 0x08BDD7C8u, {upper, word(rt, slot + 0x10u), frame.at(1u)});
        const u32 first_pointer = word(rt, slot + 0xCu);
        give(ctx, first_pointer);
        if (first_pointer != 0u) call(rt, ctx, guest::free, {first_pointer});
        const u32 lower = word(rt, slot);
        call(rt, ctx, 0x08BDD7B8u, {lower, word(rt, slot + 4u), frame.at(0u)});
        const u32 second_pointer = word(rt, slot);
        give(ctx, second_pointer);
        slot += 0x1Cu;
        if (second_pointer != 0u) call(rt, ctx, guest::free, {second_pointer});
        current += 0x1Cu;
        if (current == end) return;
    }
}

// Stores vtable 0x08CC68C0 into the object, calls the method at the table entry indexed by flags>>1 (direct at +0xC when
// flags bit 0 is clear, else the entry's pointer offset by +0xC), then stores vtable 0x08CC52E0; leaves 0x08CC52E0 in v0.
void func_08BE06B0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 flags = word(rt, self + 0x10u);
    put(rt, self, 0x08CC68C0u);
    const u32 index = static_cast<u32>(signed_of(flags) >> 1);
    const u32 base = word(rt, self + 8u);
    const u32 entry = base + index;
    if ((flags & 1u) == 0u) {
        give_pair(ctx, word(rt, self + 0xCu), 0u);
        call_pointer(rt, ctx, word(rt, self + 0xCu), {entry});
    } else {
        const u32 record = word(rt, entry);
        const u32 offset = word(rt, self + 0xCu);
        const u32 target = word(rt, record + offset);
        give(ctx, target);
        call_pointer(rt, ctx, target, {entry});
    }
    give(ctx, 0x08CC52E0u);
    put(rt, self, 0x08CC52E0u);
}

} // namespace st_08BDDCC8
} // namespace gt::game

GT_DECOMP(0x08BDDCC8u, gt::game::st_08BDDCC8::func_08BDDCC8, gt::ReturnKind::Word);
GT_DECOMP(0x08BE06B0u, gt::game::st_08BDDCC8::func_08BE06B0, gt::ReturnKind::Word);
