// Structured rewrites of functions from 08AF188C on, in address order (each was a register-style body before; same address, same behaviour).
#include "gt/game/structured.hpp"

#include <algorithm>

namespace gt::game {
namespace st_08AF188C {

using namespace gt::game::structured;

// Appends a 20-byte record to the pool this[1] (+0x18, index at +0x298): holder[0], the counted pointer holder[4] (old one
// released), mask, value, bytes flag_a and flag_b; then asks holder[0]->vtable[0xC]() three times and ORs mask into the
// pool's +0x29C/+0x2A0/+0x2A4/+0x2A8 depending on the answers (always, <=0, <2, <3). v0 = updated +0x2A8 or the last test.
void func_08AF188C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0), holder = argument(ctx, 1), mask = argument(ctx, 2), value = argument(ctx, 3);
    const u32 flag_a = argument(ctx, 4) & 0xFFu, flag_b = argument(ctx, 5) & 0xFFu;
    GuestFrame frame(ctx, 0x40u);
    const u32 pool = word(rt, self + 4u);
    const u32 index = word(rt, pool + 0x298u);
    put(rt, frame.at(0u), value);
    put(rt, pool + 0x298u, index + 1u);
    const u32 record = pool + 0x18u + index * 20u;
    const u32 object = word(rt, holder);
    const u32 shared = word(rt, holder + 4u);
    retain_block(rt, ctx, shared);
    retain_block(rt, ctx, shared);
    put(rt, record, object);
    const u32 slot = record + 4u;
    if (shared != word(rt, slot)) {
        if (shared != 0u) count_up(rt, ctx, shared + 4u);
        release_block(rt, ctx, word(rt, slot));
        put(rt, slot, shared);
    }
    put8(rt, record + 0x11u, flag_b);
    put8(rt, record + 0x10u, flag_a);
    put(rt, record + 0xCu, word(rt, frame.at(0u)));
    put(rt, record + 8u, mask);
    if (shared != 0u) {
        release_block(rt, ctx, shared);
        release_block(rt, ctx, shared);
    }
    const u32 pool_now = word(rt, self + 4u);
    put(rt, pool_now + 0x29Cu, mask | word(rt, pool_now + 0x29Cu));
    const u32 first_target = word(rt, holder);
    const s32 first_answer = signed_of(call_virtual(rt, ctx, first_target, 0xCu, {first_target}));
    if (first_answer <= 0) {
        const u32 table = word(rt, self + 4u);
        put(rt, table + 0x2A0u, mask | word(rt, table + 0x2A0u));
    }
    const u32 second_target = word(rt, holder);
    const s32 second_answer = signed_of(call_virtual(rt, ctx, second_target, 0xCu, {second_target}));
    give(ctx, second_answer < 2 ? 1u : 0u);
    if (second_answer < 2) {
        const u32 table = word(rt, self + 4u);
        put(rt, table + 0x2A4u, mask | word(rt, table + 0x2A4u));
    }
    const u32 third_target = word(rt, holder);
    const s32 third_answer = signed_of(call_virtual(rt, ctx, third_target, 0xCu, {third_target}));
    give(ctx, third_answer < 3 ? 1u : 0u);
    if (third_answer < 3) {
        const u32 table = word(rt, self + 4u);
        const u32 updated = mask | word(rt, table + 0x2A8u);
        put(rt, table + 0x2A8u, updated);
        give(ctx, updated);
    }
}

