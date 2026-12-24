// Structured rewrites of functions from 0887051C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0887051C {

using namespace gt::game::structured;

// Rotates the object at self+0xC by three angles in degrees (f13, then f14, then f12) and puts back its four floats at +0x30.
void func_0887051C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const float angle_12 = float_argument(ctx, 0);
    const float angle_13 = float_argument(ctx, 1);
    const float angle_14 = float_argument(ctx, 2);
    const float radians_per_degree = float_of(0x3C8EFA35u);
    GuestFrame frame(ctx, 0x30u);
    const u32 object = word(rt, self + 0xCu);
    const u32 x = word(rt, object + 0x30u);
    const u32 y = word(rt, object + 0x34u);
    const u32 z = word(rt, object + 0x38u);
    const u32 w = word(rt, object + 0x3Cu);
    put(rt, frame.at(0u), x);
    put(rt, frame.at(4u), y);
    put(rt, frame.at(8u), z);
    call(rt, ctx, 0x08B4F174u, {object}, {angle_13 * radians_per_degree});
    put(rt, frame.at(0xCu), w);
    call(rt, ctx, 0x08B4F47Cu, {word(rt, self + 0xCu)}, {angle_14 * radians_per_degree});
    call(rt, ctx, 0x08B4F2E4u, {word(rt, self + 0xCu)}, {angle_12 * radians_per_degree});
    const u32 target = word(rt, self + 0xCu);
    put(rt, target + 0x30u, word(rt, frame.at(0u)));
    put(rt, target + 0x34u, word(rt, frame.at(4u)));
    put(rt, target + 0x38u, word(rt, frame.at(8u)));
    put(rt, target + 0x3Cu, word(rt, frame.at(0xCu)));
    give(ctx, target);
}

// Advances the stream of `self` (a0) with the owner held by `holder` (a1): notifies 0x0886B30C, then while
// 0x0886BAEC says 0 either walks the owner's cursor (0x08875AD8 then +0x28 until the end or a zero byte) or releases
// the owner's slot item (counts +4/+8, virtual slots 8 and 0xC) and drops self's counter at +0x82C; v0 = counter - 1.
void func_08875DB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 holder = argument(ctx, 1);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 0x8u}, {17u, 0x4u}, {16u, 0x0u}, {31u, 0xCu}});
    call(rt, ctx, 0x0886B30Cu, {word(rt, self), word(rt, word(rt, holder) + 0x30u)});
    for (;;) {
        if (call(rt, ctx, 0x0886BAECu, {word(rt, self)}) != 0u) return;
        const u32 owner = word(rt, holder);
        if (word(rt, owner + 0x28u) != word(rt, owner + 0x2Cu)) {
            call(rt, ctx, 0x08875AD8u, {self, word(rt, owner + 0x28u)});
            const u32 stream = word(rt, holder);
            put(rt, stream + 0x28u, word(rt, stream + 0x28u) + 1u);
            if (s8_at(rt, word(rt, stream + 0x28u)) != 0) {
                while (word(rt, stream + 0x28u) != word(rt, stream + 0x2Cu)) {
                    put(rt, stream + 0x28u, word(rt, stream + 0x28u) + 1u);
                    if (s8_at(rt, word(rt, stream + 0x28u)) == 0) break;
                }
            }
            continue;
        }
        const u32 slot = owner + u8_at(rt, owner + 0x25u) * 8u + 0x10u;
        const u32 item = word(rt, slot + 8u);
        put(rt, slot + 4u, 0u);
        put(rt, slot + 8u, 0u);
        if (item != 0u && count_down(rt, ctx, item + 4u)) {
            call_virtual(rt, ctx, item, 8u, {item});
            if (count_down(rt, ctx, item + 8u)) call_virtual(rt, ctx, item, 0xCu, {item});
        }
        call(rt, ctx, 0x0886BB1Cu, {word(rt, self)});
        const s32 pending = signed_of(word(rt, self + 0x82Cu));
        give(ctx, static_cast<u32>(pending - 1));
        if (pending > 0) put(rt, self + 0x82Cu, static_cast<u32>(pending - 1));
        return;
    }
}

