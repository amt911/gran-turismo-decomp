// Structured rewrites of functions from 08B00484 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08B00484 {

using namespace gt::game::structured;

namespace {

// Copies a three-word vector; all of it is read before any of it is written.
static void copy_vector_116(Runtime &rt, u32 to, u32 from) {
    const u32 z = word(rt, from + 8u);
    const u32 x = word(rt, from);
    const u32 y = word(rt, from + 4u);
    put(rt, to + 8u, z);
    put(rt, to, x);
    put(rt, to + 4u, y);
}
// Copies one 0xF0-byte record, word by word from the start.
static void copy_record_116(Runtime &rt, u32 to, u32 from) {
    for (u32 offset = 0u; offset < 0xF0u; offset += 4u) put(rt, to + offset, word(rt, from + offset));
}

} // namespace

// (owner, key, object, extra): follows the chain of 8-byte nodes (at owner +0x44) that starts at object +0xEC and calls
// 0x08B03CE4(owner, key, object, node, extra) for every node whose half +2 equals key.
void func_08B03E1C(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 object = argument(ctx, 2);
    const u32 extra = argument(ctx, 3);
    GuestFrame frame(ctx, 0x60u);
    const s32 head = s16_at(rt, object + 0xECu);
    if (head < 0) return;
    u32 node = word(rt, owner + 0x44u) + static_cast<u32>(head) * 8u;
    give(ctx, node);
    while (node != 0u) {
        if (static_cast<u32>(s16_at(rt, node + 2u)) == key) call(rt, ctx, 0x08B03CE4u, {owner, key, object, node, extra});
        const s32 next = s16_at(rt, node + 6u);
        if (next < 0) {
            give(ctx, static_cast<u32>(next));
            break;
        }
        const u32 nodes = word(rt, owner + 0x44u);
        give(ctx, nodes);
        node = nodes + static_cast<u32>(next) * 8u;
    }
}

} // namespace st_08B00484
} // namespace gt::game

GT_DECOMP(0x08B03E1Cu, gt::game::st_08B00484::func_08B03E1C, gt::ReturnKind::Word);
