// Structured rewrites of functions from 08C333A0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08C333A0 {

using namespace gt::game::structured;

// Inserts the text holder a3 into the list of the owner a0 as a new 0x18-byte node (sorted by 0x08B36170 when the flag a1 is clear and
// the node a2 is not the list head); returns the new node.
void func_08C333A0(Runtime &rt, AllegrexContext &ctx) {
    const u32 owner = argument(ctx, 0), flag = argument(ctx, 1), node = argument(ctx, 2), holder = argument(ctx, 3);
    GuestFrame frame(ctx, 0x30u);
    const u32 link = owner + 4u;
    bool mark = true;
    if (flag == 0u && node != link) {
        const u32 holder_head = word(rt, holder);
        const u32 node_head = word(rt, node + 0x10u);
        const u32 holder_length = word(rt, holder_head - 0xCu);
        const u32 node_length = word(rt, node_head - 0xCu);
        const u32 shorter = node_length < holder_length ? node_length : holder_length;
        const u32 compared = call(rt, ctx, 0x08B36170u, {holder_head, node_head, shorter});
        const s32 verdict = signed_of(compared != 0u ? compared : holder_length - node_length);
        if (verdict >= 0) mark = false;
    }
    const u32 made = call(rt, ctx, 0x08A5BC20u, {0x18u, 4u});
    const u32 part = made + 0x10u;
    if (part != 0u) {
        call(rt, ctx, 0x08B88F44u, {part, holder});
        put(rt, part + 4u, word(rt, holder + 4u));
    }
    call(rt, ctx, 0x08B5F2B8u, {mark ? 1u : 0u, made, node, link});
    put(rt, owner + 0x14u, word(rt, owner + 0x14u) + 1u);
    give(ctx, made);
}

// Destroys each 4-byte holder element in [first, last).
void func_08C351DC(Runtime &rt, AllegrexContext &ctx) {
    const u32 first = argument(ctx, 0), last = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    for (u32 element = first; element != last; element += 4u) {
        call(rt, ctx, 0x08A5B9ECu, {element});
    }
}

// Copies the 0xC-byte records in [source, end) to destination (the word at +0, the string through 0x08AAE214 at +4 and the
// byte at +8); returns the destination after the last record.
void func_08C3564C(Runtime &rt, AllegrexContext &ctx) {
    const u32 source = argument(ctx, 0), end = argument(ctx, 1);
    u32 destination = argument(ctx, 2);
    GuestFrame frame(ctx, 0x20u);
    for (u32 from = source; from != end; from += 0xCu, destination += 0xCu) {
        if (destination != 0u) {
            put(rt, destination, word(rt, from));
            call(rt, ctx, 0x08AAE214u, {destination + 4u, from + 4u});
            put8(rt, destination + 8u, u8_at(rt, from + 8u));
        }
    }
    give(ctx, destination);
}

} // namespace st_08C333A0
} // namespace gt::game

GT_DECOMP(0x08C333A0u, gt::game::st_08C333A0::func_08C333A0, gt::ReturnKind::Word);
GT_DECOMP(0x08C351DCu, gt::game::st_08C333A0::func_08C351DC, gt::ReturnKind::Word);
GT_DECOMP(0x08C3564Cu, gt::game::st_08C333A0::func_08C3564C, gt::ReturnKind::Word);