// Fills out[i] (0x20 bytes: quaternion, position, flag) for the object's nodes: the `count` overrides (0x1C bytes: node, pose) first,
// then the node's own pose for every node not overridden. The override bitmap holds 256 nodes.
void func_08AF623C(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 overrides = argument(ctx, 2);
    const u32 count = argument(ctx, 3);
    GuestFrame frame(ctx, 0x50u);
    // Past node 255 the bitmap reads run into these saved registers.
    const Saved saved(rt, ctx, frame, {{16u, 0x30u}, {17u, 0x34u}, {18u, 0x38u}, {19u, 0x3Cu}, {20u, 0x40u}, {31u, 0x44u}});
    if (word(rt, object + 0x9Cu) == 0u) {
        give(ctx, 0u);
        return;
    }
    call(rt, ctx, 0x08C3FBF0u, {frame.at(0x10u), 0u});
    if (overrides != 0u) {
        const u32 end = overrides + count * 28u;
        for (u32 entry = overrides; entry != end; entry += 0x1Cu) {
            const u32 id = word(rt, entry);
            const u32 mask_at = frame.at(0x10u) + static_cast<u32>(signed_of(id) >> 5) * 4u;
            const u32 nodes = word(rt, object + 0x9Cu);
            put(rt, mask_at, word(rt, mask_at) | 1u << (id & 31u));
            call(rt, ctx, 0x08AF5CE4u, {out + id * 32u, nodes + id * 128u, entry + 4u});
        }
    }
    const u32 size = u16_at(rt, object + 0x98u) * 128u;
    const u32 nodes = word(rt, object + 0x9Cu);
    const u32 end = nodes + size;
    give(ctx, size);
    u32 pose = out;
    s32 index = 0;
    for (u32 node = nodes; node != end; node += 0x80u, pose += 0x20u, ++index) {
        const u32 mask = word(rt, frame.at(0x10u) + static_cast<u32>(index >> 5) * 4u);
        if ((mask >> (index & 31) & 1u) != 0u) {
            give(ctx, 0u);
            continue;
        }
        give(ctx, 1u);
        call(rt, ctx, 0x08AF56D8u, {frame.at(0u), node + 0x40u, node + 0x5Cu, u8_at(rt, node + 0xCu)});
        const u32 x = word(rt, frame.at(0u)), y = word(rt, frame.at(4u)), z = word(rt, frame.at(8u)), w = word(rt, frame.at(0xCu));
        put(rt, pose, x);
        put(rt, pose + 4u, y);
        put(rt, pose + 8u, z);
        put(rt, pose + 0xCu, w);
        put(rt, pose + 0x10u, word(rt, node + 0x50u));
        put(rt, pose + 0x14u, word(rt, node + 0x54u));
        const u32 position_z = word(rt, node + 0x58u);
        put8(rt, pose + 0x1Cu, 0u);
        put(rt, pose + 0x18u, position_z);
    }
}

// (object, argument, second, third): when second is set, counts its null-terminated 8-byte entries when third is zero, then for
// each index below u16_at(object + 0x1E) looks the entry (from word(object + 0x58) + index*8) up through 0x08C40B9C and stores
// the found node's +4 word at word(argument + 0x14) + index*4. Answers 0.
void func_08AF92E8(Runtime &rt, AllegrexContext &ctx) {
    const u32 object = argument(ctx, 0);
    const u32 argument1 = argument(ctx, 1);
    const u32 second = argument(ctx, 2);
    const u32 third = argument(ctx, 3);
    GuestFrame frame(ctx, 0x20u);
    if (second == 0u) return;
    u32 count = third;
    if (third == 0u) {
        count = 0u;
        if (word(rt, second) != 0u) {
            u32 cursor = second + 8u;
            while (word(rt, cursor) != 0u) cursor += 8u;
            count = static_cast<u32>(signed_of(cursor - second) >> 3);
        }
    }
    for (u32 index = 0u; index < u16_at(rt, object + 0x1Eu); ++index) {
        const u32 entry = word(rt, word(rt, object + 0x58u) + index * 8u);
        const u32 node = call(rt, ctx, 0x08C40B9Cu, {second, count, entry});
        if (node != 0u) {
            const u32 table = word(rt, argument1 + 0x14u);
            put(rt, table + index * 4u, word(rt, node + 4u));
        }
    }
    give(ctx, 0u);
}

