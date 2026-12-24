// Structured rewrites of functions from 0887B768 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887B768 {

using namespace gt::game::structured;

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the helper at self+0x10 through its slot 0 (the table
// and word(self+0xC)), clears both fields, stores vtable 0x08CBF428 and tail-calls 0x08B64654(self).
void func_08882928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08CC1460u;
    const u32 first = word(rt, self + 0xCu);
    const u32 second = word(rt, self + 8u);
    put(rt, self, table);
    give(ctx, table);
    call(rt, ctx, 0x08882854u, {first, second});
    const u32 helper = word(rt, self + 0x10u);
    if (helper != 0u) {
        const u32 vtable = word(rt, helper);
        call_pointer(rt, ctx, word(rt, vtable), {helper, word(rt, self + 0xCu)});
        put(rt, self + 0x10u, 0u);
        put(rt, self + 0xCu, 0u);
    }
    put(rt, self, 0x08CBF428u);
    give(ctx, 0x08CBF428u);
    tail_call(ctx, 0x08B64654u, {self});
}

// self = manager, key, ids = u16 id list, count, flag_a, flag_b. When 0x088D4C50(word(self+4)+4) is zero, activates each object 0x088DA588
// returns; then scans the ids until one reports through 0x088D6204/0x088DB2C8; finally posts a 0x25 record per id.
void func_0888BD14(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 key = argument(ctx, 1);
    const u32 ids = argument(ctx, 2);
    const s32 count = signed_of(argument(ctx, 3));
    const u32 flag_a = argument(ctx, 4) & 0xFFu;
    const u32 flag_b = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0xE0u);
    const u32 found = call(rt, ctx, 0x088D4C50u, {word(rt, self + 4u) + 4u});
    if (found == 0u) {
        if (count <= 0) return;
        for (s32 i = 0; i < count; ++i) {
            const u32 object = call(rt, ctx, 0x088DA588u, {word(rt, self + 4u), u16_at(rt, ids + static_cast<u32>(i) * 2u)});
            if (object == 0u) continue;
            if (flag_b != 0u) {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                call_virtual(rt, ctx, object, 0x18u, {object, 1u, 0x50u});
            } else {
                call_virtual(rt, ctx, object, 0x1Cu, {object, 1u});
                call_virtual(rt, ctx, object, 0x14u, {object, 0u});
            }
        }
    } else if (count <= 0) {
        give(ctx, flag_a ^ 1u);
        return;
    }
    const u32 posted_flag = flag_a ^ 1u;
    put(rt, frame.at(0xA0u), posted_flag);
    u32 matched = 0u;
    u32 visited = 0u;
    u32 cursor = ids;
    do {
        const u32 id = u16_at(rt, cursor);
        const u32 slot = call(rt, ctx, 0x088DA788u, {word(rt, self + 4u), id});
        call(rt, ctx, 0x088D0918u, {slot});
        const u32 kind = call(rt, ctx, 0x088D6204u, {key});
        if (kind == 0u) {
            if (call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id}) != 0u) {
                call(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
                matched = 1u;
                const u32 owner = word(rt, self + 4u);
                const u32 value = call(rt, ctx, 0x088D5938u, {key});
                call(rt, ctx, 0x088D6FD4u, {owner, value, word(rt, frame.at(0xA0u)) & 0xFFu, 0x22u});
            }
        } else if (kind == 1u) {
            call(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
            matched = 1u;
            const u32 owner = word(rt, self + 4u);
            const u32 value = call(rt, ctx, 0x088D5938u, {key});
            call(rt, ctx, 0x088D6FD4u, {owner, value, word(rt, frame.at(0xA0u)) & 0xFFu, 0x22u});
        }
        ++visited;
        cursor += 2u;
    } while (visited != static_cast<u32>(count) && matched == 0u);
    cursor = ids;
    for (s32 i = 0; i < count; ++i) {
        const u32 id = u16_at(rt, cursor);
        put(rt, frame.at(0u), 0x25u);
        put(rt, frame.at(8u), id);
        cursor += 2u;
        put(rt, frame.at(0xCu), 0x22u);
        put8(rt, frame.at(0x10u), flag_a);
        const u32 status = call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id});
        put8(rt, frame.at(0x11u), status);
        call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
    }
}

} // namespace st_0887B768
} // namespace gt::game

GT_DECOMP(0x08882928u, gt::game::st_0887B768::func_08882928, gt::ReturnKind::Word);
GT_DECOMP(0x0888BD14u, gt::game::st_0887B768::func_0888BD14, gt::ReturnKind::Word);
