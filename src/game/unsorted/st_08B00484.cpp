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

// Constructor of a positioned object: (object, model, direction, position, velocity or null, offset or null, two flag bytes;
// on the stack a third flag byte, a kind half and a fourth flag byte). Copies the vectors, sets the flags and runs the first update.
void func_08B00484(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 model = argument(ctx, 1);
    const u32 direction = argument(ctx, 2);
    const u32 position = argument(ctx, 3);
    const u32 velocity = argument(ctx, 4);
    const u32 offset = argument(ctx, 5);
    const u32 base_flags = argument(ctx, 6) & 0xFFu;
    const u32 flag_10 = argument(ctx, 7) & 0xFFu;
    GuestFrame frame(ctx, 0x60u);
    put(rt, object, word(rt, position));
    put(rt, object + 4u, word(rt, position + 4u));
    const u32 position_z = word(rt, position + 8u);
    const u32 flag_20 = u8_at(rt, frame.at(0x60u));
    put(rt, object + 8u, position_z);
    const u32 position_w = word(rt, position + 0xCu);
    const u32 flag_80_off = u8_at(rt, frame.at(0x68u));
    put(rt, object + 0xCu, position_w);
    for (u32 axis = 0u; axis < 12u; axis += 4u) put(rt, object + 0x20u + axis, word(rt, direction + axis));
    if (velocity != 0u) {
        for (u32 axis = 0u; axis < 12u; axis += 4u) put(rt, object + 0x38u + axis, word(rt, velocity + axis));
    } else {
        put(rt, object + 0x38u, 0u);
        put(rt, object + 0x40u, 0u);
        put(rt, object + 0x3Cu, 0u);
    }
    put(rt, object + 0x80u, 0u);
    put(rt, object + 0x88u, 0u);
    put(rt, object + 0x84u, 0u);
    put(rt, object + 0x8Cu, 0u);
    put(rt, object + 0x94u, 0u);
    put(rt, object + 0x90u, 0u);

    const u32 flags = (flag_20 != 0u ? 0x20u : 0u) | base_flags | (flag_10 != 0u ? 0x10u : 0u) | (flag_80_off != 0u ? 0u : 0x80u);
    const u32 kind = word(rt, frame.at(0x64u));
    put(rt, object + 0xD8u, model);
    put16(rt, object + 0xE2u, flags);
    put16(rt, object + 0xECu, 0xFFFFu);
    put(rt, object + 0xD0u, 0xFFFFFFFFu);
    put16(rt, object + 0xEAu, 0xFFFFu);
    put16(rt, object + 0xE0u, kind);
    put(rt, object + 0xD4u, 0u);
    put(rt, object + 0xDCu, 0u);
    const u32 model_x = word(rt, model + 0x24u);
    const u32 model_z = word(rt, model + 0x2Cu);
    const u32 model_y = word(rt, model + 0x28u);
    put(rt, frame.at(0x14u), model_x);
    put(rt, frame.at(0x18u), model_y);
    put(rt, frame.at(0x1Cu), model_z);
    const u64 found = call_wide(rt, ctx, 0x08BAE278u, {object, frame.at(0x14u), 0xFFFFFFFFu, flag_80_off});
    const u32 low = static_cast<u32>(found), high = static_cast<u32>(found >> 32);
    put(rt, frame.at(0u), low);
    put(rt, frame.at(4u), high);
    call(rt, ctx, 0x08BAC284u, {frame.at(0x20u), low, high});
    call(rt, ctx, 0x08C46508u, {object + 0x20u, frame.at(0x20u)});
    put16(rt, object + 0xE6u, 0x7FFFu);
    give(ctx, 0x7FFFu);
    call(rt, ctx, 0x08AFEA88u, {object});
    if (offset != 0u) {
        const u32 offset_z = word(rt, offset + 8u);
        const u32 offset_x = word(rt, offset);
        const u32 offset_y = word(rt, offset + 4u);
        put(rt, frame.at(0x10u), offset_z);
        put(rt, frame.at(8u), offset_x);
        put(rt, frame.at(0xCu), offset_y);
    } else {
        put(rt, frame.at(8u), 0u);
        put(rt, frame.at(0xCu), 0u);
        put(rt, frame.at(0x10u), 0u);
    }
    call(rt, ctx, 0x08AFEB98u, {object, frame.at(8u)});
    call(rt, ctx, 0x08B055ECu, {object + 0xB0u});
    call(rt, ctx, 0x08AFFCF4u, {object});
}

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

GT_DECOMP(0x08B00484u, gt::game::st_08B00484::func_08B00484, gt::ReturnKind::Word);
GT_DECOMP(0x08B03E1Cu, gt::game::st_08B00484::func_08B03E1C, gt::ReturnKind::Word);