// Runs 0x08AF9E88 on every entry of the range 0x08AF9DF0 gives for self (a0), passing a2 and a3; v0 = whether any
// answered non-zero.
void func_08AF9FB0(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 first = argument(ctx, 2);
    const u32 second = argument(ctx, 3);
    GuestFrame frame(ctx, 0x40u);
    u32 any = 0u;
    if (word(rt, self + 0x34u) != 0u) {
        const u64 range = call_wide(rt, ctx, 0x08AF9DF0u, {self, argument(ctx, 1), 0u, second});
        const u32 begin = static_cast<u32>(range);
        const u32 end = static_cast<u32>(range >> 32);
        put(rt, frame.at(0x10u), begin);
        put(rt, frame.at(0x14u), end);
        put(rt, frame.at(0u), begin);
        put(rt, frame.at(4u), end);
        for (u32 entry = begin; entry != end; entry += 8u) {
            const u32 answer = call(rt, ctx, 0x08AF9E88u, {self, word(rt, entry + 4u), first, second});
            any = (any | answer) != 0u ? 1u : 0u;
        }
    }
    give(ctx, any);
}

// Copies self's (a0) 16 bytes to a2, then writes to a1 what 0x08BAC428 makes from the vector at self[0xD8] + 0x24 and the
// object at self + 0x20.
void func_08AFD67C(Runtime &rt, AllegrexContext &ctx) {
    const u32 self = argument(ctx, 0);
    const u32 out = argument(ctx, 1);
    const u32 copy = argument(ctx, 2);
    GuestFrame frame(ctx, 0x50u);
    const u32 position = frame.at(0x10u);
    const u32 result = frame.at(0x1Cu);
    const u32 field_4 = word(rt, self + 4u);
    const u32 field_8 = word(rt, self + 8u);
    const u32 field_0 = word(rt, self);
    const u32 field_c = word(rt, self + 0xCu);
    put(rt, copy + 4u, field_4);
    put(rt, copy + 8u, field_8);
    put(rt, copy, field_0);
    put(rt, copy + 0xCu, field_c);
    const u32 vector = word(rt, self + 0xD8u) + 0x24u;
    put(rt, position, word(rt, vector));
    put(rt, position + 4u, word(rt, vector + 4u));
    put(rt, position + 8u, word(rt, vector + 8u));
    const u64 pair = call_wide(rt, ctx, 0x08BAE278u, {self, position, copy, field_4, field_8});
    put(rt, frame.at(0u), static_cast<u32>(pair));
    put(rt, frame.at(4u), static_cast<u32>(pair >> 32));
    put(rt, frame.at(0x30u), static_cast<u32>(pair));
    put(rt, frame.at(0x34u), static_cast<u32>(pair >> 32));
    const u64 found = call_wide(rt, ctx, 0x08C45F80u, {self + 0x20u, frame.at(0u)});
    const u32 entry = static_cast<u32>(found >> 32);
    put(rt, frame.at(8u), static_cast<u32>(found));
    put(rt, frame.at(0x30u), static_cast<u32>(found));
    put(rt, frame.at(0x34u), entry);
    put(rt, frame.at(0xCu), entry);
    const u32 high = word(rt, entry + 4u);
    const u32 low = word(rt, entry);
    call(rt, ctx, 0x08BAC284u, {result, low, high});
    call(rt, ctx, 0x08BAC428u, {out, word(rt, frame.at(8u)), result});
}

} // namespace st_08AF188C
} // namespace gt::game

GT_DECOMP(0x08AF188Cu, gt::game::st_08AF188C::func_08AF188C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF623Cu, gt::game::st_08AF188C::func_08AF623C, gt::ReturnKind::Word);
GT_DECOMP(0x08AF92E8u, gt::game::st_08AF188C::func_08AF92E8, gt::ReturnKind::Word);
GT_DECOMP(0x08AF9FB0u, gt::game::st_08AF188C::func_08AF9FB0, gt::ReturnKind::Word);
GT_DECOMP(0x08AFD67Cu, gt::game::st_08AF188C::func_08AFD67C, gt::ReturnKind::Word);