// Reserves the first free slot (below the pool's count at +0xC) of the pool at a0 for the argument a1, builds its handle
// through 0x088A26E0, marks the bit, bumps the pool's +0x24 counter and notifies the pool's virtuals (0x24, 0x30) and 0x088A1854.
// Returns the slot index, or -1 when the pool is full or the handle failed.
void func_0887B768(Runtime &rt, AllegrexContext &ctx) {
    const u32 pool = argument(ctx, 0);
    const u32 source = argument(ctx, 1);
    GuestFrame frame(ctx, 0x40u);
    const s32 count = s32_at(rt, pool + 0xCu);
    if (count <= 0) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    const u32 bitmap = pool + 0x28u;
    u32 slot = 0u;
    for (;;) {
        if (slot == 0x18u) break;
        if ((word(rt, bitmap + static_cast<u32>(slot >> 5) * 4u) & (1u << (slot & 31u))) == 0u) break;
        slot += 1u;
        if (slot == static_cast<u32>(count)) {
            give(ctx, 0xFFFFFFFFu);
            return;
        }
    }
    const u32 scratch = frame.at(0xCu);
    call(rt, ctx, 0x088A79ACu, {scratch, 0u});
    call(rt, ctx, 0x088A5820u, {scratch, source});
    put(rt, frame.at(0u), 0u);
    put8(rt, frame.at(8u), 0u);
    put8(rt, frame.at(9u), 1u);
    put(rt, frame.at(4u), scratch);
    const u32 handle = call(rt, ctx, 0x088A26E0u, {word(rt, pool), slot, frame.at(0u)});
    const u32 record = pool + slot * 0x38u;
    put(rt, record + 0x60u, handle);
    call(rt, ctx, 0x088A7548u, {scratch});
    if (word(rt, record + 0x60u) == 0u) {
        give(ctx, 0xFFFFFFFFu);
        return;
    }
    if (slot < 0x18u) {
        const u32 cell = bitmap + static_cast<u32>(slot >> 5) * 4u;
        put(rt, cell, word(rt, cell) | (1u << (slot & 31u)));
    }
    const u32 counter = word(rt, pool + 0x24u);
    put(rt, pool + 0x24u, with_bit_field(counter, (counter << 2 >> 2) + 1u, 0u, 30u));
    call(rt, ctx, 0x0887B40Cu, {record + 0x2Cu, 0u, 0u});
    put(rt, frame.at(0u), word(rt, 0x08C89830u));
    put(rt, frame.at(4u), word(rt, 0x08C89830u + 4u));
    put(rt, frame.at(8u), word(rt, 0x08C89830u + 8u));
    put(rt, frame.at(0xCu), word(rt, 0x08C89824u));
    put(rt, frame.at(0x10u), word(rt, 0x08C89824u + 4u));
    put(rt, frame.at(0x14u), word(rt, 0x08C89824u + 8u));
    const u32 owner = word(rt, pool);
    call_virtual(rt, ctx, owner, 0x24u, {owner, slot, word(rt, 0x08C89830u)});
    call_virtual(rt, ctx, owner, 0x30u, {owner, slot, frame.at(0u), scratch, 0u, 0u, 0u, word(rt, pool + 8u)});
    call(rt, ctx, 0x088A1854u, {word(rt, pool), slot, frame.at(0u)}, {float_at(rt, frame.at(0x10u))});
    give(ctx, slot);
}

// self = a0: stores vtable 0x08CC1460, runs 0x08882854(word(self+0xC), word(self+8)), releases the helper at self+0x10 through its slot 0 (the table
// and word(self+0xC)), clears both fields, stores vtable 0x08CBF428 and tail-calls 0x08B64654(self).
void func_08882928(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const u32 table = 0x08CC1460u;
    give(ctx, table);
    call(rt, ctx, 0x08882854u, {word(rt, self + 0xCu), word(rt, self + 8u)});
    put(rt, self, table);
    give(ctx, table);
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
                const u32 value = call(rt, ctx, 0x088D5938u, {key});
                call(rt, ctx, 0x088D6FD4u, {word(rt, self + 4u), value, word(rt, frame.at(0xA0u)) & 0xFFu, 0x22u});
            }
        } else if (kind == 1u) {
            call(rt, ctx, 0x08917AB0u, {word(rt, self + 8u)});
            matched = 1u;
            const u32 value = call(rt, ctx, 0x088D5938u, {key});
            call(rt, ctx, 0x088D6FD4u, {word(rt, self + 4u), value, word(rt, frame.at(0xA0u)) & 0xFFu, 0x22u});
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
        give(ctx, id);
        const u32 status = call(rt, ctx, 0x088DB2C8u, {word(rt, self + 4u), id});
        put8(rt, frame.at(0x11u), status);
        call(rt, ctx, 0x088936A4u, {word(rt, self + 0x18u), frame.at(0u)});
    }
}

} // namespace st_0887051C
} // namespace gt::game

GT_DECOMP(0x0887051Cu, gt::game::st_0887051C::func_0887051C, gt::ReturnKind::Word);
GT_DECOMP(0x08875DB0u, gt::game::st_0887051C::func_08875DB0, gt::ReturnKind::Word);
GT_DECOMP(0x0887B768u, gt::game::st_0887051C::func_0887B768, gt::ReturnKind::Word);
GT_DECOMP(0x08882928u, gt::game::st_0887051C::func_08882928, gt::ReturnKind::Word);
GT_DECOMP(0x0888BD14u, gt::game::st_0887051C::func_0888BD14, gt::ReturnKind::Word);
