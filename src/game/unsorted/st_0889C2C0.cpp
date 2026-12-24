// Structured rewrites of functions from 0889C2C0 on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_0889C2C0 {

using namespace gt::game::structured;

// Creates an object (0xBA0 bytes, configured with block_a, block_b, tables and shared pointers) into *out; host->vtable[0x104]
// gives a name owner, 088A0DD4 formats names into the 0x20-byte buffer, and by flag the host's 0xFC / 0x104 slots add the sub-objects to host.
void func_0889C2C0(Runtime &rt, AllegrexContext &ctx) {
    const u32 out = argument(ctx, 0);
    const u32 host = argument(ctx, 1);
    const u32 block_a = argument(ctx, 2);
    const u32 block_b = argument(ctx, 3);
    const u32 flag = argument(ctx, 4) & 0xFFu;
    const u32 user = argument(ctx, 5);
    GuestFrame frame(ctx, 0x80u);
    const u32 buffer = frame.at(0x24u);
    const u32 object = call(rt, ctx, 0x08B62344u, {0xBA0u});
    call(rt, ctx, 0x08BACF7Cu, {object, block_a, block_b});
    const u32 control = call(rt, ctx, 0x08B62344u, {0x10u});
    put(rt, out, object);
    put(rt, control + 4u, 1u);
    put(rt, control, 0x08CC23B8u);
    put(rt, control + 8u, 1u);
    put(rt, control + 0xCu, object);
    put(rt, out + 4u, control);
    if (control == 0u) call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    else if (object != 0u) call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    else call(rt, ctx, 0x08B8E380u, {out + 4u, object, object});
    const u32 name_owner = call_virtual(rt, ctx, host, 0x104u, {host});
    put(rt, frame.at(0x1Cu), word(rt, out));
    put(rt, frame.at(0x20u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 4u : 5u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A188u, {word(rt, out) + 0x20u, block_a, buffer, 0x08CA08BCu, 0u, user, frame.at(0x1Cu)});
    release_block(rt, ctx, word(rt, frame.at(0x20u)));
    put(rt, frame.at(0x14u), word(rt, out));
    put(rt, frame.at(0x18u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {flag == 0u ? 6u : 7u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x28u, block_a, buffer, 0u, user, frame.at(0x14u)});
    release_block(rt, ctx, word(rt, frame.at(0x18u)));
    call(rt, ctx, 0x088A0DD4u, {0xAu, 0u, name_owner, buffer, 0x20u});
    put(rt, frame.at(0xCu), 0u);
    put(rt, frame.at(0x10u), 0u);
    call(rt, ctx, 0x08BAC9ECu, {word(rt, out) + 0x58u, block_a, buffer, 0x08CA08C4u, user, 0x08BAC228u, 0x10u, frame.at(0xCu)});
    release_block(rt, ctx, word(rt, frame.at(0x10u)));
    if (call_virtual(rt, ctx, host, 0xFCu, {host}) == 0u) return;
    put(rt, frame.at(4u), word(rt, out));
    put(rt, frame.at(8u), word(rt, out + 4u));
    retain_block(rt, ctx, word(rt, out + 4u));
    call(rt, ctx, 0x088A0DD4u, {3u, 0u, name_owner, buffer, 0x20u});
    call(rt, ctx, 0x0890A78Cu, {word(rt, out) + 0x60u, block_b, buffer, 0u, user, frame.at(4u)});
    release_block(rt, ctx, word(rt, frame.at(8u)));
}

// Sets up the object's vtable 0x08CC27E8, count*0x7C+4-byte item block, table at +8 and 0xFF-filled byte array at +0xC.
// a0 = object, a1 = count. v0 ends as the last filled byte.
void func_088A2BF8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 count = argument(ctx, 1);
    GuestFrame frame(ctx, 0x20u);
    const Saved saved(rt, ctx, frame, {{20u, 0x10u}, {19u, 0xCu}, {18u, 0x8u}, {31u, 0x14u}, {17u, 0x4u}, {16u, 0x0u}});
    put(rt, object, 0x08CC27E8u);
    const u32 block = call(rt, ctx, 0x08B6461Cu, {count * 0x7Cu + 4u});
    put(rt, block, count);
    const u32 items = block + 4u;
    if (count != 0u) {
        for (u32 i = 0u; i != count; ++i) call(rt, ctx, 0x088A0F44u, {items + i * 0x7Cu});
    }
    const u32 table = call(rt, ctx, 0x08B62344u, {0x40u});
    put(rt, object + 4u, items);
    call(rt, ctx, 0x088A10B4u, {table, count, items});
    put(rt, object + 8u, table);
    const u32 bytes = call(rt, ctx, 0x08B6461Cu, {count});
    put(rt, object + 0xCu, bytes);
    if (signed_of(count) > 0) {
        u32 end = 0u;
        for (u32 i = 0u; i != count; ++i) {
            end = word(rt, object + 0xCu) + i;
            put8(rt, end, 0xFFu);
        }
        give(ctx, end);
    }
}

// Destructor of the object at a0: sets vtable 0x08CC27E8, frees the byte array at +0xC (0x08B61FC0), destroys the object at
// +8 through virtual slot 4, destroys the items at +4 from the last to the first through virtual slot 0, frees the item
// block (0x08B61FC0), and sets vtable 0x08CC2990 (returned in v0).
void func_088A2FA4(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    GuestFrame frame(ctx, 0x10u);
    const Saved saved(rt, ctx, frame, {{18u, 8u}, {31u, 0xCu}, {17u, 4u}, {16u, 0u}});
    put(rt, self, 0x08CC27E8u);
    const u32 bytes = word(rt, self + 0xCu);
    if (bytes != 0u) call(rt, ctx, 0x08B61FC0u, {bytes});
    const u32 member = word(rt, self + 8u);
    if (member != 0u) call_virtual(rt, ctx, member, 4u, {member});
    const u32 head = word(rt, self + 4u);
    if (head != 0u) {
        const u32 count = word(rt, head - 4u);
        const u32 end = head + count * 0x7Cu;
        u32 item = end - 0x7Cu;
        if (head != end) {
            for (;;) {
                call_virtual(rt, ctx, item, 0u, {item});
                if (word(rt, self + 4u) == item) break;
                item -= 0x7Cu;
            }
        }
        call(rt, ctx, 0x08B61FC0u, {item - 4u});
    }
    put(rt, self, 0x08CC2990u);
    give(ctx, 0x08CC2990u);
}

// `holder` (a0) points to the owner word; takes the level record owner+0x38+384*(s8)(owner+8) through 0x08932558 and
// tail-calls 0x08930A9C(level id, owner, a1, a2).
void func_088A60E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 holder = argument(ctx, 0);
    const u32 arg_a1 = argument(ctx, 1);
    const u32 arg_a2 = argument(ctx, 2);
    const u32 owner = word(rt, holder);
    const s32 level = s8_at(rt, owner + 8u);
    const u32 record = owner + static_cast<u32>(level) * 384u + 0x38u;
    {
        GuestFrame frame(ctx, 0x10u);
        const Saved saved(rt, ctx, frame, {{17u, 0x4u}, {16u, 0x0u}, {31u, 0x8u}});
        const u32 level_id = call(rt, ctx, 0x08932558u, {record});
        tail_call(ctx, 0x08930A9Cu, {level_id, owner, arg_a1, arg_a2});
    }
}

// Tails to 0x08957930(object, self[0x34]) where object = self[0xC]; without one returns 0 in v0 and 0.0 in f0.
void func_088A9060(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 object = word(rt, self + 0xCu);
    if (object == 0u) {
        give(ctx, 0u);
        give_float(ctx, 0.0f);
        return;
    }
    tail_call(ctx, 0x08957930u, {object, bits_of(float_at(rt, self + 0x34u))});
}

} // namespace st_0889C2C0
} // namespace gt::game

GT_DECOMP(0x0889C2C0u, gt::game::st_0889C2C0::func_0889C2C0, gt::ReturnKind::Word);
GT_DECOMP(0x088A2BF8u, gt::game::st_0889C2C0::func_088A2BF8, gt::ReturnKind::Word);
GT_DECOMP(0x088A2FA4u, gt::game::st_0889C2C0::func_088A2FA4, gt::ReturnKind::Word);
GT_DECOMP(0x088A60E8u, gt::game::st_0889C2C0::func_088A60E8, gt::ReturnKind::Word);
GT_DECOMP(0x088A9060u, gt::game::st_0889C2C0::func_088A9060, gt::ReturnKind::Float);
